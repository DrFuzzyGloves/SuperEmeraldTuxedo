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
#include "constants/items.h"
#include "constants/pokedex.h"
#include "data/wild_zones.h"

//================================================================//
// - OOOO - Wild Tables
//================================================================//
static u16 GetCurrentZoneMap(void)
{
    return (u8)gSaveBlock1Ptr->location.mapNum | ((u8)gSaveBlock1Ptr->location.mapGroup << 8);
}

// - OOOO6 - Look up the zone sheet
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

// - OOOO1 / OOOO2 - Highest tier for each mode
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

// - OOOO2 / UUUU - Player luck lowers tier cutoffs
static u16 LuckAdjustedThreshold(u16 threshold)
{
    u8 luck = GetPlayerLuckBonus();

    if (luck >= threshold)
        return 0;
    return threshold - luck;
}

// - OOOO2 - Legend tier roll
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

static u8 FinishWildTierRoll(u16 roll, u16 t1End, u16 t2End, u16 t3End, u8 maxTier)
{
    if (roll <= t1End)
        return T_1;
    if (roll <= t2End)
        return T_2;
    if (roll <= t3End)
        return T_3;
    if (maxTier <= T_4)
        return T_4;
    return RollLegendTier(maxTier);
}

// - OOOO2 - Wild tables - Tier roll
static u8 RollWildTier(u8 maxTier)
{
    u16 roll = Random() & WILD_FORM_LAST;

    return FinishWildTierRoll(roll,
                              LuckAdjustedThreshold(WILD_TIER_1_END),
                              LuckAdjustedThreshold(WILD_TIER_2_END),
                              LuckAdjustedThreshold(WILD_TIER_3_END),
                              maxTier);
}

