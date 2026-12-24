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
    case WILD_AREA_HEADBUTT:
        return zone->headbutt;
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

// Biome bans run before climate weights.
// Cave never takes a sunny-tagged family. Water never takes a dry-tagged family.
static bool8 FamilyBlockedByBiomeClimate(const struct WildFamilyInfo *family, const struct WildZonePool *pool)
{
    if ((pool->biome & B_CAVE) && (family->climate & C_SUNNY))
        return TRUE;
    if ((pool->biome & B_WATER) && (family->climate & C_DRY))
        return TRUE;
    return FALSE;
}

// Hot zones exclude cold-tagged families. Cold zones exclude hot-tagged families.
// Wet, dry, sunny, dark, and mild zones do not exclude the opposite tag.
static bool8 FamilyBlockedByClimate(const struct WildFamilyInfo *family, const struct WildZonePool *pool)
{
    u8 zoneClim = EffectiveZoneClimate(pool->climate);
    u8 famClim = family->climate;

    if ((zoneClim & C_HOT) && (famClim & C_COLD))
        return TRUE;
    if ((zoneClim & C_COLD) && (famClim & C_HOT))
        return TRUE;
    return FALSE;
}

// Each matching climate tag multiplies tickets by 8. A miss stays at 1x for that tag.
static u32 ClimateTicketMult(const struct WildFamilyInfo *family, const struct WildZonePool *pool)
{
    u8 zoneClim = EffectiveZoneClimate(pool->climate);
    u8 famClim = family->climate;
    u32 mult = 1;

    if ((zoneClim & C_WET) && (famClim & C_WET))
        mult *= 8;
    else if ((zoneClim & C_DRY) && (famClim & C_DRY))
        mult *= 8;

    if ((zoneClim & C_SUNNY) && (famClim & C_SUNNY))
        mult *= 8;
    else if ((zoneClim & C_DARK) && (famClim & C_DARK))
        mult *= 8;

    if (zoneClim & C_HOT)
    {
        if (famClim & C_HOT)
            mult *= 8;
    }
    else if (zoneClim & C_COLD)
    {
        if (famClim & C_COLD)
            mult *= 8;
    }
    else if ((famClim & (C_HOT | C_COLD)) == 0)
    {
        mult *= 8;
    }

    return mult;
}

static bool8 WildSpeciesCanAppear(enum Species species);

#define NICHE_HEADBUTT_MAX 64
#define NICHE_ROCK_MAX     32

static EWRAM_DATA u16 sHeadbuttFamilyIds[NICHE_HEADBUTT_MAX] = {0};
static EWRAM_DATA u16 sRockFamilyIds[NICHE_ROCK_MAX] = {0};
static EWRAM_DATA u8 sHeadbuttFamilyCount = 0;
static EWRAM_DATA u8 sRockFamilyCount = 0;
static EWRAM_DATA bool8 sNicheFamilyListsReady = FALSE;
static EWRAM_DATA bool8 sNicheFamilyListsOverflow = FALSE;

// Headbutt and rock smash only ever pull flagged families. Build those short
// lists once so those rolls do not walk the whole family sheet.
static void EnsureNicheFamilyLists(void)
{
    u16 i;

    if (sNicheFamilyListsReady)
        return;

    sHeadbuttFamilyCount = 0;
    sRockFamilyCount = 0;
    sNicheFamilyListsOverflow = FALSE;
    for (i = 0; i < gWildFamilyCount; i++)
    {
        if (gWildFamilies[i].headbutt)
        {
            if (sHeadbuttFamilyCount >= NICHE_HEADBUTT_MAX)
                sNicheFamilyListsOverflow = TRUE;
            else
                sHeadbuttFamilyIds[sHeadbuttFamilyCount++] = i;
        }
        if (gWildFamilies[i].rockSmash)
        {
            if (sRockFamilyCount >= NICHE_ROCK_MAX)
                sNicheFamilyListsOverflow = TRUE;
            else
                sRockFamilyIds[sRockFamilyCount++] = i;
        }
    }
    sNicheFamilyListsReady = TRUE;
}

struct FamilyScan
{
    const u16 *ids;
    u16 count;
    bool8 useList;
};

// Land, water, and fishing walk the family sheet. Headbutt and rock smash
// walk only the families flagged for that encounter.
static void BeginFamilyScan(enum WildPokemonArea area, struct FamilyScan *scan)
{
    scan->ids = NULL;
    scan->count = gWildFamilyCount;
    scan->useList = FALSE;

    if (area != WILD_AREA_HEADBUTT && area != WILD_AREA_ROCKS)
        return;

    EnsureNicheFamilyLists();
    if (sNicheFamilyListsOverflow)
        return;

    scan->useList = TRUE;
    if (area == WILD_AREA_HEADBUTT)
    {
        scan->ids = sHeadbuttFamilyIds;
        scan->count = sHeadbuttFamilyCount;
    }
    else
    {
        scan->ids = sRockFamilyIds;
        scan->count = sRockFamilyCount;
    }
}

static const struct WildFamilyInfo *ScanFamily(const struct FamilyScan *scan, u16 index)
{
    if (!scan->useList)
        return &gWildFamilies[index];
    return &gWildFamilies[scan->ids[index]];
}

