#include "common/windows/overlapped.h"

#include <stdio.h>
#include <stdlib.h>

#define VERIFY(expr) do { \
    if (!(expr)) { \
        fprintf(stderr, "[%d] %s (last error %lu)\n", __LINE__, #expr, GetLastError()); \
        exit(1); \
    } \
} while (0)

static VOID CALLBACK markApc(ULONG_PTR data) {
    *(BOOL*) data = TRUE;
}

static DWORD WINAPI writeToPipe(void* pipe) {
    Sleep(30);
    DWORD written;
    VERIFY(WriteFile(pipe, "x", 1, &written, NULL) && written == 1);
    return 0;
}

int main(void) {
    wchar_t pipeName[80];
    swprintf(pipeName, 80, L"\\\\.\\pipe\\fastfetch-overlapped-%lu", GetCurrentProcessId());
    HANDLE server = CreateNamedPipeW(pipeName, PIPE_ACCESS_INBOUND | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT, 1, 0, 64, 0, NULL);
    VERIFY(server != INVALID_HANDLE_VALUE);
    HANDLE event = CreateEventW(NULL, TRUE, FALSE, NULL);
    VERIFY(event != NULL);
    // Exercise an event with its low bit set (the I/O manager masks it).
    HANDLE ioEvent = (HANDLE) ((ULONG_PTR) event | 1);
    OVERLAPPED op = { .hEvent = ioEvent };
    VERIFY(!ConnectNamedPipe(server, &op) && GetLastError() == ERROR_IO_PENDING);
    HANDLE client = CreateFileW(pipeName, GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    VERIFY(client != INVALID_HANDLE_VALUE);
    DWORD bytes;
    VERIFY(ffGetOverlappedResultEx(server, &op, &bytes, 1000, FALSE));

    char received = 0;
    op = (OVERLAPPED) { .hEvent = ioEvent };
    VERIFY(!ReadFile(server, &received, 1, NULL, &op) && GetLastError() == ERROR_IO_PENDING);
    VERIFY(!ffGetOverlappedResultExFallback(server, &op, &bytes, 0, FALSE) && GetLastError() == ERROR_IO_INCOMPLETE);
    VERIFY(!ffGetOverlappedResultExFallback(server, &op, &bytes, 20, FALSE) && GetLastError() == WAIT_TIMEOUT);
    VERIFY(!HasOverlappedIoCompleted(&op));

    BOOL ranApc = FALSE;
    VERIFY(QueueUserAPC(markApc, GetCurrentThread(), (ULONG_PTR) &ranApc));
    VERIFY(!ffGetOverlappedResultExFallback(server, &op, &bytes, 1000, TRUE) && GetLastError() == WAIT_IO_COMPLETION);
    VERIFY(ranApc && !HasOverlappedIoCompleted(&op));

    HANDLE writer = CreateThread(NULL, 0, writeToPipe, client, 0, NULL);
    VERIFY(writer != NULL);
    VERIFY(ffGetOverlappedResultExFallback(server, &op, &bytes, 2000, FALSE) && bytes == 1 && received == 'x');
    VERIFY(ffGetOverlappedResultExFallback(server, &op, &bytes, 0, TRUE) && bytes == 1);
    VERIFY(WaitForSingleObject(writer, 2000) == WAIT_OBJECT_0);
    CloseHandle(writer);

    op = (OVERLAPPED) { .hEvent = ioEvent };
    VERIFY(!ReadFile(server, &received, 1, NULL, &op) && GetLastError() == ERROR_IO_PENDING);
    VERIFY(CancelIoEx(server, &op));
    VERIFY(!ffGetOverlappedResultExFallback(server, &op, &bytes, 2000, FALSE) && GetLastError() == ERROR_OPERATION_ABORTED);

    CloseHandle(client);
    CloseHandle(server);
    CloseHandle(event);
    puts("Windows overlapped I/O tests passed");
    return 0;
}
