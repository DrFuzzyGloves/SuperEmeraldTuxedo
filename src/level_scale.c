#include "global.h"
#include "level_scale.h"
#include "battle.h"
#include "battle_setup.h"
#include "boss_roster.h"
#include "event_data.h"
#include "pokemon.h"
#include "random.h"
#include "regions.h"
#include "wild_encounter.h"
#include "new_game.h"
#include "player_level.h"
#include "wild_families.h"
#include "constants/enemy_rosters.h"
#include "constants/flags.h"
#include "constants/pokemon.h"
#include "constants/regions.h"
#include "constants/wild_families.h"
#include "constants/tuning_values.h"

//================================================================//
// - HHHH - Level Scaling
//================================================================//
static bool8 sLevelRollSeeded;
static u32 sLevelRollSeed;

static u8 ClampLevel(s16 level)
{
    if (level < 1)
        return 1;
    if (level > MAX_LEVEL)
        return MAX_LEVEL;
    return (u8)level;
}

// - PPPP3 - Badge count per region
static u8 CountRegionBadges(enum Region region)
{
    u8 count = 0;
    u8 i;
    u16 firstFlag;

    switch (region)
    {
    case REGION_KANTO:
        firstFlag = FLAG_BADGE09_GET;
        break;
    case REGION_JOHTO:
        firstFlag = FLAG_JOHTO_BADGE1_GET;
        break;
    case REGION_SINNOH:
        firstFlag = FLAG_SINNOH_BADGE1_GET;
        break;
    case REGION_HOENN:
    default:
        firstFlag = FLAG_BADGE01_GET;
        break;
    }

    for (i = 0; i < 8; i++)
    {
        if (FlagGet(firstFlag + i))
            count++;
    }
    return count;
}

// - PPPP3 - Badge count follows the current region
u8 GetCurrentRegionBadgeCount(void)
{
    return CountRegionBadges(GetCurrentRegion());
}

// - PPPP4 - Route 23, Victory Road, Indigo Plateau, and the Pokemon League
bool8 IsKantoJohtoObedienceArea(void)
{
    u16 section = gMapHeader.regionMapSectionId;

    return section == MAPSEC_KANTO_VICTORY_ROAD
        || section == MAPSEC_ROUTE_23
        || section == MAPSEC_INDIGO_PLATEAU
        || section == MAPSEC_POKEMON_LEAGUE;
}

// - PPPP4 - Obedience badge count (higher of Kanto and Johto in the shared area)
// - PPPP3 - Elsewhere obedience uses the current region badge count
u8 GetObedienceBadgeCount(void)
{
    u8 kanto;
    u8 johto;

    if (FlagGet(FLAG_SE_OBEY_HIGHEST_BADGES))
    {
        u8 best = 0;
        u8 region;
        u8 count;

        for (region = REGION_KANTO; region <= REGION_SINNOH; region++)
        {
            count = CountRegionBadges(region);
            if (count > best)
                best = count;
        }
        return best;
    }

    if (!IsKantoJohtoObedienceArea())
        return GetCurrentRegionBadgeCount();

    kanto = CountRegionBadges(REGION_KANTO);
    johto = CountRegionBadges(REGION_JOHTO);
    return kanto > johto ? kanto : johto;
}

// - PPPP3 - Every badge from any region adds 3. Each trainer level above 1 adds 3.
// The floor is 15, and the total caps at 100.
u8 GetObedienceLevel(void)
{
    u16 level = OBEDIENCE_LEVEL_FLOOR;
    u8 region;
    u8 playerLevel = GetEffectivePlayerLevel();

    for (region = REGION_KANTO; region <= REGION_SINNOH; region++)
        level += (u16)CountRegionBadges(region) * OBEDIENCE_PER_BADGE;
    if (playerLevel > 1)
        level += (u16)(playerLevel - 1) * OBEDIENCE_PER_PLAYER_LEVEL;
    if (level > MAX_LEVEL)
        level = MAX_LEVEL;
    return (u8)level;
}

