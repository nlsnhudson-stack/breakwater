# British map, packing and streets

Edit streets by hand in Studio. Follow authored placements into the map pack and runtime expansion. Check terrain and road connections at the boundary.

Keep the British map. Validate with a fresh pack in a work area and verify save compatibility before installing. Walk, drive and fly the changed route.

Rooms open onto the stair hall without a door. construct.mjs keeps both ends of each flight clear (stairEnds). A 40 cm strip let corner lamps stand on the landing (F088). Repack the map after changing it.

- Start: tools/british-map.mjs mapmaker.mjs mappack.mjs:packMap native/worldmap.inc:expand native/terrain.inc native/street_stream.inc
- Match: maps/* maptools maphistory map* city* highstreet* street_cells ground* bridges roads ways wayedit plots countryside tools/town-* tools/city* coast* waterways relief packjob areas estates landmarks lay outdoors plants seaside asphalt greenery paved paving06 span_checks world_checks odds_checks lift_checks lifts street_checks street_waves tools/rural.mjs tools/block.mjs tools/castle.mjs tools/layout.mjs tools/growth.mjs tools/middles.mjs tools/shopping.mjs arcades tools/map-audit.mjs tools/building-audit.mjs tools/map-review.mjs city_checks
- Find: map terrain roads british districts
- Related: studio rendering vehicles
- Engine: city spans walk
- Also: check lift odds
- Tests: maps maptools region mall map-access stairs

## Map inspection

<!-- topics: maps people -->
From Studio run `node tools/map-audit.mjs` to scan the saved British map. The full list in `native/work/map-audit.json` uses Studio IDs and map metres. Bare means at least 450 square metres, at most two placed objects and no building centre. Inspect the ground and surrounding streets before dressing a space. A bounding box alone flagged offset doors, grouped furniture, pier supports and open yards. The second door check uses individual leaves and furniture pieces for the flagged approaches.

Current counts (1 January 2027 revised pack): 7,480 buildings and 84,023 objects. Dated survey detail is in [history/maps-2027-01-01.md](history/maps-2027-01-01.md).
