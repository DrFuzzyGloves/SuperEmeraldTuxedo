#ifndef GUARD_NUZLOCKE_H
#define GUARD_NUZLOCKE_H

// - YYYY - Nuzlocke
#include "constants/nuzlocke.h"

struct Pokemon;
enum BattlerId;

void Nuzlocke_ResetBattleItemCount(void);
bool32 Nuzlocke_AllowBattleItem(void);
void Nuzlocke_NoteBattleItemUsed(void);
bool32 Nuzlocke_BlocksHeldItems(void);
bool32 Nuzlocke_BlocksGiveHeldItem(void);

void Nuzlocke_OnMapLoad(void);
void Nuzlocke_OnTrainerBattle(void);
void Nuzlocke_NoteWildEncounter(bool32 scripted);
void Nuzlocke_OnPlayerFaint(enum BattlerId battler);
void Nuzlocke_SyncFaintedBattlerHp(void); // while battle mons are still valid
void Nuzlocke_OnBattleEnd(bool32 playerDefeated);

bool32 Nuzlocke_BlockCurrentCatch(void);
void Nuzlocke_OnBallThrown(void);
const u8 *Nuzlocke_GetBallBlockText(void);
bool32 Nuzlocke_ShouldSendCatchToBox(struct Pokemon *mon);
void Nuzlocke_ApplyRandomNickname(struct Pokemon *mon);
bool32 Nuzlocke_NicknameIsForced(void);
bool32 Nuzlocke_NicknameIsRandom(void);

bool32 Nuzlocke_GiftBlocked(void);
void Nuzlocke_PrepareGiftMon(struct Pokemon *mon);
void Nuzlocke_OnGiftGiven(void);
bool32 Nuzlocke_TradesBlocked(void);
void Nuzlocke_DeclineTrade(void);
bool32 Nuzlocke_MonIsLocked(struct Pokemon *mon);
bool32 Nuzlocke_BoxMonIsLocked(const struct BoxPokemon *boxMon);

u8 Nuzlocke_BeginWhiteout(void);
u8 Nuzlocke_WhiteoutAction(void);
const u8 *Nuzlocke_WhiteoutText(const u8 *fallback);
void Nuzlocke_SoftReset(void);
void Nuzlocke_ResetToSchoolDesk(void);

void IsNuzlockeNicknamingActive(void);
void IsNuzlockeCatchClauseActive(void);
void ApplyNuzlockeSchoolPreset(void);

extern const u8 gText_NuzlockeRunOverAsk[];
extern const u8 gText_NuzlockeNoBattleItem[];
extern const u8 gText_NuzlockeNoGiveHeldItem[];
extern const u8 EventScript_NuzlockeRunOverAsk[];

#endif // GUARD_NUZLOCKE_H
