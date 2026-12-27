---
name: release
description: Check, commit and push finished Breakwater work and put it in the player's game folder. Use when the player asks to update the game, make a new build, or commit and push.
---

# Release Breakwater

Run everything in `studio`. Stop at the first thing that fails, fix it, and start that step again.

1. **What is going out.** `git status --short`. List your own files. Leave another agent's unfinished
   files alone and name them in your answer.
2. **Stage your part by name**, never `git add .`. If a file also holds somebody else's changes, stage only yours.
   Then `git diff --cached` for private paths, names, e-mail addresses and keys. The repository is public.
3. **Build what a commit would hold**: `node tools/engine.mjs build --staged`. The folder may work
   only because of files that are not staged.
4. **Check.** Pick the rows your change touches; all of them only after a change to physics,
   drawing or saving. The checks take turns by themselves.

   | Changed | Checks |
   |---|---|
   | Anything | `faults walk` |
   | Buttons, menus | `controller`, and `menu --wide=3840 --high=2160` |
   | People, wounds | `people dolls wounds riders things` |
   | Crash scenes | `scene rescue news` |
   | Aircraft | `wreck holes hull wings frame exit harm` |
   | Vehicles, traffic | `cars traffic crash fares derail` |
   | Breaking, blasts, guns | `blast arms` |
   | Studio or maps | `npm.cmd test`, then `npm.cmd run smoke` |
   | Speed | `node tools/engine.mjs speed`, before and after |

5. **Commit** with a message that says what the player will notice, then push `studio/new-map`.
   Keep `main` in step: `git push origin studio/new-map:main`. Never force it.
6. **The game folder.** If `Breakwater.exe` is running, ask the player to close it. Then
   `./native/build.ps1` and `node tools/make-game.mjs "British map"`. Always give the name: without it
   the small test map is packed. `build.ps1` takes the folder as it is, with everybody's unfinished
   work. If that must not go out, build from a clean copy of the commit. If the game they have now
   already holds another agent's work, do not take it away from them: ask.
7. **Faults.** Mark each one that this fixes: `node tools/faults.mjs solve ... --commit <hash>`.
8. **Tell the player** in plain words: what is new, what to try, what is not in it.
