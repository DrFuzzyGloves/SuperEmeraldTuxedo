#include "global.h"
#include "player_level.h"
#include "constants/tuning_values.h"
#include "constants/global.h"
#include "constants/wild_families.h"
#include "pokemon.h"
#include "random.h"
#include "wild_families.h"

//================================================================//
// - UUUU - Player Level
//================================================================//

// - UUUU2 - XP curve
// Total XP required to reach each level. Index 0 unused; level 1 starts at 0.
// Level 2 costs 20, and each later level costs 8 more than the one before.
static const u16 sPlayerLevelTotalXp[PLAYER_LEVEL_MAX + 1] =
{
    [1]  = 0,
    [2]  = 20,
    [3]  = 48,
    [4]  = 84,
    [5]  = 128,
    [6]  = 180,
    [7]  = 240,
    [8]  = 308,
    [9]  = 384,
    [10] = 468,
    [11] = 560,
    [12] = 660,
    [13] = 768,
    [14] = 884,
    [15] = 1008,
};

#define PLAYER_XP_CAP 1008

// - UUUU5 - Catch boost table
// Catch overwrite rank: 1%..10% at levels 6..15 (TryPlayerCatchBoostOverwrite).
static const u8 sCatchBoostByLevel[PLAYER_LEVEL_MAX + 1] =
{
    [1] = 0, [2] = 0, [3] = 0, [4] = 0, [5] = 0,
    [6] = 1, [7] = 2, [8] = 3, [9] = 4, [10] = 5,
    [11] = 6, [12] = 7, [13] = 8, [14] = 9, [15] = 10,
};

// - UUUU6 - Friend boost table
// Friend boost: off until Player Level 15, then +10 flat on each positive gain.
static const u8 sFriendBoostByLevel[PLAYER_LEVEL_MAX + 1] =
{
    [1] = 0, [2] = 0, [3] = 0, [4] = 0, [5] = 0,
    [6] = 0, [7] = 0, [8] = 0, [9] = 0, [10] = 0,
    [11] = 0, [12] = 0, [13] = 0, [14] = 0, [15] = 10,
};

struct UnlockLabel
{
    u8 level;
    const u8 *name;
};

static const u8 sText_Dashes[] = _("----");
static const u8 sText_Feather[] = _("FEATHER");
static const u8 sText_XpShare[] = _("XP SHARE");
static const u8 sText_EvBrace[] = _("EV BRACE");
static const u8 sText_SmallXp[] = _("SMALL XP");
static const u8 sText_Vitamin[] = _("VITAMIN");
static const u8 sText_MidXp[] = _("MID XP");
static const u8 sText_BigXp[] = _("BIG XP");
static const u8 sText_Mint[] = _("MINT");
static const u8 sText_Capsul[] = _("CAPSUL");
static const u8 sText_HrbKnt[] = _("HRB/KNT");
static const u8 sText_Bottle[] = _("BOTTLE");
static const u8 sText_RCandy[] = _("R CANDY");
static const u8 sText_PpUp[] = _("PP UP");
static const u8 sText_FreeMod[] = _("FREE MOD");

static const u8 sText_Catch1[] = _("1%");
static const u8 sText_Catch2[] = _("2%");
static const u8 sText_Catch3[] = _("3%");
static const u8 sText_Catch4[] = _("4%");
static const u8 sText_Catch5[] = _("5%");
static const u8 sText_Catch6[] = _("6%");
static const u8 sText_Catch7[] = _("7%");
static const u8 sText_Catch8[] = _("8%");
static const u8 sText_Catch9[] = _("9%");
static const u8 sText_Catch10[] = _("10%");

