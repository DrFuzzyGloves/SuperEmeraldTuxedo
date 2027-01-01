#include "global.h"
#include "enemy_rosters.h"
#include "boss_roster.h"
#include "pokemon.h"
#include "random.h"
#include "data.h"
#include "wild_families.h"
#include "gameplay_data.h"
#include "constants/wild_families.h"
#include "constants/maps.h"
#include "constants/pokemon.h"

struct GymRosterType
{
    u8 mapGroup;
    u8 mapNum;
    enum Type type;
};

// - VVVV6 - Gym leader types
// Gym trainers stay on the leader's primary type under seeded and dynamic rosters.
static const struct GymRosterType sGymRosterTypes[] =
{
    { MAP_GROUP(MAP_RUSTBORO_CITY_GYM), MAP_NUM(MAP_RUSTBORO_CITY_GYM), TYPE_ROCK },
    { MAP_GROUP(MAP_DEWFORD_TOWN_GYM), MAP_NUM(MAP_DEWFORD_TOWN_GYM), TYPE_FIGHTING },
    { MAP_GROUP(MAP_MAUVILLE_CITY_GYM), MAP_NUM(MAP_MAUVILLE_CITY_GYM), TYPE_ELECTRIC },
    { MAP_GROUP(MAP_LAVARIDGE_TOWN_GYM_1F), MAP_NUM(MAP_LAVARIDGE_TOWN_GYM_1F), TYPE_FIRE },
    { MAP_GROUP(MAP_LAVARIDGE_TOWN_GYM_B1F), MAP_NUM(MAP_LAVARIDGE_TOWN_GYM_B1F), TYPE_FIRE },
    { MAP_GROUP(MAP_PETALBURG_CITY_GYM), MAP_NUM(MAP_PETALBURG_CITY_GYM), TYPE_NORMAL },
    { MAP_GROUP(MAP_FORTREE_CITY_GYM), MAP_NUM(MAP_FORTREE_CITY_GYM), TYPE_FLYING },
    { MAP_GROUP(MAP_MOSSDEEP_CITY_GYM), MAP_NUM(MAP_MOSSDEEP_CITY_GYM), TYPE_PSYCHIC },
    { MAP_GROUP(MAP_SOOTOPOLIS_CITY_GYM_1F), MAP_NUM(MAP_SOOTOPOLIS_CITY_GYM_1F), TYPE_WATER },
    { MAP_GROUP(MAP_SOOTOPOLIS_CITY_GYM_B1F), MAP_NUM(MAP_SOOTOPOLIS_CITY_GYM_B1F), TYPE_WATER },

    { MAP_GROUP(MAP_VIOLET_CITY_GYM_HNS), MAP_NUM(MAP_VIOLET_CITY_GYM_HNS), TYPE_FLYING },
    { MAP_GROUP(MAP_AZALEA_TOWN_GYM_HNS), MAP_NUM(MAP_AZALEA_TOWN_GYM_HNS), TYPE_BUG },
    { MAP_GROUP(MAP_GOLDENROD_CITY_GYM_HNS), MAP_NUM(MAP_GOLDENROD_CITY_GYM_HNS), TYPE_NORMAL },
    { MAP_GROUP(MAP_ECRUTEAK_CITY_GYM_HNS), MAP_NUM(MAP_ECRUTEAK_CITY_GYM_HNS), TYPE_GHOST },
    { MAP_GROUP(MAP_CIANWOOD_GYM_HNS), MAP_NUM(MAP_CIANWOOD_GYM_HNS), TYPE_FIGHTING },
    { MAP_GROUP(MAP_OLIVINE_CITY_GYM_HNS), MAP_NUM(MAP_OLIVINE_CITY_GYM_HNS), TYPE_STEEL },
    { MAP_GROUP(MAP_MAHOGANY_TOWN_GYM_HNS), MAP_NUM(MAP_MAHOGANY_TOWN_GYM_HNS), TYPE_ICE },
    { MAP_GROUP(MAP_BLACKTHORN_CITY_GYM_HNS), MAP_NUM(MAP_BLACKTHORN_CITY_GYM_HNS), TYPE_DRAGON },

    { MAP_GROUP(MAP_PEWTER_CITY_GYM), MAP_NUM(MAP_PEWTER_CITY_GYM), TYPE_ROCK },
    { MAP_GROUP(MAP_CERULEAN_CITY_GYM), MAP_NUM(MAP_CERULEAN_CITY_GYM), TYPE_WATER },
    { MAP_GROUP(MAP_VERMILION_CITY_GYM), MAP_NUM(MAP_VERMILION_CITY_GYM), TYPE_ELECTRIC },
    { MAP_GROUP(MAP_CELADON_CITY_GYM), MAP_NUM(MAP_CELADON_CITY_GYM), TYPE_GRASS },
    { MAP_GROUP(MAP_FUCHSIA_CITY_GYM), MAP_NUM(MAP_FUCHSIA_CITY_GYM), TYPE_POISON },
    { MAP_GROUP(MAP_SAFFRON_CITY_GYM), MAP_NUM(MAP_SAFFRON_CITY_GYM), TYPE_PSYCHIC },
    { MAP_GROUP(MAP_CINNABAR_ISLAND_GYM), MAP_NUM(MAP_CINNABAR_ISLAND_GYM), TYPE_FIRE },
    { MAP_GROUP(MAP_VIRIDIAN_CITY_GYM), MAP_NUM(MAP_VIRIDIAN_CITY_GYM), TYPE_GROUND },

    { MAP_GROUP(MAP_OREBURGH_CITY_GYM_SINNOH), MAP_NUM(MAP_OREBURGH_CITY_GYM_SINNOH), TYPE_ROCK },
    { MAP_GROUP(MAP_ETERNA_CITY_GYM_SINNOH), MAP_NUM(MAP_ETERNA_CITY_GYM_SINNOH), TYPE_GRASS },
    { MAP_GROUP(MAP_VEILSTONE_CITY_GYM_SINNOH), MAP_NUM(MAP_VEILSTONE_CITY_GYM_SINNOH), TYPE_FIGHTING },
    { MAP_GROUP(MAP_PASTORIA_CITY_GYM_SINNOH), MAP_NUM(MAP_PASTORIA_CITY_GYM_SINNOH), TYPE_WATER },
    { MAP_GROUP(MAP_HEARTHOME_CITY_GYM_SINNOH), MAP_NUM(MAP_HEARTHOME_CITY_GYM_SINNOH), TYPE_GHOST },
    { MAP_GROUP(MAP_CANALAVE_CITY_GYM_SINNOH), MAP_NUM(MAP_CANALAVE_CITY_GYM_SINNOH), TYPE_STEEL },
    { MAP_GROUP(MAP_SNOWPOINT_CITY_GYM_1F_SINNOH), MAP_NUM(MAP_SNOWPOINT_CITY_GYM_1F_SINNOH), TYPE_ICE },
    { MAP_GROUP(MAP_SNOWPOINT_CITY_GYM_B1F_SINNOH), MAP_NUM(MAP_SNOWPOINT_CITY_GYM_B1F_SINNOH), TYPE_ICE },
    { MAP_GROUP(MAP_SUNYSHORE_CITY_GYM_SINNOH), MAP_NUM(MAP_SUNYSHORE_CITY_GYM_SINNOH), TYPE_ELECTRIC },
};

