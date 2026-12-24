#include "global.h"
#include "random.h"
#include "pokemon.h"
#include "pokedex.h"
#include "gameplay_data.h"
#include "wild_encounter.h"
#include "wild_families.h"
#include "player_level.h"
#include "rtc.h"
#include "constants/wild_families.h"
#include "constants/wild_zones.h"
#include "constants/tuxedo_wild.h"
#include "constants/pokedex.h"
#include "data/wild_zones.h"

static u16 GetCurrentZoneMap(void)
{
    return (u8)gSaveBlock1Ptr->location.mapNum | ((u8)gSaveBlock1Ptr->location.mapGroup << 8);
}

static const struct WildZoneInfo *GetCurrentWildZone(void)
{
    u16 map = GetCurrentZoneMap();
    u32 i;

    for (i = 0; i < gWildZoneCount; i++)
    {
        if (gWildZones[i].map == map)
            return &gWildZones[i];
    }

    return NULL;
}

static const struct WildZonePool *GetZonePool(const struct WildZoneInfo *zone, enum WildPokemonArea area)
{
    if (zone == NULL)
        return NULL;

    switch (area)
    {
    case WILD_AREA_LAND:
        return zone->land;
    case WILD_AREA_WATER:
        return zone->water;
    case WILD_AREA_FISHING:
        return zone->fishing;
    case WILD_AREA_ROCKS:
        return zone->rock;
    default:
        return NULL;
    }
}

bool8 TryGetZoneEncounterRate(enum WildPokemonArea area, u8 *encounterRate)
{
    const struct WildZonePool *pool = GetZonePool(GetCurrentWildZone(), area);

    if (pool == NULL)
        return FALSE;

    *encounterRate = pool->encounterRate;
    return TRUE;
}

static u8 PopCount16(u16 bits)
{
    u8 count = 0;

    while (bits != 0)
    {
        count += bits & 1;
        bits >>= 1;
    }

    return count;
}

static u8 WildEncounterMaxTier(void)
{
    switch (GetWildEncounterMode())
    {
    case WILD_ENCOUNTER_HABITAT_LEGEND:
    case WILD_ENCOUNTER_RANDOM_LEGEND:
        return T_6;
    case WILD_ENCOUNTER_HABITAT_ALL:
    case WILD_ENCOUNTER_RANDOM_ALL:
        return T_7;
    default:
        return T_4;
    }
}

static u16 LuckAdjustedThreshold(u16 threshold)
{
    u8 luck = GetPlayerLuckBonus();

    if (luck >= threshold)
        return 0;
    return threshold - luck;
}

// Second roll, only after the first roll landed on T4.
static u8 RollLegendTier(u8 maxTier)
{
    u16 roll = Random() & WILD_FORM_LAST;

    if (maxTier <= T_6)
    {
        if (roll <= LuckAdjustedThreshold(WILD_LEGEND_T4_END))
            return T_4;
        if (roll <= LuckAdjustedThreshold(WILD_LEGEND_T5_END))
            return T_5;
        return T_6;
    }

    if (roll <= LuckAdjustedThreshold(WILD_ALL_T4_END))
        return T_4;
    if (roll <= LuckAdjustedThreshold(WILD_ALL_T5_END))
        return T_5;
    if (roll <= LuckAdjustedThreshold(WILD_ALL_T6_END))
        return T_6;
    return T_7;
}

// - OOOO2 - Wild tables - Tier roll
static u8 RollWildTier(u8 maxTier)
{
    u16 roll = Random() & WILD_FORM_LAST;

    if (roll <= LuckAdjustedThreshold(WILD_TIER_1_END))
        return T_1;
    if (roll <= LuckAdjustedThreshold(WILD_TIER_2_END))
        return T_2;
    if (roll <= LuckAdjustedThreshold(WILD_TIER_3_END))
        return T_3;
    if (maxTier <= T_4)
        return T_4;
    return RollLegendTier(maxTier);
}

// - OOOO4 - Wild tables - Empty tier walks down, then up through the mode's max tier.
static u8 NextWildTier(u8 tier, u8 tried, u8 maxTier)
{
    u8 next;

    if (tier > T_1 && (tried & (1 << (tier - 1))) == 0)
        return tier - 1;

    for (next = T_1; next <= maxTier; next++)
    {
        if ((tried & (1 << next)) == 0)
            return next;
    }

    return T_0;
}

// - OOOO3 - Wild tables - Exclude / Biome / Climate roster
// Habitat rolls use exclude, biome, and climate. Zone type masks are not used.
// T5–T7 (sub-legend / legend / mythical): once caught, leave the wild roll pool
// so habitat/random modes treat them as one-ofs. Empty tiers still fall via
// NextWildTier (T7→T6→…→T4).
static bool8 FamilyLegendCaught(const struct WildFamilyInfo *family)
{
    enum NationalDexOrder num;

    if (family->tier < T_5)
        return FALSE;

    num = SpeciesToNationalPokedexNum(GET_BASE_SPECIES_ID(family->spawn));
    if (num == NATIONAL_DEX_NONE || num > NATIONAL_DEX_COUNT)
        return FALSE;

    return GetSetPokedexFlag(num, FLAG_GET_CAUGHT) != 0;
}

