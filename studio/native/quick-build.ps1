param(
 [string]$Name="Breakwater-London",
 [string]$Unit="london.cpp",
 [string]$ToolchainBin=$env:BREAKWATER_LLVM_BIN,
 [switch]$RebuildAssets
)
$ErrorActionPreference='Stop'
Push-Location $PSScriptRoot
try {
if(!$IsWindows){throw 'This build script produces Windows x64 binaries and currently requires Windows. See BUILD.md.'}
if(!(Get-Command node -ErrorAction SilentlyContinue)){throw 'Install Node.js and put node on PATH. See BUILD.md.'}
$candidates=@($ToolchainBin)
foreach($sdk in @($env:ANDROID_SDK_ROOT,$env:ANDROID_HOME,"$env:LOCALAPPDATA\Android\Sdk")){
 if($sdk){$candidates+=Join-Path $sdk 'ndk\27.1.12297006\toolchains\llvm\prebuilt\windows-x86_64\bin'}
}
if($env:ANDROID_NDK_HOME){$candidates+=Join-Path $env:ANDROID_NDK_HOME 'toolchains\llvm\prebuilt\windows-x86_64\bin'}
$tc=$candidates|Where-Object {$_ -and (Test-Path -LiteralPath (Join-Path $_ 'clang++.exe')) -and (Test-Path -LiteralPath (Join-Path $_ 'ld.lld.exe'))}|Select-Object -First 1
if(!$tc){throw 'LLVM tools not found. Install Android NDK r27b, or set BREAKWATER_LLVM_BIN to its LLVM bin folder. See BUILD.md.'}
& node "$PSScriptRoot\..\tools\prepare-assets.cjs"
if($LASTEXITCODE){throw 'asset input preparation'}
New-Item -ItemType Directory -Force obj,run,traces|Out-Null
& node ../tools/skipton.cjs
if($LASTEXITCODE){throw 'Skipton asset preparation'}
# Rebuild from the native asset inputs. No previous release is required.
$refresh=$RebuildAssets -or !(Test-Path 'run/london.bin')
foreach($pair in @(@('london','map'),@('terrain','terrain'),@('detail','detail'),@('actors','actors'),@('planes','planes'),@('weather','weather'),@('streets','streets'),@('life','bake-life'))){
 if($refresh -or !(Test-Path "run/$($pair[0]).bin")){
  & node "$($pair[1]).cjs"
  if($LASTEXITCODE){throw "asset $($pair[0])"}
 }
}
Copy-Item -LiteralPath assets/coach.bin -Destination run/coach.bin -Force
if($refresh -or !(Test-Path shops.inc)){& node directory.cjs;if($LASTEXITCODE){throw 'directory'}}
New-Item -ItemType Directory -Force run/fonts|Out-Null
Get-ChildItem assets/fonts/*.ttf,assets/fonts/*.txt | ForEach-Object {
 $dest=Join-Path 'run/fonts' $_.Name
 if(!(Test-Path -LiteralPath $dest) -or (Get-FileHash -LiteralPath $dest).Hash -ne (Get-FileHash -LiteralPath $_.FullName).Hash){
  Copy-Item -LiteralPath $_.FullName -Destination $dest -Force
 }
}
$lib=@{
 kernel32='ExitProcess VirtualAlloc VirtualFree GetCommandLineA CreateFileA SetFilePointer GetFileSize ReadFile WriteFile CloseHandle GetModuleHandleA GetModuleFileNameA SetCurrentDirectoryA LoadLibraryA GetProcAddress QueryPerformanceCounter QueryPerformanceFrequency GetLastError CreateThread WaitForSingleObject SetEvent CreateEventA SwitchToThread Sleep GetCurrentThreadId GetCurrentProcessId GetSystemInfo FlushFileBuffers MoveFileExA'
 user32='ShowCursor SetCursorPos RegisterClassA CreateWindowExA DefWindowProcA ShowWindow DestroyWindow GetDC ReleaseDC LoadCursorA PeekMessageA TranslateMessage DispatchMessageA GetClientRect GetSystemMetrics GetAsyncKeyState GetCursorPos ScreenToClient GetForegroundWindow SetProcessDPIAware SetWindowTextA SetWindowLongPtrA SetWindowPos AdjustWindowRect ClientToScreen GetKeyState'
 gdi32='ChoosePixelFormat SetPixelFormat SwapBuffers CreateFontA SelectObject DeleteObject'
 opengl32='wglCreateContext wglDeleteContext wglMakeCurrent wglGetProcAddress wglUseFontBitmapsA glFinish glFlush glReadPixels glGetString glGetError glViewport glDisable glEnable glBindTexture glColor4f glBegin glEnd glVertex2f glMatrixMode glLoadIdentity glOrtho glRasterPos2f glListBase glCallLists glGenLists glBlendFunc glScissor glClear glClearColor glGetIntegerv'
 msvcrt='sinf cosf tanf atan2f powf floorf ceilf fmodf expf logf sqrtf atan2 sin cos sqrt sprintf vsprintf sscanf _snprintf atoi atof strlen strcmp strstr strncpy strcpy memcpy memset memmove memcmp qsort rand srand abs'
}
$libs=@()
# The original script used unordered hashtable keys. Pin the import-library
# order from each published 0.7 executable so clean builds have stable layouts.
$libOrder=@('msvcrt','user32','gdi32','kernel32','opengl32')
if([IO.Path]::GetFileName($Unit) -eq 'test06.cpp'){$libOrder=@('user32','gdi32','opengl32','msvcrt','kernel32')}
foreach($k in $libOrder){
 $f="obj/$k.def";$o="obj/$k.lib";$body="LIBRARY $k.dll" + [Environment]::NewLine + 'EXPORTS' + [Environment]::NewLine + ($lib[$k].Split(" ") -join [Environment]::NewLine)
 if(!(Test-Path $o) -or (Get-Content $f -Raw).Trim() -ne $body){
  Set-Content $f $body -Encoding ascii
  & "$tc\ld.lld.exe" -flavor link /lib /machine:x64 "/def:$f" "/out:$o"
  if($LASTEXITCODE){throw 'import'}
 }
 $libs+=$o
}
& "$tc\clang++.exe" --target=x86_64-pc-windows-msvc -std=c++17 -O2 -ffreestanding -fno-builtin -ffp-contract=off -fno-stack-protector -fno-exceptions -fno-rtti -fno-math-errno -mno-stack-arg-probe "-msse4.1" -c "$Unit" -o "obj/$Name.obj"
if($LASTEXITCODE){throw 'compile'}
& "$tc\ld.lld.exe" -flavor link /entry:mainCRTStartup /subsystem:windows /machine:x64 /nodefaultlib /opt:ref /opt:icf /stack:16777216,16777216 /dynamicbase /nxcompat "/out:run/$Name.exe" "obj/$Name.obj" @libs
if($LASTEXITCODE){throw 'link'}
Get-Item "run/$Name.exe" |Format-Table Name,Length,LastWriteTime
Copy-Item -LiteralPath Native07.txt -Destination run/Native07.txt -Force
Copy-Item -LiteralPath assets/roads/ROAD-SOURCES.md -Destination run/ROAD-SOURCES.md -Force
} finally {
 Pop-Location
}


