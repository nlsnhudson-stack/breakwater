# People who notice what happens

Design proposal for F061–F063. No runtime changes. Start with one furnished house and one existing office tower. Judge them from the sofa, pavement, opposite windows and a passing aircraft.

## Art direction and everyday life

Keep the cartoon proportions, colours and expressive faces. Make the acting believable through weight, timing, eye contact and reactions to other people. Test at normal controller distance first. A silhouette should tell the story before a close-up adds detail.

Build everyday acting into the first house and tower tests, before adding schedules.

- At home one resident turns down the TV when someone speaks. The other pauses in the doorway, waits for an answer and carries on. When the wall goes, one reaches back to beckon the other out.
- At work a colleague leans over to point at a screen. The seated worker stops typing and follows their finger. A third person waits for the aisle to clear. After a bang the closest worker ducks first and the others turn towards them.
- On the pavement a pair slow down to finish talking, part at a doorway and glance back. A passer-by steps round them. After an evacuation people stay together outside and look back towards the damaged floor.

Use paired Studio movements with shared start and release cues, a reserved space, hand targets and a clean interruption for either participant. Start with the desk pair and the sofa. Only interact with present, usable props. Watch each scene for a minute with sound off. Can the player tell what people were doing, who knows whom and who noticed trouble first? Reject synchronised loops, sliding feet, frozen smiles and conversations that continue through a collapse.

## 1. Break the living-room wall (F061)

First reproduce with a small breach, a whole wall and a floor failure separately. Record the damaged section, room, nearest seated person's state, alarm delivery tick, decision tick and chosen route. In native/crowd.inc, AtPost can already respond to an alarm. Check whether damage actually sends one, whether the tick equality test misses it and whether an empty seat is filled again. These are hypotheses.

- At map load associate occupied posts with building, floor and a room or connected area. Use the actual wall bounds and both adjoining spaces. Keep a fast reverse lookup from a damaged section. Where rooms are ambiguous, add editable room boundaries and exits in Studio's building editor.
- From native/sections.inc and physics_contact.inc collect meaningful changes such as a breach, falling ceiling or lost support. Merge by area per simulation step. Never issue one crowd scan per brick. Process direct danger before ordinary activities. Keep alerts pending until consumed or superseded.
- Someone on the sofa flinches in place, turns away, shields their head, plants their feet and gets up on the clear side. Losing the floor interrupts this immediately. Someone behind a closed door hears a bang and investigates cautiously or backs off. Seeing debris or hearing people flee escalates concern. A small chip warrants a glance.
- Mark damaged seats, exposed edges and blocked doors unsafe. Extend native/crowd_choices.inc and paths.inc to share exit costs per floor, then check the next few steps locally. Recompute when a connection changes. Queue at doors, switch stairs if blocked, or retreat to intact space and signal for help if cut off. Never run through the hole. Recheck before returning, even after the alarm expires or the camera leaves.
- Pass when every directly exposed occupant interrupts their activity, no replacement sits in danger, neighbouring rooms respond proportionately and a newly opened safe route is used. Repeat while looking away and returning.

## 2. Make fear readable (F062)

Use Studio Movements (move-panel.mjs and moves.mjs). Existing keys control shoulders, hands, eyes, lids, brows and mouth. Review the escape run, shield and native/gestures.inc blends on camera before replacing anything. Check face visibility in native/figures.inc at gameplay distances.

Author a first set of seated and standing flinches, left and right rises, protective duck, low sprint, hesitant backstep, peer from cover, beckon and shaking recovery. Give each a trigger and an exit pose. Test a blink and shoulder recoil in the first 0.15 seconds, eyes finding the threat before the head, then weight shifting over a planted foot. Keep arms purposeful. Sustain tension with breath and short glances. Fade back to normal slowly. Vary timing and choices by person, danger and available space. Repeated impacts can redirect movement without restarting the same clip.

For adult hits, use the existing posed hit location, direction and support state in native/wounds.inc. A near miss prompts a duck. A shoulder hit interrupts the arm swing and turns the torso. An injured supporting leg can buckle, while an airborne foot can land badly. Try a corrective step only with clear ground, brace only within reach of a real surface. Pass the current pose and velocity to native/dolls.inc when balance fails. Respect existing injury outcomes and child protection. Start with authored reactions and short physics corrections on at most four nearby adults. Test standing, running, stairs, chairs and repeated hits. Check continuity frame by frame.

## 3. Populate the tower (F063)

Audit posts.mjs and exported posts per floor first. Count available desks, accepted placements and rejection reasons. In native/crowd.inc indoor candidates currently need to be within 50 m and roughly 6.5 m vertically. The shared limits are 250 placed and 600 total. Raising only the caps will miss distant floors.

- In Studio add a floor occupancy preview to the building editor with shift, activity, capacity and exit checks. Start with 60–75% of usable workstations staffed at peak, varied by team. Include quiet meeting rooms, a lunch dip and late cleaners. Use existing editable furniture positions. Check that every occupied area has a viable route before damage.
- Keep a cheap roster per floor. Prioritise visible windows by projected size and approach speed, including both split-screen views. Draw distant workers using shared sampled poses with varied timing. Promote the same person before close inspection or interaction, preserving pose, outfit and activity. Reserve capacity for streets and emergencies. Never remove a visible person to meet a budget.
- On damage update the roster immediately, including distant visible reactions. Handle impacts and lost support even at a distance. Use shared escape routes for groups. Keep close contacts individual. Test a fast fly-by, zoom, entry, evacuation and full collapse. Reject visible swaps, duplicated people, frozen figures over missing floors or an empty pavement.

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
