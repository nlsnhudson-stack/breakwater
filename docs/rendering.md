# Drawing, shadows and visibility

Each camera contributes to page residency. Near pages retain original rows for cut and repair. Check culling and shadow reuse separately from physics.

Check stationary edges, then turn and fly past a damaged building in both views. Preserve detail and avoid popping. Leave bounced light out of scope.

- Start: native/renderer.inc:frame native/renderer.inc:reusableShadow native/gpu_cull06.inc:accepted native/street_pages.inc:acquire native/visibility06.inc native/sight.inc native/daylight.inc
- Match: sight* light* lamp_shadow daylight* quality materials surface* studio_surface* first_draw far_blocks screen between* crease effects06 detail page_store patch_checks settle street_light typography
- Find: renderer graphics lighting shadows gpu shimmer
- Related: maps performance
- Engine: sight shimmer patches
- Also: between
- Tests: native-view
