#pragma once

#include <windows.h>

static inline BOOL ffGetOverlappedResultExFallback(HANDLE file, OVERLAPPED* overlapped, DWORD* transferred, DWORD timeout, BOOL alertable) {
    if (HasOverlappedIoCompleted(overlapped) || timeout == 0) {
        // Reports the actual completion status (including cancellation), or
        // ERROR_IO_INCOMPLETE for a pending operation with a zero timeout.
        return GetOverlappedResult(file, overlapped, transferred, FALSE);
    }

    HANDLE event = overlapped->hEvent ? (HANDLE) ((ULONG_PTR) overlapped->hEvent & ~(ULONG_PTR) 1) : file;
    DWORD wait = WaitForSingleObjectEx(event, timeout, alertable);
    if (wait == WAIT_OBJECT_0) {
        // Do not start another wait: an auto-reset event may already be reset.
        return GetOverlappedResult(file, overlapped, transferred, FALSE);
    }
    if (wait != WAIT_FAILED) {
        SetLastError(wait); // WAIT_TIMEOUT or WAIT_IO_COMPLETION: I/O may still be pending.
    }
    return FALSE;
}

static inline BOOL ffGetOverlappedResultEx(HANDLE file, OVERLAPPED* overlapped, DWORD* transferred, DWORD timeout, BOOL alertable) {
    typedef BOOL (WINAPI *GetOverlappedResultExFn)(HANDLE, OVERLAPPED*, DWORD*, DWORD, BOOL);
    GetOverlappedResultExFn native = (GetOverlappedResultExFn) (void (*)(void)) GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetOverlappedResultEx");
    return native ? native(file, overlapped, transferred, timeout, alertable)
                  : ffGetOverlappedResultExFallback(file, overlapped, transferred, timeout, alertable);
}
