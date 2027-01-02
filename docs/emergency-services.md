# Emergency response and casualties

Trace dispatch and approach before transfer, carry and treatment. Compare the casualty pose with the rescuer and the ground at each handoff.

The firefighter uses the paired carry pose while holding a casualty. The final position in native/rescue.inc accounts for the fallen pose offset in native/crowd.inc so the body lies across the space checked for obstacles. Check the carry in the shops scene with `node tools/engine.mjs check "scene --scene-shots --scene-for=140"`.

Watch a carry past a bench and the final set-down. Medics leave the dead dead. Police ignore the player. Fire crew ladders need a separate request.

planesDown() calls in any plane that has come to rest wrecked, or damaged after flying, from the place it stopped. Calling at the moment of impact sent crews to the wrong place. Such a call may use a road up to 650 m away, and crews walk the rest. Rescue cutting still needs a wreck.

- Start: native/emergency.inc:step native/rescue.inc:tendRescue native/roadblocks.inc native/tape.inc native/wounds.inc native/stains.inc native/news.inc
- Match: emergency* wound* news* scene_checks fire06 street_fire_checks
- Find: emergency fire firefighter rescue medic police casualties wounds
- Related: people vehicles aircraft
- Engine: rescue wounds news
- Also: scene
- Tests: people