static bool8 FamilyAllowedForArea(const struct WildFamilyInfo *family, enum WildPokemonArea area)
{
    if (area == WILD_AREA_HEADBUTT)
        return family->headbutt;
    if (area == WILD_AREA_ROCKS)
        return family->rockSmash;
    return TRUE;
}

static bool8 FamilyFitsZone(const struct WildFamilyInfo *family, const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area)
{
    // Niche flag first. Land, water, and fishing skip this and never pay for it
    // beyond the area test. Headbutt and rock smash reject other families before
    // the species and habitat checks.
    if ((area == WILD_AREA_HEADBUTT || area == WILD_AREA_ROCKS) && !FamilyAllowedForArea(family, area))
        return FALSE;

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

    // 3) Biome climate bans, then hot/cold exclusions. Other climate tags weight instead.
    if (FamilyBlockedByBiomeClimate(family, pool))
        return FALSE;
    if (!ignoreClimate && FamilyBlockedByClimate(family, pool))
        return FALSE;

    // No type filter. An absent type list does not reject the family.
    return TRUE;
}

static u32 FamilyTickets(const struct WildFamilyInfo *family, const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    u32 tickets;

    // Random mode: flat 1 ticket, no habitat or home-region bias.
    if (ignoreHabitat)
        return 1;

    // - OOOO3 - Matching biomes each add a ticket.
    tickets = PopCount16(family->biome & pool->biome);
    if (tickets == 0)
        return 0;

    // - OOOO7 - Home-region families (gen→region) get 3x tickets. Hoenn-only for now.
    tickets *= GetRegionHomeTicketMult(family->spawn);
    if (!ignoreClimate)
        tickets *= ClimateTicketMult(family, pool);
    return tickets;
}

static u32 CountTierTickets(const struct WildZonePool *pool, u8 tier, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area)
{
    struct FamilyScan scan;
    u16 i;
    u32 total = 0;

    BeginFamilyScan(area, &scan);
    for (i = 0; i < scan.count; i++)
    {
        const struct WildFamilyInfo *family = ScanFamily(&scan, i);

        if (family->tier != tier)
            continue;
        if (!FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate, area))
            continue;

        total += FamilyTickets(family, pool, ignoreHabitat, ignoreClimate);
    }

    return total;
}

static const struct WildFamilyInfo *PickTierFamily(const struct WildZonePool *pool, u8 tier, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area, u32 total)
{
    struct FamilyScan scan;
    u16 i;
    u32 roll = Random32() % total;

    BeginFamilyScan(area, &scan);
    for (i = 0; i < scan.count; i++)
    {
        const struct WildFamilyInfo *family = ScanFamily(&scan, i);
        u32 tickets;

        if (family->tier != tier)
            continue;
        if (!FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate, area))
            continue;

        tickets = FamilyTickets(family, pool, ignoreHabitat, ignoreClimate);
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

static bool8 FamilyInMode(const struct WildFamilyInfo *family, const struct WildZonePool *pool, u8 maxTier, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area)
{
    if (family->tier < T_1 || family->tier > maxTier)
        return FALSE;
    return FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate, area);
}

// Weights off: every family the mode allows is one ticket. Habitat still filters.
// Random ignores habitat, so the ticket is the whole tier range.
static const struct WildFamilyInfo *PickFlatFamily(const struct WildZonePool *pool, u8 maxTier, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area)
{
    struct FamilyScan scan;
    u16 i;
    u16 total = 0;
    u16 roll;

    BeginFamilyScan(area, &scan);
    for (i = 0; i < scan.count; i++)
    {
        if (FamilyInMode(ScanFamily(&scan, i), pool, maxTier, ignoreHabitat, ignoreClimate, area))
            total++;
    }
    if (total == 0)
        return NULL;

    roll = Random() % total;
    for (i = 0; i < scan.count; i++)
    {
        const struct WildFamilyInfo *family = ScanFamily(&scan, i);

        if (!FamilyInMode(family, pool, maxTier, ignoreHabitat, ignoreClimate, area))
            continue;
        if (roll == 0)
            return family;
        roll--;
    }
    return NULL;
}

static u8 TryRollWildZoneMon(const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area, struct WildZoneRoll *out)
{
    u8 maxTier = WildEncounterMaxTier();
    u8 tier;
    u8 tried = 0;

    if (WildEncounterWeightsOff())
    {
        const struct WildFamilyInfo *family = PickFlatFamily(pool, maxTier, ignoreHabitat, ignoreClimate, area);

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
        u32 total;

        tried |= 1 << tier;
        total = CountTierTickets(pool, tier, ignoreHabitat, ignoreClimate, area);
        if (total != 0)
        {
            const struct WildFamilyInfo *family = PickTierFamily(pool, tier, ignoreHabitat, ignoreClimate, area, total);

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

    // Habitat modes: exclude → biome → climate → tiers; if empty, drop hot/cold exclusions and climate weights once.
    result = TryRollWildZoneMon(pool, ignoreHabitat, FALSE, area, out);
    if (result != WILD_ZONE_EMPTY || ignoreHabitat)
        return result;

    return TryRollWildZoneMon(pool, FALSE, TRUE, area, out);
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
