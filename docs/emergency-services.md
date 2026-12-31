# Emergency response and casualties

Trace dispatch and approach before transfer, carry and treatment. Compare the casualty pose with the rescuer and the ground at each handoff.

Watch a carry past a bench and the final set-down. Medics leave the dead dead. Police ignore the player. Fire crew ladders need a separate request.

- Start: native/emergency.inc:step native/rescue.inc:tendRescue native/roadblocks.inc native/tape.inc native/wounds.inc native/stains.inc native/news.inc
- Match: emergency* wound* news* scene_checks fire06 street_fire_checks
- Find: emergency fire firefighter rescue medic police casualties wounds
- Related: people vehicles aircraft
- Engine: rescue wounds news
- Also: scene
- Tests: people
