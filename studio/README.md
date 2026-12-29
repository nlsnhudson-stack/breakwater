# Breakwater Studio

Studio is where everything in Breakwater is made: buildings and their rooms, objects, vehicles, ships, and the maps they go on. What you see in it is drawn by the game's own engine. [BUILD.md](../BUILD.md) says how to build it and the game. Open **Breakwater Studio.lnk**, or run `npm.cmd start`.

## Make: buildings, fronts, rooms and objects

Open **Make**. It builds whole things from a few settings, using the parts of the original Bell Street.

- **Building** has ten new styles (Victorian terrace, Georgian townhouse, Edwardian villa, Interwar semi, Cottage, Farmhouse, Mansion block, Council flats, Shop parade, Office block) and the seventeen original Bell Street types. Choose width, floors, colours, door, shop name and interior. **Where** puts the building on one of the 34 Bell Street plots in a new project. The original house is not changed.
- **Del Boy flats** is the first master building: one interior, several fronts. A tower of 2 to 20 floors with a lift, stairs, two flats to a landing and one retro lounge with a cocktail bar. **Front** changes the outside only: concrete balconies, precast panels, red brick or refurbished cladding.
- **Facade** is a street front on its own. Select a plain wall and choose **Replace the selected flat wall** to swap it for a detailed front of the same size and direction.
- **Room** furnishes a room of any size. Furniture keeps clear of doors and windows and every piece can be reached. Very small rooms leave out what does not fit.
- **Object** places one piece of furniture or street furniture.

Everything stays editable. Select an item and change its settings, or use **Try another** for a different variation. A rebuild replaces hand edits to that item. Undo restores them. Stretching an item by hand turns it into ordinary blocks.

**How flat is it?** compares one side of an asset with the average of the 34 Bell Street fronts: how much of the wall is flat, and how deep the relief is.

```powershell
node studio.mjs styles
node studio.mjs build "Victorian terrace" 63023
node studio.mjs relief "Victorian terrace plot 24" Right
```

`tools/import-bell.mjs` translates the engine's Bell Street source into `bell-recipes.mjs`. Run it again after the street changes in the engine. `tests/bell.test.mjs` rebuilds all 34 buildings and compares them block by block.

New houses and shops hold roughly 2,700 to 12,500 blocks, and a 16-floor tower about 50,000. One project holds 400,000 blocks and a street 500,000 with its doors, room for about seven towers. Drawing thins out with distance, but every block stays in memory while you play.

## Masters and linked copies

A master is a building, room, object or any selection that you want to repeat. Copies stay linked to it.

- Make something, type a name under **Save as a master** and press it. That item becomes the first linked copy. To use blocks you built by hand, select them and choose **Make the selection a master**.
- **Make → Masters** adds more copies, in a project or on a Bell Street plot. A copy of a building has its own floors and colours. Shops also have a name, and the Del Boy flats a name and a front.
- **Edit the master** opens the master itself. Every linked copy follows when you save it, the next time its project opens. The status line says how many saved projects follow.
- Hand edits to one copy stay with that copy, even when the master changes. **Unlink this copy** turns it back into ordinary blocks.
- A saved project keeps a copy as its master's name, its own settings and its hand edits. A 16-floor tower takes about 500 bytes in place of 10 MB. In play every copy still takes its full share of memory.

The saved project **Four towers** shows it: one Del Boy flats master, four names and fronts on one street.

Masters are kept in `library/masters`, with older versions in its `history` folder. Send that folder along when you give a project to somebody else. `node studio.mjs masters` lists them.

## Maps

**Map maker** draws and changes maps made from masters. **British map** is the whole region: a city, a port, a seaside town, a market town, villages, farms, a castle, an airport, railways and a river. It opens in about a second.

