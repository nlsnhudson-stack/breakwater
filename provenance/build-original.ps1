param([string]$Name="Breakwater-London",[string]$Unit="london.cpp")
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$tc='C:\Users\Camp\AppData\Local\Android\Sdk\ndk\27.1.12297006\toolchains\llvm\prebuilt\windows-x86_64\bin'
New-Item -ItemType Directory -Force obj,run,traces|Out-Null
# Rebuild from the native asset inputs. No previous release is required.
$refresh=!(Test-Path 'run/london.bin')
foreach($pair in @(@('london','map'),@('terrain','terrain'),@('detail','detail'),@('actors','actors'),@('planes','planes'),@('weather','weather'),@('streets','streets'),@('life','bake-life'))){
 if($refresh -or !(Test-Path "run/$($pair[0]).bin")){
  & node "$($pair[1]).cjs"
  if($LASTEXITCODE){throw "asset $($pair[0])"}
 }
}
Copy-Item -LiteralPath assets/coach.bin -Destination run/coach.bin -Force
if($refresh -or !(Test-Path shops.inc)){& node directory.cjs;if($LASTEXITCODE){throw 'directory'}}
New-Item -ItemType Directory -Force run/fonts|Out-Null
Copy-Item assets/fonts/*.ttf,assets/fonts/*.txt -Destination run/fonts -Force
$lib=@{
 kernel32='ExitProcess VirtualAlloc VirtualFree GetCommandLineA CreateFileA GetFileSize ReadFile WriteFile CloseHandle GetModuleHandleA GetModuleFileNameA SetCurrentDirectoryA LoadLibraryA GetProcAddress QueryPerformanceCounter QueryPerformanceFrequency GetLastError CreateThread WaitForSingleObject SetEvent CreateEventA SwitchToThread Sleep GetCurrentThreadId GetCurrentProcessId GetSystemInfo FlushFileBuffers MoveFileExA'
 user32='RegisterClassA CreateWindowExA DefWindowProcA ShowWindow DestroyWindow GetDC ReleaseDC LoadCursorA PeekMessageA TranslateMessage DispatchMessageA GetClientRect GetSystemMetrics GetAsyncKeyState GetCursorPos ScreenToClient GetForegroundWindow SetProcessDPIAware SetWindowTextA SetWindowLongPtrA SetWindowPos AdjustWindowRect ClientToScreen GetKeyState'
 gdi32='ChoosePixelFormat SetPixelFormat SwapBuffers CreateFontA SelectObject DeleteObject'
 opengl32='wglCreateContext wglDeleteContext wglMakeCurrent wglGetProcAddress wglUseFontBitmapsA glFinish glFlush glReadPixels glGetString glGetError glViewport glDisable glEnable glBindTexture glColor4f glBegin glEnd glVertex2f glMatrixMode glLoadIdentity glOrtho glRasterPos2f glListBase glCallLists glGenLists glBlendFunc glScissor glClear glClearColor glGetIntegerv'
 msvcrt='sinf cosf tanf atan2f powf floorf ceilf fmodf expf logf sqrtf atan2 sin cos sqrt sprintf vsprintf sscanf _snprintf atoi atof strlen strcmp strstr strncpy strcpy memcpy memset memmove memcmp qsort rand srand abs'
}
$libs=@()
foreach($k in $lib.Keys){
 $f="obj/$k.def";$o="obj/$k.lib";$body="LIBRARY $k.dll" + [Environment]::NewLine + 'EXPORTS' + [Environment]::NewLine + ($lib[$k].Split(" ") -join [Environment]::NewLine)
 if(!(Test-Path $o) -or (Get-Content $f -Raw).Trim() -ne $body){
  Set-Content $f $body -Encoding ascii
  & "$tc\ld.lld.exe" -flavor link /lib /machine:x64 "/def:$f" "/out:$o"
  if($LASTEXITCODE){throw 'import'}
 }
 $libs+=$o
}
& "$tc\clang++.exe" --target=x86_64-pc-windows-msvc -std=c++17 -O3 -ffreestanding -fno-builtin -ffp-contract=off -fno-stack-protector -fno-exceptions -fno-rtti -fno-math-errno -mno-stack-arg-probe "-msse4.1" -c "$Unit" -o "obj/$Name.obj"
if($LASTEXITCODE){throw 'compile'}
& "$tc\ld.lld.exe" -flavor link /entry:mainCRTStartup /subsystem:windows /machine:x64 /nodefaultlib /opt:ref /opt:icf /stack:16777216,16777216 /dynamicbase /nxcompat "/out:run/$Name.exe" "obj/$Name.obj" @libs
if($LASTEXITCODE){throw 'link'}
Get-Item "run/$Name.exe" |Format-Table Name,Length,LastWriteTime

