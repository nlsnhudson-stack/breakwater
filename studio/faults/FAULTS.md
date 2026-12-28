# Faults

Written by `node tools/faults.mjs`, run in `studio`. Do not edit it by hand.

**Solved faults are finished.** Do not look into, rework or "improve" one unless the player reports it again. Read how a like one was solved before starting on a new one.

## Open: 11

- **F027** Shooting full-height shop glass leaves a smaller white house-style window inside the opening. *(Codex is on it since 2026-12-28)*
  - Compare with F028. The glass shader in native/renderer.inc chooses sash bars from the size of each drawn panel. Check how damaged glass retains the original pane edges.
- **F028** Broken shop glazing turns into smaller black framed panes along the bottom of the opening. *(Codex is on it since 2026-12-28)*
  - Same frontage as F027, second angle. Check the cut edges at the top and bottom for new borders on surviving fragments.
- **F029** Firefighter holds the casualty by the legs with their head hanging below the arms. *(Codex is on it since 2026-12-28)*
  - Check cradle and the arm targets in native/rescue.inc against the fallen pose in native/crowd.inc. The body and the hands are positioned separately.
- **F030** Firefighter walks away leaving a casualty suspended across the back of a bench by the double-decker. *(Codex is on it since 2026-12-28)*
  - In native/rescue.inc Bear can finish on a timeout. It releases at one point ahead of the firefighter without checking room for the entire casualty or a handover to medics.
- **F031** A380 engines appear to float outside their housings in rear view. Dark circular parts above the left wing and below the right wing with no damage recorded. *(Codex is on it since 2026-12-28)*
  - Player confirmed floating engines on the A380.
- **F032** A380 engines appear to float outside their housings in rear view. Dark circular parts above the left wing and below the right wing with no damage recorded. *(Codex is on it since 2026-12-28)*
  - Player confirmed floating engines on the A380.
- **F033** A380 crash at 15 fps. A wall 3.7 m from the camera hides the aircraft. 10,800 moving pieces. *(Codex is on it since 2026-12-28)*
- **F034** Ground debris appears to move back and forth and other objects shift and look hazy in a stationary view. Capture 1 of 3. *(Codex is on it since 2026-12-28)*
  - Junction beside the A380 wreck. Three marks from the same spot over three seconds show the black estate, blue minibus, police officer and motorbike.
  - Player confirmed visual instability in F034-F036. Same logged camera, 57-61 fps. Compare the stack, road markings, black car wheel and blue minibus. Test with and without --taa to separate rendering from actual movement.
- **F035** Ground debris appears to move back and forth and other objects shift and look hazy in a stationary view. Capture 2 of 3. *(Codex is on it since 2026-12-28)*
  - Junction beside the A380 wreck. Three marks from the same spot over three seconds show the black estate, blue minibus, police officer and motorbike.
  - Player confirmed visual instability in F034-F036. Same logged camera, 57-61 fps. Compare the stack, road markings, black car wheel and blue minibus. Test with and without --taa to separate rendering from actual movement.
- **F036** Ground debris appears to move back and forth and other objects shift and look hazy in a stationary view. Capture 3 of 3. *(Codex is on it since 2026-12-28)*
  - Junction beside the A380 wreck. Three marks from the same spot over three seconds show the black estate, blue minibus, police officer and motorbike.
  - Player confirmed visual instability in F034-F036. Same logged camera, 57-61 fps. Compare the stack, road markings, black car wheel and blue minibus. Test with and without --taa to separate rendering from actual movement.
- **F037** Low FPS after the A380 crashed through several ordinary tall buildings. Player confirmed these were not towers. Recorded 10 fps, 15,748 pieces moving. *(Codex is on it since 2026-12-28)*
  - The reported fault is performance after multiple building impacts. The save lists 353,110 loose pieces and five crashed aircraft.

## Solved: 26

### F026 Player vehicles drive into the giant rubble pile instead of climbing it
- Cause: The player van drove into the giant pile. Tyres tested individual fragments but missed the continuous mound that people walk on.
- Fix: native/street_suspension.inc samples deep rubble under the tyres. native/street_ride.inc follows its slopes and clears the crest. native/motoring.inc limits climb speed and keeps traction. Added --climb to native/fault_checks.inc. No NPC driving changes.
- Checked with: F026 --climb from the saved post van, 300 ticks under throttle. Gained 16.08 m, largest step 0.12 m. Checked two side views and ran cars, handling and odds --quick.
- 2026-12-28, Codex, commit 731eeed

