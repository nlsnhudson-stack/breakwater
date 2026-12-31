# Frame time and repeatable benchmarks

Separate simulation and drawing. Record revision, scene, resolution, camera, run count, median, lows and visual trade-offs. Compare the same settings.

29 Dec 2026, UNFINISHED.md. Hybrid tower 81.2 FPS median across three runs, 55 low. Separate 4K timing comparison about 76 versus 80 FPS with the accepted 55 ms cap. F033 and F037 at 3840 × 2054 reached 17.3 and 18.4 FPS. These are historical results.

`node tools/engine.mjs check "speed --fixed-tower --long=32 --drive-bank --overhead"`

- Start: native/speed_checks.inc:fixedTower native/speed_checks.inc:run tools/tower-compare.mjs FRAME-DROPS.md OPTIMISATION-IMPROVEMENTS-LATER.md
- Match: speed* monitor*
- Find: fps speed lag optimisation optimization profiling
- Related: destruction rendering aircraft
- Engine: speed
- Tests: -
