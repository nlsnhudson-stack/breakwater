# Faults

Written by `node tools/faults.mjs`, run in `studio`. Do not edit it by hand.

**Solved faults are finished.** Do not look into, rework or "improve" one unless the player reports it again. Read how a like one was solved before starting on a new one.

## Open: 0

None.

## Closed by request: 23

### F082 blown up with rocket launcher barly any gore and no ditached limbs ect
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Build be1ceb0 increases marks for hurt passengers on Full and fixes close standard rocket blast strength. Dolls, wounds, riders and belts passed. The replays replace the original people.

### F079 same as the other one just stood there grabing onto nothing
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Build c6692f3 fixes blocked running, turning, unsupported reaching and random dry landing falls. Riders, cabin brain and belts passed. The save starts with an empty cabin.

### F078 barly and blood or gore on the dead peaple they dont even look hurt]
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Build be1ceb0 increases marks for hurt passengers on Full and fixes close standard rocket blast strength. Dolls, wounds, riders and belts passed. The replays replace the original people.

### F077 barly and blood or gore on the dead peaple they dont even look hurt]
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Build be1ceb0 increases marks for hurt passengers on Full and fixes close standard rocket blast strength. Dolls, wounds, riders and belts passed. The replays replace the original people.

### F076 just standing there holding on to nothing its like they dont know what can be graped on to  and whats thin air
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Build c6692f3 fixes blocked running, turning, unsupported reaching and random dry landing falls. Riders, cabin brain and belts passed. The save starts with an empty cabin.

### F075 just standing there holding on to nothing its like they dont know what can be graped on to  and whats thin air
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Build c6692f3 fixes blocked running, turning, unsupported reaching and random dry landing falls. Riders, cabin brain and belts passed. The save starts with an empty cabin.

### F074 abd when they jump out the door they just die by the looks of it
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Build c6692f3 fixes blocked running, turning, unsupported reaching and random dry landing falls. Riders, cabin brain and belts passed. The save starts with an empty cabin.

### F073 abd when they jump out the door they just die by the looks of it
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Build c6692f3 fixes blocked running, turning, unsupported reaching and random dry landing falls. Riders, cabin brain and belts passed. The save starts with an empty cabin.

### F072 there just runnings and slidding the wrong way not even touching the body of the plane corectly
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Build c6692f3 fixes blocked running, turning, unsupported reaching and random dry landing falls. Riders, cabin brain and belts passed. The save starts with an empty cabin.

### F071 there just runnings and slidding the wrong way not even touching the body of the plane corectly
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Build c6692f3 fixes blocked running, turning, unsupported reaching and random dry landing falls. Riders, cabin brain and belts passed. The save starts with an empty cabin.

### F056 SOME CARS LOOK WONKEY BUT ITS ESPECIAL NOTISABLE WHEN CLIMBING PILES OF RUBLE ALSO SEEMS TO CLIP THE LOW PILES OF RUBLLE BUT CORECTLY CLIMES THE TALL PILES
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - native/street_suspension.inc now samples low banks, street_ride.inc checks belly clearance, game.inc limits forward travel into a steep lip and coach.inc rotates the body without shearing it. Ride and cars passed. Fixed tower climbed 8.50 m, max step 0.12 m, worst centre depth 0.15 m down from 0.64. Saved pose still looks steep.
  - Final run with original tower timing and the new car physics drove 38.09 m, climbed 7.44 m, maximum step 0.12 m and centre depth 0.00 m.

### F055 SEEMS TO BE A NOTISBLE LAG FROM BOTTOM STARTING TO COLAPSE AND THE COLAPSE REACHING THE TOP OF COLAPSING TOWERS AS WELL THIS SHOULD BE NEAR INSTANTANIUS AGAIN NOT AT THE COST OF NOTISBLE FPS
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Tested synchronising each storey and reducing the last section delay to 55 ms in native/sections.inc. On the otherwise identical engine repeated 4K crashes averaged about 76 FPS versus 80 with original timing. The slowest 1 percent took 25 ms versus 23. Left timing unchanged as requested.
  - Partially fixed. The player accepted the 55 ms maximum delay for towers over 36 m in native/sections.inc. Keep that timing while profiling the FPS cost. Test deferring fracture and collision work until needed without delaying falling sections or missing impacts.

### F054 COLAPSING TOWES OUTSDE WALS SEEM TO FALL A SECOND OR TWO BEOFRE THE FLOORS , IF FIX COSTS NOTISABLE FPS LEAVE IT  ONLY NOTISABLE FLYING ABOVE A FULL COLAPSABLE TOWERS AS SMOKE HODES EVERY OTHER ANGLE
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Tested synchronising each storey and reducing the last section delay to 55 ms in native/sections.inc. On the otherwise identical engine repeated 4K crashes averaged about 76 FPS versus 80 with original timing. The slowest 1 percent took 25 ms versus 23. Left timing unchanged as requested.
  - Partially fixed. The player accepted the measured FPS cost. In native/sections.inc the walls and floors released in the same tower storey now start together. Profile breaking and collision work and stagger only work that can safely wait until contact.

