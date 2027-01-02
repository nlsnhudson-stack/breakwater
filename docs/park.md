# Hudson Land theme park

The park stands east of the Metrocentre, behind Hudson Way. Track, legs, decks, queue rails and stalls are ordinary map blocks, so they break like buildings. Cars, wheels and arms move in the engine and read those same blocks to know what still holds them.

- Start: rides.mjs:track rides.mjs:rideOf parkpack.mjs:packPark tools/hudson-land.mjs:hudsonLand native/park.inc:struck native/park.inc:hold native/park_run.inc:step native/park_people.inc:visitors native/park_people.inc:toggle native/park_draw.inc:draw native/acts.inc:perform
- Match: park* rides* hudson* library/masters/park* acts* people/show*
- Find: park ride coaster wheel dodgem queue entertainer act
- Related: maps people physics controls
- Engine: park walk cars people moves
- Also: people
- Tests: park masters maps shelves moves

Change the layout in tools/hudson-land.mjs, then run `node tools/hudson-land.mjs --write`. It replaces only what it laid before, marked `by: hudson`, so hand changes to those pieces are lost. Each path is one line that the paving, edging, lamps and visitors all follow. Masters come from rides.mjs through `node tools/outdoor-masters.mjs`. make-game writes game/map-park.bin; a map without the park gets none.

A fence runs all the way round with one main gate. Six emergency gates stay shut from outside and open for frightened people or a player pushing from inside.

The coaster is written once in rides.mjs:course, by the player's choice. The engine holds one coaster only.

Every length of track, rim and arm is tied to the map blocks under it. When those go, a train leaves the track at the gap with the speed it has. A wheel, tower or swing with its legs gone comes down whole. Children are never hurt.

Visitors walk between crossings to a ride, a stall or a bench, choosing by distance and room in the queue.

Entertainers are the master Park act, one of six by its `act` setting. Movements are in library/moves, costumes in people/show.mjs, and balls and lasso in native/acts.inc. hudson-land.mjs:perform lays them with places to watch from. The check needs people watching.

Triangle or V joins the front of a queue and gets off again; twice while moving jumps. Dodgems are driven with the stick.

Check with `node tools/engine.mjs check "park --acts" "park --fence" "park --day" "park --rides" "park --track" "park --plane"`, then look at the pictures. Faults already met: [history/park-2027-01-02.md](history/park-2027-01-02.md).