### F025 19 fps driving by the rubble even after it settles
- Cause: Separated aircraft parts left a large empty collision region over ships, triggering needless panel tests each tick. Buried rubble placeholders and hidden pile faces also cost drawing time.
- Fix: native/flight_traffic_impacts.inc narrows bounds per sample. native/physics.inc, heap_pieces.inc, physics_contact.inc and batch06.inc skip buried drawing slots. native/renderer.inc includes dense heaps in the depth pass. Added replay timing in native/fault_checks.inc.
- Checked with: F025 and F026 matched their saves with 430660 pieces and 13 moving. Three-second 3840x2054 --pace runs reached 84.2 and 70.1 fps respectively, up from 23.7 in the old F026 replay.
- 2026-12-28, Codex, commit 731eeed

### F024 Tower collapse drops to 17-19 fps
- Cause: Separated aircraft parts left a large empty collision region over ships, triggering needless panel tests each tick. Buried rubble placeholders and hidden pile faces also cost drawing time.
- Fix: native/flight_traffic_impacts.inc narrows bounds per sample. native/physics.inc, heap_pieces.inc, physics_contact.inc and batch06.inc skip buried drawing slots. native/renderer.inc includes dense heaps in the depth pass. Added replay timing in native/fault_checks.inc.
- Checked with: F024 at 3840x2054, 360390 pieces and 29615 moving. Matching replay, three seconds of --pace averaged 30.1 fps. Player recorded 17 fps. The active collapse is still costly.
- 2026-12-28, Codex, commit 731eeed

### F023 Tower collapse drops to 17-19 fps
- Cause: Separated aircraft parts left a large empty collision region over ships, triggering needless panel tests each tick. Buried rubble placeholders and hidden pile faces also cost drawing time.
- Fix: native/flight_traffic_impacts.inc narrows bounds per sample. native/physics.inc, heap_pieces.inc, physics_contact.inc and batch06.inc skip buried drawing slots. native/renderer.inc includes dense heaps in the depth pass. Added replay timing in native/fault_checks.inc.
- Checked with: F023 at 3840x2054, 244043 pieces and 22067 moving. Matching replay, three seconds of --pace with simulation and rendering rose from 19.8 to 39.5 fps.
- 2026-12-28, Codex, commit 731eeed

### F022 Tower before destruction, 58 fps
- Cause: Separated aircraft parts left a large empty collision region over ships, triggering needless panel tests each tick. Buried rubble placeholders and hidden pile faces also cost drawing time.
- Fix: native/flight_traffic_impacts.inc narrows bounds per sample. native/physics.inc, heap_pieces.inc, physics_contact.inc and batch06.inc skip buried drawing slots. native/renderer.inc includes dense heaps in the depth pass. Added replay timing in native/fault_checks.inc.
- Checked with: F022 recorded the intact tower at 58 fps. Checked its view as the reference for the F023 and F024 collapse replays. Both matched the saved state and ran at 39.5 and 30.1 fps.
- 2026-12-28, Codex, commit 731eeed

### F021 Light under balconies flickers and switches on and off with distance
- Cause: Nearby lights behind the player filled the lighting budget until a few steps forward abruptly displaced them.
- Fix: native/renderer.inc ranks fittings by distance and view and eases out the last ones. native/lamp_shadow.inc also fades shadow handovers. Added --bulb in native/fault_checks.inc.
- Checked with: Replayed the balcony views at 18.1 and 15.5 m. The row stays on. F020 --bulb=745.674,5.768,5007.773 stayed lit over 61 positions in 3 m, minimum 0.3423 and largest change 0.0011.
- 2026-12-28, Codex, commit 731eeed

### F020 Light under balconies flickers and switches on and off with distance
- Cause: Nearby lights behind the player filled the lighting budget until a few steps forward abruptly displaced them.
- Fix: native/renderer.inc ranks fittings by distance and view and eases out the last ones. native/lamp_shadow.inc also fades shadow handovers. Added --bulb in native/fault_checks.inc.
- Checked with: Replayed the balcony views at 18.1 and 15.5 m. The row stays on. F020 --bulb=745.674,5.768,5007.773 stayed lit over 61 positions in 3 m, minimum 0.3423 and largest change 0.0011.
- 2026-12-28, Codex, commit 731eeed

