# People, poses and routines

Studio stores poses and shifts. Check path searches, crowd movement and room assignments together. See NPC-PLAN.md for pilot scope.

The pilot resumes by schedule. Isolated checks do not establish a full rush-hour commute. Follow one resident with live traffic. Keep children safe and leave map-wide schedules out of scope.

- Start: native/crowd.inc:stepAll native/paths.inc:search native/routines.inc:restore native/room_life.inc native/dolls.inc native/figures.inc moves.mjs:pose routine-panel.mjs
- Match: people/* library/moves/* library/routines.json face* move* doll* crowd* routine* gait gestures actors skeleton rig-space figure-stage transit06 studio_rigs tools/make-faces.mjs coats elf* elves sleigh* street_life posts
- Find: npc npcs crowd pedestrians movements faces residents
- Related: maps emergency-services aircraft
- Engine: people walk dolls moves
- Tests: people moves faces routines