### F050 BODY CLIPPING OUTSIDE THE PLANE AND WIRED TEXTURES ON THE DANGLING WIRES JUST LLOK LIKE SQARE BLOCKS ROTATION
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - native/passengers.inc brings loose hips back inside the actual shell before they pass through it. native/cabin_rush.inc keeps hanging strands narrow and limits sideways swing at rest. Clip hole check and replay passed. Wires look steady but the replay omits the original passenger.

### F048 View from inside the crashed A380 shows passengers bunched up by the side of the wreck against the wall. The open-door prompt is on screen. Confirm the symptom before changing cabin behaviour.
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Confirmed the bunching in the original screenshot. Both replay attempts rejected the older map or engine. The A380 stair test now follows one rider past the rail to the slide and checks a closed door and severed stairs.

### F047 Crashed A380 appears below the terrain with the ground overhead. The speed is zero and the camera is above ground according to the report. Check the wreck position and camera separately.
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Current build rejects this older saved moment. The original shows the aircraft below the terrain, with the camera looking up.

### F037 Low FPS after the A380 crashed through several ordinary tall buildings. Player confirmed these were not towers. Recorded 10 fps, 15,748 pieces moving.
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - The reported fault is performance after multiple building impacts. The save lists 353,110 loose pieces and five crashed aircraft.
  - Final 60 simulation ticks contain 196 impact and 99 hull clearance commands. physics.inc and solid_hull.inc can each trigger a full active list rebuild in sleep06.inc several times per tick. Profile with one game instance, then update changed pages and affected supports in hit order. Check identical damage, pile collision and replay before accepting.
  - Build 63adf00 limits repeated bounds updates and skips distant groups in physics.inc, sleep06.inc and physics_contact.inc. The saved crash measured 17.0 before and 17.7 fps after. Movement still took 14 ms per tick.
  - Build a0ad261 measured 17.7 fps at 3840 by 2054. Heap work fell to 0.22 ms per tick. Movement still took 14.03 ms. The tower benchmark averaged 65 fps with a low second of 43.

### F036 Ground debris appears to move back and forth and other objects shift and look hazy in a stationary view. Capture 3 of 3.
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Junction beside the A380 wreck. Three marks from the same spot over three seconds show the black estate, blue minibus, police officer and motorbike.
  - Player confirmed visual instability in F034-F036. Same logged camera, 57-61 fps. Compare the stack, road markings, black car wheel and blue minibus. Test with and without --taa to separate rendering from actual movement.
  - See F034. The captures alone cannot distinguish camera movement from changes in the rendered image.

### F035 Ground debris appears to move back and forth and other objects shift and look hazy in a stationary view. Capture 2 of 3.
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Junction beside the A380 wreck. Three marks from the same spot over three seconds show the black estate, blue minibus, police officer and motorbike.
  - Player confirmed visual instability in F034-F036. Same logged camera, 57-61 fps. Compare the stack, road markings, black car wheel and blue minibus. Test with and without --taa to separate rendering from actual movement.
  - Compare against F034 and F036 over a full 16 frame sampling cycle. Test static edges and passing traffic separately.

### F034 Ground debris appears to move back and forth and other objects shift and look hazy in a stationary view. Capture 1 of 3.
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Junction beside the A380 wreck. Three marks from the same spot over three seconds show the black estate, blue minibus, police officer and motorbike.
  - Player confirmed visual instability in F034-F036. Same logged camera, 57-61 fps. Compare the stack, road markings, black car wheel and blue minibus. Test with and without --taa to separate rendering from actual movement.
  - F034 to F036 have identical saved eye and aim, eight moving bodies and no recent blasts. Test the fixed view with temporal smoothing on and off and isolate reflections. Check for camera shake and reject history on changing depth before altering still detail.
  - Build 63adf00 gradually centres samples after a stationary view has accumulated 16 frames. Replayed F034 to F036.

### F033 A380 crash at 15 fps. A wall 3.7 m from the camera hides the aircraft. 10,800 moving pieces.
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Player confirmed both the drop to 15 fps and the building blocking the aircraft from view.
  - flight.inc searches past walls for open air without verifying a view back to the aircraft. Test a shorter boom and a few higher and side views when blocked, then ease back once clear. In the last 60 ticks there were 114 impact and 34 hull clearance commands. See F037.
  - Build 63adf00 shows the plane from above the street at the marked tick. The camera ray reached the aircraft at 96.2 m. The 3840 by 2054 fixed view measured 15.2 before and 15.9 fps after.
  - Build a0ad261 measured 15.5 fps at 3840 by 2054. Aircraft work took 11.89 ms per tick and the rendering passes took 25.23 ms per frame.

