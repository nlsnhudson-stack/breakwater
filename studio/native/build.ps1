# Build the engine. Makes native/run ready for Breakwater Studio and for
# tools/make-game.mjs:   ./build.ps1          about a minute
#                        ./build.ps1 -Quick   sooner, for trying a change
# -Source is a folder with another copy of the code (tools/engine.mjs).
param(
 [string]$Name='StudioFleet06',
 [string]$ToolchainBin=$env:BREAKWATER_LLVM_BIN,
 [string]$Source=$PSScriptRoot,
 [switch]$Quick
)
$ErrorActionPreference='Stop'
Push-Location $PSScriptRoot
try {
if($env:OS -ne 'Windows_NT'){throw 'The engine builds on Windows only. See BUILD.md.'}
if(!(Get-Command node -ErrorAction SilentlyContinue)){throw 'Install Node.js and put node on PATH. See BUILD.md.'}
$candidates=@($ToolchainBin)
foreach($sdk in @($env:ANDROID_SDK_ROOT,$env:ANDROID_HOME,"$env:LOCALAPPDATA\Android\Sdk")){
 if($sdk){$candidates+=Join-Path $sdk 'ndk\27.1.12297006\toolchains\llvm\prebuilt\windows-x86_64\bin'}
}
if($env:ANDROID_NDK_HOME){$candidates+=Join-Path $env:ANDROID_NDK_HOME 'toolchains\llvm\prebuilt\windows-x86_64\bin'}
$tc=$candidates|Where-Object {$_ -and (Test-Path -LiteralPath (Join-Path $_ 'clang++.exe')) -and (Test-Path -LiteralPath (Join-Path $_ 'ld.lld.exe'))}|Select-Object -First 1
if(!$tc){throw 'LLVM tools not found. Install Android NDK r27b, or set BREAKWATER_LLVM_BIN to its LLVM bin folder. See BUILD.md.'}
New-Item -ItemType Directory -Force obj,run,run/fonts,traces|Out-Null
& node ../tools/unpack.mjs
if($LASTEXITCODE){throw 'unpacking the shared pictures and shapes'}
$lib=@{
 kernel32='WideCharToMultiByte ExitProcess VirtualAlloc VirtualFree GetCommandLineA CreateFileA SetFilePointer GetFileSize ReadFile WriteFile CloseHandle GetModuleHandleA GetModuleFileNameA SetCurrentDirectoryA LoadLibraryA GetProcAddress QueryPerformanceCounter QueryPerformanceFrequency GetLastError CreateThread WaitForSingleObject SetEvent CreateEventA SwitchToThread Sleep GetCurrentThreadId GetCurrentProcessId GetSystemInfo FlushFileBuffers MoveFileExA'
 user32='DialogBoxIndirectParamW EndDialog CreateWindowExW SendMessageW GetWindowTextW SetFocus SetTimer ShowCursor SetCursorPos RegisterClassA CreateWindowExA DefWindowProcA ShowWindow DestroyWindow GetDC ReleaseDC LoadCursorA PeekMessageA TranslateMessage DispatchMessageA GetClientRect GetSystemMetrics GetAsyncKeyState GetCursorPos ScreenToClient GetForegroundWindow SetProcessDPIAware SetWindowTextA SetWindowLongPtrA SetWindowPos AdjustWindowRect ClientToScreen GetKeyState'
 gdi32='ChoosePixelFormat SetPixelFormat SwapBuffers CreateFontA SelectObject DeleteObject'
 opengl32='wglCreateContext wglDeleteContext wglMakeCurrent wglGetProcAddress wglUseFontBitmapsA glFinish glFlush glReadPixels glGetString glGetError glViewport glDisable glEnable glBindTexture glColor4f glBegin glEnd glVertex2f glMatrixMode glLoadIdentity glOrtho glRasterPos2f glListBase glCallLists glGenLists glBlendFunc glScissor glClear glClearColor glGetIntegerv'
 msvcrt='sinf cosf tanf atan2f powf floorf ceilf fmodf expf logf sqrtf atan2 sin cos sqrt sprintf vsprintf sscanf _snprintf atoi atof strlen strcmp strstr strncpy strcpy memcpy memset memmove memcmp qsort rand srand abs'
}
$libs=@()
# A fixed order of libraries, so that every build is laid out the same.
$libOrder=@('msvcrt','user32','gdi32','kernel32','opengl32')
foreach($k in $libOrder){
 $f="obj/$k.def";$o="obj/$k.lib";$body="LIBRARY $k.dll" + [Environment]::NewLine + 'EXPORTS' + [Environment]::NewLine + ($lib[$k].Split(" ") -join [Environment]::NewLine)
 if(!(Test-Path $o) -or (Get-Content $f -Raw).Trim() -ne $body){
  Set-Content $f $body -Encoding ascii
  & "$tc\ld.lld.exe" -flavor link /lib /machine:x64 "/def:$f" "/out:$o"
  if($LASTEXITCODE){throw 'import'}
 }
 $libs+=$o
}
$level=if($Quick){'-O2'}else{'-O3'}
$object=Join-Path $PWD "obj/$Name.obj"
Push-Location $Source
try {& "$tc\clang++.exe" --target=x86_64-pc-windows-msvc -std=c++17 $level -ffreestanding -fno-builtin -ffp-contract=off -fno-stack-protector -fno-exceptions -fno-rtti -fno-math-errno -mno-stack-arg-probe "-msse4.1" -c breakwater.cpp -o $object} finally {Pop-Location}
if($LASTEXITCODE){throw 'compile'}
& "$tc\ld.lld.exe" -flavor link /entry:mainCRTStartup /subsystem:windows /machine:x64 /nodefaultlib /opt:ref /opt:icf /stack:16777216,16777216 /dynamicbase /nxcompat "/out:run/$Name.exe" "obj/$Name.obj" @libs
if($LASTEXITCODE){throw 'link'}
Get-Item "run/$Name.exe" |Format-Table Name,Length,LastWriteTime
# Studio draws its live picture with a copy, so a test run never closes it.
if($Name -eq 'StudioFleet06'){Copy-Item run/StudioFleet06.exe -Destination run/StudioViewport07.exe -Force}
} finally {
 Pop-Location
}
