# Contact, simulation and sleep

Persistent references use row offsets. The owner can grow arrays between barriers. Jobs read an immutable index and write their own rows. Inspect contact order before changing parallel work.

Check sleeping and waking against a second impact. Compare repeated runs and inspect real movement for sliding, floating or missed contacts.

- Start: native/physics_contact.inc:tick native/physics.inc:impact native/physics_contact.inc:solve native/physics_contact.inc:digest native/sleep06.inc
- Match: physics* contact* grid06 dense06 solid* edge_resolve loose* rest_checks clip_checks impact05 batch06 upright
- Find: collision collisions contact rigid
- Related: destruction aircraft vehicles
- Engine: rest loose clip
- Tests: -