### F030 Firefighter walks away leaving a casualty suspended across the back of a bench by the double-decker.
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - In native/rescue.inc Bear can finish on a timeout. It releases at one point ahead of the firefighter without checking room for the entire casualty or a handover to medics.
  - rescue.inc checks one point and treats a 40 second timeout as arrival. The save does not say which branch fired. Reserve and recheck clear level ground for the whole body, replan on timeout, lower and hand over to a medic or safe waiting area.
  - Build 63adf00 checks the full landing spot, retries after a timeout and offers the casualty to a free medic. Rescue passed in five locations.

### F029 Firefighter holds the casualty by the legs with their head hanging below the arms.
- 2027-01-01, Codex. Fully closed at the player's request. No further check is wanted. Notes are history only. Reopen only if the player reports it again.
  - Check cradle and the arm targets in native/rescue.inc against the fallen pose in native/crowd.inc. The body and the hands are positioned separately.
  - rescue.inc positions the hands separately from the generic fallen pose in crowd.inc. Pair the carry and lowering poses in Studio and fit hands to the upper back and knees throughout pickup, walking and release.
  - Build 63adf00 adds paired Studio movements and timed pickup. The scene test recorded two carries. The saved view had different people.


## Solved: 77

### F100 Theme park looks bare: one slab, no paths, no border fence so people walk in anywhere, no loops or corkscrews on the coaster, short queues, no scenery changes, entertainers, clutter or purpose, rides all look the same
- Cause: The park was laid as one slab with plain rides and nothing between them.
- Fix: rides.mjs, parksets.mjs, parkpack.mjs, tools/hudson-land.mjs, native/park*.inc, native/sound_fair.inc, native/acts.inc: fence, paths, five areas, looping coaster, entertainers, and now covered queues, a parade with two floats, four stage shows, a haunted house, lockers, first aid and other services, Space Port scenery, balloons and prize bears, ride tunes, motors and screams.
- Checked with: park --acts --fence --day --rides --track --front --plane --bangs --move --march --sets and sound pass; speed within 3%.
- 2027-01-02, Claude

### F099 more gore like visable damage to the skin or facial feaures not just blood, it looks like theve just been shot buy a gun not exploded with a rocket
- Cause: A blast drew the same round blood marks as a bullet.
- Fix: native/figures.inc, native/wounds.inc, native/crowd.inc, native/passengers.inc: burnt torn cloth, raw skin, cuts, swollen eye, shifted nose and stumps with bone, by how close the blast was. Only with blood on full, never on children.
- Checked with: wounds and wounds --gore pass and the pictures were looked at from 0.9 to 5.2 m; dolls, people, wreck pass.
- 2027-01-02, Claude

### F098 noe of the npc stied to grab on to th efuilage off the whole or if they got sucked out and hit the wings the wings, some if geting blow out and the opertinity is there should do tht for comidic effect before losing grip
- Cause: Somebody pulled out of a plane went straight into a fall; hands only ever caught things inside the cabin.
- Fix: native/cling.inc: they catch the rim of the hole or the wing on the way past, trail in the wind, lose one hand and then the other. native/passengers.inc, native/crowd.inc.
- Checked with: cling, riders, exit, things and harm pass; A320 16 caught the edge and 17 the wing, longest 5.1 s, arms whole.
- 2027-01-02, Claude

### F097 rocket launched at peaple no severd limps notmuch gore , we need to overhoule the npc realism when it comes to damage and gore to make it more fun belivable
- Cause: A blast could take one limb at most, left little blood, and did nothing like it aboard planes.
- Fix: crowd.inc, dolls.inc, figures.inc, wounds.inc, stains.inc: up to four limbs, shrapnel, spray, trails and pools. passengers.inc: those nearest a hole go out, others are thrown back or hold on.
- Checked with: dolls, wounds, blast, arms, belts and riders pass; pictures looked at.
- 2027-01-02, Claude, commit 97f50a5

### F096 i thing the aircraft damage needs to be overhould more damagable areas so not evey thing looks lik egioant rocket holes, so its more belivabe
- Cause: Every kind of damage opened the same burnt round hole.
- Fix: flight_breakage.inc marks torn from blasted metal: only blasts burn, tears are narrow and ragged, rips follow the hull.
- Checked with: wings, holes, hull, harm and wreck pass.
- 2027-01-02, Claude, commit 97f50a5