// - OOOO2 - Rod tier roll
// Rod tier roll for Habitat and Random while weighting is on.
// The rod ranges are the stated 0-1023 spreads.
static u8 RollRodWildTier(u8 rod, u8 maxTier)
{
    u16 roll = Random() & WILD_FORM_LAST;
    u16 t1End;
    u16 t2End;
    u16 t3End;

    switch (rod)
    {
    case OLD_ROD:
        t1End = WILD_OLD_ROD_T1_END;
        t2End = WILD_OLD_ROD_T2_END;
        t3End = WILD_OLD_ROD_T3_END;
        break;
    case GOOD_ROD:
        t1End = WILD_GOOD_ROD_T1_END;
        t2End = WILD_GOOD_ROD_T2_END;
        t3End = WILD_GOOD_ROD_T3_END;
        break;
    default:
        t1End = WILD_SUPER_ROD_T1_END;
        t2End = WILD_SUPER_ROD_T2_END;
        t3End = WILD_SUPER_ROD_T3_END;
        break;
    }

    return FinishWildTierRoll(roll, t1End, t2End, t3End, maxTier);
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
// GetTimeOfDay reads the RTC, so a roll resolves the clock once and reuses it for every family.
static EWRAM_DATA u8 sRollZoneClimate = 0;
static EWRAM_DATA u8 sRollTimeOfDay = 0;
static EWRAM_DATA bool8 sRollZoneClimateReady = FALSE;

static u8 EffectiveZoneClimateForTime(u8 zoneClim, u8 timeOfDay)
{
    if ((zoneClim & C_SUNNY) && timeOfDay == TIME_NIGHT)
    {
        zoneClim &= ~C_SUNNY;
        zoneClim |= C_DARK;
    }

    return zoneClim;
}

static u8 EffectiveZoneClimate(u8 zoneClim)
{
    return EffectiveZoneClimateForTime(zoneClim, GetTimeOfDay());
}

static void BeginZoneClimateRoll(const struct WildZonePool *pool)
{
    sRollTimeOfDay = GetTimeOfDay();
    sRollZoneClimate = EffectiveZoneClimateForTime(pool->climate, sRollTimeOfDay);
    sRollZoneClimateReady = TRUE;
}

static u8 CurrentRollZoneClimate(const struct WildZonePool *pool)
{
    if (!sRollZoneClimateReady)
        return EffectiveZoneClimate(pool->climate);
    return sRollZoneClimate;
}

static u8 CurrentRollTimeOfDay(void)
{
    if (!sRollZoneClimateReady)
        return GetTimeOfDay();
    return sRollTimeOfDay;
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

// - OOOO3 - Climate exclusions
// Hot zones exclude cold-tagged families. Cold zones exclude hot-tagged families.
// Wet, dry, sunny, dark, and mild zones do not exclude the opposite tag.
static bool8 FamilyBlockedByClimate(const struct WildFamilyInfo *family, const struct WildZonePool *pool)
{
    u8 zoneClim = CurrentRollZoneClimate(pool);
    u8 famClim = family->climate;

    if ((zoneClim & C_HOT) && (famClim & C_COLD))
        return TRUE;
    if ((zoneClim & C_COLD) && (famClim & C_HOT))
        return TRUE;
    return FALSE;
}

// - OOOO3 - Climate ticket weights
// Wet, dry, hot, cold, and mild matches multiply tickets by 8. A miss stays at 1x for that tag.
// A sunny zone keeps that 8x for sunny families by day, drops it to 2x in the evening,
// and gives sunny and dark families the same weight in the morning. Night treats the zone as dark.
static u32 ClimateTicketMult(const struct WildFamilyInfo *family, const struct WildZonePool *pool)
{
    u8 zoneClim = CurrentRollZoneClimate(pool);
    u8 famClim = family->climate;
    u8 timeOfDay = CurrentRollTimeOfDay();
    u32 mult = 1;

    if ((zoneClim & C_WET) && (famClim & C_WET))
        mult *= 8;
    else if ((zoneClim & C_DRY) && (famClim & C_DRY))
        mult *= 8;

    if (zoneClim & C_SUNNY)
    {
        if (timeOfDay == TIME_EVENING)
        {
            if (famClim & C_SUNNY)
                mult *= 2;
        }
        else if (timeOfDay != TIME_MORNING && (famClim & C_SUNNY))
        {
            mult *= 8;
        }
    }
    else if ((zoneClim & C_DARK) && (famClim & C_DARK))
    {
        mult *= 8;
    }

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

// - OOOO3 - Habitat roster filter
static bool8 FamilyFitsZone(const struct WildFamilyInfo *family, const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    // - XXXX5 - Wild generation filter
    // Gen cap applies to habitat and random; classic/expanded tables ignore this path.
    if (!IsSpeciesAllowedByGenCap(family->spawn))
        return FALSE;
    if (!WildSpeciesCanAppear(family->spawn))
        return FALSE;

    if (FamilyLegendCaught(family))
        return FALSE;

    // - OOOO10 - Random ignores habitat tags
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

    // - OOOO10 - Random tickets
    // Random mode: flat 1 ticket, no habitat or home-region bias.
    if (ignoreHabitat)
        return 1;

    // - OOOO3 - Matching biomes each add a ticket.
    tickets = PopCount16(family->biome & pool->biome);
    if (tickets == 0)
        return 0;

    // - OOOO7 - Home-region families (gen→region) get 3x tickets in the current region.
    tickets *= GetRegionHomeTicketMult(family->spawn);
    if (!ignoreClimate)
        tickets *= ClimateTicketMult(family, pool);
    return tickets;
}

#define TIER_FAMILY_ID_MAX 640

static EWRAM_DATA u16 sTierFamilyIds[TIER_FAMILY_ID_MAX] = {0};
static EWRAM_DATA u16 sTierFamilyStart[T_7 + 1] = {0};
static EWRAM_DATA u16 sTierFamilyCount[T_7 + 1] = {0};
static EWRAM_DATA bool8 sTierFamilyListsReady = FALSE;
static EWRAM_DATA bool8 sTierFamilyListsOverflow = FALSE;

// Tier is rolled first. These lists hold only that tier, so the habitat,
// species, and climate checks never walk families from the other tiers.
static void EnsureTierFamilyLists(void)
{
    u16 i;
    u8 tier;
    u16 cursor = 0;

    if (sTierFamilyListsReady)
        return;

    sTierFamilyListsOverflow = FALSE;
    if (gWildFamilyCount > TIER_FAMILY_ID_MAX)
    {
        sTierFamilyListsOverflow = TRUE;
        sTierFamilyListsReady = TRUE;
        return;
    }

    for (tier = T_1; tier <= T_7; tier++)
    {
        sTierFamilyStart[tier] = cursor;
        sTierFamilyCount[tier] = 0;
        for (i = 0; i < gWildFamilyCount; i++)
        {
            if (gWildFamilies[i].tier != tier)
                continue;
            sTierFamilyIds[cursor++] = i;
            sTierFamilyCount[tier]++;
        }
    }
    sTierFamilyListsReady = TRUE;
}

static u16 TierScanCount(u8 tier)
{
    EnsureTierFamilyLists();
    if (sTierFamilyListsOverflow || tier < T_1 || tier > T_7)
        return gWildFamilyCount;
    return sTierFamilyCount[tier];
}

static const struct WildFamilyInfo *TierScanFamily(u8 tier, u16 index)
{
    if (sTierFamilyListsOverflow || tier < T_1 || tier > T_7)
        return &gWildFamilies[index];
    return &gWildFamilies[sTierFamilyIds[sTierFamilyStart[tier] + index]];
}

static u32 CountTierTickets(const struct WildZonePool *pool, u8 tier, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    u16 i;
    u16 count = TierScanCount(tier);
    u32 total = 0;

    for (i = 0; i < count; i++)
    {
        const struct WildFamilyInfo *family = TierScanFamily(tier, i);

        if (sTierFamilyListsOverflow && family->tier != tier)
            continue;
        if (!FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate))
            continue;

        total += FamilyTickets(family, pool, ignoreHabitat, ignoreClimate);
    }

    return total;
}

static const struct WildFamilyInfo *PickTierFamily(const struct WildZonePool *pool, u8 tier, bool8 ignoreHabitat, bool8 ignoreClimate, u32 total)
{
    u16 i;
    u16 count = TierScanCount(tier);
    u32 roll = Random32() % total;

    for (i = 0; i < count; i++)
    {
        const struct WildFamilyInfo *family = TierScanFamily(tier, i);
        u32 tickets;

        if (sTierFamilyListsOverflow && family->tier != tier)
            continue;
        if (!FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate))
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

// - OOOO9 - Form roll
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

// - OOOO2 - Wild weights off
// Weights off: every family the mode allows is one ticket. Habitat still filters.
// Random ignores habitat, so the ticket is the whole tier range.
static const struct WildFamilyInfo *PickFlatFamily(const struct WildZonePool *pool, u8 maxTier, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    u8 tier;
    u16 i;
    u16 count;
    u16 total = 0;
    u16 roll;

    EnsureTierFamilyLists();
    if (sTierFamilyListsOverflow)
    {
        for (i = 0; i < gWildFamilyCount; i++)
        {
            if (FamilyInMode(&gWildFamilies[i], pool, maxTier, ignoreHabitat, ignoreClimate))
                total++;
        }
    }
    else
    {
        for (tier = T_1; tier <= maxTier; tier++)
        {
            count = sTierFamilyCount[tier];
            for (i = 0; i < count; i++)
            {
                if (FamilyFitsZone(TierScanFamily(tier, i), pool, ignoreHabitat, ignoreClimate))
                    total++;
            }
        }
    }
    if (total == 0)
        return NULL;

    roll = Random() % total;
    if (sTierFamilyListsOverflow)
    {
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

    for (tier = T_1; tier <= maxTier; tier++)
    {
        count = sTierFamilyCount[tier];
        for (i = 0; i < count; i++)
        {
            const struct WildFamilyInfo *family = TierScanFamily(tier, i);

            if (!FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate))
                continue;
            if (roll == 0)
                return family;
            roll--;
        }
    }
    return NULL;
}

// - OOOO1 - Zone roll
static u8 TryRollWildZoneMon(const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate, u8 rod, struct WildZoneRoll *out)
{
    u8 maxTier = WildEncounterMaxTier();
    u8 tier;
    u8 tried = 0;

    BeginZoneClimateRoll(pool);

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
    if (rod != 0xFF)
        tier = RollRodWildTier(rod, maxTier);
    else
        tier = RollWildTier(maxTier);
    while (tier != T_0)
    {
        u32 total;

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

#define NICHE_HEADBUTT_MAX 64
#define NICHE_ROCK_MAX     32

static EWRAM_DATA u16 sHeadbuttFamilyIds[NICHE_HEADBUTT_MAX] = {0};
static EWRAM_DATA u16 sRockFamilyIds[NICHE_ROCK_MAX] = {0};
static EWRAM_DATA u8 sHeadbuttFamilyCount = 0;
static EWRAM_DATA u8 sRockFamilyCount = 0;
static EWRAM_DATA bool8 sNicheFamilyListsReady = FALSE;
static EWRAM_DATA bool8 sNicheFamilyListsOverflow = FALSE;

// - OOOO3 - Headbutt and rock smash families
// Built only when a headbutt or rock smash roll happens. Stock rolls never
// read headbutt or rockSmash.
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

static bool8 FamilyAllowedForNiche(const struct WildFamilyInfo *family, enum WildPokemonArea area)
{
    if (area == WILD_AREA_HEADBUTT)
        return family->headbutt;
    return family->rockSmash;
}

static bool8 NicheFamilyFitsZone(const struct WildFamilyInfo *family, const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area)
{
    if (!FamilyAllowedForNiche(family, area))
        return FALSE;
    return FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate);
}

static const struct WildFamilyInfo *NicheFamilyAt(enum WildPokemonArea area, u16 index, u16 *count)
{
    EnsureNicheFamilyLists();
    if (sNicheFamilyListsOverflow)
    {
        *count = gWildFamilyCount;
        return &gWildFamilies[index];
    }
    if (area == WILD_AREA_HEADBUTT)
    {
        *count = sHeadbuttFamilyCount;
        return &gWildFamilies[sHeadbuttFamilyIds[index]];
    }
    *count = sRockFamilyCount;
    return &gWildFamilies[sRockFamilyIds[index]];
}

static u32 CountNicheTierTickets(const struct WildZonePool *pool, u8 tier, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area)
{
    u16 i;
    u16 count = 0;
    u32 total = 0;

    NicheFamilyAt(area, 0, &count);
    for (i = 0; i < count; i++)
    {
        const struct WildFamilyInfo *family = NicheFamilyAt(area, i, &count);

        if (family->tier != tier)
            continue;
        if (!NicheFamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate, area))
            continue;

        total += FamilyTickets(family, pool, ignoreHabitat, ignoreClimate);
    }

    return total;
}

static const struct WildFamilyInfo *PickNicheTierFamily(const struct WildZonePool *pool, u8 tier, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area, u32 total)
{
    u16 i;
    u16 count = 0;
    u32 roll = Random32() % total;

    NicheFamilyAt(area, 0, &count);
    for (i = 0; i < count; i++)
    {
        const struct WildFamilyInfo *family = NicheFamilyAt(area, i, &count);
        u32 tickets;

        if (family->tier != tier)
            continue;
        if (!NicheFamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate, area))
            continue;

        tickets = FamilyTickets(family, pool, ignoreHabitat, ignoreClimate);
        if (roll < tickets)
            return family;

        roll -= tickets;
    }

    return NULL;
}

static const struct WildFamilyInfo *PickNicheFlatFamily(const struct WildZonePool *pool, u8 maxTier, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area)
{
    u16 i;
    u16 count = 0;
    u16 total = 0;
    u16 roll;

    NicheFamilyAt(area, 0, &count);
    for (i = 0; i < count; i++)
    {
        const struct WildFamilyInfo *family = NicheFamilyAt(area, i, &count);

        if (family->tier >= T_1 && family->tier <= maxTier
         && NicheFamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate, area))
            total++;
    }
    if (total == 0)
        return NULL;

    roll = Random() % total;
    for (i = 0; i < count; i++)
    {
        const struct WildFamilyInfo *family = NicheFamilyAt(area, i, &count);

        if (family->tier < T_1 || family->tier > maxTier)
            continue;
        if (!NicheFamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate, area))
            continue;
        if (roll == 0)
            return family;
        roll--;
    }
    return NULL;
}

