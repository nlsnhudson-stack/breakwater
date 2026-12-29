# Work in progress

## F033 and F037, Codex, 29 December 2026

The standard tower now reaches a three-run median of 81.2 FPS with a 55 FPS low. The earlier release hold for the experimental rubble rules is superseded. The aircraft and shadow optimisations are retained. In native/sections.inc, heap.inc, heap_pieces.inc, street_bearings.inc and physics_contact.inc only major structural collapses use the older bulk pile rules. Small damage stays physical. F042 through F045 produced zero heap volume.

At 3840 × 2054 F033 still runs at 17.3 FPS and F037 at 18.4 FPS. Both saves already produced different damage hashes on the previous build. Simulation alone costs about 40 ms per frame. Next profile the full aircraft sweep and detached parts together in native/flight_contact.inc and flight_fragments.inc. Keep the exit impulses and check the real frame rate after each change.

Reproduce the tower with node tools/engine.mjs check "speed --fixed-tower --long=32 --drive-bank --overhead" in studio. The driver rose 7.25 m with a maximum step of 0.13 m. The centre went up to 0.64 m below the sampled surface, so check tyre support on steep sections. The walking route stopped at surrounding obstacles. The approach in native/speed_checks.inc is diagnostic. The fixed camera may be occluded by neighbouring buildings. Local comparisons use node tools/tower-compare.mjs tower-live tower-hybrid and tower-base tower-hybrid.