// - VVVV6 - Current gym leader type
static enum Type GetCurrentGymPrimaryType(void)
{
    u8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    u8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sGymRosterTypes); i++)
    {
        if (sGymRosterTypes[i].mapGroup == mapGroup && sGymRosterTypes[i].mapNum == mapNum)
            return sGymRosterTypes[i].type;
    }

    return TYPE_NONE;
}

  //================================================================//
 // - VVVV - Enemy Rosters                                          //
//================================================================//
// - VVVV - Enemy Rosters
// Species-only swap for regular trainers. Boss battles keep using KKKK.

#define ENEMY_ROSTER_POOL_MAX 64

static u32 sEnemyRosterSeed;

// - VVVV2 - Seed from the trainer id
static void InitEnemyRosterSeed(u16 trainerId)
{
    sEnemyRosterSeed = trainerId ^ 0xA5A5u;
}

// - VVVV2 - Seeded or random roll
static u16 EnemyRosterRoll(u8 mode, u16 max)
{
    if (max == 0)
        return 0;

    if (mode == ENEMY_ROSTERS_SEEDED)
    {
        sEnemyRosterSeed = (sEnemyRosterSeed * 1103515245u) + 12345u;
        return ((sEnemyRosterSeed >> 16) & 0xFFFF) % max;
    }

    return Random() % max;
}

static enum Species GetFamilyRootSpecies(enum Species species)
{
    enum Species prev;
    u8 guard = 0;

    while (species != SPECIES_NONE && guard < 8)
    {
        prev = GetSpeciesPreEvolution(species);
        if (prev == SPECIES_NONE || prev == species)
            break;
        species = prev;
        guard++;
    }

    return species;
}

static const struct WildFamilyInfo *FindFamilyForSpecies(enum Species species)
{
    enum Species root = GetFamilyRootSpecies(species);
    u32 i;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        if (gWildFamilies[i].spawn == root || gWildFamilies[i].spawn == species)
            return &gWildFamilies[i];
    }

    // Regional / form spawns that are not the devolve root.
    for (i = 0; i < gWildFamilyCount; i++)
    {
        const struct WildFamilyForm *forms = gWildFamilies[i].forms;
        if (forms == NULL)
            continue;
        for (; forms->species != SPECIES_NONE; forms++)
        {
            if (forms->species == species || forms->species == root)
                return &gWildFamilies[i];
        }
    }

    return NULL;
}