### F095 aircradt on crash landing damage makes no sense like whole being blown in intead of maybe the underside taking some damge but not ginat holes byabe scrape makrk holes not rocket launcher
- Cause: Ground contact used the same round wound as a rocket.
- Fix: plough.inc, impact05.inc and air_contact05.inc open narrow slits, and flight.inc grinds the underside dark by how far it slid. Old saves keep their old holes.
- Checked with: hull, wreck and harm pass; underside of a belly landing looked at.
- 2027-01-02, Claude, commit 97f50a5

### F094 we cold do with the parts the railing i fell out of dispearing with a shot as well like the holse as its deceptive that you thing you can walk on them
- Cause: Floor beams and seat rails were drawn whole across a hole.
- Fix: cabin_rush.inc leaves only short broken stubs at the edge.
- Checked with: holes, belts and frame pass; cabin pictures looked at.
- 2027-01-02, Claude, commit 97f50a5

### F093 planes damaged and going down but peaple just stood in the eyles not trying to hold or bace against something
- Cause: People standing had no reaction to a plane going down.
- Fix: passengers.inc and cabin_grip.inc: standing people take hold of a real seat or wall near them, or crouch.
- Checked with: belts and riders pass; cabin pictures looked at.
- 2027-01-02, Claude, commit 97f50a5

### F092 verry good pilot tryied to keep the plane going but damage to much
- Cause: Praise for a pilot fighting a badly damaged plane, not a fault.
- Fix: Nothing to fix. The crew still tries when the damage is too much.
- Checked with: crew case 8, the battered plane, on every model.
- 2027-01-02, Claude, commit 97f50a5

### F091 that oine did much better for landing but wheres the fire crews abulances ect
- Cause: Nobody was called to a landed plane, and no road within reach meant no help.
- Fix: emergency.inc planesDown() calls from where the plane stops, retries, and uses a road up to 650 m away; tape.inc rings it.
- Checked with: crew case 9 waits for help to be sent; rescue, scene and news pass.
- 2027-01-02, Claude, commit 97f50a5

### F090 no attemt to actally slow the plane for landing or level off jsut full plet into the floor
- Cause: A hurt plane sank faster than the approach allowed for, and nothing levelled it off.
- Fix: air_crew.inc: hold() and follow() correct for sinking, dive for speed when slow and level off below 14 m.
- Checked with: crew measures touchdown speed for every model; all pass.
- 2027-01-02, Claude, commit 97f50a5

### F089 got a hole in the side of it pilots keep flying like normal shouldn they depending on damge try and land back at the airport or make a landing atemnt in an openfield if plane is getting to uncontrolable
- Cause: Crews only counted a plane as hurt after heavy damage, so one hole changed nothing.
- Fix: air_crew.inc: one hole turns them back to the airport, and failing() sends them to a field when control is going.
- Checked with: crew cases 7 to 9 on the A320, A380, Concorde and Gulfstream; landed planes looked at in pictures.
- 2027-01-02, Claude, commit 97f50a5

### F088 Player: lamps in those types of houses block the top of the stairs.
- Cause: Rooms open straight onto the stair head but only 40 cm was kept clear, so corner lamps and plants stood on the landing
- Fix: construct.mjs keeps 1.15 m clear at both ends of the stairs in every house with this layout
- Checked with: tests/stairs.test.mjs: 88 items on landings in 156 houses before, none after; no room lost its bed, sofa or kitchen. The marked lamp moved
- 2027-01-01, Claude

### F087 ONE CRASH INTO A CAR AND ITS INTANTLY JUST GOES FUCKED
- Cause: The contact code treated a car as solid steel: any nose contact above 29 m/s, or a light knock on the wheels while rolling, marked the whole plane crashed and tore the nose off. Loose car panels also counted as walls.
- Fix: native/air_contact05.inc, flight_traffic_impacts.inc and flight_response.inc: anything under a third of the plane's weight now leaves a gash, the wheels stand it and loose panels are pushed aside. Heavy vehicles and massive crashes are unchanged.
- Checked with: New bump check (native/bump_checks.inc): five planes into one car at six speeds, all pass. wreck, holes, hull, wings, harm, crash, cars and air pass. Pictures inspected.
- 2027-01-01, Claude

### F086 ALWAYS SEEM TO BE ALOT OF TRAFIC AROUND ROUNDABOUTS NOT MOVING
- Cause: Cars going round gave way to cars joining, the circle filled and no one could leave; main roads also brought about twice what one lane round can take
- Fix: New native/roundabouts.inc with priority, gap, limit and another lap when the exit is full; used in traffic_flow.inc, world_traffic.inc and emergency_traffic.inc; feeder roads thinned in traffic_flow.inc populate
- Checked with: New engine check rounds, four minutes over all 28: reported roundabout 0 to 40 a minute, standing cars there 51 to 3, all 618 to 126. traffic passed; picture inspected
- 2027-01-01, Claude

