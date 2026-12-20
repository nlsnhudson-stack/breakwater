$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$dest=Join-Path $PSScriptRoot 'App'
New-Item -ItemType Directory -Force -Path $dest | Out-Null
Copy-Item node_modules/electron/dist/* -Destination $dest -Recurse -Force
Move-Item -LiteralPath "$dest/electron.exe" -Destination "$dest/Breakwater Studio.exe" -Force
New-Item -ItemType Directory -Force "$dest/resources/app" | Out-Null
'{"name":"breakwater-studio","productName":"Breakwater Studio","version":"0.5.0","main":"launch.cjs"}' | Set-Content -LiteralPath "$dest/resources/app/package.json" -Encoding ascii
"require('../../../main.cjs')" | Set-Content -LiteralPath "$dest/resources/app/launch.cjs" -Encoding ascii
$shortcut=(New-Object -ComObject WScript.Shell).CreateShortcut("$PSScriptRoot\Breakwater Studio.lnk")
$shortcut.TargetPath="$dest\Breakwater Studio.exe"
$shortcut.WorkingDirectory=$PSScriptRoot
$shortcut.Description='Breakwater Studio | Independent asset editor'
$shortcut.Save()
