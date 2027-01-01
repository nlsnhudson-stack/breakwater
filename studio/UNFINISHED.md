# Work in progress


## Aircraft passenger pilot, Codex, 1 January 2027

<!-- topics: aircraft people studio -->
See NPC-PLAN.md. In native/passengers.inc, native/cabin_*.inc and native/passenger_checks.inc the first routes follow cabin aisles and stairs, with direct supported crawls after a roll. Studio uses cabin-tools.mjs, air.mjs, moves.mjs, move-panel.mjs, editor.mjs, store.mjs, library/moves/Cabin files and tools/engine.mjs and tools/make-game.mjs. Checked Studio smoke, tests/cabin.test.mjs and related suites, riders --cabin-brain, riders, belts, deck, exit, holes and moves. Next capture a fresh occupied A380 and single-deck wreck and trace one person through a lost fitting, blocked door and breach with other passengers present. Remaining work includes routing around debris and fire, shared route reservations, sustained pull and hand alignment under load, calm aisle trips, crew checks, companion help and cost measurements. Keep density work separate.

## British map journey checks, Codex, 1 January 2027

<!-- topics: maps people -->
The saved map, tools/map-review.mjs, native/city_checks.inc and native/crowd.inc now pass the local door, pavement gap and escalator surveys described in docs/maps.md. The pilot assignments in library/routines.json still match. Next test complete trips through the two bus shelter approaches and shop interiors with moving crowds and traffic, including seat access and exits during disruption. Local planner checks and the pilot commute do not exercise every destination. Work pack only. Check save compatibility before installing.

## People pilot follow-up, Codex, 29 December 2026

<!-- topics: people maps vehicles -->
The clock, shifts, room response and staffed tower pilot are checked in source. See NPC-PLAN.md for the separate map pack and the commute check. In native/routines.inc, room_life.inc, paths.inc, crowd.inc and transit06.inc the four pilot residents have stable assignments, with injury and unsafe-place flags saved. The test follows one worker home in isolation and all four to lunch and back. It does not prove every combination of seats or a full commute in live traffic. Saved residents resume by schedule rather than from the exact point of an interrupted journey. The next route check is the morning trip with pedestrians and vehicles active. Check that traffic cannot block the pavement or an entrance before adding further households.

<!-- topics: people studio -->
Conversations use existing poses. The proposed two-person hand contacts in NPC-PLAN.md would need a choice about extending move-panel.mjs and moves.mjs. No paired editor is in this build. Tower staffing still uses the shared crowd limit. Test both split-screen views and a close fly-by before claiming every visible storey has seamless coverage.
