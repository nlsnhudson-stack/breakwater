# Building collapse and rubble

Sections carry walls, floors and contents together until impact. Inspect bearing loss before fracture, then follow fragments into the heap and tyre support. Edit building geometry in Studio.

Retaining every landed fragment slowed major collapses. Keep bulk piles for major failures and physical pieces for small hits. Preserve the 55 ms tower cap. Compare wall and floor timing overhead and drive the low edge.

- Start: native/sections.inc:majorCollapse native/sections.inc:shatter native/heap.inc:slump native/heap_pieces.inc native/street_bearings.inc native/street_rubble.inc native/supports.inc towers.mjs
- Match: fracture* destruction* structure* street_chip* street_break* street_recut* tower carve detached* hanging heap* blast_checks layers06 street_masonry
- Find: tower towers collapse debris rubble buildings
- Related: physics vehicles performance
- Engine: blast rest speed
- Tests: towers tower-faces
