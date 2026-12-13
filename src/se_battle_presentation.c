#include "global.h"
#include "battle.h"
#include "battle_message.h"
#include "constants/battle.h"
#include "constants/rgb.h"
#include "international_string_util.h"
#include "palette.h"
#include "safari_zone.h"
#include "text.h"
#include "window.h"
#include "se_battle_presentation.h"

static const u32 sFieldTiles[] = INCGFX_U32("graphics/battle_environment/modern/field/tiles.png", ".4bpp.smol");
static const u32 sFieldMap[] = INCGFX_U32("graphics/battle_environment/modern/field/map.bin", ".smolTM");
static const u16 sFieldPalette[] = INCGFX_U16("graphics/battle_environment/modern/field/palette.pal", ".gbapal");

static const u32 sForestTiles[] = INCGFX_U32("graphics/battle_environment/modern/forest/tiles.png", ".4bpp.smol");
static const u32 sForestMap[] = INCGFX_U32("graphics/battle_environment/modern/forest/map.bin", ".smolTM");
static const u16 sForestPalette[] = INCGFX_U16("graphics/battle_environment/modern/forest/palette.pal", ".gbapal");

static const u32 sWaterTiles[] = INCGFX_U32("graphics/battle_environment/modern/water/tiles.png", ".4bpp.smol");
static const u32 sWaterMap[] = INCGFX_U32("graphics/battle_environment/modern/water/map.bin", ".smolTM");
static const u16 sWaterPalette[] = INCGFX_U16("graphics/battle_environment/modern/water/palette.pal", ".gbapal");

static const u32 sSandTiles[] = INCGFX_U32("graphics/battle_environment/modern/sand/tiles.png", ".4bpp.smol");
static const u32 sSandMap[] = INCGFX_U32("graphics/battle_environment/modern/sand/map.bin", ".smolTM");
static const u16 sSandPalette[] = INCGFX_U16("graphics/battle_environment/modern/sand/palette.pal", ".gbapal");

static const u32 sMountainTiles[] = INCGFX_U32("graphics/battle_environment/modern/mountain/tiles.png", ".4bpp.smol");
static const u32 sMountainMap[] = INCGFX_U32("graphics/battle_environment/modern/mountain/map.bin", ".smolTM");
static const u16 sMountainPalette[] = INCGFX_U16("graphics/battle_environment/modern/mountain/palette.pal", ".gbapal");

static const u32 sCaveTiles[] = INCGFX_U32("graphics/battle_environment/modern/cave/tiles.png", ".4bpp.smol");
static const u32 sCaveMap[] = INCGFX_U32("graphics/battle_environment/modern/cave/map.bin", ".smolTM");
static const u16 sCavePalette[] = INCGFX_U16("graphics/battle_environment/modern/cave/palette.pal", ".gbapal");

static const u32 sSnowTiles[] = INCGFX_U32("graphics/battle_environment/modern/snow/tiles.png", ".4bpp.smol");
static const u32 sSnowMap[] = INCGFX_U32("graphics/battle_environment/modern/snow/map.bin", ".smolTM");
static const u16 sSnowPalette[] = INCGFX_U16("graphics/battle_environment/modern/snow/palette.pal", ".gbapal");

static const u32 sIndoorTiles[] = INCGFX_U32("graphics/battle_environment/modern/indoor/tiles.png", ".4bpp.smol");
static const u32 sIndoorMap[] = INCGFX_U32("graphics/battle_environment/modern/indoor/map.bin", ".smolTM");
static const u16 sIndoorPalette[] = INCGFX_U16("graphics/battle_environment/modern/indoor/palette.pal", ".gbapal");

#define BACKDROP(name) { .background = {s##name##Tiles, s##name##Map}, .palette = s##name##Palette }

const struct SEBattleBackdrop *SE_GetBattleBackdrop(u16 environment)
{
    static const struct SEBattleBackdrop sField = BACKDROP(Field);
    static const struct SEBattleBackdrop sForest = BACKDROP(Forest);
    static const struct SEBattleBackdrop sWater = BACKDROP(Water);
    static const struct SEBattleBackdrop sSand = BACKDROP(Sand);
    static const struct SEBattleBackdrop sMountain = BACKDROP(Mountain);
    static const struct SEBattleBackdrop sCave = BACKDROP(Cave);
    static const struct SEBattleBackdrop sSnow = BACKDROP(Snow);
    static const struct SEBattleBackdrop sIndoor = BACKDROP(Indoor);

    switch (environment)
    {
    case BATTLE_ENVIRONMENT_GRASS:
    case BATTLE_ENVIRONMENT_PLAIN:
    case BATTLE_ENVIRONMENT_PUDDLE:
        return &sField;
    case BATTLE_ENVIRONMENT_LONG_GRASS:
    case BATTLE_ENVIRONMENT_MARSH:
    case BATTLE_ENVIRONMENT_SWAMP:
        return &sForest;
    case BATTLE_ENVIRONMENT_WATER:
    case BATTLE_ENVIRONMENT_POND:
        return &sWater;
    case BATTLE_ENVIRONMENT_SAND:
        return &sSand;
    case BATTLE_ENVIRONMENT_MOUNTAIN:
        return &sMountain;
    case BATTLE_ENVIRONMENT_CAVE:
        return &sCave;
    case BATTLE_ENVIRONMENT_SNOW:
    case BATTLE_ENVIRONMENT_ICE:
        return &sSnow;
    case BATTLE_ENVIRONMENT_BUILDING:
        return &sIndoor;
    default:
        return NULL;
    }
}

