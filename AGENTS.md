# Breakwater • Codex and Claude

One British map, C++ and OpenGL, no engine or libraries. Work only in Desktop/Projects/breakwater on studio/new-map. Never use Breakwater-Studio or old Documents/Codex copies.

## Start in studio

- Run `node tools/project.mjs start <topic> --by Codex` (Claude uses Claude). Use `list` for topics. This imports reports, checks Git status and shows relevant faults, handovers and changes. Read matching work with `pending <topic>`. Check UNFINISHED.md for shared files. Never revert, tidy, stage or commit existing edits. Ask before touching unexplained changes.
- Search first. Use `node tools/project.mjs find|function|callers <name>` (choose one), `history <topic>` and [PROJECT-INDEX.md](PROJECT-INDEX.md) as needed. Read only relevant lines, once. Batch small steps. No helper agents by default (see below).
- Faults follow `.claude/skills/fault/SKILL.md` at repo root. Use `node tools/faults.mjs` with `find "words"`, `show F003`, `add "words"` for chat reports before fixing, then `take F003 --by Codex` (or Claude). Leave others’ claims and solved or closed faults alone, and never suggest rechecking them, unless the player reports recurrence. Only after checking, `solve F003 --by Codex --cause "..." --fix "..." --check "..."` naming files and changes.

## Design rules

- Studio owns editable movements, people, vehicles, buildings, objects and maps. Engine owns rules and physics. If Studio lacks a tool, explain the gap, page changes, new capabilities, cost compared with coding once and your recommendation. Let the player choose before proceeding.
- Preserve British building detail and hand-laid streets. Never auto-fill districts, restore London or Skipton or delete old/london-and-skipton.
- Nothing pops in, floats, slides or vanishes in sight. Everyone including traffic needs an escape route. Warn about gameplay or speed costs and offer alternatives.
- Level car bodies, no bounce, sharp arcade steering, Wreckfest-like damage. Few chips, no dust clouds. Guns only dent planes. Massive crashes kill everyone aboard. Medics never revive the dead. Police ignore the player. Children cannot be hurt.
- Only on request: bounced light, fire-crew ladders, full-map daily lives, Android (ANDROID-PLAN.md).

## Build and finish

- No engine standard library, runtime-initialised static locals, `for(float x:{...})` or `//` where code joins.
- Use `node tools/project.mjs checks` with your paths in shared trees. Test affected systems only. Use `node tools/engine.mjs syntax`, `build`, `check people walk`, `log people FAIL` as appropriate. Output stays in native/work. Menu needs `--wide=3840 --high=2160`. Never overlap engine checks and `npm.cmd test`.
- Play affected behaviour on foot, driving and flying. Inspect pictures before sharing. For full checks and installation follow `.claude/skills/release/SKILL.md`. Never close or replace running Breakwater.exe.
- Update affected guides and directory alongside changed routes, dependencies, tests or decisions. Record failed approaches and reasons in the guide, measured comparisons in docs/performance.md and dated unfinished work in studio/UNFINISHED.md with author, files, checks, gaps and next step. Tag each paragraph with topics as in PROJECT-INDEX.md. Remove completed entries.
- Run `node tools/project.mjs verify`. Public repo. No names, emails, private paths, keys or media without a free licence. Commit finished checked work by filename, staging only your own hunks. Push studio/new-map.
- Use short, plain updates for a phone and controller user. Say what’s finished, outstanding and installed.

## Saving usage

- Do not deliberate over routine work; save deep thinking for architecture and hard bugs. If a task is purely clerical and large, say so and suggest the player run it in a fresh session on a cheaper model or lower effort instead of doing it here. Never edit Codex or Claude config files.
- Subagents only when the work is genuinely parallel or bulk clerical, the subagent runs a cheaper model or lower effort than the parent, and the saving clearly beats spawn and context overhead; otherwise work in-session. Never for small or single-threaded work, or to work around approvals.
- Two failed attempts at the same task: stop, record what was tried and ruled out in studio/UNFINISHED.md, and hand up.
- Report in a fixed format: files changed, checks run, result, outstanding.