### F085 NPC PLANES WHEN YOU TRY AND GO IN ARE SHELLS I UNDERSTAND THE SAVING LOGIC BUT IF I GET NEAR THEM THEY SHOULD BE MODELED INTERIORS, WE NEED MORE NPC PLANES FLYING AND  NONE NPC PLANES LIKE THE ONES I SPAWN IN IF I GET OUT THE PILOT SEAT THE PILOTS SHOULD TAKE OVER AND FLY  UNTILL I TAKE BACK CONTROL OR DONT SMAE APLIES TO PLAYER 2, IF THE PLANE GETS DAMAGED THEY WILL TRY THEIR BEST TO KEEP THE PLANE FLYING AND LAND AT THE AIRPORT OR EMERGENCY LAND IN FIELD THEY TRY  BUT STILL CAN SRASH
- Cause: Seats and lining were only drawn in a plane that was damaged, open or held a player, while its passengers always showed. The airport had four jets and no others. A plane whose player left the seat had nobody flying it.
- Fix: native/flight.inc draws the cabin of any plane within 60 m. airfield.mjs adds six flights that pass over and native/airline05.inc flies them. New native/air_crew.inc: a plane's own crew flies it whenever neither player does, holds a sound one over the map, and lands a damaged or empty one at the airport or in a field. It can still crash.
- Checked with: New crew check: four planes, seven situations, both players, a passing airliner with an engine gone, interiors near and far. New passing test. deck exit harm air things riders planes clip wreck holes hull wings frame belts bump pass. Cabins cost no measurable frame time. Pictures inspected.
- 2027-01-01, Claude

### F084 same with if its pointed to far up it ejects me out
- Cause: Airborne exit placed the pilot outside and standing at an angle started the body through the cockpit floor
- Fix: flight.inc and cabin.inc release into the cockpit around the body centre. game.inc and flight.inc require a return to the cockpit for control.
- Checked with: deck_checks.inc tested both A320 attitudes, walking inverted, falling back to rest and returning to controls. Deck and exit passed. Saved views start after ejection.
- 2027-01-01, Codex

### F083 try and exit the pilot seat while the planes upside down ejects me from the plane
- Cause: Airborne exit placed the pilot outside and standing at an angle started the body through the cockpit floor
- Fix: flight.inc and cabin.inc release into the cockpit around the body centre. game.inc and flight.inc require a return to the cockpit for control.
- Checked with: deck_checks.inc tested both A320 attitudes, walking inverted, falling back to rest and returning to controls. Deck and exit passed. Saved views start after ejection.
- 2027-01-01, Codex

### F081 plane themself from the outode apart from the holes dont look very damaged like the texures on them apart from low quality ripples on the crupled fromt
- Cause: The nose used a repeating sine wave for buckling and the surrounding paint had little local damage
- Fix: flight.inc uses irregular dents, scraped paint and exposed metal with a surface normal change instead of the repeated ripples
- Checked with: Compared both A320 exterior replays with the original captures. Deck, crash and wreck passed.
- 2027-01-01, Codex

### F080 nose compacts and thing stay where not compacted, maybe do away with the nose copaction maybe it just has more realistic damage on it but stays the same size if its easier might look more cinimatic
- Cause: The nose shortened while seats and other objects kept their original local positions
- Fix: flight.inc, flight_shape.inc, impact05.inc, passengers.inc and hull contacts now preserve the airframe length and use impact severity for skin damage and injury
- Checked with: Deck, crash, wreck, belts and riders passed. The saved A320 shows its full nose and aligned cockpit.
- 2027-01-01, Codex

### F070 plane stillattached to broken off part
- Cause: Torn rails and loose strips took their endpoints from different fuselage sections
- Fix: cabin_rush.inc splits rails at cuts and keeps loose strips in the frame of their attachment
- Checked with: tail_checks.inc checks a two metre rail with the tail 100 m away. Tail and holes passed. Both saved views show the gap clear.
- 2027-01-01, Codex

### F069 plane stillattached to broken off part
- Cause: Torn rails and loose strips took their endpoints from different fuselage sections
- Fix: cabin_rush.inc splits rails at cuts and keeps loose strips in the frame of their attachment
- Checked with: tail_checks.inc checks a two metre rail with the tail 100 m away. Tail and holes passed. Both saved views show the gap clear.
- 2027-01-01, Codex

### F068 Stone bridge collapse leaves the player car balanced over water after the deck drops on the revised British map.
- Cause: After the stone deck fell, two tyres on the rear axle held up the whole car over water.
- Fix: In native/map_ride.inc check beneath the chassis before accepting support on a single axle over a drop.
- Checked with: Reproduced on the work map. The spans, ride, cars, handling and traffic checks then passed.
- 2027-01-01, Codex