// Night uses the same clock that dims the scenery. A sunny map reads as dark until morning.
static u8 EffectiveZoneClimate(u8 zoneClim)
{
    if ((zoneClim & C_SUNNY) && GetTimeOfDay() == TIME_NIGHT)
    {
        zoneClim &= ~C_SUNNY;
        zoneClim |= C_DARK;
    }

    return zoneClim;
}

static bool8 FamilyMatchesClimate(const struct WildFamilyInfo *family, const struct WildZonePool *pool)
{
    u8 zoneClim = EffectiveZoneClimate(pool->climate);
    u8 famClim = family->climate;

    // Wet xor Dry on the zone: family must share that bit.
    if (zoneClim & C_WET)
    {
        if (!(famClim & C_WET))
            return FALSE;
    }
    else if (zoneClim & C_DRY)
    {
        if (!(famClim & C_DRY))
            return FALSE;
    }

    // Sunny / Dark: zone has one; family must share it (family may have both).
    if (zoneClim & C_SUNNY)
    {
        if (!(famClim & C_SUNNY))
            return FALSE;
    }
    else if (zoneClim & C_DARK)
    {
        if (!(famClim & C_DARK))
            return FALSE;
    }

    // Hot / Cold / mild: zone Hot → Hot only; Cold → Cold only;
    // neither → family must have neither (mild).
    if (zoneClim & C_HOT)
    {
        if (!(famClim & C_HOT))
            return FALSE;
    }
    else if (zoneClim & C_COLD)
    {
        if (!(famClim & C_COLD))
            return FALSE;
    }
    else if (famClim & (C_HOT | C_COLD))
    {
        return FALSE;
    }

    return TRUE;
}

static bool8 WildSpeciesCanAppear(enum Species species);

static bool8 FamilyFitsZone(const struct WildFamilyInfo *family, const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    // Gen cap applies to habitat and random; classic/expanded tables ignore this path.
    if (!IsSpeciesAllowedByGenCap(family->spawn))
        return FALSE;
    if (!WildSpeciesCanAppear(family->spawn))
        return FALSE;

    if (FamilyLegendCaught(family))
        return FALSE;

    if (ignoreHabitat)
        return TRUE;

    // 1) Exclude channel veto
    if ((family->exclude & pool->exclude) != 0)
        return FALSE;

    // 2) Biome: must share at least one
    if ((family->biome & pool->biome) == 0)
        return FALSE;

    // 3) Climate hard match (dropped on full-tier miss)
    if (!ignoreClimate && !FamilyMatchesClimate(family, pool))
        return FALSE;

    // No type filter. An absent type list does not reject the family.
    return TRUE;
}

static u8 FamilyTickets(const struct WildFamilyInfo *family, const struct WildZonePool *pool, bool8 ignoreHabitat)
{
    u8 tickets;

    // Random mode: flat 1 ticket, no habitat or home-region bias.
    if (ignoreHabitat)
        return 1;

    // - OOOO3 - Matching biomes each add a ticket.
    tickets = PopCount16(family->biome & pool->biome);
    if (tickets == 0)
        return 0;

    // - OOOO7 - Home-region families (gen→region) get 3x tickets. Hoenn-only for now.
    tickets *= GetRegionHomeTicketMult(family->spawn);
    return tickets;
}

static u16 CountTierTickets(const struct WildZonePool *pool, u8 tier, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    u32 i;
    u16 total = 0;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        const struct WildFamilyInfo *family = &gWildFamilies[i];

        if (family->tier != tier)
            continue;
        if (!FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate))
            continue;

        total += FamilyTickets(family, pool, ignoreHabitat);
    }

    return total;
}

static const struct WildFamilyInfo *PickTierFamily(const struct WildZonePool *pool, u8 tier, bool8 ignoreHabitat, bool8 ignoreClimate, u16 total)
{
    u32 i;
    u16 roll = Random() % total;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        const struct WildFamilyInfo *family = &gWildFamilies[i];
        u8 tickets;

        if (family->tier != tier)
            continue;
        if (!FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate))
            continue;

        tickets = FamilyTickets(family, pool, ignoreHabitat);
        if (roll < tickets)
            return family;

        roll -= tickets;
    }

    return NULL;
}

// A compiled-out form still has a species id, but no data. Rolling it writes
// the ?????????? nickname and the battle sprite falls back to the question mark.
static bool8 WildSpeciesCanAppear(enum Species species)
{
    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return FALSE;
    return IsSpeciesEnabled(species);
}

static enum Species RollFormList(const struct WildFamilyForm *forms, enum Species fallback)
{
    u16 roll;
    enum Species enabledFallback = SPECIES_NONE;

    if (WildSpeciesCanAppear(fallback))
        enabledFallback = fallback;

    if (forms == NULL)
        return enabledFallback;