// - PPPP3 - Gym leaders announce the obedience level battles use.
// VAR_RESULT is that level, or 0 when every Pokémon obeys.
void Special_GetGymObedienceMessage(void)
{
    u8 level = GetObedienceLevel();

    if (level >= MAX_LEVEL)
        gSpecialVar_Result = 0;
    else
        gSpecialVar_Result = level;
}

// - HHHH1 - Badge scale base: 5 + 6 per badge
u8 GetBadgeLevelBase(void)
{
    return BADGE_LEVEL_BASE + (BADGE_LEVEL_PER_BADGE * GetCurrentRegionBadgeCount());
}

// - GGGG7 - Badge-based XP Cap base
u8 GetBadgeXpCapBase(void)
{
    return XP_CAP_BADGE_BASE + (XP_CAP_PER_BADGE * GetCurrentRegionBadgeCount());
}

// - HHHH2 - Seeded level variance for seeded rosters
// - KKKK11 - Seeded boss level rolls
// - VVVV2 - Seeded trainer level rolls
void BeginEncounterLevelRolls(u16 trainerId, bool8 bossFight)
{
    sLevelRollSeeded = FALSE;
    if (bossFight)
    {
        if (gSaveBlock2Ptr->diffBossRosters == 1)
            sLevelRollSeeded = TRUE;
    }
    else if (trainerId != 0 && gSaveBlock2Ptr->enemyRosters == ENEMY_ROSTERS_SEEDED)
    {
        sLevelRollSeeded = TRUE;
    }

    if (sLevelRollSeeded)
    {
        sLevelRollSeed = ((u32)trainerId * 0x9E3779B1u)
                       ^ ((u32)gSaveBlock3Ptr->bossResetCount * 0x85EBCA6Bu)
                       ^ 0xC0FFEE01u;
    }
}

static u16 LevelRoll1024(void)
{
    if (sLevelRollSeeded)
    {
        sLevelRollSeed = (sLevelRollSeed * 1103515245u) + 12345u;
        return (sLevelRollSeed >> 16) & LEVEL_VARIANCE_ROLL_MASK;
    }
    return Random() & LEVEL_VARIANCE_ROLL_MASK;
}

// - HHHH2 - Level variance of -1 / 0 / +1
static u8 ApplyExistingVariance(u8 level)
{
    u16 roll;
    s16 varied = level;

    if (!sLevelRollSeeded)
        return ApplyEncounterLevelVariance(level);

    roll = LevelRoll1024();
    if (roll <= LEVEL_VARIANCE_MINUS_MAX)
        varied--;
    else if (roll >= LEVEL_VARIANCE_PLUS_MIN)
        varied++;
    return ClampLevel(varied);
}

// - HHHH1 - Highest party level
static u8 GetHighestPartyLevel(void)
{
    u8 highest = 0;
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE
         && !GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
        {
            u8 level = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_LEVEL);
            if (level > highest)
                highest = level;
        }
    }

    if (highest == 0)
        return 1;
    return highest;
}

// - HHHH1 - Default scale base is Weighted
void EnsureEnemyLvlScale(void)
{
    if (gSaveBlock3Ptr->enemyLvlScaleSet)
        return;
    gSaveBlock2Ptr->enemyLvlScale = ENEMY_LVL_WEIGHTED;
    gSaveBlock3Ptr->enemyLvlScaleSet = TRUE;
}

// - HHHH1 - Scale base: Party Avg / Weighted / Badges / Highest
static u8 GetScaleBase(void)
{
    EnsureEnemyLvlScale();
    switch (gSaveBlock2Ptr->enemyLvlScale)
    {
    case ENEMY_LVL_PARTY_AVG:
        return GetPlayerTrueAverage();
    case ENEMY_LVL_BADGES:
        return GetBadgeLevelBase();
    case ENEMY_LVL_HIGHEST:
        return GetHighestPartyLevel();
    case ENEMY_LVL_WEIGHTED:
    default:
        return GetPlayerEffectiveAverage();
    }
}