### F019 Objects flicker, including the underside of balconies
- Cause: The exposed ceiling downlight lost its lighting slot to fittings away from the line of sight. It reached zero on both approaches.
- Fix: native/renderer.inc smoothly prioritises the view direction and fades weaker lamps. native/lamp_shadow.inc eases shadow changes. native/fault_checks.inc tracks a fitting as the camera advances.
- Checked with: Replayed the damaged rooms and checked the lit underside in both views. With --bulb=750.260,6.179,4975.601 over 61 positions each, minimum rose from zero to 0.0192 and 0.0128, largest step 0.0045.
- 2026-12-28, Codex, commit 731eeed

### F018 Objects flicker, including the underside of balconies
- Cause: The exposed ceiling downlight lost its lighting slot to fittings away from the line of sight. It reached zero on both approaches.
- Fix: native/renderer.inc smoothly prioritises the view direction and fades weaker lamps. native/lamp_shadow.inc eases shadow changes. native/fault_checks.inc tracks a fitting as the camera advances.
- Checked with: Replayed the damaged rooms and checked the lit underside in both views. With --bulb=750.260,6.179,4975.601 over 61 positions each, minimum rose from zero to 0.0192 and 0.0128, largest step 0.0045.
- 2026-12-28, Codex, commit 731eeed

### F017 Objects flicker, including the underside of balconies
- Cause: The projecting bay had two different finishes at the same depth underneath. The deck also met the floor at a shared underside.
- Fix: facades.mjs drops the bay trim, cap and deck soffit 8 mm while retaining the top elevations. Added tests/facades.test.mjs.
- Checked with: Checked the old bay blocks at 6.38 m and the regenerated bay from the F017 camera. All 23 Bell Street, facade and newsstand tests passed.
- 2026-12-28, Codex, commit 731eeed

### F016 Poster on the Metro entrance flickers
- Cause: The newsstand side posters faced into the kiosk. Their backing and the wall shared a face.
- Fix: citythings.mjs turns both side boards outward so the poster and lettering stand clear of the steel. Added tests/newsstand.test.mjs.
- Checked with: Replayed both Metro views and checked the regenerated stand from both saved cameras in a separate map preview. Both sides and 15 seeds passed the geometry test.
- 2026-12-28, Codex, commit 731eeed

### F015 Poster on the Metro entrance flickers
- Cause: The newsstand side posters faced into the kiosk. Their backing and the wall shared a face.
- Fix: citythings.mjs turns both side boards outward so the poster and lettering stand clear of the steel. Added tests/newsstand.test.mjs.
- Checked with: Replayed both Metro views and checked the regenerated stand from both saved cameras in a separate map preview. Both sides and 15 seeds passed the geometry test.
- 2026-12-28, Codex, commit 731eeed

### F014 Panicking NPCs flail their arms while running
- Cause: The running gesture moved both hands overhead using independent timers.
- Fix: Created Panic run, Flinch, Take cover and Brace for fall in Studio. native/gestures.inc follows foot strike phase and native/crowd.inc chooses movements by danger and stance.
- Checked with: Studio pose constraints, smoke preview, native panic captures, people and replay checks passed.
- 2026-12-27, Codex, commit 1b64c38

### F013 NPC hands float above the ground while crawling
- Cause: The prone pose reached for fixed chest-relative targets without sampling the ground.
- Fix: native/crowd.inc samples the ground, native/figures.inc solves both arm segments to a wrist target, native/wounds.inc uses distance travelled for the stroke. The player chose to keep crawling in code.
- Checked with: native/wound_checks.inc verifies planted wrist error and finger height, with side-view frames inspected. Wounds passed with gore off, some and full.
- 2026-12-27, Codex, commit 1b64c38

### F012 Checks dolls and riders fail with the unsaved gore and limb changes in the folder (wounds.inc, crowd.inc, figures.inc, gestures.inc, changed 27 December after 18:47). They pass without those files
- Cause: The wider height and girth distribution changed the collision geometry used for ragdolls and passengers.
- Fix: Restored the previous body size ranges in native/figures.inc and people/looks.mjs. Kept hand detail and clothing shading independent of the ragdoll.
- Checked with: Dolls blast-far and riders hole and field passed after restoring the ranges and on the staged build without changing the test limits.
- 2026-12-27, Codex, commit 1b64c38

