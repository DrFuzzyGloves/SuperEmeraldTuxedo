#ifndef GUARD_RESET_SYSTEM_H
#define GUARD_RESET_SYSTEM_H

// - RRRR - R.E.S.E.T.
#include "pokemon.h"

// The last PC box is never shown. Its bytes hold the RESET+ item and money archive.
bool8 IsResetArchiveBoxMon(const struct BoxPokemon *mon);
void ResetArchive_Init(void);
void ResetArchive_Settle(void);
void ReleaseResetArchive(void);

void Special_SnapshotResetDifficulty(void);
void Special_RestoreResetDifficulty(void);
void Special_ResetPlusHasRoom(void);
void Special_ArchiveResetPlusInventory(void);
void Special_GetPlayerGender(void);
void Special_HasRegionTicket(void);

#endif // GUARD_RESET_SYSTEM_H