// - HHHH7 / KKKK21 - Bosses that use the elite level band
static bool8 IsEliteOrChampion(u8 leaderId)
{
    switch (leaderId)
    {
    case BOSS_ROSTER_SIDNEY:
    case BOSS_ROSTER_PHOEBE:
    case BOSS_ROSTER_GLACIA:
    case BOSS_ROSTER_DRAKE:
    case BOSS_ROSTER_WALLACE:
    case BOSS_ROSTER_LORELEI:
    case BOSS_ROSTER_BRUNO_KANTO:
    case BOSS_ROSTER_AGATHA:
    case BOSS_ROSTER_LANCE_KANTO:
    case BOSS_ROSTER_CHAMPION_KANTO:
    case BOSS_ROSTER_AARON:
    case BOSS_ROSTER_BERTHA:
    case BOSS_ROSTER_FLINT:
    case BOSS_ROSTER_LUCIAN:
    case BOSS_ROSTER_CYNTHIA:
    case BOSS_ROSTER_WILL:
    case BOSS_ROSTER_KOGA_JOHTO:
    case BOSS_ROSTER_BRUNO_JOHTO:
    case BOSS_ROSTER_KAREN:
    case BOSS_ROSTER_LANCE_JOHTO:
        return TRUE;
    default:
        return FALSE;
    }
}

// - HHHH2 / HHHH7 / KKKK21 - Pick the trainer, boss, or elite band
static enum LevelScaleKind LevelScaleKindForLeader(u8 leaderId)
{
    if (leaderId == 0xFF)
        return LEVEL_SCALE_TRAINER;
    if (IsEliteOrChampion(leaderId))
        return LEVEL_SCALE_ELITE;
    return LEVEL_SCALE_BOSS;
}

static bool8 FormListHasSpecies(const struct WildFamilyForm *forms, enum Species species)
{
    if (forms == NULL)
        return FALSE;
    for (; forms->species != SPECIES_NONE; forms++)
    {
        if (forms->species == species)
            return TRUE;
    }
    return FALSE;
}

static bool8 FamilyListsSpecies(const struct WildFamilyInfo *family, enum Species species)
{
    const struct WildFamilyStageForms *stages;

    if (family->spawn == species || FormListHasSpecies(family->forms, species))
        return TRUE;

    stages = family->stageForms;
    if (stages == NULL)
        return FALSE;
    for (; stages->stage != SPECIES_NONE; stages++)
    {
        if (stages->stage == species || FormListHasSpecies(stages->forms, species))
            return TRUE;
    }
    return FALSE;
}

static bool8 SpeciesEvolvesInto(enum Species from, enum Species target, u8 depth)
{
    const struct Evolution *evo;

    if (from == SPECIES_NONE || target == SPECIES_NONE || depth > 8)
        return FALSE;
    if (from == target)
        return TRUE;

    evo = GetSpeciesEvolutions(from);
    if (evo == NULL)
        return FALSE;
    for (; evo->method != EVOLUTIONS_END; evo++)
    {
        if (SpeciesEvolvesInto(evo->targetSpecies, target, depth + 1))
            return TRUE;
    }
    return FALSE;
}

static bool8 FamilyOwnsSpecies(const struct WildFamilyInfo *family, enum Species species)
{
    const struct WildFamilyStageForms *stages;

    if (FamilyListsSpecies(family, species))
        return TRUE;
    if (SpeciesEvolvesInto(family->spawn, species, 0))
        return TRUE;

    stages = family->stageForms;
    if (stages == NULL)
        return FALSE;
    for (; stages->stage != SPECIES_NONE; stages++)
    {
        if (SpeciesEvolvesInto(stages->stage, species, 0))
            return TRUE;
    }
    return FALSE;
}

static const struct WildFamilyInfo *FindFamilyForSpecies(enum Species species)
{
    enum Species base = GET_BASE_SPECIES_ID(species);
    u32 i;

    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return NULL;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        if (FamilyOwnsSpecies(&gWildFamilies[i], species)
         || (base != species && FamilyOwnsSpecies(&gWildFamilies[i], base)))
            return &gWildFamilies[i];
    }
    return NULL;
}

