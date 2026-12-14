# Native engine source map

Start in `native/london.cpp`. The native engine and game compile as a single C++ translation unit that includes the `.inc` modules. `test06.cpp` builds the instrumented variant. GLSL shader strings are embedded in C++ source; there is no missing separate shader project.

| Area | Entry points under `native/` |
| --- | --- |
| Main loop, simulation/render integration, profiling | `london.cpp`, `game.inc`, `screen.inc`, `win.h`, `common.h` |
| Renderer, materials, lighting, shadows, reflections, atmosphere | `renderer.inc`, `typography.inc` |
| City loading, visibility, batching | `city.inc`, `visibility06.inc`, `batch06.inc`, `grid06.inc` |
| Destruction, contacts and structural failure | `physics.inc`, `physics_contact.inc`, `structure04.inc`, `fracture06.inc`, `destruction06.inc`, `carve.inc`, `support_graph.inc` |
| Aircraft and moving/damaged cabin geometry | `flight.inc`, `airframe06.inc`, `flight_contact.inc`, `flight_breakage.inc`, `cabin.inc`, `wingWalk06_checks.inc` |
| Vehicles, terrain, pedestrians and furniture | `motoring.inc`, `terrain.inc`, `actors.inc`, `furniture.inc`, `coach.inc`, `transit06.inc` |
| Sound | `audio.inc`, `soundScene06.inc` |
| Menus, controllers, player movement | `menu.inc`, `pads06.inc`, `sony06.inc`, `player06.inc`, `respawn06.inc`, `teleport06.inc` |
| Save/replay and persistence checks | `tape05.inc`, `cinereel06.inc`, `persistence07_checks.inc` |
| Asset generation | `map.cjs`, `terrain.cjs`, `detail.cjs`, `actors.cjs`, `planes.cjs`, `weather.cjs`, `streets.cjs`, `bake-life.cjs`, `directory.cjs` |

`common.h` defines the structural box, drawing-instance and simulation interfaces. Row and owner IDs link physical state, damage and visible geometry. Rendering changes must preserve those relationships, collision openings, structural load paths and save/replay state. The current renderer has a box-oriented instance path plus specialised vegetation, water, vehicle and effects paths.

This upload is a source/build handoff of Native 0.7. It does not implement the proposed graphics overhaul. Preserve the baseline and measure ordinary views, split screen and heavy destruction separately when changing the renderer or physics.
