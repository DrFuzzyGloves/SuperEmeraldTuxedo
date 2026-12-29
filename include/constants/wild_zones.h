#ifndef GUARD_CONSTANTS_WILD_ZONES_H
#define GUARD_CONSTANTS_WILD_ZONES_H

#include "constants/wild_families.h"

// - OOOO6 - Zone sheet layout
// One battle kind on a map.
// exclude       Channel vetoes (X_*). Family dropped if it shares any.
//               X_NONE shares no bits, so that family passes every exclude check.
// biome         Positive match; family needs at least one shared B_*.
// climate       Climate matches and the remaining exclusions. See FamilyFitsZone.
//               Matches change tickets (see Wild tickets below). On a sunny zone:
//               day matches sunny; evening matches sunny, with dark partial;
//               morning matches dark, with sunny partial; night matches dark.
//               A family with neither light tag gets one partial light match
//               when the roll has a light tag. A family with neither wet/dry
//               tag gets one partial wetness match when the zone has wet or dry.
// preferredSpecies  Optional favored families. See PREFERRED below. Omitted means none.
// preferredType Optional type flags, using the same F_* masks as families.
//               Omitted means 0 and does nothing. A match weights families
//               already in the roll. See Wild tickets below.
// A missing pointer means this map does not have that kind of battle.
// A roll uses exclude, biome, climate, the optional preferredSpecies,
// and the optional preferredType.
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
    // Optional preferred type. 0 when omitted.
    u32 preferredType;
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
// It starts with WILD_PREFERRED_BONUS_TICKETS, plus WILD_BASE_TICKETS when the
// family would normally fit the pool, then uses the ticket formula below.
// A T_1..T_4 family joins every T_1..T_4 roll, so a tier with no other family
// gives the preferred one. A T_5..T_7 family is only boosted in its own tier.
// Wild Weights Off still admits the family, with one ticket like any other.
// Random modes ignore this field.
#define WILD_PREFERRED_MAX           8

// The list ends with SPECIES_NONE so the roll knows where to stop.
#define PREFERRED(...) (const enum Species[]){ __VA_ARGS__, SPECIES_NONE }

// preferredType is optional. Syntax matches the family type flags:
//   .preferredType = F_WATER,
// Omitted means none. A family matches when
// (family->types & pool->preferredType) != 0, using the family sheet types.
// A dual-type family matches once. Preferred type does not admit a family
// that failed the habitat filters. It only weights families already in the roll.

// - OOOO3 - Wild tickets (Habitat modes with Wild Weights on)
// 1. A family that fits starts with WILD_BASE_TICKETS.
// 2. A preferred family starts with WILD_PREFERRED_BONUS_TICKETS, plus
//    WILD_BASE_TICKETS if it also fits.
// 3. tickets = (tickets + WILD_CLIMATE_MATCH_TICKETS * matches) * full matches.
//    matches counts full and partial matches. With no full match, multiply by 1.
//    A missing sunny/dark pair, or a missing wet/dry pair, is one partial match
//    for that group when the roll has that climate in play. Partials add the
//    flat tickets and do not raise the multiplier.
// 4. Preferred type, after climate and before home region:
//    tickets = (tickets + WILD_PREFERRED_TYPE_TICKETS) * WILD_PREFERRED_TYPE_MULT.
//    This is a full bonus step, not an extra climate match. Omitted preferredType
//    is 0 and does nothing. Preferred species still get this bonus when their
//    family types match, because they already go through FamilyTickets.
//    The empty-pool fallback skips climate tickets, and this bonus still applies.
// 5. Home region: (tickets + WILD_HOME_BONUS_TICKETS) * WILD_HOME_TICKET_MULT.
// Wild Weights Off stays one flat ticket. Random mode returns 1 and ignores
// preferredType.
// - OOOO7 - The home-region numbers below apply to wild rolls only.
// - OOOO13 - WILD_PREFERRED_BONUS_TICKETS is the preferred species bonus.
#define WILD_BASE_TICKETS            1
#define WILD_PREFERRED_BONUS_TICKETS 20
#define WILD_CLIMATE_MATCH_TICKETS   4
#define WILD_PREFERRED_TYPE_TICKETS  4
#define WILD_PREFERRED_TYPE_MULT     2
#define WILD_HOME_BONUS_TICKETS      5
#define WILD_HOME_TICKET_MULT        2

extern const struct WildZoneInfo gWildZones[];
extern const u32 gWildZoneCount;

#endif // GUARD_CONSTANTS_WILD_ZONES_H
