#ifndef GUARD_LEVEL_SCALE_H
#define GUARD_LEVEL_SCALE_H

#include "global.h"
#include "pokemon.h"

//================================================================//
// - HHHH - Level Scaling
//================================================================//
enum LevelScaleKind
{
    LEVEL_SCALE_WILD,
    LEVEL_SCALE_TRAINER,
    LEVEL_SCALE_BOSS,
    LEVEL_SCALE_ELITE,
    LEVEL_SCALE_STATIC,
};

// - HHHH1 - Scale base options
enum EnemyLvlScale
{
    ENEMY_LVL_PARTY_AVG,
    ENEMY_LVL_WEIGHTED,
    ENEMY_LVL_BADGES,
    ENEMY_LVL_HIGHEST,
    ENEMY_LVL_SCALE_COUNT,
};

void EnsureEnemyLvlScale(void);
u8 GetCurrentRegionBadgeCount(void);
bool8 IsKantoJohtoObedienceArea(void);
u8 GetObedienceBadgeCount(void);
u8 GetObedienceLevel(void);
u8 GetBadgeLevelBase(void);
u8 GetBadgeXpCapBase(void);

void BeginEncounterLevelRolls(u16 trainerId, bool8 bossFight);
u8 ScaleEncounterLevel(enum LevelScaleKind kind, bool8 isAce);
void ApplyScaledLevelToMon(struct Pokemon *mon, u8 level, bool8 refreshDefaultMoves);

void ApplyScaledTrainerParty(struct Pokemon *party, u16 trainerId);
void ApplyScaledBossPool(struct Pokemon *pool, u8 poolSize, const bool8 *isAce, u16 trainerId, u8 leaderId);
void ApplyScaledStaticLegendaryParty(void);
bool8 StaticEncounterUsesStaticBand(u16 species);

#endif // GUARD_LEVEL_SCALE_H
