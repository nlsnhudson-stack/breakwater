# Muse engine upgrades (branch muse/engine-upgrades)

Nelson approved editing/building. Cars untouched. No pre-fracture added.

## Changes
1. Dust-masking cinematic destruction
   - Puff event cap 8192 -> 32768 (native/city.inc MAX_EVENTS)
   - Burst history CAP 8192 -> 32768 (native/renderer.inc)
   - Dust smoke lifetime 1.22+1.75*strength -> 1.22+3.4*strength s, so dust
     lingers masking falling chunks and settled-rubble swap
   - crashFlash emits 10-36 extra haze plume puffs in a ring at break/landing
2. Persistent GPU city buffer
   - boxStream allocated once at MAX_DRAW (2.2M x 40B = 88MB GPU) in setupStreams
   - Per-eye update via glBufferSubData (new loader entry) instead of
     glBufferData realloc/orphan every frame. Still uploads visible range;
     true dirty-tile/GPU culling is next step, not claimed here.
3. Bloom/emissive
   - Finish pass: always-on multi-radius bright-pass halo (was dusk-only),
     stronger at dusk via skyState.w. Signs/windows/shops glow in daylight.

## Risks / unverified (Linux, no Windows build run)
- 88MB persistent GPU buffer allocation could fail on low-VRAM GPUs; check log/startup.
- BufferSubData into buffer still in use by prior eye may sync-stall on some drivers;
  measure split-screen fps vs baseline; if worse, double-buffer.
- Dust count 4x: CPU burst culling per eye grows; measure heavy collapse fps.
- Bloom thresholds may wash bright daylight scenes; judge screenshots dusk/day.
- GLSL/C++ not compiled here (Windows/NDK toolchain); snippet syntax checked only.

## Windows test
./native/build.ps1 ; ./native/build.ps1 Breakwater-TEST test06.cpp
Compare ordinary view, split-screen, heavy destruction separately (per ENGINE.md):
fps, submitted/overflow log, screenshots day/dusk, plane crash + building collapse dust.
