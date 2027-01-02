# Hudson Land theme park

The park stands east of the Metrocentre, behind Hudson Way. Track, legs, decks, queue rails and stalls are ordinary map blocks, so they break like buildings. Cars, wheels and arms move in the engine and read those same blocks to know what still holds them.

- Start: rides.mjs:track rides.mjs:rideOf parkpack.mjs:packPark tools/hudson-land.mjs:hudsonLand native/park.inc:struck native/park.inc:hold native/park_run.inc:step native/park_people.inc:visitors native/park_people.inc:toggle native/park_draw.inc:draw
- Match: park* rides* hudson* library/masters/park*
- Find: park ride coaster wheel dodgem queue
- Related: maps people physics controls
- Engine: park walk cars
- Also: people
- Tests: park masters maps

Change the layout in tools/hudson-land.mjs, then run `node tools/hudson-land.mjs --write`. It removes only what it laid before, marked `by: hudson`, and lays it again, so hand changes to those pieces are lost. Everything else on the map is left alone. Masters come from rides.mjs through `node tools/outdoor-masters.mjs`.

make-game writes the ride shapes, seats, track line and footpaths to game/map-park.bin. A map without the park gets no file and no rides.

Every short length of track, every wheel rim and every arm is tied to the map blocks under it. When those go, a train that reaches the gap leaves the track there with the speed it has, and its riders are thrown with it. An aircraft tears through what it meets. A wheel, tower or swing with its legs gone comes down whole. Children are never hurt.

Visitors walk a graph of crossings to a ride, a stall or a bench. They choose a ride by how near it is and how much room its queue has. Without the distance, queues fell from 120 people to 33 in two and a half minutes because everybody was walking. Each visitor joins the line, goes through the gate, takes a seat, rides, steps off and leaves by the exit side.

Triangle or V joins the front of a queue and gets off again. Pressing twice while moving jumps. One front seat on each coaster train is left for the player. Dodgems are driven with the stick.

Coaster trains must wait eight seconds after leaving the station before the brakes may catch them again. Without that the train that had just left was stopped at once.

Check with `node tools/engine.mjs check "park --day" "park --rides" "park --track" "park --plane"`, then look at the pictures in order.