static bool8 FamilyTypeMatchesStock(const struct WildFamilyInfo *family, enum Type type1, enum Type type2)
{
    u32 mask = 0;

    if (type1 <= TYPE_STELLAR)
        mask |= (1u << type1);
    if (type2 <= TYPE_STELLAR && type2 != type1)
        mask |= (1u << type2);

    if (mask == 0)
        return FALSE;
    return (family->types & mask) != 0;
}

static enum Species PickFromFamilies(const u16 *indices, u8 count, u8 mode, const enum Species *used, u8 usedCount)
{
    u16 weights[ENEMY_ROSTER_POOL_MAX];
    u16 total = 0;
    u16 roll;
    u16 cursor = 0;
    u8 i, j;
    bool8 useRegionWeight = (mode != ENEMY_ROSTERS_RANDOM);
    enum Species pick;

    if (count == 0)
        return SPECIES_NONE;

    // - VVVV5 - Seeded/Dynamic: home-region families get 3x lots. Random stays flat.
    for (i = 0; i < count; i++)
    {
        u8 weight = 1;
        bool8 taken = FALSE;

        pick = gWildFamilies[indices[i]].spawn;
        if (pick == SPECIES_NONE)
        {
            weights[i] = 0;
            continue;
        }

        for (j = 0; j < usedCount; j++)
        {
            if (used[j] == pick)
            {
                taken = TRUE;
                break;
            }
        }
        if (taken)
        {
            weights[i] = 0;
            continue;
        }

        if (useRegionWeight)
            weight = GetRegionHomeTicketMult(pick);

        weights[i] = weight;
        total += weight;
    }

    if (total == 0)
        return gWildFamilies[indices[0]].spawn;

    roll = EnemyRosterRoll(mode, total);
    for (i = 0; i < count; i++)
    {
        if (weights[i] == 0)
            continue;
        cursor += weights[i];
        if (roll < cursor)
            return gWildFamilies[indices[i]].spawn;
    }

    return gWildFamilies[indices[count - 1]].spawn;
}

static bool8 FamilyMatchesTeamPool(const struct WildFamilyInfo *family, u32 include, u32 exclude)
{
    if ((family->types & exclude) != 0)
        return FALSE;
    return (family->types & include) != 0;
}

// - VVVV7 - Magma and Aqua grunt pools
// Seeded and Dynamic Magma and Aqua grunts roll from the team types, not the stock party or gym.
static void GetTeamRosterPool(u16 trainerId, u32 *include, u32 *exclude)
{
    u8 trainerClass = GetTrainerStructFromId(trainerId)->trainerClass;

    *include = 0;
    *exclude = 0;

    if (trainerClass == TRAINER_CLASS_TEAM_MAGMA)
    {
        *include = F_FIRE | F_GROUND | F_ROCK;
        *exclude = F_WATER | F_ICE;
    }
    else if (trainerClass == TRAINER_CLASS_TEAM_AQUA)
    {
        *include = F_WATER | F_DARK | F_FIGHTING;
        *exclude = F_FIRE | F_GROUND | F_ROCK;
    }
}

// - VVVV3 - Species swap by type and tier
static enum Species PickReplacementSpecies(enum Species stock, u8 mode, const enum Species *used, u8 usedCount, enum Type gymType, u32 teamInclude, u32 teamExclude)
{
    u16 exact[ENEMY_ROSTER_POOL_MAX];
    u16 near[ENEMY_ROSTER_POOL_MAX];
    u16 anyTier[ENEMY_ROSTER_POOL_MAX];
    u8 exactCount = 0;
    u8 nearCount = 0;
    u8 anyCount = 0;
    u32 i;
    const struct WildFamilyInfo *srcFamily;
    enum Type primary;
    enum Type secondary;
    u8 tier;
    s8 delta;

    if (mode == ENEMY_ROSTERS_RANDOM)
    {
        for (i = 0; i < gWildFamilyCount && anyCount < ENEMY_ROSTER_POOL_MAX; i++)
        {
            if (gWildFamilies[i].tier >= T_1 && gWildFamilies[i].tier <= T_4
             && gWildFamilies[i].spawn != SPECIES_NONE
             && IsSpeciesAllowedByGenCap(gWildFamilies[i].spawn))
                anyTier[anyCount++] = i;
        }
        return PickFromFamilies(anyTier, anyCount, mode, used, usedCount);
    }

