# The British map: where it stands

The big map is built and is the whole game. It is made only from Studio masters,
with the new weapons, vehicles, aircraft, ships and graphics in it. London,
Kingshaven and Skipton are kept on the branch `old/london-and-skipton`. Bell
Street stays as Studio's test street.

## What is on it

About 8 by 7 km, and 52 million blocks.

- **The city:** towers, shops with high street names, offices, a town hall, a
  museum, police, fire and hospital buildings, a rail terminus, a bus station,
  an underground railway, a stadium, parks and squares.
- **Around it:** housing estates with mixed houses on curving roads, each with
  gardens, drives and fences.
- **Towns and villages:** a market town, a seaside town with a beach and a pier,
  smaller villages, farms, fields and woods.
- **The coast and river:** a port with cranes and container ships, a river with
  bridges that ships pass through, quays, docks and a lighthouse.
- **The castle:** a great tower, gatehouse, great hall, chapel, state apartments,
  kitchens and stables on its own hill.
- **The airport:** jets that take off and land, and planes to fly.
- **Ships:** a cruise liner, a container ship, two trawlers, two motor boats and
  a ferry, all drawn in the ship designer, with rooms, machinery and people.

| | |
|---|---|
| Buildings | see [docs/maps.md](../docs/maps.md) for current counts |
| Objects, from bins to trees | see [docs/maps.md](../docs/maps.md) for current counts |
| Roads and railways | 233 |
| Ships | 34 |
| Game file | 825 MB |

## How fast it runs

Average frames a second, measured on this computer.

| | 1280 x 720 | 3840 x 2160 |
|---|---|---|
| On foot | 150 | 89 |
| Driving | 191 | 116 |
| Flying at 60 m | 95 | 93 |
| Flying at 250 m | 106 | 89 |
| Flying at 900 m | 139 | 104 |

**Settings** has four presets, and each part can also be set by itself:
resolution, shadows, detail in the distance, grass, and light, clouds and
reflections. In the busiest shopping street at 3840 x 2160:

| Preset | Frames a second |
|---|---|
| Low, with a 1080-line picture | 157 |
| Low | 121 |
| Medium | 100 |
| High (the usual one) | 93 |
| Ultra | 78 |

Choices are kept in `Picture.cfg` beside the game. `--quality=0` to `3` and
`--picture=1080` set them for one run.

The slowest frames on foot take about 27 ms, and the first view after jumping
to a far place takes up to 40 ms.

## How things break

- One set of rules breaks everything. Concrete, brick, wood, glass and steel each
  break their own way (`breaks[]` in `materials.inc`). What hits only brings the
  force, so a bomb is a smaller plane crash and a machine gun only chips.
- The main pieces fall for real. When a great deal breaks at once, the smallest
  bits are only seen as spray and dust.
- A falling building pushes dust out of the windows just below it, drives a cloud
  along the open streets, and leaves a thin haze.
- A crashed plane that has come to rest is left alone until something near it
  breaks. One that slides into a quay grinds its way up and loses speed.
- An A320 into a tower, at Ultra, 1440 lines and on a 4K window with sync off:
  the slowest seconds were 23 to 25 pictures a second and are now 49 to 63, and
  the longest wait for one picture fell from 77 to about 31 thousandths of a
  second. The aim was 45. The processor sets this, not the graphics card. One
  core still does most of it, and the rest is shared between all of them.
- Buildings far off are solid. Their small wall panels are not drawn from there,
  so each storey has a plain block behind its walls in the same colour. A storey
  with a hole in it loses its block, so damage can still be seen through.

## How it is made

- Every place is designed by hand in its own file in `tools`. Nothing fills in
  a district by itself, because that looks the same everywhere.
- `node tools/british-map.mjs` makes the map afresh, so it replaces changes made
  in the Map maker. Change either the code or the drawn map, not both.
- `node tools/make-game.mjs "British map"` makes the game in `game`.

## Checks

- `node --test tests/*.test.mjs` tests Studio. `tests/region.test.mjs` tests the
  whole map: nothing overlapping, doubled, facing the wrong way or in the road.
- The engine has its own checks, run as `--map` with one of these:
  `--map-check`, `--map-sight`, `--map-city`, `--map-water`, `--map-ships`,
  `--map-air`, `--map-rail`, `--map-drive`, `--map-menu`, `--map-blast`,
  `--map-planes`, `--map-crash`, `--map-rest`, `--map-exit`, `--map-people`,
  `--map-sound`, `--map-lift`, `--map-boats` and `--map-shimmer`.
- `--map-cars`, `--map-made`, `--map-arms` and `--map-walk` need a plain straight
  street at the start, so run those on **First crossroads**.

## Known limits

- The liner rolls about 30 degrees late in a sinking before it goes down.
- Cutting into a ship can take 10 to 15 ms for one frame.
- At most eight ship designs can be on one map. Seven are used.
- The map looks best at walking height. From far up, distant towns are simpler.

## What could come next

1. A walk round the whole map to put right small faults, left for later.
2. Things to do: targets to demolish, deliveries, getaways.
3. Retiring the old maps. List what the game still borrows from them, move it
   across, keep a tagged copy on GitHub, then remove them.
