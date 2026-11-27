// ghmetallica - the launcher's Mods (src/mods.cpp, docs/mods.md): changes of the game's own script data made when the
// game starts, and the hooks of the whammy's sound and the instrument's volume on a miss.

#pragma once

namespace ghmetallica::mods {

// Reads the mods' cvars and queues their changes of script data (src/script_globals.cpp), once: from the script
// interpreter's hooks' first run (src/debug_menu.cpp), before any script reads a global.
void Configure();

}  // namespace ghmetallica::mods
