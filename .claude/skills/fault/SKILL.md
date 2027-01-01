---
name: fault
description: Look into and fix a fault the player reported from the game with d-pad left or F12, or told you about. Use when they say they have reported, marked or saved a fault, name one such as F003, or say something in the game is wrong.
---

# Fix a fault

Run in `studio`.

1. `node tools/faults.mjs` takes in new ones and lists what is open. If the player describes something
   that is not there, `node tools/faults.mjs find "words"`, then `add "words"`.
2. **If it is solved or closed, stop.** Tell the player when and how it was fixed or closed. Go on only if they have seen
   it again since: `reopen F003 --why "what they saw"`.
3. `take F003 --by Claude`. If another agent has it, choose another.
4. `show F003` gives the report. Look at its `picture.png`. If it has no words and the picture does not show
   what is wrong, ask the player in one short question, then `say F003 "their answer"`.
5. `look F003` plays that moment again from the saved game and takes three pictures: then, a few
   seconds later, and from further back. People and traffic will not stand exactly where they stood.
6. If it names an earlier fault at the same place, read how that was solved first.
7. Fix the cause. Add to the check that should have caught it. Build, run that check, and `look` again.
8. `solve F003 --by Claude --cause "..." --fix "files and what changed" --check "what you ran and saw"`.
   If it only might be fixed, leave it open and `say` what you tried and what it ruled out.
