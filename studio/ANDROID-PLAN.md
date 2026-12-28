# Android port: plan for later

Written 28 December 2026. **Not started. Do not start it until the player asks.**
The PC game comes first, or every new feature has to be made twice.

Figures marked *measured* come from logs, code or the map file. The rest are estimates.

## Target

- Snapdragon 8 Gen 2 and Snapdragon G2 Gen 2 handhelds with 8 GB of memory.
- A steady 30 frames a second, drawn at 720p to 900p and scaled up to a 1080p screen.
- Under 3 GB of memory in all, graphics included: a handheld shares one memory between everything.
- The same map and game in a lighter version. The PC version keeps its full detail.

## What to expect

| Low settings, 1080p, before any cuts | 8 Gen 2 | G2 Gen 2 |
|---|---|---|
| Graphics power against the player's PC | about 1/13 | about 1/15 |
| Quiet street | 25-30 fps | 20-25 fps |
| Flying over the city | 10-15 fps | about 10 fps |
| Big plane crash | under 15 fps, in slow motion | worse |

Worked out from public benchmark scores and saved PC speed tests. The PC's score was not confirmed
for its exact card. Nothing has been run on a handheld.

## The processor

The player's PC has a Ryzen 7 9700X. For one job at a time these chips are roughly half as fast; with all
cores busy, roughly a third to a quarter, and less once warm.

| Time on the PC (*measured*) | PC | Handheld, estimate |
|---|---|---|
| Physics and people, one step, quiet street | 1-2 ms | 3-6 ms |
| The same, worst ten seconds of a tower crash | 11-14 ms | 25-45 ms |
| Preparing and drawing a picture, lowest settings | about 5 ms | 10-18 ms of processor time, if most of it is that |

- The game makes 60 steps a second, so at 30 fps **two steps and the drawing must share 33 ms**.
  A street should just fit. A big crash is three to five times over.
- On the lowest settings 1080p was no quicker to draw than the higher resolution (5.1 ms both), so what is left there is
  not pixels but the number of pieces. Fewer pieces in view helps; a lower resolution does not.

To make it fit, in this order:
1. Fewer pieces in view (steps 1 and 2 under memory do this as well).
2. 30 steps a second instead of 60 on the handheld. Halves the work, but cars, planes and falling
   pieces must be checked again: fast things could go through walls.
3. A limit on loose pieces that move at once; the rest settle sooner. A tower comes down in larger pieces.
4. People and traffic far away thought about less often, and about half as many.
5. Heavy work on the fast cores only, and spread over several frames.

## Where the memory goes now

The PC game uses 4.2-4.5 GB and reserves 6-8 GB (*measured*).

| What | Size |
|---|---|
| Map file, loaded whole | 0.93 GB (*measured*) |
| Lists of what is where, for 55.8 million pieces | about 0.35 GB |
| Marks on each piece: broken, hidden and so on | at least 0.1 GB |
| Streets ready to draw, graphics, models, sound, physics | 2.5-3 GB, not split up yet |

**Measure the last row first.** Most of the estimates below hang on it.

## Getting under 3 GB, in this order

1. **Load only the map around the player: about 1 GB.** Full detail within 1-1.5 km, simple shapes
   beyond. Must load ahead of a fast plane, and keep damage in parts that are unloaded.
   Starts in `worldmap.inc`, `city.inc` (`indexMap`, `Storeys`) and `mappack.mjs`.
2. **Keep fewer streets ready to draw: perhaps 0.5-1 GB.** Shorter view, simpler far buildings.
   `visibility06.inc`, `street_pages.inc`, `page_store.inc`.
3. **Share parts of buildings: 0.2-0.4 GB**, less once step 1 is done. See below.
4. **Smaller drawing lists: about 0.2 GB.** `MAX_DRAW` has room for 2.2 million pieces of 40 bytes, in
   several lists. One of them is only for split screen.
5. **Simpler shadows: 0.1 GB or more.** No street lamp shadows (about 100 MB: 24 layers of 1024 x 1024
   in `lamp_shadow.inc`), one small sun shadow.
6. **Planes, trains and ships loaded only when near: perhaps 0.1 GB.**

| Goal | |
|---|---|
| Map around the player | 0.5 GB |
| Streets ready to draw | 0.7 GB |
| Screen, shadows, textures | 0.3 GB |
| People, vehicles, planes | 0.25 GB |
| Physics and debris | 0.25 GB |
| Sound, driver, the rest | 0.4 GB |
| **Total** | **about 2.4 GB** |

## Sharing parts of buildings

Counted from the British map of 27 December (*measured*):

- 7,480 buildings from 81 masters, in about 2,165 versions. 55.8 million pieces are shown and 20.5
  million stored, so sharing already works well.
- A building with its own look is stored as a full copy. Shop parades have 639 versions for 684
  placed, city offices 153 for 172, industrial units 73 for 73. Terraces share well: 153 for 2,138.
- 1,300 to 1,500 large one-offs hold about half of what is stored.

Store a shell once, and shared shop interiors, fronts and signs to slot into it. Streets must stay as
varied as they are now. This also makes the PC map file smaller.

## What the handheld version leaves out

- Split screen (the player agrees).
- Fine shadows (the player agrees they can be much simpler).
- Suggested, not agreed yet: reflections and glow off, less grass, a shorter view, fewer loose pieces
  and bodies, one emergency scene at a time, about half the people and traffic.

Keep: destruction, planes to walk through, building interiors, the full map, cars, weapons, controller.

## Moving the engine

Helps: no outside game engine, no hand-written PC processor code, and it already builds with
Android's own compiler. Has to change:

- Window, input, files, threads and sound: about 48 Windows calls, listed in `win.h`.
- Graphics: shaders are desktop OpenGL 4.3, and a few files still draw menus and text the old way
  (`glBegin`). They need OpenGL ES 3.2 or Vulkan. Decide after trying one street on a real handheld.
- Physics must give the same result on both kinds of processor, or saves and faults will not carry over.
- Slowing down as the handheld warms up: judge the speed after 20 minutes, not after one.

## Order of work

1. Finish the PC features now under way.
2. On PC: measure the unknown part of the memory, then load the map in pieces, then share parts of
   buildings. All of this helps the PC game too, even if there is never an Android version.
3. Try one district on a handheld: window, controls, drawing, one crash. Measure speed, memory and heat.
4. Decide with the player from those figures whether to go on.
5. The full lighter version.

To play at home on a handheld before then, stream the PC game with Moonlight. No porting needed.
