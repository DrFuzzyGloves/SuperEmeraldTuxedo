#include "global.h"
#include "player_shop.h"
#include "player_level.h"
#include "constants/items.h"
#include "constants/player_shop.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "shop.h"
#include "shop_criteria.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "data/player_shop_catalog.h"

// - UUUU7 - Shop catalog menus
// Trainer-level shop.
// One window for the whole visit. Pages redraw into it. The window is not
// destroyed to change page, and the border tiles are loaded only when the
// buy screen has wiped them. Rebuilding the window on the button that leaves
// the item list jumped into gRfuFixed->fastCopyPtr and locked the CPU.

#define PSHOP_MAX_MENU  16
#define PSHOP_MAX_ITEMS 128
#define PSHOP_ROWS      8

enum
{
    PSHOP_LEVEL_CATEGORY,
    PSHOP_LEVEL_SUBCATEGORY,
};

enum
{
    PSHOP_STATE_BROWSE,
    PSHOP_STATE_FADE_TO_BUY,
    PSHOP_STATE_HANDED_OFF,
};

static EWRAM_DATA u8 sWindowId;
static EWRAM_DATA bool8 sWindowLive;
static EWRAM_DATA bool8 sGfxReady;
static EWRAM_DATA bool8 sActive;
static EWRAM_DATA bool8 sAwaitingBuyReturn;
static EWRAM_DATA u8 sLevel;
static EWRAM_DATA u8 sCategory;
static EWRAM_DATA u8 sState;
static EWRAM_DATA u8 sCount;
static EWRAM_DATA u8 sCursor;
static EWRAM_DATA u8 sScroll;
static EWRAM_DATA u8 sCatCursor;
static EWRAM_DATA u8 sCatScroll;
static EWRAM_DATA u8 sSubCursor;
static EWRAM_DATA u8 sSubScroll;
static EWRAM_DATA u8 sIgnoreInput;
static EWRAM_DATA u8 sFadeWait;
static EWRAM_DATA u8 sBuyPage;
static EWRAM_DATA u16 *sItemList;
static EWRAM_DATA u8 sIds[PSHOP_MAX_MENU];
static EWRAM_DATA const u8 *sNames[PSHOP_MAX_MENU];

static void Task_PShop(u8 taskId);
static void PShop_ShowCategories(u8 taskId);
static void PShop_ShowSubcategories(u8 taskId);
static void PShop_Redraw(void);
static void PShop_BeginBuy(u8 taskId, u8 subcategory);
static bool8 PShop_EnsureWindow(u8 taskId);

static const struct WindowTemplate sWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 13,
    .height = PSHOP_ROWS * 2,
    .paletteNum = 15,
    .baseBlock = 0x40,
};

static const u8 sText_CatPokeballs[] = _("POKEBALLS");
static const u8 sText_CatRestore[] = _("RESTORE");
static const u8 sText_CatTrain[] = _("TRAIN");
static const u8 sText_CatEvolve[] = _("EVOLVE");
static const u8 sText_CatBattle[] = _("BATTLE");
static const u8 sText_CatBerries[] = _("BERRIES");
static const u8 sText_CatRepel[] = _("REPEL");
static const u8 sText_CatTMs[] = _("TM / HM");
static const u8 sText_CatUpgrades[] = _("UPGRADES");

static const u8 *const sCategoryNames[PSHOP_CAT_COUNT] =
{
    [PSHOP_CAT_POKEBALLS] = sText_CatPokeballs,
    [PSHOP_CAT_RESTORE]   = sText_CatRestore,
    [PSHOP_CAT_TRAIN]     = sText_CatTrain,
    [PSHOP_CAT_EVOLVE]    = sText_CatEvolve,
    [PSHOP_CAT_BATTLE]    = sText_CatBattle,
    [PSHOP_CAT_BERRIES]   = sText_CatBerries,
    [PSHOP_CAT_REPEL]     = sText_CatRepel,
    [PSHOP_CAT_TMS]       = sText_CatTMs,
    [PSHOP_CAT_UPGRADES]  = sText_CatUpgrades,
};

// Bottom-left description panel (~14 tiles wide). Edit these in place.
static const u8 sText_DescPokeballs[] = _("Balls for catching\nwild POKéMON.");
static const u8 sText_DescRestore[] = _("Heal HP, status,\nand PP.");
static const u8 sText_DescTrain[] = _("EVs, XP, natures,\nand training gear.");
static const u8 sText_DescEvolve[] = _("Stones and items\nthat trigger\nevolution.");
static const u8 sText_DescBattle[] = _("Items used in\nbattle.");
static const u8 sText_DescBerries[] = _("Berries for healing,\nboosts, and more.");
static const u8 sText_DescRepel[] = _("Keep weak wild\nPOKéMON away.");
static const u8 sText_DescTms[] = _("TMs and HMs that\nteach moves.");
static const u8 sText_DescUpgrades[] = _("Key upgrades and\nprogression items.");