    srcFamily = FindFamilyForSpecies(stock);
    if (teamInclude != 0)
    {
        primary = TYPE_NONE;
        secondary = TYPE_NONE;
    }
    else if (gymType != TYPE_NONE)
    {
        primary = gymType;
        secondary = gymType;
    }
    else
    {
        primary = GetSpeciesType(stock, 0);
        secondary = GetSpeciesType(stock, 1);
    }
    if (srcFamily != NULL)
        tier = srcFamily->tier;
    else
        tier = T_2;

    // Legends stay off the regular trainer sheet.
    if (tier < T_1 || tier > T_4)
        tier = T_2;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        const struct WildFamilyInfo *family = &gWildFamilies[i];
        if (family->spawn == SPECIES_NONE)
            continue;
        // - VVVV3 / XXXX5 - Roster swaps stay within the generation cap
        if (!IsSpeciesAllowedByGenCap(family->spawn))
            continue;
        if (family->tier < T_1 || family->tier > T_4)
            continue;
        // Dual-types can draw from either type's same-tier pool.
        // Team pools need one included type and none of the excluded types.
        if (teamInclude != 0)
        {
            if (!FamilyMatchesTeamPool(family, teamInclude, teamExclude))
                continue;
        }
        else if (!FamilyTypeMatchesStock(family, primary, secondary))
            continue;

        if (family->tier == tier && exactCount < ENEMY_ROSTER_POOL_MAX)
            exact[exactCount++] = i;

        delta = (s8)family->tier - (s8)tier;
        if (delta < 0)
            delta = -delta;
        if (delta == 1 && nearCount < ENEMY_ROSTER_POOL_MAX)
            near[nearCount++] = i;
    }

    if (exactCount > 0)
        return PickFromFamilies(exact, exactCount, mode, used, usedCount);
    if (nearCount > 0)
        return PickFromFamilies(near, nearCount, mode, used, usedCount);

    return SPECIES_NONE;
}

// - VVVV3 - Swap the species
static void ReplacePartyMonSpecies(struct Pokemon *mon, enum Species newSpecies)
{
    u16 maxHp;

    if (newSpecies == SPECIES_NONE || newSpecies == GetMonData(mon, MON_DATA_SPECIES))
        return;

    SetMonData(mon, MON_DATA_SPECIES, &newSpecies);
    SetMonData(mon, MON_DATA_NICKNAME, gSpeciesInfo[newSpecies].speciesName);
    GiveMonInitialMoveset(mon);
    CalculateMonStats(mon);
    maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &maxHp);
}

// - VVVV4 - Enemy roster hook
void TryApplyEnemyRosters(struct Pokemon *party, u16 trainerId, u8 partySize)
{
    u8 mode = gSaveBlock2Ptr->enemyRosters;
    enum Species used[PARTY_SIZE];
    u8 usedCount = 0;
    u8 i;
    enum Type gymType = TYPE_NONE;
    u32 teamInclude = 0;
    u32 teamExclude = 0;

    // - VVVV1 - Classic bypass
    if (mode == ENEMY_ROSTERS_CLASSIC)
        return;

    // - VVVV3 - Bosses stay on KKKK
    // Bosses stay on KKKK even when enemy rosters are on.
    if (GetLeaderIdFromTrainerId(trainerId) != 0xFF)
        return;

    if (partySize == 0 || partySize > PARTY_SIZE)
        partySize = PARTY_SIZE;

    // - VVVV2 - Seeded uses trainer id; Dynamic/Random use Random()
    if (mode == ENEMY_ROSTERS_SEEDED)
        InitEnemyRosterSeed(trainerId);

    // - VVVV7 / VVVV6 - Team pools beat the gym type. Random keeps any T1-T4 family.
    // Seeded and Dynamic Magma and Aqua grunts use the team pool. Other Seeded and Dynamic
    // gym trainers use the leader's type, not the stock party's types.
    if (mode == ENEMY_ROSTERS_SEEDED || mode == ENEMY_ROSTERS_DYNAMIC)
    {
        GetTeamRosterPool(trainerId, &teamInclude, &teamExclude);
        if (teamInclude == 0)
            gymType = GetCurrentGymPrimaryType();
    }

    for (i = 0; i < partySize; i++)
    {
        enum Species stock = GetMonData(&party[i], MON_DATA_SPECIES);
        enum Species pick;

        if (stock == SPECIES_NONE)
            continue;

        // - VVVV3 - Species pick by type+tier (or T1-T4 for Random)
        pick = PickReplacementSpecies(stock, mode, used, usedCount, gymType, teamInclude, teamExclude);
        if (pick != SPECIES_NONE)
        {
            ReplacePartyMonSpecies(&party[i], pick);
            if (usedCount < PARTY_SIZE)
                used[usedCount++] = pick;
        }
    }
}
