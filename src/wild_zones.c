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
// The sheet does not change at runtime, so the last map's row is reused.
static EWRAM_DATA u16 sCachedZoneMap = 0;
static EWRAM_DATA const struct WildZoneInfo *sCachedZone = NULL;
static EWRAM_DATA bool8 sCachedZoneValid = FALSE;

static const struct WildZoneInfo *GetCurrentWildZone(void)
{
    u16 map = GetCurrentZoneMap();
    u32 i;

    if (sCachedZoneValid && sCachedZoneMap == map)
        return sCachedZone;

    sCachedZone = NULL;
    for (i = 0; i < gWildZoneCount; i++)
    {
        if (gWildZones[i].map == map)
        {
            sCachedZone = &gWildZones[i];
            break;
        }
    }

    sCachedZoneMap = map;
    sCachedZoneValid = TRUE;
    return sCachedZone;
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
// Every roll starts here, so the filters and ticket counts read these caches.
static EWRAM_DATA u8 sRollZoneClimate = 0;
static EWRAM_DATA u8 sRollFullClimate = 0;    // Tags that give a full match this roll
static EWRAM_DATA u8 sRollPartialClimate = 0; // Light tag that gives a partial match this roll

// Internal bit for "neither hot nor cold". Never stored on a zone or family.
#define C_ROLL_MILD (1 << 6)
#define C_ROLL_WETNESS (C_WET | C_DRY)
#define C_ROLL_LIGHT   (C_SUNNY | C_DARK)
#define C_ROLL_TEMP    (C_HOT | C_COLD | C_ROLL_MILD)

static void BeginZoneClimateRoll(const struct WildZonePool *pool)
{
    u8 timeOfDay = GetTimeOfDay();
    u8 zoneClim = pool->climate;
    u8 full = zoneClim & C_ROLL_WETNESS;
    u8 partial = C_NONE;

    // - OOOO3 - Climate match masks for this roll
    // Day: sunny is full. Evening: sunny is full, dark is partial.
    // Morning: dark is full, sunny is partial. Night: dark is full.
    // Zones without C_SUNNY ignore the clock.
    // A family with neither light tag uses these masks only to see that a light
    // tag is in play, then takes one partial light match.
    if (zoneClim & C_SUNNY)
    {
        switch (timeOfDay)
        {
        case TIME_NIGHT:
            zoneClim = (zoneClim & ~C_SUNNY) | C_DARK;
            full |= C_DARK;
            break;
        case TIME_MORNING:
            full |= C_DARK;
            partial = C_SUNNY;
            break;
        case TIME_EVENING:
            full |= C_SUNNY;
            partial = C_DARK;
            break;
        default:
            full |= C_SUNNY;
            break;
        }
    }
    else
    {
        full |= zoneClim & C_DARK;
    }

    if (zoneClim & C_HOT)
        full |= C_HOT;
    else if (zoneClim & C_COLD)
        full |= C_COLD;
    else
        full |= C_ROLL_MILD;

    sRollZoneClimate = zoneClim;
    sRollFullClimate = full;
    sRollPartialClimate = partial;
}

// Biome bans run before climate weights.
// Cave never takes a sunny-tagged family. Water never takes a dry-tagged family.
// A family with neither light tag can enter a cave. A family with neither wetness tag can enter water.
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
// A zone with neither hot nor cold still allows hot and cold families, and those
// families get no temperature match or temperature multiplier.
// Wet, dry, sunny, dark, and mild zones do not exclude the opposite tag.
// The empty-pool fallback and preferred families still use this bar.
static bool8 FamilyBlockedByClimate(const struct WildFamilyInfo *family)
{
    u8 zoneClim = sRollZoneClimate;
    u8 famClim = family->climate;

    if ((zoneClim & C_HOT) && (famClim & C_COLD))
        return TRUE;
    if ((zoneClim & C_COLD) && (famClim & C_HOT))
        return TRUE;
    return FALSE;
}

static bool8 WildSpeciesCanAppear(enum Species species);

// - OOOO14 - Families banned for the rest of this encounter after a stage zone miss
static EWRAM_DATA u16 sStageZoneBans[WILD_STAGE_BAN_MAX] = {0};
static EWRAM_DATA u8 sStageZoneBanCount = 0;

static bool8 FamilyStageZoneBanned(const struct WildFamilyInfo *family)
{
    u8 i;
    u16 id;

    if (family == NULL || sStageZoneBanCount == 0)
        return FALSE;

    id = family - gWildFamilies;
    for (i = 0; i < sStageZoneBanCount; i++)
    {
        if (sStageZoneBans[i] == id)
            return TRUE;
    }
    return FALSE;
}

// - OOOO3 - Habitat roster filter
static bool8 FamilyFitsZone(const struct WildFamilyInfo *family, const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    // Ticket weights still honor ignoreClimate. The roster filter does not.
    (void)ignoreClimate;

    if (FamilyStageZoneBanned(family))
        return FALSE;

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

    // 1) Exclude channel veto. X_NONE shares no bits, so it passes every exclude check.
    if ((family->exclude & pool->exclude) != 0)
        return FALSE;

    // 2) Biome: must share at least one
    if ((family->biome & pool->biome) == 0)
        return FALSE;

    // 3) Biome climate bans, then hot/cold exclusions. Other climate tags add tickets instead.
    // ignoreClimate skips ticket weights only. The hot/cold bar stays, including
    // the empty-pool fallback.
    if (FamilyBlockedByBiomeClimate(family, pool))
        return FALSE;
    if (FamilyBlockedByClimate(family))
        return FALSE;

    // No type filter. An absent type list does not reject the family.
    return TRUE;
}

// - OOOO3 - Habitat tickets, shared by ordinary and preferred families
// `tickets` is the starting amount. An ordinary family starts at WILD_BASE_TICKETS
// however many biomes matched. Preferred families start higher (see BeginPreferredRoll).
// preferredType is optional. Omitted means none. A match does
// (tickets + 4) * 2 after climate and before home region.
static u32 FamilyTickets(const struct WildFamilyInfo *family, const struct WildZonePool *pool, u32 tickets, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    // - OOOO10 - Random tickets
    // Random mode: flat 1 ticket, no habitat, preferred-type, or home-region bias.
    if (ignoreHabitat)
        return 1;

    // - OOOO3 - Climate tickets: (tickets + 4 * matches) * full matches
    // Wet/dry, sunny/dark, and hot/cold/mild give at most one match each.
    // A tagged family uses the full or partial rules for that group.
    // A family with neither sunny nor dark gets one partial light match when
    // this roll has a sunny or dark tag in play, including evening, morning,
    // and a dark zone. A family with neither wet nor dry gets one partial
    // wetness match when the zone has wet or dry. Those partials add tickets
    // without raising the multiplier, and they are not added on top of a real
    // full or partial match for the same group. Evening and morning still give
    // only one partial light match. Mild is still a full temperature match
    // when neither the family nor the zone is hot or cold. A hot or cold family
    // in a zone with neither hot nor cold gets no temperature match and no
    // temperature multiplier. A full light match
    // hides a partial one. No full match multiplies by 1.
    if (!ignoreClimate)
    {
        u8 famClim = family->climate;
        u8 shared;
        u32 full = 0;
        u32 matches = 0;

        if ((famClim & (C_HOT | C_COLD)) == 0)
            famClim |= C_ROLL_MILD;
        shared = famClim & sRollFullClimate;

        if (shared & C_ROLL_WETNESS)
        {
            full++;
            matches++;
        }
        else if ((family->climate & C_ROLL_WETNESS) == 0 && (sRollFullClimate & C_ROLL_WETNESS))
        {
            matches++;
        }

        if (shared & C_ROLL_TEMP)
        {
            full++;
            matches++;
        }

        if (shared & C_ROLL_LIGHT)
        {
            full++;
            matches++;
        }
        else if (famClim & sRollPartialClimate)
        {
            matches++;
        }
        else if ((family->climate & C_ROLL_LIGHT) == 0
              && ((sRollFullClimate & C_ROLL_LIGHT) || sRollPartialClimate != C_NONE))
        {
            matches++;
        }

        tickets += WILD_CLIMATE_MATCH_TICKETS * matches;
        if (full > 1)
            tickets *= full;
    }

    // Preferred type is a full bonus step after climate, not an extra climate match.
    // The empty-pool fallback skips climate tickets, and this bonus still applies.
    // Match the family sheet types. A dual-type family matches once.
    // This does not admit a family that failed the habitat filters.
    if (pool->preferredType != 0 && (family->types & pool->preferredType) != 0)
        tickets = (tickets + WILD_PREFERRED_TYPE_TICKETS) * WILD_PREFERRED_TYPE_MULT;

    // - OOOO7 - Home-region families (gen→region): (tickets + 5) * 2 in the current region.
    // The 3x value from GetRegionHomeTicketMult is for enemy rosters; here it only says "at home".
    if (GetRegionHomeTicketMult(family->spawn) > 1)
        tickets = (tickets + WILD_HOME_BONUS_TICKETS) * WILD_HOME_TICKET_MULT;
    return tickets;
}

// - OOOO13 - Preferred species
// Resolving an evolved species can take most of a frame, so recent results are
// remembered across pools. Tickets are recomputed at the start of each roll.
#define PREFERRED_MEMO_SIZE 12
#define PREFERRED_NO_FAMILY 0xFFFF

static EWRAM_DATA u16 sPreferredMemoSpecies[PREFERRED_MEMO_SIZE] = {0};
static EWRAM_DATA u16 sPreferredMemoIds[PREFERRED_MEMO_SIZE] = {0};
static EWRAM_DATA u8 sPreferredMemoNext = 0;

// Families admitted for the current roll, and their tickets.
static EWRAM_DATA u16 sPreferredIds[WILD_PREFERRED_MAX] = {0};
static EWRAM_DATA u32 sPreferredTickets[WILD_PREFERRED_MAX] = {0};
static EWRAM_DATA u8 sPreferredActive = 0;

// True when `from` can evolve into `target`, directly or through one middle stage.
static bool8 SpeciesEvolvesInto(enum Species from, enum Species target)
{
    const struct Evolution *evo;
    const struct Evolution *next;

    evo = GetSpeciesEvolutions(from);
    if (evo == NULL)
        return FALSE;

    for (; evo->method != EVOLUTIONS_END; evo++)
    {
        if (evo->targetSpecies == target)
            return TRUE;
        if (!WildSpeciesCanAppear(evo->targetSpecies))
            continue;
        next = GetSpeciesEvolutions(evo->targetSpecies);
        if (next == NULL)
            continue;
        for (; next->method != EVOLUTIONS_END; next++)
        {
            if (next->targetSpecies == target)
                return TRUE;
        }
    }
    return FALSE;
}

static bool8 ListedFormMatches(enum Species listed, enum Species species, bool8 viaEvolution)
{
    if (listed == species)
        return TRUE;
    return viaEvolution && WildSpeciesCanAppear(listed) && SpeciesEvolvesInto(listed, species);
}

static bool8 FormListMatches(const struct WildFamilyForm *forms, enum Species species, bool8 viaEvolution)
{
    if (forms == NULL)
        return FALSE;
    for (; forms->species != SPECIES_NONE; forms++)
    {
        if (ListedFormMatches(forms->species, species, viaEvolution))
            return TRUE;
    }
    return FALSE;
}

static const struct WildFamilyInfo *FindFamilyListingForm(enum Species species, bool8 viaEvolution)
{
    u32 i;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        const struct WildFamilyInfo *family = &gWildFamilies[i];
        const struct WildFamilyStageForms *stage = family->stageForms;

        if (FormListMatches(family->forms, species, viaEvolution))
            return family;
        if (stage == NULL)
            continue;
        for (; stage->stage != SPECIES_NONE; stage++)
        {
            if (ListedFormMatches(stage->stage, species, viaEvolution) || FormListMatches(stage->forms, species, viaEvolution))
                return family;
        }
    }
    return NULL;
}