static const u8 *const sCategoryDescs[PSHOP_CAT_COUNT] =
{
    [PSHOP_CAT_POKEBALLS] = sText_DescPokeballs,
    [PSHOP_CAT_RESTORE]   = sText_DescRestore,
    [PSHOP_CAT_TRAIN]     = sText_DescTrain,
    [PSHOP_CAT_EVOLVE]    = sText_DescEvolve,
    [PSHOP_CAT_BATTLE]    = sText_DescBattle,
    [PSHOP_CAT_BERRIES]   = sText_DescBerries,
    [PSHOP_CAT_REPEL]     = sText_DescRepel,
    [PSHOP_CAT_TMS]       = sText_DescTms,
    [PSHOP_CAT_UPGRADES]  = sText_DescUpgrades,
};

static const u8 sText_SubBallsGeneral[] = _("GENERAL");
static const u8 sText_SubBallsSpecialty[] = _("SPECIAL");
static const u8 sText_SubHealth[] = _("HEALTH");
static const u8 sText_SubStatus[] = _("STATUS");
static const u8 sText_SubPP[] = _("PP");
static const u8 sText_SubFeather[] = _("FEATHER");
static const u8 sText_SubVitamin[] = _("VITAMIN");
static const u8 sText_SubXP[] = _("XP");
static const u8 sText_SubMint[] = _("MINT");
static const u8 sText_SubMisc[] = _("MISC");
static const u8 sText_SubStones[] = _("STONES");
static const u8 sText_SubHeld[] = _("HELD ITEMS");
static const u8 sText_SubUsed[] = _("USED ITEMS");
static const u8 sText_SubConsume[] = _("CONSUME");
static const u8 sText_SubGeneric[] = _("GENERIC");
static const u8 sText_SubTyped[] = _("TYPED");
static const u8 sText_SubSpecific[] = _("SPECIFIC");
static const u8 sText_SubMega[] = _("MEGA");
static const u8 sText_SubBoost[] = _("BOOST");
static const u8 sText_SubFriendship[] = _("FRIENDSHIP");
static const u8 sText_SubTm01[] = _("TM 01-39");
static const u8 sText_SubTm40[] = _("TM 40-79");
static const u8 sText_SubTm80[] = _("TM 80-119");
static const u8 sText_SubTm120[] = _("TM 120-159");
static const u8 sText_SubTm160[] = _("TM 160-199");
static const u8 sText_SubTm200[] = _("TM 200-239");
static const u8 sText_SubHm[] = _("HM");

static const u8 sText_DescGeneral[] = _("Common balls for\neveryday catching.");
static const u8 sText_DescSpecialty[] = _("Balls with special\ncatch conditions.");
static const u8 sText_DescHealth[] = _("Restore HP in and\nout of battle.");
static const u8 sText_DescStatus[] = _("Cure status problems\nlike poison or sleep.");
static const u8 sText_DescPP[] = _("Restore PP for\nmoves.");
static const u8 sText_DescFeather[] = _("Small EV gains for\none stat.");
static const u8 sText_DescVitamin[] = _("Strong EV gains for\none stat.");
static const u8 sText_DescXP[] = _("Items that grant\nexperience.");
static const u8 sText_DescMint[] = _("Change a POKéMON's\nnature.");
static const u8 sText_DescMisc[] = _("Other training\nitems.");
static const u8 sText_DescStones[] = _("Evolution stones for\ncertain species.");
static const u8 sText_DescHeld[] = _("Hold to evolve under\nthe right conditions.");
static const u8 sText_DescUsed[] = _("Use from the bag to\nevolve.");
static const u8 sText_DescConsume[] = _("One-use battle\nitems.");
static const u8 sText_DescGeneric[] = _("Held items for\ngeneral battles.");
static const u8 sText_DescTyped[] = _("Held items that\nboost a type.");
static const u8 sText_DescSpecific[] = _("Held items for a\nspecific POKéMON.");
static const u8 sText_DescMega[] = _("Mega Stones and\nrelated gear.");
static const u8 sText_DescBoost[] = _("Berries that raise\nstats in a pinch.");
static const u8 sText_DescFriendship[] = _("Berries that affect\nfriendship.");
static const u8 sText_DescTm01[] = _("TMs numbered\n01 through 39.");
static const u8 sText_DescTm40[] = _("TMs numbered\n40 through 79.");
static const u8 sText_DescTm80[] = _("TMs numbered\n80 through 119.");
static const u8 sText_DescTm120[] = _("TMs numbered\n120 through 159.");
static const u8 sText_DescTm160[] = _("TMs numbered\n160 through 199.");
static const u8 sText_DescTm200[] = _("TMs numbered\n200 through 239.");
static const u8 sText_DescHm[] = _("Hidden Machines for\nfield moves.");
static const u8 sText_DescBerryHealth[] = _("Berries that restore\nHP.");
static const u8 sText_DescBerryStatus[] = _("Berries that cure\nstatus problems.");