- **Roads** are drawn freely, from country lanes to motorways, with curves, junctions, roundabouts and slip roads. Where two meet, the junction is made for you. **Bridge** carries a road over water or another road, in seven styles.
- **Water** draws rivers, docks, lakes and sea, with a bank, a beach or a quay wall.
- **Building** places a master beside a road, and **Homes** builds down both sides of one: pick the kind of street, and it mixes the houses, follows the bends and lays the gardens and drives. A building can have its own colours, name, front, weathering and garden.
- **Station** puts a halt on a straight piece of railway and starts the trains. **Crossing**, **Bus stop** and **Traffic lights** go on roads. Bus stops keep 90 m apart.
- **Ship** places one afloat, moored or on a route, and says if it would run aground or meet another.
- **Object** places street, garden, farm, park, beach and castle pieces, and **Vehicle** parks one. **Street furniture** dresses the roads in view with lamps, bins, benches and signs, and can take them away again.
- **Undo** and **Redo** cover everything, on a map of any size.
- **Play what is in view** and the 3D look build only the piece on screen, in about ten seconds. **Play this map** builds all of it: about two minutes the first time, less after that.
- In play, **M** lists the vehicles. Maps have their own weapons: machine gun, rocket launcher, planted explosives and a sledgehammer. Keys **1** to **4** or the wheel change weapon and **G** sets off the explosives. Each map has its own saved game.
- `node tools/make-game.mjs "British map"` puts the game in `game`, a folder that runs by itself.

Maps are kept in `maps`, with older versions in its `history` folder. A map can be 9 km across, with up to 24,999 buildings and 100 million blocks.

The British map is also written out as code, one file for each place, in `tools`: `british-map.mjs` calls the city, towns, villages, castle, airport and railway. Running it makes the map afresh, so **changes made to it by hand in Map maker are lost if it is run again**. To keep both, save your own copy under another name.

## Vehicles on maps

There are 28 built-in vehicles, and one of each. Every London bus on every map is the same London bus. They are in **Fleet**, marked MAP, or select a parked one on a map and choose **Edit this vehicle**.

- **Test → Save for every map** makes your version the one all maps use. **Put the original back** undoes that. Older versions stay in `library/vehicles/history`.
- **Test → Drive it** opens a short test street with the vehicle at the kerb, saved or not. Press E to get in.
- On a map a vehicle goes through what it hits. Each thing it breaks costs some speed. This is **Settings → Fun Car Mode**, which is on for maps unless you turn it off. A light car notices a wall more than a bus does, and with the throttle down nothing stops it dead or throws it back.
- Vehicles that are hit are shunted out of the way, through a wall if need be. Panels, glass and wheels come off, engines catch fire, and enough damage finishes a vehicle.
- **Make** sets how it drives: weight, power, top speed, grip, steering and strength. Power is shared out over the weight, so a heavier vehicle with the same engine is slower but pushes harder.
- Every vehicle rides on springs. Each wheel climbs kerbs and debris up to about a foot high by itself, the body stays level, and a ramp or a heap taken at speed throws it into the air. Buses and lorries are slow away, sports cars pull hard, and only bikes lean into the bend.
- To slide, pull the handbrake (Space) in a bend and then hold the throttle and steer into it. Steer the other way or lift off to straighten up. Rear-wheel-drive and sports vehicles hold it longest.
- Your own car loses deep pieces of its bodywork in a crash, but keeps its engine and wheels longer than traffic does.
- **Make → Suspension and slides** sets **soft springs**, **bounce**, **body lean** and **drift**, where 1 is as built. Body lean at 1 is level; higher adds lean. The styles set them too.
- **Make → Wheels** moves the axles and changes the size and width of the wheels. The wheel blocks move with them. **Cut the body clear of the wheels** opens the arches. **Body height** lifts the body, and the driver goes with it.
- Select blocks and choose what they **belong to**, such as the bonnet or a door. That decides what comes off with them in a crash. New blocks join the nearest part by themselves.

### Shaping a body

The bodies are made of 2 to 4 cm blocks, about four times as many as before. **Make → Body** builds one again from its measurements, round the wheels it has:

