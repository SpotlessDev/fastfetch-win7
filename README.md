# Fastfetch for Windows 7

**Native system information for Windows 7 SP1 x64.** Fastfetch is a customizable command-line tool that displays your operating system, hardware, and desktop information. This preview is maintained by [SpotlessDev](https://github.com/SpotlessDev) on the `windows7-port` branch. It is an independent fork of [Fastfetch](https://github.com/fastfetch-cli/fastfetch), not an official upstream release. The original [upstream README](README.upstream.md) is preserved in this repository.

[Download from GitHub Releases](https://github.com/SpotlessDev/fastfetch-win7/releases) · [Release notes](RELEASE_NOTES.md) · [Report an issue](https://github.com/SpotlessDev/fastfetch-win7/issues)

## Install

1. Use **64-bit Windows 7 with Service Pack 1**. The 32-bit edition and Windows 7 RTM are not supported by this preview.
2. Make sure the **Microsoft Universal C Runtime (UCRT)** is installed. If it is missing, install Microsoft's [Update for Universal C Runtime in Windows (KB2999226)](https://support.microsoft.com/help/2999226) for Windows 7 x64 through the official update mechanism, and restart if prompted. Do not download individual DLLs from third-party sites.
3. Download `fastfetch-win7-x64.zip` and its `.sha256` file from [GitHub Releases](https://github.com/SpotlessDev/fastfetch-win7/releases). To check the download, compare the published checksum with `certutil -hashfile fastfetch-win7-x64.zip SHA256`.
4. Extract the ZIP to a folder you control and run `fastfetch.exe` from Command Prompt. Optionally add that folder to your user `PATH` to run it from anywhere. No installer, compiler runtime DLLs, compatibility shim, or administrator rights are needed for ordinary use once the UCRT is installed.

## Usage

```bat
fastfetch.exe
fastfetch.exe --version
fastfetch.exe --help
fastfetch.exe --list-modules
fastfetch.exe -s OS:CPU:GPU:Display:Memory
fastfetch.exe -s GPU:Display --format json
fastfetch.exe -s Bluetooth:BluetoothRadio:PowerProfile
```

`--version` identifies the upstream core. The fork's preview version is the GitHub release tag.

## What's verified on Windows 7

| Area | What was tested |
| --- | --- |
| Startup | Native execution on Windows 7 SP1 x64, including default output, `--version`, and `--help`. |
| Graphics | DXGI 1.1 adapter enumeration and WDDM 1.1 reporting. An NVIDIA GeForce RTX 2060 was listed once with its driver and VRAM totals. |
| Desktop | Aero theme and Desktop Window Manager detection, plus a dual-display setup with resolution and refresh-rate reporting. |
| Networking | Local IP, DNS, and network I/O modules; successful and refused loopback HTTP connections; overlapped I/O tests for timeout, alertable interruption, completion, and cancellation. |
| Bluetooth and power | Classic Bluetooth device and radio enumeration, and active power-plan detection. |

### Known limitations

- This is a preview, not full feature parity with upstream. The newer Windows runtime path is retained but was not runtime-tested for this release.
- The Windows 7 NVIDIA driver tested lacks NVML exports required by upstream's optional telemetry. GPU temperature, utilization, and VRAM usage may be unavailable even when the adapter and its memory totals are detected.
- No physical gamepad was tested. The shared I/O fallback was tested separately, not with a gamepad or its battery reports.
- OpenCL, Vulkan, and WinRT Media are not included in this build. Codec detection returned no results on the test system; that does not mean the hardware lacks codec support. Classic Bluetooth verification does not cover Bluetooth LE.
- The TPM and PowerAdapter modules did not work on the test system. Bootmgr requires privileges not needed for normal use. TerminalFont did not recognize the Cygwin terminal used in testing.

## Build from source

Use **MinGW-w64 GCC/G++ 15.3.0 for x86_64 (UCRT)**, its matching `windres`, and CMake and Ninja binaries that run on your build host. The preview was built with CMake 3.25.1 and Ninja 1.11.1. In Command Prompt, replace the example tool paths with yours:

```bat
git clone --branch windows7-port https://github.com/SpotlessDev/fastfetch-win7.git
cd fastfetch-win7
set "GCC15=C:\toolchains\gcc15\mingw64\bin"
set "BUILD_TOOLS=C:\toolchains\mingw64\bin"
"%BUILD_TOOLS%\cmake.exe" -S . -B build-gcc15 -G Ninja ^
  -DCMAKE_BUILD_TYPE=Release -DENABLE_WIN81_COMPAT=ON -DBINARY_LINK_TYPE=dlopen ^
  "-DCMAKE_MAKE_PROGRAM=%BUILD_TOOLS%\ninja.exe" ^
  "-DCMAKE_C_COMPILER=%GCC15%\gcc.exe" ^
  "-DCMAKE_CXX_COMPILER=%GCC15%\g++.exe" ^
  "-DCMAKE_RC_COMPILER=%GCC15%\windres.exe"
"%BUILD_TOOLS%\cmake.exe" --build build-gcc15 --target fastfetch
build-gcc15\fastfetch.exe --version
```

`ENABLE_WIN81_COMPAT` keeps its upstream option name and enables the legacy Windows target in this fork. For the I/O regression tests, configure with `-DBUILD_TESTS=ON`, build the `fastfetch-test-overlapped` and `fastfetch-test-networking` targets, then run `ctest --test-dir build-gcc15 -R "test-(overlapped|networking)$" --output-on-failure` using the same CMake installation.

### Windows 7 compatibility patches

- Resolve newer D3DKMT enumeration entry points at runtime. On Windows 7, enumerate with DXGI 1.1, deduplicate by adapter LUID, and query matching legacy D3DKMT display adapters for WDDM and PCI information when available.
- Resolve `GetOverlappedResultEx` at runtime. On Windows 7, use the native event wait and `GetOverlappedResult` for networking and HID reads. A timeout or alertable interruption is not a successful I/O operation; pending I/O is cancelled and drained before the request buffers are released.
- Use Windows 7-compatible architecture and display queries, load Classic Bluetooth APIs from `bthprops.cpl` when needed, and fall back to the active power plan when the newer power-overlay API is absent.
- Declare Windows 7 compatibility in the application manifest. Keep the DPI settings and newer-Windows options while preventing GCC from injecting a second manifest.

## License and credits

Fastfetch is distributed under the [MIT License](LICENSE).

- Copyright (c) 2021–2023 Linus Dierheimer
- Copyright (c) 2022–2026 Carter Li

Thanks to the [upstream Fastfetch contributors](https://github.com/fastfetch-cli/fastfetch/graphs/contributors). Third-party components retain their own notices. The optional embedded PawnIO IntelMSR module is LGPL-2.1-or-later; its corresponding source is provided alongside the release as `pawnio-modules-0.2.12-source.zip`. No PawnIO driver is bundled or required for normal execution.