static const u8 *const sSubDescs[PSHOP_SUB_COUNT] =
{
    [PSHOP_SUB_BALLS_GENERAL] = sText_DescGeneral,
    [PSHOP_SUB_BALLS_SPECIALTY] = sText_DescSpecialty,
    [PSHOP_SUB_RESTORE_HEALTH] = sText_DescHealth,
    [PSHOP_SUB_RESTORE_STATUS] = sText_DescStatus,
    [PSHOP_SUB_RESTORE_PP] = sText_DescPP,
    [PSHOP_SUB_TRAIN_FEATHER] = sText_DescFeather,
    [PSHOP_SUB_TRAIN_VITAMIN] = sText_DescVitamin,
    [PSHOP_SUB_TRAIN_XP] = sText_DescXP,
    [PSHOP_SUB_TRAIN_MINT] = sText_DescMint,
    [PSHOP_SUB_TRAIN_MISC] = sText_DescMisc,
    [PSHOP_SUB_EVOLVE_STONES] = sText_DescStones,
    [PSHOP_SUB_EVOLVE_HELD] = sText_DescHeld,
    [PSHOP_SUB_EVOLVE_USED] = sText_DescUsed,
    [PSHOP_SUB_BATTLE_1USE] = sText_DescConsume,
    [PSHOP_SUB_BATTLE_GENERIC] = sText_DescGeneric,
    [PSHOP_SUB_BATTLE_TYPED] = sText_DescTyped,
    [PSHOP_SUB_BATTLE_SPECIFIC] = sText_DescSpecific,
    [PSHOP_SUB_BATTLE_MEGA] = sText_DescMega,
    [PSHOP_SUB_BERRY_HEALTH] = sText_DescBerryHealth,
    [PSHOP_SUB_BERRY_STATUS] = sText_DescBerryStatus,
    [PSHOP_SUB_BERRY_BOOST] = sText_DescBoost,
    [PSHOP_SUB_BERRY_FRIENDSHIP] = sText_DescFriendship,
    [PSHOP_SUB_TM_01_39] = sText_DescTm01,
    [PSHOP_SUB_TM_40_79] = sText_DescTm40,
    [PSHOP_SUB_TM_80_119] = sText_DescTm80,
    [PSHOP_SUB_TM_120_159] = sText_DescTm120,
    [PSHOP_SUB_TM_160_199] = sText_DescTm160,
    [PSHOP_SUB_TM_200_239] = sText_DescTm200,
    [PSHOP_SUB_HM] = sText_DescHm,
};

static const u8 *PShop_SubName(u8 sub)
{
    switch (sub)
    {
    case PSHOP_SUB_BALLS_GENERAL: return sText_SubBallsGeneral;
    case PSHOP_SUB_BALLS_SPECIALTY: return sText_SubBallsSpecialty;
    case PSHOP_SUB_RESTORE_HEALTH: return sText_SubHealth;
    case PSHOP_SUB_RESTORE_STATUS: return sText_SubStatus;
    case PSHOP_SUB_RESTORE_PP: return sText_SubPP;
    case PSHOP_SUB_TRAIN_FEATHER: return sText_SubFeather;
    case PSHOP_SUB_TRAIN_VITAMIN: return sText_SubVitamin;
    case PSHOP_SUB_TRAIN_XP: return sText_SubXP;
    case PSHOP_SUB_TRAIN_MINT: return sText_SubMint;
    case PSHOP_SUB_TRAIN_MISC: return sText_SubMisc;
    case PSHOP_SUB_EVOLVE_STONES: return sText_SubStones;
    case PSHOP_SUB_EVOLVE_HELD: return sText_SubHeld;
    case PSHOP_SUB_EVOLVE_USED: return sText_SubUsed;
    case PSHOP_SUB_BATTLE_1USE: return sText_SubConsume;
    case PSHOP_SUB_BATTLE_GENERIC: return sText_SubGeneric;
    case PSHOP_SUB_BATTLE_TYPED: return sText_SubTyped;
    case PSHOP_SUB_BATTLE_SPECIFIC: return sText_SubSpecific;
    case PSHOP_SUB_BATTLE_MEGA: return sText_SubMega;
    case PSHOP_SUB_BERRY_HEALTH: return sText_SubHealth;
    case PSHOP_SUB_BERRY_STATUS: return sText_SubStatus;
    case PSHOP_SUB_BERRY_BOOST: return sText_SubBoost;
    case PSHOP_SUB_BERRY_FRIENDSHIP: return sText_SubFriendship;
    case PSHOP_SUB_TM_01_39: return sText_SubTm01;
    case PSHOP_SUB_TM_40_79: return sText_SubTm40;
    case PSHOP_SUB_TM_80_119: return sText_SubTm80;
    case PSHOP_SUB_TM_120_159: return sText_SubTm120;
    case PSHOP_SUB_TM_160_199: return sText_SubTm160;
    case PSHOP_SUB_TM_200_239: return sText_SubTm200;
    case PSHOP_SUB_HM: return sText_SubHm;
    default: return gText_EmptyString6;
    }
}

