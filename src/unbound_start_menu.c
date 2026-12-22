// Adapted from Miriam's Unbound Style Start Menu.
// The existing start menu owns the available actions and their callbacks.
#include "global.h"
#include "battle_pyramid.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "field_weather.h"
#include "gba/io_reg.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "malloc.h"
#include "map_name_popup.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "rtc.h"
#include "safari_zone.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "text.h"
#include "trig.h"
#include "unbound_start_menu.h"
#include "window.h"
#include "constants/battle_frontier.h"
#include "constants/battle_pyramid.h"
#include "constants/flags.h"
#include "constants/script_menu.h"
#include "constants/songs.h"
#include "constants/vars.h"

#define USM_ICON_COUNT 6
#define USM_ICON_Y 128
#define USM_ICON_WIDTH 32
#define USM_BANNER_TOP 11
#define USM_BANNER_HEIGHT 9
#define USM_BANNER_WIDTH 30
#define USM_BG_TILE_BASE 0x80
#define USM_BG_PALETTE 14
#define USM_NO_PALETTE 0xff
#define USM_PAL_TAG (0x1000 | BLEND_IMMUNE_FLAG)
#define USM_QUICK_ACTION(action) (MENU_ACTION_COUNT + (action))
#define USM_ACTION_COUNT USM_QUICK_ACTION(SE_QUICK_MENU_COUNT)

enum
{
    USM_LABEL,
    USM_CLOCK,
    USM_HINT,
    USM_INFO,
    USM_WINDOW_COUNT,
};

static const u32 sIconPokedex[] = INCBIN_U32("graphics/unbound_start_menu/sprites/pokedex.4bpp.smol");
static const u32 sIconParty[] = INCBIN_U32("graphics/unbound_start_menu/sprites/party.4bpp.smol");
static const u32 sIconBag[] = INCBIN_U32("graphics/unbound_start_menu/sprites/bag.4bpp.smol");
static const u32 sIconPokenav[] = INCBIN_U32("graphics/unbound_start_menu/sprites/pokenav.4bpp.smol");
static const u32 sIconDexNav[] = INCBIN_U32("graphics/unbound_start_menu/sprites/dexnav.4bpp.smol");
static const u32 sIconTrainer[] = INCBIN_U32("graphics/unbound_start_menu/sprites/trainer.4bpp.smol");
static const u32 sIconSave[] = INCBIN_U32("graphics/unbound_start_menu/sprites/save.4bpp.smol");
static const u32 sIconOptions[] = INCBIN_U32("graphics/unbound_start_menu/sprites/options.4bpp.smol");
static const u32 sIconRetire[] = INCBIN_U32("graphics/unbound_start_menu/sprites/retire.4bpp.smol");
static const u32 sIconDebug[] = INCBIN_U32("graphics/unbound_start_menu/sprites/debug.4bpp.smol");
static const u32 sIconArrow[] = INCBIN_U32("graphics/unbound_start_menu/sprites/arrow.4bpp.smol");
static const u32 sIconHand[] = INCBIN_U32("graphics/unbound_start_menu/sprites/hand.4bpp.smol");
static const u32 sIconQuickPC[] = INCBIN_U32("graphics/unbound_start_menu/sprites/quick_pc.4bpp.smol");
static const u32 sIconQuickRun[] = INCBIN_U32("graphics/unbound_start_menu/sprites/quick_run.4bpp.smol");
static const u32 sIconQuickRepel[] = INCBIN_U32("graphics/unbound_start_menu/sprites/quick_repel.4bpp.smol");
static const u32 sIconQuickExit[] = INCBIN_U32("graphics/unbound_start_menu/sprites/quick_exit.4bpp.smol");
static const u32 sIconQuickFly[] = INCBIN_U32("graphics/unbound_start_menu/sprites/quick_fly.4bpp.smol");