### F067 British map audit: blocked NPC thresholds, furniture at doors, misplaced objects and gaps in pavement routes.
- Cause: Misplaced furniture and facade trim obstructed doors. Pavement chords crossed gardens and missed hillside heights. Several parks shared space with private plots.
- Fix: Corrected Studio building recipes, the British map and tools/map-review.mjs. Preserved bends and slopes in lay.mjs and ways.mjs. Updated street_life.inc, crowd.inc and city_checks.inc to follow the pavement and check detours.
- Checked with: 154 tests passed. After two final garden moves the seven map-access tests passed again. On the final pack all 105332 eligible door leaves had local clearance, 1192 gap links routed and 18 escalators passed both ways. Walk and pilot commute passed.
- 2027-01-01, Codex

### F066 Large shopping mall has escalators to nowhere and bare areas. Check NPC access.
- Cause: Arcade runs missed the central bridge, furniture crossed their approaches and end decks stopped short.
- Fix: landmarks.mjs and arcades.mjs align and guard the runs, clear approaches and finish upper halls. tools/shopping.mjs and the British map move the beer garden clear of the store.
- Checked with: tests/mall.test.mjs passed. Inspected native views. city_checks.inc --mall passed 18 uphill and 18 downhill planner lines on the fresh pack. Wider access review remains in UNFINISHED.md.
- 2027-01-01, Codex

### F065 Tower interiors look bare compared with houses. Bring the office floors up to the same level of detail.
- Cause: Large meeting zones were mostly vacant, workstations lacked personal items and security lanes were unstaffed.
- Fix: towers.mjs adds coffee points, lounge and storage in larger meeting zones plus varied desktop items. lobbies.mjs places two uniformed guards outside each bank of gates.
- Checked with: Studio tower climbs and gate geometry passed. Native guards test found both posts clear in all 19 lobbies. Viewed guards at gates and workers at desks on the repacked map.
- 2026-12-30, Codex

### F064 People fly like rigid planks after explosions and vehicle strikes instead of tumbling naturally.
- Cause: Street falls held a rigid fallback pose at the full-body limit. Airborne targets cycled independently of impact, and the car test skipped later pedestrians.
- Fix: native/dolls.inc releases the brace and applies off-centre blast rotation. native/crowd.inc accounts for vehicle height, limb impacts and lighter tumbling beyond the limit. native/doll_checks.inc exercises overflow and adult injury settings.
- Checked with: Inspected car and blast frames. Dolls, cars, traffic, riders, wounds, arms, blast and fixed tower passed. Full ragdoll tower gap 0.008 m. Overflow checked numerically.
- 2026-12-29, Codex, commit 526dff7

### F063 Tower office floors look too empty during working hours.
- Cause: Tower workstations lacked posts and indoor range filtered out other floors.
- Fix: posts.mjs and native/crowd.inc expose smart desks over multiple floors within existing limits. routines.mjs and native/routines.inc set hourly occupancy with Studio shifts.
- Checked with: Packed British map. Native pilot counted 346 of 519 desks at 10 and 17 at 22. Nearby live workers spanned 26 m without duplicate keys. Inspected occupied glass office and passed people and ride.
- 2026-12-30, Codex

### F062 Scared people flail their arms and lack believable expressions and varied reactions.
- Cause: Blink blending clamped wide eyes shut to neutral. The flinch had only three keys and seated panic repeated raised-arm loops.
- Fix: face-rig.mjs and native/face_rig.inc reshape six faces. native/crowd.inc and gestures.inc layer gaze, blink, breath and recoil. Studio Flinch, Duck and shield, Panic run and Brace for fall keys updated.
- Checked with: Inspected in-game neutral, fear, hurt and happy portraits and impact frames. Studio faces and moves smoke, ten targeted tests, native people, moves, riders and walk passed.
- 2026-12-29, Codex, commit 526dff7

### F061 Residents stay seated in the living room when their wall is destroyed.
- Cause: Indoor posts could be reused after the surrounding wall was destroyed.
- Fix: native/room_life.inc, crowd.inc and crowd_choices.inc check nearby lost structure, partitions and support, interrupt sitting and suppress unsafe posts. Door swings are excluded.
- Checked with: Native people --routines removed a wall 2.31 m from the occupied pilot seat. The resident left it, moved about five metres and the seat stayed unsafe. Native walk and people passed.
- 2026-12-30, Codex

### F060 Fullscreen seems to crash the game
- Cause: Changing between popup and framed styles removed WS_VISIBLE, leaving a running window missing from the taskbar.
- Fix: native/screen.inc restores the window first, keeps it visible in both styles, requests a visible frame change and refreshes client size.
- Checked with: menu --test-display at 3840 by 2160 passed four switches on an isolated Windows desktop, including IsWindowVisible, frame presentation and GL error checks.
- 2026-12-29, Codex, commit f695778

