$ErrorActionPreference='Stop'
$dist=Join-Path $PSScriptRoot 'dist'
$names=@('cab_steering_assist.dll','cab_steering_assist.ini','README.md','README.ru.md','LICENSE','MINHOOK-LICENSE.txt','SCS-SDK-LICENSE.txt')
$files=@($names | ForEach-Object { Join-Path $dist $_ })
foreach($file in $files){if(!(Test-Path -LiteralPath $file)){throw "Build first; missing: $file"}}
$output=Join-Path $PSScriptRoot 'Cab-Steering-Assist-v0.5.0-win64.zip'
Compress-Archive -LiteralPath $files -DestinationPath $output -Force
Get-FileHash -LiteralPath $output
