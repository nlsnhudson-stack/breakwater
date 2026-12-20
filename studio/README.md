# Breakwater Studio 0.5

The existing Studio launcher opens the 0.5 build. The playable game retains its original assets and rendering. No publishing or deployment step runs.

## What to try first

1. Choose **Saved → Garden bench**. Open **Shape** and use the arrows in Components to select a part, or select a block in the viewport. **Instance** selects its parametric assembly. Choose **Voxel AO** from the lighting menu to preview contact shading.
2. Choose **Test → Check and optimise** to review size, duplicates and support. **Sweep a player path** takes local metre coordinates for foot positions. It checks straight swept boxes along the segments, excluding step climbing and dynamic obstacles.
3. Choose **Test → Run native inspection** to capture the edition in the private engine and test the applicable scenario. The UI stays responsive during the run. Inspect the saved inspection.json and images in review. **Benchmark at 4K** runs 13 stages, including daylight, nightfall, split screen and collapse. A full benchmark takes over a minute.
4. Choose **Saved → Bell Street 05** for the assembled street with this bench, the detailed telephone kiosk and the extra street lamp. Its original 0.3 counterpart is still saved. A building or prop can be extracted for close work.
5. **New → Shape** builds sash windows, panel doors, wheels, arches, a closed body, a stepped hull, columns or a bench. Set X/Y/Z dimensions, centre and resolution. Section counts govern rounded and curved shapes. For a station curve supply increasing [position, width] pairs, each from zero to one, starting at position 0 and ending at 1. Widths must be positive. These shapes create static geometry. They do not establish a driving or sailing rig.
6. In an instance, choose **Rebuild** to regenerate all its parts. This removes subsequent hand edits to that instance. Save first if needed. Undo restores the previous version. Size and centre follow whole-instance scaling and translation. Reapply other transforms and finishes after regenerating.
7. **Bevel selection** rounds plain custom blocks with small stepped sections. The radius must be below half the block's smallest dimension. **Voxel ellipsoid** fills a brush at the current snap spacing. Large brushes have a 50,000-cell guard. **Erase** removes individual blocks.
8. Finish presets set native material and deterministic colour variation. Fine shading such as grain, surface wear and the experimental voxel ambient occlusion shader is specific to the editor. Contact shading uses a 112³ occupancy grid, excludes glass, and rebuilds on edits, visibility and section changes. It is most accurate at object scale. Aircraft mesh nodes use their own shader.
9. Under **Inspect**, load a front, side or plan reference and choose **Scale by two points**. Click two ends of a known dimension on the reference, enter the length in metres and apply the resulting orthographic scale. Overlay offsets are manual. Recalibrate after changing zoom, overlay scale or view size. Angled photographs require judgement.
10. **Group** and **Ungroup** work on component paths and preserve physical owners. Expand the arrows to select a nested assembly. Moving, resizing or quarter-turning a group changes all selected pieces. This is a modelling hierarchy. Native controller joints and simulation attachment data still come from the donor model.

## Quality checks and automation

Run the following in the Studio directory with Node 24. Tests and exports stay inside Studio.

```powershell
node studio.mjs edit bell:63164 tests/garden.json "Garden bench"
node studio.mjs compile "Garden bench"
node studio.mjs scene tests/street05.json
node inspect.mjs "projects/Garden bench.bwproject" tests/garden-review.json
node inspect.mjs "projects/Bell Street 05.bwproject" tests/street05-review.json
npm.cmd test
npm.cmd run smoke
node tests/captures.cjs
```

The Garden bench recipe demonstrates component generation, materials, bevels and grouped fittings. The inspector supports a block budget, routes, native steps, explicitly matched camera poses, stage targets, and a same-size PNG reference. A changed pixel has a mean absolute channel difference above 16. maxChange is a percentage. This is a change detector, not an aesthetic judgement. Use the reference field for an aligned capture. Use overlay calibration for unrelated photographs.

The static score is the percentage of applicable discrete checks passed. It does not predict artistic quality. Review means inspect the warnings. Blocked means a budget, access, requested test, or comparison failed. Untested items do not gain credit. In a street scene the inspector compares newly flagged block IDs to the original owners. Physical support warnings use box adjacency and a kerb allowance. They do not model every support rule. Test structural changes with the native engine. The all-map input check in the earlier report still has a known out-of-street issue. The standard inspection scopes the furniture sweep to Bell Street.