static const u8 sText_Friend1[] = _("+1");
static const u8 sText_Friend2[] = _("+2");
static const u8 sText_Friend3[] = _("+3");
static const u8 sText_Friend4[] = _("+4");
static const u8 sText_Friend5[] = _("+5");
static const u8 sText_Friend6[] = _("+6");
static const u8 sText_Friend7[] = _("+7");
static const u8 sText_Friend8[] = _("+8");
static const u8 sText_Friend9[] = _("+9");
static const u8 sText_Friend10[] = _("+10");

static const struct UnlockLabel sTrainUnlocks[] =
{
    {2, sText_Feather},
    {3, sText_XpShare},
    {4, sText_EvBrace},
    {5, sText_SmallXp},
    {6, sText_Vitamin},
    {7, sText_MidXp},
    {8, sText_BigXp},
    {9, sText_Mint},
    {10, sText_Capsul},
    {11, sText_HrbKnt},
    {12, sText_Bottle},
    {13, sText_RCandy},
    {14, sText_PpUp},
    {15, sText_FreeMod},
};

static const struct UnlockLabel sCatchPctUnlocks[] =
{
    {6, sText_Catch1},
    {7, sText_Catch2},
    {8, sText_Catch3},
    {9, sText_Catch4},
    {10, sText_Catch5},
    {11, sText_Catch6},
    {12, sText_Catch7},
    {13, sText_Catch8},
    {14, sText_Catch9},
    {15, sText_Catch10},
};

static const struct UnlockLabel sFriendUnlocks[] =
{
    // - UUUU6 - Friendship perk unlocks only at Player Level 15
    {15, sText_Friend10},
};

static const u8 *GetLatestUnlockName(const struct UnlockLabel *table, u32 count)
{
    u8 level = GetEffectivePlayerLevel();
    const u8 *name = sText_Dashes;
    u32 i;

    for (i = 0; i < count; i++)
    {
        if (table[i].level > level)
            break;
        name = table[i].name;
    }
    return name;
}

// - UUUU2 - Level from XP
static void RecalculatePlayerLevel(void)
{
    u8 level = PLAYER_LEVEL_MIN;
    u16 xp = gSaveBlock2Ptr->playerXp;

    while (level < PLAYER_LEVEL_MAX && xp >= sPlayerLevelTotalXp[level + 1])
        level++;

    gSaveBlock2Ptr->playerLevel = level;
}

// - UUUU1 - Classic turns the system off
bool8 IsPlayerLevelSystemActive(void)
{
    return gSaveBlock2Ptr != NULL
        && gSaveBlock2Ptr->playerLevelMode != OPTIONS_PLAYER_LEVEL_CLASSIC;
}

// - UUUU2 - Current player level
u8 GetPlayerLevel(void)
{
    if (gSaveBlock2Ptr == NULL)
        return PLAYER_LEVEL_MIN;
    RecalculatePlayerLevel();
    if (gSaveBlock2Ptr->playerLevel < PLAYER_LEVEL_MIN)
        return PLAYER_LEVEL_MIN;
    if (gSaveBlock2Ptr->playerLevel > PLAYER_LEVEL_MAX)
        return PLAYER_LEVEL_MAX;
    return gSaveBlock2Ptr->playerLevel;
}

// - UUUU1 - Effective level for unlocks (Complete = max)
u8 GetEffectivePlayerLevel(void)
{
    if (gSaveBlock2Ptr == NULL)
        return PLAYER_LEVEL_MIN;
    if (gSaveBlock2Ptr->playerLevelMode == OPTIONS_PLAYER_LEVEL_CLASSIC)
        return PLAYER_LEVEL_MIN;
    if (gSaveBlock2Ptr->playerLevelMode == OPTIONS_PLAYER_LEVEL_COMPLETE)
        return PLAYER_LEVEL_MAX;
    return GetPlayerLevel();
}

u16 GetPlayerXp(void)
{
    if (gSaveBlock2Ptr == NULL)
        return 0;
    return gSaveBlock2Ptr->playerXp;
}