static const struct WildFamilyInfo *FindFamilyByEvolution(enum Species species)
{
    const struct Evolution *evo;
    u32 i;

    // An earlier stage, such as a baby whose family is named for the next stage.
    evo = GetSpeciesEvolutions(species);
    if (evo != NULL)
    {
        for (; evo->method != EVOLUTIONS_END; evo++)
        {
            const struct WildFamilyInfo *family = GetWildFamilyBySpawn(evo->targetSpecies);

            if (family != NULL)
                return family;
        }
    }

    // A later stage of a family.
    for (i = 0; i < gWildFamilyCount; i++)
    {
        if (WildSpeciesCanAppear(gWildFamilies[i].spawn) && SpeciesEvolvesInto(gWildFamilies[i].spawn, species))
            return &gWildFamilies[i];
    }
    return NULL;
}

// - OOOO13 - Match a listed species to its wild family
static const struct WildFamilyInfo *FindPreferredFamily(enum Species species)
{
    const struct WildFamilyInfo *family;
    enum Species lookup = species;

    while (TRUE)
    {
        family = GetWildFamilyBySpawn(lookup);
        if (family == NULL)
            family = FindFamilyListingForm(lookup, FALSE);
        if (family != NULL)
            return family;
        // The evolution and form tables need an enabled species.
        if (!WildSpeciesCanAppear(lookup))
            return NULL;
        family = FindFamilyByEvolution(lookup);
        if (family != NULL)
            return family;

        // An unlisted alternate form belongs with its base form.
        if (lookup != species || GetBaseSpecies(species) == species)
            break;
        lookup = GetBaseSpecies(species);
    }

    // Last, a later stage of a listed form, such as Mr. Rime from Galarian Mr. Mime.
    return FindFamilyListingForm(lookup, TRUE);
}

