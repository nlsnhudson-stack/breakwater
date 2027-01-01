# Flight, cabins and wrecks

Wreck entry in native/wreck_ways.inc checks for intact footing before choosing a landing point in an upright cabin. The frame check covers walking and climbing in through damaged openings.

The nose keeps its length in contact checks and in the rendered aircraft. The impact value in native/impact05.inc drives injury severity and the damaged finish in native/flight.inc. Folding the nose displaced the shell from cabin objects and left visible ripples. The deck check now compares the cockpit view with the original eye position after a hard nose strike.

When the fuselage breaks, each cabin rail ends at the cut and loose strips follow their attachment. The tail check moves the A320 tail 100 metres away and checks that a two metre rail still measures two metres across its two pieces.

Flight surveys contacts before resolving cuts that can move body arrays. Check detached pieces separately. Seats, loose passengers and escape paths depend on the damaged shell.

The pilot can leave the controls at any angle. In flight the exit button puts the pilot inside the cockpit. Return there and press V or Triangle to take control. The deck check uses both A320 attitudes from F083 and F084 to test walking on the ceiling and falling towards the rear of the cabin.

Replaying a save can omit the affected passenger. Inspect a freshly damaged occupied cockpit and try exiting. Guns dent planes. Massive crashes kill everyone aboard.

- Start: native/flight.inc:bodyStep native/flight_contact.inc:survey native/flight_fragments.inc:loose native/passengers.inc:tuck native/cabin_rush.inc native/wreck_ways.inc planes.mjs cabins.mjs
- Match: flight* air* plane* cabin* fleet* cockpit passenger* wing* wreck* tail* seat_loads hangar* jump_flight crash_fx05 chair_indices new_planes felt deck_checks exit_checks harm_checks things_checks plough street_airfield wind06 tools/make-planes.mjs
- Find: plane planes flight a380 cabin wreck passengers helicopter
- Related: physics destruction people
- Engine: air crash wreck belts
- Also: riders planes deck exit harm frame tail holes things wings
- Tests: editor native-view cabin

<!-- topics: aircraft people -->
Run `node tools/engine.mjs check "riders --cabin-brain"` for an isolated A380 aisle passenger, then riders, belts, deck, exit, holes, air, crash and wreck for occupied flights. The isolated test walks a named survivor past the stair rail, down the aft stair and to the slide. Check the matching street identity, maximum step, closed door and interrupted stair separately. Disabling stairs in Studio intentionally changes the stock A380 check. Test with the stock profile first.

<!-- topics: aircraft people -->
In native/passengers.inc a blocked passenger stops, turns towards the next leg and walks when the route clears. Fear alone no longer raises both hands towards a seat. A safe dry landing starts a survivor running away. The cabin brain check covers the empty grip and dry landing.

native/cabin_routes.inc uses the surviving shell section, local deck, aisle, queue and outside clearance. The upper bypass follows the same aft stair dimensions as the player. A failed route waits and retries instead of placing the rider outside the hull. native/cabin_crawl.inc probes support along gravity after a roll. A surface check alone cannot establish a route through arbitrary debris. native/cabin_grip.inc keeps the hand target in the aircraft section, checks that its fitting remains bolted and releases under excessive load. Keep the passenger priority in feelIt. Reserving all physics slots for belted figures before considering unrestrained occupants failed both rough-air cases. A wide aisle can require a recovery step before contact.