static const u16 sIconPalette[] = INCBIN_U16("graphics/unbound_start_menu/sprites/icons.gbapal");
static const u16 sQuickIconPalette[] = INCBIN_U16("graphics/unbound_start_menu/sprites/quick_icons.gbapal");
static const u32 sBgTiles[] = INCBIN_U32("graphics/unbound_start_menu/bg/tiles.4bpp.smol");
static const u16 sBgMap[] = INCBIN_U16("graphics/unbound_start_menu/bg/map.bin");
static const u16 sBgPalette[] = INCBIN_U16("graphics/unbound_start_menu/bg/14.gbapal");
static const u8 sSafariStep[] = INCBIN_U8("graphics/unbound_start_menu/step.4bpp");
static const u8 sSafariBall[] = INCBIN_U8("graphics/unbound_start_menu/ball.4bpp");
static const u8 sPyramidFloor[] = INCBIN_U8("graphics/unbound_start_menu/floor.4bpp");

static const struct
{
    const u32 *gfx;
    const u8 *label;
} sIcons[USM_ACTION_COUNT] = {
    [MENU_ACTION_POKEDEX] = {sIconPokedex, COMPOUND_STRING("Pokédex")},
    [MENU_ACTION_POKEMON] = {sIconParty, COMPOUND_STRING("Pokémon")},
    [MENU_ACTION_BAG] = {sIconBag, COMPOUND_STRING("Bag")},
    [MENU_ACTION_POKENAV] = {sIconPokenav, COMPOUND_STRING("PokéNav")},
    [MENU_ACTION_PLAYER] = {sIconTrainer, COMPOUND_STRING("Trainer")},
    [MENU_ACTION_SAVE] = {sIconSave, COMPOUND_STRING("Save")},
    [MENU_ACTION_OPTION] = {sIconOptions, COMPOUND_STRING("Options")},
    [MENU_ACTION_RETIRE_SAFARI] = {sIconRetire, COMPOUND_STRING("Retire")},
    [MENU_ACTION_PLAYER_LINK] = {sIconTrainer, COMPOUND_STRING("Trainer")},
    [MENU_ACTION_REST_FRONTIER] = {sIconSave, COMPOUND_STRING("Rest")},
    [MENU_ACTION_RETIRE_FRONTIER] = {sIconRetire, COMPOUND_STRING("Retire")},
    [MENU_ACTION_PYRAMID_BAG] = {sIconBag, COMPOUND_STRING("Bag")},
    [MENU_ACTION_DEBUG] = {sIconDebug, COMPOUND_STRING("Debug")},
    [MENU_ACTION_DEXNAV] = {sIconDexNav, COMPOUND_STRING("DexNav")},
    [USM_QUICK_ACTION(SE_QUICK_MENU_PC)] = {sIconQuickPC, COMPOUND_STRING("PC Boxes")},
    [USM_QUICK_ACTION(SE_QUICK_MENU_RUN)] = {sIconQuickRun, COMPOUND_STRING("Run: Off")},
    [USM_QUICK_ACTION(SE_QUICK_MENU_REPEL)] = {sIconQuickRepel, COMPOUND_STRING("Repel: Off")},
    [USM_QUICK_ACTION(SE_QUICK_MENU_EXIT)] = {sIconQuickExit, COMPOUND_STRING("Exit")},
    [USM_QUICK_ACTION(SE_QUICK_MENU_FLY)] = {sIconQuickFly, COMPOUND_STRING("Fly")},
};

#define USM_ARROW USM_ACTION_COUNT
#define USM_HAND (USM_ACTION_COUNT + 1)
#define USM_TILE_TAG(id) (0x1000 + (id))

static const struct OamData sIconOam = {
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
};

