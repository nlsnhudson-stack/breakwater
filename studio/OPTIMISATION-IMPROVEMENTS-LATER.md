# Breakwater New Map optimisation improvements for later

These are candidates to measure, not measured FPS gains. See studio/native for the source. Keep ordinary play and heavy destruction separate in the results.

1. **Hidden interiors.** Test smaller room or floor groups behind intact walls. visibility06.inc (veil) skips nearby pages within 34 m. sight.inc (told) backs off for seven frames when less than 2% of a large batch is hidden. In the quick visibility test the reported integer averages rounded down to zero. Preserve windows, split views and new openings. Compare with --map --map-sight.
2. **Sun shadows.** In renderer.inc (sunPass), measure near and wide passes separately. Try reusing distant static casters and invalidating them on changed lighting, terrain or destruction. Keep moving shadows responsive.
3. **Geometry transfer.** Instrument page_store.inc (transfer) for copy calls and bytes per view. Compare indirect draws from resident static geometry. Opposite street views previously submitted about 315k and 875k rows. Those are pre-culling counts.
4. **Rubble.** batch06.inc and physics_contact.inc already cache bounds and sleep bodies. Compare grouping settled fragments for rendering with the current 256-part batches. Wake individual pieces on impacts. Check replay and support removal.
5. **Crowds.** Measure figures.inc (pack and solve) separately from AI. Try interpolated posing at full rate within 15 m, 30 Hz to 35 m, 15 Hz to 70 m and 8 Hz beyond. Update on hits immediately. Keep simulation and picking accurate.
6. **Graphics memory.** renderer.inc reserves both GPU culling outputs at startup. Try allocating the second on split-screen entry. At 2.2 million 40-byte rows this avoids reserving about 84 MiB in single-player. Check driver residency and split-screen transitions.
7. **Studio faces.** face_overrides.inc polls every 60 frames. Consider directory notifications if file checks show up in a trace. Keep atomic replacement and live restore.

Benchmark identical routes at 1080p, 1440p and 4K. Include driving, aerial views and repeated collapses. Compare CPU and GPU milliseconds, 99th percentile frame time, memory, missing pixels and responsiveness with each change separately.