static u16 ResolvePreferredSpecies(enum Species species)
{
    const struct WildFamilyInfo *family;
    u32 i;
    u16 id;

    for (i = 0; i < PREFERRED_MEMO_SIZE; i++)
    {
        if (sPreferredMemoSpecies[i] == species)
            return sPreferredMemoIds[i];
    }

    family = FindPreferredFamily(species);
    id = (family != NULL) ? family - gWildFamilies : PREFERRED_NO_FAMILY;
    sPreferredMemoSpecies[sPreferredMemoNext] = species;
    sPreferredMemoIds[sPreferredMemoNext] = id;
    sPreferredMemoNext = (sPreferredMemoNext + 1) % PREFERRED_MEMO_SIZE;
    return id;
}

static bool8 IsPreferredFamily(const struct WildFamilyInfo *family)
{
    u32 i;

    for (i = 0; i < sPreferredActive; i++)
    {
        if (&gWildFamilies[sPreferredIds[i]] == family)
            return TRUE;
    }
    return FALSE;
}

// - OOOO13 - Ordinary scans skip preferred families, which are added separately.
static bool8 NativeFamilyFitsZone(const struct WildFamilyInfo *family, const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate)
{
    if (!FamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate))
        return FALSE;
    return sPreferredActive == 0 || !IsPreferredFamily(family);
}

