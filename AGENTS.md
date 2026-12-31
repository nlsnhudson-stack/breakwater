# Breakwater: notes for every agent (Claude, Codex or any other)

Breakwater is a destruction sandbox on one big British map, written in C++ and OpenGL with no
engine or libraries. Breakwater Studio, in the same folder, makes its buildings, vehicles,
people, movements and maps.

## Before you start

1. **Work here only**: `Desktop\Projects\breakwater`, branch `studio/new-map`. Do not work in
   `Desktop\Projects\Breakwater-Studio` or in the older copies and worktrees under
   `Documents\Codex`. Those are finished or belong to other work.
2. **Read the fault list**: in `studio`, run `node tools/faults.mjs`. It takes in anything the
   player has reported from the game and lists what is open.
   - A **solved** fault is finished. Do not look into it, redo it or improve it unless the player
     says it has come back. `node tools/faults.mjs find "words"` tells you if something was
     fixed before, and how.
   - Say which one you are on: `take F003 --by Codex` (or `--by Claude`). Leave one that somebody
     else has taken.
   - When it is fixed and checked: `solve F003 --by Codex --cause "..." --fix "..." --check "..."`.
     Name the files and what changed: the next agent has only that to go on. Never mark one
     solved that you have not checked.
   - When the player tells you about a fault in the chat, `add "words"` first, then fix it.
3. **Look at `git status`.** Another agent may be working in this folder at the same time. Files
   that were changed before you came are theirs: do not revert, tidy, stage or commit them.

Two jobs have step by step notes, for any agent: `.claude/skills/fault/SKILL.md` (fix something the
player reported) and `.claude/skills/release/SKILL.md` (check, push and update the game).

## Project directory for Codex and Claude

- From `studio`, run `node tools/project.mjs <topic>` before exploring code. Use `list`
  for topics, `find <name>` for live line numbers and `history <topic>` for recent changes.
  On handover use `resume` and read UNFINISHED.md. Open only relevant lines and guides.
- Run `node tools/project.mjs checks` to select checks. Pass your own Studio-relative paths
  in a shared tree. Review unmapped files and cross-system effects yourself.
- Keep [PROJECT-INDEX.md](PROJECT-INDEX.md) and the affected `docs/` guides current in the
  same commit when entry points, dependencies, checks or decisions change. Record measured
  comparisons in `docs/performance.md`. Run `node tools/project.mjs verify` before committing.
- Native code starts in `native/breakwater.cpp`. Studio usage is in README.md and plans in
  PLAN.md. The installed `game/` is made by `tools/make-game.mjs` and stays outside Git.

## Make it in Studio, not in code

Movements, people, vehicles, buildings, objects and maps are made in Studio and saved as files the
game reads, so the player can open and change them. Do not write one straight into the engine.

If Studio cannot do it yet, do not quietly work round it in code. Tell the player:
1. what Studio is missing;
2. what would have to change in Studio to do it: which page or tool, and what they could then do there;
3. how big a job that is, next to doing it once in code, and which you would choose.

Then let them pick. Rules and physics, such as how traffic queues or a wall breaks, belong in the engine.

## Building and checking

Run in `studio`. Everything goes to `native/work`, so the player's game is not touched.

```
node tools/engine.mjs syntax                a second: compile errors only
node tools/engine.mjs build                 40 seconds
node tools/engine.mjs check people walk     only what your change can affect
node tools/engine.mjs log people "FAIL"     look in a log without reading all of it
node tools/engine.mjs list                  every check there is
```

- Test the part you changed. The full round is for a release: see `.claude/skills/release/SKILL.md`.
- `menu` needs `--wide=3840 --high=2160`.
- Do not run checks and `npm.cmd test` at the same time: together they run out of memory.
- Look at pictures before you show them to the player.
- Never close or replace `Breakwater.exe` while it is running.

## How the player wants it

- **Play it as the player would**, on foot, driving and flying. A passing check is not enough.
- **Nothing just appears, floats, slides or vanishes** while somebody is watching.
- **Nobody gets stuck**: the player, people and traffic always have a way out.
- **Speak up** if an idea would hurt the game or its speed, and offer something better.
- Plain words, short answers. They follow from a phone, and use a controller.
- The British map is the whole game. London and Skipton are on `old/london-and-skipton`; never
  bring them back, and never delete that branch.
- Vehicles never bounce. Car bodies stay level, with sharp arcade steering. Cars damage like Wreckfest.
- Crashes throw few chips and no dust clouds. Guns only dent planes. In a massive crash everybody
  aboard dies, and medics do not bring back the dead.
- Police ignore the player. Children cannot be hurt.
- Buildings keep their full detail. Streets are laid out by hand: no filling districts automatically.
- Not to be started unless asked: bounced light, fire-crew ladders, daily lives over the full map, the
  Android port (`studio/ANDROID-PLAN.md`).

## Keep usage down

- Search first, then read only the part you need. Do not read again what these notes, the fault list
  or this chat already say.
- Run only the checks your change can affect, and look in logs with `engine.mjs log`.
- No helper agents unless the player asks for them.
- Put several small steps in one command. Keep answers and progress notes short.

## Code and git

- The engine uses no standard library. No `static` local that starts from a run-time value, and no
  `for(float x:{...})`.
- Never put a `//` comment on a line that other code will be joined to.
- Commit only your own files, by name. In a file that somebody else has also changed, stage only
  your own part.
- The repository is **public**: no names, e-mail addresses, private paths, keys, or sounds and
  pictures without a free licence.
- Finished, checked work is committed to `studio/new-map` and pushed.

## Before you stop

- Do not leave finished work uncommitted. Check it and commit it.
- If something has to stay half done, say so in `studio/UNFINISHED.md`: who you are, the date, which
  files, what works, what does not, and the next step. Remove your entry when it is done.
- Read that file when you start. Changed files that nobody has explained there still belong to
  somebody: ask the player before you touch them.
- Tell the player what is finished, what is not, and whether it is in the game they run.
