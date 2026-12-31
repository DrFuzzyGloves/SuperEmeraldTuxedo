#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "caps.h"
#include "pokemon.h"
#include "constants/flags.h"
#include "constants/tuning_values.h"
#include "level_scale.h"

// - GGGG7 - Next uncleared gym/champion ace level (from boss roster aces).
static const u32 sGymAceLevelCapMap[][2] =
{
    {FLAG_BADGE01_GET, XP_CAP_ACE_ROXANNE}, // Roxanne
    {FLAG_BADGE02_GET, XP_CAP_ACE_BRAWLY}, // Brawly
    {FLAG_BADGE03_GET, XP_CAP_ACE_WATTSON}, // Wattson
    {FLAG_BADGE04_GET, XP_CAP_ACE_FLANNERY}, // Flannery
    {FLAG_BADGE05_GET, XP_CAP_ACE_NORMAN}, // Norman
    {FLAG_BADGE06_GET, XP_CAP_ACE_WINONA}, // Winona
    {FLAG_BADGE07_GET, XP_CAP_ACE_TATE_LIZA}, // Tate & Liza
    {FLAG_BADGE08_GET, XP_CAP_ACE_JUAN}, // Juan
    {FLAG_IS_CHAMPION, XP_CAP_ACE_WALLACE}, // Wallace
};

// - GGGG7 - XP Cap offset per setting
// Classic unused; Rookie…Expert = +3…-2 vs ace.
static const s8 sXpCapOffsets[] =
{
    [OPTIONS_XP_CAP_CLASSIC]     = XP_CAP_OFFSET_CLASSIC,
    [OPTIONS_XP_CAP_ROOKIE]      = XP_CAP_OFFSET_ROOKIE,
    [OPTIONS_XP_CAP_NOVICE]      = XP_CAP_OFFSET_NOVICE,
    [OPTIONS_XP_CAP_AVERAGE]     = XP_CAP_OFFSET_AVERAGE,
    [OPTIONS_XP_CAP_EXPERIENCED] = XP_CAP_OFFSET_EXPERIENCED,
    [OPTIONS_XP_CAP_VETERAN]     = XP_CAP_OFFSET_VETERAN,
    [OPTIONS_XP_CAP_EXPERT]      = XP_CAP_OFFSET_EXPERT,
};

// - GGGG7 - Classic leaves the XP Cap off
bool32 IsCustomXpCapActive(void)
{
    return gSaveBlock2Ptr != NULL && gSaveBlock2Ptr->xpCap != OPTIONS_XP_CAP_CLASSIC;
}

// - GGGG7 - Candy level cap
// Rare Candy and EXP Candy follow the Options XP Cap even when the stock
// B_RARE_CANDY_CAP config is off.
bool32 IsRareCandyLevelCapActive(void)
{
    return B_RARE_CANDY_CAP || IsCustomXpCapActive();
}

static u32 GetGymAceLevelCapBase(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sGymAceLevelCapMap); i++)
    {
        if (!FlagGet(sGymAceLevelCapMap[i][0]))
            return sGymAceLevelCapMap[i][1];
    }

    return MAX_LEVEL;
}

// - GGGG7 - Current XP Cap level
u32 GetCurrentLevelCap(void)
{
    u32 i;
    u32 base;
    s32 cap;
    u8 mode;

    // Stock expansion path when our setting is Classic / unset.
    if (!IsCustomXpCapActive())
    {
        static const u32 sLevelCapFlagMap[][2] =
        {
            {FLAG_BADGE01_GET, XP_CAP_ACE_ROXANNE},
            {FLAG_BADGE02_GET, XP_CAP_ACE_BRAWLY},
            {FLAG_BADGE03_GET, XP_CAP_ACE_WATTSON},
            {FLAG_BADGE04_GET, XP_CAP_ACE_FLANNERY},
            {FLAG_BADGE05_GET, XP_CAP_ACE_NORMAN},
            {FLAG_BADGE06_GET, XP_CAP_ACE_WINONA},
            {FLAG_BADGE07_GET, XP_CAP_ACE_TATE_LIZA},
            {FLAG_BADGE08_GET, XP_CAP_ACE_JUAN},
            {FLAG_IS_CHAMPION, XP_CAP_ACE_WALLACE},
        };

        if (B_LEVEL_CAP_TYPE == LEVEL_CAP_FLAG_LIST)
        {
            for (i = 0; i < ARRAY_COUNT(sLevelCapFlagMap); i++)
            {
                if (!FlagGet(sLevelCapFlagMap[i][0]))
                    return sLevelCapFlagMap[i][1];
            }
        }
        else if (B_LEVEL_CAP_TYPE == LEVEL_CAP_VARIABLE)
        {
            return VarGet(B_LEVEL_CAP_VARIABLE);
        }

        return MAX_LEVEL;
    }

    // Custom XP Cap: badge base plus 10, then the setting offset.
    mode = gSaveBlock2Ptr->xpCap;
    base = GetBadgeXpCapBase();
    if (base >= MAX_LEVEL)
        return MAX_LEVEL;

    cap = (s32)base + sXpCapOffsets[mode];
    if (cap < XP_CAP_FLOOR)
        cap = XP_CAP_FLOOR;
    if (cap > MAX_LEVEL)
        cap = MAX_LEVEL;
    return (u32)cap;
}

