#include "global.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "decoration.h"
#include "decoration_inventory.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "item.h"
#include "item_icon.h"
#include "item_menu.h"
#include "list_menu.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "money.h"
#include "move.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "scanline_effect.h"
#include "script.h"
#include "shop.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "text_window.h"
#include "constants/characters.h"
#include "tv.h"
#include "window.h"
#include "shop_criteria.h"
#include "player_shop.h"
#include "player_level.h"
#include "player_level_tms.h"
#include "constants/decorations.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/metatile_behaviors.h"
#include "constants/rgb.h"
#include "constants/songs.h"

#define TAG_SCROLL_ARROW   2100
#define TAG_PSHOP_HINT     2102
#define TAG_PSHOP_HINT_PAL 2103
#define TAG_PSHOP_HINT_ICON_PAL 2104
#define TAG_ITEM_ICON_BASE 9110 // immune to time blending
#define PSHOP_HINT_TILES   8

#define MAX_ITEMS_SHOWN 8
#define SHOP_MENU_PALETTE_ID (gMapHeader.mapLayout->isFrlg ? 11 : 12)

enum {
    WIN_BUY_SELL_QUIT,
    WIN_BUY_QUIT,
};

enum {
    WIN_MONEY,
    WIN_ITEM_LIST,
    WIN_ITEM_DESCRIPTION,
    WIN_QUANTITY_IN_BAG,
    WIN_QUANTITY_PRICE,
    WIN_MESSAGE,
};

enum {
    COLORID_NORMAL,      // Item descriptions, quantity in bag, and quantity/price
    COLORID_ITEM_LIST,   // The text in the item list, and the cursor normally
    COLORID_GRAY_CURSOR, // When the cursor has selected an item to purchase
};

enum {
    MART_TYPE_NORMAL,
    MART_TYPE_DECOR,
    MART_TYPE_DECOR2,
};

// shop view window NPC info enum
enum
{
    OBJ_EVENT_ID,
    X_COORD,
    Y_COORD,
    ANIM_NUM,
    LAYER_TYPE
};

struct MartInfo
{
    void (*callback)(void);
    const struct MenuAction *menuActions;
    const u16 *itemList;
    u16 itemCount;
    u8 windowId;
    u8 martType;
};

struct ShopData
{
    u16 tilemapBuffers[4][0x400];
    u32 totalCost;
    u16 itemsShowed;
    u16 selectedRow;
    u16 scrollOffset;
    u16 maxQuantity;
    u8 scrollIndicatorsTaskId;
    u8 iconSlot;
    u8 itemSpriteIds[2];
    u8 hintSpriteIds[4];
    s16 viewportObjects[OBJECT_EVENTS_COUNT][5];
};

static EWRAM_DATA struct MartInfo sMartInfo = {0};
// FALSE until this shop AddWindow succeeds. windowId starts at 0, which is the
// field message box — never RemoveWindow unless this flag is set.
static EWRAM_DATA bool8 sShopMenuWindowOpen = FALSE;
static EWRAM_DATA struct ShopData *sShopData = NULL;
static EWRAM_DATA struct ListMenuItem *sListMenuItems = NULL;
static EWRAM_DATA u8 (*sItemNames)[ITEM_NAME_LENGTH + 2] = {0};
static EWRAM_DATA u8 sPurchaseHistoryId = 0;
static EWRAM_DATA bool8 sPlayerShopExitToField;
EWRAM_DATA struct ItemSlot gMartPurchaseHistory[SMARTSHOPPER_NUM_ITEMS] = {0};

static void Task_ShopMenu(u8 taskId);
static void Task_HandleShopMenuQuit(u8 taskId);
static void Task_FinishShopQuit(u8 taskId);
static void CB2_InitBuyMenu(void);
static void Task_GoToBuyOrSellMenu(u8 taskId);
static void MapPostLoadHook_ReturnToShopMenu(void);
static void Task_ReturnToShopMenu(u8 taskId);
static void Task_FinishPlayerShopExit(u8 taskId);
static void MapPostLoadHook_ExitPlayerShop(void);
static void PlayerShop_LeaveToField(u8 taskId);
static void BuyMenuDrawPlayerShopHints(void);
static void BuyMenuDestroyPlayerShopHints(void);
static void ShowShopMenuAfterExitingBuyOrSellMenu(u8 taskId);
static bool8 CreateShopMenuWindows(u8 martType);
static void Shop_RemoveMenuWindow(void);
static void DetachMartItemList(void);
static void BuyMenuBuildCatalogList(void);
static void BuyMenuReloadPlayerShopPage(u8 taskId);
static void BuyMenuClampListPos(u16 *scroll, u16 *row);
static void BuyMenuDrawGraphics(void);
static void BuyMenuAddScrollIndicatorArrows(void);
static void Task_BuyMenu(u8 taskId);
static void BuyMenuBuildListMenuTemplate(void);
static void BuyMenuInitBgs(void);
static void BuyMenuInitWindows(void);
static void BuyMenuDecompressBgGraphics(void);
static void BuyMenuSetListEntry(struct ListMenuItem *, enum Item, u8 *);
static void BuyMenuAddItemIcon(enum Item, u8);
static void BuyMenuRemoveItemIcon(enum Item, u8);
static void BuyMenuPrint(u8 windowId, const u8 *text, u8 x, u8 y, s8 speed, u8 colorSet);
static bool32 IsShopTmItem(enum Item item);
static const u8 *BuildShopTmDescription(enum Item item);
static void BuyMenuDrawMapGraphics(void);
static void BuyMenuCopyMenuBgToBg1TilemapBuffer(void);
static void BuyMenuCollectObjectEventData(void);
static void BuyMenuDrawObjectEvents(void);
static void BuyMenuDrawMapBg(void);
static bool8 BuyMenuCheckForOverlapWithMenuBg(int, int);
static void BuyMenuDrawMapMetatile(s16, s16, const u16 *, u8);
static void BuyMenuDrawMapMetatileLayer(u16 *dest, s16 offset1, s16 offset2, const u16 *src);
static void ExitBuyMenu(u8 taskId);
static void Task_ExitBuyMenu(u8 taskId);
static void BuyMenuTryMakePurchase(u8 taskId);
static void BuyMenuReturnToItemList(u8 taskId);
static void Task_BuyHowManyDialogueInit(u8 taskId);
static void BuyMenuConfirmPurchase(u8 taskId);
static void BuyMenuPrintItemQuantityAndPrice(u8 taskId);
static void Task_BuyHowManyDialogueHandleInput(u8 taskId);
static void BuyMenuSubtractMoney(u8 taskId);
static void RecordItemPurchase(u8 taskId);
static void Task_ReturnToItemListAfterItemPurchase(u8 taskId);
static void Task_ReturnToItemListAfterDecorationPurchase(u8 taskId);
static void Task_HandleShopMenuBuy(u8 taskId);
static void Task_HandleShopMenuSell(u8 taskId);
static void BuyMenuPrintItemDescriptionAndShowItemIcon(s32 item, bool8 onInit, struct ListMenu *list);
static void BuyMenuPrintPriceInList(u8 windowId, u32 itemId, u8 y);

static const struct YesNoFuncTable sShopPurchaseYesNoFuncs =
{
    BuyMenuTryMakePurchase,
    BuyMenuReturnToItemList
};

static const struct MenuAction sShopMenuActions_BuySellQuit[] =
{
    { gText_ShopBuy, {.void_u8=Task_HandleShopMenuBuy} },
    { gText_ShopSell, {.void_u8=Task_HandleShopMenuSell} },
    { gText_ShopQuit, {.void_u8=Task_HandleShopMenuQuit} }
};

static const struct MenuAction sShopMenuActions_BuyQuit[] =
{
    { gText_ShopBuy, {.void_u8=Task_HandleShopMenuBuy} },
    { gText_ShopQuit, {.void_u8=Task_HandleShopMenuQuit} }
};

static const struct WindowTemplate sShopMenuWindowTemplates[] =
{
    [WIN_BUY_SELL_QUIT] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 1,
        .width = 9,
        .height = 6,
        .paletteNum = 15,
        .baseBlock = 0x0008,
    },
    // Separate shop menu window for decorations, which can't be sold
    [WIN_BUY_QUIT] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 1,
        .width = 9,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x0008,
    }
};

static const struct ListMenuTemplate sShopBuyMenuListTemplate =
{
    .items = NULL,
    .moveCursorFunc = BuyMenuPrintItemDescriptionAndShowItemIcon,
    .itemPrintFunc = BuyMenuPrintPriceInList,
    .totalItems = 0,
    .maxShowed = 0,
    .windowId = WIN_ITEM_LIST,
    .header_X = 0,
    .item_X = 8,
    .cursor_X = 0,
    .upText_Y = 1,
    .cursorPal = 2,
    .fillValue = 0,
    .cursorShadowPal = 3,
    .lettersSpacing = 0,
    .itemVerticalPadding = 0,
    .scrollMultiple = LIST_NO_MULTIPLE_SCROLL,
    .fontId = FONT_NARROW,
    .cursorKind = CURSOR_BLACK_ARROW,
    .textNarrowWidth = 84,
};

static const struct BgTemplate sShopBuyMenuBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 2,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 0,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 0,
        .mapBaseIndex = 28,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

static const struct WindowTemplate sShopBuyMenuWindowTemplates[] =
{
    [WIN_MONEY] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 1,
        .width = 10,
        // Height 4 is one tile (8px) above height 5. Windows only move in
        // 8px steps, and 8 is the step that covers the requested 5.
        // Tiles stay at 0x222 so the box cannot share the item list.
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x0222,
    },
    [WIN_ITEM_LIST] = {
        .bg = 0,
        .tilemapLeft = 14,
        .tilemapTop = 2,
        .width = 15,
        .height = 16,
        .paletteNum = 15,
        .baseBlock = 0x0032,
    },
    [WIN_ITEM_DESCRIPTION] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 13,
        .width = 14,
        .height = 6,
        .paletteNum = 15,
        .baseBlock = 0x0122,
    },
    [WIN_QUANTITY_IN_BAG] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 11,
        .width = 12,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 0x0176,
    },
    [WIN_QUANTITY_PRICE] = {
        .bg = 0,
        .tilemapLeft = 18,
        .tilemapTop = 11,
        .width = 10,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 0x018E,
    },
    [WIN_MESSAGE] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x01A2,
    },
    DUMMY_WIN_TEMPLATE
};

