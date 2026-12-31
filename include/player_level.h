#ifndef GUARD_PLAYER_LEVEL_H
#define GUARD_PLAYER_LEVEL_H

#include "constants/tuning_values.h"

  //================================================================//
 // - UUUU - Player Level                                           //
//================================================================//
// - UUUU - Player Level
// - UUUU1 - Mode  UUUU2 - Level and XP  UUUU3 - XP awards  UUUU4 - Trainer card
// - UUUU5 - Catch boost  UUUU6 - Friend boost  UUUU7 - Shop catalog  UUUU8 - Shop prices

// - UUUU2 - Player level range lives in include/constants/tuning_values.h
// - UUUU3 - XP award amounts live in include/constants/tuning_values.h

u16 GetPlayerXpForCatch(enum Species species);
u16 AwardPlayerXp(u16 amount); // returns amount actually awarded (0 if Classic/none)
u16 GetLastAwardedPlayerXp(void);
bool8 DidPlayerLevelUpFromLastXp(void);
u8 GetPlayerLevel(void);
u8 GetEffectivePlayerLevel(void);
u16 GetPlayerXp(void);
void BankPlayerXpForReset(void);
void RestoreBankedPlayerXp(void);
u16 GetPlayerXpIntoLevel(void);
u16 GetPlayerXpToNextLevel(void);
u16 GetPlayerXpRemainingToNextLevel(void);
bool8 IsPlayerLevelSystemActive(void);
u8 GetPlayerCatchBoostRank(void);   // 0..10 → ~0%..10% catch overwrite
u8 GetPlayerFriendBoostRank(void);  // 0..10 flat friendship added to gains
bool8 TryPlayerCatchBoostOverwrite(void);
u8 GetPlayerIncomeBonusPct(void);   // 0..50, +5 per level from 6
u8 GetPlayerLuckBonus(void);        // 0..50, lowers wild tier thresholds
u8 GetPlayerTmTier(void);           // 0 until Lv 6, then 1..10
u8 GetPlayerEvolutionLevelReduction(void); // values in include/constants/tuning_values.h
u32 ApplyPlayerIncomeBonus(u32 money);
const u8 *GetPlayerUnlockTrainName(void);
const u8 *GetPlayerUnlockCatchPctName(void);
const u8 *GetPlayerUnlockFriendName(void);

#endif // GUARD_PLAYER_LEVEL_H