static const u8 sCategorySubs[PSHOP_CAT_COUNT][8] =
{
    [PSHOP_CAT_POKEBALLS] = { PSHOP_SUB_BALLS_GENERAL, PSHOP_SUB_BALLS_SPECIALTY, 0 },
    [PSHOP_CAT_RESTORE]   = { PSHOP_SUB_RESTORE_HEALTH, PSHOP_SUB_RESTORE_STATUS, PSHOP_SUB_RESTORE_PP, 0 },
    [PSHOP_CAT_TRAIN]     = { PSHOP_SUB_TRAIN_FEATHER, PSHOP_SUB_TRAIN_VITAMIN, PSHOP_SUB_TRAIN_XP, PSHOP_SUB_TRAIN_MINT, PSHOP_SUB_TRAIN_MISC, 0 },
    [PSHOP_CAT_EVOLVE]    = { PSHOP_SUB_EVOLVE_STONES, PSHOP_SUB_EVOLVE_HELD, PSHOP_SUB_EVOLVE_USED, 0 },
    [PSHOP_CAT_BATTLE]    = { PSHOP_SUB_BATTLE_1USE, PSHOP_SUB_BATTLE_GENERIC, PSHOP_SUB_BATTLE_TYPED, PSHOP_SUB_BATTLE_SPECIFIC, PSHOP_SUB_BATTLE_MEGA, 0 },
    [PSHOP_CAT_BERRIES]   = { PSHOP_SUB_BERRY_HEALTH, PSHOP_SUB_BERRY_STATUS, PSHOP_SUB_BERRY_BOOST, PSHOP_SUB_BERRY_FRIENDSHIP, 0 },
    [PSHOP_CAT_REPEL]     = { 0 },
    [PSHOP_CAT_TMS]       = { PSHOP_SUB_TM_01_39, PSHOP_SUB_TM_40_79, PSHOP_SUB_TM_80_119, PSHOP_SUB_TM_120_159, PSHOP_SUB_TM_160_199, PSHOP_SUB_TM_200_239, PSHOP_SUB_HM, 0 },
    [PSHOP_CAT_UPGRADES]  = { 0 },
};

// - UUUU7 - Catalog unlock level
static bool8 PShop_Unlocked(const struct PlayerShopCatalogEntry *entry)
{
    if (IsGrindShopItem(entry->itemId))
        return TRUE;
    return GetEffectivePlayerLevel() >= entry->minLevel;
}

static bool8 PShop_IsLeaf(u8 category)
{
    return sCategorySubs[category][0] == 0;
}

static u8 PShop_CountItems(u8 category, u8 subcategory)
{
    u32 i;
    u8 count = 0;
    bool8 leaf = PShop_IsLeaf(category);

    for (i = 0; i < ARRAY_COUNT(sPlayerShopCatalog); i++)
    {
        if (sPlayerShopCatalog[i].category != category)
            continue;
        if (leaf)
        {
            if (sPlayerShopCatalog[i].subcategory != PSHOP_SUB_NONE)
                continue;
        }
        else if (sPlayerShopCatalog[i].subcategory != subcategory)
        {
            continue;
        }
        if (!PShop_Unlocked(&sPlayerShopCatalog[i]))
            continue;
        count++;
    }
    return count;
}

static bool8 PShop_SubHasItems(u8 category, u8 subcategory)
{
    return PShop_CountItems(category, subcategory) != 0;
}