static const union AnimCmd sIdle[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sSelected[] = {ANIMCMD_FRAME(16, 1), ANIMCMD_END};
static const union AnimCmd *const sIconAnims[] = {sIdle, sSelected};

static const struct WindowTemplate sWindows[USM_WINDOW_COUNT] = {
    [USM_LABEL] = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 11, .width = 7, .height = 2, .paletteNum = USM_BG_PALETTE, .baseBlock = 0xb0},
    [USM_CLOCK] = {.bg = 0, .tilemapLeft = 19, .tilemapTop = 11, .width = 11, .height = 2, .paletteNum = USM_BG_PALETTE, .baseBlock = 0xbe},
    [USM_HINT] = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 18, .width = 8, .height = 2, .paletteNum = USM_BG_PALETTE, .baseBlock = 0xd4},
    [USM_INFO] = {.bg = 0, .tilemapLeft = 24, .tilemapTop = 18, .width = 6, .height = 2, .paletteNum = USM_BG_PALETTE, .baseBlock = 0xe4},
};

struct UsmState
{
    u16 oldMap[USM_BANNER_HEIGHT][USM_BANNER_WIDTH];
    u16 oldPalette[16];
    struct SpriteTemplate templates[USM_ACTION_COUNT + 2];
    u8 actions[MENU_ACTION_COUNT];
    u8 windows[USM_WINDOW_COUNT];
    u8 sprites[USM_ICON_COUNT];
    u8 arrows[2];
    u8 hand;
    u8 paletteSlot;
    u8 count;
    u8 selected;
    u8 offset;
    u8 phase;
    bool8 moving;
    bool8 quick;
    bool8 bannerLoaded;
    bool8 flash;
    u16 oldDispCnt;
    u16 oldWinOut;
};

static EWRAM_DATA struct UsmState *sMenu;
static EWRAM_DATA u8 sLastActionPlusOne;
static EWRAM_DATA u8 sLastQuickActionPlusOne;

STATIC_ASSERT(sizeof(gSaveBlock3Ptr->seStartMenuOrder) == MENU_ACTION_COUNT, StartMenuOrderSize);

static const u8 sDefaultOrder[] = {
    MENU_ACTION_DEBUG, MENU_ACTION_POKEDEX, MENU_ACTION_POKEMON,
    MENU_ACTION_BAG, MENU_ACTION_POKENAV, MENU_ACTION_DEXNAV,
    MENU_ACTION_PLAYER, MENU_ACTION_PLAYER_LINK, MENU_ACTION_SAVE,
    MENU_ACTION_REST_FRONTIER, MENU_ACTION_PYRAMID_BAG, MENU_ACTION_OPTION,
    MENU_ACTION_RETIRE_SAFARI, MENU_ACTION_RETIRE_FRONTIER, MENU_ACTION_EXIT,
};
STATIC_ASSERT(ARRAY_COUNT(sDefaultOrder) == MENU_ACTION_COUNT, DefaultMenuOrderSize);

// A full permutation means newly unlocked actions retain a place in the saved order.
static u8 *GetSavedOrder(void)
{
    u8 *order = gSaveBlock3Ptr->seStartMenuOrder;
    u32 seen = 0;
    for (u32 i = 0; i < MENU_ACTION_COUNT; i++)
    {
        if (order[i] >= MENU_ACTION_COUNT || (seen & (1u << order[i])))
        {
            memcpy(order, sDefaultOrder, sizeof(sDefaultOrder));
            break;
        }
        seen |= 1u << order[i];
    }
    return order;
}

static void GetQuickOrder(u8 *order)
{
    static const u8 sDefaultQuickOrder[] = {
        USM_QUICK_ACTION(SE_QUICK_MENU_PC), USM_QUICK_ACTION(SE_QUICK_MENU_RUN),
        USM_QUICK_ACTION(SE_QUICK_MENU_REPEL), USM_QUICK_ACTION(SE_QUICK_MENU_FLY),
        USM_QUICK_ACTION(SE_QUICK_MENU_EXIT),
    };
    u16 packed = VarGet(VAR_SE_QUICK_MENU_ORDER);
    u32 seen = 0;
    for (u32 i = 0; i < SE_QUICK_MENU_COUNT; i++)
    {
        u8 action = packed & 7;
        if (action >= SE_QUICK_MENU_COUNT || (seen & (1u << action)))
        {
            memcpy(order, sDefaultQuickOrder, sizeof(sDefaultQuickOrder));
            return;
        }
        order[i] = USM_QUICK_ACTION(action);
        seen |= 1u << action;
        packed >>= 3;
    }
}

