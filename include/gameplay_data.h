#ifndef GUARD_GAMEPLAY_DATA_H
#define GUARD_GAMEPLAY_DATA_H

#include "pokemon.h"
#include "constants/moves.h"

// - XXXX - Gameplay Data
u8 GetMaxAllowedGeneration(void);
u8 GetSpeciesGeneration(enum Species species);
u8 GetMoveGeneration(enum Move move);
bool32 IsSpeciesAllowedByGenCap(enum Species species);
bool32 IsMoveAllowedByGenCap(enum Move move);
bool32 IsGenCapActive(void);
void ClampModesForGenCap(void);

#endif // GUARD_GAMEPLAY_DATA_H