static bool8 PShop_CategoryHasItems(u8 category)
{
    u8 i;

    if (PShop_IsLeaf(category))
        return PShop_CountItems(category, PSHOP_SUB_NONE) != 0;

    for (i = 0; sCategorySubs[category][i] != 0 && i < ARRAY_COUNT(sCategorySubs[category]); i++)
    {
        if (PShop_SubHasItems(category, sCategorySubs[category][i]))
            return TRUE;
    }
    return FALSE;
}

static void PShop_FreeItemList(void)
{
    if (sItemList != NULL)
    {
        Free(sItemList);
        sItemList = NULL;
    }
}

static void PShop_BuildItemList(u8 category, u8 subcategory)
{
    u32 i;
    u8 count = 0;
    bool8 leaf = PShop_IsLeaf(category);

    PShop_FreeItemList();
    sItemList = AllocZeroed((PSHOP_MAX_ITEMS + 1) * sizeof(u16));
    if (sItemList == NULL)
        return;

    for (i = 0; i < ARRAY_COUNT(sPlayerShopCatalog) && count < PSHOP_MAX_ITEMS; i++)
    {
        if (sPlayerShopCatalog[i].category != category)
            continue;
        if (leaf)
        {
            if (sPlayerShopCatalog[i].subcategory != PSHOP_SUB_NONE)
                continue;
        }
        else if (sPlayerShopCatalog[i].subcategory != subcategory)
        {
            continue;
        }
        if (!PShop_Unlocked(&sPlayerShopCatalog[i]))
            continue;
        sItemList[count++] = sPlayerShopCatalog[i].itemId;
    }
    sItemList[count] = ITEM_NONE;
}

static bool8 PShop_WindowIsLive(void)
{
    return sWindowLive
        && sWindowId != WINDOW_NONE
        && gWindows[sWindowId].window.bg != 0xFF;
}

static void PShop_DestroyWindow(void)
{
    if (!PShop_WindowIsLive())
    {
        sWindowLive = FALSE;
        sWindowId = WINDOW_NONE;
        return;
    }

    // No VRAM copy. The fade or the next page covers the old frame.
    // Copying here, after the buy screen, is the crash.
    DeactivateAllTextPrinters();
    ClearStdWindowAndFrameToTransparent(sWindowId, FALSE);
    RemoveWindow(sWindowId);
    sWindowLive = FALSE;
    sWindowId = WINDOW_NONE;
}

static bool8 PShop_EnsureWindow(u8 taskId)
{
    if (PShop_WindowIsLive())
        return TRUE;

    sWindowLive = FALSE;
    if (!sGfxReady)
    {
        InitTextBoxGfxAndPrinters();
        sGfxReady = TRUE;
    }

    sWindowId = AddWindow(&sWindowTemplate);
    if (sWindowId == WINDOW_NONE)
    {
        Shop_AttachMainMenuToTask(taskId);
        return FALSE;
    }

    SetStandardWindowBorderStyle(sWindowId, TRUE);
    sWindowLive = TRUE;
    return TRUE;
}

static void PShop_ClampView(void)
{
    u8 visible;

    if (sCount == 0)
    {
        sCursor = 0;
        sScroll = 0;
        return;
    }
    if (sCursor >= sCount)
        sCursor = sCount - 1;

    visible = sCount;
    if (visible > PSHOP_ROWS)
        visible = PSHOP_ROWS;

    if (sCursor < sScroll)
        sScroll = sCursor;
    if (sCursor >= sScroll + visible)
        sScroll = sCursor - visible + 1;
}

static void PShop_FillCategories(void)
{
    u8 i;

    sCount = 0;
    for (i = 0; i < PSHOP_CAT_COUNT && sCount < PSHOP_MAX_MENU; i++)
    {
        if (!PShop_CategoryHasItems(i))
            continue;
        sIds[sCount] = i;
        sNames[sCount] = sCategoryNames[i];
        sCount++;
    }
}

static void PShop_FillSubcategories(void)
{
    u8 i;

    sCount = 0;
    for (i = 0; sCategorySubs[sCategory][i] != 0 && i < ARRAY_COUNT(sCategorySubs[sCategory]) && sCount < PSHOP_MAX_MENU; i++)
    {
        u8 sub = sCategorySubs[sCategory][i];

        if (!PShop_SubHasItems(sCategory, sub))
            continue;
        sIds[sCount] = sub;
        sNames[sCount] = PShop_SubName(sub);
        sCount++;
    }
}