// - RRRR7 - Store player XP during a reset
void BankPlayerXpForReset(void)
{
    u32 banked;

    if (gSaveBlock2Ptr == NULL || gSaveBlock3Ptr == NULL)
        return;

    banked = (u32)gSaveBlock3Ptr->bankedPlayerXp + gSaveBlock2Ptr->playerXp;
    if (banked > PLAYER_XP_CAP)
        banked = PLAYER_XP_CAP;
    gSaveBlock3Ptr->bankedPlayerXp = banked;
    gSaveBlock2Ptr->playerXp = 0;
    gSaveBlock2Ptr->playerLevel = PLAYER_LEVEL_MIN;
}

// - RRRR7 - Return stored player XP
void RestoreBankedPlayerXp(void)
{
    u32 xp;

    if (gSaveBlock2Ptr == NULL || gSaveBlock3Ptr == NULL)
        return;
    if (gSaveBlock3Ptr->bankedPlayerXp == 0)
        return;

    xp = (u32)gSaveBlock2Ptr->playerXp + gSaveBlock3Ptr->bankedPlayerXp;
    if (xp > PLAYER_XP_CAP)
        xp = PLAYER_XP_CAP;
    gSaveBlock2Ptr->playerXp = xp;
    gSaveBlock3Ptr->bankedPlayerXp = 0;
    RecalculatePlayerLevel();
}

u16 GetPlayerXpIntoLevel(void)
{
    u8 level = GetPlayerLevel();
    u16 xp = GetPlayerXp();

    if (level >= PLAYER_LEVEL_MAX)
        return 0;
    return xp - sPlayerLevelTotalXp[level];
}

u16 GetPlayerXpToNextLevel(void)
{
    u8 level = GetPlayerLevel();

    if (level >= PLAYER_LEVEL_MAX)
        return 0;
    return sPlayerLevelTotalXp[level + 1] - sPlayerLevelTotalXp[level];
}

EWRAM_DATA static u16 sLastAwardedPlayerXp = 0;
EWRAM_DATA static bool8 sPlayerLeveledUpFromLastXp = FALSE;

u16 GetLastAwardedPlayerXp(void)
{
    return sLastAwardedPlayerXp;
}

bool8 DidPlayerLevelUpFromLastXp(void)
{
    return sPlayerLeveledUpFromLastXp;
}

u16 GetPlayerXpRemainingToNextLevel(void)
{
    u16 span = GetPlayerXpToNextLevel();
    u16 into = GetPlayerXpIntoLevel();

    if (span == 0 || into >= span)
        return 0;
    return span - into;
}

static const struct WildFamilyInfo *FindFamilyForCatchXp(enum Species species)
{
    enum Species base = GET_BASE_SPECIES_ID(species);
    u32 i;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        const struct WildFamilyInfo *family = &gWildFamilies[i];
        const struct WildFamilyForm *forms;

        if (family->spawn == species || family->spawn == base)
            return family;

        forms = family->forms;
        if (forms == NULL)
            continue;
        for (; forms->species != SPECIES_NONE; forms++)
        {
            if (forms->species == species || forms->species == base)
                return family;
        }
    }
    return NULL;
}

// - UUUU3 - Catch XP
u16 GetPlayerXpForCatch(enum Species species)
{
    const struct WildFamilyInfo *family = FindFamilyForCatchXp(species);

    if (family != NULL)
    {
        switch (family->tier)
        {
        case T_5: return PLAYER_XP_CATCH_T5;
        case T_6: return PLAYER_XP_CATCH_T6;
        case T_7: return PLAYER_XP_CATCH_T7;
        default:  return PLAYER_XP_CATCH;
        }
    }

    return PLAYER_XP_CATCH;
}