- Cars and pickups take a kind (hard top, open top, pickup), a roofline, a front, rear lamps, wheels and every size. Vans, the minibus, the ambulance and the delivery van take the sizes and wheels. Buses, the coach, the lorry, the fire engine, the tractor, the caravan, the motorhome, the ice cream van and the bikes have bodies of their own kind, which the shaper leaves alone.
- A longer or wider body takes its axles and driver with it. After you move the wheels yourself, press **Fit the body to the wheels**.
- **Smallest block** sets how fine it is. Bigger blocks draw faster.
- Blocks you added stay. Edits to the body's own blocks are lost when it is made again, so shape first and add details after. Undo brings them back.

A vehicle you saved before these bodies came in keeps the shape you saved, until you change something under **Body**.

`node studio.mjs vehicles` writes the 28 standard bodies again after a change to `shaper.mjs` or `vehicle-shapes.mjs`.

### Vehicles of your own

**Make → Copy this one** starts a new vehicle from the one on screen. **Bare chassis** leaves only the floor, engine, seats and wheels to build on. You can have 40. They are listed under **Fleet** as YOURS, in the Map maker under **Vehicle**, and in play under **M → Your own vehicles**. Tick **Drives around in traffic** to meet them on the road.

- A vehicle keeps the sound, and the way you sit in it, of the one it started from.
- Four wheels, or two if it started as a bike. More axles can be drawn on but do not turn or carry weight.
- **Remove** leaves an empty space on maps that used it. The file goes to `library/vehicles/history`.
- They are kept in `library/vehicles/made`. Studio hands them to the engine each time a map starts.

Bell Street keeps its own, heavier handling.

## People, carriages and ships

**People** are in the library with the other masters. Pick who they are, what they are doing and which person, or press **Try another**. The **Person** tool in Map maker places them. Studio shows a model. In play the game puts its own person there, with the same build, hair and clothes.

**Train carriages** are in **Fleet**, marked TRAIN. A saved change reaches every train on every map. The six **Standing** masters are carriages on their own; in Map maker they snap to the nearest straight, level track.

**Ships** are in **Fleet**, marked MAP SHIP: the seven ships drawn for the maps.

- Paint, move, copy, add and delete blocks, then **Make → Save for every map**. **Put the original back** undoes it. Older versions go to `library/vehicles/history`.
- Select a block and **Paint everything of this colour** to repaint a hull at once.
- Plates that slope or curve with the hull can be moved, copied, painted or deleted, but not cut, turned or resized.
- **Copy this one** makes a new ship, marked YOURS and listed in Map maker under **Ship**. A map can have eight kinds of these ships.
- Size in the water, rooms, doors, stairs, flooding and crew stay as they were drawn.
- To see a ship on the water, put it on a map and press Play. There is no native preview for these ships.

`npm run smoke:shelves` opens, changes, saves and restores one of each in a hidden window.

## Movements

Use **Moves** to edit how people walk, work, react to danger and help casualties. Try **Flinch**, **Duck and shield**, **Panic run** and **Brace for fall**. In play, the last pose guides the arms briefly before the joints give way to the impact.

Open **Reaction preview**, choose **Group of five** and compare outfits at different heights and builds. With **Gore** on **Full**, the injury list can show a separated forearm or shin on either side of an adult. Studio offsets the selected part for inspection. In the game, the impact and ground contacts determine where it lands. **Some** and **Off** keep the figure intact. The preview does not change the player's gore setting.

In **NPC faces**, select a head and try Fear, Shock or Hurt. Play the change to check how the blink, gaze and mouth move in sequence. The comparison uses the original face on the left and your design on the right.

- The line at the bottom is time. Each diamond on it is a key pose. Drag a hand, a foot, the hips, the chest or the head to change the chosen pose; what lies between two poses is worked out the way the game does it.
- Hands and feet can be fixed to something, such as a rung. They then stay on it whatever the body does.
- **Check** says what looks wrong: an arm that has to stretch, a foot that slides, a movement that jumps where it starts again.
- **Save** writes to `library/moves`. The game reads it the next time it starts. A movement can be used for the whole body or for the arms alone, over a walk.