static void PShop_Redraw(void)
{
    u8 row;
    u8 shown;
    u8 i;

    if (!PShop_WindowIsLive() || sCount == 0)
        return;

    PShop_ClampView();
    FillWindowPixelBuffer(sWindowId, PIXEL_FILL(1));

    shown = sCount - sScroll;
    if (shown > PSHOP_ROWS)
        shown = PSHOP_ROWS;

    for (i = 0; i < shown; i++)
    {
        const u8 *name = sNames[sScroll + i];

        row = i * 16 + 1;
        if (name == NULL)
            name = gText_EmptyString6;
        if (sScroll + i == sCursor)
            AddTextPrinterParameterized(sWindowId, FONT_NORMAL, gText_SelectorArrow2, 0, row, TEXT_SKIP_DRAW, NULL);
        AddTextPrinterParameterized(sWindowId, FONT_NORMAL, name, 8, row, TEXT_SKIP_DRAW, NULL);
    }

    CopyWindowToVram(sWindowId, COPYWIN_GFX);
}

static void PShop_ShowCategories(u8 taskId)
{
    sLevel = PSHOP_LEVEL_CATEGORY;
    sState = PSHOP_STATE_BROWSE;
    PShop_FillCategories();
    sCursor = sCatCursor;
    sScroll = sCatScroll;
    if (sCount == 0)
    {
        sActive = FALSE;
        PShop_DestroyWindow();
        Shop_AttachMainMenuToTask(taskId);
        return;
    }
    if (!PShop_EnsureWindow(taskId))
        return;
    PShop_Redraw();
    gTasks[taskId].func = Task_PShop;
}

static void PShop_ShowSubcategories(u8 taskId)
{
    sLevel = PSHOP_LEVEL_SUBCATEGORY;
    sState = PSHOP_STATE_BROWSE;
    PShop_FillSubcategories();
    sCursor = sSubCursor;
    sScroll = sSubScroll;
    if (sCount == 0)
    {
        PShop_ShowCategories(taskId);
        return;
    }
    if (!PShop_EnsureWindow(taskId))
        return;
    PShop_Redraw();
    gTasks[taskId].func = Task_PShop;
}

static void PShop_BeginBuy(u8 taskId, u8 subcategory)
{
    PShop_BuildItemList(sCategory, subcategory);
    if (sItemList == NULL || sItemList[0] == ITEM_NONE)
    {
        PShop_Redraw();
        return;
    }

    if (sLevel == PSHOP_LEVEL_CATEGORY)
    {
        sCatCursor = sCursor;
        sCatScroll = sScroll;
    }
    else
    {
        sSubCursor = sCursor;
        sSubScroll = sScroll;
    }

    sAwaitingBuyReturn = TRUE;
    sBuyPage = PSHOP_BUY_PAGE_ITEMS;
    sGfxReady = FALSE;
    PShop_DestroyWindow();
    if (gPaletteFade.active)
        ResetPaletteFade();
    FadeScreen(FADE_TO_BLACK, 0);
    sFadeWait = 0;
    sState = PSHOP_STATE_FADE_TO_BUY;
    gTasks[taskId].func = Task_PShop;
}

static void PShop_Choose(u8 taskId)
{
    u8 id;

    if (sCursor >= sCount)
        return;

    id = sIds[sCursor];
    if (sLevel == PSHOP_LEVEL_CATEGORY)
    {
        sCatCursor = sCursor;
        sCatScroll = sScroll;
        sCategory = id;
        if (PShop_IsLeaf(sCategory))
        {
            PShop_BeginBuy(taskId, PSHOP_SUB_NONE);
        }
        else
        {
            sSubCursor = 0;
            sSubScroll = 0;
            PShop_ShowSubcategories(taskId);
        }
    }
    else
    {
        PShop_BeginBuy(taskId, id);
    }
}

static void PShop_Back(u8 taskId)
{
    if (sLevel == PSHOP_LEVEL_SUBCATEGORY)
    {
        sSubCursor = sCursor;
        sSubScroll = sScroll;
        PShop_ShowCategories(taskId);
        return;
    }

    sActive = FALSE;
    PShop_DestroyWindow();
    Shop_AttachMainMenuToTask(taskId);
}

static void Task_PShop(u8 taskId)
{
    if (sState == PSHOP_STATE_HANDED_OFF)
        return;

    if (sState == PSHOP_STATE_FADE_TO_BUY)
    {
        sFadeWait++;
        if (!gPaletteFade.active || sFadeWait > 90)
        {
            sState = PSHOP_STATE_HANDED_OFF;
            Shop_OpenBuyMenuWithItems(sItemList);
        }
        return;
    }

    if (sIgnoreInput != 0)
    {
        sIgnoreInput--;
        gMain.newKeys &= ~(A_BUTTON | B_BUTTON);
        gMain.newAndRepeatedKeys &= ~(A_BUTTON | B_BUTTON);
        return;
    }

    if (JOY_NEW(DPAD_UP) && sCursor > 0)
    {
        sCursor--;
        PShop_Redraw();
        return;
    }
    if (JOY_NEW(DPAD_DOWN) && sCount > 0 && sCursor < sCount - 1)
    {
        sCursor++;
        PShop_Redraw();
        return;
    }
    if (JOY_NEW(A_BUTTON))
    {
        PShop_Choose(taskId);
        return;
    }
    if (JOY_NEW(B_BUTTON))
        PShop_Back(taskId);
}