static const struct WindowTemplate sShopBuyMenuYesNoWindowTemplates =
{
    .bg = 0,
    .tilemapLeft = 21,
    .tilemapTop = 9,
    .width = 5,
    .height = 4,
    .paletteNum = 15,
    .baseBlock = 0x020E,
};

static const u8 sShopBuyMenuTextColors[][3] =
{
    [COLORID_NORMAL]      = {1, 2, 3},
    [COLORID_ITEM_LIST]   = {0, 2, 3},
    [COLORID_GRAY_CURSOR] = {0, 3, 2},
};

static const u8 sText_PlayerShopSelect[] = _("{SELECT_BUTTON}");
static const u8 sText_PlayerShopExitWord[] = _("EXIT");
static const u8 sText_PlayerShopB[] = _("{B_BUTTON}");
static const u8 sText_PlayerShopBackWord[] = _("BACK");
static const u8 sText_PlayerShopCancelDesc[] = _("Go back one page.");

static const struct OamData sOamData_PShopHint =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

// 64 tiles. Four 32x16 sprites use the first 32. Color 0 stays transparent.
static const u32 sPShopHintGfx[512] = {0};
static EWRAM_DATA u16 sPShopHintIconPal[16];

static const struct SpriteSheet sPShopHintSheet =
{
    .data = sPShopHintGfx,
    .size = sizeof(sPShopHintGfx),
    .tag = TAG_PSHOP_HINT,
};

static const struct SpritePalette sPShopHintPalette =
{
    .data = gStandardMenuPalette,
    .tag = TAG_PSHOP_HINT_PAL,
};

static const struct SpriteTemplate sPShopHintTemplate =
{
    .tileTag = TAG_PSHOP_HINT,
    .paletteTag = TAG_PSHOP_HINT_PAL,
    .oam = &sOamData_PShopHint,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

// - NNNN - Start conditions
// - NNNN1 - Shop prices (diffShop % + player-level catalog)
// - UUUU8 - Player Level Shop - Price overrides from the level catalog
static u32 GetDynamicItemPrice(u16 itemId)
{
    u32 basePrice = GetItemPrice(itemId);
    u32 levelPrice;
    u8 diffShop = gSaveBlock2Ptr->diffShop;

    if (IsGrindItemFree(itemId))
        return 0;

    levelPrice = PlayerShop_GetPriceOverride(itemId);
    if (levelPrice != 0)
        basePrice = levelPrice;

    switch (diffShop)
    {
    case 1: return (basePrice * 25) / 100;
    case 2: return (basePrice * 50) / 100;
    case 3: return (basePrice * 150) / 100;
    case 4: return basePrice * 2;
    case 5: return (basePrice * 250) / 100;
    case 6: return basePrice * 3;
    case 7: return 0;
    default: return basePrice;
    }
}

static const u16 sShopItemsListDummy[] = { ITEM_NONE };

// Only remove a window this shop opened. windowId 0 is the field message box.
static void Shop_RemoveMenuWindow(void)
{
    u8 windowId;

    if (!sShopMenuWindowOpen)
    {
        sMartInfo.windowId = WINDOW_NONE;
        return;
    }
    sShopMenuWindowOpen = FALSE;
    windowId = sMartInfo.windowId;
    sMartInfo.windowId = WINDOW_NONE;
    if (windowId == WINDOW_NONE || gWindows[windowId].window.bg == 0xFF)
        return;
    ClearStdWindowAndFrameToTransparent(windowId, TRUE);
    RemoveWindow(windowId);
}

// Build Buy/Sell/Quit (or Buy/Quit) window. Returns FALSE if AddWindow fails —
// callers must not touch sMartInfo.windowId or leave the player locked.
static bool8 CreateShopMenuWindows(u8 martType)
{
    int numMenuItems;
    struct WindowTemplate winTemplate;

    sMartInfo.martType = martType;

    if (martType == MART_TYPE_NORMAL)
    {
        winTemplate = sShopMenuWindowTemplates[WIN_BUY_SELL_QUIT];
        winTemplate.width = GetMaxWidthInMenuTable(sShopMenuActions_BuySellQuit, ARRAY_COUNT(sShopMenuActions_BuySellQuit));
        sMartInfo.menuActions = sShopMenuActions_BuySellQuit;
        numMenuItems = ARRAY_COUNT(sShopMenuActions_BuySellQuit);
    }
    else
    {
        winTemplate = sShopMenuWindowTemplates[WIN_BUY_QUIT];
        winTemplate.width = GetMaxWidthInMenuTable(sShopMenuActions_BuyQuit, ARRAY_COUNT(sShopMenuActions_BuyQuit));
        sMartInfo.menuActions = sShopMenuActions_BuyQuit;
        numMenuItems = ARRAY_COUNT(sShopMenuActions_BuyQuit);
    }

    // Reload the player's real frame tiles. Do not Menu_LoadStdPal here —
    // that overwrites palette 14 and makes the border look like a different
    // frame even though optionsWindowFrameType never changed.
    InitTextBoxGfxAndPrinters();
    Shop_RemoveMenuWindow();

    sMartInfo.windowId = AddWindow(&winTemplate);
    if (sMartInfo.windowId == WINDOW_NONE)
    {
        // Buy-screen visit can leave the window table unusable. Rebuild the
        // field message box and try once more before giving up.
        InitStandardTextBoxWindows();
        InitTextBoxGfxAndPrinters();
        sMartInfo.windowId = AddWindow(&winTemplate);
    }
    if (sMartInfo.windowId == WINDOW_NONE)
    {
        sShopMenuWindowOpen = FALSE;
        return FALSE;
    }
    sShopMenuWindowOpen = TRUE;
    SetStandardWindowBorderStyle(sMartInfo.windowId, TRUE);
    PrintMenuTable(sMartInfo.windowId, numMenuItems, sMartInfo.menuActions);
    InitMenuInUpperLeftCornerNormal(sMartInfo.windowId, numMenuItems, 0);
    PutWindowTilemap(sMartInfo.windowId);
    CopyWindowToVram(sMartInfo.windowId, COPYWIN_FULL);
    return TRUE;
}

static u8 CreateShopMenu(u8 martType)
{
    u8 taskId;

    LockPlayerFieldControls();
    if (!CreateShopMenuWindows(martType))
    {
        UnlockPlayerFieldControls();
        return TASK_NONE;
    }
    taskId = CreateTask(Task_ShopMenu, 8);
    // CreateTask returns 0 on failure without installing the func — treat as fail.
    if (!gTasks[taskId].isActive || gTasks[taskId].func != Task_ShopMenu)
    {
        Shop_RemoveMenuWindow();
        UnlockPlayerFieldControls();
        return TASK_NONE;
    }
    return taskId;
}

static void SetShopMenuCallback(void (*callback)(void))
{
    sMartInfo.callback = callback;
}

static void SetShopItemsForSale(const u16 *items)
{
    u16 i = 0;

    sMartInfo.itemList = items;
    sMartInfo.itemCount = 0;

    assertf(items != NULL, "Shop items list should never be set as NULL")
    {
        sMartInfo.itemList = sShopItemsListDummy;
        return;
    }

    // Read items until ITEM_NONE / DECOR_NONE is reached
    while (sMartInfo.itemList[i])
    {
        sMartInfo.itemCount++;
        i++;
    }
}

static void Task_ShopMenu(u8 taskId)
{
    s8 inputCode = Menu_ProcessInputNoWrap();
    switch (inputCode)
    {
    case MENU_NOTHING_CHOSEN:
        break;
    case MENU_B_PRESSED:
        // SE plays in Task_FinishShopQuit after windows are torn down.
        Task_HandleShopMenuQuit(taskId);
        break;
    default:
        sMartInfo.menuActions[inputCode].func.void_u8(taskId);
        break;
    }
}

#define tItemCount  data[1]
#define tItemId     data[5]
#define tListTaskId data[7]
#define tCallbackHi data[8]
#define tCallbackLo data[9]

static void Task_HandleShopMenuBuy(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    // - UUUU10 / UUUU7 - Classic keeps the stock mart list
    // Buy/Sell/Quit stays on screen until Buy. Then the purchase list opens
    // on the category page.
    if (sMartInfo.martType == MART_TYPE_NORMAL && PlayerShop_ShouldOverrideMart())
    {
        Shop_RemoveMenuWindow();
        PlayerShop_OpenCatalog();
        tCallbackHi = (u32)CB2_InitBuyMenu >> 16;
        tCallbackLo = (u32)CB2_InitBuyMenu;
        gTasks[taskId].func = Task_GoToBuyOrSellMenu;
        FadeScreen(FADE_TO_BLACK, 0);
        return;
    }

    tCallbackHi = (u32)CB2_InitBuyMenu >> 16;
    tCallbackLo = (u32)CB2_InitBuyMenu;
    gTasks[taskId].func = Task_GoToBuyOrSellMenu;
    FadeScreen(FADE_TO_BLACK, 0);
}

static void Task_HandleShopMenuSell(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    tCallbackHi = (u32)CB2_GoToSellMenu >> 16;
    tCallbackLo = (u32)CB2_GoToSellMenu;
    gTasks[taskId].func = Task_GoToBuyOrSellMenu;
    FadeScreen(FADE_TO_BLACK, 0);
}

void CB2_ExitSellMenu(void)
{
    gFieldCallback = MapPostLoadHook_ReturnToShopMenu;
    SetMainCallback2(CB2_ReturnToField);
}

static void DetachMartItemList(void)
{
    // Player-shop buy temp buffer may still be pointed at by sMartInfo; wipe
    // before PlayerShop_ClearState() frees it (dangling UAF on quit).
    sMartInfo.itemList = sShopItemsListDummy;
    sMartInfo.itemCount = 0;
}

static void Task_FinishShopQuit(u8 taskId)
{
    if (gTasks[taskId].data[0]++ == 0)
    {
        PlaySE(SE_SELECT);
        return;
    }

    UnlockPlayerFieldControls();
    DestroyTask(taskId);
    if (sMartInfo.callback)
        sMartInfo.callback();
}

static void Task_HandleShopMenuQuit(u8 taskId)
{
    Shop_RemoveMenuWindow();
    ClearDialogWindowAndFrame(0, TRUE);

    DetachMartItemList();
    PlayerShop_ClearState();
    TryPutSmartShopperOnAir();

    // Defer SE + ScriptContext_Enable one frame so we are not inside RunTasks
    // re-entrancy with sound + script on the same task that just drew windows.
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].func = Task_FinishShopQuit;
}

