# Frame time and repeatable benchmarks

Separate simulation and drawing. Record revision, scene, resolution, camera, run count, median, lows and visual trade-offs. Compare the same settings.

29 Dec 2026, UNFINISHED.md. Hybrid tower 81.2 FPS median across three runs, 55 low. Separate 4K timing comparison about 76 versus 80 FPS with the accepted 55 ms cap. F033 and F037 at 3840 × 2054 reached 17.3 and 18.4 FPS. These are historical results.

`node tools/engine.mjs check "speed --fixed-tower --long=32 --drive-bank --overhead"`

For the A380 office approach use `node tools/engine.mjs check "speed --a380-offices --timings" --wide=3840 --high=2054 --lines=2054`. The AIR rows show sweep, loose parts and hull work per tick. The last line compares aircraft and camera heights to the ground separately.

1 January 2027, be1ceb0 with the office check. One 20-second run at 3840 × 2054 with full-height rendering recorded 1,552 frames, 32 FPS in the first second and 102 in the last. The 95th and 99th percentile frames took 21 and 37 ms. At second 2, sweep took 1.15 ms per tick, detached parts 1.19 ms and hull work 0.19 ms. The aircraft centre finished at 4.69 m and the camera at 30.57 m, both over ground at 0.11 m. The older F033, F037 and F047 saves failed to load.

The fixed tower drive used a 3840 × 2054 viewport and 1440 render lines. One run covered 42.10 m and climbed 7.60 m with a maximum step of 0.12 m and a maximum centre depth of 0.17 m. Searching for the furthest reachable point at each rubble lip reduced depth to 0.12 m but stopped the car after 27.38 m. Reverted that trial and repeated the original result.

Drawing the cabins of sound planes at the airport changed the frame from 1.10 to 1.01 ms, 1.86 to 1.80 ms and 1.20 to 1.24 ms at three places (480 × 270, 1 January 2027). Repeat with `node tools/engine.mjs check "crew --crew-cost"`.

One build gave 75 or 99 frames a second by where the wreck stopped (2 January 2027). Compare only runs with the same "plane 0 down at" line in speed.log.

Frightened people in a wrecked tower each felt about for something to hold every few ticks, up to fourteen rays a go. With 460 of them over 110,000 pieces that took the people step to 11.4 ms and the late crash to 30 frames a second. A few now search in any one tick and a miss waits over a second, which brought the step to about 2 ms and the late crash to about 90, with the wreck in the same place (2 January 2027). Repeat with `node tools/engine.mjs check "speed --timings --lines=1440" --wide=3840 --high=2160`.

The street people overhaul moved the crowd step from 0.11 to 0.13 ms a tick over four streets (2 January 2027). Repeat with `node tools/engine.mjs check manner`.

- Start: native/speed_checks.inc:fixedTower native/speed_checks.inc:run tools/tower-compare.mjs OPTIMISATION-IMPROVEMENTS-LATER.md
- Match: speed* monitor*
- Find: fps speed lag optimisation optimization profiling
- Related: destruction rendering aircraft
- Engine: speed
- Tests: -
