# Breakwater · Kingshaven and London

Open `C:\Users\Camp\Documents\Codex\2026-12-14\you-are-the-manager-for-breakwater\native\run\Breakwater-London.exe`, or use the existing **Breakwater - Bell Street** shortcut. The game, lighting and maps use one native executable. The changes are on `muse/engine-upgrades`.

- Choose **Approach**, **Runway**, **City flyby**, **Landing**, **On foot** or **Drive**. Pick **Play Kingshaven** or **Play London** to start immediately. **Q / E** cycle through eight aircraft. **Enter** or controller **A / Cross** activates the focused button. Bell Street and Skipton remain selectable.
- Open **Travel and tests** from the title or **M** during solo play for extra stops. **Kingshaven destinations** offers 15 places including the docks, beach, villages, station and airport. **London destinations** includes the Regent Cinema, nine Thames helms and the shop directory. Choose **Spawn and test → Boats** for the Kingshaven helms.
- **V** boards or leaves a vehicle. **C** toggles the helm view. On the three large vessels **G** cycles the six onboard destinations. **Z** opens Sandbox. **Esc → Settings → Sunset** selects dusk. **Ctrl+F5** saves the current map and **F9** loads it.
- [London and Kingshaven review](screenshots/Kingshaven/review.html) · [Whole map](screenshots/Kingshaven/layout.png) · [Central land use](screenshots/Kingshaven/centre.png) · [Catalogue](screenshots/Kingshaven/index.html) · [Performance report](screenshots/Kingshaven/report.html) · [Manifest](catalogue.json)

## Shared starts

[Main menu](screenshots/Kingshaven/home-kingshaven.png) · [Approach](screenshots/Kingshaven/direct-approach.png) · [Runway](screenshots/Kingshaven/direct-takeoff.png) · [City flyby](screenshots/Kingshaven/direct-flyby.png) · [Landing](screenshots/Kingshaven/direct-landing.png) · [On foot](screenshots/Kingshaven/direct-foot.png) · [Drive](screenshots/Kingshaven/direct-drive.png) · [Travel](screenshots/Kingshaven/travel.png)

Kingshaven's assisted landing follows the runway centreline. Aircraft left on the strip can still be hit. Holding the controller's confirm button through launch keeps landing assist engaged. Release it and press again to brake manually.

The shortcut build passed all 12 city and start combinations, all eight Kingshaven takeoffs and all eight assisted landings on a clear strip. The occupied-strip test also recorded a collision. The executable SHA-256 is `CABF149E4AF6CF5CA8704257007A89B719CC463D8E28441CA3CBCDE73B74DBCF`.

Run `tools/Test-Kingshaven.ps1 -Build -Options '--haven-starts' -Label unified-starts` for the direct launch and runway checks. Run `tools/Test-Kingshaven.ps1 -Options '--haven-menu' -Label unified-menu` for the optional destinations.

## Earlier map release and performance

The 55 standard trials used a private desktop and an isolated save directory. The SHA-256 of the tested executable is `41659FCC0F6DD48A00A7A35524708C870273B4002AD0FD0476B49B6841BBFE1D`. Full performance runs were at 3840 × 2160 on a Radeon RX 9070 XT with high particles. Each Kingshaven stage ran for six seconds and each London stage for four. CPU submission and GPU work overlap.

| Map | Scene | FPS | CPU ms | GPU ms | Peak MiB | Peak moving |
|---|---|---:|---:|---:|---:|---:|
| Kingshaven | day | 141.41 | 6.985 | 6.018 | 2768.59 | 0 |
| Kingshaven | dusk | 121.47 | 7.614 | 7.592 | 2788.42 | 0 |
| Kingshaven | split | 102.94 | 9.652 | 6.498 | 2828.71 | 0 |
| Kingshaven | collapse | 135.86 | 7.269 | 5.535 | 2853.03 | 13140 |
| London | day | 273.74 | 3.612 | 2.595 | 2653.19 | 0 |
| London | dusk | 269.23 | 3.672 | 2.718 | 2657.50 | 0 |
| London | split | 201.18 | 4.920 | 2.695 | 2658.26 | 0 |
| London | collapse | 140.59 | 7.066 | 2.991 | 2721.75 | 16933 |

The slowest of the 27 separate Kingshaven district views was the retail interior at 85.64 FPS. These three-second samples do not guarantee frame pacing throughout an entire game. The review shows the long frames separately. In the matched comparison London without the new detail measured 289.33 / 284.98 / 207.15 / 145.46 FPS in table order. Adding the detail cost 144.38 MiB at peak in the tower collapse.

## Work and rollback points

