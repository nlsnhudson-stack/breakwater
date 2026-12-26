# Plan of work, from 25 December 2026

Each goal is finished, checked, committed and pushed before the next one starts.

1. **Ships** - done. Five new designs, six flooding holds, sinking that follows from the damage.
2. **Movement** - done. Faster, higher jump, crouch, slide, climbing onto ledges.
3. **Start at the airport** - done. Pick a plane and take off from the runway.
4. **Effects** - done. Nothing hangs in the air after a collapse; dust and chips match the size of the hit.
5. **Light, day and night** - done. Lower, warmer sun and damp roads by day; rooms lit one by one at night, with depth behind the glass.
6. **Cars** - done. Grip, weight, throttle, gears, brakes, handbrake, steering and camera reworked. Cars shunt each other instead of blowing apart; hedges burst and give way, for planes too; knocks throw a few solid bits and no cloud; a game saved after a crash loads again.
7. **Vehicle models and damage** - done. Smooth, closer to real shapes for all 28 vehicles. Damage in the manner of Wreckfest: the bodywork bends where it is hit, bonnets and doors spring open, bumpers, doors, bonnets and wheels come off as whole bent pieces, glass crazes, bare metal shows, burnt-out wrecks go to soot. Fun Car Mode makes the car far tougher underneath while it still looks wrecked, and it blasts through buildings without stopping.
8. **Weapons** - done. Six weapons, with muzzle flash, recoil and carry movement; the launcher blasts from both ends. New anti-aircraft gun with shells that burst beside aircraft and a mark showing where to aim. New guided missile that is steered through buildings until it is set off. Fireball, sparks, burning bits and smoke redone. Every weapon and every kind of vehicle blown up and compared (`--map --boom-review`): a rocket now wrecks a car instead of marking it, and smoke no longer blacks out the sky.
9. **Controls and settings** - done. One controller layout on foot and in everything that moves: Circle crouches, Select starts again, R3 changes the view, Square opens and works things, Triangle gets in and out, L1 is the weapon wheel, R1 the next weapon, L2 aims or sets off explosives. Down on the d-pad puts a player beside the other one, or into their plane, car or boat. The mouse looks about without holding a button; the right button aims. Shadows, grass, clouds, reflections, corner shading, glow and smoke can each be turned down or off: from 82 to about 195 frames a second at 2560 x 1440 between everything on and everything off.
10. **Planes**
   - Better looking damage: air rushing past holes blown in the fuselage, and the like.
   - Walk out through a hole on to the wing.
   - Passenger planes: rows of seats far enough apart to walk between.
   - Check crashes, and getting out through holes and wreckage, for faults.
11. **People** - mute voices; new body shapes, clothes and faces; natural walk, run, idle, sit and panic. On ships they climb to the highest deck.
12. **Services** - police, fire and ambulance come to an explosion; police close the road with cones and tape; crews work, then leave.
13. **Trains** - real working trains that go round the map; get on and off at stations; people wait on the platform and board; break the track and a train at speed derails; whatever else trains should do, kept cheap to run.
14. **Audit** - handling measured against Wreckfest: weight, slides you can hold, damage felt in the steering, hits off centre spinning cars (keeping level bodies, sharp steering and no bouncing); engine speed, map layout, textures: fix what is found. Known so far: the wheat fields are too bright a yellow, two cars parked on sports courts, one plain yellow stall, a slow first second after jumping to a new place, small houses without a proper rubble mound, about 1 ms lost to room lights in the heaviest view, planes and boats not drawn between steps. On some country lanes jagged grass curves past the hedgerows and on to the road. A big crash at Ultra dips to 35-45 frames a second for some seconds, and so does the first look round the city. Working lifts: how they break, what they cost to run, and using them with a controller.
15. **Final checks** - all tests, speed at Ultra, pictures day and night, game folder updated. Then a written report for the user: what changed and why, what did not, and how it was made faster.
