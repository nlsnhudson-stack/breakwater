# Work in progress

## British map access, Codex, 1 January 2027

<!-- topics: maps people -->
See docs/maps.md for the regional inspection. tools/map-audit.mjs and native/city_checks.inc flagged 183 door thresholds, 307 pavement stretches, 33 object origins and 41 sparse areas. The escalator, walk, spans, city and pilot commute checks passed on the separate pack. Reproduce the thatched cottage upstairs failures and test the two bus shelter approaches with moving NPCs first. Check detours, shop destinations, staffed seats and exits in live traffic before extending routines. Inspect remaining visual candidates on foot. The pack is uninstalled and save compatibility is outstanding.

## People pilot follow-up, Codex, 29 December 2026

<!-- topics: people maps vehicles -->
The clock, shifts, room response and staffed tower pilot are checked in source. See NPC-PLAN.md for the separate map pack and the commute check. In native/routines.inc, room_life.inc, paths.inc, crowd.inc and transit06.inc the four pilot residents have stable assignments, with injury and unsafe-place flags saved. The test follows one worker home in isolation and all four to lunch and back. It does not prove every combination of seats or a full commute in live traffic. Saved residents resume by schedule rather than from the exact point of an interrupted journey. The next route check is the morning trip with pedestrians and vehicles active. Check that traffic cannot block the pavement or an entrance before adding further households.

<!-- topics: people studio -->
Conversations use existing poses. The proposed two-person hand contacts in NPC-PLAN.md would need a choice about extending move-panel.mjs and moves.mjs. No paired editor is in this build. Tower staffing still uses the shared crowd limit. Test both split-screen views and a close fly-by before claiming every visible storey has seamless coverage.

## F033 and F037, Codex, 29 December 2026

<!-- topics: performance destruction -->
The standard tower now reaches a three-run median of 81.2 FPS with a 55 FPS low. The earlier release hold for the experimental rubble rules is superseded. The aircraft and shadow optimisations are retained. In native/sections.inc, heap.inc, heap_pieces.inc, street_bearings.inc and physics_contact.inc only major structural collapses use the older bulk pile rules. Small damage stays physical. F042 through F045 produced zero heap volume.

<!-- topics: aircraft performance physics -->
At 3840 × 2054 F033 still runs at 17.3 FPS and F037 at 18.4 FPS. Both saves already produced different damage hashes on the previous build. Simulation alone costs about 40 ms per frame. Next profile the full aircraft sweep and detached parts together in native/flight_contact.inc and flight_fragments.inc. Keep the exit impulses and check the real frame rate after each change.

<!-- topics: vehicles performance destruction -->
Reproduce the tower with node tools/engine.mjs check "speed --fixed-tower --long=32 --drive-bank --overhead" in studio. The driver rose 7.25 m with a maximum step of 0.13 m. The centre went up to 0.64 m below the sampled surface, so check tyre support on steep sections. The walking route stopped at surrounding obstacles. The approach in native/speed_checks.inc is diagnostic. The fixed camera may be occluded by neighbouring buildings. Local comparisons use node tools/tower-compare.mjs tower-live tower-hybrid and tower-base tower-hybrid.

## F050 and F056, Codex, 29 December 2026

<!-- topics: aircraft people -->
F050. In native/passengers.inc loose riders are moved back inside the local shell sooner. The dangling strands in native/cabin_rush.inc are narrow and steady. The Concorde hole check passed, but the exact passenger is absent when the save is replayed. Check a fresh damaged cockpit with people on board. If the arm and leg still show, inspect the belt and frozen body positions against the folded nose.

<!-- topics: vehicles destruction -->
F056. native/coach.inc rotates the car without shearing its body. native/street_suspension.inc samples shallow banks, native/street_ride.inc checks between the axles and native/game.inc limits forward travel at steep lips. Ride, cars and the fixed tower route passed. With the original tower timing the car climbed 7.44 m in steps of at most 0.12 m. The worst centre depth was 0.00 m. The fixed route camera is obstructed and the replay retains a steep saved pose. Check a fresh climb from beside the wheels, including the low edge. native/speed_checks.inc logs the worst depths.

## F054 and F055 partially fixed, Codex, 29 December 2026

<!-- topics: destruction performance -->
In native/sections.inc, sections released together on a storey of a building over 36 m tall share one start time. The timing reaches 55 ms at ten storeys above the first failure and stays there. Shorter buildings keep their previous timing. native/speed_checks.inc checks the delay and same-storey timing across 100 levels.

<!-- topics: performance destruction -->
The player accepted the earlier 4K result of about 76 FPS versus 80. The cause of the extra cost still needs profiling. Compare the wall and floor motion from overhead. Measure fracture and collision time separately, then try spreading preparation across frames and deferring expensive work until contact is imminent. Preserve the 55 ms limit and check for missed impacts, visible jumps and changes in debris. Repeat the fixed tower and real-time 4K speed runs before keeping an optimisation.