static void PrintWindow(u8 index, const u8 *text, int x)
{
    static const u8 sLight[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY};
    static const u8 sDark[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};
    u8 win = sMenu->windows[index];
    if (x < 0)
        x = GetStringCenterAlignXOffset(FONT_SMALL, text, GetWindowAttribute(win, WINDOW_WIDTH) * 8);
    AddTextPrinterParameterized4(win, FONT_SMALL, x, 0, 0, 0, index == USM_CLOCK ? sDark : sLight, TEXT_SKIP_DRAW, text);
    CopyWindowToVram(win, COPYWIN_GFX);
}

static void DrawInfo(void)
{
    if (GetSafariZoneFlag())
    {
        u8 win = sMenu->windows[USM_INFO];
        BlitBitmapToWindow(win, sSafariStep, 0, 3, 8, 8);
        ConvertIntToDecimalStringN(gStringVar1, GetSafariZoneStepsRemaining(), STR_CONV_MODE_LEFT_ALIGN, 3);
        PrintWindow(USM_INFO, gStringVar1, 8);
        u32 offset = GetStringWidth(FONT_SMALL, gStringVar1, 0) + 10;
        BlitBitmapToWindow(win, sSafariBall, offset, 3, 8, 8);
        ConvertIntToDecimalStringN(gStringVar1, GetSafariZoneBallsRemaining(), STR_CONV_MODE_LEFT_ALIGN, 2);
        PrintWindow(USM_INFO, gStringVar1, offset + 8);
    }
    else if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE)
    {
        u8 win = sMenu->windows[USM_INFO];
        u8 floor = gSaveBlock2Ptr->frontier.curChallengeBattleNum + 1;
        BlitBitmapToWindow(win, sPyramidFloor, 1, 3, 8, 8);
        if (floor > FRONTIER_STAGES_PER_CHALLENGE)
            PrintWindow(USM_INFO, COMPOUND_STRING("Peak"), 10);
        else
        {
            u8 *end = StringCopy(gStringVar1, COMPOUND_STRING("Floor "));
            ConvertIntToDecimalStringN(end, floor, STR_CONV_MODE_LEFT_ALIGN, 1);
            PrintWindow(USM_INFO, gStringVar1, 10);
        }
    }
}

static void DrawClock(void)
{
    static const u8 *const sDays[WEEKDAY_COUNT] = {
        [WEEKDAY_SUN] = COMPOUND_STRING("Sun"), [WEEKDAY_MON] = COMPOUND_STRING("Mon"),
        [WEEKDAY_TUE] = COMPOUND_STRING("Tue"), [WEEKDAY_WED] = COMPOUND_STRING("Wed"),
        [WEEKDAY_THU] = COMPOUND_STRING("Thu"), [WEEKDAY_FRI] = COMPOUND_STRING("Fri"),
        [WEEKDAY_SAT] = COMPOUND_STRING("Sat"),
    };
    u8 day;
    enum Weekday weekday;
    u8 buffer[24];
    u8 *end = buffer;
    RtcCalcLocalTime();
    if (RtcGetCalendarDate(&day, &weekday))
    {
        end = StringCopy(end, sDays[weekday]);
        end = StringCopy(end, COMPOUND_STRING(" "));
        end = ConvertIntToDecimalStringN(end, day, STR_CONV_MODE_LEADING_ZEROS, 2);
        end = StringCopy(end, COMPOUND_STRING(", "));
    }
    FormatDecimalTimeWithoutSeconds(end, gLocalTime.hours, gLocalTime.minutes, TRUE);
    PrintWindow(USM_CLOCK, buffer, -1);
}

