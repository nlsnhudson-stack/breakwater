# Faults

Written by `node tools/faults.mjs`, run in `studio`. Do not edit it by hand.

**Solved faults are finished.** Do not look into, rework or "improve" one unless the player reports it again. Read how a like one was solved before starting on a new one.

## Open: 0

None.

## Solved: 14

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