`npm run smoke:moves` opens, changes and saves one in a hidden window.

## Weapons

On foot, hold L2, LT or the right mouse button to aim. The machine gun uses its rear aperture and the anti-aircraft gun uses its ring sight. The rocket launcher and guided missile use magnified optics. Release to lower the weapon.

Open **Weapons** in Studio and choose one of the four weapons. Drag to orbit, scroll to zoom, or select a view. The preview shows the fixed body. Moving parts, hands and the optical overlay appear in play. The orange marker sets the point the camera lines up with when aiming. Sight coordinates and fitted part dimensions are in centimetres. Positive Z points back towards the player.

Change the paint or fit up to twelve extra rectangular parts with independent sizes, positions, materials and colours. **Save weapons** writes all four designs to `library/weapons.json` and updates `weapons.bin` for the next game launch. Run `npm.cmd run smoke -- --weapons-only` to check editing and saving against a temporary copy.

## Crash scenes

Crash a big aircraft into a street and the town deals with it. Nothing has to be set up on a map.

- People nearby run, then drift back to watch and film. Police tape the wreck off from post to post or wall to wall, let the crews through and send everybody else back. They take no notice of the player.
- Firefighters put ladders up to doors and holes, or cut a way in with a saw. Medics treat the hurt, carry them to the ambulance and lay sheets over the dead. Survivors get foil blankets.
- After a minute or so a news van arrives, and then a helicopter. The helicopter can be shot down: by its tail, its engine, its pilot, or all at once.
- Traffic moves over for sirens. A few cars queue at a wreck, and the rest turn round or go another way.
- Go more than about 400 metres away and all of it is cleared, except the wreck. It stays solid and the road under it stays shut.
- **Settings → Blood** is Off, Some or Full. Children cannot be hurt.

Checks: `--map-scene` (a whole crash, `--scene=0` to `4` for the place), `--map-rescue`, `--map-wounds`, `--map-news`. Each takes `--map` as well.

## Reporting a fault

Press **D-pad left**, or **F12**, when something looks wrong. The game captures the scene and pauses. Type what's wrong and press Enter or controller A. Escape or controller B skips the note. The note becomes the description in the fault list. The picture, positions, recent actions and saved game go in `game/faults`.

```powershell
node tools/faults.mjs              # number the new ones and list what is open
node tools/faults.mjs show F003    # everything known about one
node tools/faults.mjs look F003    # play that moment again and take three pictures
```

`faults/FAULTS.md` lists them all. A solved one says what caused it, what fixed it and how that was checked, so nobody works on it twice. Pictures and saved games stay on this computer. In a menu or a lift D-pad left does its usual job, and slow motion is **Select + Left** or **B**.

## Moving on foot

- Walking, sprinting and jumping are the same on streets, on ships and in aircraft: 5 m/s walking, 9.8 m/s sprinting, and a jump of 1.33 m.
- **Ctrl** or **R3** crouches. Crouching at a run slides. Jumping at a ledge up to about 2.5 m pulls you up onto it.
- People stand up against gravity, whatever they are standing on. A tilted plane or a listing ship turns around them. They do not lean with it, and nothing flicks round when they step off.
- Anything up to about 52 degrees is a floor. As a ship rolls, its walls and then its hull become places to stand.
- A jump keeps the speed you had. One pressed just before landing, or just after an edge, still counts.
- Where there is no headroom you crouch, and you stand again when there is room.
- Swimmers climb out onto stairs, sills and hull plates. Keep swimming at the edge until you are up. On a Studio map the same climbs you up a quay wall.
- On a Studio map a car that goes into deep water sinks and its engine stops. Press **V** to get out, then **Space** to swim up.
- Tapping jump twice quickly still switches to free flight.
- **`--map --map-walk`** checks the streets, **`--walk06`** checks aircraft and ships, and **`--walk-hull`** checks ships only.

