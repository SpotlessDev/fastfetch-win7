# Install Fastfetch for Windows 7 — Preview 1

**Release:** `v0.1.0-win7` • **Target:** Windows 7 SP1 x64

1. If you have not already done so, install the **Microsoft Universal C Runtime** for Windows 7 x64 from Microsoft ([KB2999226](https://support.microsoft.com/help/2999226)). Restart if prompted. This archive does not include any Microsoft system DLLs. If Windows reports a missing `api-ms-win-crt-*.dll` or `ucrtbase.dll`, use the Microsoft update rather than downloading individual DLLs.
2. Download `fastfetch-win7-x64.zip` and its `.sha256` file from [GitHub Releases](https://github.com/SpotlessDev/fastfetch-win7/releases). In Command Prompt, run `certutil -hashfile fastfetch-win7-x64.zip SHA256` in the download folder and compare the hash with the published value.
3. Extract the archive to a folder you control. Open Command Prompt in that folder and run:

   ```bat
   fastfetch.exe --version
   fastfetch.exe
   fastfetch.exe -s OS:CPU:GPU:Display --format json
   ```

4. Optionally add the extraction folder to your user `PATH`. To uninstall, remove that entry and delete the extracted files.

No compiler, compatibility shim, or optional hardware driver is required for normal startup. The program reports the upstream core version; `v0.1.0-win7` is the package version. See the [project README](https://github.com/SpotlessDev/fastfetch-win7) for verified features, build instructions, and limitations. The Fastfetch license is in `LICENSE`; bundled component notices are in `licenses/`.

The optional PawnIO IntelMSR module embedded in the executable is LGPL-2.1-or-later. Its complete corresponding module source is available as `pawnio-modules-0.2.12-source.zip` alongside the binary release. No PawnIO driver is included.
