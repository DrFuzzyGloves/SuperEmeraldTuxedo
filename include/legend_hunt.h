#ifndef GUARD_LEGEND_HUNT_H
#define GUARD_LEGEND_HUNT_H

// - TTTT - Legend hunt
void LegendHunt_OnStep(void);
void LegendHunt_OnStoryReset(void);
void LegendHunt_OnBattleEnd(void);
bool8 LegendHunt_ClaimWildBattle(void);
bool8 LegendHunt_IsHuntBattle(void);
bool8 LegendHunt_BlocksBall(void);
bool8 LegendHunt_FoeShouldRunOff(u32 battler);

void Special_LegendHunt_HasActive(void);
void Special_LegendHunt_CurrentRegionReady(void);
void Special_LegendHunt_BufferActive(void);
void Special_LegendHunt_Abandon(void);
void Special_LegendHunt_RollOptions(void);
void Special_LegendHunt_BufferChoices(void);
void Special_LegendHunt_Begin(void);
void Special_LegendHunt_RegisterIan(void);
bool8 LegendHunt_CopyActiveArea(u8 *dest, u16 max);

#endif // GUARD_LEGEND_HUNT_H
