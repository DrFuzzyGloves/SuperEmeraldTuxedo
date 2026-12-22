#ifndef GUARD_PLAYER_LEVEL_TMS_H
#define GUARD_PLAYER_LEVEL_TMS_H

#include "constants/items.h"
#include "constants/moves.h"

// Gen 9 SV TM01-TM100 teach list used while Player Level is ON.
// Super Emerald item IDs stop at TM100. Classic FOREACH_TM stays for
// story gifts / Player Level Classic.
#define PLAYER_LEVEL_TM_COUNT 100

bool32 IsPlayerLevelTmItem(enum Item item);
enum Move GetPlayerLevelTmMove(enum Item item);
u32 GetPlayerLevelTmNumber(enum Item item);
const u8 *BuildPlayerLevelTmDescription(enum Item item);
const u8 *BuildPlayerLevelTmDescriptionWrapped(enum Item item, u8 width, u8 lines);

#endif // GUARD_PLAYER_LEVEL_TMS_H