#define COMMAND_PALETTE 13
#define COMMAND_WIDTH 48
#define COMMAND_HEIGHT 16
#define COMMAND_SHEET_WIDTH (2 * COMMAND_WIDTH)
#define COMMAND_SHEET_HEIGHT (4 * COMMAND_HEIGHT)
#define MOVE_CARD_WIDTH 64
#define MOVE_CARD_HEIGHT 16

static const u8 sCommandButtons[] = INCGFX_U8("graphics/battle_interface/modern/commands.png", ".4bpp");
static const u16 sCommandPalette[] = INCGFX_U16("graphics/battle_interface/modern/commands.pal", ".gbapal");
static const u8 sMoveCard[] = INCGFX_U8("graphics/battle_interface/modern/move.png", ".4bpp");
static const u8 sMoveDetails[] = INCGFX_U8("graphics/battle_interface/modern/details.png", ".4bpp");

bool32 SE_UseBattleCommandButtons(void)
{
    return gBattleScripting.windowsType == B_WIN_TYPE_NORMAL
        && !HasAnyBattleFlags(BATTLE_TYPE_CATCH_TUTORIAL | BATTLE_TYPE_POKEDUDE);
}

void SE_LoadBattleMovePanelPalette(void)
{
    static const u16 sMoveFrameColors[] = {
        RGB(8, 7, 10), RGB(15, 14, 18), RGB(22, 21, 24),
        RGB(28, 27, 29), RGB(31, 31, 31), RGB(12, 11, 15),
    };
    if (SE_UseBattleCommandButtons())
        LoadPalette(sMoveFrameColors, BG_PLTT_ID(5) + 5, sizeof(sMoveFrameColors));
}

void SE_DrawBattleCommandButtons(u8 selected)
{
    static const u8 *const sLabels[][4] = {
        {COMPOUND_STRING("FIGHT"), COMPOUND_STRING("BAG"), COMPOUND_STRING("POKéMON"), COMPOUND_STRING("RUN")},
        {COMPOUND_STRING("BALL"), COMPOUND_STRING("POKéBLOCK"), COMPOUND_STRING("GO NEAR"), COMPOUND_STRING("RUN")},
        {COMPOUND_STRING("BALL"), COMPOUND_STRING("BAIT"), COMPOUND_STRING("ROCK"), COMPOUND_STRING("RUN")},
    };
    static const u8 sIdleColor[] = {0, 14, 13};
    static const u8 sSelectedColor[] = {0, 13, 14};

    u32 labels = 0;
    if (HasAnyBattleFlags(BATTLE_TYPE_SAFARI))
        labels = GetSafariActions() == SAFARI_ACTIONS_FRLG ? 2 : 1;

    LoadPalette(sCommandPalette, BG_PLTT_ID(COMMAND_PALETTE), PLTT_SIZE_4BPP);
    SetWindowAttribute(B_WIN_ACTION_MENU, WINDOW_PALETTE_NUM, COMMAND_PALETTE);
    for (u32 slot = 0; slot < ARRAY_COUNT(sLabels[0]); slot++)
    {
        u32 x = (slot & 1) * COMMAND_WIDTH;
        u32 y = (slot >> 1) * COMMAND_HEIGHT;
        u32 srcY = y + (slot == selected ? 2 * COMMAND_HEIGHT : 0);
        BlitBitmapRectToWindow(B_WIN_ACTION_MENU, sCommandButtons,
                              x, srcY, COMMAND_SHEET_WIDTH, COMMAND_SHEET_HEIGHT,
                              x, y, COMMAND_WIDTH, COMMAND_HEIGHT);
        s32 textX = x + GetStringCenterAlignXOffset(FONT_SMALL_NARROWER, sLabels[labels][slot], COMMAND_WIDTH);
        AddTextPrinterParameterized4(B_WIN_ACTION_MENU, FONT_SMALL_NARROWER, textX, y + 1,
                                    0, 0, slot == selected ? sSelectedColor : sIdleColor,
                                    TEXT_SKIP_DRAW, sLabels[labels][slot]);
    }
    PutWindowTilemap(B_WIN_ACTION_MENU);
    CopyWindowToVram(B_WIN_ACTION_MENU, COPYWIN_FULL);
}

bool32 SE_DrawBattleMovePanel(u8 windowId)
{
    bool32 isMoveName = windowId >= B_WIN_MOVE_NAME_1 && windowId <= B_WIN_MOVE_NAME_4;
    if (!isMoveName && windowId != B_WIN_PP && windowId != B_WIN_PP_REMAINING && windowId != B_WIN_MOVE_TYPE)
        return FALSE;
    if (!SE_UseBattleCommandButtons() || gBattleStruct == NULL || gBattleStruct->zmove.viewing)
        return FALSE;

    if (isMoveName)
    {
        BlitBitmapToWindow(windowId, sMoveCard, 0, 0, MOVE_CARD_WIDTH, MOVE_CARD_HEIGHT);
        return TRUE;
    }

    u32 x, y, width;
    switch (windowId)
    {
    case B_WIN_PP:
        x = 0;
        y = 0;
        width = 32;
        break;
    case B_WIN_PP_REMAINING:
        x = 32;
        y = 0;
        width = 32;
        break;
    case B_WIN_MOVE_TYPE:
        x = 0;
        y = 16;
        width = 64;
        break;
    default:
        return FALSE;
    }
    BlitBitmapRectToWindow(windowId, sMoveDetails, x, y, 64, 32, 0, 0, width, 16);
    return TRUE;
}