static void Task_GoToBuyOrSellMenu(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        SetMainCallback2((MainCallback)((u16)tCallbackHi << 16 | (u16)tCallbackLo));
    }
}

static void MapPostLoadHook_ReturnToShopMenu(void)
{
    FadeInFromBlack();
    CreateTask(Task_ReturnToShopMenu, 8);
}

static void Task_ReturnToShopMenu(u8 taskId)
{
    if (IsWeatherNotFadingIn() == TRUE)
    {
        if (sMartInfo.martType == MART_TYPE_DECOR2)
            DisplayItemMessageOnField(taskId, gText_CanIHelpWithAnythingElse, ShowShopMenuAfterExitingBuyOrSellMenu);
        else
            DisplayItemMessageOnField(taskId, gText_AnythingElseICanHelp, ShowShopMenuAfterExitingBuyOrSellMenu);
    }
}

static void ShowShopMenuAfterExitingBuyOrSellMenu(u8 taskId)
{
    DetachMartItemList();
    PlayerShop_OnReturnedFromBuyOrSell();
    CreateShopMenu(sMartInfo.martType);
    DestroyTask(taskId);
}

static void CB2_BuyMenu(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_BuyMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_InitBuyMenu(void)
{
    u8 taskId;

    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        CpuFastFill(0, (void *)OAM, OAM_SIZE);
        ScanlineEffect_Stop();
        ResetTempTileDataBuffers();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        ResetSpriteData();
        ResetTasks();
        ClearScheduledBgCopiesToVram();
        // Do not CleanupOverworld / FreeAllWindowBuffers here. Freeing the
        // field maps while an interrupt can still touch them jumps into
        // gRfuFixed->fastCopyPtr (IWRAM 0300443c) and sticks there.
        sShopData = AllocZeroed(sizeof(struct ShopData));
        if (sShopData == NULL)
        {
            gFieldCallback = MapPostLoadHook_ReturnToShopMenu;
            SetMainCallback2(CB2_ReturnToField);
            return;
        }
        sShopData->scrollIndicatorsTaskId = TASK_NONE;
        sShopData->itemSpriteIds[0] = SPRITE_NONE;
        sShopData->itemSpriteIds[1] = SPRITE_NONE;
        sShopData->hintSpriteIds[0] = SPRITE_NONE;
        sShopData->hintSpriteIds[1] = SPRITE_NONE;
        sShopData->hintSpriteIds[2] = SPRITE_NONE;
        sShopData->hintSpriteIds[3] = SPRITE_NONE;
        if (sMartInfo.martType == MART_TYPE_NORMAL && !PlayerShop_IsBuyListActive())
            TryBuildDynamicShopItemList(&sMartInfo.itemList, &sMartInfo.itemCount);
        if (PlayerShop_IsBuyListActive() && PlayerShop_GetBuyPage() != PSHOP_BUY_PAGE_ITEMS)
            BuyMenuBuildCatalogList();
        else
            BuyMenuBuildListMenuTemplate();
        if (sListMenuItems == NULL || sItemNames == NULL)
        {
            Free(sShopData);
            sShopData = NULL;
            gFieldCallback = MapPostLoadHook_ReturnToShopMenu;
            SetMainCallback2(CB2_ReturnToField);
            return;
        }
        BuyMenuInitBgs();
        FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 0x20, 0x20);
        FillBgTilemapBufferRect_Palette0(1, 0, 0, 0, 0x20, 0x20);
        FillBgTilemapBufferRect_Palette0(2, 0, 0, 0, 0x20, 0x20);
        FillBgTilemapBufferRect_Palette0(3, 0, 0, 0, 0x20, 0x20);
        BuyMenuInitWindows();
        BuyMenuDecompressBgGraphics();
        gMain.state++;
        break;
    case 1:
        if (!FreeTempTileDataBuffersIfPossible())
            gMain.state++;
        break;
    default:
        BuyMenuDrawGraphics();
        BuyMenuAddScrollIndicatorArrows();
        taskId = CreateTask(Task_BuyMenu, 8);
        gTasks[taskId].tListTaskId = ListMenuInit(&gMultiuseListMenuTemplate, 0, 0);
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_BuyMenu);
        SetMainCallback2(CB2_BuyMenu);
        break;
    }
}

static void BuyMenuFreeMemory(void)
{
    u32 i;

    // Only the dynamic builder's heap copy may be freed. The category page
    // points itemList at a static dummy. Freeing that corrupts the heap:
    // black screen on this exit, title reset on the next shop.
    if (sMartInfo.martType == MART_TYPE_NORMAL
        && !PlayerShop_IsBuyListActive()
        && !PlayerShop_IsBuyItemList(sMartInfo.itemList)
        && sMartInfo.itemList != sShopItemsListDummy)
        TryFreeDynamicShopItemList(&sMartInfo.itemList);

    // Drop GPU refs before freeing sShopData tilemaps / window BG0 buffer.
    for (i = 0; i < NUM_BACKGROUNDS; i++)
        SetBgTilemapBuffer(i, NULL);

    FreeAllWindowBuffers();
    Free(sShopData);
    sShopData = NULL;
    Free(sListMenuItems);
    sListMenuItems = NULL;
    Free(sItemNames);
    sItemNames = NULL;
}

static void BuyMenuBuildListMenuTemplate(void)
{
    u16 i;

    sListMenuItems = Alloc((sMartInfo.itemCount + 1) * sizeof(*sListMenuItems));
    sItemNames = Alloc((sMartInfo.itemCount + 1) * sizeof(*sItemNames));
    if (sListMenuItems == NULL || sItemNames == NULL)
    {
        Free(sListMenuItems);
        Free(sItemNames);
        sListMenuItems = NULL;
        sItemNames = NULL;
        return;
    }
    for (i = 0; i < sMartInfo.itemCount; i++)
        BuyMenuSetListEntry(&sListMenuItems[i], sMartInfo.itemList[i], sItemNames[i]);

    StringCopy(sItemNames[i], gText_Cancel2);
    sListMenuItems[i].name = sItemNames[i];
    sListMenuItems[i].id = LIST_CANCEL;

    gMultiuseListMenuTemplate = sShopBuyMenuListTemplate;
    gMultiuseListMenuTemplate.items = sListMenuItems;
    gMultiuseListMenuTemplate.totalItems = sMartInfo.itemCount + 1;
    if (gMultiuseListMenuTemplate.totalItems > MAX_ITEMS_SHOWN)
        gMultiuseListMenuTemplate.maxShowed = MAX_ITEMS_SHOWN;
    else
        gMultiuseListMenuTemplate.maxShowed = gMultiuseListMenuTemplate.totalItems;

    sShopData->itemsShowed = gMultiuseListMenuTemplate.maxShowed;
}

static void BuyMenuSetListEntry(struct ListMenuItem *menuItem, enum Item item, u8 *name)
{
    if (sMartInfo.martType == MART_TYPE_NORMAL)
        CopyItemName(item, name);
    else
        StringCopy(name, gDecorations[item].name);

    menuItem->name = name;
    menuItem->id = item;
}

#define SHOP_TM_DESC_WRAP_CHARS 24
#define SHOP_TM_DESC_PRINT_X    0
#define SHOP_TM_DESC_MAX_PIXELS (14 * 8)

static EWRAM_DATA u8 sShopTmDescFlat[128] = {0};
static EWRAM_DATA u8 sShopTmDescWrapped[160] = {0};

static const u8 sShopTmDesc_Psybeam[] = _(
    "TM016: Fires a peculiar\n"
    "ray that may confuse\n"
    "the foe.");
static const u8 sShopTmDesc_FireSpin[] = _(
    "TM024: Traps the foe in\n"
    "a ring of fire for\n"
    "4 or 5 turns.");
static const u8 sShopTmDesc_SeedBomb[] = _(
    "TM071: A barrage of hard\n"
    "seeds is fired at\n"
    "the foe.");
static const u8 sShopTmDesc_ToxicSpikes[] = _(
    "TM091: Sets spikes that\n"
    "poison a foe\n"
    "switching in.");
static const u8 sShopTmDesc_FocusPunch[] = _(
    "Powerful, but fails if\n"
    "the user is hit\n"
    "by the foe.");
static const u8 sShopTmDesc_ShadowBall[] = _(
    "Hurls a dark lump at the\n"
    "foe. It may lower\n"
    "Sp. Def.");
static const u8 sShopTmDesc_Torment[] = _(
    "Prevents the foe from\n"
    "using the same move\n"
    "in a row.");

static bool32 IsShopTmItem(enum Item item)
{
    return item >= ITEM_TM01 && item <= ITEM_TM100;
}

static void FlattenShopTmDescription(u8 *dst, const u8 *src)
{
    u32 dstLen = 0;
    bool32 pendingSpace = FALSE;

    while (*src != EOS && dstLen < sizeof(sShopTmDescFlat) - 1)
    {
        if (*src == CHAR_NEWLINE || *src == CHAR_PROMPT_SCROLL)
        {
            // A hyphen at a line end is a wrap hyphen, so rejoin the word.
            if (dstLen == 0 || dst[dstLen - 1] != CHAR_HYPHEN)
                pendingSpace = TRUE;
            src++;
            continue;
        }

        if (pendingSpace && dstLen != 0 && dst[dstLen - 1] != CHAR_SPACE)
            dst[dstLen++] = CHAR_SPACE;
        pendingSpace = FALSE;

        if (*src != CHAR_SPACE || dstLen == 0 || dst[dstLen - 1] != CHAR_SPACE)
            dst[dstLen++] = *src;
        src++;
    }

    dst[dstLen] = EOS;
}

