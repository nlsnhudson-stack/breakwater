# Cars, steering and road traffic

Follow road choices through driving, wheel support and body pose. Check damage separately from suspension. Studio owns vehicle shapes and settings.

F056 exposed shallow banks and body shear. Keep bodies level, steering sharp and wheels grounded without bounce. Watch a fresh rubble climb side-on and follow a queue through a junction.

- Start: native/street_driving.inc:streetDriveStep native/street_suspension.inc:surface native/street_ride.inc native/traffic_flow.inc native/coach.inc native/street_damage.inc:hit vehicle-panel.mjs vehicles.mjs
- Match: street_car* street_tyre* street_arcade* street_crush* street_impact* street_torque* street_mobility street_drive* street_plough* cars* car_handling coach* handling* motoring traffic* world_traffic map_vehicles map_ride vehicle-* crush street_crash_reel beams
- Find: cars car traffic driving tyres suspension bus
- Related: physics destruction maps
- Engine: cars ride handling traffic
- Also: drive lanes
- Tests: maps

<!-- topics: vehicles maps -->
In native/map_ride.inc, two tyres on the same axle can stay on a stone bridge pier with the other axle over water. Counting contacts alone held the car up after the deck collapsed. Check for support beneath the chassis in this case so a normal crest still carries the car. Run spans on the work map as well as ride, cars, handling and traffic. The collapse depended on the packed scene and did not reproduce on the older pack.
