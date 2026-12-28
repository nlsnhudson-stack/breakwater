# Breakwater frame drops · 28 December 2026

British map, Ultra, 1440 internal lines, 3840 × 2160 output, uncapped. Ryzen 7 9700X and RX 9070 XT. Revision 726b8c9 before changes. The isolated speed test excludes the live audio update and HUD. The worker cap includes the caller. Four workers on this machine do not emulate a four-core CPU.

## Work agreed for this pass

- [x] 1. Stop blocking the render thread on completed visibility results.
- [x] 2. Reduce repeated geometry searches for grass.
- [x] 3. Reduce NPC route searches through static geometry.

## What we saw

First 16-worker capture and repeat with the same executable. The low is the fewest completed frames in a rolling second. Late means over 16.7 ms.

| Scene | FPS | Low | Worst ms | Late | Repeat worst ms |
|---|---:|---:|---:|---:|---:|
| Quiet street | 100 | 93 | 17 | 1/606 | 14 |
| Fast driving | 123 | 0 | 1179 | 3/756 | 15 |
| Low flight | 82 | 0 | 1527 | 7/704 | 60 |
| Tower hit | 49 | 12 | 810 | 283/777 | 72 |
| Shop hit | 70 | 46 | 57 | 175/849 | 31 |
| Emergency | 81 | 65 | 23 | 36/810 | 24 |
| New district | 180 | 165 | 92 | 2/722 | 92 |

- The driver spent 1495 ms in glGetBufferSubData during the first low flight. Its fence had passed. The repeat tower still lost 52 ms there. The underlying driver work is unknown. Delays can move between graphics calls.
- A district change spent 79 ms testing grass sites. Four workers took 100 ms, eight took 70 ms. More threads alone did not remove the hitch.
- On 238 slow tower frames with depth reads under 10 ms, pathfinding averaged 6.63 ms. Floor tests took 3.50 ms and clearance tests took 3.01 ms. The search already shares cells. Preserve search order, expiry and probe budgets.
- No foreground file reads in 19,068 measured frames. Page faults include soft faults. No proof of disk or memory bandwidth saturation.
- Driving through city traffic before testing low flight left live crash work running. Use a separate process for the drive. Separate cold and repeated runs.

## Later work

Consider visibility row selection (10.46 ms with four workers and 6.55 with eight at the emergency), aircraft body processing (8.29 ms on slow tower frames) and earlier map preparation during low flight. Preserve camera range, detail, population, destruction and simulation order. Do not sum overlapping CPU and GPU timers.

## Changes and checks

Same scenes, one process each, sixteen threads, first run after an update (a new executable name, so the driver has nothing kept). None of it changes what is drawn or what happens.

| Scene | Frames over 33 ms | Worst, once playing | Now over 33 ms | Now worst |
|---|---:|---:|---:|---:|
| Tower hit | 130 | 826 | 5 | 57 (the very first) |
| Shops and emergency | 8 | 621 | 2 | 95 (the very first) |
| Fast driving | 4 | 827 | 0 | under 33 |
| Street, low flight, new district | 9 | 1188 | 6 | 88 (the very first), then 46 |

| Tower, seconds 7 to 14 | Before, fps | Now, fps |
|---|---:|---:|
| 4 threads | 19 to 44 | 45 to 50 |
| 8 threads | 26 to 28 | 58 to 71 |
| 16 threads | 26 to 29 | 67 to 75 |

1. **Freezes.** The driver finishes compiling a shader the first time it draws, and again for each way it is used (blended, cut by a plane, into a shadow map). The wait shows up in whichever call comes next, which is why it looked like the visibility readback. `first_draw.inc` draws everything once, unseen, while loading. The readback is mapped as well (`sight_gpu.inc`), so it no longer waits. Loading takes 7 s longer on the first start after an update and 0.3 s on every other.
2. **Ground lookups** (grass, people, wheels). A question about one spot went through every row in a 12 m square, thousands in a dense street. `Patches` in `city.inc` keeps a list for each 1.5 m, made when first needed, up to 32 MB, then started afresh. Same rows, same order. With room for only 4 MB they were started afresh ten times in one crash, at the same speed.
3. **Route finding.** Not the static geometry after all: 95% of it was asking whether a wreck is in the way. With somebody still at the controls the wreck was not placed (`placeWrecks`), so all 800 parts were worked out again for each question, 6 us instead of 0.1. `Paths::run` places the wrecks first.
4. **The wreck in the tower.** It cuts about three times a frame, and each cut asked for railway lines nearby by going through nine whole pages of rows: 0.6 of the 0.8 ms. `track.inc` lists the rails of a page once. Wreck contact 5.9 to 1.4 ms a frame.

Checks: 757 lines of results from the crash, scene, gun and walk checks are the same before and after, and 82 of 83 pictures byte for byte; the other is off by at most 7 in 255. `engine.mjs check patches` compares both lookups with the long way (60,000 places, many threads, no room left; 5,796 places by rails, some torn up). In a live crash 133,655 route steps gave the same answer with the wreck placed and not.

Tried and not enough by itself: mapping the visibility readback. The freeze moved to another call (1,718 to 1,550 ms).

Not done: one five-minute run across the whole map. The scenes above were run one at a time.

Left: crowd alarms at 0.2 ms a cut, and choosing what to draw (4 ms), now the largest part of the slow frames.
