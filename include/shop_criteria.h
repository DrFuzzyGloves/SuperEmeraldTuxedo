#ifndef GUARD_SHOP_CRITERIA_H
#define GUARD_SHOP_CRITERIA_H

void TryBuildDynamicShopItemList(const u16 **ogItemList, u16 *resultingTotal);
void TryFreeDynamicShopItemList(const u16 **ogItemList);
bool32 IsGrindShopItem(u16 itemId);
bool32 IsGrindItemFree(u16 itemId);

// Add new Criterias below!

#endif // GUARD_SHOP_CRITERIA_H