| Area | Verified result | Commits |
|---|---|---|
| Kingshaven | 16,247 plots with 10,776 distinct residential elevations, 1,032 scaffolding or repair treatments and 22,576,413 geometry rows. Six parishes and the Strand gained 358 plots. The measured road surface connects 21 of 21 main anchors. Eight drives across four routes and 358 new approaches passed. Some public squares and outer land remain open. | `a19eb78` `19919fc` |
| Starting points | 15 Kingshaven choices, 107 original directory entries and nine boat entries. London offers a Regent start and all nine helms. | `496f6e5` `ca11e18` `a078638` |
| London | Kept the original 9,746,139 rows and street and landmark positions. Added detail to 5,733 buildings, 595 plots including 537 homes, 44 shops and a 171-seat cinema. Garden, door, route and parking checks removed 184 proposals from the first 779. 3,455 courtyard installations and 1,393 path or park features passed placement checks. The three new quays have two service approaches to existing roads. | `a078638` `baf471e` |
| Water | 36 Kingshaven craft and 69 London craft. Nine helm, damage and flooding trials passed. Liner, freighter and trawler have 18 walkable stops. The liner and cargo ship split in 11.43 and 11.22 seconds in separate break-up trials. River helm, liner and damaged liner measured 104.84, 155.41 and 151.54 FPS. London Thames and liner measured 166.49 and 278.07 FPS. | `5cb7817` `f24c6f1` `fe039de` `5cf0009` `ce38095` `e675273` `ca11e18` |
| Ship contact and persistence | Surviving panel tests, list and trim, intact fast crossings, replay reset across maps and protection of London wrecks during inland resets. The recorded glancing contact registers 0.211 m combined separation. | `54a2478` `a1b7e93` `6f6af5e` `a7f8f99` `f1cc412` |
| Vehicles and audio | Preserved existing designs. 141 contact and sound checks improved from 57 failures to zero. In 229 slots, 34,609 clearance probes, 55,404 solid probes and 57,562 replay comparisons passed. Six impact material families and revised marine, weather, collapse, aircraft and drivetrain layers. Eight stereo samples, zero full-scale samples. Subjective sound quality remains open. | `e550c38` `c4519c9` |
| Aircraft | Retained bank flex and damage effects. Removed stale contact at detached tails. Cabin and flight checks passed. The existing Santa encounter passed its response, pursuit and wing-loss checks. | `9212d15` |
| Renderer | Kept Bell Street’s lighting, palette, surface shading, ambient occlusion, fire and save systems. Reduced distant wave noise and shadow work, distributed local lights and checked 250 visibility cases. [Measured switch comparisons](screenshots/Kingshaven/report.html#comparisons). | `2bcb79c` |
| Pause and equipment | Revised settings and pause controls, 59 recovery checks, Tide Bell and Prism as two outdoor arcade tools. Held props point at each player’s own reticle. | `2336233` `3774709` |
| Manifest | 40/40 building types, 15/15 landmarks, 28/28 vehicles and 39/39 street objects. The supplementary register covers the Regent, nine vessels and three Thames quays. | `5a2eda9` |

## What was measured

The cache comparison measured 121.58 → 136.54 FPS in heavy collapse, 8.156 → 7.232 ms CPU, 5.716 → 5.436 ms GPU and 2802.49 → 2806.93 MiB peak working set. Both runs ended with 21,927 settled bodies and digest `c5e230e8`. The release dust and extra shear cue measured 131.25 → 131.27 FPS. 9/11 upper posts remained, including all five on the far side, and 585 fragments settled. The neighbouring shop had no changed rows. [Before](screenshots/Kingshaven/before/partial-during.png) · [After](screenshots/Kingshaven/partial-during.png) · [Audio](screenshots/Kingshaven/corner.wav).

The main renderer measured 141.50 FPS on the comparison walk. Direct submission measured 140.92, unmerged 142.95, uncached streaming 134.30 and forced uploads 148.78. Keep these short tests separate from the six-second walk. Lower submitted volume does not guarantee higher FPS on a specific GPU.

The catalogue uses one representative of each requested variant. The building test captures an interior or on-site view and checks 87 ticks of destruction. The 18-frame intact probes at 720p are distinct from the 4K stages. The slowest representative for each group was Skyscraper (139.05 FPS), Buttermarket Hall (125.61 FPS), Ice cream van (131 FPS), Statues (160.87 FPS).

## Remaining scope

- The review samples the main districts and all requested catalogue types. It cannot certify that every street or interior matches Bell Street. The original landmark, tall glass and specialist building families stayed bespoke. Three garden fences abut exterior trim and 51 touch scenery, mostly hedges. No new threshold blockages appeared at 6,424 original doors or 537 new homes.
- Water uses hull compartments and simplified flooding. Scheduled distant vessels advance along their lanes. Released and damaged vessels retain their state. Broken halves still use the authored outlines for static scenery. Damaged or sharply turning hulls use discrete ship contact checks. There is no claim of full fluid dynamics or exhaustive collision coverage.
- Each map keeps its own saves. The 55 standard checks passed. A separate cross-build test was partial. The revised London loaded a 154-tick tower collapse saved by `9db0668` and reconstructed it with the new geometry. Its physics digest changed from `e5fa8259` to `de23c25c`, so the old recording failed the exact match check. With the new buildings disabled the original digest matched. A new London save reopened in a fresh process with `de23c25c` on both sides. [Old save test](native/traces/legacy-london-read.log) · [Original geometry control](native/traces/legacy-london-control.log) · [Current save test](native/traces/current-london-read.log). Earlier Kingshaven geometry has a different map identity and may fail compatibility checks. No personal saves were available or modified.
- The optional expansion remains deferred. The final equipment stage adds two fictional arcade items. The existing models for Pulse and Comet were retained. The live projection check covers both views. The headless `--showcase` flag now captures the equipment and menus, superseding the older tour.

## Repeat the checks

Run `tools/Verify-Kingshaven.ps1 -Part All` from PowerShell. It copies the installed binary to an isolated test directory, verifies each trace against its SHA-256, regenerates the gallery and writes the reports. The tools also support `-Part Waterfront`, `Scenes`, `Benchmarks`, `Regression` and `Report`. A compiled candidate can be exercised with `-Candidate` before installation. `tools/New-KingshavenPlan.ps1`, `tools/Test-KingshavenRoads.ps1` and `tools/Test-RubbleSweep.ps1` run separate map and collision checks.