static void AppendShopTmLine(u8 *dst, u32 *dstLen, const u8 *line, bool32 addNewline)
{
    while (*line != EOS && *dstLen < sizeof(sShopTmDescWrapped) - 2)
        dst[(*dstLen)++] = *line++;
    if (addNewline && *dstLen < sizeof(sShopTmDescWrapped) - 1)
        dst[(*dstLen)++] = CHAR_NEWLINE;
    dst[*dstLen] = EOS;
}

static void WrapShopTmDescription(u8 *dst, const u8 *src)
{
    u8 line[32];
    u8 word[32];
    u8 candidate[40];
    u32 lineLen = 0;
    u32 dstLen = 0;
    const u8 *cursor = src;

    dst[0] = EOS;
    line[0] = EOS;

    while (*cursor != EOS)
    {
        u32 wordLen = 0;
        u32 candidateLen;

        while (*cursor == CHAR_SPACE)
            cursor++;
        if (*cursor == EOS)
            break;

        while (*cursor != EOS && *cursor != CHAR_SPACE && wordLen < sizeof(word) - 1)
            word[wordLen++] = *cursor++;
        word[wordLen] = EOS;

        if (lineLen == 0)
        {
            StringCopy(line, word);
            lineLen = wordLen;
            continue;
        }

        candidateLen = lineLen + 1 + wordLen;
        StringCopy(candidate, line);
        candidate[lineLen] = CHAR_SPACE;
        StringCopy(candidate + lineLen + 1, word);

        if (candidateLen <= SHOP_TM_DESC_WRAP_CHARS
         && GetStringWidth(FONT_NARROW, candidate, 0) <= SHOP_TM_DESC_MAX_PIXELS)
        {
            StringCopy(line, candidate);
            lineLen = candidateLen;
        }
        else
        {
            AppendShopTmLine(dst, &dstLen, line, TRUE);
            StringCopy(line, word);
            lineLen = wordLen;
        }
    }

    if (lineLen != 0)
        AppendShopTmLine(dst, &dstLen, line, FALSE);
}

static const u8 *GetShopTmFixedDescription(enum Item item)
{
    if (IsPlayerLevelSystemActive())
    {
        switch (item)
        {
        case ITEM_TM16:
            return sShopTmDesc_Psybeam;
        case ITEM_TM24:
            return sShopTmDesc_FireSpin;
        case ITEM_TM71:
            return sShopTmDesc_SeedBomb;
        case ITEM_TM91:
            return sShopTmDesc_ToxicSpikes;
        default:
            return NULL;
        }
    }

    switch (item)
    {
    case ITEM_TM_FOCUS_PUNCH:
        return sShopTmDesc_FocusPunch;
    case ITEM_TM_SHADOW_BALL:
        return sShopTmDesc_ShadowBall;
    case ITEM_TM_TORMENT:
        return sShopTmDesc_Torment;
    default:
        return NULL;
    }
}

static const u8 *BuildShopTmDescription(enum Item item)
{
    const u8 *fixed = GetShopTmFixedDescription(item);
    u8 number[4];

    if (fixed != NULL)
        return fixed;

    if (IsPlayerLevelSystemActive() && IsPlayerLevelTmItem(item))
    {
        static const u8 sText_TM[] = _("TM");
        static const u8 sText_ColonSpace[] = _(": ");

        ConvertIntToDecimalStringN(number, GetPlayerLevelTmNumber(item), STR_CONV_MODE_LEFT_ALIGN, 3);
        StringCopy(sShopTmDescFlat, sText_TM);
        StringAppend(sShopTmDescFlat, number);
        StringAppend(sShopTmDescFlat, sText_ColonSpace);
        StringAppend(sShopTmDescFlat, GetMoveDescription(GetPlayerLevelTmMove(item)));
        FlattenShopTmDescription(sShopTmDescWrapped, sShopTmDescFlat);
        StringCopy(sShopTmDescFlat, sShopTmDescWrapped);
    }
    else
    {
        FlattenShopTmDescription(sShopTmDescFlat, GetItemDescription(item));
    }

    WrapShopTmDescription(sShopTmDescWrapped, sShopTmDescFlat);
    return sShopTmDescWrapped;
}

static void BuyMenuPrintItemDescriptionAndShowItemIcon(s32 item, bool8 onInit, struct ListMenu *list)
{
    const u8 *description;

    if (PlayerShop_IsBuyListActive() && PlayerShop_GetBuyPage() != PSHOP_BUY_PAGE_ITEMS)
    {
        if (onInit != TRUE)
            PlaySE(SE_SELECT);
        BuyMenuRemoveItemIcon(ITEM_NONE, 0);
        BuyMenuRemoveItemIcon(ITEM_NONE, 1);
        ClearWindowTilemap(WIN_QUANTITY_IN_BAG);
        ClearWindowTilemap(WIN_QUANTITY_PRICE);
        if (item == LIST_CANCEL)
            description = sText_PlayerShopCancelDesc;
        else
            description = PlayerShop_GetMenuDescription(item);
        PutWindowTilemap(WIN_ITEM_DESCRIPTION);
        FillWindowPixelBuffer(WIN_ITEM_DESCRIPTION, PIXEL_FILL(0));
        BuyMenuPrint(WIN_ITEM_DESCRIPTION, description, 3, 1, 0, COLORID_NORMAL);
        // List tilemap last, so nothing in this pass covers the names.
        PutWindowTilemap(WIN_ITEM_LIST);
        ScheduleBgCopyTilemapToVram(0);
        return;
    }

    PutWindowTilemap(WIN_ITEM_DESCRIPTION);
    if (onInit != TRUE)
        PlaySE(SE_SELECT);

    if (item != LIST_CANCEL)
        BuyMenuAddItemIcon(item, sShopData->iconSlot);
    else
        BuyMenuAddItemIcon(ITEM_LIST_END, sShopData->iconSlot);

    BuyMenuRemoveItemIcon(item, sShopData->iconSlot ^ 1);
    sShopData->iconSlot ^= 1;
    if (item != LIST_CANCEL)
    {
        if (sMartInfo.martType == MART_TYPE_NORMAL)
            description = GetItemDescription(item);
        else
            description = gDecorations[item].description;
    }
    else
    {
        description = gText_QuitShopping;
    }

    FillWindowPixelBuffer(WIN_ITEM_DESCRIPTION, PIXEL_FILL(0));
    // Shop TM descriptions wrap after 24 characters, and sooner if a line
    // would pass the right edge of the description box.
    if (item != LIST_CANCEL
     && sMartInfo.martType == MART_TYPE_NORMAL
     && IsShopTmItem(item))
    {
        description = BuildShopTmDescription(item);
        BuyMenuPrint(WIN_ITEM_DESCRIPTION, description, SHOP_TM_DESC_PRINT_X, 1, 0, COLORID_NORMAL);
    }
    else
    {
        BuyMenuPrint(WIN_ITEM_DESCRIPTION, description, 3, 1, 0, COLORID_NORMAL);
    }
}

static void BuyMenuPrintPriceInList(u8 windowId, u32 itemId, u8 y)
{
    u8 x;

    if (PlayerShop_IsBuyListActive() && PlayerShop_GetBuyPage() != PSHOP_BUY_PAGE_ITEMS)
        return;

    if (itemId != LIST_CANCEL)
    {
        if (sMartInfo.martType == MART_TYPE_NORMAL)
        {
            ConvertIntToDecimalStringN(
                gStringVar1,
                GetDynamicItemPrice(itemId) >> IsPokeNewsActive(POKENEWS_SLATEPORT), // - NNNN1 - Pricing: "GetDynamicItemPrice" was "GetItemPrice"
                STR_CONV_MODE_LEFT_ALIGN,
                6);
        }
        else
        {
            ConvertIntToDecimalStringN(
                gStringVar1,
                gDecorations[itemId].price,
                STR_CONV_MODE_LEFT_ALIGN,
                6);
        }

        if (GetItemImportance(itemId) && (CheckBagHasItem(itemId, 1) || CheckPCHasItem(itemId, 1)))
            StringCopy(gStringVar4, gText_Owned);
        else
            StringExpandPlaceholders(gStringVar4, gText_PokedollarVar1);
        x = GetStringRightAlignXOffset(FONT_NARROW, gStringVar4, 120);
        AddTextPrinterParameterized4(windowId, FONT_NARROW, x, y, 0, 0, sShopBuyMenuTextColors[COLORID_ITEM_LIST], TEXT_SKIP_DRAW, gStringVar4);
    }
}

static void BuyMenuAddScrollIndicatorArrows(void)
{
    if (sShopData->scrollIndicatorsTaskId == TASK_NONE && sMartInfo.itemCount + 1 > MAX_ITEMS_SHOWN)
    {
        sShopData->scrollIndicatorsTaskId = AddScrollIndicatorArrowPairParameterized(
            SCROLL_ARROW_UP,
            // Right edge of the list. 172 sat on the name column and stayed
            // put while the text scrolled.
            224,
            12,
            148,
            sMartInfo.itemCount - (MAX_ITEMS_SHOWN - 1),
            TAG_SCROLL_ARROW,
            TAG_SCROLL_ARROW,
            &sShopData->scrollOffset);
    }
}

static void BuyMenuRemoveScrollIndicatorArrows(void)
{
    if (sShopData->scrollIndicatorsTaskId != TASK_NONE)
    {
        RemoveScrollIndicatorArrowPair(sShopData->scrollIndicatorsTaskId);
        sShopData->scrollIndicatorsTaskId = TASK_NONE;
    }
}

static void BuyMenuPrintCursor(u8 scrollIndicatorsTaskId, u8 colorSet)
{
    u8 y = ListMenuGetYCoordForPrintingArrowCursor(scrollIndicatorsTaskId);
    BuyMenuPrint(WIN_ITEM_LIST, gText_SelectorArrow2, 0, y, 0, colorSet);
}

