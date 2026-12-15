# Standalone road test. Compiles a private, windowless CPU executable,
# writes only to native/obj and native/traces. No game assets are loaded.
param([string]$ToolchainBin=$env:BREAKWATER_LLVM_BIN)
$ErrorActionPreference='Stop'
if (!$ToolchainBin) {
 $ToolchainBin="$env:LOCALAPPDATA\Android\Sdk\ndk\27.1.12297006\toolchains\llvm\prebuilt\windows-x86_64\bin"
}
$cc=Join-Path $ToolchainBin 'clang++.exe'
$linker=Join-Path $ToolchainBin 'ld.lld.exe'
if (!(Test-Path -LiteralPath $cc) -or !(Test-Path -LiteralPath $linker)) {
 throw 'Set BREAKWATER_LLVM_BIN to the LLVM bin directory in Android NDK r27b.'
}
$native=(Resolve-Path -LiteralPath "$PSScriptRoot/../native").Path
$work=(New-Item -ItemType Directory -Force -Path "$native/obj/havenRoadCPU").FullName
$traces=(New-Item -ItemType Directory -Force -Path "$native/traces").FullName
Push-Location $work
try {
 # Resolve the same platform imports as build.ps1 without running the
 # game or its asset pipeline. Unused code is removed by the linker.
 $imports=@{}
 foreach($line in Get-Content -LiteralPath "$native/build.ps1"){
  if($line -match "^\s*(kernel32|msvcrt|gdi32|opengl32|user32)='([a-zA-Z0-9_ ]+)'\s*$"){
   $imports[$Matches[1]]=$Matches[2]
  }
 }
 if ($imports.Count -ne 5) { throw 'Missing native import definitions' }
 foreach ($name in $imports.Keys) {
  @("LIBRARY $name.dll", 'EXPORTS') + $imports[$name].Split(' ') | Set-Content -Encoding ascii "$name.def"
  & $linker -flavor link /lib /machine:x64 "/def:$name.def" "/out:$name.lib"
  if ($LASTEXITCODE) { throw "Unable to build $name imports" }
 }
 & $cc --target=x86_64-pc-windows-msvc -std=c++17 -O2 "-I$native" -ffunction-sections -ffreestanding -fno-builtin -ffp-contract=off -fno-stack-protector -fno-exceptions -fno-rtti -fno-math-errno -mno-stack-arg-probe "-msse4.1" -c "$PSScriptRoot/haven-roads.cpp" -o roads.obj
 if ($LASTEXITCODE) { throw 'Unable to compile the road scan' }
 & $linker -flavor link /entry:mainCRTStartup /subsystem:windows /machine:x64 /nodefaultlib /opt:ref /opt:icf /stack:16777216,16777216 /dynamicbase /nxcompat /out:roads.exe roads.obj msvcrt.lib user32.lib gdi32.lib kernel32.lib opengl32.lib
 if ($LASTEXITCODE) { throw 'Unable to link the road scan' }
 $peImports=& "$ToolchainBin/llvm-readobj.exe" --coff-imports roads.exe
 if ($LASTEXITCODE -or ($peImports -match 'Name: (user32|gdi32|opengl32)\.dll')) {
  throw 'Unexpected dependency on a window or graphics library'
 }
 $proc=Start-Process -FilePath "$work/roads.exe" -WorkingDirectory $work -WindowStyle Hidden -Wait -PassThru
 $log="$traces/haven-roads-cpu.log"
 Copy-Item -LiteralPath "$work/haven-roads-cpu.log" -Destination $log -Force
 Get-Content -LiteralPath $log
 if ($proc.ExitCode -or (Get-Content -LiteralPath $log -Tail 1) -ne 'HAVEN ROADS CPU PASS') {
  throw "Road scan failed. Details in $log"
 }
} finally { Pop-Location }
