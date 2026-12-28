#ifndef GUARD_ENEMY_ROSTERS_H
#define GUARD_ENEMY_ROSTERS_H

// - VVVV - Enemy Rosters
#include "global.h"
#include "pokemon.h"
#include "constants/enemy_rosters.h"

// - VVVV - Enemy Rosters
// Replaces species on non-boss trainer parties when the save mode is not Classic.
// Levels, IVs/EVs, items, and the rest of the TrainerMon sheet stay as written.
// Menu wiring comes later; call sites only need gSaveBlock2Ptr->enemyRosters.
void TryApplyEnemyRosters(struct Pokemon *party, u16 trainerId, u8 partySize);

#endif // GUARD_ENEMY_ROSTERS_H