static bool32 LoadIcon(u8 action, const u32 *gfx, bool32 twoFrames)
{
    struct CompressedSpriteSheet sheet = {
        .data = gfx,
        .size = twoFrames ? 0x400 : 0x200,
        .tag = USM_TILE_TAG(action),
    };
    void *buffer = Alloc(sheet.size);
    if (buffer == NULL)
        return FALSE;
    LoadCompressedSpriteSheetOverrideBuffer(&sheet, buffer);
    Free(buffer);
    if (GetSpriteTileStartByTag(sheet.tag) == TAG_NONE)
        return FALSE;
    sMenu->templates[action] = (struct SpriteTemplate){
        .tileTag = sheet.tag,
        .paletteTag = USM_PAL_TAG,
        .oam = &sIconOam,
        .anims = sIconAnims,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    };
    return TRUE;
}

static u8 CreateIcon(u8 action, int x, int y, u8 subpriority)
{
    // Weather and field objects share this pool. Let callers use their fallback if it is full.
    u8 id = CreateSpriteUnchecked(&sMenu->templates[action], x, y, subpriority);
    if (id != MAX_SPRITES)
        gSprites[id].copyToObjWin = sMenu->flash;
    return id;
}

static void RemoveIcon(u8 *id)
{
    if (*id != MAX_SPRITES)
    {
        DestroySprite(&gSprites[*id]);
        *id = MAX_SPRITES;
    }
}

static bool32 DrawIcons(void)
{
    for (u32 i = 0; i < USM_ICON_COUNT; i++)
        RemoveIcon(&sMenu->sprites[i]);
    if (sMenu->selected < sMenu->offset)
        sMenu->offset = sMenu->selected;
    else if (sMenu->selected >= sMenu->offset + USM_ICON_COUNT)
        sMenu->offset = sMenu->selected - USM_ICON_COUNT + 1;

    u32 count = min(sMenu->count - sMenu->offset, USM_ICON_COUNT);
    int x = (DISPLAY_WIDTH - count * USM_ICON_WIDTH) / 2 + USM_ICON_WIDTH / 2;
    for (u32 i = 0; i < count; i++)
    {
        u8 idx = sMenu->offset + i;
        u8 id = CreateIcon(sMenu->actions[idx], x + i * USM_ICON_WIDTH, USM_ICON_Y, 1);
        sMenu->sprites[i] = id;
        if (id == MAX_SPRITES)
            return FALSE;
        if (idx == sMenu->selected)
            StartSpriteAnim(&gSprites[id], 1);
    }
    if (sMenu->arrows[0] != MAX_SPRITES)
        gSprites[sMenu->arrows[0]].invisible = sMenu->offset == 0;
    if (sMenu->arrows[1] != MAX_SPRITES)
        gSprites[sMenu->arrows[1]].invisible = sMenu->offset + count >= sMenu->count;

    FillWindowPixelBuffer(sMenu->windows[USM_LABEL], PIXEL_FILL(11));
    u8 action = sMenu->actions[sMenu->selected];
    const u8 *label = sIcons[action].label;
    if (action == USM_QUICK_ACTION(SE_QUICK_MENU_RUN) && gSaveBlock2Ptr->optionsRunShoes == OPTIONS_RUN_B_TO_WALK)
        label = COMPOUND_STRING("Run: On");
    else if (action == USM_QUICK_ACTION(SE_QUICK_MENU_REPEL) && FlagGet(FLAG_SE_INFINITE_REPEL))
        label = COMPOUND_STRING("Repel: On");
    PrintWindow(USM_LABEL, label, -1);
    return TRUE;
}

