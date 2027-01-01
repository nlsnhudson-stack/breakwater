# Studio editing and native preview

Trace the editor action into the saved model, then reopen it and compare preview and packed output. Keep editable content in Studio.

If a tool is missing, explain the editor change and cost and let the player choose. Test save, reopen and undo. Use npm.cmd run smoke for integration where appropriate.

- Start: editor.mjs:showList model.mjs store.mjs masters.mjs native-view.mjs native-delta.mjs native/studio_view.inc
- Match: main.cjs preload.cjs index.html *.css projects/* library/masters/* builder-panel workshop* viewport live-canvas architecture construct facades blocks kits shaper surface-pack arcades bell-* brands castleworks civic* craft dressing *things frontage furnish goods industry inspect lobbies partcache plan scenes shopkit stone studio wires kit06 models06 drawn_room hold_stairs livePanel06 merge06 panel06 roofs room* thing_kit tools/*-masters.mjs tools/import-bell.mjs tools/unpack.mjs tests/*-live.mjs tests/fox* tests/terrace06.mjs
- Find: editor authoring viewport masters workshop
- Related: maps people vehicles
- Engine: made
- Tests: release05 bell shelves subway editor architecture masters native-view workshop

<!-- topics: studio maps people -->
For hotel suites in blocks.mjs keep the wardrobe at the opposite end of the entrance wall from the off-centre door. A character could stand at the sill but the wardrobe left just 23 cm beyond it. In industry.mjs stop decorative courses at the jambs of the warehouse door and loading bays. The continuous courses blocked the doorway at waist height. Keep the projecting brick piers out of openings too. The Rope Store sign needs a 13 cm backing on the 10 cm piers or the centre of the name is hidden. Check both recipes with tests/map-access.test.mjs and the packed door survey in docs/maps.md.

<!-- topics: studio people aircraft -->
Select an aircraft in Fleet and open Make for Passenger grips and exits. The deck drawing is a plan of the intact cabin. Adjust seat back grip height and inset, select a fixed galley, stair, rail or partition in Inspect, then add a grip and move it within that fitting. Up to eight extra points are stored relative to their nodes. The centre aisle hint only measures horizontal distance. Check the actual reach in flight. On the A380 the aft stair link can be disabled. Save for every map writes the aircraft profile.

<!-- topics: studio people aircraft -->
Moves contains Cabin hold, Cabin brace, Cabin guide and Cabin crawl. Open Cabin contacts on Cabin hold for independent catch and release times as fractions of the movement, grip strength and position across the back. Blue and amber bars show the active intervals. The preview uses a reference seat. The live solver checks the actual fitting. Two previously unused words per movement hold the contacts. Existing files with zero words have no contacts. placeMoves also writes cabin.bin from the saved aircraft, so include it with moves.bin. Run npm.cmd run smoke:moves for hidden previews.
