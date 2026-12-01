param([string]$CompilerRoot='C:\Program Files\Windhawk\Compiler\bin',[switch]$UiChecks)
$ErrorActionPreference='Stop'
$compiler=Join-Path $CompilerRoot 'clang++.exe'
$cCompiler=Join-Path $CompilerRoot 'clang-20.exe'
$out=Join-Path $PSScriptRoot 'dist'
$pathMap="-ffile-prefix-map=$PSScriptRoot=."
New-Item -ItemType Directory -Path $out -Force | Out-Null
$objects=@()
foreach($source in @('buffer.c','hook.c','trampoline.c','hde\hde64.c')) {
    $obj=Join-Path $out ([IO.Path]::GetFileNameWithoutExtension($source)+'.o')
    & $cCompiler --target=x86_64-w64-windows-gnu -std=c11 -O2 $pathMap -c (Join-Path $PSScriptRoot "vendor\minhook\src\$source") -o $obj
    if($LASTEXITCODE -ne 0){throw 'MinHook build failed'}
    $objects+=$obj
}
& $compiler --target=x86_64-w64-windows-gnu -std=c++17 -O2 -Wall -Wextra -Werror $pathMap -shared -static-libgcc -static-libstdc++ "-I$PSScriptRoot\vendor\scs-sdk\include" (Join-Path $PSScriptRoot 'plugin.cpp') (Join-Path $PSScriptRoot 'exports.def') @objects -luser32 -lgdi32 -lbcrypt -ld3d11 -ldxgi -ld3dcompiler -ldxguid -o (Join-Path $out 'cab_steering_assist.dll')
if($LASTEXITCODE -ne 0){throw 'DLL build failed'}
& $compiler --target=x86_64-w64-windows-gnu -std=c++17 -O2 -Wall -Wextra -Werror $pathMap -static-libgcc -static-libstdc++ (Join-Path $PSScriptRoot 'selftest.cpp') -o (Join-Path $out 'selftest.exe')
if($LASTEXITCODE -ne 0){throw 'Selftest build failed'}
& (Join-Path $out 'selftest.exe')
if($LASTEXITCODE -ne 0){throw 'Tests failed'}
if($UiChecks){
    & $compiler --target=x86_64-w64-windows-gnu -std=c++17 -O2 -Wall -Wextra -Werror $pathMap -static-libgcc -static-libstdc++ "-I$PSScriptRoot\vendor\scs-sdk\include" (Join-Path $PSScriptRoot 'menu_input_test.cpp') @objects -luser32 -lgdi32 -lbcrypt -ld3d11 -ldxgi -ld3dcompiler -ldxguid -o (Join-Path $out 'menu_input_test.exe')
    if($LASTEXITCODE -ne 0){throw 'Menu input test build failed'}
    & $compiler --target=x86_64-w64-windows-gnu -std=c++17 -O2 -Wall -Wextra -Werror $pathMap -static-libgcc -static-libstdc++ (Join-Path $PSScriptRoot 'gpu_test.cpp') @objects -luser32 -lgdi32 -ld3d11 -ldxgi -ld3dcompiler -ldxguid -o (Join-Path $out 'gpu_test.exe')
    if($LASTEXITCODE -ne 0){throw 'GPU test build failed'}
    & $compiler --target=x86_64-w64-windows-gnu -std=c++17 -O2 -Wall -Wextra -Werror $pathMap -static-libgcc -static-libstdc++ (Join-Path $PSScriptRoot 'render_preview.cpp') -luser32 -lgdi32 -o (Join-Path $out 'render_preview.exe')
    if($LASTEXITCODE -ne 0){throw 'Preview build failed'}
    Push-Location $out
    try {
        & ./menu_input_test.exe
        if($LASTEXITCODE -ne 0){throw 'Menu input checks failed'}
        & ./gpu_test.exe
        if($LASTEXITCODE -ne 0){throw 'GPU checks failed'}
        & ./render_preview.exe
        if($LASTEXITCODE -ne 0){throw 'Preview rendering failed'}
    } finally {Pop-Location}
}
foreach($name in @('cab_steering_assist.ini','README.md','LICENSE.txt','SCS-SDK-LICENSE.txt')) {
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot $name) -Destination $out -Force
}
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'vendor\minhook\LICENSE.txt') -Destination (Join-Path $out 'MINHOOK-LICENSE.txt') -Force