static bool32 DrawBanner(void)
{
    u16 *map = GetBgTilemapBuffer(0);
    if (map == NULL)
        return FALSE;
    HideMapNamePopUpWindow();
    u32 i;
    for (i = 0; i < USM_BANNER_HEIGHT; i++)
    {
        u32 start = (USM_BANNER_TOP + i) * 32;
        CpuCopy16(map + start, sMenu->oldMap[i], sizeof(sMenu->oldMap[i]));
        for (u32 x = 0; x < USM_BANNER_WIDTH; x++)
        {
            u16 tile = sBgMap[start + x];
            if (tile & 0x3ff)
                map[start + x] = tile + USM_BG_TILE_BASE;
        }
    }
    CpuCopy16(gPlttBufferUnfaded + BG_PLTT_ID(USM_BG_PALETTE), sMenu->oldPalette, sizeof(sMenu->oldPalette));
    LoadPalette(sBgPalette, BG_PLTT_ID(USM_BG_PALETTE), sizeof(sMenu->oldPalette));
    PreservePaletteInWeather(USM_BG_PALETTE);
    sMenu->bannerLoaded = TRUE;
    DecompressAndLoadBgGfxUsingHeap(0, sBgTiles, 0, USM_BG_TILE_BASE, 0);
    ScheduleBgCopyTilemapToVram(0);

    bool32 hasInfo = GetSafariZoneFlag() || CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE;
    static const u8 sColors[] = {11, 15, 11, 10};
    for (i = 0; i < (hasInfo ? USM_WINDOW_COUNT : USM_INFO); i++)
    {
        struct WindowTemplate window = sWindows[i];
        if (!hasInfo && i == USM_HINT)
            window.tilemapLeft = 11;
        u8 id = AddWindow(&window);
        if (id == WINDOW_NONE)
            return FALSE;
        sMenu->windows[i] = id;
        FillWindowPixelBuffer(id, PIXEL_FILL(!hasInfo && i == USM_HINT ? 10 : sColors[i]));
        PutWindowTilemap(id);
    }
    DrawClock();
    PrintWindow(USM_HINT, COMPOUND_STRING("{SELECT_BUTTON} Move"), -1);
    DrawInfo();
    return TRUE;
}

static bool32 OpenMenu(const u8 *actions, u8 count, bool32 quick)
{
    if (sMenu != NULL)
        return FALSE;

    sMenu = AllocZeroed(sizeof(*sMenu));
    if (sMenu == NULL)
        return FALSE;
    memset(sMenu->windows, WINDOW_NONE, sizeof(sMenu->windows));
    memset(sMenu->sprites, MAX_SPRITES, sizeof(sMenu->sprites));
    memset(sMenu->arrows, MAX_SPRITES, sizeof(sMenu->arrows));
    sMenu->hand = MAX_SPRITES;
    sMenu->quick = quick;

    u8 quickOrder[SE_QUICK_MENU_COUNT];
    const u8 *order;
    if (quick)
    {
        GetQuickOrder(quickOrder);
        order = quickOrder;
    }
    else
    {
        order = GetSavedOrder();
    }

    u32 orderCount = quick ? SE_QUICK_MENU_COUNT : MENU_ACTION_COUNT;
    u8 lastAction = quick ? sLastQuickActionPlusOne : sLastActionPlusOne;
    for (u32 i = 0; i < orderCount; i++)
    {
        u8 action = order[i];
        for (u32 j = 0; j < count; j++)
        {
            if (actions[j] != action || sIcons[action].gfx == NULL)
                continue;
            if (action + 1 == lastAction)
                sMenu->selected = sMenu->count;
            sMenu->actions[sMenu->count++] = action;
            break;
        }
    }

    const struct SpritePalette palette = {.data = quick ? sQuickIconPalette : sIconPalette, .tag = USM_PAL_TAG};
    sMenu->paletteSlot = LoadSpritePalette(&palette);
    if (!sMenu->count || sMenu->paletteSlot == USM_NO_PALETTE)
        goto fail;
    PreservePaletteInWeather(16 + sMenu->paletteSlot);
    for (u32 i = 0; i < sMenu->count; i++)
    {
        u8 action = sMenu->actions[i];
        if (!LoadIcon(action, sIcons[action].gfx, TRUE))
            goto fail;
    }
    if (!LoadIcon(USM_ARROW, sIconArrow, FALSE) || !LoadIcon(USM_HAND, sIconHand, FALSE))
        goto fail;

    if (!DrawBanner())
        goto fail;
    if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE || GetFlashLevel())
    {
        sMenu->flash = TRUE;
        sMenu->oldDispCnt = GetGpuReg(REG_OFFSET_DISPCNT);
        sMenu->oldWinOut = GetGpuReg(REG_OFFSET_WINOUT);
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJWIN_ON);
        SetGpuRegBits(REG_OFFSET_WINOUT, WINOUT_WINOBJ_OBJ);
    }
    sMenu->arrows[0] = CreateIcon(USM_ARROW, 12, USM_ICON_Y, 0);
    sMenu->arrows[1] = CreateIcon(USM_ARROW, DISPLAY_WIDTH - 12, USM_ICON_Y, 0);
    if (sMenu->arrows[0] != MAX_SPRITES)
        gSprites[sMenu->arrows[0]].hFlip = TRUE;
    if (DrawIcons())
        return TRUE;

