# British map, packing and streets

Edit streets by hand in Studio. Follow authored placements into the map pack and runtime expansion. Check terrain and road connections at the boundary.

Keep the British map. Validate with a fresh pack in a work area and verify save compatibility before installing. Walk, drive and fly the changed route.

- Start: tools/british-map.mjs mapmaker.mjs mappack.mjs:packMap native/worldmap.inc:expand native/terrain.inc native/street_stream.inc
- Match: maps/* maptools maphistory map* city* highstreet* street_cells ground* bridges roads ways wayedit plots countryside tools/town-* tools/city* coast* waterways relief packjob areas estates landmarks lay outdoors plants seaside asphalt greenery paved paving06 span_checks world_checks odds_checks lift_checks lifts street_checks street_waves tools/rural.mjs tools/block.mjs tools/castle.mjs tools/layout.mjs tools/growth.mjs tools/middles.mjs tools/shopping.mjs arcades tools/map-audit.mjs tools/map-review.mjs city_checks
- Find: map terrain roads british districts
- Related: studio rendering vehicles
- Engine: city spans walk
- Also: check lift odds
- Tests: maps maptools region mall map-access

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

## District work after the inspection

<!-- topics: maps people -->
Use tools/map-review.mjs at the end of tools/british-map.mjs for the individual household, shopping, court, station and garden adjustments. The saved British map retains its other edits. The generated region already differed around later newspaper stands and plot dressing, so do not replace the saved map wholesale. If the early map order changes, recheck the placement IDs. Keep the two supporting pier deck pieces under the pavilion. The five remaining low-object patches are three basketball pitches, the tennis court and the narrow strip beside the lorry park. Keep the playing surfaces and service access clear.

<!-- topics: maps people -->
Door-centre checks use the shut position of the moving leaf. A check against the centres of individual cell bars falsely counted part of the frame. The cottage problem was a passage narrower than a person between the partition and the stair rail. Police and fire offices omitted a doorway from their desk plans, and a consultation door was behind a whiteboard. Test each after changing the recipes. The service station and its yard now sit east of the terrace gardens. The playground and the growing plots have separate boundaries.

<!-- topics: maps people -->
At Cable Green the park outline ran across a terrace and the play equipment sat behind garden fences. Keep the playground in the strip between the two rows of back gardens, with access at either end. The small garden to the north-east shares its block with the allotments. Check both boundaries after moving houses. In ways.mjs blend the height of a turning head into its own road. Snapping to the end height produced a step on the sloping pavement at Abbots Lane.

<!-- topics: maps people -->
The door survey also samples turning approaches from a common point at the sill. It counts a bend only if both sides have clearance. This is a local geometry screen. Always read the remaining review count as well as the threshold count. The pavement survey runs the crowd planner across gaps between strolls and checks short sides with no usable stroll. Read disconnected in the log. Individual sample failures still include street furniture that people can pass on the other side.

<!-- topics: maps people -->
On 1 January 2027 the revised work pack had 7,480 buildings and 84,023 objects. All 105,332 eligible door leaves had a sampled approach, 84,873 straight and 20,459 turning. Moving the Ashworth shed brought a new tree into the threshold, so the original position was retained after confirming turning clearance. Of 452,364 pavement sections on 3,445 walks, 1,189 on 183 walks still had an obstacle across the sampling line. The planner found all 1,192 local gap links tested, including 15 short sides. The 18 escalators passed both ways. These are local checks on an intact map. They do not simulate every trip.

<!-- topics: maps -->
For comparable pictures run `node tools/engine.mjs check "city --district-views" --work-map --wide=512 --high=288` followed by `node tools/engine.mjs pictures native/work/district-final.png 2 cable allotments forecourt wharf shops station-corner`. The first low camera at Cable Green was inside a tree. Look down between the two rows of gardens instead.
