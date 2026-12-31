# British map, packing and streets

Edit streets by hand in Studio. Follow authored placements into the map pack and runtime expansion. Check terrain and road connections at the boundary.

Keep the British map. Validate with a fresh pack in a work area and verify save compatibility before installing. Walk, drive and fly the changed route.

- Start: tools/british-map.mjs mapmaker.mjs mappack.mjs:packMap native/worldmap.inc:expand native/terrain.inc native/street_stream.inc
- Match: maps/* maptools maphistory map* city* highstreet* street_cells ground* bridges roads ways wayedit plots countryside tools/town-* tools/city* coast* waterways relief packjob areas estates landmarks lay outdoors plants seaside asphalt greenery paved paving06 span_checks world_checks odds_checks lift_checks lifts street_checks street_waves tools/rural.mjs tools/block.mjs tools/castle.mjs tools/layout.mjs tools/growth.mjs tools/middles.mjs tools/shopping.mjs
- Find: map terrain roads british districts
- Related: studio rendering vehicles
- Engine: city spans walk
- Also: check lift odds
- Tests: maps maptools region