## Doors

- Walk up to a door and press **E** to open or shut it, or **X** on a controller. The second player uses **;**.
- Doors are part of the street. A shut door blocks people, light and sightlines, and it can be smashed. A smashed door no longer turns. A saved game remembers every door.
- A door will not move while someone or some rubble is in its way.
- New buildings have working front, room, shop and balcony doors. Bell Street's twenty panelled front doors work too. Cupboards, lifts and Bell Street's glass shop doors do not open.
- A door takes its new place at once, and the swing you see is drawn on top. It does not push things.

## Light and surfaces

- Break a lamp and its light, its glow and the windows it lit go out. The next house is unaffected. A saved game remembers.
- The nearest 12 lamps in each player's view cast shadows from furniture, people, vehicles and rubble. The nearest 16 light the scene.
- Blocks can carry a **built-in finish**: fabric, carpet, glazed tile, plaster, gloss paint, leather or enamel. Bell Street and the Make tab apply them for you. Change one under **Shape → Built-in finish**. The finish is stored in the block's paint, so it needs no extra file in another map. Projects saved before finishes existed pick them up when opened.
- Windows made here glow after dark with the light of their room, and some homes are out. The last four bits of the glass colour (`#92bbc0` to `#92bbcf`) hold the brightness, so recolouring a pane turns its glow off.
- Grass grows on any open green ground and keeps off roads, floors and craters. Trees show separate leaves up close, and lamps light both at night.

`node studio.mjs test "The Fox 06" lights` checks all of this. The code is in `native/lamp_shadow.inc`, `room_power.inc`, `surface_skin.inc` and `terrain.inc`.

## Material Workshop

Select a block, group or aircraft node and open **Finish**. Choose a material or keep the current one and move a slider. The native viewport previews the result as you drag. Release to commit one undo step. **Defaults** applies the default finish while retaining base colours. **Remove finish** returns to the engine's built-in shading for the current material. Ordinary paint, Apply material and Shape presets replace Workshop settings.

- Brick controls cover mortar width and colour, brick dimensions and weathering. Dimensions are millimetres.
- Concrete has staining, cracking and surface variation. Steel has rust, scratches, paint coverage and gloss.
- Wood has grain, board width and ageing. Glass has tint, transparency and reflection strength.
- Ship hull uses steel physics with adjustable welds, corrosion, waterline staining and waterline height in centimetres.

Changes are per selection. A slider keeps each selected part's base colour. Choosing a colour replaces every selected tint. Switch to a native perspective for the full shader. Orthographic and cutaway previews show approximate geometry and colour. The editor stores all settings in the project. Keep any **.materials** and **.ship** files alongside a compiled asset. They belong to the private Studio renderer. A stock game build cannot interpret the palette references in a Workshop export.

## Authoring details

Under **Shape**, choose a component such as a sash window, dentil cornice, cooling unit or deck winch. Adjust its dimensions and sections. Store a selection under a unique name in the component library, then insert a centred copy into another project. These copies retain geometry and finishes. Library copies are independent of the original. Choose a flat block, face, pattern and count to add physical rivets, louvres, panel seams or raised moulding. Each piece contributes to the geometry and damage budget.

In **Inspect**, load a local reference, select a part in an elevation and choose **Align to selection**. Pick the left and right ends of the corresponding width at mid-height. Studio centres the selection, rotates the image and matches its scale. The overlay is temporary. Camera movement changes alignment.

Use **Test → Inspect surfaces up close** to render up to eight large faces on the selection or asset. The gallery sorts by the mean absolute RGB difference between neighbouring pixels in the centre of the image. Click a thumbnail to select its part and open Finish at the same camera. The ranking is a visual aid. Reflections, shadows, other geometry and the approximate bounds of aircraft nodes can affect it.

## Independent ships