static void BuyMenuAddItemIcon(enum Item item, u8 iconSlot)
{
    u8 spriteId;
    u8 *spriteIdPtr = &sShopData->itemSpriteIds[iconSlot];
    if (*spriteIdPtr != SPRITE_NONE)
        return;

    if (sMartInfo.martType == MART_TYPE_NORMAL || item == ITEM_LIST_END)
    {
        spriteId = AddItemIconSprite(iconSlot + TAG_ITEM_ICON_BASE, iconSlot + TAG_ITEM_ICON_BASE, item);
        if (spriteId != MAX_SPRITES)
        {
            *spriteIdPtr = spriteId;
            gSprites[spriteId].x2 = 24;
            gSprites[spriteId].y2 = 88;
        }
    }
    else
    {
        spriteId = AddDecorationIconObject(item, 20, 84, 1, iconSlot + TAG_ITEM_ICON_BASE, iconSlot + TAG_ITEM_ICON_BASE);
        if (spriteId != MAX_SPRITES)
            *spriteIdPtr = spriteId;
    }
}

static void BuyMenuRemoveItemIcon(enum Item item, u8 iconSlot)
{
    u8 *spriteIdPtr = &sShopData->itemSpriteIds[iconSlot];
    if (*spriteIdPtr == SPRITE_NONE)
        return;

    FreeSpriteTilesByTag(iconSlot + TAG_ITEM_ICON_BASE);
    FreeSpritePaletteByTag(iconSlot + TAG_ITEM_ICON_BASE);
    DestroySprite(&gSprites[*spriteIdPtr]);
    *spriteIdPtr = SPRITE_NONE;
}

static void BuyMenuInitBgs(void)
{
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sShopBuyMenuBgTemplates, ARRAY_COUNT(sShopBuyMenuBgTemplates));
    SetBgTilemapBuffer(1, sShopData->tilemapBuffers[1]);
    SetBgTilemapBuffer(2, sShopData->tilemapBuffers[3]);
    SetBgTilemapBuffer(3, sShopData->tilemapBuffers[2]);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, 0);
    SetGpuReg(REG_OFFSET_BG2HOFS, 0);
    SetGpuReg(REG_OFFSET_BG2VOFS, 0);
    SetGpuReg(REG_OFFSET_BG3HOFS, 0);
    SetGpuReg(REG_OFFSET_BG3VOFS, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);
}

static void BuyMenuDecompressBgGraphics(void)
{
    DecompressAndCopyTileDataToVram(1, gShopMenu_Gfx, 0x3A0, 0x3E3, 0);
    DecompressDataWithHeaderWram(gShopMenu_Tilemap, sShopData->tilemapBuffers[0]);
    LoadPalette(gShopMenu_Pal, BG_PLTT_ID(SHOP_MENU_PALETTE_ID), PLTT_SIZE_4BPP);
}

static void BuyMenuInitWindows(void)
{
    InitWindows(sShopBuyMenuWindowTemplates);
    DeactivateAllTextPrinters();
    LoadUserWindowBorderGfx(WIN_MONEY, 1, BG_PLTT_ID(13));
    LoadMessageBoxGfx(WIN_MONEY, 0xA, BG_PLTT_ID(14));
    PutWindowTilemap(WIN_MONEY);
    PutWindowTilemap(WIN_ITEM_LIST);
    PutWindowTilemap(WIN_ITEM_DESCRIPTION);
}

static void BuyMenuPrint(u8 windowId, const u8 *text, u8 x, u8 y, s8 speed, u8 colorSet)
{
    AddTextPrinterParameterized4(windowId, FONT_NARROW, x, y, 0, 0, sShopBuyMenuTextColors[colorSet], speed, text);
}

static void BuyMenuDestroyPlayerShopHints(void)
{
    u32 i;

    if (sShopData == NULL)
        return;

    for (i = 0; i < ARRAY_COUNT(sShopData->hintSpriteIds); i++)
    {
        if (sShopData->hintSpriteIds[i] != SPRITE_NONE)
        {
            DestroySprite(&gSprites[sShopData->hintSpriteIds[i]]);
            sShopData->hintSpriteIds[i] = SPRITE_NONE;
        }
    }
    FreeSpriteTilesByTag(TAG_PSHOP_HINT);
    FreeSpritePaletteByTag(TAG_PSHOP_HINT_PAL);
    FreeSpritePaletteByTag(TAG_PSHOP_HINT_ICON_PAL);
}

static u8 BuyMenuCreateHintSprite(u16 x, u16 y, u16 tileOffset, u16 palTag, const u8 *text)
{
    // Foreground 2, shadow 3. Background 0 is transparent on a sprite.
    static const u8 colors[] = {0, 2, 3};
    u8 spriteId;

    spriteId = CreateSprite(&sPShopHintTemplate, x, y, 0);
    if (spriteId >= MAX_SPRITES)
        return SPRITE_NONE;

    gSprites[spriteId].oam.tileNum += tileOffset;
    gSprites[spriteId].oam.paletteNum = IndexOfSpritePaletteTag(palTag);
    // Do not chain into another sprite if a glyph runs past the edge.
    gSprites[spriteId].data[1] = SPRITE_NONE;
    AddSpriteTextPrinterParameterized4(spriteId, FONT_SMALL, 0, 0, 0, 0, colors, TEXT_SKIP_DRAW, text);
    return spriteId;
}

static void BuyMenuLoadHintPalettes(void)
{
    u32 i;
    struct SpritePalette iconPal;

    LoadSpritePalette(&sPShopHintPalette);
    for (i = 0; i < 16; i++)
        sPShopHintIconPal[i] = gStandardMenuPalette[i];
    // Icon pixels: 1 is the button face, 2 is the lettering. Swap them so
    // the button is dark and the letters are cream. The few pixels of the
    // B that use index 3 stay with the letter color.
    sPShopHintIconPal[1] = gStandardMenuPalette[2];
    sPShopHintIconPal[2] = gStandardMenuPalette[1];
    sPShopHintIconPal[3] = gStandardMenuPalette[1];
    iconPal.data = sPShopHintIconPal;
    iconPal.tag = TAG_PSHOP_HINT_ICON_PAL;
    LoadSpritePalette(&iconPal);
}

static void BuyMenuDrawPlayerShopHints(void)
{
    if (!PlayerShop_IsBuyListActive())
        return;

    BuyMenuDestroyPlayerShopHints();
    LoadSpriteSheet(&sPShopHintSheet);
    BuyMenuLoadHintPalettes();

    // 32x16 sprites are placed by their center. Top-left y is 26, 5px above
    // the previous 31. SELECT stays at x=7 and B stays at x=55. EXIT and BACK
    // sit 2px to the right of those icons (24px and 8px wide).
    sShopData->hintSpriteIds[0] = BuyMenuCreateHintSprite(7 + 16, 26 + 8, 0, TAG_PSHOP_HINT_ICON_PAL, sText_PlayerShopSelect);
    sShopData->hintSpriteIds[1] = BuyMenuCreateHintSprite(33 + 16, 26 + 8, PSHOP_HINT_TILES, TAG_PSHOP_HINT_PAL, sText_PlayerShopExitWord);
    // B and BACK are 3px right of the previous pair. The 2px gap between
    // the icon and the word stays.
    sShopData->hintSpriteIds[2] = BuyMenuCreateHintSprite(58 + 16, 26 + 8, PSHOP_HINT_TILES * 2, TAG_PSHOP_HINT_ICON_PAL, sText_PlayerShopB);
    sShopData->hintSpriteIds[3] = BuyMenuCreateHintSprite(68 + 16, 26 + 8, PSHOP_HINT_TILES * 3, TAG_PSHOP_HINT_PAL, sText_PlayerShopBackWord);
}

static void BuyMenuDisplayMessage(u8 taskId, const u8 *text, TaskFunc callback)
{
    DisplayMessageAndContinueTask(taskId, WIN_MESSAGE, 10, 14, FONT_NORMAL, GetPlayerTextSpeedDelay(), text, callback);
    ScheduleBgCopyTilemapToVram(0);
}

static void BuyMenuDrawGraphics(void)
{
    BuyMenuDrawMapGraphics();
    BuyMenuCopyMenuBgToBg1TilemapBuffer();
    AddMoneyLabelObject(19, 11);
    PrintMoneyAmountInMoneyBoxWithBorder(WIN_MONEY, 1, 13, GetMoney(&gSaveBlock1Ptr->money));
    // List text stays on BG0, above the money frame, including rows from the 4th down.
    PutWindowTilemap(WIN_ITEM_LIST);
    BuyMenuDrawPlayerShopHints();
    ScheduleBgCopyTilemapToVram(0);
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    ScheduleBgCopyTilemapToVram(3);
}

static void BuyMenuDrawMapGraphics(void)
{
    BuyMenuCollectObjectEventData();
    BuyMenuDrawObjectEvents();
    BuyMenuDrawMapBg();
}

static void BuyMenuDrawMapBg(void)
{
    s16 i, j;
    s16 x, y;
    const struct MapLayout *mapLayout;
    u16 metatile;
    u16 numMetatilesInPrimary;
    u8 metatileLayerType;

    mapLayout = gMapHeader.mapLayout;
    numMetatilesInPrimary = GetNumMetatilesInPrimary(mapLayout);
    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    x -= 4;
    y -= 4;

    for (j = 0; j < 10; j++)
    {
        for (i = 0; i < 15; i++)
        {
            metatile = MapGridGetMetatileIdAt(x + i, y + j);
            if (BuyMenuCheckForOverlapWithMenuBg(i, j) == TRUE)
                metatileLayerType = METATILE_LAYER_TYPE_NORMAL;
            else
                metatileLayerType = METATILE_LAYER_TYPE_COVERED;

            if (metatile < numMetatilesInPrimary)
                BuyMenuDrawMapMetatile(i, j, mapLayout->primaryTileset->metatiles + metatile * NUM_TILES_PER_METATILE, metatileLayerType);
            else
                BuyMenuDrawMapMetatile(i, j, mapLayout->secondaryTileset->metatiles + ((metatile - numMetatilesInPrimary) * NUM_TILES_PER_METATILE), metatileLayerType);
        }
    }
}

static bool32 IsMetatileLayerEmpty(const u16 *src)
{
    u32 i;
    for (i = 0; i < 4; i++)
    {
        if ((src[i] & 0x3FF) != 0)
            return FALSE;
    }
    return TRUE;
}

