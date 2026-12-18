# Build Mouse & Keyboard Steering (ETS2 / ATS)

**English** | [Русский](BUILDING.ru.md)

The source tree includes MinHook 1.3.4 and the SCS SDK 1.17 headers.
The tested toolchain is Clang 20.1.3 with MinGW headers and libraries from Windhawk,
on Windows x64. MSVC builds have not been tested.

```powershell
./build.ps1
# Or specify the directory containing clang++.exe and clang-20.exe:
./build.ps1 -CompilerRoot 'C:\path\to\compiler\bin'
```

The script compiles the DLL, runs calculation/configuration checks and writes the
results to `dist`. It does not install the plugin or modify game profiles.
Compiler file-prefix mapping replaces the project's absolute source paths in
newly compiled binaries with relative paths.

The plugin supports only the executable hash listed in [README.en.md](README.en.md).

Licenses: [project](LICENSE.txt), [MinHook](MINHOOK-LICENSE.txt), [SCS SDK](SCS-SDK-LICENSE.txt).

For the 1.0 menu, run `./build.ps1 -UiChecks` to exercise the DX11 WARP renderer and generate English/Russian previews. See [developer notes](DEVELOPMENT.md).
