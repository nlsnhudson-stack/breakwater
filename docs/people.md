# People, poses and routines

Studio stores poses and shifts. Check path searches, crowd movement and room assignments together. See NPC-PLAN.md for pilot scope.

The pilot resumes by schedule. Isolated checks do not establish a full rush-hour commute. Follow one resident with live traffic. Keep children safe and leave map-wide schedules out of scope.

- Start: native/crowd.inc:stepAll native/paths.inc:search native/routines.inc:restore native/room_life.inc native/dolls.inc native/figures.inc moves.mjs:pose routine-panel.mjs
- Match: people/* library/moves/* library/routines.json face* move* doll* crowd* routine* gait gestures actors skeleton rig-space figure-stage transit06 studio_rigs tools/make-faces.mjs coats elf* elves sleigh* street_life posts
- Find: npc npcs crowd pedestrians movements faces residents
- Related: maps emergency-services aircraft
- Engine: people walk dolls moves
- Tests: people moves faces routines

<!-- topics: people maps -->
On the British map, lay.mjs preserves both bends and crests when joining pavement samples. Joining by heading alone put walkers across front gardens on Dovecote Road. In native/street_life.inc probe near the expected pavement height. The old fixed sea-level range missed hillside pavements. In native/crowd.inc a blocked link to the next stretch can ask the shared path planner for a detour. Run the pavement survey described in docs/maps.md. Use the actual stroll endpoints for path searches. Treating each 30 cm slot between shelter posts as a destination gave false failures. A local search does not exercise live traffic or guarantee a whole commute.
