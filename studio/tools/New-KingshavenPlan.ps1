# Generate both map sheets and check connectivity from the native map data.
# Run after native/build.ps1 so the engine's import libraries are available.
param([string]$ToolchainBin=$env:BREAKWATER_LLVM_BIN)
$ErrorActionPreference='Stop'
$tc=$ToolchainBin
if(!$tc){$tc="$env:LOCALAPPDATA\Android\Sdk\ndk\27.1.12297006\toolchains\llvm\prebuilt\windows-x86_64\bin"}
Push-Location "$PSScriptRoot/../native"
try{
& "$tc/clang++.exe" --target=x86_64-pc-windows-msvc -std=c++17 -O1 -ffreestanding -fno-builtin -ffp-contract=off -fno-stack-protector -fno-exceptions -fno-rtti -fno-math-errno -mno-stack-arg-probe "-msse4.1" -I. -c ../tools/haven-atlas.cpp -o obj/haven-atlas.obj
if($LASTEXITCODE){throw 'Could not build the survey'}
& "$tc/ld.lld.exe" -flavor link /entry:mainCRTStartup /subsystem:console /machine:x64 /nodefaultlib /opt:ref /opt:icf /stack:16777216,16777216 /out:obj/haven-atlas.exe obj/haven-atlas.obj obj/msvcrt.lib obj/user32.lib obj/gdi32.lib obj/opengl32.lib obj/kernel32.lib;if($LASTEXITCODE){throw 'link'}
& ./obj/haven-atlas.exe --test
if($LASTEXITCODE){throw 'atlas'};
Copy-Item -LiteralPath obj/profile.log -Destination traces/haven-map-survey.log -Force
$log=Get-Content obj/profile.log -Raw
if($log -notmatch 'LINK anchors=21/21'){throw 'Disconnected anchor on the map'}
$log -split '\r?\n' | Where-Object {$_ -match 'DISTRICT|LINK|HAVEN total|HAVEN elevations'}
}finally{Pop-Location}
& "$PSScriptRoot/Draw-KingshavenPlan.ps1"