// Tier T_0 selects every preferred family; only Wild Weights Off uses that.
static u32 PreferredTicketsIn(u32 index, u8 tier)
{
    u8 own = gWildFamilies[sPreferredIds[index]].tier;

    // - OOOO13 - T_1..T_4 families share every T_1..T_4 roll. Legends stay in their own tier.
    if (tier == T_0 || own == tier || (own <= T_4 && tier <= T_4))
        return sPreferredTickets[index];
    return 0;
}

static u32 CountPreferredTickets(u8 tier)
{
    u32 i;
    u32 sum = 0;

    for (i = 0; i < sPreferredActive; i++)
        sum += PreferredTicketsIn(i, tier);
    return sum;
}

// - OOOO13 - Pick from the preferred share of a roll
// Returns NULL, with that share consumed, when the roll lands past it.
static const struct WildFamilyInfo *PickPreferredFamily(u8 tier, u32 *roll)
{
    u32 i;

    for (i = 0; i < sPreferredActive; i++)
    {
        u32 tickets = PreferredTicketsIn(i, tier);

        if (*roll < tickets)
            return &gWildFamilies[sPreferredIds[i]];
        *roll -= tickets;
    }
    return NULL;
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
    // - OOOO13 - Preferred tickets, even when the tier is otherwise empty
    u32 total = CountPreferredTickets(tier);

    for (i = 0; i < count; i++)
    {
        const struct WildFamilyInfo *family = TierScanFamily(tier, i);

        if (sTierFamilyListsOverflow && family->tier != tier)
            continue;
        if (!NativeFamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate))
            continue;

        total += FamilyTickets(family, pool, WILD_BASE_TICKETS, ignoreHabitat, ignoreClimate);
    }

    return total;
}