Automatic repair removes exact duplicate additions, retaining native rows. Optimisation coalesces compatible contiguous authored boxes along X, Y and Z. Review the estimated reduction before applying. Merging changes the granularity of damage. The CLI operations are repair and optimise with a where filter. Both editor operations support undo. Do not use optimisation to remove thin details or disconnected components blindly.

See [the 0.5 test report](review/studio05.html) for captured results. The earlier guide follows.


# Breakwater Studio 0.3

Launch **Breakwater Studio.lnk** in this folder or **App/Breakwater Studio.exe**. Keep the folder together. This is an offline Windows development build. Its engine, map data, logs, saves, screenshots and projects are independent of the playable game. There is no deployment action.

## Explore the assembled street

Choose **Saved → Bell Street workshop** for all 185 source owners plus a new lamp, the revised bench and the detailed telephone. The editor shows 64,056 editable blocks. The native preview also loads the preserved ground, pavement, actors, street airfield and other runtime details.

Click to select an entire owner, use Shift-click to pick an individual block, or choose a group in Components. Press F to focus. **Extract whole asset** opens a single object for detailed work. Save large scenes under a separate name to retain the source. **Saved → Compose Bell Street scene** overlays one revision per owner on the original street and allocates new groups for additional static assets. Only combine individually saved street or static projects. The compiler leaves vehicles, ships and aircraft in their own runtime banks.

Generate the sample through the CLI with `node studio.mjs scene tests/street.json`. For a subset set context to false. Use `node studio.mjs extract "Bell Street workshop" 63148` to save a single owner.

## Quick tour

1. Choose **Saved → Bell Street kiosk**. This is the edited 370-piece kiosk. **Street → Telephone box** always opens the 202-piece original.
2. Choose a component such as **Payphone / keys** and press F. Shift-click to add or remove blocks. Select **Move** or press G to drag axis handles. The movement rounds to the selected snap interval on release. Arrow keys move in X and Y. Hold Shift with Up or Down for Z.
3. **Inspect** changes dimensions, position, group name and colour. **Build** creates shapes, cuts openings and inserts saved parts. Check the centre, dimensions and count before applying. The mirror plane passes through Centre on the chosen axis. The hollow shell uses Snap for thickness. **Build** below the viewport places individual cubes on clicked surfaces.
4. Left drag orbits, right drag pans and the wheel zooms. Choose an elevation for parallel projection. Walk uses W A S D and Q E for vertical movement. It is a free inspection camera. Use the native engine to check player collision. Section clips the view horizontally. Hidden pieces are still exported.
5. Use **Save** or Ctrl+S. A different project name creates a separate project. Each additional save archives the previous version under projects/history. Clear the selection for **Saved revisions**. Ctrl+Z and Ctrl+Y undo and redo. Ctrl+D copies with an X offset. Escape clears selection and visibility filters.
6. **Test → Analyse asset** estimates physical contacts, overlaps and detached islands. It uses axis-aligned bounds and a 15 mm tolerance. Embedded parts can overlap intentionally. Aircraft node bounds and ship design coordinates are unsuitable for interpreting these as structural pass/fail results.
7. **Native preview** generates day and sunset images. Under **Test**, choose **Use viewport perspective** for a close-up of a street asset, or **Compare with original** for a draggable before/after split. Vehicle, ship and aircraft previews use native preset cameras. An orthographic view converts to perspective for street rendering.
8. **Impact & debris** runs native damage. A street tool can miss or strike another object. Verify the owner and edit count in the log. **Play in private engine** starts the private application and holds the test slot until you exit. The main game can remain installed independently.
9. **Compile** writes to projects. For Bell Street this is a full replacement street pack for Studio's private engine. A vehicle or ship produces a model-specific data file. Aircraft generate a full private plane bank. No files are sent to another game directory.

## Codex control

All commands below run in the Studio directory using Node 24. The editor can be closed. No network service is needed. The Codex tab accepts the same operation arrays. Its special "selection" target refers to the current visual selection. See tests/phone.json for a reproducible detailed asset and camera test.