**New ship** creates a 24 m workboat with editable geometry and its own simulation profile. In **Ship settings**, edit displacement, forward and reverse limits, thrust, rudder rate and lag, draft, waterplane area, floodable volume, hold boundaries, deck height and helm position. A movable transverse bulkhead creates four holds. Choose six compartments to enable a second transverse bulkhead. The centreline separates port and starboard. The diagram shows each hold's share of the floodable volume.

Local X points forward and Z to starboard. Local Y zero is the waterline. Mark outer panels as **Hull plating** in Inspect so breaches admit water. Use **Fitting** for trim. The simulation generates internal partitions. Change visible deck and hull geometry separately to match the settings. The profile controls a game simulation and is not validated for real vessel design.

The private engine uses the trawler berth for one custom design at a time. The project supplies the panels and settings. Save different designs under their own names. Stock library ships retain their own profiles. Custom ships have four or six rectangular lower holds and a shared centreline. Independently floodable upper rooms and arbitrary compartment polygons are outside this version.

## Native editing

Choose **Street** or **Fleet** in the library. The green Native indicator appears when the private engine has rendered the asset. Select one or more parts and choose **Move** or **Resize**. Drag a coloured axis to preview the edit in the native view. Release to commit a single undoable change. Move uses the selected snap distance. Resize scales about the selection centre. The numeric fields still accept exact sizes.

Fleet mode uses an isolated stage with a shadow receiver so you can orbit the full body. It draws the eight road vehicles, four ships and eight aircraft with their native rendering paths. **Native preview** still offers their in-world reference cameras. Aircraft keep their original node topology. Native procedural fittings follow the corresponding joint bounds. Simulation, crew and damage checks remain separate.

## Architecture projects

Open **Saved → The Fox 06 → Floor plan**. Choose **Basement** to see the excavated cellar, service counter, cask stillages, kitchen and washroom. **Victorian terrace 06** includes a garden workshop behind the original property. **Bell Street 06** combines both with the 0.5 bench, lamp and kiosk. **Street** still opens the untouched originals. Use **Extract whole asset** before editing a floor plan in a combined scene.

## Native viewport

Open **Street → Greggs** and wait for **Native**. Use **Camera → Brickwork** to inspect the mortar, **Bakery** to look inside and **Shopfront** to return to the street. Choose **Native sunset** or **Native night** for alternate lighting. **Solo** isolates the building and removes other objects that affect its lighting. Leave Solo off for a Bell Street comparison.

The private renderer keeps the scene in memory. A street edit sends changed rows and invalidates affected lighting. A fleet edit sends changed part or vertex ranges. First load, switching between street and fleet, and changing a basement excavation can still require a full load. Elevations, cutaways, hidden parts and loading use the draft view. Return to Orbit with all parts visible for native rendering.

Run `node tests/greggs-live.mjs --reference` for the native RGB comparisons in `review/greggs/results.json`. Run `& "./App/Breakwater Studio.exe" --check-live` for the hidden editor checks and Greggs screenshots in `review`. The tests work on in-memory copies.

## Drawing a property

1. Open a single building or choose New. Set the level and its base in local metres. Horizontal coordinates are X and Z. Y is up. Floors finish at the base height. Ground level for The Fox is 0.18 m.
2. Choose a tool, drag a segment or rectangle, then adjust the dimensions in the left panel. The plan shows the snapped extent and rectangular footprint area. The 3D section previews the proposed work on release. Drag to orbit, wheel to zoom and adjust the section slider to reveal the interior. Build commits one undoable operation. Clear drops the draft. Close and Save to persist. Give a revision a different project name to preserve the example.
3. Room builds four walls with a centred opening on the positive Z side. Set width to zero for a closed perimeter. Doorway and Window create a wall with an opening. For existing walls, remove or cut out the corresponding segment first. Brick wall builds separate staggered courses. The galley tool faces positive Z and expects 0.5–1.2 m of counter depth.
4. For a basement, choose Basement and a negative base. Set height to reach the underside of the upper slab. The excavated slab cuts the ground, paving and native backfill over its footprint. Keep it within your property. On the floor above, trace below, choose Stairwell and draw strictly inside a concrete slab. Draw Stairs from low to high on the lower level. Use the finished-floor difference as the rise. Allow landing and head clearance. The native engine still checks load-bearing rows, slab width and the street's original paths.
5. Select a plan assembly to highlight its blocks. Delete in the plan works on authored selections. Close to inspect the selection in the main editor. Trace below shows a faint projection of the lower level.

