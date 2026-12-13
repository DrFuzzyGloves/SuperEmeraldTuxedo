#ifndef GUARD_SE_BATTLE_PRESENTATION_H
#define GUARD_SE_BATTLE_PRESENTATION_H

#include "battle_bg.h"

struct SEBattleBackdrop
{
    struct BattleBackground background;
    const u16 *palette;
};

const struct SEBattleBackdrop *SE_GetBattleBackdrop(u16 environment);
bool32 SE_UseBattleCommandButtons(void);
void SE_LoadBattleMovePanelPalette(void);
void SE_DrawBattleCommandButtons(u8 selected);
bool32 SE_DrawBattleMovePanel(u8 windowId);

#endif