```powershell
node studio.mjs list
node studio.mjs show bell:63148
node studio.mjs show fleet:0
node studio.mjs show kit:2
node studio.mjs query "Bell Street kiosk" tests/keys.json
node studio.mjs edit bell:63164 tests/bench.json "Foundry bench"
node studio.mjs batch tests/phone.json
node studio.mjs compare bell:63148 "Bell Street kiosk"
node studio.mjs audit "Bell Street kiosk"
node studio.mjs review "Bell Street kiosk"
node studio.mjs test "Bell Street kiosk" hit
node studio.mjs test "Bell Street kiosk" "input --studio-local"
node studio.mjs test fleet:0 motors
node studio.mjs test fleet:10 hit
node studio.mjs compile "Foundry bench"
node studio.mjs verify
npm.cmd test
npm.cmd run smoke
```

An edit transaction clones the source, applies all operations and validates the result before publishing. Use metres, Y up, centre p and full dimensions s. Street coordinates stored in projects are relative to origin. Native cameras use Bell Street coordinates relative to [0,0,5376]. A ship's X is forward and Z is starboard. Native aircraft retain their original model coordinates. Material indices 0 through 8 follow native/materials.inc. Special original finish codes 21–24 are retained for displays.

- Target a group with `"where":{"part":"Seat"}`, explicit block ids with `"where":{"ids":["r123"]}`, or all with `"where":{}`. Filters include id, prefix, mat, floor, color, min and max. Bounds filter block centres. Use `"where":"last"` to target the previous output.
- Geometry commands include add, array, line, shell, cylinder, path, loft, insert, cut, divide, mirror, rotate, copy, scale, move, place, set and delete. Rotation is a Y quarter-turn. Loft samples [x, centreY, height, width] sections into stepped panels, path samples a polyline at a chosen step. Array and copy take n and by. An insert uses blocks and by. For cut supply p and s.
- Each batch entry specifies source, name, operations and optional tests. Each test supplies mode, optional width and camera with from, to and lens (tangent of half vertical field of view). Batch results are saved in review/batch.json. Run one native session at a time. Projects saved by the CLI reload through Saved.
- Native tests include view, hit, playcheck, input, rooms, motors, fire, stream, impacts, collapse, crush and bench. A private desktop runs captures and tests. The full input audit scans all maps. The local variant restricts its initial furniture sweep to the test street. Failed runs retain the process log. See review/index.html for evidence.

## Engineering scope

Source snapshot d0f31ec from breakwater-marine. Studio uses Electron and Three.js for the editable viewport and a private C++ OpenGL build for gameplay, damage, performance and reference captures. The interactive viewport approximates shading, some surface finishes, raked and tapered geometry. Verify final appearance in native preview. The snapshots contain original source artwork and data. Keep them private.

Bell Street has 185 editable owners including 34 buildings. The street surface is preserved as context. A single asset run edits one original owner or adds one new static assembly. A scene can override several owners and add new groups. Large unrelated props should be opened as separate projects. Imported vehicle zones and ship panel words are retained. New vehicle blocks default to the cabin. Animated assemblies require correct zones and the original wheel hubs. Steering, deck plans, flood compartments, navigation, AI and flight simulation remain engine-defined. Aircraft edits are restricted to existing nodes and do not move the flight probes, collision samples or joint pivots. Colour editing a mesh node replaces its original per-vertex colour variation.

The 15 kits are starter geometry. Train, landscape, worker and vehicle-shaped kits are static. The editor does not yet implement full world streaming and terrain painting, skeletal animation editing, a new renderer, automatic simulation rig creation, or a quality certification system. Native building checks cover known floor plans. Changing a floor or entrance can break those plans. Native geometry coordinates alone cannot regenerate semantic navigation.

## Rebuild

- The patched native source is included. From PowerShell 7 run `./native/quick-build.ps1 -Name StudioFleet` with the original Breakwater LLVM toolchain. The launcher expects StudioFleet.exe beside the copied data under native/run.
- Run `npm.cmd ci` with Electron's installation step enabled if dependencies are missing. Then use `./package-studio.ps1` to refresh the local application. Development mode uses `npm.cmd start`. The packaged executable uses the project files above its App folder.
- Use `node studio.mjs verify` after rebuilding or changing any import adapter. The untouched sources must stay byte-identical. Rebuild the aircraft node map only when required with `node index-planes.cjs` from inside native. The script checks the original plane bank before writing metadata.




