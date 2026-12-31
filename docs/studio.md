# Studio editing and native preview

Trace the editor action into the saved model, then reopen it and compare preview and packed output. Keep editable content in Studio.

If a tool is missing, explain the editor change and cost and let the player choose. Test save, reopen and undo. Use npm.cmd run smoke for integration where appropriate.

- Start: editor.mjs:showList model.mjs store.mjs masters.mjs native-view.mjs native-delta.mjs native/studio_view.inc
- Match: main.cjs preload.cjs index.html *.css projects/* library/masters/* builder-panel workshop* viewport live-canvas architecture construct facades blocks kits shaper surface-pack arcades bell-* brands castleworks civic* craft dressing *things frontage furnish goods industry inspect lobbies partcache plan scenes shopkit stone studio wires kit06 models06 drawn_room hold_stairs lifts lift_checks livePanel06 merge06 panel06 roofs room* thing_kit things_checks tools/*-masters.mjs tools/import-bell.mjs tools/unpack.mjs tests/*-live.mjs tests/fox* tests/terrace06.mjs
- Find: editor authoring viewport masters workshop
- Related: maps people vehicles
- Engine: made
- Tests: release05 bell shelves subway editor architecture masters native-view workshop