static u8 TryRollNicheWildZoneMon(const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area, struct WildZoneRoll *out)
{
    u8 maxTier = WildEncounterMaxTier();
    u8 tier;
    u8 tried = 0;

    BeginZoneClimateRoll(pool);

    if (WildEncounterWeightsOff())
    {
        const struct WildFamilyInfo *family = PickNicheFlatFamily(pool, maxTier, ignoreHabitat, ignoreClimate, area);

        if (family == NULL)
            return WILD_ZONE_EMPTY;
        out->family = family;
        out->species = RollFormList(family->forms, family->spawn);
        if (!WildSpeciesCanAppear(out->species))
            return WILD_ZONE_EMPTY;
        return WILD_ZONE_ROLLED;
    }

    tier = RollWildTier(maxTier);
    while (tier != T_0)
    {
        u32 total;

        tried |= 1 << tier;
        total = CountNicheTierTickets(pool, tier, ignoreHabitat, ignoreClimate, area);
        if (total != 0)
        {
            const struct WildFamilyInfo *family = PickNicheTierFamily(pool, tier, ignoreHabitat, ignoreClimate, area, total);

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

// - OOOO1 / OOOO4 - Zone roll with an empty-pool fallback
static u8 RollWildZoneMonWithRod(enum WildPokemonArea area, bool8 ignoreHabitat, u8 rod, struct WildZoneRoll *out)
{
    const struct WildZonePool *pool = GetZonePool(GetCurrentWildZone(), area);
    u8 result;
    bool8 niche = (area == WILD_AREA_HEADBUTT || area == WILD_AREA_ROCKS);

    if (pool == NULL)
        return WILD_ZONE_NONE;

    // Land, water, and fishing use the stock family walk. Headbutt and rock
    // smash are the only rolls that read those family flags.
    if (niche)
        result = TryRollNicheWildZoneMon(pool, ignoreHabitat, FALSE, area, out);
    else
        result = TryRollWildZoneMon(pool, ignoreHabitat, FALSE, rod, out);

    // Habitat modes: exclude → biome → climate → tiers; if empty, drop hot/cold exclusions and climate weights once.
    if (result != WILD_ZONE_EMPTY || ignoreHabitat)
        return result;

    if (niche)
        return TryRollNicheWildZoneMon(pool, FALSE, TRUE, area, out);
    return TryRollWildZoneMon(pool, FALSE, TRUE, rod, out);
}

u8 RollWildFishingZoneMon(u8 rod, bool8 ignoreHabitat, struct WildZoneRoll *out)
{
    return RollWildZoneMonWithRod(WILD_AREA_FISHING, ignoreHabitat, rod, out);
}

u8 RollWildZoneMon(enum WildPokemonArea area, bool8 ignoreHabitat, struct WildZoneRoll *out)
{
    return RollWildZoneMonWithRod(area, ignoreHabitat, 0xFF, out);
}

// - OOOO9 - Habitat and random runtime form roll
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
