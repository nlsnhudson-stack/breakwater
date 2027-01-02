# People, poses and routines

Studio stores poses and shifts. Check path searches, crowd movement and room assignments together. See NPC-PLAN.md for pilot scope.

native/manner.inc is how people carry themselves, native/fear.inc how shaken they are and what they hold, native/reflex.inc how a falling body saves itself. Hands only hold surfaces a ray has found.

The pilot resumes by schedule. Follow one resident with live traffic. Keep children safe and leave map-wide schedules out of scope.

Doll::detached is a set of bits, one for each forearm or shin that is gone. Dolls::tearOff removes the nearest to a blast. Figures draw the body with Limp::cut as those bits and each loose piece once more with a negative cut. Blasts of 3 m or wider kill and dismember close by, and put shrapnel into those further out. Look::torn (0 to 3) tears skin, face and clothes in the figure shader, never on children and only with blood on full. See it with `wounds --gore`.

- Start: native/crowd.inc:stepAll native/paths.inc:search native/routines.inc:restore native/room_life.inc native/dolls.inc native/figures.inc moves.mjs:pose routine-panel.mjs
- Match: people/* library/moves/* library/routines.json face* move* doll* crowd* routine* gait gestures actors skeleton rig-space figure-stage transit06 studio_rigs tools/make-faces.mjs coats manner* fear* reflex* elf* elves sleigh* street_life posts boarding events town_checks workplaces
- Find: npc npcs crowd pedestrians movements faces residents
- Related: maps emergency-services aircraft
- Engine: people walk dolls moves manner boarding events
- Tests: people moves faces routines purpose

<!-- topics: people aircraft maps -->
native/boarding.inc: airport gate queues and boarding. native/events.inc: street events. Notes in [history/people-2027-01-02.md](history/people-2027-01-02.md).

<!-- topics: people maps -->
On the British map, lay.mjs preserves both bends and crests when joining pavement samples. Joining by heading alone put walkers across front gardens on Dovecote Road. In native/street_life.inc probe near the expected pavement height. The old fixed sea-level range missed hillside pavements. In native/crowd.inc a blocked link to the next stretch can ask the shared path planner for a detour. Run the pavement survey described in docs/maps.md. Use the actual stroll endpoints for path searches. A local search does not exercise live traffic or guarantee a whole commute.
