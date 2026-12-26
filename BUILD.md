# Build Breakwater

On 64-bit Windows, from a fresh copy of this repository.

## Tools

- [Node.js](https://nodejs.org/en/download) 24.
- **Android NDK r27b** (27.1.12297006), for its Clang and LLD compilers. Get the Windows archive from the [NDK downloads](https://github.com/android/ndk/wiki/Unsupported-Downloads), or install that version with the Android SDK Manager. It is only used as a compiler: what comes out is a Windows program.

Visual Studio and the Windows SDK are not needed.

## Steps

In PowerShell, from the top folder of the repository:

```powershell
cd studio
npm.cmd ci
$env:BREAKWATER_LLVM_BIN = 'D:\Tools\android-ndk-r27b\toolchains\llvm\prebuilt\windows-x86_64\bin'
./native/build.ps1
node tools/make-game.mjs "British map"
```

Change the third line to where your NDK is. It can be left out if the NDK is in the usual Android SDK folder, or if `ANDROID_NDK_HOME` points to it. If Windows will not run scripts, start with `Set-ExecutionPolicy -Scope Process Bypass`.

- `build.ps1` compiles the engine into `studio/native/run`. That is all Studio needs. `./native/build.ps1 -Quick` compiles sooner, for trying out a change.
- `make-game.mjs` builds the map and puts the whole game in `studio/game`. It needs about 12 GB of memory while it works, and about 1 GB of disk.
- `npm.cmd start` opens Studio. `./package-studio.ps1` makes it a program of its own, with a shortcut.

## Check it

```powershell
npm.cmd test
npm.cmd run smoke
```

The engine has its own checks, one for each part of the game. They run on a hidden desktop and write what they find to `studio/native/run/profile.log`. Run one at a time, after a map has been played or built from Studio once:

```powershell
./native/Test-Native.ps1 -Options "--map --map-people" -Width 1280 -Height 720
```

Others are `--map-traffic`, `--map-rail`, `--map-ships`, `--map-air`, `--map-crash`, `--map-hull`, `--map-dolls`, `--map-walk`, `--map-lift`, `--map-handling`, `--map-rescue` and `--map-sound`. The full list is where `breakwater.cpp` reads its options.
