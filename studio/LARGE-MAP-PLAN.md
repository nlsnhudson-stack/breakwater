# Building the big map: what Studio needs

The goal is one new map about the size of old London, made entirely from Studio
masters, with the new weapons, vehicles, aircraft, ships and graphics in it.
When it is ready the old maps go. Until then they stay as they are and get no
new work.

## Where we are

Measured on 24 December 2026, on this computer, at 1280 x 720.

| | First crossroads | Big test town | Old London size |
|---|---|---|---|
| Buildings | 24 | 1,984 | about 6,500 |
| Blocks | 0.17 million | 12.3 million | about 40 million |
| File size | 5 MB | 20 MB | about 60 MB |
| Memory reserved, at peak | 2.2 GB | 3.5 GB | about 6 GB |
| Loading | 0.6 s | 1.0 s | about 2 to 3 s |
| Frames a second | 348 | 102 | not known |

The last column is an estimate from the first two, assuming the same mix of
buildings. The test town was generated, not designed. It shows the engine
already copes with a third of the target. Three things stop it going further:

1. **Hard limits.** 16 million blocks, 3,000 buildings, 2 km across, 20,000
   lanes and 200,000 placed pieces. Bare ground is placed square by square, so
   a 9 km map would use 280,000 pieces before it had a single building.
2. **Every copy takes full memory.** The file stores a terrace once, but the
   game unpacks all 500 copies of it when it loads.
3. **Studio draws by hand.** Placing 6,500 buildings one street at a time would
   take far too long, and there is no water, no hills and no bridges.

## The plan

Each stage ends with something you can play. Later stages rely on earlier ones,
except where noted.

### Stage 1. Make room for a big map

- Lay ground as large sheets, not one piece per square.
- Unpack a building only when somebody is near it or it has been damaged. Far
  away, all copies of a terrace share one set of blocks.
- Keep damage when a building is packed away and comes back.
- Raise the limits: 9 km across, 10,000 buildings, 60 million blocks, 100,000
  lanes.
- Load the town around the player first and the rest while playing.

**Done when** a generated 9 km town with 6,500 buildings loads in under 5
seconds, stays under 4 GB, holds 60 frames a second at 1920 x 1080 on foot,
driving and flying, and passes the damage and save checks.

This goes first because it decides how everything else is stored.

### Stage 2. Draw districts, not houses

- **District brush.** Paint an area, choose a mix such as "terraces with a pub
  on each corner", and it fills in with streets and buildings that vary.
- **Road tool.** Drag a main road across the map and have side streets join it.
- **Copy, turn and paste** a whole block or neighbourhood, with undo.
- **Zoomed-out plan view** that stays quick with thousands of buildings, plus
  layers for roads, buildings, objects and vehicles.
- **Problem finder** for blocked roads, buildings on roads and empty corners.

**Done when** a believable 1 km district takes minutes to draw and can be driven
through straight away.

### Stage 3. Water, bridges and ships

- Paint rivers, docks and sea, with banks and quay walls.
- Bridges that carry traffic and can be destroyed.
- The existing ships, sailing and sinking on the new map, with moorings and
  routes. They currently only know the old maps' water.
- "Start on a ship" added to the menu. It is one more row in the menu's list.

### Stage 4. Shape and variety

- Gentle hills and slopes, with roads and buildings that sit properly on them.
- Wider roads, dual carriageways, roundabouts and curved roads. At present every
  road is one width and runs along a square grid.
- Railway lines and stations, and an airfield so planes can land and take off.
- Parks, railings, car parks and yards to fill the gaps between buildings.

Hills affect roads, ground and water, so settle whether we want them before
Stage 3 starts. A flat map is simpler and faster to finish.

### Stage 5. More buildings

This can run alongside every other stage. There are 10 building masters now. A
city needs about 25 to 30 so it does not look repeated:

- a school, church, hospital, police and fire station, supermarket, warehouse,
  factory, petrol station, hotel, cinema, station, modern flats and glass offices
- 5 to 8 landmarks, each built once
- more fronts for each existing master, sharing the same interior

Each needs a block budget. The test town averages about 6,000 blocks for each
building, street included, and that is what the estimate above depends on.

### Stage 6. Build the real map

Lay out the river and main roads, then districts, then landmarks, then details.
Play each district as it is finished. Add things to do, such as targets to
demolish, once there is enough town for them.

### Stage 7. Retire the old maps

Only when you say so. List what the new game still borrows from them, move it
across, keep a tagged copy on GitHub, then remove London, Kingshaven, Skipton
and Bell Street with their weapons and menus.

## Decisions for you

1. **Flat or hilly?** Recommended: flat with raised banks and bridges first, and
   hills later if you miss them.
2. **Real London or our own city?** Recommended: our own city that feels like
   London, with a river and a few landmarks. Copying real streets is slower and
   gives less freedom.
3. **How big to begin with?** Recommended: finish one 1 km district to a high
   standard before drawing the other 80 square kilometres.

## Known problems to fix on the way

- A lorry driven into a house still stops dead after about 9 metres, when it
  should push through.
- The horizon is a painted skyline with bare grass in front of it. It will need
  replacing with real outskirts.
