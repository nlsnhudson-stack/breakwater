# People who notice what happens

Design goals for F061–F065. The sections below include work beyond the current pilot.

## Next build

The player cleared the remaining work here on 1 January 2027. Do not start or suggest it unless asked. This file keeps the design and acceptance tests.

### 1. Give passengers a route they can actually follow

<!-- topics: aircraft people -->
Begin with a repeatable occupied A380 and a single-deck aircraft. Reproduce the queue against the wall reported in F048 before assigning a cause. Check F050 in a freshly damaged cockpit as the replay can omit the affected rider. Log rider, deck, attached section, chosen goal, last progress, obstruction, reroute and point of exit. Record the current cost and the numbers escaping, trapped, incapacitated and waiting.

<!-- topics: aircraft people -->
In native/passengers.inc exits already considers an open doorway, the broken end and some tears. It largely ranks by distance along the cabin. The fallback can place an unseen survivor outside. Replace that shortcut with a continuous route through actual space. Reuse the opening checks in native/wreck_ways.inc where player and passenger clearance agree. Build one shared route graph per connected cabin section using seat rows, cross aisles, galleys, doors, deck links and surviving stairs. Verify which links really exist for each model. Never join overlapping decks by proximity. A detached tail keeps its own routes and moving frame.

<!-- topics: aircraft people -->
For each usable door, deployed steps, torn end or breach, test the approach, body clearance through the opening, support beyond it and a safe way down. Reject fire, crushing debris, excessive drops and missing floor. A large opening overhead is not an exit by itself. Once the wreck settles, use world gravity to find support on a side wall or ceiling. Allow a crouch, crawl or climb only where the corresponding motion fits. While airborne, stay restrained or seek support and move away from breaches. An airborne hole is a hazard.

<!-- topics: aircraft people -->
Share exit costs by mobility and deck. Give each passenger a short memory of the last obstruction, nearest known safe path and current queue. Let the aisle clear before window seats move. Reserve narrow passages briefly and release them on a fall, interruption or loss of progress. Reconsider when the route changes or the queue stops, with a small preference for continuing a viable route. If no route exists, wait in a supported spot, signal for help and retry when conditions change. Hand over to the street crowd only after crossing the opening and reaching safe ground. Keep this true off camera too.

### 2. Make passengers react to the aircraft

<!-- topics: aircraft people physics -->
Start with the forces already felt by each passenger in native/passengers.inc, including local rotation, effective gravity and airPull. A smooth coordinated turn need not throw anybody. Someone belted stays in their seat, tenses, plants their feet, grips the arms or braces. An unrestrained passenger widens their stance, takes a recovery step and reaches toward an intact seat back, armrest, galley rail or fixed partition. Look toward the intended grip before extending the hand. If already inverted, use the actual supported surface. Never walk normally on an unsupported floor.

<!-- topics: aircraft people physics -->
Check hand reach, free space, shoulder limits and relative speed before contact. Keep the hand attached in the moving fitting's local coordinates. Let the other hand take weight if it can reach. Feet can slip and the torso can swing. Let sustained load, fatigue, injury, a second impact or a failed fitting break the hold. Preserve velocity when releasing to physics. Test a brief decompression pull, a sustained airflow case and recovery as the pull subsides. Use the existing airflow calculation once. Do not derive physical force from the visual streaks in native/cabin_rush.inc. If a seat tears away the passenger cannot stay anchored to the old cabin position.

<!-- topics: people aircraft studio -->
Prioritise short, connected movements. Start with unbuckling, getting up, shuffling past knees, stumbling left and right, a missed reach, one-hand catch, two-hand brace, slip, hang, release, landing on knees and getting back up. Follow with squeezing through a row, stepping over debris, crouching through a breach and lowering feet over a sill. Blend by load and vary reaction timing. Keep fingers, elbows, feet and heads clear of seats and walls. Show breathing and eye movement once safe. Test front, rear and profile close-ups in both views.

