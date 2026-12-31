# Flight, cabins and wrecks

Flight surveys contacts before resolving cuts that can move body arrays. Check detached pieces separately. Seats, loose passengers and escape paths depend on the damaged shell.

Replaying a save can omit the affected passenger. Inspect a freshly damaged occupied cockpit and try exiting. Guns dent planes. Massive crashes kill everyone aboard.

- Start: native/flight.inc:bodyStep native/flight_contact.inc:survey native/flight_fragments.inc:loose native/passengers.inc:tuck native/cabin_rush.inc native/wreck_ways.inc planes.mjs cabins.mjs
- Match: flight* air* plane* cabin* fleet* cockpit passenger* wing* wreck* tail* seat_loads hangar* jump_flight crash_fx05 chair_indices new_planes felt deck_checks exit_checks harm_checks things_checks plough street_airfield wind06 tools/make-planes.mjs
- Find: plane planes flight a380 cabin wreck passengers helicopter
- Related: physics destruction people
- Engine: air crash wreck belts
- Also: planes deck exit harm frame tail holes things wings
- Tests: editor native-view
