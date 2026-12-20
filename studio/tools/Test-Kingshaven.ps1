# Build an isolated test binary against the same import libraries as the release.
# All test saves, preferences and captures stay out of the player's directory.
param([string]$Options='--haven-review',[string]$Label='haven-review',[int]$Width=1920,[int]$Height=1080,[switch]$Build,[string]$Unit='london.cpp',[switch]$CompileOnly)
$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot/../native"
try {
 $qa=New-Item -Force -ItemType Directory obj/kingshavenQA
 foreach($n in 'london','weather','terrain','actors','planes','life','detail','streets','coach','skipton'){
  if(!(Test-Path "$qa/$n.bin")){New-Item -ItemType HardLink -Path "$qa/$n.bin" -Target "$PWD/run/$n.bin"|Out-Null}
 }
 if(!(Test-Path "$qa/fonts")){Copy-Item -Recurse run/fonts $qa}
 if($Build){
  $tc=$env:BREAKWATER_LLVM_BIN
  if(!$tc){$tc="$env:LOCALAPPDATA\Android\Sdk\ndk\27.1.12297006\toolchains\llvm\prebuilt\windows-x86_64\bin"}
  & "$tc/clang++.exe" --target=x86_64-pc-windows-msvc -std=c++17 -O3 -I. -ffreestanding -fno-builtin -ffp-contract=off -fno-stack-protector -fno-exceptions -fno-rtti -fno-math-errno -mno-stack-arg-probe "-msse4.1" -c "$Unit" -o obj/kingshaven.obj
  if($LASTEXITCODE){throw 'compile'}
  & "$tc/ld.lld.exe" -flavor link /entry:mainCRTStartup /subsystem:windows /machine:x64 /nodefaultlib /opt:ref /opt:icf /stack:16777216,16777216 /dynamicbase /nxcompat "/out:$qa/Breakwater-London.exe" obj/kingshaven.obj obj/msvcrt.lib obj/user32.lib obj/gdi32.lib obj/opengl32.lib obj/kernel32.lib
  if($LASTEXITCODE){throw 'link'}
 }
 if(!$CompileOnly){& ./Test-Native.ps1 -Dir "$qa" -Label $Label -Options $Options -Width $Width -Height $Height}
} finally {Pop-Location}
