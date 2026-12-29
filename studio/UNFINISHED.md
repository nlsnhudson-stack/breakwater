# Work in progress

## F033 and F037, Codex, 29 December 2026

The playable game remains at a0ad261. Do not package this performance trial yet. The standard tower median moved from 65.5 to 68.3 FPS with a 43 FPS low. The goal is at least 80 and 52. F033 and F037 reached 16.3 and 18.1 FPS at 3840 × 2054. Their old damage hashes already differed on the baseline.

- native/flight.inc, flight_contact.inc, flight_fragments.inc and sleep06.inc track support changes and reuse candidates. Renderer shadow repairs are in native/renderer.inc. The static comparison matched all five frames. Moving cameras still invalidate the shadow projection.
- native/sections.inc, street_bearings.inc, heap_pieces.inc and physics_contact.inc keep the stricter material experiment test-only with --exposed-trial. It made almost no bed under the tower and failed the speed target. The ordinary game retains the prior landing rules. No crossing of a large bank was proved.
- native/speed_checks.inc and fault_checks.inc add measurements. In studio run node tools/engine.mjs check "speed --fixed-tower --long=32 --drive-bank --overhead". The approach is diagnostic and may hit unrelated obstacles. Compare fresh three-run groups with node tools/tower-compare.mjs tower-live tower-safe, replacing labels as needed. Local evidence is in native/work/Tower-release-check.md.
- Next, test a continuous support surface formed beneath settled structural pieces. Keep exposed faces, wake locally on edits and verify a clear approach by car and on foot. Batch the read-only aircraft collision searches, then recheck modified areas in contact order. Recheck full-frame speed before release.
