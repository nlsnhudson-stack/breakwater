# Breakwater project directory

Run from `studio`. Start with one topic, then open the indicated lines. All lookups are read-only.

- [Building collapse and rubble](docs/destruction.md) — `destruction`
- [Cars, steering and road traffic](docs/vehicles.md) — `vehicles`
- [Flight, cabins and wrecks](docs/aircraft.md) — `aircraft`
- [People, poses and routines](docs/people.md) — `people`
- [Emergency response and casualties](docs/emergency-services.md) — `emergency-services`
- [Drawing, shadows and visibility](docs/rendering.md) — `rendering`
- [Contact, simulation and sleep](docs/physics.md) — `physics`
- [British map, packing and streets](docs/maps.md) — `maps`
- [Studio editing and native preview](docs/studio.md) — `studio`
- [Frame time and repeatable benchmarks](docs/performance.md) — `performance`
- [Input, menus and saves](docs/controls.md) — `controls`
- [Sound events and mixing](docs/sound.md) — `sound`
- [Weapons and damage](docs/weapons.md) — `weapons`
- [Ships, water and trains](docs/transport.md) — `transport`
- [Development tools and fault records](docs/workflow.md) — `workflow`

## Shortcuts

```
node tools/project.mjs destruction
node tools/project.mjs find inputSample06
node tools/project.mjs find step crowd
node tools/project.mjs checks native/sections.inc
node tools/project.mjs checks
node tools/project.mjs checks --since HEAD~1
node tools/project.mjs history aircraft
node tools/project.mjs resume
node tools/project.mjs verify
```

- Topic pages resolve the first matching definition per anchor, suggest related work by keyword and show test commands. Use the fault tool for ownership and status. Leave solved issues alone.
- Find scans current Git-visible sources including untracked files on demand. It recognises common C++ and JavaScript definitions. Use `rg -n` for references, methods, macros, multiline declarations or ambiguous overloads.
- Checks combines routes for staged, unstaged and new Studio files, or the supplied Studio-relative paths. Review the suggestions against the actual change. Shared files may need more checks. Run engine and Studio checks separately and play through affected behaviour. Release instructions still apply.
- History shows four recent commits touching a topic's entry files. Resume shows a short branch, history, outstanding work and check summary. Read `studio/UNFINISHED.md` for the full handover. Use `node tools/faults.mjs find "words"` for past fixes.

## Keeping it useful

Edit the relevant guide with the change. Keep only lasting decisions, failed approaches worth avoiding and reproducible checks. Keep active work in UNFINISHED.md with date, author, files, checks, gaps and next action. Record dated, comparable performance results in [performance](docs/performance.md). Git keeps earlier versions.

Each guide has a short body and six one-line fields. Start lists Studio-relative files with optional function names after a colon. Match uses filename stems or Studio-relative globs containing a slash. Find supplies unique aliases. Related lists topic IDs. Engine uses engine.mjs check names. Tests uses stems from tests/*.test.mjs. Use a dash for an empty field. Link new guides above and run verify. No generated index or cache needs committing.