<!-- topics: studio aircraft people -->
Studio decision before contact authoring. Movements already edits timed hand, foot and body poses. Add contact start and end markers, left or right hand, release and a seat preview to Movements. Let the aircraft editor expose grip points and usable deck links on existing fittings, with a reach and clearance preview. Store authored data in Studio. The engine owns forces, reach tests, route choice and contact failure. This costs more initially than one fixed seat pose, but works across cabin layouts and lets the player correct grips without recompiling. A smaller first option uses existing movement keys and engine-derived points on seat backs only. It has less precise contacts and no custom rails. Choose the scope before implementing the tools.

### 3. Make the rest of the cabin believable

<!-- topics: aircraft people -->
First add cabin crew pointing to a working exit, redirecting queues when it fails, and checking rows after landing. Give passengers reasons to be in an aisle during calm flight, such as returning from a toilet or putting a bag away. Add belt checks when the sign changes. On a rough landing show a pause to look around, then a deliberate release and movement. Later add a companion waiting for a slower traveller, helping somebody stand and moving away from the wreck after escape. Protect children, keep fatal impacts final and preserve the existing massive crash rule. Helping and paired hand contact need their own animation checks.

<!-- topics: aircraft people performance -->
Pass gates include a blocked near door, a newly opened exit, a hole too small, a clear hole with an unsafe drop, a severed stair, an isolated upper deck, two competing queues, a rolled wreck, a failed handhold and no available grip. Follow a passenger on screen and replay off screen with the same starting conditions. Reject wall crossings, duplicates, unsupported hands, invisible transfers and queues that never release despite a valid alternative. Run air, belts, deck, exit, holes, wreck and crash checks on the work build, then compare F033 and F037 separately. Keep contact solving local, reuse shared routes and wake expensive bodies only for real interactions. A full simulation budget must never make an injury or hazard disappear.

### 4. Crowd density after the cabin pilot

<!-- topics: people maps performance -->
Measure current native/crowd.inc limits first. The shared pool holds 600, with targets of 320 walkers and 250 stationed people. Protect existing residents, emergency capacity and both cameras. Start within these limits. The following are experimental visible populations around a location, never simultaneous quotas. Count queue spaces and real walking room before adding anyone.

| Area | Busy | Quiet |
| --- | ---: | ---: |
| Metrocentre | 350-600 | 15-40 |
| City centre | 300-500 | 50-100 |
| Main station | 180-350 | 15-40 |
| Airport terminal | 250-450 | 40-100 |
| High streets | 150-300 | 15-40 |
| Offices | 200-400 | 10-30 |
| Seafront and pier | 150-300 | 10-35 |
| Hospital | 80-160 | 35-70 |
| Supermarket | 70-150 | 5-15 |
| Pubs | 60-150 | 5-15 |
| Parks | 50-120 | 0-10 |
| Industry | 40-90 | 5-15 |
| Residential streets | 15-45 | 2-10 |
| Villages | 15-40 | 2-8 |
| Countryside | 0-8 | 0-2 |

<!-- topics: people performance -->
Trial full decisions at 30-60 Hz within 25 m, 10-15 Hz to 60 m, shared routes at 2-5 Hz to 150 m and simplified groups at 1 Hz to 350 m. Beyond that keep aggregate demand and existing named assignments. Interpolate visible motion every frame. Promote by danger, visibility and interaction ahead of distance. Preserve appearance and destinations during transitions. Reserve both views, anticipate fast vehicles and never remove someone in sight. Share poses with different phases, batch compatible figures and skip hidden room detail. Test 80-120 nearby full brains before attempting 1,000-2,000 visible figures. Distant figures beyond the current pool require a cheaper representation.

<!-- topics: studio maps people -->
Proposed Studio Population page for hand-drawn zones, building and floor capacities, hourly curves, group sizes, destinations, queue points, pedestrian flow and a live cost heatmap. This is more work than hardcoding a mall trial but supports reusable district tuning. Keep map placement manual. Start with queues, browsing, food court and both escalator directions at the Metrocentre. Then test station arrival waves, airport gates, offices at lunch, school and commuter peaks, seafront groups, evening pubs and quiet overnight streets. No full-map daily life simulation in this phase.