### F059 GHOSING TEXTURES ON GUNS WHEN THE GUN IS MOVING
- Cause: The temporal filter projected hand geometry as stationary scenery despite its special depth.
- Fix: native/settle.inc rejects old colour on the held model and the background it uncovers. arsenal_mesh.inc projects relative to the eye and filters fine material detail.
- Checked with: Ran arms --taa, inspected launcher pan and stop frames and all four sights. Saved street replays alone omit the held model.
- 2026-12-29, Codex, commit f695778

### F058 Player confirmed moving gun ghosting as in F059
- Cause: The temporal filter projected hand geometry as stationary scenery despite its special depth.
- Fix: native/settle.inc rejects old colour on the held model and the background it uncovers. arsenal_mesh.inc projects relative to the eye and filters fine material detail.
- Checked with: Ran arms --taa, inspected launcher pan and stop frames and all four sights. Saved street replays alone omit the held model.
- 2026-12-29, Codex, commit f695778

### F057 Player confirmed moving gun ghosting as in F059
- Cause: The temporal filter projected hand geometry as stationary scenery despite its special depth.
- Fix: native/settle.inc rejects old colour on the held model and the background it uncovers. arsenal_mesh.inc projects relative to the eye and filters fine material detail.
- Checked with: Ran arms --taa, inspected launcher pan and stop frames and all four sights. Saved street replays alone omit the held model.
- 2026-12-29, Codex, commit f695778

### F053 CLIPING TEXTURES ON OUTSIDE OF TOWERS
- Cause: Storey bands overlapped by 20 cm and the slab edge shared the facade plane.
- Fix: towers.mjs joins bands and posts at the floor seam and puts the cladding 2 cm beyond the slab.
- Checked with: tests/tower-faces.test.mjs checked facade clearance and adjoining storeys for both reported tower designs.
- 2026-12-29, Codex, commit f695778

### F052 FLASHING TEXTURES ON THE STANDS YOU CAN SEE ON THE BACK LOOKS LIKE TEXTURE CLIPPING
- Cause: The metal base extended 10 cm into the top cap with coincident end faces.
- Fix: lobbies.mjs ends each gate base at the underside of its cap.
- Checked with: tests/tower-faces.test.mjs checks all six gates on each of the two reported tower designs.
- 2026-12-29, Codex, commit f695778

### F051 RECTSNGLE SMUDGING AROUND CRALING NPC
- Cause: A standing motion box around a prone person carried the road pixels with them.
- Fix: native/crowd.inc skips that box for crawling, down and rising poses.
- Checked with: Ran wounds --taa and inspected crawling frames. The original saved street replay did not restore the person.
- 2026-12-29, Codex, commit f695778

### F049 PLAYER REMANS SEATED OUTSIDE THE PLANE CABIN ON A CRASH
- Cause: The pilot and the camera stayed at the original controls as the nose folded.
- Fix: native/flight_shape.inc, flight.inc, fleet05.inc and models06.inc use one deformed eye position for both players, cockpit and outside views.
- Checked with: Deck check tested a crushed cockpit on every offered aircraft. Inspected the Concorde replay.
- 2026-12-29, Codex, commit f695778

### F046 The blue and yellow roof stays in mid-air after the player knocks out the supports with a sledgehammer.
- Cause: The roof was released but could settle upright on its thin centre post.
- Fix: physics_contact.inc checks the footprint of tall detached fixtures and tips those balancing on a narrow base.
- Checked with: The saved hammer sequence reproduced the floating roof. Replayed it after the fix and saw it tip onto the broken walls.
- 2026-12-28, Codex, commit 63adf00

### F045 Another shopfront view at the Disney shop after two more edits. Check small shop blasts against F042 and F044. Retain collision for actual structural debris and verify people and cars can still climb a large collapse.
- Cause: Small hits and glass could enter a growing masonry heap.
- Fix: sections.inc and heap_pieces.inc keep small fragments physical. Only landed masonry from a major collapse can feed a heap.
- Checked with: Replayed F042 to F045, inspected the roof and shop views and measured zero heap volume in all four final runs. Blast, arms, walk and cars passed.
- 2026-12-29, Codex, commit a0ad261

### F044 Shopfront damage makes large rubble piles grow in the aisle too. Keep light fittings, glass and displays separate from structural mass, and deposit dense debris only where and when it actually lands.
- Cause: Small hits and glass could enter a growing masonry heap.
- Fix: sections.inc and heap_pieces.inc keep small fragments physical. Only landed masonry from a major collapse can feed a heap.
- Checked with: Replayed F042 to F045, inspected the roof and shop views and measured zero heap volume in all four final runs. Blast, arms, walk and cars passed.
- 2026-12-29, Codex, commit a0ad261

