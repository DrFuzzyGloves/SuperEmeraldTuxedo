#ifndef GUARD_SE_BATTLE_PRESENTATION_H
#define GUARD_SE_BATTLE_PRESENTATION_H

#include "battle_bg.h"

#define SE_BATTLE_TYPE_BADGE_SHADOW_COLOR 4

struct SEBattleBackdrop
{
    struct BattleBackground background;
    const u16 *palette;
};

const struct SEBattleBackdrop *SE_GetBattleBackdrop(u16 environment, u16 map);
bool32 SE_UseBattleCommandButtons(void);
void SE_LoadBattleMovePanelPalette(void);
void SE_DrawBattleCommandButtons(u8 selected);
bool32 SE_DrawBattleActionPrompt(void);
void SE_SetBattleMoveCard(u8 slot, enum Type type);
void SE_SetBattleMoveTypeBadge(enum Type type);
bool32 SE_HighlightBattleMoveCard(u8 selected);
bool32 SE_DrawBattleMovePanel(u8 windowId);

#endif