// Super Fire Red: triple-layer metatiles (bottom, middle, top). Buffers from bottom to top: [2], [3], [1].
// Where the menu covers the map only [2] and [3] are free, so the two layers in use go there.
static void BuyMenuDrawMapMetatile(s16 x, s16 y, const u16 *src, u8 metatileLayerType)
{
    u16 offset1 = x * 2;
    u16 offset2 = y * 64;

    if (metatileLayerType != METATILE_LAYER_TYPE_COVERED)
    {
        BuyMenuDrawMapMetatileLayer(sShopData->tilemapBuffers[2], offset1, offset2, src);
        BuyMenuDrawMapMetatileLayer(sShopData->tilemapBuffers[3], offset1, offset2, src + 4);
        BuyMenuDrawMapMetatileLayer(sShopData->tilemapBuffers[1], offset1, offset2, src + 8);
    }
    else if (IsMetatileLayerEmpty(src))
    {
        BuyMenuDrawMapMetatileLayer(sShopData->tilemapBuffers[2], offset1, offset2, src + 4);
        BuyMenuDrawMapMetatileLayer(sShopData->tilemapBuffers[3], offset1, offset2, src + 8);
    }
    else if (IsMetatileLayerEmpty(src + 4))
    {
        BuyMenuDrawMapMetatileLayer(sShopData->tilemapBuffers[2], offset1, offset2, src);
        BuyMenuDrawMapMetatileLayer(sShopData->tilemapBuffers[3], offset1, offset2, src + 8);
    }
    else
    {
        BuyMenuDrawMapMetatileLayer(sShopData->tilemapBuffers[2], offset1, offset2, src);
        BuyMenuDrawMapMetatileLayer(sShopData->tilemapBuffers[3], offset1, offset2, src + 4);
    }
}

static void BuyMenuDrawMapMetatileLayer(u16 *dest, s16 offset1, s16 offset2, const u16 *src)
{
    // This function draws a whole 2x2 metatile.
    dest[offset1 + offset2] = src[0]; // top left
    dest[offset1 + offset2 + 1] = src[1]; // top right
    dest[offset1 + offset2 + 32] = src[2]; // bottom left
    dest[offset1 + offset2 + 33] = src[3]; // bottom right
}

static void BuyMenuCollectObjectEventData(void)
{
    s16 facingX;
    s16 facingY;
    u8 y;
    u8 x;
    u8 numObjects = 0;

    GetXYCoordsOneStepInFrontOfPlayer(&facingX, &facingY);

    for (y = 0; y < OBJECT_EVENTS_COUNT; y++)
        sShopData->viewportObjects[y][OBJ_EVENT_ID] = OBJECT_EVENTS_COUNT;

    for (y = 0; y < 5; y++)
    {
        for (x = 0; x < 7; x++)
        {
            u8 objEventId = GetObjectEventIdByXY(facingX - 4 + x, facingY - 2 + y);

            // skip if invalid or an overworld Pokémon that is not following the player
            if (objEventId != OBJECT_EVENTS_COUNT && !(gObjectEvents[objEventId].active && gObjectEvents[objEventId].graphicsId & OBJ_EVENT_MON && gObjectEvents[objEventId].localId != OBJ_EVENT_ID_FOLLOWER))
            {
                sShopData->viewportObjects[numObjects][OBJ_EVENT_ID] = objEventId;
                sShopData->viewportObjects[numObjects][X_COORD] = x;
                sShopData->viewportObjects[numObjects][Y_COORD] = y;
                sShopData->viewportObjects[numObjects][LAYER_TYPE] = MapGridGetMetatileLayerTypeAt(facingX - 4 + x, facingY - 2 + y);

                switch (gObjectEvents[objEventId].facingDirection)
                {
                case DIR_SOUTH:
                    sShopData->viewportObjects[numObjects][ANIM_NUM] = ANIM_STD_FACE_SOUTH;
                    break;
                case DIR_NORTH:
                    sShopData->viewportObjects[numObjects][ANIM_NUM] = ANIM_STD_FACE_NORTH;
                    break;
                case DIR_WEST:
                    sShopData->viewportObjects[numObjects][ANIM_NUM] = ANIM_STD_FACE_WEST;
                    break;
                case DIR_EAST:
                default:
                    sShopData->viewportObjects[numObjects][ANIM_NUM] = ANIM_STD_FACE_EAST;
                    break;
                }
                numObjects++;
            }
        }
    }
}

static void BuyMenuDrawObjectEvents(void)
{
    u8 i;
    u8 spriteId;
    const struct ObjectEventGraphicsInfo *graphicsInfo;
    u8 weatherTemp = gWeatherPtr->palProcessingState;

    // This function runs during fadeout, so the weather palette processing state must be temporarily changed,
    // so that time-blending will work properly
    if (weatherTemp == WEATHER_PAL_STATE_SCREEN_FADING_OUT)
        gWeatherPtr->palProcessingState = WEATHER_PAL_STATE_IDLE;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (sShopData->viewportObjects[i][OBJ_EVENT_ID] == OBJECT_EVENTS_COUNT)
            continue;

        graphicsInfo = GetObjectEventGraphicsInfo(gObjectEvents[sShopData->viewportObjects[i][OBJ_EVENT_ID]].graphicsId);

        spriteId = CreateObjectGraphicsSprite(
            gObjectEvents[sShopData->viewportObjects[i][OBJ_EVENT_ID]].graphicsId,
            SpriteCallbackDummy,
            (u16)sShopData->viewportObjects[i][X_COORD] * 16 + 8,
            (u16)sShopData->viewportObjects[i][Y_COORD] * 16 + 48 - graphicsInfo->height / 2,
            2);
        if (spriteId >= MAX_SPRITES)
            continue;

        // Field sprites, including the clipped subsprite set, were still
        // drawing on top of the list. Priority 3 and no subsprites puts
        // them behind every background, so the list text stays on top.
        // The shop graphic itself is a background and is unchanged.
        gSprites[spriteId].oam.priority = 3;
        gSprites[spriteId].subspriteMode = SUBSPRITES_OFF;

        StartSpriteAnim(&gSprites[spriteId], sShopData->viewportObjects[i][ANIM_NUM]);
    }

    gWeatherPtr->palProcessingState = weatherTemp; // restore weather state
    CpuFastCopy(gPlttBufferFaded + 16*16, gPlttBufferUnfaded + 16*16, PLTT_BUFFER_SIZE);
}

static void BuyMenuCopyMenuBgToBg1TilemapBuffer(void)
{
    s16 i;
    u16 *dest = sShopData->tilemapBuffers[1];
    const u16 *src = sShopData->tilemapBuffers[0];

    for (i = 0; i < 1024; i++)
    {
        if (src[i] != 0)
            dest[i] = src[i] + ((SHOP_MENU_PALETTE_ID << 12) | 0x3E3);
    }
}

static bool8 BuyMenuCheckForOverlapWithMenuBg(int x, int y)
{
    const u16 *metatile = sShopData->tilemapBuffers[0];
    int offset1 = x * 2;
    int offset2 = y * 64;

    if (metatile[offset2 + offset1] == 0 &&
        metatile[offset2 + offset1 + 32] == 0 &&
        metatile[offset2 + offset1 + 1] == 0 &&
        metatile[offset2 + offset1 + 33] == 0)
        return TRUE;

    return FALSE;
}

static void BuyMenuClampListPos(u16 *scroll, u16 *row)
{
    u16 total = gMultiuseListMenuTemplate.totalItems;
    u16 shown = gMultiuseListMenuTemplate.maxShowed;

    if (total == 0 || shown == 0)
    {
        *scroll = 0;
        *row = 0;
        return;
    }

    if (*row >= shown)
        *row = shown - 1;
    if (*scroll >= total)
        *scroll = total - 1;
    if (*scroll + *row >= total)
    {
        if (total > *row)
            *scroll = total - *row - 1;
        else
        {
            *scroll = 0;
            *row = total - 1;
        }
    }
}

static void BuyMenuBuildCatalogList(void)
{
    u16 ids[16];
    u8 count;
    u16 i;

    count = PlayerShop_CopyPageEntries(NULL, 0, ids, ARRAY_COUNT(ids));
    if (count == 0)
        return;
    sMartInfo.itemList = sShopItemsListDummy;
    sMartInfo.itemCount = count;

    sListMenuItems = Alloc((count + 1) * sizeof(*sListMenuItems));
    sItemNames = Alloc((count + 1) * sizeof(*sItemNames));
    if (sListMenuItems == NULL || sItemNames == NULL)
    {
        Free(sListMenuItems);
        Free(sItemNames);
        sListMenuItems = NULL;
        sItemNames = NULL;
        return;
    }

    PlayerShop_CopyPageEntries((u8 *)sItemNames, sizeof(*sItemNames), ids, count);
    for (i = 0; i < count; i++)
    {
        sListMenuItems[i].name = sItemNames[i];
        sListMenuItems[i].id = ids[i];
    }

    StringCopy(sItemNames[i], gText_Cancel2);
    sListMenuItems[i].name = sItemNames[i];
    sListMenuItems[i].id = LIST_CANCEL;

    gMultiuseListMenuTemplate = sShopBuyMenuListTemplate;
    gMultiuseListMenuTemplate.items = sListMenuItems;
    gMultiuseListMenuTemplate.totalItems = count + 1;
    if (gMultiuseListMenuTemplate.totalItems > MAX_ITEMS_SHOWN)
        gMultiuseListMenuTemplate.maxShowed = MAX_ITEMS_SHOWN;
    else
        gMultiuseListMenuTemplate.maxShowed = gMultiuseListMenuTemplate.totalItems;

    sShopData->itemsShowed = gMultiuseListMenuTemplate.maxShowed;
}