## Codex and test workflow

Run these in the Studio folder, one native job at a time.

```powershell
./native/build.ps1
npm.cmd test
node studio.mjs verify
node tests/geometry-live.mjs
node tests/fleet-live.mjs
node tests/greggs-live.mjs --reference
node studio.mjs test "The Fox 06" tour
node studio.mjs test "Victorian terrace 06" tour
node studio.mjs test "The Fox 06" hit tests/fox-hit.json
node inspect.mjs "projects/Bell Street 06.bwproject" tests/street06-review.json
npm.cmd run smoke
```

The two projects have saved tours. Use **Test → Walk & photograph property** to run one. Camera and foot coordinates in tour records use Bell Street coordinates, with the engine's 5376 m offset applied internally. An ordinary record captures a view. A walk value of true starts a new walking route. A value of "continue" starts from the previous player position. The engine checks real collision and grounded arrival within 22 cm. A failed walk or absent capture stops approval. Keep a single native session active.

To regenerate the examples from original imports, run `node tests/fox06.mjs`, `node tests/terrace06.mjs`, then `node studio.mjs scene tests/street06.json`. These commands save the previous projects as revisions. Use the same modelling operations in the Codex tab or CLI.

```json
[
  {"op":"architecture","kind":"Foundation","a":[-3,-2],"b":[3,2],"base":0},
  {"op":"architecture","kind":"Room","a":[-3,-2],"b":[3,2],"height":2.8,"openings":[{"offset":-1.5,"width":1.2},{"offset":1,"width":1.65,"sill":0.85,"clear":1.4}]},
  {"op":"architecture","kind":"Roof","a":[-3,-2],"b":[3,2],"base":2.8,"height":1.1,"floor":1}
]
```

## Limits of this preview

Assembly tools create ordinary editable boxes. Walls follow grid axes. Slabs, stairs and openings do not track each other after editing. Floor labels separate basement geometry from ground-level details, while the native pack keeps them on the same owner and ground damage floor. Services model pipes, wires and fittings. They have no fluid or electrical network. Fixtures can cast light. The existing bar, perimeter, stairwell and upstairs flats remain in the Fox project. Doors in the new interiors are static or open passages. The garden studio is an addition to the terrace. It leaves the house intact. The test routes sample named paths and do not certify every reachable point.

## The editor

1. Choose **Saved → Bell Street kiosk**. This is the edited 370-piece kiosk. **Street → Telephone box** always opens the 202-piece original.
2. Choose a component such as **Payphone / keys** and press F. Shift-click to add or remove blocks. Select **Move** or press G to drag axis handles. The movement rounds to the selected snap interval on release. Arrow keys move in X and Y. Hold Shift with Up or Down for Z.
3. **Inspect** changes dimensions, position, group name and colour. **Build** creates shapes, cuts openings and inserts saved parts. Check the centre, dimensions and count before applying. The mirror plane passes through Centre on the chosen axis. The hollow shell uses Snap for thickness. **Build** below the viewport places individual cubes on clicked surfaces.
4. Left drag orbits, right drag pans and the wheel zooms. Choose an elevation for parallel projection. Walk uses W A S D and Q E for vertical movement. It is a free inspection camera. Use the native engine to check player collision. Section clips the view horizontally. Hidden pieces are still exported.
5. Use **Save** or Ctrl+S. A different project name creates a separate project. Each additional save archives the previous version under projects/history. Clear the selection for **Saved revisions**. Ctrl+Z and Ctrl+Y undo and redo. Ctrl+D copies with an X offset. Escape clears selection and visibility filters.
6. **Test → Analyse asset** estimates physical contacts, overlaps and detached islands. It uses axis-aligned bounds and a 15 mm tolerance. Embedded parts can overlap intentionally. Aircraft node bounds and ship design coordinates are unsuitable for interpreting these as structural pass/fail results.
7. **Native preview** generates day and sunset images. Under **Test**, choose **Use viewport perspective** for a close-up of a street asset, or **Compare with original** for a draggable before/after split. Vehicle, ship and aircraft previews use native preset cameras. An orthographic view converts to perspective for street rendering.
8. **Impact & debris** runs native damage. A street tool can miss or strike another object. Verify the owner and edit count in the log. **Play in private engine** starts the private application and holds the test slot until you exit.
9. **Compile** writes to projects. For Bell Street this is a full replacement street pack for Studio's private engine. A vehicle or ship produces a model-specific data file. Aircraft generate a full private plane bank. No files are sent to another game directory.

