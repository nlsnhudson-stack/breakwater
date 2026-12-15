# London map review

The native build at `96d04a1` uses 729 survey squares. Each square measures 400 m on each side. The sectors run from A1 in the north-west to C3 in the south-east. Within each sector, number the squares from 01 to 81 in rows of nine, starting in the north-west.

- [London-grid.csv](London-grid.csv) lists the revised bounds and counts for every square. Coordinates use half-open intervals in world metres. Road panels count pieces of material, so one street can contain many panels.
- [Approaches.csv](Approaches.csv) matches the 58 named approaches to survey squares. The numeric ID gives the suffix in the street-level captures.
- [Issues.csv](Issues.csv) retains the original observations and the actions taken. Each of the nine reviewers covered 81 squares using overhead views, geometry data and selected close-ups. The survey did not include a walk through every doorway or room.

Of the 78 observations, 64 have a corresponding repair, including all 17 high-priority entries. Six banks have a corrected grade but still need texture review. Eight items remain open, including the market paths in B3-76. A changed entry records the implementation and does not guarantee a perfect visual result at all angles.

## Reproduce

Run the following from the checkout root with the native assets and toolchain prepared. These checks use the isolated QA directory. A grid pass writes 729 captures.

```powershell
./tools/Test-Kingshaven.ps1 -Build -Options '--boroughs' -Label inventory
./tools/Test-Kingshaven.ps1 -Options '--london-roads --all-crossings' -Width 1600 -Height 900 -Label roads
./tools/Test-Kingshaven.ps1 -Options '--london-roads --grid-pass' -Width 640 -Height 360 -Label grid
node tools/london-grid.cjs native/obj/kingshavenQA/london-inventory.dat native/traces/roads.log native/obj/survey
node tools/bell-screens.cjs --haven
```

The landing checks search for a walkable route from each side using the player's footprint. The reported 174 landings cover 58 named approaches and 29 smaller crossings. They do not measure every pedestrian route in London.