### F011 The Blood setting lies over the bottom line of the Settings page
- Cause: The page had no room for another row
- Fix: menu.inc: taller panel, footer and Back button moved down
- Checked with: --map-menu and a picture
- 2026-12-27, Claude, commit efa652c

### F010 Rocket holes are too small to get through in the bigger planes
- Cause: Hole size had not grown with the aircraft
- Fix: fleet05.inc: blast holes are multiplied by grown when over a metre. cabin_upright.inc: reach to the wall grows too
- Checked with: --map-holes and --map-tail
- 2026-12-27, Claude, commit efa652c

### F009 The news helicopter flies into towers in the office district
- Cause: It flew a fixed ring and did not look along its curved path
- Fix: news.inc: picks the lowest way in, looks ahead along the curve, brakes and climbs before tall roofs, and hovers beside the scene where a ring would be too wide
- Checked with: --map-news at all four places
- 2026-12-27, Claude, commit efa652c

### F008 Roads near a crash stay shut to traffic for good
- Cause: All calls shared one mark for each shut lane, so a call that closed could not tell which marks were its own
- Fix: tape.inc and emergency.inc: shutLane holds a bit for each call, and all of a call's bits are cleared when it closes
- Checked with: --map-scene and --map-news
- 2026-12-27, Claude, commit efa652c

### F007 Traffic drives through a crashed plane, or queues at it for ever
- Cause: Distant cars checked for nothing solid
- Fix: New roadblocks.inc: a wreck, fallen wall or tape is noted on the lanes it lies on. The first few cars queue, the rest turn round or go another way
- Checked with: --map-traffic and --map-scene
- 2026-12-27, Claude, commit a45c8d5

### F006 Emergency vehicles get stuck behind traffic
- Cause: Drivers did not make way, and only looked a couple of metres ahead
- Fix: world_traffic.inc and emergency_traffic.inc: drivers pull over for a siren
- Checked with: --map-traffic and --map-scene
- 2026-12-27, Claude, commit a45c8d5

### F005 Planes look small beside a person and the buildings
- Cause: They were made at their first size
- Fix: All aircraft and their cabins are 1.2 times bigger (grown, in flight.inc and fleet05.inc); plane data made again
- Checked with: --map-planes, --map-deck and pictures beside a person
- 2026-12-27, Claude, commit a45c8d5

### F004 Fire crews and other people walk into buildings, or in circles, and get stuck
- Cause: People only headed straight for where they were going and had no way round
- Fix: New paths.inc: the ground is felt out in steps and gives corners to walk by, shared by everybody nearby; people give way to each other (crowd.inc)
- Checked with: --map-people, --map-rescue and --map-scene
- 2026-12-27, Claude, commit bee504b

### F003 Cannot get back into a crashed plane even through a massive hole
- Cause: Getting in needed the key at one exact place, and seats and frames blocked the way
- Fix: wreck_ways.inc: walking at a hole or torn end with sound floor behind it goes straight in; seats in the way are pushed over. cabin.inc: the view follows smoothly
- Checked with: --map-wreck and --map-frame (86 landings: 20 of 23 big holes walked into, 22 opened with the key)
- 2026-12-27, Claude, commit bee504b

### F002 Stuck on the bare floor frame of a crashed plane; cannot walk or jump on it
- Cause: The open frame gave no floor to stand on
- Fix: wreck_ways.inc and flight.inc: the floor of a wreck is ground to stand, walk and jump on, with a safe place to stand found beside a hole
- Checked with: --map-wreck and --map-deck
- 2026-12-27, Claude, commit bee504b

### F001 People thrown out of a crashed plane's nose hang in mid air beside it
- Cause: The crew still sat where the nose had been before it folded, and a body already at rest was never woken when it left the plane
- Fix: passengers.inc: whoever sat in the part that folded goes out through the front (pastNose, frontOf). dolls.inc: toWorld wakes a sleeping body so it falls
- Checked with: --map-riders and --map-dolls
- 2026-12-27, Claude, commit bee504b
