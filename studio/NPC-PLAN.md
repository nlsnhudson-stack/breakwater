# People who notice what happens

Design goals for F061–F065. The sections below include work beyond the current pilot.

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

## 2a. Weight, impacts and blast injuries (F064)

Use GTA IV as a visual benchmark for the transition from trying to stay upright to losing control. Keep Breakwater's cartoon proportions. Prioritise credible motion before extra injury effects. Review at gameplay speed and quarter speed from the pavement and driver's seat.

### Find the rigid flight first

In native/dolls.inc the existing solver has eleven weighted parts, joint limits and sleep. In native/crowd.inc throwDown only attempts a full ragdoll inside 78 m. Dolls::start declines new starts at 40 awake, with storage for 160. Blasts already push individual parts and car impacts already vary by height. Check which path the player actually saw before tuning. Log distance, allocation result, joint angles, spin, airborne tone, sleep reason and solver failures. Compare a lone adult with a crowd across both limits. Look at the simplified pose, the handover from running and the airborne joint targets separately. Do not loosen all joints or remove the caps.

- Preserve each limb's motion from the last two poses. Clamp bad samples after a camera cut. Apply the impact where contact occurs. Let momentum and joint limits carry it through the body. Keep enough stiffness for a conscious brace, release it when control is lost. No repeating airborne kicks, forced flips or bracing after death.
- Car test. A slow clip prompts a step or a stumble. A low bumper catches the legs first and the torso may fold onto the bonnet. A high front pushes the torso away. A corner strike turns the body sideways. Resolve subsequent bonnet, windscreen, kerb and road contacts against moving surfaces. Avoid repeated launches from the same overlap.
- Blast test. Compare front, side, low and sheltered explosions. Use differences in exposure to drive rotation. Limbs lag the torso, then fold on landing. A centred push need not spin. Reject stiff straight flight, rubbery stretching, clipping, jitter and abrupt pose changes.
- Prioritise nearby and clearly visible impacts. When full simulation is unavailable, use a cheaper rotating torso and articulated limbs with limited joint motion and ground contact. Preserve pose and velocity on swaps. Author protective gestures and recovery in Studio Movements. Resolve contacts in physics.

### Optional stronger gore for adults

Offer reduced and full effects. Use a game-only blast severity score from event strength, distance, cover and exposure of each body region. Sample shielding before the blast removes the wall. Do not treat radius alone as pressure. Minor events knock people off balance. Severe exposure can be fatal without separation. Only extreme local exposure can detach an exposed limb. Ordinary car impacts and tower collapses do not automatically detach limbs. Children remain unharmed.

Prototype detachable clothing and matching stylised wound surfaces as editable parts in Studio People with a joint preview. Check which pieces can already be hidden independently. If missing, add joint groups and a detached preview there before authoring. This costs more than a single baked variant but supports different outfits. In native/dolls.inc release the matching constraint once, preserve the part's current velocity and stop driving it. Keep rendering, hit tests, stains, rescue and saved poses consistent. Cap active fragments and stain updates. Test cover, repeated blasts, save and reload and both effect settings. Changing visuals must not alter who survives.

### Tower collapse cost

A fatal crush ends decision making immediately. Use actual lost support and debris contact, so occupants in intact sections can still escape. Resolve hidden casualties in groups by affected floor, keeping identity and final location. Avoid creating a full physical body for every unseen occupant. Exposed people must fall with the structure, including when the camera is flying overhead.

Only freeze a pose once the supporting rubble is stable. Cache the final joint transforms independently of the active pool. Wake locally if support shifts, a car hits or rescue moves the body. Never leave a body suspended, erase a visible casualty when a slot is reused or revive a confirmed fatality. Sleeping saves solver time. Drawing, shadows, contact checks and storage still cost something.

Benchmark the same collapse with the current population, added workers, then full injury effects. Compare peak collapse and settled rubble separately. Count active, simplified and sleeping bodies, detached parts, missed allocations and frame spikes. Run the car and blast cases first, including 39, 40 and 41 active bodies and impacts either side of 78 m. Keep the overall frame budgets below shared across all stages.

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
