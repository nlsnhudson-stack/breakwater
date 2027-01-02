# Flight, cabins and wrecks

Wreck entry in native/wreck_ways.inc checks for intact footing before choosing a landing point in an upright cabin. The frame check covers walking and climbing in through damaged openings.

The nose keeps its length in contact checks and when drawn. Folding it moved the shell off cabin objects.

Flight surveys contacts before resolving cuts that can move body arrays. Check detached pieces separately. Seats, loose passengers and escape paths depend on the damaged shell.

The pilot can leave the controls at any angle. In flight the exit button puts the pilot inside the cockpit. Return there and press V or Triangle to take control.

native/air_crew.inc flies any airborne plane with a live crew and no player, through the ordinary stick, throttle and brakes. Sound planes hold height over the map. Damaged or empty ones land on the runway or a flat field. Wheels only work on ground below 0.28 m. Judge sinking by climb asked for and not given.

One hole turns the crew back. A failing one picks a field. Blast holes burn their edges, torn metal uses slit(). Hands take real points only. See [history/aircraft-2027-01-02.md](history/aircraft-2027-01-02.md).

People sucked out catch the rim or the wing, then lose grip: native/cling.inc.

Sound planes draw their cabin within cabinShows metres. Flights that never land are `passing` in airfield.mjs and change the packed map.

Saves can omit a passenger: inspect a freshly damaged cockpit. Guns dent planes. Massive crashes kill everyone aboard.

A car is soft to an aircraft. AirPair::apply gives it a gash at most, and the bump check drives every plane into one car at six speeds.

- Start: native/flight.inc:bodyStep native/flight_contact.inc:survey native/flight_fragments.inc:loose native/passengers.inc:tuck native/cabin_rush.inc native/wreck_ways.inc planes.mjs cabins.mjs
- Match: cling* flight* air* plane* cabin* fleet* cockpit passenger* wing* wreck* tail* seat_loads hangar* jump_flight crash_fx05 chair_indices new_planes felt deck_checks exit_checks harm_checks things_checks bump_checks crew_checks plough street_airfield wind06 tools/make-planes.mjs
- Find: plane planes flight a380 cabin wreck passengers helicopter
- Related: physics destruction people
- Engine: air crash wreck belts
- Also: cling riders planes deck exit harm bump crew frame tail holes things wings
- Tests: editor native-view cabin passing

Cabin-brain checks: [history/aircraft-2027-01-01.md](history/aircraft-2027-01-01.md).
