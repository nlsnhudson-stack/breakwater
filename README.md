# Breakwater London

Source and downloads for Breakwater London, the standalone Windows x64 destruction sandbox.

## Download and play

1. Open [Releases](https://github.com/nlsnhudson-stack/breakwater/releases).
2. Download `Breakwater-London-Native-0.7-Windows-x64.zip` from the release assets.
3. Extract the entire ZIP into a writable folder.
4. Open `Breakwater-London.exe`. Keep the nine `.bin` files and `fonts` folder beside it.

The native engine is included; no separate Godot or development tools are needed. A graphics driver supporting OpenGL 4.3 is required. This preview has not been tested on other people's PCs.

Read `Native07.txt` in the download for controls, controllers, local split screen, saving and replay. Saves are written beside the executable. `SHA256SUMS.txt` accompanies the download for integrity checks.

This repository and its release downloads are public. No GitHub sign-in is required to download the game.

## Source and build

The complete native engine/game source is in [`native/`](native/), including the renderer and embedded GLSL shaders, destruction physics, vehicles, aircraft, audio, controls, save/replay systems, test code and asset converters.

All asset build inputs are included in the checkout. Large binary inputs are losslessly compressed in Git and expanded automatically by the build. There are no Git LFS downloads or dependencies on another project folder.

Read **[BUILD.md](BUILD.md)** for tool installation, clean build commands, asset regeneration and verification. Start with **[ENGINE.md](ENGINE.md)** for a source map. The baseline matches the published Native 0.7 build from 14 December 2026; provenance and rebuild evidence are in [`provenance/`](provenance/).

## Credits

Contains OS data © Crown copyright and database right 2026, provided under the [Open Government Licence v3.0](https://www.nationalarchives.gov.uk/doc/open-government-licence/version/3/). The download includes `ROAD-SOURCES.md` with source details.

Barlow and IBM Plex fonts are included with their copyright and licence notices in `fonts/`.