static const struct WildFamilyInfo *PickTierFamily(const struct WildZonePool *pool, u8 tier, bool8 ignoreHabitat, bool8 ignoreClimate, u32 total)
{
    u16 i;
    u16 count = TierScanCount(tier);
    u32 roll = Random32() % total;

    // - OOOO13 - Preferred families own the first tickets
    if (sPreferredActive != 0)
    {
        const struct WildFamilyInfo *preferred = PickPreferredFamily(tier, &roll);

        if (preferred != NULL)
            return preferred;
    }

    for (i = 0; i < count; i++)
    {
        const struct WildFamilyInfo *family = TierScanFamily(tier, i);
        u32 tickets;

        if (sTierFamilyListsOverflow && family->tier != tier)
            continue;
        if (!NativeFamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate))
            continue;

        tickets = FamilyTickets(family, pool, WILD_BASE_TICKETS, ignoreHabitat, ignoreClimate);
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
    // - OOOO13 - Each admitted preferred family is one flat ticket
    u16 total = CountPreferredTickets(T_0);
    u16 roll;

    EnsureTierFamilyLists();
    if (sTierFamilyListsOverflow)
    {
        for (i = 0; i < gWildFamilyCount; i++)
        {
            if (FamilyInMode(&gWildFamilies[i], pool, maxTier, ignoreHabitat, ignoreClimate) && !IsPreferredFamily(&gWildFamilies[i]))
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
                if (NativeFamilyFitsZone(TierScanFamily(tier, i), pool, ignoreHabitat, ignoreClimate))
                    total++;
            }
        }
    }
    if (total == 0)
        return NULL;

    roll = Random() % total;
    if (sPreferredActive != 0)
    {
        u32 wideRoll = roll;
        const struct WildFamilyInfo *preferred = PickPreferredFamily(T_0, &wideRoll);

        if (preferred != NULL)
            return preferred;
        roll = wideRoll;
    }
    if (sTierFamilyListsOverflow)
    {
        for (i = 0; i < gWildFamilyCount; i++)
        {
            if (!FamilyInMode(&gWildFamilies[i], pool, maxTier, ignoreHabitat, ignoreClimate) || IsPreferredFamily(&gWildFamilies[i]))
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

            if (!NativeFamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate))
                continue;
            if (roll == 0)
                return family;
            roll--;
        }
    }
    return NULL;
}

static void BeginPreferredRoll(const struct WildZonePool *pool, u8 maxTier, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area);

// - OOOO1 - Zone roll
static u8 TryRollWildZoneMon(const struct WildZonePool *pool, bool8 ignoreHabitat, bool8 ignoreClimate, u8 rod, struct WildZoneRoll *out)
{
    u8 maxTier = WildEncounterMaxTier();
    u8 tier;
    u8 tried = 0;

    BeginZoneClimateRoll(pool);
    // - OOOO13 - Land, water, and fishing share this setup
    BeginPreferredRoll(pool, maxTier, ignoreHabitat, ignoreClimate, WILD_AREA_LAND);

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
    return NativeFamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate);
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
    // - OOOO13 - Preferred tickets, even when the tier is otherwise empty
    u32 total = CountPreferredTickets(tier);

    NicheFamilyAt(area, 0, &count);
    for (i = 0; i < count; i++)
    {
        const struct WildFamilyInfo *family = NicheFamilyAt(area, i, &count);

        if (family->tier != tier)
            continue;
        if (!NicheFamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate, area))
            continue;

        total += FamilyTickets(family, pool, WILD_BASE_TICKETS, ignoreHabitat, ignoreClimate);
    }

    return total;
}