### F043 Upward view of F042. Hits at heights 26 and 25 m. arcades.mjs uses deep blocks for the glass dome. Separate glass by original part before pooling debris. Use thin shards at the landing surface. Check the remaining roof strips for lost support.
- Cause: Small hits and glass could enter a growing masonry heap.
- Fix: sections.inc and heap_pieces.inc keep small fragments physical. Only landed masonry from a major collapse can feed a heap.
- Checked with: Replayed F042 to F045, inspected the roof and shop views and measured zero heap volume in all four final runs. Blast, arms, walk and cars passed.
- 2026-12-29, Codex, commit a0ad261

### F042 Large stone piles grow on the floor below the glass dome after two rocket hits. The player wants substantial rubble for real collapses. physics_contact.inc and sections.inc can feed glass into the ground pile, even mixed with other materials. heap.inc expands incoming volume by 55 percent and raises it over several ticks.
- Cause: Small hits and glass could enter a growing masonry heap.
- Fix: sections.inc and heap_pieces.inc keep small fragments physical. Only landed masonry from a major collapse can feed a heap.
- Checked with: Replayed F042 to F045, inspected the roof and shop views and measured zero heap volume in all four final runs. Blast, arms, walk and cars passed.
- 2026-12-29, Codex, commit a0ad261

### F041 Camera x=445.39 after the step. Same grid boundary as F038 and F039. The far aim point is outside both grids. Check the nearer surfaces separately and isolate lamp and sun shadows if the far wall changes.
- Cause: The shading fell off from the snapped grid centre and could jump when the grid moved.
- Fix: renderer.inc uses the actual uploaded grid centre and fades shading with camera distance.
- Checked with: Compared both pairs of shopping centre views across x=446 and checked the wall shading.
- 2026-12-28, Codex, commit 63adf00

### F040 Same shading change as F038, looking along the escalators. Camera x=446.32 before the step.
- Cause: The shading fell off from the snapped grid centre and could jump when the grid moved.
- Fix: renderer.inc uses the actual uploaded grid centre and fades shading with camera distance.
- Checked with: Compared both pairs of shopping centre views across x=446 and checked the wall shading.
- 2026-12-28, Codex, commit 63adf00

### F039 H&M after crossing x=446. street_light.inc moves its lighting grid centre from 448 to 444. In renderer.inc the shade weight at x=430.2 can jump from zero to full. Use the actual uploaded grid centre for sampling and fade by continuous camera distance within safe bounds.
- Cause: The shading fell off from the snapped grid centre and could jump when the grid moved.
- Fix: renderer.inc uses the actual uploaded grid centre and fades shading with camera distance.
- Checked with: Compared both pairs of shopping centre views across x=446 and checked the wall shading.
- 2026-12-28, Codex, commit 63adf00

### F038 Shading pops in and out when walking a short distance through the intact shopping centre. First view towards H&M.
- Cause: The shading fell off from the snapped grid centre and could jump when the grid moved.
- Fix: renderer.inc uses the actual uploaded grid centre and fades shading with camera distance.
- Checked with: Compared both pairs of shopping centre views across x=446 and checked the wall shading.
- 2026-12-28, Codex, commit 63adf00

### F032 A380 engines appear to float outside their housings in rear view. Dark circular parts above the left wing and below the right wing with no damage recorded.
- Cause: The outer fans spun around their positions before the model was enlarged.
- Fix: flight.inc reads the outer shaft from the packed mesh and passes it to the shader.
- Checked with: Both rear views show seated fans. The measured hub was 30.7980 and -1.9470 metres. Wings passed.
- 2026-12-28, Codex, commit 63adf00

### F031 A380 engines appear to float outside their housings in rear view. Dark circular parts above the left wing and below the right wing with no damage recorded.
- Cause: The outer fans spun around their positions before the model was enlarged.
- Fix: flight.inc reads the outer shaft from the packed mesh and passes it to the shader.
- Checked with: Both rear views show seated fans. The measured hub was 30.7980 and -1.9470 metres. Wings passed.
- 2026-12-28, Codex, commit 63adf00

### F028 Broken shop glazing turns into smaller black framed panes along the bottom of the opening.
- Cause: Cut panes inherited frames based on the dimensions of their fragments.
- Fix: renderer.inc draws cut glazing without new procedural trim.
- Checked with: Replayed both shopfront hits and inspected the openings. Blast and arms passed.
- 2026-12-28, Codex, commit 63adf00

### F027 Shooting full-height shop glass leaves a smaller white house-style window inside the opening.
- Cause: Cut panes inherited frames based on the dimensions of their fragments.
- Fix: renderer.inc draws cut glazing without new procedural trim.
- Checked with: Replayed both shopfront hits and inspected the openings. Blast and arms passed.
- 2026-12-28, Codex, commit 63adf00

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