<!-- topics: people performance -->
Target ordinary views near 60 FPS. Test the proposed total crowd costs of 2.8 ms CPU and 2 ms GPU separately against the existing incremental gates below. CPU estimates are 0.6 ms decisions, 0.6 ms routes, 0.8 ms movement, 0.5 ms animation and 0.3 ms population management. Measure before raising the caps. Cut distant pose frequency and redundant route work first. Compare normal foot, driving, fly-by, split-screen and emergency runs, with heavy destruction reported separately.

### Testing the pilot

One day takes an hour of unpaused play at normal speed. Daylight, sunset and night are shortcuts on the same clock. See Settings for the time. Two guards stand beside the fixed glass panels at each bank of tower gates. Smart desk occupancy varies by hour. Nearby people still share the existing crowd limits.

In Studio open **Shifts**. Pick a resident, assign a home seat and an office desk, choose hours and optionally a lunch spot on the same floor. The preview counts assignments. Live numbers can be lower due to blocked chairs, danger, distance and crowd limits. Check the walking route separately. The four example residents use the City offices and three townhouses. Their shifts and the peak percentage live in library/routines.json. Rebuild the map and game together to apply edits. Verify assigned seats when changing the map.

Build a separate pack and check the pilot from the studio folder.

    node --max-old-space-size=8192 packjob.mjs "maps/British map.bwmap" native/work/shift.bwworld
    node tools/engine.mjs build
    node tools/engine.mjs check "people --routines --guards --people-shots --commute" --work-map
    node tools/engine.mjs log people "SHIFT|FAIL"

### Original brief
 Start with one furnished house and one existing office tower. Judge them from the sofa, pavement, opposite windows and a passing aircraft.

## Art direction and everyday life

Keep the cartoon proportions, colours and expressive faces. Make the acting believable through weight, timing, eye contact and reactions to other people. Test at normal controller distance first. A silhouette should tell the story before a close-up adds detail.

Build everyday acting into the first house and tower tests, before adding schedules.

- At home one resident turns down the TV when someone speaks. The other pauses in the doorway, waits for an answer and carries on. When the wall goes, one reaches back to beckon the other out.
- At work a colleague leans over to point at a screen. The seated worker stops typing and follows their finger. A third person waits for the aisle to clear. After a bang the closest worker ducks first and the others turn towards them.
- On the pavement a pair slow down to finish talking, part at a doorway and glance back. A passer-by steps round them. After an evacuation people stay together outside and look back towards the damaged floor.

Use paired Studio movements with shared start and release cues, a reserved space, hand targets and a clean interruption for either participant. Start with the desk pair and the sofa. Only interact with present, usable props. Watch each scene for a minute with sound off. Can the player tell what people were doing, who knows whom and who noticed trouble first? Reject synchronised loops, sliding feet, frozen smiles and conversations that continue through a collapse.

## 4. Give familiar people a day

Add a People schedule editor in Studio linking a stable identity to home, workplace, breaks, optional stops and time windows. Preview who is present by hour. This is more work than scripting one family, but makes the next building editable. Start with a few households and a team in the pilot tower. No full-map daily simulation.

Derive unseen activity from the clock and a stable seed. Save exceptions such as injury, displacement and interrupted trips. Use one identity across all locations. While followed, a worker must actually finish typing, get up, use the stairs, leave and travel. Allow delays. Never teleport to catch up. Test following one person home, revisiting after a save and destroying their home while they are away.

## Performance gates

Proposed extra frame time for the whole feature is at most 0.5 ms in ordinary play and 1 ms in a busy tower. Measure first. Face keys and clock lookups are low risk. Simultaneous routing, extra visible bodies, shadows and active physics are the expensive cases. Start within existing limits. Reduce distant pose update rates and share more routes before increasing counts. Preserve immediate danger and building detail.