// - UUUU10 - Classic mart list when Player Level is Classic (off)
bool8 PlayerShop_ShouldOverrideMart(void)
{
    return IsPlayerLevelSystemActive();
}

void PlayerShop_ClearState(void)
{
    PShop_DestroyWindow();
    sActive = FALSE;
    sAwaitingBuyReturn = FALSE;
    sGfxReady = FALSE;
    sLevel = PSHOP_LEVEL_CATEGORY;
    sCategory = 0;
    sState = PSHOP_STATE_BROWSE;
    sCount = 0;
    sCursor = 0;
    sScroll = 0;
    sCatCursor = 0;
    sCatScroll = 0;
    sSubCursor = 0;
    sSubScroll = 0;
    sIgnoreInput = 0;
    sBuyPage = PSHOP_BUY_PAGE_ITEMS;
    PShop_FreeItemList();
}

// - UUUU8 / NNNN1 - Catalog price override
u32 PlayerShop_GetPriceOverride(u16 itemId)
{
    u32 i;

    if (!IsPlayerLevelSystemActive())
        return 0;

    for (i = 0; i < ARRAY_COUNT(sPlayerShopCatalog); i++)
    {
        if (sPlayerShopCatalog[i].itemId == itemId && sPlayerShopCatalog[i].priceOverride != 0)
            return sPlayerShopCatalog[i].priceOverride;
    }
    return 0;
}

void PlayerShop_StartFromBuy(u8 taskId)
{
    sActive = TRUE;
    sAwaitingBuyReturn = FALSE;
    sIgnoreInput = 2;
    sCatCursor = 0;
    sCatScroll = 0;
    gMain.newKeys &= ~(A_BUTTON | B_BUTTON);
    gMain.newAndRepeatedKeys &= ~(A_BUTTON | B_BUTTON);
    PShop_ShowCategories(taskId);
}

bool8 PlayerShop_TryReturnToCatalog(u8 taskId)
{
    if (!sActive || !sAwaitingBuyReturn || !IsPlayerLevelSystemActive())
        return FALSE;

    sAwaitingBuyReturn = FALSE;
    sState = PSHOP_STATE_BROWSE;
    sIgnoreInput = 4;
    gMain.newKeys &= ~(A_BUTTON | B_BUTTON);
    gMain.newAndRepeatedKeys &= ~(A_BUTTON | B_BUTTON);

    if (sLevel == PSHOP_LEVEL_SUBCATEGORY && !PShop_IsLeaf(sCategory))
        PShop_ShowSubcategories(taskId);
    else
        PShop_ShowCategories(taskId);
    return TRUE;
}

void PlayerShop_FreeBuyItemList(void)
{
    PShop_FreeItemList();
}

void PlayerShop_OnReturnedFromBuyOrSell(void)
{
    sAwaitingBuyReturn = FALSE;
    sGfxReady = FALSE;
    if (PShop_WindowIsLive())
        PShop_DestroyWindow();
    else
        sWindowLive = FALSE;
    PShop_FreeItemList();
}

bool8 PlayerShop_IsBuyListActive(void)
{
    return sActive && sAwaitingBuyReturn;
}

bool8 PlayerShop_IsBuyItemList(const u16 *list)
{
    return list != NULL && list == sItemList;
}

u8 PlayerShop_GetBuyPage(void)
{
    return sBuyPage;
}

void PlayerShop_RememberListPos(u16 scroll, u16 row)
{
    if (sBuyPage == PSHOP_BUY_PAGE_CATS)
    {
        sCatScroll = scroll;
        sCatCursor = scroll + row;
    }
    else if (sBuyPage == PSHOP_BUY_PAGE_SUBS)
    {
        sSubScroll = scroll;
        sSubCursor = scroll + row;
    }
}

