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

## Round 3 (foundations integrated live, menu toggles, cars untouched)
Settings > Engine toggles, all default ON: Merge / Layers / GPU cull.
- 47536a8 greedy-merge live in submit path: Visibility06::mergeTasks compacts
  each task's selected rows after selectRows; a run becomes one marker
  instance only when every constituent was selected consecutively, all alive
  (runAlive), and none carries rotated pose/taper/joinery dressing. Otherwise
  individual rows (fallback). submit() decodes marker to merged Box Draw.
  Carve row IDs untouched; damage breaks runAlive so merged block never
  masks a wound. Toggle Merge06::enabled.
- 1fcbd2f building layers live in carve: new native/layers06.inc (shared by
  carve + clutter_houses aliases). affectedRadius scales by policy.bite
  (structure .82, opening 1.25, interior 1.3, street 1.2, vegetation 1.45),
  hardness06(row) scales by policy.hardness (structure 1.9, opening .45,
  interior .4), commit() ORs policy.keepCourses (brick skin), immune()
  honours permanent layer only (ground keeps existing slab/water rule so
  small low props stay carvable). Toggle Layers06::enabled restores old numbers.
- ebcd65d GPU culling live in renderer colour pass: compute frustum cull of
  submitted Draw stream per eye (channel by viewLeft), atomic append to
  per-eye output buffers, DrawElementsIndirect. Draw records copied as raw
  words (std430 vec3 layout != CPU Draw). Shadow passes keep CPU-ordered
  buffer (atomic append would break shadowEnd/wideEnd caster ranges).
  Compile failure auto-disables to CPU draw. Toggle GpuCull06::enabled.
  Extra VRAM: 2 x 88MB cull output buffers on top of 88MB boxStream.

## Round 3 evidence / risks / Windows test
- Evidence (Linux): full TU `g++ -std=c++17 -fsyntax-only -ffreestanding
  -fno-exceptions -fno-rtti -D__declspec(x)= london.cpp` clean (caught and
  fixed Details::Joinery06 namespace). Standalone layers policy test passed
  (classify skin/structure/opening/interior, toggle restores 1.0 scales).
  Merge marker/runAlive standalone test passed. Compute shader brace/paren
  balance only; no glslangValidator here, GLSL compile unverified.
- Risks: merge pop when one constituent drops by rank (whole run unmerges);
  merged instance count saving unknown until MERGE06 log + submitted counts
  compared toggle on/off. Layers change destruction feel/work accounting;
  structure much harder, interiors/glass much softer - judge collapse tests.
  GPU cull: colour-pass order becomes atomic (front-to-back lost, possible
  overdraw change), barrier/sync cost per eye, 176MB extra VRAM, indirect
  draw driver quirks. If fps worse or artefacts, Settings > Engine toggles
  isolate each system.
- Windows test: ./native/build.ps1. Measure fps + submitted/overflow with
  each toggle on/off separately: ordinary view, split-screen, heavy
  destruction (ENGINE.md). Screenshots: merged facades close/far, carve
  glass vs column vs interior, split-screen both eyes (GPU cull channels).

## Round 4 (14 Dec 2026 late)
- Tile streaming: detailed bubble <420m, far non-silhouette reach tightened x0.72, silhouette always; counters Stream06. Foundation-live (residency still resident; RAM-flat working set, not disk streaming).
- Wet/Thames: wet film to 145m, SSR to 300m stronger; interior shop spill wider/stronger; height/rain fog in haze.
- NPC/traffic: rank-faded density (npc_density06.inc), buses/signals longest reach.
- Fire: material flammability, persistent cells, charred rows, save/replay deterministic (fire06.inc).
- Audio: Fire kind + material layers in destruction mix.
- Save: BWC8 CRC footer, atomic tmp+rotate .bak, load bin then bak, legacy loads (save06.inc).
- Cars: semantic parts (wheels/doors/bonnet/boot/glass detach as debris), crumple, fuel/fire/explosion, arcade drift/weight transfer, blocky reimagined silhouettes, visible interior (cars06.inc + coach/motoring/actors/panel).
- Toggles Settings>Engine row2: Stream/Life/Fire/Cars/Save default on.
- Evidence: full TU g++ -fsyntax-only clean (1 pre-existing narrowing warning). Windows build/fps/visuals unverified.
- Test: build.ps1; toggles on/off fps ordinary/split/collapse; rain/dusk screenshots wet roads/Thames/interiors; ram cars (parts off, crumple, fire); burn wood vs brick; save, corrupt bin, load recovers bak; far skyline vs near detail pop.