Compare three matched runs per version with the same camera, seed, resolution and damage. Record median and 99th percentile frame time, crowd CPU time, GPU time, route requests, visible figures, active dolls and worst evacuation spike. Run on foot, drive past, fly past, then repeat the fixed tower route in UNFINISHED.md and F033/F037 separately. Verify the camera actually sees the workers. Treat existing crash performance as a separate constraint. Reject repeatable crash regressions.

## References

- [Ubisoft on Watch Dogs Legion](https://news.ubisoft.com/en-us/article/4po3S9Pwp1YcgBmGPmQxAh/watch-dogs-legion-the-tools-that-built-london) describes consistent schedules. Borrow continuity for people the player follows.
- [IO Interactive on Hitman Absolution](https://media.gdcvault.com/gdceurope2012/Presentations/Programming/Kasper_Fauerby_Programming_CrowdsInHitman.pdf) describes ambient crowds and panic evacuation. Apply that distinction to office floors.
- [Game Developer on GTA IV and Euphoria](https://www.gamedeveloper.com/game-platforms/product-i-grand-theft-auto-iv-i-using-naturalmotion-s-euphoria) documents procedural animation. The balance and reaction ideas above are a Breakwater design using its existing tools.

## Street people overhaul (2 January 2027)

<!-- topics: people -->
The player asked for a massive overhaul of everyday behaviour and animation. What reads as crude is between the poses. People stop from full pace in one tick, rotate with their feet still, reverse in a snap, part only once they already overlap and stroll away from a disaster as if nothing happened.

<!-- topics: people -->
Priorities are fear, solid holds and falls. Escape routes stay as they are. Built and checked on a copy of the last commit.

<!-- topics: people -->
Fear, in native/fear.inc. Soul::dread runs from 0 to 1 and fades over about a minute. It rises when a wall or floor nearby goes, somebody is killed in view, or a plane passes close. It changes the pose, the walk, where they look and what they do next. Nobody takes out a phone in a wrecked room. Everybody on the floor hears a wall go, and so does next door. Anyone held up on the way out stays frightened. Before that they dropped back to an idle pose with folded arms.

<!-- topics: people -->
Holds, in the same file. A frightened person looks for a real wall or rail with rays, puts the hand on that surface and lets go when it is no longer there. With nothing in reach they hold themselves instead of thin air.

<!-- topics: people -->
Falls, in native/reflex.inc. Somebody shoved fights to stay up, then puts hands to the ground and protects the head, then curls up if hurt. The dead, anyone torn apart and everyone in a cabin skip it. Failed first: letting people balance as they step off a ledge held them upright all the way down, so they landed feet first at full speed and the hips folded the wrong way (1.37 radians past the limit). Stepping off now sets Doll::steady to zero. Across 96 varied falls none fails.

<!-- topics: people -->
Movement, in native/manner.inc. Brake over several steps and ease off again. Turn at a limited rate, slowing for a sharp turn, with small steps when turning on the spot. Blend walking into standing by pace. Lean into a start, back from a stop and with the slope. Head leads, shoulders follow, feet last.

<!-- topics: people -->
Behaviour, in the same file. Look about three seconds ahead and drift aside before a meeting, including for the player. Couples match pace and wait for one another. Move to the edge of the pavement before stopping with a phone. Glance at runners, somebody on the ground or whatever others are staring at. Join a rush when enough people run past. Stay wary for a minute after a scare, walking faster, looking back and not stopping for a phone. Somebody barged by the player staggers, then gives them a look.

<!-- topics: people performance -->
Result on the same street, before and after. Hard stops 55 to 29, snap turns 427 to 0, people too close 260 to 17, crowd step 0.11 to 0.14 ms. Repeat with `check manner`, and add `--manner-shots` for pictures. Keep walk, people, dolls and moves passing. Children stay safe and nobody loses an escape route.

<!-- topics: people emergency-services aircraft -->
Left to the fault session: limbs, gore and blast throws (F097), cabin bracing (F093), crews and rescue. Shared files crowd.inc, figures.inc and dolls.inc get small hooks only.
