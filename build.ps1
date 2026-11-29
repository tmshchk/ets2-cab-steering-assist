param([string]$CompilerRoot='C:\Program Files\Windhawk\Compiler\bin')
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
& $compiler --target=x86_64-w64-windows-gnu -std=c++17 -O2 -Wall -Wextra -Werror $pathMap -shared -static-libgcc -static-libstdc++ "-I$PSScriptRoot\vendor\scs-sdk\include" (Join-Path $PSScriptRoot 'plugin.cpp') (Join-Path $PSScriptRoot 'exports.def') @objects -luser32 -lbcrypt -o (Join-Path $out 'cab_steering_assist.dll')
if($LASTEXITCODE -ne 0){throw 'DLL build failed'}
& $compiler --target=x86_64-w64-windows-gnu -std=c++17 -O2 -Wall -Wextra -Werror $pathMap -static-libgcc -static-libstdc++ (Join-Path $PSScriptRoot 'selftest.cpp') -o (Join-Path $out 'selftest.exe')
if($LASTEXITCODE -ne 0){throw 'Selftest build failed'}
& (Join-Path $out 'selftest.exe')
if($LASTEXITCODE -ne 0){throw 'Tests failed'}
foreach($name in @('cab_steering_assist.ini','README.md','LICENSE.txt','SCS-SDK-LICENSE.txt')) {
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot $name) -Destination $out -Force
}
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'vendor\minhook\LICENSE.txt') -Destination (Join-Path $out 'MINHOOK-LICENSE.txt') -Force