## From the command line

All commands below run in the Studio directory using Node 24. The editor can be closed. No network service is needed. The Codex tab accepts the same operation arrays. Its special "selection" target refers to the current visual selection. See tests/phone.json for a reproducible detailed asset and camera test.

```powershell
node studio.mjs list
node studio.mjs show bell:63148
node studio.mjs show fleet:0
node studio.mjs show kit:2
node studio.mjs query "Bell Street kiosk" tests/keys.json
node studio.mjs edit bell:63164 tests/bench.json "Foundry bench"
node studio.mjs batch tests/phone.json
node studio.mjs compare bell:63148 "Bell Street kiosk"
node studio.mjs audit "Bell Street kiosk"
node studio.mjs review "Bell Street kiosk"
node studio.mjs test "Bell Street kiosk" hit
node studio.mjs test "Bell Street kiosk" "input --studio-local"
node studio.mjs test fleet:0 motors
node studio.mjs test fleet:10 hit
node studio.mjs compile "Foundry bench"
node studio.mjs verify
npm.cmd test
npm.cmd run smoke
```

An edit transaction clones the source, applies all operations and validates the result before publishing. Use metres, Y up, centre p and full dimensions s. Street coordinates stored in projects are relative to origin. Native cameras use Bell Street coordinates relative to [0,0,5376]. A ship's X is forward and Z is starboard. Native aircraft retain their original model coordinates. Material indices 0 through 8 follow native/materials.inc. Special original finish codes 21–24 are retained for displays.

- Target a group with `"where":{"part":"Seat"}`, explicit block ids with `"where":{"ids":["r123"]}`, or all with `"where":{}`. Filters include id, prefix, mat, floor, color, min and max. Bounds filter block centres. Use `"where":"last"` to target the previous output.
- Geometry commands include add, array, line, shell, cylinder, path, loft, insert, cut, divide, mirror, rotate, copy, scale, move, place, set and delete. Rotation is a Y quarter-turn. Loft samples [x, centreY, height, width] sections into stepped panels, path samples a polyline at a chosen step. Array and copy take n and by. An insert uses blocks and by. For cut supply p and s.
- Each batch entry specifies source, name, operations and optional tests. Each test supplies mode, optional width and camera with from, to and lens (tangent of half vertical field of view). Batch results are saved in review/batch.json. Run one native session at a time. Projects saved by the CLI reload through Saved.
- Native tests include view, hit, playcheck, input, rooms, motors, fire, stream, impacts, collapse, crush and bench. A private desktop runs captures and tests.  Failed runs retain the process log.

The command line accepts **newship:Name** as a source. A few entries:

```json
[
 {"op":"ship","settings":{"tonnes":156,"area":142,"split":-3.3,"forwardSplit":4.2}},
 {"op":"surface","where":{"part":"Hull / Starboard"},"surface":{"kind":"Ship hull","corrosion":38,"welds":80}},
 {"op":"detail","where":{"part":"Cabin / Roof"},"face":"Top","pattern":"Rivets","n":12}
]
```
