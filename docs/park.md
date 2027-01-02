# Hudson Land theme park

The park stands east of the Metrocentre, behind Hudson Way. Track, legs, decks, queue rails and stalls are ordinary map blocks, so they break like buildings. Cars, wheels and arms move in the engine and read those blocks to know what holds them.

- Start: rides.mjs:track rides.mjs:rideOf parkpack.mjs:packPark tools/hudson-land.mjs:hudsonLand native/park.inc:struck native/park.inc:hold native/park_run.inc:step native/park_people.inc:visitors native/park_people.inc:toggle native/park_draw.inc:draw native/park_parade.inc native/acts.inc:perform parksets.mjs
- Match: park* sound_fair rides* hudson* library/masters/park* acts* people/show*
- Find: park ride coaster wheel dodgem queue entertainer act
- Related: maps people physics controls
- Engine: park sound walk cars people moves
- Also: people
- Tests: park masters maps shelves moves

Change the layout in tools/hudson-land.mjs, then run `node tools/hudson-land.mjs --write`. It replaces only what it laid before, marked `by: hudson`, losing hand changes. Each path is one line that paving, edging, lamps and visitors follow. Masters come from rides.mjs and parksets.mjs (stages, services, Space Port, haunted house, floats) through `node tools/outdoor-masters.mjs`. make-game writes game/map-park.bin; a map without the park gets none.

A fence runs all the way round with one main gate. Six emergency gates open only from inside, for frightened people or the player.

The one coaster is written in rides.mjs:course, by the player's choice.

Track, rims and arms are tied to the map blocks under them. When those go, a train leaves the track at the gap and a wheel, tower or swing comes down whole. Children are never hurt.

Visitors choose a ride, stall or bench by distance and room in the queue.

Entertainers are the master Park act, one of six by `act`. Costumes are in people/show.mjs; balls, lasso, balloons and bears in native/acts.inc. hudson-land.mjs:perform lays them with places to watch from.

The parade (Soul part 78) follows map.park.parade. Keep that line clear. Tunes, motors and screams: native/park_sound.inc, native/sound_fair.inc.

Triangle or V joins a queue and gets off; twice while moving jumps. The stick drives dodgems.

Check with `node tools/engine.mjs check "park --acts" "park --fence" "park --day" "park --rides" "park --track" "park --plane" "park --march" "park --sets"`, then look at the pictures. Faults already met: [history/park-2027-01-02.md](history/park-2027-01-02.md).
