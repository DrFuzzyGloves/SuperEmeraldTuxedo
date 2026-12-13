#ifndef GUARD_UNBOUND_START_MENU_H
#define GUARD_UNBOUND_START_MENU_H

enum StartMenuAction
{
    MENU_ACTION_POKEDEX,
    MENU_ACTION_POKEMON,
    MENU_ACTION_BAG,
    MENU_ACTION_POKENAV,
    MENU_ACTION_PLAYER,
    MENU_ACTION_SAVE,
    MENU_ACTION_OPTION,
    MENU_ACTION_EXIT,
    MENU_ACTION_RETIRE_SAFARI,
    MENU_ACTION_PLAYER_LINK,
    MENU_ACTION_REST_FRONTIER,
    MENU_ACTION_RETIRE_FRONTIER,
    MENU_ACTION_PYRAMID_BAG,
    MENU_ACTION_DEBUG,
    MENU_ACTION_DEXNAV,
    MENU_ACTION_COUNT,
    MENU_ACTION_NONE = 0xff,
};

bool32 Usm_Open(const u8 *actions, u8 count);
bool32 Usm_OpenQuick(bool32 canFly);
bool32 Usm_IsOpen(void);
enum StartMenuAction Usm_HandleInput(void);
u8 Usm_HandleQuickInput(void);
void Usm_Close(void);

#endif
