param([Parameter(Mandatory=$true)][string]$GameDirectory)
$ErrorActionPreference='Stop'
if(Get-Process -Name eurotrucks2 -ErrorAction SilentlyContinue){throw 'Close ETS2 completely first.'}
$exe=Join-Path $GameDirectory 'bin\win_x64\eurotrucks2.exe'
if(!(Test-Path -LiteralPath $exe)){throw 'Invalid ETS2 installation directory.'}
$pluginDir=Join-Path $GameDirectory 'bin\win_x64\plugins'
New-Item -ItemType Directory -Path $pluginDir -Force | Out-Null
$target=Join-Path $pluginDir 'cab_steering_assist.dll'
if(Test-Path -LiteralPath $target){
    $archive=Join-Path $PSScriptRoot ('backups\'+(Get-Date -Format yyyyMMdd-HHmmss))
    New-Item -ItemType Directory -Path $archive -Force | Out-Null
    Copy-Item -LiteralPath $target -Destination $archive
}
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'dist\cab_steering_assist.dll') -Destination $target -Force
$ini=Join-Path $pluginDir 'cab_steering_assist.ini'
if(!(Test-Path -LiteralPath $ini)){Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'cab_steering_assist.ini') -Destination $ini}
Write-Output 'Installed Cab Steering Assist. Existing INI preserved; profile not modified.'
