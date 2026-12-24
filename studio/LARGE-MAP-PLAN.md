# Building the big map: what Studio needs

The goal is one new map about the size of old London, made entirely from Studio
masters, with the new weapons, vehicles, aircraft, ships and graphics in it.
When it is ready the old maps go. Until then they stay as they are and get no
new work.

## Where we are

**Stage 1 is done.** Measured on 24 December 2026, on this computer, with a
generated 9 km town of 59 million blocks.

| | 1920 x 1080 | 3840 x 2160 |
|---|---|---|
| On foot | 112 frames a second | 75 |
| Driving | 165 | 103 |
| Flying at 60 m | 73 | 69 |
| Flying at 250 m | 190 | 131 |
| Flying at 900 m | 747 | 448 |

- Loading takes about 1 second.
- Memory in use peaks at 1.8 GB. Windows sets aside 4.8 GB.
- Damage 4.6 km apart is kept, and comes back the same from a saved game.
- These are averages. The slowest 1 frame in 100 takes about 40 ms on foot and
  flying low, so short hitches remain. That is the next speed job, once there is
  a real district to measure.

What is still missing is in Studio: the drawing tools are slow and basic, every
road is one width on a square grid, and there is no water, hills or bridges.

## The plan

Each stage ends with something you can play. Later stages rely on earlier ones,
except where noted.

### Stage 1. Make room for a big map (done)

- Copies of a building share one set of blocks until one is damaged.
- Ground is laid as large sheets.
- Limits are now 9 km across, 24,999 buildings and 100 million blocks.
- Buildings and streets hidden behind others are not drawn. Detail is unchanged.

### Stage 2. Build streets by hand, faster

No automatic filling. A map that fills itself in looks the same everywhere, so
every street is designed by a person. Studio's job is to take the slow parts out
of that.

- **Trace a real place.** Lay a street plan or photo under the map and draw over
  it, so roads and plots come out as uneven as real ones.
- **Real road shapes.** Wide roads, dual carriageways, curves and roundabouts.
  Today every road is one width and runs along a square grid.
- **Build along a street.** Pick each building in turn and it snaps to its
  neighbour. Undo, copy, turn and mirror for anything placed.
- **One-off touches.** Give a single building its own sign, extension, garden,
  boarded windows or missing wall, without changing its master.
- **Special places.** Mark the spots that make an area memorable, such as a
  market, a building site or an estate courtyard, and design those first.
- **Sameness check.** Studio points out where the same building or front is
  repeated too close together.

**Done when** two streets built this way look like different parts of a city.

### Stage 3. Water, bridges and ships

- Paint rivers, docks and sea, with banks and quay walls.
- Bridges that carry traffic and can be destroyed.
- The existing ships, sailing and sinking on the new map, with moorings and
  routes. They currently only know the old maps' water.
- "Start on a ship" added to the menu. It is one more row in the menu's list.

### Stage 4. Shape and variety

- Gentle hills and slopes, with roads and buildings that sit properly on them.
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
