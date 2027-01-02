# Frame time and repeatable benchmarks

Separate simulation and drawing. Record revision, scene, resolution, camera, run count, median, lows and visual trade-offs. Compare the same settings.

29 Dec 2026, UNFINISHED.md. Hybrid tower 81.2 FPS median across three runs, 55 low. Separate 4K timing comparison about 76 versus 80 FPS with the accepted 55 ms cap. F033 and F037 at 3840 × 2054 reached 17.3 and 18.4 FPS. These are historical results.

`node tools/engine.mjs check "speed --fixed-tower --long=32 --drive-bank --overhead"`

For the A380 office approach use `node tools/engine.mjs check "speed --a380-offices --timings" --wide=3840 --high=2054 --lines=2054`. The AIR rows show sweep, loose parts and hull work per tick. The last line compares aircraft and camera heights to the ground separately.

Drawing the cabins of sound planes at the airport changed the frame from 1.10 to 1.01 ms, 1.86 to 1.80 ms and 1.20 to 1.24 ms at three places (480 × 270, 1 January 2027). Repeat with `node tools/engine.mjs check "crew --crew-cost"`.

One build gave 75 or 99 frames a second by where the wreck stopped (2 January 2027). Compare only runs with the same "plane 0 down at" line in speed.log.

Frightened people in a wrecked tower each felt about for something to hold every few ticks, up to fourteen rays a go. With 460 of them over 110,000 pieces that took the people step to 11.4 ms and the late crash to 30 frames a second. A few now search in any one tick and a miss waits over a second, which brought the step to about 2 ms and the late crash to about 90, with the wreck in the same place (2 January 2027). Repeat with `node tools/engine.mjs check "speed --timings --lines=1440" --wide=3840 --high=2160`.

The street people overhaul moved the crowd step from 0.11 to 0.13 ms a tick over four streets (2 January 2027). Repeat with `node tools/engine.mjs check manner`.

Hudson Land after its rebuild, packed, runs at about 257 frames a second on Main Street, 278 from the air and 306 as the coaster falls, at 1440 lines (2 January 2027). The smaller park before it ran at about 295. Repeat with `check "park --frames"`.

Earlier runs: [history/performance-2027-01-01.md](history/performance-2027-01-01.md).

- Start: native/speed_checks.inc:fixedTower native/speed_checks.inc:run tools/tower-compare.mjs OPTIMISATION-IMPROVEMENTS-LATER.md
- Match: speed* monitor*
- Find: fps speed lag optimisation optimization profiling
- Related: destruction rendering aircraft
- Engine: speed
- Tests: -