fail:
    Usm_Close();
    return FALSE;
}

bool32 Usm_Open(const u8 *actions, u8 count)
{
    return OpenMenu(actions, count, FALSE);
}

bool32 Usm_OpenQuick(bool32 canFly)
{
    static const u8 sQuickActions[] = {
        USM_QUICK_ACTION(SE_QUICK_MENU_PC), USM_QUICK_ACTION(SE_QUICK_MENU_RUN),
        USM_QUICK_ACTION(SE_QUICK_MENU_REPEL), USM_QUICK_ACTION(SE_QUICK_MENU_EXIT),
        USM_QUICK_ACTION(SE_QUICK_MENU_FLY),
    };
    return OpenMenu(sQuickActions, ARRAY_COUNT(sQuickActions) - !canFly, TRUE);
}

bool32 Usm_IsOpen(void)
{
    return sMenu != NULL;
}

static void SwapOrder(u8 old, u8 next)
{
    u8 quickOrder[SE_QUICK_MENU_COUNT];
    u8 *saved;
    if (sMenu->quick)
    {
        GetQuickOrder(quickOrder);
        saved = quickOrder;
    }
    else
    {
        saved = GetSavedOrder();
    }

    u32 count = sMenu->quick ? SE_QUICK_MENU_COUNT : MENU_ACTION_COUNT;
    u8 a = 0;
    u8 b = 0;
    for (u32 i = 0; i < count; i++)
    {
        if (saved[i] == sMenu->actions[old])
            a = i;
        if (saved[i] == sMenu->actions[next])
            b = i;
    }
    u8 first = saved[a];
    saved[a] = saved[b];
    saved[b] = first;
    sMenu->actions[next] = sMenu->actions[old];
    sMenu->actions[old] = saved[a];

    if (sMenu->quick)
    {
        u16 packed = 0;
        for (u32 i = 0; i < count; i++)
            packed |= (saved[i] - MENU_ACTION_COUNT) << (3 * i);
        VarSet(VAR_SE_QUICK_MENU_ORDER, packed);
    }
}

