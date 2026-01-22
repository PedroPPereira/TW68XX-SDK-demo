# TW68xx SDK demo (demo folder)

This folder contains the TW68xx SDK demo application (legacy MFC-based Windows application). The project was originally built with older Visual Studio toolsets (VS2010 era). The code in this repository has been modernized to build with Visual Studio 2022 (Platform Toolset `v143`) and can be built from the command line using `MSBuild`.

**What this code does**
- Provides a dialog-based demo application for the TW68xx capture SDK. It creates a GUI that initializes the TW68xx SDK (`TW68XX.dll`), presents configuration dialogs and controls capture/rendering pipelines.
- Core components: video capture / rendering initialization, dialog pages for channel/subdevice/configuration, AVI writer helper, and playback/audio utilities.

**Changes made to the original code**
The following compatibility and correctness fixes were applied to get this legacy project to build and run with modern MSVC/MFC:

- Fixed macro parsing in `TWSDK.h` (added missing spacing in `extern "C" __declspec(...)`), which resolved initial parser errors.
- Converted several virtual function return types from `bool` to `BOOL` to match MFC signatures (examples: `OnInitDialog()`, `InitInstance()`), and fixed corresponding implementations.
- Converted member variables used with `DDX_Check` from `bool` to `int` (examples: members in `ChannelPage.h`, `SubDevicePage.h`) because `DDX_Check` expects `int&`.
- Fixed duplicate/ambiguous method declarations in `AviWriter.h`/`AviWriter.cpp` (restored the overload that calls the simpler `Open()`), and made headers/implementations consistent.
- Removed corrupted code introduced during an earlier edit in `TW68XX.cpp` and restored a proper `ExitInstance()` implementation.
- Adjusted message handler signatures to match MFC expectations (for example `CopyToDlg::OnCommand` set to return `LRESULT`).
- Updated a few local variables to match member types (e.g., `bool` → `int` in some `SubDevicePage.cpp` methods to avoid unsafe comparisons).

These edits were intentionally minimal and targeted — focused on fixing the root causes (signature mismatches, DDX type issues, header/implementation mismatches) rather than broad refactors.

**Dependencies & compatibilities**
- Requires Microsoft Visual Studio with MFC support. The project has been retargeted to the `v143` toolset (Visual Studio 2022) and was built successfully with MSBuild from VS2022.
- Windows SDK (default used by VS2022) — MFC headers and Windows APIs are required.
- The native SDK DLL `TW68XX.dll` is required at runtime. In this workspace it is available under the SDK distribution (`bin\vc9\x86\TW68XX.dll`) and must be placed alongside the built executable (e.g. `demo\Release\TW68XX.dll`) for `LoadLibrary()` to succeed.

Compatibility notes:
- Platform: Win32 (x86) — the demo targets 32-bit Windows. Building for x64 will require verifying that `TW68XX.dll` and any other prebuilt binaries are available for x64 or rebuilding them accordingly.
- Toolset: Tested with `PlatformToolset=v143` (VS2022). The original code targeted older toolsets (v100). Some warnings about deprecated CRT functions (e.g. `sscanf`) remain; these are not fatal but can be resolved by using secure CRT variants (`sscanf_s`) or defining `_CRT_SECURE_NO_WARNINGS`.

**How to build (command line)**
1. Open a "Developer Command Prompt for VS 2022" or ensure the MSBuild path is available.
2. From the `demo` folder, run:

```powershell
& "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" TW68XX.sln /p:PlatformToolset=v143 /p:Configuration=Release /p:Platform=Win32
```

3. After build, copy TW68XX.dll, logo.bmp, and TW68XX.ini to the executable directory.


4. Run `Release\TW68XX.exe`.


