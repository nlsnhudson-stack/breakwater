# Destruction materials

Use the existing material ID in the low byte of each city box or ship panel.
The IDs match map.cjs and existing saves. New buildings and ships using these
IDs inherit the defaults in materials.inc. Keep IDs in their existing order.

| ID | Stock | Typical use |
|---|---|---|
| 0 | Concrete | Slabs and solid walls |
| 1 | Earth | Soil |
| 2 | Asphalt | Paving |
| 3 | Brick | Masonry courses |
| 4 | Steel | Hull plate, frames and metal panels |
| 5 | Glass | Glazing |
| 6 | Wood | Timber or floating wooden furniture |
| 7 | Prop | Miscellaneous contents |
| 8 | Foliage | Plants |

## Authoring

- Model thickness in metres. Model a window and its frame as separate parts.
- Use city role flags for posts, interiors, street furniture and vegetation.
  layers06.inc scales bite and resistance for these roles. A reinforced post
  can resist more than a facing made of the same stock.
- Give load-bearing parts physical contact with their supports. A decorative
  seam is not a joint. Keep collision shapes close to the visible surfaces.
- Ship render flags are not city role flags. Pass the low byte to the common
  profile and define pressure boundaries and bulkheads in the ship geometry.
- Vehicle panel mounting, aircraft spar geometry, buoyant volumes and fuel
  reserves belong to their assemblies. Do not encode them as new materials.

## Tuning

Density scales the mass of breakable geometry relative to concrete. It is
not a real density in tonnes per cubic metre. Buoyant debris uses its own
flag. A zero crush speed disables secondary impact fragmentation. Drag is
the fraction of horizontal velocity retained on a supported tick. Ignition
scales heat uptake from a flame or flash. A cold impact supplies no heat.

Aircraft use effective contact mass and closing speed. Strike computes
momentum and kinetic energy. Perforation estimates the work needed to open
a layer. The building and ship handlers also account for material removed.
These coefficients and the limits on cut size are gameplay tuning values.