    roll = Random() & WILD_FORM_LAST;
    while (forms->species != SPECIES_NONE)
    {
        if (WildSpeciesCanAppear(forms->species))
        {
            if (enabledFallback == SPECIES_NONE)
                enabledFallback = forms->species;
            if (roll >= forms->start && roll <= forms->end)
                return forms->species;
        }
        forms++;
    }

    return enabledFallback;
}

static bool8 FamilyInMode(const struct WildFamilyInfo *family, const struct WildZonePool *pool, u8 maxTier, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    if (family->tier < T_1 || family->tier > maxTier)
        return FALSE;
    return FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate);
}

// Weights off: every family the mode allows is one ticket. Habitat still filters.
// Random ignores habitat, so the ticket is the whole tier range.
static const struct WildFamilyInfo *PickFlatFamily(const struct WildZonePool *pool, u8 maxTier, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    u32 i;
    u16 total = 0;
    u16 roll;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        if (FamilyInMode(&gWildFamilies[i], pool, maxTier, ignoreHabitat, ignoreClimate))
            total++;
    }
    if (total == 0)
        return NULL;

    roll = Random() % total;
    for (i = 0; i < gWildFamilyCount; i++)
    {
        if (!FamilyInMode(&gWildFamilies[i], pool, maxTier, ignoreHabitat, ignoreClimate))
            continue;
        if (roll == 0)
            return &gWildFamilies[i];
        roll--;
    }
    return NULL;
}

static u8 TryRollWildZoneMon(const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate, struct WildZoneRoll *out)
{
    u8 maxTier = WildEncounterMaxTier();
    u8 tier;
    u8 tried = 0;

    if (WildEncounterWeightsOff())
    {
        const struct WildFamilyInfo *family = PickFlatFamily(pool, maxTier, ignoreHabitat, ignoreClimate);

        if (family == NULL)
            return WILD_ZONE_EMPTY;
        out->family = family;
        out->species = RollFormList(family->forms, family->spawn);
        if (!WildSpeciesCanAppear(out->species))
            return WILD_ZONE_EMPTY;
        return WILD_ZONE_ROLLED;
    }

    // - OOOO2 - Wild tables - Tier first, then the roster for that tier
    tier = RollWildTier(maxTier);
    while (tier != T_0)
    {
        u16 total;

        tried |= 1 << tier;
        total = CountTierTickets(pool, tier, ignoreHabitat, ignoreClimate);
        if (total != 0)
        {
            const struct WildFamilyInfo *family = PickTierFamily(pool, tier, ignoreHabitat, ignoreClimate, total);

            if (family != NULL)
            {
                out->family = family;
                out->species = RollFormList(family->forms, family->spawn);
                if (WildSpeciesCanAppear(out->species))
                    return WILD_ZONE_ROLLED;
            }
        }

        tier = NextWildTier(tier, tried, maxTier);
    }

    return WILD_ZONE_EMPTY;
}

u8 RollWildZoneMon(enum WildPokemonArea area, bool8 ignoreHabitat, struct WildZoneRoll *out)
{
    const struct WildZonePool *pool = GetZonePool(GetCurrentWildZone(), area);
    u8 result;

    if (pool == NULL)
        return WILD_ZONE_NONE;

    // Habitat modes: exclude → biome → climate → tiers; if empty, drop climate once.
    result = TryRollWildZoneMon(pool, ignoreHabitat, FALSE, out);
    if (result != WILD_ZONE_EMPTY || ignoreHabitat)
        return result;

    return TryRollWildZoneMon(pool, FALSE, TRUE, out);
}

// - OOOO9 - Expanded runtime form roll
// - SSSS2 - Wild Pokemon start from the stage form list (first form / roll)
void ApplyWildStageForm(const struct WildFamilyInfo *family)
{
    struct Pokemon *mon;
    const struct WildFamilyStageForms *stage;
    enum Species current;
    enum Species formed;
    u8 level;
    u32 experience;

    if (family == NULL || family->stageForms == NULL)
        return;

    mon = &gParties[B_TRAINER_OPPONENT_A][0];
    current = GetMonData(mon, MON_DATA_SPECIES);
    formed = current;

    for (stage = family->stageForms; stage->stage != SPECIES_NONE; stage++)
    {
        if (stage->stage == current)
        {
            formed = RollFormList(stage->forms, current);
            break;
        }
    }

    if (formed == current)
        return;
    if (!WildSpeciesCanAppear(formed))
        return;

    level = GetMonData(mon, MON_DATA_LEVEL);
    if (level < 1)
        level = 1;
    if (level > MAX_LEVEL)
        level = MAX_LEVEL;

    SetMonData(mon, MON_DATA_SPECIES, &formed);
    experience = gExperienceTables[gSpeciesInfo[formed].growthRate][level];
    SetMonData(mon, MON_DATA_EXP, &experience);
    SetMonData(mon, MON_DATA_NICKNAME, GetSpeciesName(formed));
    CalculateMonStats(mon);
    GiveMonInitialMoveset(mon);
}
