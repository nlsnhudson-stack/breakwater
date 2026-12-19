// Round 4 system toggles (Settings > Engine). Default on.
// Fire06/NpcDensity06/Save06 declare their own enabled flags in their
// modules; Stream/Cars live here (included before visibility/coach).
#pragma once
namespace Stream06 { static bool enabled=true; static int detailedTiles,silhouetteTiles; }
namespace Cars06 { static bool enabled=true; }
