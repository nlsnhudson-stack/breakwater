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

## Round 2 (all targeted improvements, cars untouched, no pre-fracture)
- d602b2b clutter/houses/landmarks/layers: native/clutter_houses.inc (1383 lines)
  procedural destructible street clutter, 12 English house archetypes, dense
  shared per-style interiors, parametric exterior variation (0 duplicates/20k
  synthetic owners), landmark bespoke interiors (Greggs/Tesco/market/pub/station),
  classifyLayer/carvePolicy. Harness: 3476 items, 0 placement violations.
- 5f9a4c1 renderer: occupancy-volume AO (96^3, 0.5m cells, 48m cube around
  camera, CPU rasterise throttled 0.5s/grid move, hemisphere taps, distance fade),
  area-light representative-point + penumbra softening, stronger normal bevel,
  material palette (roughness/metallic/reflective/emissive) + detail grain.
- 0b0f711 merge06 greedy-merge analysis preserving carve row IDs (merged draw
  only if all constituents alive; submit integration still needed to realise
  instance saving) + gpu_cull06 compute culling foundation (not yet wired into
  renderer; CPU fallback remains).
- City hook: ClutterHouses extra/append wired in loadCity so clutter becomes
  destructible Box rows. Carve layer policy remains advisory (include order:
  clutter after physics/carve; needs forward-declared policy struct to wire).

## Round 2 risks / Windows test
- Occupancy rasterise query cost + 96^3 upload/mipmap on grid moves; measure fps
  walking/driving across 24m grid boundaries, split-screen (two eyes share volume).
- AO strength .16/tap may over-darken interiors; judge screenshots day/dusk/indoors.
- Clutter yield on real data unknown: check London.log prepare counts/rejects,
  load ms, street fps; emit vs box-row double-draw check.
- House interior room-row assumption: roomCandidates log; if ~0, re-anchor.
- Merge/GPU-cull are foundations: no fps claim until submit/renderer integration.