static void BuyMenuReloadPlayerShopPage(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u16 scroll;
    u16 row;
    u8 page;

    BuyMenuRemoveScrollIndicatorArrows();
    if (tListTaskId != TASK_NONE)
    {
        DestroyListMenuTask(tListTaskId, NULL, NULL);
        tListTaskId = TASK_NONE;
    }

    Free(sListMenuItems);
    sListMenuItems = NULL;
    Free(sItemNames);
    sItemNames = NULL;

    page = PlayerShop_GetBuyPage();
    if (page == PSHOP_BUY_PAGE_ITEMS)
    {
        const u16 *items = PlayerShop_GetItemList();

        if (items == NULL || items[0] == ITEM_NONE)
        {
            PlayerShop_AbandonToClerk();
            ExitBuyMenu(taskId);
            return;
        }
        SetShopItemsForSale(items);
        BuyMenuBuildListMenuTemplate();
    }
    else
    {
        if (PlayerShop_IsBuyItemList(sMartInfo.itemList))
        {
            sMartInfo.itemList = sShopItemsListDummy;
            sMartInfo.itemCount = 0;
            PlayerShop_FreeBuyItemList();
        }
        BuyMenuBuildCatalogList();
    }

    if (sListMenuItems == NULL || sItemNames == NULL)
    {
        PlayerShop_AbandonToClerk();
        ExitBuyMenu(taskId);
        return;
    }

    PlayerShop_GetListPos(&scroll, &row);
    BuyMenuClampListPos(&scroll, &row);
    sShopData->scrollOffset = scroll;
    sShopData->selectedRow = row;
    tListTaskId = ListMenuInit(&gMultiuseListMenuTemplate, scroll, row);
    BuyMenuAddScrollIndicatorArrows();
    ScheduleBgCopyTilemapToVram(0);
}

static void Task_BuyMenu(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!gPaletteFade.active)
    {
        s32 itemId;

        if (PlayerShop_IsBuyListActive() && JOY_NEW(SELECT_BUTTON))
        {
            PlaySE(SE_SELECT);
            ExitBuyMenu(taskId);
            return;
        }

        itemId = ListMenu_ProcessInput(tListTaskId);
        ListMenuGetScrollAndRow(tListTaskId, &sShopData->scrollOffset, &sShopData->selectedRow);

        if (PlayerShop_IsBuyListActive()
            && itemId != LIST_NOTHING_CHOSEN
            && (itemId == LIST_CANCEL || PlayerShop_GetBuyPage() != PSHOP_BUY_PAGE_ITEMS))
        {
            u8 action;

            PlaySE(SE_SELECT);
            PlayerShop_RememberListPos(sShopData->scrollOffset, sShopData->selectedRow);
            if (itemId == LIST_CANCEL)
                action = PlayerShop_OnBuyCancel();
            else
                action = PlayerShop_OnBuyChoose(itemId);

            if (action == PSHOP_BUY_REBUILD)
                BuyMenuReloadPlayerShopPage(taskId);
            else if (action == PSHOP_BUY_EXIT)
                PlayerShop_LeaveToField(taskId);
            else if (action == PSHOP_BUY_TO_CLERK)
                ExitBuyMenu(taskId);
            return;
        }

        switch (itemId)
        {
        case LIST_NOTHING_CHOSEN:
            break;
        case LIST_CANCEL:
            PlaySE(SE_SELECT);
            ExitBuyMenu(taskId);
            break;
        default:
            PlaySE(SE_SELECT);
            tItemId = itemId;
            ClearWindowTilemap(WIN_ITEM_DESCRIPTION);
            BuyMenuRemoveScrollIndicatorArrows();
            BuyMenuPrintCursor(tListTaskId, COLORID_GRAY_CURSOR);

            if (sMartInfo.martType == MART_TYPE_NORMAL)
                sShopData->totalCost = (GetDynamicItemPrice(itemId) >> IsPokeNewsActive(POKENEWS_SLATEPORT));
            else
                sShopData->totalCost = gDecorations[itemId].price;

            if (GetItemImportance(itemId) && (CheckBagHasItem(itemId, 1) || CheckPCHasItem(itemId, 1)))
                BuyMenuDisplayMessage(taskId, gText_ThatItemIsSoldOut, BuyMenuReturnToItemList);
            else if (!IsEnoughMoney(&gSaveBlock1Ptr->money, sShopData->totalCost))
            {
                BuyMenuDisplayMessage(taskId, gText_YouDontHaveMoney, BuyMenuReturnToItemList);
            }
            else
            {
                if (sMartInfo.martType == MART_TYPE_NORMAL)
                {
                    CopyItemName(itemId, gStringVar1);
                    if (GetItemImportance(itemId))
                    {
                        ConvertIntToDecimalStringN(gStringVar2, sShopData->totalCost, STR_CONV_MODE_LEFT_ALIGN, 6);
                        StringExpandPlaceholders(gStringVar4, gText_YouWantedVar1ThatllBeVar2);
                        tItemCount = 1;
                        sShopData->totalCost = (GetDynamicItemPrice(tItemId) >> IsPokeNewsActive(POKENEWS_SLATEPORT)) * tItemCount;
                        BuyMenuDisplayMessage(taskId, gStringVar4, BuyMenuConfirmPurchase);
                    }
                    else if (GetItemPocket(itemId) == POCKET_TM_HM)
                    {
                        StringCopy(gStringVar2, GetMoveName(ItemIdToBattleMoveId(itemId)));
                        BuyMenuDisplayMessage(taskId, gText_Var1CertainlyHowMany2, Task_BuyHowManyDialogueInit);
                    }
                    else
                    {
                        BuyMenuDisplayMessage(taskId, gText_Var1CertainlyHowMany, Task_BuyHowManyDialogueInit);
                    }
                }
                else
                {
                    StringCopy(gStringVar1, gDecorations[itemId].name);
                    ConvertIntToDecimalStringN(gStringVar2, sShopData->totalCost, STR_CONV_MODE_LEFT_ALIGN, MAX_MONEY_DIGITS);

                    if (sMartInfo.martType == MART_TYPE_DECOR)
                        StringExpandPlaceholders(gStringVar4, gText_Var1IsItThatllBeVar2);
                    else // MART_TYPE_DECOR2
                        StringExpandPlaceholders(gStringVar4, gText_YouWantedVar1ThatllBeVar2);

                    BuyMenuDisplayMessage(taskId, gStringVar4, BuyMenuConfirmPurchase);
                }
            }
            break;
        }
    }
}

static void Task_BuyHowManyDialogueInit(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    u16 quantityInBag = CountTotalItemQuantityInBag(tItemId);
    u16 maxQuantity;

    DrawStdFrameWithCustomTileAndPalette(WIN_QUANTITY_IN_BAG, FALSE, 1, 13);
    ConvertIntToDecimalStringN(gStringVar1, quantityInBag, STR_CONV_MODE_RIGHT_ALIGN, MAX_ITEM_DIGITS + 1);
    StringExpandPlaceholders(gStringVar4, gText_InBagVar1);
    BuyMenuPrint(WIN_QUANTITY_IN_BAG, gStringVar4, 0, 1, 0, COLORID_NORMAL);
    tItemCount = 1;
    DrawStdFrameWithCustomTileAndPalette(WIN_QUANTITY_PRICE, FALSE, 1, 13);
    BuyMenuPrintItemQuantityAndPrice(taskId);
    ScheduleBgCopyTilemapToVram(0);

    // Avoid division by zero in-case something costs 0 pokedollars.
    if (sShopData->totalCost == 0)
        maxQuantity = MAX_BAG_ITEM_CAPACITY;
    else
        maxQuantity = GetMoney(&gSaveBlock1Ptr->money) / sShopData->totalCost;

    if (maxQuantity > MAX_BAG_ITEM_CAPACITY)
        sShopData->maxQuantity = MAX_BAG_ITEM_CAPACITY;
    else
        sShopData->maxQuantity = maxQuantity;

    gTasks[taskId].func = Task_BuyHowManyDialogueHandleInput;
}

static void Task_BuyHowManyDialogueHandleInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (AdjustQuantityAccordingToDPadInput(&tItemCount, sShopData->maxQuantity) == TRUE)
    {
        sShopData->totalCost = (GetDynamicItemPrice(tItemId) >> IsPokeNewsActive(POKENEWS_SLATEPORT)) * tItemCount;
        BuyMenuPrintItemQuantityAndPrice(taskId);
    }
    else
    {
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            ClearStdWindowAndFrameToTransparent(WIN_QUANTITY_PRICE, FALSE);
            ClearStdWindowAndFrameToTransparent(WIN_QUANTITY_IN_BAG, FALSE);
            ClearWindowTilemap(WIN_QUANTITY_PRICE);
            ClearWindowTilemap(WIN_QUANTITY_IN_BAG);
            PutWindowTilemap(WIN_ITEM_LIST);
            CopyItemName(tItemId, gStringVar1);
            ConvertIntToDecimalStringN(gStringVar2, tItemCount, STR_CONV_MODE_LEFT_ALIGN, MAX_ITEM_DIGITS);
            ConvertIntToDecimalStringN(gStringVar3, sShopData->totalCost, STR_CONV_MODE_LEFT_ALIGN, MAX_MONEY_DIGITS);
            BuyMenuDisplayMessage(taskId, gText_Var1AndYouWantedVar2, BuyMenuConfirmPurchase);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            ClearStdWindowAndFrameToTransparent(WIN_QUANTITY_PRICE, FALSE);
            ClearStdWindowAndFrameToTransparent(WIN_QUANTITY_IN_BAG, FALSE);
            ClearWindowTilemap(WIN_QUANTITY_PRICE);
            ClearWindowTilemap(WIN_QUANTITY_IN_BAG);
            BuyMenuReturnToItemList(taskId);
        }
    }
}

static void BuyMenuConfirmPurchase(u8 taskId)
{
    CreateYesNoMenuWithCallbacks(taskId, &sShopBuyMenuYesNoWindowTemplates, 1, 0, 0, 1, 13, &sShopPurchaseYesNoFuncs);
}

