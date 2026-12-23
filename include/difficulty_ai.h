#ifndef GUARD_DIFFICULTY_AI_H
#define GUARD_DIFFICULTY_AI_H

#include "constants/battle_ai.h"

u64 TranslateDifficultyTrainerFlags(u64 storedFlags);
u64 GetDifficultyEncounterAiFlags(void);
bool32 DifficultyWildBattleHasAi(void);

#endif // GUARD_DIFFICULTY_AI_H