// - HHHH14 - T1-4 statics keep the script level. T5-7 and unlisted legendary
// or mythical bosses use the static band.
bool8 StaticEncounterUsesStaticBand(u16 species)
{
    const struct WildFamilyInfo *family = FindFamilyForSpecies(species);

    if (family != NULL)
        return family->tier >= T_5;

    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return FALSE;

    return gSpeciesInfo[species].isRestrictedLegendary
        || gSpeciesInfo[species].isSubLegendary
        || gSpeciesInfo[species].isMythical;
}

// - HHHH2 - Shift the enemy toward the scale base
// - HHHH13 - Lower/upper bound % per Enemy Level (index 0 Casual .. 7 Legendary)
// After the scale point, only this band and the ±1 roll change the level.
static u8 ScaleFromBase(enum LevelScaleKind kind, u8 base)
{
    // - HHHH5 / HHHH13 - Wild level band
    // Legendary wilds must not take the old +7. This rewrite uses flat +1.
    static const u8 sWildLower[8] = LEVEL_BAND_WILD_LOWER;           //% floor from scale point
    static const u8 sWildUpper[8] = LEVEL_BAND_WILD_UPPER;           //% ceiling from scale point
    static const s8 sWildFlat[8] = LEVEL_BAND_WILD_FLAT;             //flat alteration
    static const s8 sWildPercent[8] = LEVEL_BAND_WILD_PERCENT;
    // - HHHH2 / HHHH13 - Trainer level band
    static const u8 sTrainerLower[8] = LEVEL_BAND_TRAINER_LOWER;         //% floor from scale point
    static const u8 sTrainerUpper[8] = LEVEL_BAND_TRAINER_UPPER;         //% ceiling from scale point
    static const s8 sTrainerFlat[8] = LEVEL_BAND_TRAINER_FLAT;           //flat alteration
    static const s8 sTrainerPercent[8] = LEVEL_BAND_TRAINER_PERCENT;     //% alteration
    // - HHHH7 / KKKK21 / HHHH13 - Boss and elite level band
    static const u8 sBossLower[8] = LEVEL_BAND_BOSS_LOWER;              //% floor from scale point
    static const u8 sBossUpper[8] = LEVEL_BAND_BOSS_UPPER;           //% ceiling from scale point
    static const s8 sBossFlat[8] = LEVEL_BAND_BOSS_FLAT;            // flat alteration
    static const s8 sBossPercent[8] = LEVEL_BAND_BOSS_PERCENT;         //% alteration
    // - HHHH14 - Static legendary level band
    // Placeholders for the static legendary band. These match the committed
    // normal wild band until the player fills in the static values.
    // Lower and upper are signed so a negative bound can sit past the scale point.
    // Random wilds, including T5-7, and Legend Hunt stay on the wild band.
    static const s8 sStaticLower[8] = LEVEL_BAND_STATIC_LOWER;
    static const s8 sStaticUpper[8] = LEVEL_BAND_STATIC_UPPER;
    static const s8 sStaticFlat[8] = LEVEL_BAND_STATIC_FLAT;
    static const s8 sStaticPercent[8] = LEVEL_BAND_STATIC_PERCENT;
    u8 diff = gSaveBlock2Ptr->diffLevel;
    s16 lowerPct = sTrainerLower[0];
    s16 upperPct = sTrainerUpper[0];
    const s8 *flat = sTrainerFlat;
    const s8 *percent = sTrainerPercent;
    s16 minBound;
    s16 maxBound;
    s16 target;

    if (diff > 7)
        diff = 7;

    lowerPct = sTrainerLower[diff];
    upperPct = sTrainerUpper[diff];

    if (kind == LEVEL_SCALE_WILD)
    {
        lowerPct = sWildLower[diff];
        upperPct = sWildUpper[diff];
        flat = sWildFlat;
        percent = sWildPercent;
    }
    else if (kind == LEVEL_SCALE_BOSS || kind == LEVEL_SCALE_ELITE)
    {
        lowerPct = sBossLower[diff];
        upperPct = sBossUpper[diff];
        flat = sBossFlat;
        percent = sBossPercent;
    }
    else if (kind == LEVEL_SCALE_STATIC)
    {
        lowerPct = sStaticLower[diff];
        upperPct = sStaticUpper[diff];
        flat = sStaticFlat;
        percent = sStaticPercent;
    }

    minBound = ((s32)base * (100 - lowerPct)) / 100;
    maxBound = ((s32)base * (100 + upperPct)) / 100;
    target = base;
    if (target < minBound)
        target = minBound;
    else if (target > maxBound)
        target = maxBound;

    target += flat[diff];
    target += (target * percent[diff]) / 100;

    if (target < minBound)
        target = minBound;
    else if (target > maxBound)
        target = maxBound;

    return ApplyExistingVariance(ClampLevel(target));
}