static const struct WildFamilyInfo *PickNicheTierFamily(const struct WildZonePool *pool, u8 tier, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area, u32 total)
{
    u16 i;
    u16 count = 0;
    u32 roll = Random32() % total;

    // - OOOO13 - Preferred families own the first tickets
    if (sPreferredActive != 0)
    {
        const struct WildFamilyInfo *preferred = PickPreferredFamily(tier, &roll);

        if (preferred != NULL)
            return preferred;
    }

    NicheFamilyAt(area, 0, &count);
    for (i = 0; i < count; i++)
    {
        const struct WildFamilyInfo *family = NicheFamilyAt(area, i, &count);
        u32 tickets;

        if (family->tier != tier)
            continue;
        if (!NicheFamilyFitsZone(family, pool, ignoreHabitat, ignoreClimate, area))
            continue;

        tickets = FamilyTickets(family, pool, WILD_BASE_TICKETS, ignoreHabitat, ignoreClimate);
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
    // - OOOO13 - Each admitted preferred family is one flat ticket
    u16 total = CountPreferredTickets(T_0);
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
    if (sPreferredActive != 0)
    {
        u32 wideRoll = roll;
        const struct WildFamilyInfo *preferred = PickPreferredFamily(T_0, &wideRoll);

        if (preferred != NULL)
            return preferred;
        roll = wideRoll;
    }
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
    // - OOOO13 - Preferred families bypass the cached flagged-only lists
    BeginPreferredRoll(pool, maxTier, ignoreHabitat, ignoreClimate, area);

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

// - OOOO13 - Admit this pool's preferred families for one roll
// `area` is WILD_AREA_HEADBUTT or WILD_AREA_ROCKS for niche rolls.
static void BeginPreferredRoll(const struct WildZonePool *pool, u8 maxTier, bool8 ignoreHabitat, bool8 ignoreClimate, enum WildPokemonArea area)
{
    const enum Species *species;
    bool8 flat;
    u8 count = 0;

    sPreferredActive = 0;
    // Random modes ignore preferred species.
    if (pool->preferredSpecies == NULL || ignoreHabitat)
        return;

    flat = WildEncounterWeightsOff();
    for (species = pool->preferredSpecies; *species != SPECIES_NONE && count < WILD_PREFERRED_MAX; species++)
    {
        const struct WildFamilyInfo *family;
        u16 id = ResolvePreferredSpecies(*species);
        u32 i;
        u32 tickets;

        if (id == PREFERRED_NO_FAMILY)
            continue;
        for (i = 0; i < count; i++)
        {
            if (sPreferredIds[i] == id)
                break;
        }
        if (i < count)
            continue;

        // Ignoring habitat here keeps the generation cap, enabled species,
        // tier range, and caught legend checks. The hot/cold bar still applies,
        // including the empty-pool fallback.
        family = &gWildFamilies[id];
        if (!FamilyInMode(family, pool, maxTier, TRUE, ignoreClimate))
            continue;
        if (FamilyBlockedByClimate(family))
            continue;

        if (flat)
        {
            tickets = 1;
        }
        else
        {
            // - OOOO13 - Start at the bonus, plus the base ticket if the family fits anyway
            tickets = WILD_PREFERRED_BONUS_TICKETS;
            if (((area != WILD_AREA_HEADBUTT && area != WILD_AREA_ROCKS) || FamilyAllowedForNiche(family, area))
             && FamilyFitsZone(family, pool, FALSE, ignoreClimate))
                tickets += WILD_BASE_TICKETS;
            tickets = FamilyTickets(family, pool, tickets, FALSE, ignoreClimate);
        }
        sPreferredIds[count] = id;
        sPreferredTickets[count] = tickets;
        count++;
    }
    sPreferredActive = count;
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

    // Habitat modes: exclude → biome → climate → tiers; if empty, drop climate tickets once.
    // The hot/cold bar stays: a hot zone still excludes cold families, and a cold zone still excludes hot families.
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

// - OOOO14 - Stage zones
void ClearWildStageZoneBans(void)
{
    sStageZoneBanCount = 0;
}

void BanWildStageZoneFamily(const struct WildFamilyInfo *family)
{
    u16 id;

    if (family == NULL || sStageZoneBanCount >= WILD_STAGE_BAN_MAX)
        return;
    if (FamilyStageZoneBanned(family))
        return;

    id = family - gWildFamilies;
    sStageZoneBans[sStageZoneBanCount++] = id;
}

static u8 StageZoneExclude(const struct WildFamilyInfo *family, enum Species species)
{
    const struct WildStageZone *zone;

    if (family->stageZones == NULL)
        return family->exclude;

    for (zone = family->stageZones; zone->species != SPECIES_NONE; zone++)
    {
        if (zone->species == species)
            return zone->exclude;
    }
    return family->exclude;
}

static bool8 StageSpeciesFitsPool(const struct WildFamilyInfo *family, enum Species species, const struct WildZonePool *pool)
{
    if (!WildSpeciesCanAppear(species))
        return FALSE;
    return (StageZoneExclude(family, species) & pool->exclude) == 0;
}

static void SetWildStageSpecies(struct Pokemon *mon, enum Species species)
{
    u8 level;
    u32 experience;

    level = GetMonData(mon, MON_DATA_LEVEL);
    if (level < 1)
        level = 1;
    if (level > MAX_LEVEL)
        level = MAX_LEVEL;

    SetMonData(mon, MON_DATA_SPECIES, &species);
    experience = gExperienceTables[gSpeciesInfo[species].growthRate][level];
    SetMonData(mon, MON_DATA_EXP, &experience);
    SetMonData(mon, MON_DATA_NICKNAME, GetSpeciesName(species));
    CalculateMonStats(mon);
    GiveMonInitialMoveset(mon);
}

static bool8 FormListContains(const struct WildFamilyForm *forms, enum Species species)
{
    if (forms == NULL)
        return FALSE;

    while (forms->species != SPECIES_NONE)
    {
        if (forms->species == species)
            return TRUE;
        forms++;
    }
    return FALSE;
}

// Re-roll the form list, keeping each legal form's share of the 0-1023 range.
static enum Species RollLegalStageForm(const struct WildFamilyInfo *family, const struct WildZonePool *pool)
{
    const struct WildFamilyForm *forms = family->forms;
    u32 total = 0;
    u32 roll;

    if (forms == NULL)
        return SPECIES_NONE;

    while (forms->species != SPECIES_NONE)
    {
        if (StageSpeciesFitsPool(family, forms->species, pool) && forms->end >= forms->start)
            total += (u32)forms->end - forms->start + 1;
        forms++;
    }
    if (total == 0)
        return SPECIES_NONE;

    roll = Random() % total;
    forms = family->forms;
    while (forms->species != SPECIES_NONE)
    {
        if (StageSpeciesFitsPool(family, forms->species, pool) && forms->end >= forms->start)
        {
            u32 weight = (u32)forms->end - forms->start + 1;

            if (roll < weight)
                return forms->species;
            roll -= weight;
        }
        forms++;
    }
    return SPECIES_NONE;
}

static enum Species NearestLegalEarlierStage(const struct WildFamilyInfo *family, enum Species species, const struct WildZonePool *pool)
{
    u8 steps;

    for (steps = 0; steps < 8; steps++)
    {
        enum Species preEvo = GetSpeciesPreEvolution(species);

        if (preEvo == SPECIES_NONE || preEvo == species)
            return SPECIES_NONE;
        species = preEvo;
        if (StageSpeciesFitsPool(family, species, pool))
            return species;
    }
    return SPECIES_NONE;
}

// After evolution and the stage form roll, keep a fitting species or replace it.
// FALSE means this family has no stage that fits, and the caller should ban it.
bool8 ResolveWildStageZone(const struct WildFamilyInfo *family, enum WildPokemonArea area, bool8 ignoreHabitat)
{
    const struct WildZonePool *pool;
    struct Pokemon *mon;
    enum Species current;
    enum Species replacement;

    if (ignoreHabitat || family == NULL || family->stageZones == NULL)
        return TRUE;

    pool = GetZonePool(GetCurrentWildZone(), area);
    if (pool == NULL)
        return TRUE;

    mon = &gParties[B_TRAINER_OPPONENT_A][0];
    current = GetMonData(mon, MON_DATA_SPECIES);
    if (StageSpeciesFitsPool(family, current, pool))
        return TRUE;

    if (FormListContains(family->forms, current))
        replacement = RollLegalStageForm(family, pool);
    else
        replacement = NearestLegalEarlierStage(family, current, pool);

    if (replacement == SPECIES_NONE)
        return FALSE;

    SetWildStageSpecies(mon, replacement);
    return TRUE;
}
