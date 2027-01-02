# Breakwater project directory

Run from `studio`. Begin with `node tools/project.mjs start aircraft --by Codex`, substituting the topic and agent. Claude uses `--by Claude`. Only start imports new reports and remembers a revision. Add `--preview` for a read-only view.

- [Building collapse and rubble](docs/destruction.md) — `destruction`
- [Cars, steering and road traffic](docs/vehicles.md) — `vehicles`
- [Horses and riding](docs/horses.md) — `horses`
- [Hudson Land theme park](docs/park.md) — `park`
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
node tools/project.mjs pending aircraft
node tools/faults.mjs show F047
node tools/project.mjs function bodyStep
node tools/project.mjs callers bodyStep
node tools/project.mjs failures
node tools/project.mjs failures people walk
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

- Start shows Git status, likely open faults, handover excerpts, recent commits and a guide. Each agent and topic has its own local last-start revision in ignored `native/work/project-sessions`. Commit summaries cover the whole repository and are capped at three. Use Git for the full range. Pending expands matching handovers. Untagged work stays visible. Fault matching uses titles and handover IDs, so search the fault tool before claiming work.
- Find searches live Git-visible files. Function shows one definition, capped at 5,000 characters unless you add `--full`. Callers lists possible direct calls by name. Both accept a file filter after the name. Check ambiguous overloads, macros, methods, indirect calls and unusual syntax with `rg -n`.
- Checks suggests commands for Studio changes or supplied paths. Select only checks affected by the edit, including relevant extras. Run engine and Studio tests separately. Failures summarises saved engine logs by date. Missing markers alone cannot establish a pass.
- History shows recent changes to a topic’s entry files. Resume is a read-only overview. The full release procedure remains in `.claude/skills/release/SKILL.md`.

## Keeping it useful

Update the matching guide in the same commit as a lasting decision. For a rejected approach, record the attempt, observed failure, evidence and safer choice in a sentence. Keep performance comparisons in [performance](docs/performance.md). For active work put `<!-- topics: aircraft physics -->` directly above each relevant paragraph in studio/UNFINISHED.md, with a blank line before the comment. Use topic IDs from this directory. Keep the author, date, files, checks, outstanding gaps and next step together.

Each guide has a short body and one-line fields. Start lists Studio-relative files with optional function names after a colon. Match uses filename stems or Studio-relative globs with a slash or extension. Find supplies aliases. Related lists topic IDs. Engine lists common checks and optional Also lists specialised checks. Tests lists stems from tests/*.test.mjs. Use a dash for an empty required field.

Link new guides above. Verify checks directory links, aliases, related topics, handover tags, file patterns, entry points, tracked source coverage, engine check coverage and named Studio tests. Review written descriptions manually. No generated index needs committing.
