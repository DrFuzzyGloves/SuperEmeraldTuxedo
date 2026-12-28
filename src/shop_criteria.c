#include "global.h"
#include "item.h"
#include "script.h"
#include "event_data.h"
#include "malloc.h"
#include "shop_criteria.h"
#include "constants/items.h"
#include "constants/gameplay_data.h"

static EWRAM_DATA const u16 *sDynamicShopItemListRef = NULL;

static const u16 sGrindCandyItems[] =
{
    ITEM_RARE_CANDY,
};

static const u16 sGrindCandyEvItems[] =
{
    ITEM_RARE_CANDY,
    ITEM_HP_UP,
    ITEM_PROTEIN,
    ITEM_IRON,
    ITEM_CALCIUM,
    ITEM_ZINC,
    ITEM_CARBOS,
    ITEM_HEALTH_FEATHER,
    ITEM_MUSCLE_FEATHER,
    ITEM_RESIST_FEATHER,
    ITEM_GENIUS_FEATHER,
    ITEM_CLEVER_FEATHER,
    ITEM_SWIFT_FEATHER,
};

static const u16 sGrindFreeTrainItems[] =
{
    ITEM_RARE_CANDY,
    ITEM_HP_UP,
    ITEM_PROTEIN,
    ITEM_IRON,
    ITEM_CALCIUM,
    ITEM_ZINC,
    ITEM_CARBOS,
    ITEM_HEALTH_FEATHER,
    ITEM_MUSCLE_FEATHER,
    ITEM_RESIST_FEATHER,
    ITEM_GENIUS_FEATHER,
    ITEM_CLEVER_FEATHER,
    ITEM_SWIFT_FEATHER,
    ITEM_LONELY_MINT,
    ITEM_ADAMANT_MINT,
    ITEM_NAUGHTY_MINT,
    ITEM_BRAVE_MINT,
    ITEM_BOLD_MINT,
    ITEM_IMPISH_MINT,
    ITEM_LAX_MINT,
    ITEM_RELAXED_MINT,
    ITEM_MODEST_MINT,
    ITEM_MILD_MINT,
    ITEM_RASH_MINT,
    ITEM_QUIET_MINT,
    ITEM_CALM_MINT,
    ITEM_GENTLE_MINT,
    ITEM_CAREFUL_MINT,
    ITEM_SASSY_MINT,
    ITEM_TIMID_MINT,
    ITEM_HASTY_MINT,
    ITEM_JOLLY_MINT,
    ITEM_NAIVE_MINT,
    ITEM_SERIOUS_MINT,
    ITEM_ABILITY_CAPSULE,
    ITEM_ABILITY_PATCH,
    ITEM_BOTTLE_CAP,
    ITEM_GOLD_BOTTLE_CAP,
};

// - JJJJ - Grind Type shop items
static void GetGrindShopItemList(const u16 **list, u16 *count)
{
    switch (gSaveBlock3Ptr->grindMode)
    {
    case OPTIONS_GRIND_CANDY:
        *list = sGrindCandyItems;
        *count = ARRAY_COUNT(sGrindCandyItems);
        break;
    case OPTIONS_GRIND_CANDY_EV:
        *list = sGrindCandyEvItems;
        *count = ARRAY_COUNT(sGrindCandyEvItems);
        break;
    case OPTIONS_GRIND_FREE_TRAIN:
        *list = sGrindFreeTrainItems;
        *count = ARRAY_COUNT(sGrindFreeTrainItems);
        break;
    case OPTIONS_GRIND_CLASSIC:
    default:
        *list = NULL;
        *count = 0;
        break;
    }
}

bool32 IsGrindShopItem(u16 itemId)
{
    const u16 *list;
    u16 count;
    u16 i;

    GetGrindShopItemList(&list, &count);
    for (i = 0; i < count; i++)
    {
        if (list[i] == itemId)
            return TRUE;
    }
    return FALSE;
}

bool32 IsGrindItemFree(u16 itemId)
{
    return IsGrindShopItem(itemId);
}

static bool32 ListContainsItem(const u16 *list, u16 count, u16 itemId)
{
    u16 i;

    for (i = 0; i < count; i++)
    {
        if (list[i] == itemId)
            return TRUE;
    }
    return FALSE;
}

// Remove the UNUSED if you'll use the functions!
static UNUSED bool32 ShopCriteriaByBadgeCount(u32 count);
static UNUSED bool32 ShopCriteriaByFlag(u32 flagId);
static UNUSED bool32 ShopCriteriaByVar(u32 varId, u32 varValue);

void TryBuildDynamicShopItemList(const u16 **ogItemList, u16 *resultingTotal)
{
    const u16 *grindList;
    u16 grindCount;
    u16 *list;
    u32 overallIdx = 0, idx = 0;

    sDynamicShopItemListRef = *ogItemList;
    GetGrindShopItemList(&grindList, &grindCount);

    list = AllocZeroed((*resultingTotal + grindCount + 1) * sizeof(u16));

    while (idx < *resultingTotal)
    {
        enum Item item = sDynamicShopItemListRef[idx];

        if (IsItemShopCriteriaFulfilled(item))
        {
            list[overallIdx] = item;
            overallIdx++;
        }

        idx++;
    }

    for (idx = 0; idx < grindCount; idx++)
    {
        if (!ListContainsItem(list, overallIdx, grindList[idx]))
        {
            list[overallIdx] = grindList[idx];
            overallIdx++;
        }
    }

    list[overallIdx] = ITEM_NONE;

    *ogItemList = list;
    *resultingTotal = overallIdx;
}

void TryFreeDynamicShopItemList(const u16 **ogItemList)
{
    Free((u16 *)*ogItemList);
    *ogItemList = sDynamicShopItemListRef;
}

// Add new Criterias below!

static UNUSED bool32 ShopCriteriaByBadgeCount(u32 count)
{
    u32 badgeCount = 0;

    for (u32 badgeFlag = FLAG_BADGE01_GET; badgeFlag < FLAG_BADGE01_GET + NUM_BADGES; badgeFlag++)
    {
        if (FlagGet(badgeFlag))
            badgeCount++;
    }

    if (badgeCount >= count)
        return TRUE;

    return FALSE;
}

// These two below are somewhat identical to ShopCriteriaByBadgeCount
// but uses only one specific event var/flag check. Useful if you need
// a specific badge flag instead of just the badge total.

static UNUSED bool32 ShopCriteriaByFlag(u32 flagId)
{
    if (FlagGet(flagId))
        return TRUE;

    return FALSE;
}

static UNUSED bool32 ShopCriteriaByVar(u32 varId, u32 varValue)
{
    if (VarGet(varId) >= varValue)
        return TRUE;

    return FALSE;
}
