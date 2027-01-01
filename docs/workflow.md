# Development tools and fault records

Use `node tools/faults.mjs close F001 --by Codex --why "Closed at the player's request"` for an open report the player wants closed. Closed is final: leave no checks in its notes, never suggest rechecking it, and reopen only if the player reports it again. Use solve for a verified fix.

Use the shared instructions in ../AGENTS.md. Fault records own fixes, Git owns completed changes, UNFINISHED.md owns open handovers.

Use project.mjs failures for dated log summaries. Searching for “failed” alone flagged passing runs with failed=0. Compare counts and exit status before diagnosing. Follow the release skill for an install.

- Start: tools/project.mjs tools/project-code.mjs:lookup tools/project-session.mjs:start tools/engine.mjs tools/faults.mjs tools/make-game.mjs native/breakwater.cpp
- Match: fault* tools/check-windows.mjs package.json check_tools tools/project-*.mjs tests/helpers.mjs native/common.h native/win.h native/build.ps1 UNFINISHED.md
- Find: tools faults project handover release
- Related: studio
- Engine: -
- Also: faults
- Tests: project faults
