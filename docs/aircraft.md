# Flight, cabins and wrecks

Wreck entry in native/wreck_ways.inc checks for intact footing before choosing a landing point in an upright cabin. The frame check covers walking and climbing in through damaged openings.

The nose keeps its length in contact checks and in the rendered aircraft. The impact value in native/impact05.inc drives injury severity and the damaged finish in native/flight.inc. Folding the nose displaced the shell from cabin objects and left visible ripples. The deck check now compares the cockpit view with the original eye position after a hard nose strike.

When the fuselage breaks, each cabin rail ends at the cut and loose strips follow their attachment. The tail check moves the A320 tail 100 metres away and checks that a two metre rail still measures two metres across its two pieces.

Flight surveys contacts before resolving cuts that can move body arrays. Check detached pieces separately. Seats, loose passengers and escape paths depend on the damaged shell.

The pilot can leave the controls at any angle. In flight the exit button puts the pilot inside the cockpit. Return there and press V or Triangle to take control. The deck check uses both A320 attitudes from F083 and F084 to test walking on the ceiling and falling towards the rear of the cabin.

Replaying a save can omit the affected passenger. Inspect a freshly damaged occupied cockpit and try exiting. Guns dent planes. Massive crashes kill everyone aboard.

A car is soft to an aircraft. AirPair::apply gives it a gash at most, and the bump check drives every plane into one car at six speeds. Loose car panels are pushed aside, never treated as walls.

- Start: native/flight.inc:bodyStep native/flight_contact.inc:survey native/flight_fragments.inc:loose native/passengers.inc:tuck native/cabin_rush.inc native/wreck_ways.inc planes.mjs cabins.mjs
- Match: flight* air* plane* cabin* fleet* cockpit passenger* wing* wreck* tail* seat_loads hangar* jump_flight crash_fx05 chair_indices new_planes felt deck_checks exit_checks harm_checks things_checks plough street_airfield wind06 tools/make-planes.mjs
- Find: plane planes flight a380 cabin wreck passengers helicopter
- Related: physics destruction people
- Engine: air crash wreck belts
- Also: riders planes deck exit harm bump frame tail holes things wings
- Tests: editor native-view cabin


Cabin-brain check detail is in [history/aircraft-2027-01-01.md](history/aircraft-2027-01-01.md).