void PlayerShop_GetListPos(u16 *scroll, u16 *row)
{
    u16 absolute;
    u16 top;

    if (sBuyPage == PSHOP_BUY_PAGE_CATS)
    {
        absolute = sCatCursor;
        top = sCatScroll;
    }
    else if (sBuyPage == PSHOP_BUY_PAGE_SUBS)
    {
        absolute = sSubCursor;
        top = sSubScroll;
    }
    else
    {
        *scroll = 0;
        *row = 0;
        return;
    }

    if (absolute < top)
        top = absolute;
    *scroll = top;
    *row = absolute - top;
}

u8 PlayerShop_CopyPageEntries(u8 *names, u16 stride, u16 *ids, u8 max)
{
    u8 i;

    if (sBuyPage == PSHOP_BUY_PAGE_CATS)
        PShop_FillCategories();
    else if (sBuyPage == PSHOP_BUY_PAGE_SUBS)
        PShop_FillSubcategories();
    else
        sCount = 0;

    if (sCount > max)
        sCount = max;

    for (i = 0; i < sCount; i++)
    {
        const u8 *name = sNames[i];

        if (name == NULL)
            name = gText_EmptyString6;
        if (names != NULL)
            StringCopy(names + (i * stride), name);
        if (ids != NULL)
            ids[i] = sIds[i];
    }
    return sCount;
}

u8 PlayerShop_OnBuyCancel(void)
{
    if (sBuyPage == PSHOP_BUY_PAGE_ITEMS)
    {
        if (sLevel == PSHOP_LEVEL_SUBCATEGORY && !PShop_IsLeaf(sCategory))
            sBuyPage = PSHOP_BUY_PAGE_SUBS;
        else
            sBuyPage = PSHOP_BUY_PAGE_CATS;
        return PSHOP_BUY_REBUILD;
    }

    if (sBuyPage == PSHOP_BUY_PAGE_SUBS)
    {
        sBuyPage = PSHOP_BUY_PAGE_CATS;
        return PSHOP_BUY_REBUILD;
    }

    // Top category page. B returns to Buy/Sell/Quit.
    return PSHOP_BUY_TO_CLERK;
}

const u8 *PlayerShop_GetMenuDescription(u16 id)
{
    if (sBuyPage == PSHOP_BUY_PAGE_CATS)
    {
        if (id < PSHOP_CAT_COUNT && sCategoryDescs[id] != NULL)
            return sCategoryDescs[id];
    }
    else if (sBuyPage == PSHOP_BUY_PAGE_SUBS)
    {
        if (id < PSHOP_SUB_COUNT && sSubDescs[id] != NULL)
            return sSubDescs[id];
    }

    return gText_EmptyString6;
}

// - UUUU7 - Open the catalog
void PlayerShop_OpenCatalog(void)
{
    sActive = TRUE;
    sAwaitingBuyReturn = TRUE;
    sBuyPage = PSHOP_BUY_PAGE_CATS;
    sLevel = PSHOP_LEVEL_CATEGORY;
    sCategory = 0;
    sCatCursor = 0;
    sCatScroll = 0;
    sSubCursor = 0;
    sSubScroll = 0;
}

u8 PlayerShop_OnBuyChoose(u16 id)
{
    if (sBuyPage == PSHOP_BUY_PAGE_CATS)
    {
        sCategory = id;
        if (PShop_IsLeaf(sCategory))
        {
            sLevel = PSHOP_LEVEL_CATEGORY;
            PShop_BuildItemList(sCategory, PSHOP_SUB_NONE);
            if (sItemList == NULL || sItemList[0] == ITEM_NONE)
            {
                PShop_FreeItemList();
                return PSHOP_BUY_REBUILD;
            }
            sBuyPage = PSHOP_BUY_PAGE_ITEMS;
            return PSHOP_BUY_REBUILD;
        }

        sLevel = PSHOP_LEVEL_SUBCATEGORY;
        sSubCursor = 0;
        sSubScroll = 0;
        sBuyPage = PSHOP_BUY_PAGE_SUBS;
        return PSHOP_BUY_REBUILD;
    }

    if (sBuyPage == PSHOP_BUY_PAGE_SUBS)
    {
        PShop_BuildItemList(sCategory, id);
        if (sItemList == NULL || sItemList[0] == ITEM_NONE)
        {
            PShop_FreeItemList();
            return PSHOP_BUY_REBUILD;
        }
        sBuyPage = PSHOP_BUY_PAGE_ITEMS;
        return PSHOP_BUY_REBUILD;
    }

    return PSHOP_BUY_PURCHASE;
}

const u16 *PlayerShop_GetItemList(void)
{
    return sItemList;
}

void PlayerShop_AbandonToClerk(void)
{
    sAwaitingBuyReturn = FALSE;
    sBuyPage = PSHOP_BUY_PAGE_ITEMS;
}