static u8 HandleInput(void)
{
    u8 selected = sMenu->selected;
    struct Sprite *sprite = &gSprites[sMenu->sprites[selected - sMenu->offset]];
    sMenu->phase += 5;
    sprite->y2 = sMenu->moving ? 0 : Sin(sMenu->phase, 2);

    if (JOY_NEW(START_BUTTON) || (sMenu->quick && JOY_NEW(L_BUTTON))
     || (!sMenu->moving && JOY_NEW(B_BUTTON)))
        return MENU_ACTION_EXIT;
    if ((!sMenu->moving && JOY_NEW(SELECT_BUTTON)) || (sMenu->moving && JOY_NEW(A_BUTTON | B_BUTTON | SELECT_BUTTON)))
    {
        PlaySE(SE_SELECT);
        if (sMenu->moving)
            RemoveIcon(&sMenu->hand);
        else
            sMenu->hand = CreateIcon(USM_HAND, sprite->x, sprite->y - 10, 0);
        sMenu->moving = !sMenu->moving;
        FillWindowPixelBuffer(sMenu->windows[USM_HINT], PIXEL_FILL(sMenu->windows[USM_INFO] == WINDOW_NONE ? 10 : 11));
        PrintWindow(USM_HINT, sMenu->moving ? COMPOUND_STRING("{A_BUTTON} Done") : COMPOUND_STRING("{SELECT_BUTTON} Move"), -1);
        return MENU_ACTION_NONE;
    }
    if (!sMenu->moving && JOY_NEW(A_BUTTON))
    {
        u8 action = sMenu->actions[selected];
        if (sMenu->quick)
            sLastQuickActionPlusOne = action + 1;
        else
            sLastActionPlusOne = action + 1;
        return action;
    }

    int next = selected;
    if (JOY_REPEAT(DPAD_LEFT | DPAD_UP))
        next--;
    else if (JOY_REPEAT(DPAD_RIGHT | DPAD_DOWN))
        next++;
    if (next != selected)
    {
        if (next < 0 || next >= sMenu->count)
        {
            if (sMenu->moving || !JOY_NEW(DPAD_ANY))
                return MENU_ACTION_NONE;
            next = next < 0 ? sMenu->count - 1 : 0;
            if (next == 0)
                sMenu->offset = 0;
        }
        if (sMenu->moving)
            SwapOrder(selected, next);
        sMenu->selected = next;
        PlaySE(SE_SELECT);
        if (!DrawIcons())
            return MENU_ACTION_EXIT;
        if (sMenu->hand != MAX_SPRITES)
        {
            sprite = &gSprites[sMenu->sprites[next - sMenu->offset]];
            gSprites[sMenu->hand].x = sprite->x;
            gSprites[sMenu->hand].y = sprite->y - 10;
        }
    }
    return MENU_ACTION_NONE;
}

enum StartMenuAction Usm_HandleInput(void)
{
    return HandleInput();
}

u8 Usm_HandleQuickInput(void)
{
    u8 action = HandleInput();
    if (action == MENU_ACTION_NONE)
        return MENU_ACTION_NONE;
    if (action == MENU_ACTION_EXIT)
        return MULTI_B_PRESSED;
    return action - MENU_ACTION_COUNT;
}

void Usm_Close(void)
{
    for (u32 i = 0; i < USM_ICON_COUNT; i++)
        RemoveIcon(&sMenu->sprites[i]);
    for (u32 i = 0; i < ARRAY_COUNT(sMenu->arrows); i++)
        RemoveIcon(&sMenu->arrows[i]);
    RemoveIcon(&sMenu->hand);

    for (u32 i = 0; i < ARRAY_COUNT(sMenu->templates); i++)
    {
        if (sMenu->templates[i].oam != NULL)
            FreeSpriteTilesByTag(sMenu->templates[i].tileTag);
    }
    if (sMenu->paletteSlot != USM_NO_PALETTE)
    {
        ResetPaletteColorMapType(16 + sMenu->paletteSlot);
        FreeSpritePaletteByTag(USM_PAL_TAG);
    }
    for (u32 i = 0; i < ARRAY_COUNT(sMenu->windows); i++)
    {
        if (sMenu->windows[i] != WINDOW_NONE)
            RemoveWindow(sMenu->windows[i]);
    }
    if (sMenu->bannerLoaded)
    {
        u16 *map = GetBgTilemapBuffer(0);
        for (u32 i = 0; i < USM_BANNER_HEIGHT; i++)
            CpuCopy16(sMenu->oldMap[i], map + (USM_BANNER_TOP + i) * 32, sizeof(sMenu->oldMap[i]));
        ScheduleBgCopyTilemapToVram(0);
        ResetPaletteColorMapType(USM_BG_PALETTE);
        LoadPalette(sMenu->oldPalette, BG_PLTT_ID(USM_BG_PALETTE), sizeof(sMenu->oldPalette));
    }
    if (sMenu->flash)
    {
        if (!(sMenu->oldDispCnt & DISPCNT_OBJWIN_ON))
            ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJWIN_ON);
        if (!(sMenu->oldWinOut & WINOUT_WINOBJ_OBJ))
            ClearGpuRegBits(REG_OFFSET_WINOUT, WINOUT_WINOBJ_OBJ);
    }
    Free(sMenu);
    sMenu = NULL;
}
