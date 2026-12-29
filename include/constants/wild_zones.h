#ifndef GUARD_CONSTANTS_WILD_ZONES_H
#define GUARD_CONSTANTS_WILD_ZONES_H

#include "constants/wild_families.h"

// - OOOO6 - Zone sheet layout
// One battle kind on a map.
// exclude       Channel vetoes (X_*). Family dropped if it shares any.
// biome         Positive match; family needs at least one shared B_*.
// climate       Climate weights and the remaining exclusions. See FamilyFitsZone.
//               A sunny zone weighs sunny families 8x by day and 2x in the evening.
//               Morning gives sunny and dark families the same weight. Night matches dark.
// preferredSpecies  Optional favored families. See PREFERRED below. Omitted means none.
// A missing pointer means this map does not have that kind of battle.
// Type masks are not part of a zone. A roll uses exclude, biome, climate,
// and the optional preferredSpecies.
// Rock smash uses rock. Headbutt uses headbutt. Stock Johto headbutt tables
// live in the rock-smash slot, but the habitat pools are separate.
struct WildZonePool
{
    u8 exclude;
    u16 biome;
    u8 climate;
    u8 encounterRate;
    // - OOOO13 - Preferred species for this pool (NULL when omitted)
    const enum Species *preferredSpecies;
};

struct WildZoneInfo
{
    u16 map;
    const struct WildZonePool *land;
    const struct WildZonePool *water;
    const struct WildZonePool *fishing;
    const struct WildZonePool *rock;
    const struct WildZonePool *headbutt;
};

#define ZONE(...) &(const struct WildZonePool){ __VA_ARGS__ }

// - OOOO13 - Preferred species
// Favor a few families in one pool without making them exclusive:
//   .land = ZONE(.exclude = X_UNDERWATER, .biome = B_CAVE, .climate = C_DARK,
//                .encounterRate = 10, .preferredSpecies = PREFERRED(SPECIES_X, SPECIES_Y)),
// No comma after the last species inside PREFERRED(...).
//
// Matching: each species selects its wild family. An exact family spawn wins,
// then an entry in a family's forms or stageForms, then a family in the same
// evolution line (baby, earlier, or later stage). An unlisted alternate form
// falls back to its base form. A species with no such link to a family is
// ignored; list the family's spawn instead (e.g. Meltan, since Melmetal has no link).
// A family listed twice counts once, and it spawns at its usual stage and form.
// At most WILD_PREFERRED_MAX families are used per pool.
//
// Habitat modes: a preferred family skips the exclude, biome, biome-ban, and
// hot/cold filters, and needs no headbutt or rockSmash flag. The generation cap,
// disabled species, the mode's max tier, and caught legends still apply.
// Tickets = (matching biomes + WILD_PREFERRED_BONUS_TICKETS) * home region * climate.
// Matching biomes only count when the family would normally fit the pool.
// A T_1..T_4 family joins every T_1..T_4 roll, so a tier with no other family
// gives the preferred one. A T_5..T_7 family is only boosted in its own tier.
// Wild Weights Off still admits the family, with one ticket like any other.
// Random modes ignore this field.
#define WILD_PREFERRED_BONUS_TICKETS 20
#define WILD_PREFERRED_MAX           8

// The list ends with SPECIES_NONE so the roll knows where to stop.
#define PREFERRED(...) (const enum Species[]){ __VA_ARGS__, SPECIES_NONE }

extern const struct WildZoneInfo gWildZones[];
extern const u32 gWildZoneCount;

#endif // GUARD_CONSTANTS_WILD_ZONES_H
