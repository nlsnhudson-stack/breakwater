# Breakwater London native 0.7

The desktop game and TEST use the same source and native assets. TEST adds logging. The double-decker build is tagged 07DECK. Regenerate planes.bin with node planes.cjs if reusing an older run directory.

From nativeLondon with PowerShell 7, Node and the Android NDK LLVM tools named in build.ps1, run

    ./build.ps1 Breakwater-London
    ./build.ps1 Breakwater-TEST test06.cpp

Build outputs go into run. They are separate from the installed game at ../../outputs/Breakwater-London-Native-0.7. Code in this folder and the assets folder are sufficient for a clean rebuild. The London road attribution is in assets/roads/ROAD-SOURCES.md. The active release manifest is in the 2026-12-14 breakwater-native-06-manager outputs folder.

Use --test --mute --width=1280 --height=720 with --deck06, --padtravel06, --paving06, --dense06, --settled06, --mobility06, --cinematic06, --verify, --wing06 or --extreme --short. Check profile.log and the exit code after each run. TEST also accepts --test --mute --tracecheck, which records 118 frames into its local TEST.log.

Use --persistence07 on the isolated test desktop to check repeated Santa circuits, distant sleigh rendering, both exit actions and bounded shutdown with a stalled audio worker. Santa remains on his existing map circuit without the former 720 metre draw cutoff. Both builds hide the window immediately on exit and close graphics before waiting for audio.

The single rollback ZIP in snapshots contains the pre-cinematic 0.6 game, matching source, logger modifications and package manifest. Its game subfolder contains both executables and all runtime assets. Current saves and session logs are separate from the archive.
