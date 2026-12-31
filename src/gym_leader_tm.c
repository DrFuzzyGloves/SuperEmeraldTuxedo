#include "global.h"
#include "event_data.h"
#include "gym_leader_tm.h"
#include "item.h"
#include "money.h"
#include "move.h"
#include "player_level_tms.h"
#include "random.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/flags_johto.h"
#include "constants/flags_sinnoh.h"
#include "constants/items.h"
#include "constants/pokemon.h"
#include "constants/vars.h"
#include "constants/tuning_values.h"

static const u16 sGymTmPrices[] = GYM_TM_PRICES;

static u8 CountRegionBadges(u8 region)
{
    u8 count = 0;
    u8 i;

    switch (region)
    {
    case GYM_TM_REGION_HOENN:
        for (i = 0; i < 8; i++)
        {
            if (FlagGet(FLAG_BADGE01_GET + i))
                count++;
        }
        break;
    case GYM_TM_REGION_KANTO:
        for (i = 0; i < 8; i++)
        {
            if (FlagGet(FLAG_BADGE09_GET + i))
                count++;
        }
        break;
    case GYM_TM_REGION_JOHTO:
        for (i = 0; i < 8; i++)
        {
            if (FlagGet(FLAG_JOHTO_BADGE1_GET + i))
                count++;
        }
        break;
    case GYM_TM_REGION_SINNOH:
        for (i = 0; i < 8; i++)
        {
            if (FlagGet(FLAG_SINNOH_BADGE1_GET + i))
                count++;
        }
        break;
    }

    return count;
}

static u8 TierFromBadgeCount(u8 badges)
{
    if (badges <= GYM_TM_TIER1_BADGES)
        return 1;
    if (badges <= GYM_TM_TIER2_BADGES)
        return 2;
    if (badges <= GYM_TM_TIER3_BADGES)
        return 3;
    return 4;
}

static bool32 PlayerOwnsTm(enum Item item)
{
    return CheckBagHasItem(item, 1) || CheckPCHasItem(item, 1);
}

// VAR_0x8004 = region, VAR_0x8005 = leader type
// VAR_0x8006 = chosen TM, or ITEM_NONE when the tier has no unowned match
// VAR_0x8007 = tier price
// VAR_0x8008 = TRUE when this tier has no TM of that type at all
void Special_ChooseGymLeaderTM(void)
{
    enum Item choices[PLAYER_LEVEL_TM_COUNT];
    u8 count = 0;
    u8 typeMatches = 0;
    u8 badges = CountRegionBadges(gSpecialVar_0x8004);
    u8 tier = TierFromBadgeCount(badges == 0 ? 1 : badges);
    u8 type = gSpecialVar_0x8005;
    u8 i;

    gSpecialVar_0x8007 = sGymTmPrices[tier - 1];

    for (i = 0; i < PLAYER_LEVEL_TM_COUNT; i++)
    {
        enum Item item = ITEM_TM01 + i;
        enum Move move = GetPlayerLevelTmMove(item);
        u8 itemTier = (i < 26) ? 1 : (i < 50) ? 2 : (i < 75) ? 3 : 4;

        if (itemTier != tier)
            continue;
        if (GetMoveType(move) != type)
            continue;
        typeMatches++;
        if (PlayerOwnsTm(item))
            continue;
        choices[count++] = item;
    }

    gSpecialVar_0x8008 = (typeMatches == 0);
    if (count == 0)
        gSpecialVar_0x8006 = ITEM_NONE;
    else
        gSpecialVar_0x8006 = choices[Random() % count];
}

void Special_GiveGymLeaderTMMoney(void)
{
    AddMoney(&gSaveBlock1Ptr->money, gSpecialVar_0x8007);
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_0x8007, STR_CONV_MODE_LEFT_ALIGN, 5);
}
