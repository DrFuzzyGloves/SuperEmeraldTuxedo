#ifndef GUARD_PLAYER_SHOP_H
#define GUARD_PLAYER_SHOP_H

// - UUUU7 - Player Level Shop - Category catalog and field menus

bool8 PlayerShop_ShouldOverrideMart(void);
void PlayerShop_StartFromBuy(u8 taskId);
bool8 PlayerShop_TryReturnToCatalog(u8 taskId);
void PlayerShop_OnReturnedFromBuyOrSell(void);
void PlayerShop_FreeBuyItemList(void);
bool8 PlayerShop_IsBuyListActive(void);
bool8 PlayerShop_IsBuyItemList(const u16 *list);
u32 PlayerShop_GetPriceOverride(u16 itemId);
void PlayerShop_ClearState(void);

// Buy-menu pages. Cancel steps backward inside that screen.
// Rebuilding the field window after the item list locks the game.
#define PSHOP_BUY_PAGE_ITEMS 0
#define PSHOP_BUY_PAGE_SUBS  1
#define PSHOP_BUY_PAGE_CATS  2

#define PSHOP_BUY_PURCHASE 0
#define PSHOP_BUY_REBUILD  1
#define PSHOP_BUY_EXIT     2
#define PSHOP_BUY_STAY     3
#define PSHOP_BUY_TO_CLERK 4

void PlayerShop_OpenCatalog(void);

u8 PlayerShop_GetBuyPage(void);
void PlayerShop_RememberListPos(u16 scroll, u16 row);
void PlayerShop_GetListPos(u16 *scroll, u16 *row);
u8 PlayerShop_CopyPageEntries(u8 *names, u16 stride, u16 *ids, u8 max);
u8 PlayerShop_OnBuyCancel(void);
u8 PlayerShop_OnBuyChoose(u16 id);
const u8 *PlayerShop_GetMenuDescription(u16 id);
const u16 *PlayerShop_GetItemList(void);
void PlayerShop_AbandonToClerk(void);

#endif // GUARD_PLAYER_SHOP_H