// - HHHH1 / HHHH2 - Level for one encounter
// Highest uses the party's top level as the scale point, then the matching band.
u8 ScaleEncounterLevel(enum LevelScaleKind kind, bool8 isAce)
{
    (void)isAce;
    EnsureEnemyLvlScale();
    return ScaleFromBase(kind, GetScaleBase());
}

static bool8 MovesMatchDefault(struct Pokemon *mon)
{
    struct Pokemon copy = *mon;
    u16 moves[MAX_MON_MOVES];
    u8 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
        moves[i] = GetMonData(mon, MON_DATA_MOVE1 + i);

    GiveMonInitialMoveset(&copy);
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (moves[i] != GetMonData(&copy, MON_DATA_MOVE1 + i))
            return FALSE;
    }
    return TRUE;
}

// - HHHH3 - Experience matches the new level
// - HHHH4 - Stats match the new level
void ApplyScaledLevelToMon(struct Pokemon *mon, u8 level, bool8 refreshDefaultMoves)
{
    u16 species;
    u32 exp;
    u16 maxHP;
    bool8 refresh = FALSE;

    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        return;

    if (refreshDefaultMoves)
        refresh = MovesMatchDefault(mon);

    species = GetMonData(mon, MON_DATA_SPECIES);
    SetMonData(mon, MON_DATA_LEVEL, &level);
    exp = gExperienceTables[gSpeciesInfo[species].growthRate][level];
    SetMonData(mon, MON_DATA_EXP, &exp); // - HHHH3 - Experience
    CalculateMonStats(mon); // - HHHH4 - Stats
    maxHP = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &maxHP);

    if (refresh)
        GiveMonInitialMoveset(mon);
}

static u8 LastPartySlot(struct Pokemon *party, u8 count)
{
    u8 i;
    u8 last = 0;

    for (i = 0; i < count; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE)
            last = i;
    }
    return last;
}

// - HHHH2 - Scale a trainer party
void ApplyScaledTrainerParty(struct Pokemon *party, u16 trainerId)
{
    u8 leaderId = GetLeaderIdFromTrainerId(trainerId);
    enum LevelScaleKind kind = LevelScaleKindForLeader(leaderId);
    u8 aceSlot = LastPartySlot(party, PARTY_SIZE);
    u8 i;

    BeginEncounterLevelRolls(trainerId, leaderId != 0xFF);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        bool8 isAce = (leaderId != 0xFF && i == aceSlot);

        if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        ApplyScaledLevelToMon(&party[i], ScaleEncounterLevel(kind, isAce), TRUE);
    }
}

// - HHHH7 / KKKK21 - Scale a boss pool
void ApplyScaledBossPool(struct Pokemon *pool, u8 poolSize, const bool8 *isAce, u16 trainerId, u8 leaderId)
{
    enum LevelScaleKind kind = LevelScaleKindForLeader(leaderId);
    u8 i;

    BeginEncounterLevelRolls(trainerId, TRUE);
    for (i = 0; i < poolSize; i++)
    {
        if (GetMonData(&pool[i], MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        ApplyScaledLevelToMon(&pool[i], ScaleEncounterLevel(kind, isAce != NULL && isAce[i]), FALSE);
    }
}

// - HHHH14 - Scale a one-time static legendary or mythical battle
void ApplyScaledStaticLegendaryParty(void)
{
    u8 i;

    BeginEncounterLevelRolls(0, FALSE);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        ApplyScaledLevelToMon(&gParties[B_TRAINER_OPPONENT_A][i], ScaleEncounterLevel(LEVEL_SCALE_STATIC, FALSE), TRUE);
    }
}
