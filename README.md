# Breakwater

A destruction sandbox for Windows, and the studio its world is made in.

- **The game** is one British map, about 8 by 7 km: a city, a port, a river, a market town, a seaside town, villages, farms, a castle, an airport and a railway. Everything on it is made of small blocks and can be broken: buildings, vehicles, ships, trains and aircraft. The people in it walk, shop, work, travel and run for it.
- **Breakwater Studio** is where all of it is designed: buildings with furnished rooms, vehicles, ships, objects, and maps made from them.

There is no game engine underneath. The engine is C++ and OpenGL and is in [`studio/native`](studio/native/). Studio is an Electron app that draws its pictures with that same engine.

## Play it

**[Download the game for Windows](https://github.com/nlsnhudson-stack/breakwater/releases/latest)** (about 215 MB). Get `Breakwater-British-Map-Windows-x64.zip`, unzip the whole folder and open `Breakwater.exe`.

It needs 64-bit Windows, a graphics card with OpenGL 4.3 and about 8 GB of free memory. It has only been tried on one PC, with a Radeon RX 9070 XT. Pictures up to 4K, a controller, and two players on one screen all work.

To build it yourself, **[BUILD.md](BUILD.md)** has the steps, about ten minutes with the tools installed.

The older download, Breakwater London Native 0.7 under [Releases](https://github.com/nlsnhudson-stack/breakwater/releases), is the first game, set in London. It still runs, but has none of this in it.

## What is where

| | |
|---|---|
| [`studio/README.md`](studio/README.md) | How to use Studio: buildings, masters, vehicles, ships and maps |
| [`studio/LARGE-MAP-PLAN.md`](studio/LARGE-MAP-PLAN.md) | What is on the British map, and how it was put together |
| [`studio/PLAN.md`](studio/PLAN.md) | What has been done lately |
| `studio/native` | The engine. `breakwater.cpp` pulls in all the `.inc` files |
| `studio/tools` | The British map, written as code, one file for each place |
| `studio/library/masters` | The buildings and objects that maps are made from |
| `studio/people` | The people: bodies, faces, clothes and movements |

## The old towns

London, Kingshaven and Skipton came before this map and are not part of it. They are kept, with everything needed to build them, on the branch [`old/london-and-skipton`](https://github.com/nlsnhudson-stack/breakwater/tree/old/london-and-skipton).

## Credits

The Barlow and IBM Plex fonts are under the SIL Open Font License. Their licences are in [`studio/native/assets/fonts`](studio/native/assets/fonts/) and go with every build.
