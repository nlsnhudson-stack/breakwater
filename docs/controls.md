# Input, menus and saves

Follow sampled input through controller routing, menu focus and player actions. Check save verification before changing persisted state.

In flight, V or Triangle leaves the pilot seat and retakes control from the cockpit. F also leaves the seat. Holding Circle deliberately jumps out.

Test opening and closing menus during play, returning control, then saving and resuming. Keep controller access throughout.

- Start: native/game.inc:inputSample06 native/playPad06.inc:control06 native/menu.inc native/map_menu.inc native/save06.inc:verify native/player06.inc
- Match: pads* sony* door* map_menu* pad_map* walk_checks teleport* respawn* arcade systems06 tape05
- Find: controller pad menu input player save
- Related: maps people
- Engine: controller walk menu
- Tests: -
