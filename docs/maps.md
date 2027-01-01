# British map, packing and streets

Edit streets by hand in Studio. Follow authored placements into the map pack and runtime expansion. Check terrain and road connections at the boundary.

Keep the British map. Validate with a fresh pack in a work area and verify save compatibility before installing. Walk, drive and fly the changed route.

- Start: tools/british-map.mjs mapmaker.mjs mappack.mjs:packMap native/worldmap.inc:expand native/terrain.inc native/street_stream.inc
- Match: maps/* maptools maphistory map* city* highstreet* street_cells ground* bridges roads ways wayedit plots countryside tools/town-* tools/city* coast* waterways relief packjob areas estates landmarks lay outdoors plants seaside asphalt greenery paved paving06 span_checks world_checks odds_checks lift_checks lifts street_checks street_waves tools/rural.mjs tools/block.mjs tools/castle.mjs tools/layout.mjs tools/growth.mjs tools/middles.mjs tools/shopping.mjs arcades tools/map-audit.mjs city_checks
- Find: map terrain roads british districts
- Related: studio rendering vehicles
- Engine: city spans walk
- Also: check lift odds
- Tests: maps maptools region mall

## Map inspection

<!-- topics: maps people -->
From Studio run `node tools/map-audit.mjs` to scan the saved British map. The full list in `native/work/map-audit.json` uses Studio IDs and map metres. Bare means at least 450 square metres, at most two placed objects and no building centre. Inspect the ground and surrounding streets before dressing a space. A bounding box alone flagged offset doors, grouped furniture, pier supports and open yards. The second door check uses individual leaves and furniture pieces for the flagged approaches.

<!-- topics: maps people -->
Pack a separate world as in NPC-PLAN.md. Run `node tools/engine.mjs check "city --mall" --work-map` for 18 uphill and downhill NPC lines. Bridge edges and stair runs must meet exactly. A fixed offset from building width previously left the top steps in open air. Keep displays, lights and loose furniture out of the approach. The geometry test also checks end floors and the beer garden.

<!-- topics: maps people -->
Run the same command with `city --door-survey` or `city --pavement-survey`. Save native/work/logs/city.log after each run. A pass means the survey ran. Inspect DOOR and WALK review lines. Doors use three straight tracks up to 0.8 m either side, allowing closed leaves during planning. Pavements of at least six metres use three samples across every 30 cm. These checks flag local obstacles. They cannot establish continuous trips, door operation, crowd capacity or escape during damage.

## British map review, 1 January 2027

<!-- topics: maps people -->
54 overlapping aerial views covered the region. Closer views included the shopping centre, city, airport, castle, coast, towns, port and selected parks. The shopping galleries now have tiled upper walks, guarded landings, seating, lamps and framed displays. The House of Fraser footprint contained eight beer garden objects. The garden now fits west of the store. The changed hedge reduced the packed place count. This initially disabled the pilot. Compare old and new roster anchors and validate every assignment before refreshing the counts in library/routines.json.

<!-- topics: maps -->
The saved map has 7,480 buildings, 83,919 placed objects and 28,416 areas. No building clashes under the regional overlap rule, building centres deep in roads or identical object placements were found. Review 33 object origins inside footprints. Start with the trampoline and washing line at the garage shop (1026, 98), street furniture at the stepped tower (706, −288) and the hangar floodlight (−2990, 46). Keep genuine supports such as pier decks. The 41 sparse candidates comprise 31 parks, six yards, three squares and one garden. The port yard and square overlap. Cavendish Court has a play area. Prioritise the long open Metrocentre forecourt and the rear service walls before adding anything to green spaces. Preserve apron clearance, fields and beach access.

<!-- topics: maps people -->
The final pack gave clear NPC planning lines both ways on 18 escalators. Of 106,506 door leaves, 105,334 met the size filter. 81,707 had a straight crossing. Of 23,627 needing review, 183 failed even at the threshold, including 132 in 44 thatched cottages. Check upstairs floor height and headroom there first. The pavement survey found at least one failed cross-section on 307 of 1,671 walks (8,891 of 442,531 samples). Start near (871, −3745) and (−3905, −662). Check ground height and actual detours before moving an object. The direct front door screen also picked out bus shelters at (−907, 172) and (73, −752) and three scaffolds. No continuous full-map trip guarantee follows from these tests.
