# Fastfetch for Windows 7 — Preview 1

**Tag:** `v0.1.0-win7` · **Maintainer:** [SpotlessDev](https://github.com/SpotlessDev)

The first preview of [Fastfetch for Windows 7](https://github.com/SpotlessDev/fastfetch-win7) brings the [upstream Fastfetch](https://github.com/fastfetch-cli/fastfetch) CLI to **64-bit Windows 7 Service Pack 1**. It runs without a compatibility shim. Install the [Microsoft Universal C Runtime update (KB2999226)](https://support.microsoft.com/help/2999226) if the UCRT is not already present.

## Downloads

- **`fastfetch-win7-x64.zip`** (949,569 bytes): `fastfetch.exe`, installation instructions, MIT license, and third-party notices. No system DLLs or compiler runtimes are bundled.
- **`fastfetch-win7-x64.zip.sha256`**: checksum for the binary ZIP. SHA-256: `d9b717db48a520cb7c13b7ddf09dc6f76078683e0badf490d9a5095adcc77696`.
- **`pawnio-modules-0.2.12-source.zip`**: corresponding source for the optional LGPL-2.1-or-later IntelMSR resource embedded in Fastfetch. This is a separate source download, not needed to run Fastfetch. No PawnIO driver is included.

Extract the binary ZIP and run `fastfetch.exe` in Command Prompt. See `INSTALL.md` inside the ZIP for setup and checksum verification. The executable reports the upstream core version (`2.73.1-9`); the GitHub tag identifies this port release.

## Verified on Windows 7 SP1 x64

- Startup, `--version`, `--help`, default output, and individual hardware modules from a clean extraction with only Windows directories in `PATH`. The running process used the system UCRT and loaded no compiler or compatibility-shim DLLs.
- DXGI 1.1 GPU detection with WDDM 1.1 on an NVIDIA GeForce RTX 2060; Aero and Desktop Window Manager; two displays with resolution and refresh-rate reporting.
- Classic Bluetooth device and radio detection, active power profile, and network interface detection. Loopback HTTP succeeded and a refused connection reported an error.
- Both the networking and overlapped-I/O regression tests passed. The W7Forward scanner reported **327 resolved imports and 0 unresolved** on the extracted executable.

## Known limitations

- This is not full upstream feature parity. The newer Windows runtime path is retained but was not runtime-tested for this preview.
- Optional NVIDIA telemetry is limited by the older NVML exports on the tested Windows 7 driver. Temperature, GPU utilization, and VRAM usage were unavailable; adapter identification and VRAM totals worked.
- Physical gamepad detection and battery reads were not hardware-tested. Classic Bluetooth verification does not cover Bluetooth LE.
- OpenCL, Vulkan, and WinRT Media are omitted from this build. Codec returned no entries on the test system; that is not a statement about GPU codec capabilities. TPM and PowerAdapter did not work on the test system; Bootmgr requires privileges.

Fastfetch retains its [MIT license](LICENSE). Copyright (c) 2021–2023 Linus Dierheimer and (c) 2022–2026 Carter Li. See [README.md](README.md) for build steps and the Windows 7 patch overview.
