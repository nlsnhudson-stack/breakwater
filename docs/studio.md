# Studio editing and native preview

Trace the editor action into the saved model, then reopen it and compare preview and packed output. Keep editable content in Studio.

If a tool is missing, explain the editor change and cost and let the player choose. Test save, reopen and undo. Use npm.cmd run smoke for integration where appropriate.

- Start: editor.mjs:showList model.mjs store.mjs masters.mjs native-view.mjs native-delta.mjs native/studio_view.inc
- Match: main.cjs preload.cjs index.html *.css projects/* library/masters/* builder-panel workshop* viewport live-canvas architecture construct facades blocks kits shaper surface-pack arcades bell-* brands castleworks civic* craft dressing *things frontage furnish goods industry inspect lobbies partcache plan scenes shopkit stone studio wires kit06 models06 drawn_room hold_stairs livePanel06 merge06 panel06 roofs room* thing_kit tools/*-masters.mjs tools/import-bell.mjs tools/unpack.mjs tests/*-live.mjs tests/fox* tests/terrace06.mjs
- Find: editor authoring viewport masters workshop
- Related: maps people vehicles
- Engine: made
- Tests: release05 bell shelves subway editor architecture masters native-view workshop


Studio detail notes are in [history/studio-2027-01-01.md](history/studio-2027-01-01.md).

## Codex and test workflow

Run these in the Studio folder, one native job at a time.

```powershell
./native/build.ps1
npm.cmd test
node studio.mjs verify
node tests/geometry-live.mjs
node tests/fleet-live.mjs
node tests/greggs-live.mjs --reference
node studio.mjs test "The Fox 06" tour
node studio.mjs test "Victorian terrace 06" tour
node studio.mjs test "The Fox 06" hit tests/fox-hit.json
node inspect.mjs "projects/Bell Street 06.bwproject" tests/street06-review.json
npm.cmd run smoke
```

The two projects have saved tours. Use **Test → Walk & photograph property** to run one. Camera and foot coordinates in tour records use Bell Street coordinates, with the engine's 5376 m offset applied internally. An ordinary record captures a view. A walk value of true starts a new walking route. A value of "continue" starts from the previous player position. The engine checks real collision and grounded arrival within 22 cm. A failed walk or absent capture stops approval. Keep a single native session active.

Regenerating examples and the architecture operations example are in [history/studio-2027-01-01.md](history/studio-2027-01-01.md).