// - UUUU3 / UUUU1 - Award XP (Fast doubles it)
u16 AwardPlayerXp(u16 amount)
{
    u32 xp;
    u8 oldLevel;

    sLastAwardedPlayerXp = 0;
    sPlayerLeveledUpFromLastXp = FALSE;
    if (amount == 0 || gSaveBlock2Ptr == NULL)
        return 0;
    if (gSaveBlock2Ptr->playerLevelMode == OPTIONS_PLAYER_LEVEL_CLASSIC)
        return 0;
    // Max level: no more XP awards or messages.
    if (GetPlayerLevel() >= PLAYER_LEVEL_MAX)
        return 0;

    if (gSaveBlock2Ptr->playerLevelMode == OPTIONS_PLAYER_LEVEL_FAST)
        amount *= 2;

    oldLevel = GetPlayerLevel();
    xp = gSaveBlock2Ptr->playerXp + amount;
    if (xp > PLAYER_XP_CAP)
        xp = PLAYER_XP_CAP;
    gSaveBlock2Ptr->playerXp = xp;
    RecalculatePlayerLevel();
    sLastAwardedPlayerXp = amount;
    sPlayerLeveledUpFromLastXp = (GetPlayerLevel() > oldLevel);
    return amount;
}

// - UUUU5 - Catch boost rank
u8 GetPlayerCatchBoostRank(void)
{
    return sCatchBoostByLevel[GetEffectivePlayerLevel()];
}

// - UUUU - Income and luck perks
// +5 per level from 6 through 15 (0 before that). Shared by income and luck.
static u8 GetPlayerLevelPerkBonus(void)
{
    u8 level = GetEffectivePlayerLevel();

    if (!IsPlayerLevelSystemActive() || level < 6)
        return 0;
    return (level - 5) * 5;
}

u8 GetPlayerIncomeBonusPct(void)
{
    return GetPlayerLevelPerkBonus();
}

u8 GetPlayerLuckBonus(void)
{
    return GetPlayerLevelPerkBonus();
}

u8 GetPlayerTmTier(void)
{
    u8 level = GetEffectivePlayerLevel();

    if (!IsPlayerLevelSystemActive() || level < 6)
        return 0;
    return level - 5;
}

// - UUUU9 - Evolution threshold drop. Values live in include/constants/tuning_values.h.
u8 GetPlayerEvolutionLevelReduction(void)
{
    u8 level = GetEffectivePlayerLevel();

    if (!IsPlayerLevelSystemActive() || level < PLAYER_EVOLVE_START_LEVEL)
        return 0;
    return level - PLAYER_EVOLVE_LEVEL_BIAS;
}

u32 ApplyPlayerIncomeBonus(u32 money)
{
    u8 pct = GetPlayerIncomeBonusPct();

    if (pct == 0 || money == 0)
        return money;
    return money * (100 + pct) / 100;
}

// - UUUU6 - Friend boost rank from effective player level (0 until Lv 15)
u8 GetPlayerFriendBoostRank(void)
{
    if (!IsPlayerLevelSystemActive())
        return 0;

    return sFriendBoostByLevel[GetEffectivePlayerLevel()];
}

// - UUUU5 - Catch boost after a failed shake sequence
bool8 TryPlayerCatchBoostOverwrite(void)
{
    u8 rank = GetPlayerCatchBoostRank();

    if (rank == 0 || !IsPlayerLevelSystemActive())
        return FALSE;

    // ~rank% chance to force a catch after a failed shake sequence.
    return (Random() % 1023) < (10 * rank);
}

// - UUUU9 - Skills screen unlock names
const u8 *GetPlayerUnlockTrainName(void)
{
    return GetLatestUnlockName(sTrainUnlocks, ARRAY_COUNT(sTrainUnlocks));
}

const u8 *GetPlayerUnlockCatchPctName(void)
{
    return GetLatestUnlockName(sCatchPctUnlocks, ARRAY_COUNT(sCatchPctUnlocks));
}

const u8 *GetPlayerUnlockFriendName(void)
{
    return GetLatestUnlockName(sFriendUnlocks, ARRAY_COUNT(sFriendUnlocks));
}