static void BuyMenuTryMakePurchase(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    PutWindowTilemap(WIN_ITEM_LIST);

    if (sMartInfo.martType == MART_TYPE_NORMAL)
    {
        if (AddBagItem(tItemId, tItemCount) == TRUE)
        {
            GetSetItemObtained(tItemId, FLAG_SET_ITEM_OBTAINED);
            RecordItemPurchase(taskId);
            BuyMenuDisplayMessage(taskId, gText_HereYouGoThankYou, BuyMenuSubtractMoney);
        }
        else
        {
            BuyMenuDisplayMessage(taskId, gText_NoMoreRoomForThis, BuyMenuReturnToItemList);
        }
    }
    else
    {
        if (DecorationAdd(tItemId))
        {
            if (sMartInfo.martType == MART_TYPE_DECOR)
                BuyMenuDisplayMessage(taskId, gText_ThankYouIllSendItHome, BuyMenuSubtractMoney);
            else // MART_TYPE_DECOR2
                BuyMenuDisplayMessage(taskId, gText_ThanksIllSendItHome, BuyMenuSubtractMoney);
        }
        else
        {
            BuyMenuDisplayMessage(taskId, gText_SpaceForVar1Full, BuyMenuReturnToItemList);
        }
    }
}

static void BuyMenuSubtractMoney(u8 taskId)
{
    IncrementGameStat(GAME_STAT_SHOPPED);
    RemoveMoney(&gSaveBlock1Ptr->money, sShopData->totalCost);
    PlaySE(SE_SHOP);
    PrintMoneyAmountInMoneyBox(WIN_MONEY, GetMoney(&gSaveBlock1Ptr->money), 0);

    if (sMartInfo.martType == MART_TYPE_NORMAL)
        gTasks[taskId].func = Task_ReturnToItemListAfterItemPurchase;
    else
        gTasks[taskId].func = Task_ReturnToItemListAfterDecorationPurchase;
}

static void Task_ReturnToItemListAfterItemPurchase(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        u16 premierBallsToAdd = tItemCount / 10;
        if (premierBallsToAdd >= 1
         && ((I_PREMIER_BALL_BONUS <= GEN_7 && tItemId == ITEM_POKE_BALL)
          || (I_PREMIER_BALL_BONUS >= GEN_8 && (GetItemPocket(tItemId) == POCKET_POKE_BALLS))))
        {
            u32 spaceAvailable = GetFreeSpaceForItemInBag(ITEM_PREMIER_BALL);
            if (spaceAvailable < premierBallsToAdd)
                premierBallsToAdd = spaceAvailable;
        }
        else
        {
            premierBallsToAdd = 0;
        }

        PlaySE(SE_SELECT);
        AddBagItem(ITEM_PREMIER_BALL, premierBallsToAdd);
        if (premierBallsToAdd > 0)
        {
            ConvertIntToDecimalStringN(gStringVar1, premierBallsToAdd, STR_CONV_MODE_LEFT_ALIGN, MAX_ITEM_DIGITS);
            BuyMenuDisplayMessage(taskId, (premierBallsToAdd >= 2 ? gText_ThrowInPremierBalls : gText_ThrowInPremierBall), BuyMenuReturnToItemList);
        }
        else
        {
            BuyMenuReturnToItemList(taskId);
        }
    }
}

static void Task_ReturnToItemListAfterDecorationPurchase(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BuyMenuReturnToItemList(taskId);
    }
}

static void BuyMenuReturnToItemList(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    ClearDialogWindowAndFrameToTransparent(WIN_MESSAGE, FALSE);
    RedrawListMenu(tListTaskId);
    BuyMenuPrintCursor(tListTaskId, COLORID_ITEM_LIST);
    PutWindowTilemap(WIN_ITEM_LIST);
    PutWindowTilemap(WIN_ITEM_DESCRIPTION);
    ScheduleBgCopyTilemapToVram(0);
    BuyMenuAddScrollIndicatorArrows();
    gTasks[taskId].func = Task_BuyMenu;
}

static void BuyMenuPrintItemQuantityAndPrice(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    FillWindowPixelBuffer(WIN_QUANTITY_PRICE, PIXEL_FILL(1));
    PrintMoneyAmount(WIN_QUANTITY_PRICE, CalculateMoneyTextHorizontalPosition(sShopData->totalCost), 1, sShopData->totalCost, TEXT_SKIP_DRAW);
    ConvertIntToDecimalStringN(gStringVar1, tItemCount, STR_CONV_MODE_LEADING_ZEROS, MAX_ITEM_DIGITS);
    StringExpandPlaceholders(gStringVar4, gText_xVar1);
    BuyMenuPrint(WIN_QUANTITY_PRICE, gStringVar4, 0, 1, 0, COLORID_NORMAL);
}

static void MapPostLoadHook_ExitPlayerShop(void)
{
    FadeInFromBlack();
    CreateTask(Task_FinishPlayerShopExit, 8);
}

static void Task_FinishPlayerShopExit(u8 taskId)
{
    if (IsWeatherNotFadingIn() != TRUE)
        return;

    gMain.newKeys &= ~(A_BUTTON | B_BUTTON | SELECT_BUTTON);
    gMain.newAndRepeatedKeys &= ~(A_BUTTON | B_BUTTON | SELECT_BUTTON);
    gMain.heldKeys &= ~(A_BUTTON | B_BUTTON | START_BUTTON | SELECT_BUTTON);

    if (FreeTempTileDataBuffersIfPossible() || IsDma3ManagerBusyWithBgCopy())
        return;

    if (gTasks[taskId].data[0] < 3)
    {
        gTasks[taskId].data[0]++;
        return;
    }

    UnlockPlayerFieldControls();
    PlayerShop_ClearState();
    sPlayerShopExitToField = FALSE;
    if (sMartInfo.callback)
        sMartInfo.callback();
    DestroyTask(taskId);
}

static void PlayerShop_LeaveToField(u8 taskId)
{
    PlayerShop_AbandonToClerk();
    sPlayerShopExitToField = TRUE;
    ExitBuyMenu(taskId);
}

static void ExitBuyMenu(u8 taskId)
{
    if (sPlayerShopExitToField)
        gFieldCallback = MapPostLoadHook_ExitPlayerShop;
    else
        gFieldCallback = MapPostLoadHook_ReturnToShopMenu;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ExitBuyMenu;
}

static void Task_ExitBuyMenu(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!gPaletteFade.active)
    {
        RemoveMoneyLabelObject();
        BuyMenuDestroyPlayerShopHints();
        // HEALTH/MISC etc. create scroll arrows when itemCount+1 > MAX_ITEMS_SHOWN.
        // Cancel (LIST_CANCEL) never removed them — freeing sShopData first left the
        // arrow task use-after-free → softlock / VBA BIOS 2c junk PC in gTasks.
        BuyMenuRemoveScrollIndicatorArrows();
        if (sShopData != NULL)
        {
            BuyMenuRemoveItemIcon(ITEM_LIST_END, 0);
            BuyMenuRemoveItemIcon(ITEM_LIST_END, 1);
        }
        if (tListTaskId != TASK_NONE)
            DestroyListMenuTask(tListTaskId, NULL, NULL);
        // Stop buy-menu VBlank before freeing its tilemaps.
        SetVBlankCallback(NULL);
        BuyMenuFreeMemory();
        // Buy init leaves gMain.state at 2. ReturnToFieldLocal only reloads
        // and redraws the map from states 0 and 1, so the field callback was
        // running on a blank screen: Select faded into black and locked, and
        // B tried to open Buy/Sell/Quit with no overworld windows.
        CleanupOverworldWindowsAndTilemaps();
        gMain.state = 0;
        SetMainCallback2(CB2_ReturnToField);
        DestroyTask(taskId);
    }
}

static void ClearItemPurchases(void)
{
    sPurchaseHistoryId = 0;
    memset(gMartPurchaseHistory, 0, sizeof(gMartPurchaseHistory));
}

static void RecordItemPurchase(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    u16 i;

    for (i = 0; i < ARRAY_COUNT(gMartPurchaseHistory); i++)
    {
        if (gMartPurchaseHistory[i].itemId == tItemId && gMartPurchaseHistory[i].quantity != 0)
        {
            if (gMartPurchaseHistory[i].quantity + tItemCount > 255)
                gMartPurchaseHistory[i].quantity = 255;
            else
                gMartPurchaseHistory[i].quantity += tItemCount;
            return;
        }
    }

    if (sPurchaseHistoryId < ARRAY_COUNT(gMartPurchaseHistory))
    {
        gMartPurchaseHistory[sPurchaseHistoryId].itemId = tItemId;
        gMartPurchaseHistory[sPurchaseHistoryId].quantity = tItemCount;
        sPurchaseHistoryId++;
    }
}

#undef tItemCount
#undef tItemId
#undef tListTaskId
#undef tCallbackHi
#undef tCallbackLo

void CreatePokemartMenu(const u16 *itemsForSale)
{
    PlayerShop_ClearState();
    sPlayerShopExitToField = FALSE;
    if (CreateShopMenu(MART_TYPE_NORMAL) == TASK_NONE)
    {
        ScriptContext_Enable();
        return;
    }
    SetShopItemsForSale(itemsForSale);
    ClearItemPurchases();
    SetShopMenuCallback(ScriptContext_Enable);
}

void CreateDecorationShop1Menu(const u16 *itemsForSale)
{
    CreateShopMenu(MART_TYPE_DECOR);
    SetShopItemsForSale(itemsForSale);
    SetShopMenuCallback(ScriptContext_Enable);
}

void CreateDecorationShop2Menu(const u16 *itemsForSale)
{
    CreateShopMenu(MART_TYPE_DECOR2);
    SetShopItemsForSale(itemsForSale);
    SetShopMenuCallback(ScriptContext_Enable);
}

// - UUUU7 - Open the standard buy UI with a filtered catalog list.
void Shop_OpenBuyMenuWithItems(const u16 *items)
{
    SetShopItemsForSale(items);
    gMain.state = 0;
    SetMainCallback2(CB2_InitBuyMenu);
}

void Shop_AttachMainMenuToTask(u8 taskId)
{
    LockPlayerFieldControls();
    if (!CreateShopMenuWindows(sMartInfo.martType))
    {
        UnlockPlayerFieldControls();
        if (sMartInfo.callback)
            sMartInfo.callback();
        DestroyTask(taskId);
        return;
    }
    // This B press already closed the catalog. Don't let it also Quit.
    gMain.newKeys &= ~(B_BUTTON | A_BUTTON);
    gMain.newAndRepeatedKeys &= ~(B_BUTTON | A_BUTTON);
    memset(gTasks[taskId].data, 0, sizeof(gTasks[taskId].data));
    gTasks[taskId].func = Task_ShopMenu;
}