// Obedience uses max(badge floor, this). Classic still tracks the next gym ace
// so early catches around the upcoming gym don't disobey under Gen8 metLevel rules.
u32 GetObedienceLevelCap(void)
{
    if (IsCustomXpCapActive())
        return GetCurrentLevelCap();
    return GetGymAceLevelCapBase();
}

u32 GetSoftLevelCapExpValue(u32 level, u32 expValue)
{
    static const u32 sExpScalingDown[5] = { 4, 8, 16, 32, 64 };
    static const u32 sExpScalingUp[5]   = { 16, 8, 4, 2, 1 };

    u32 levelDifference;
    u32 currentLevelCap = GetCurrentLevelCap();

    // - GGGG7 - Hard stop at the cap while the Options XP Cap is on.
    if (IsCustomXpCapActive())
    {
        if (level >= currentLevelCap)
            return 0;
        return expValue;
    }

    if (B_EXP_CAP_TYPE == EXP_CAP_NONE)
        return expValue;

    if (level < currentLevelCap)
    {
        if (B_LEVEL_CAP_EXP_UP)
        {
            levelDifference = currentLevelCap - level;
            if (levelDifference > ARRAY_COUNT(sExpScalingUp) - 1)
                return expValue + (expValue / sExpScalingUp[ARRAY_COUNT(sExpScalingUp) - 1]);
            else
                return expValue + (expValue / sExpScalingUp[levelDifference]);
        }
        else
        {
            return expValue;
        }
    }
    else if (B_EXP_CAP_TYPE == EXP_CAP_HARD)
    {
        return 0;
    }
    else if (B_EXP_CAP_TYPE == EXP_CAP_SOFT)
    {
        levelDifference = level - currentLevelCap;
        if (levelDifference > ARRAY_COUNT(sExpScalingDown) - 1)
            return expValue / sExpScalingDown[ARRAY_COUNT(sExpScalingDown) - 1];
        else
            return expValue / sExpScalingDown[levelDifference];
    }
    else
    {
       return expValue;
    }
}

// - GGGG7 - Trim battle XP at the cap
void ApplyHardXpCapToReward(struct Pokemon *mon, s32 *expAmount)
{
    enum GrowthRate growthRate;
    u32 currentExp;
    u32 levelCap;

    if (expAmount == NULL || *expAmount == 0)
        return;
    if (!IsCustomXpCapActive() && B_EXP_CAP_TYPE != EXP_CAP_HARD)
        return;

    growthRate = gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)].growthRate;
    currentExp = GetMonData(mon, MON_DATA_EXP);
    levelCap = GetCurrentLevelCap();

    if (GetMonData(mon, MON_DATA_LEVEL) >= levelCap)
        *expAmount = 0;
    else if (gExperienceTables[growthRate][levelCap] < currentExp + *expAmount)
        *expAmount = gExperienceTables[growthRate][levelCap] - currentExp;
}

u32 GetCurrentEVCap(void)
{
    static const u16 sEvCapFlagMap[][2] = {
        // Define EV caps for each milestone
        {FLAG_BADGE01_GET, MAX_TOTAL_EVS *  1 / 17},
        {FLAG_BADGE02_GET, MAX_TOTAL_EVS *  3 / 17},
        {FLAG_BADGE03_GET, MAX_TOTAL_EVS *  5 / 17},
        {FLAG_BADGE04_GET, MAX_TOTAL_EVS *  7 / 17},
        {FLAG_BADGE05_GET, MAX_TOTAL_EVS *  9 / 17},
        {FLAG_BADGE06_GET, MAX_TOTAL_EVS * 11 / 17},
        {FLAG_BADGE07_GET, MAX_TOTAL_EVS * 13 / 17},
        {FLAG_BADGE08_GET, MAX_TOTAL_EVS * 15 / 17},
        {FLAG_IS_CHAMPION, MAX_TOTAL_EVS},
    };

    if (B_EV_CAP_TYPE == EV_CAP_FLAG_LIST)
    {
        for (u32 evCap = 0; evCap < ARRAY_COUNT(sEvCapFlagMap); evCap++)
        {
            if (!FlagGet(sEvCapFlagMap[evCap][0]))
                return sEvCapFlagMap[evCap][1];
        }
    }
    else if (B_EV_CAP_TYPE == EV_CAP_VARIABLE)
    {
        return VarGet(B_EV_CAP_VARIABLE);
    }
    else if (B_EV_CAP_TYPE == EV_CAP_NO_GAIN)
    {
        return 0;
    }

    return MAX_TOTAL_EVS;
}
