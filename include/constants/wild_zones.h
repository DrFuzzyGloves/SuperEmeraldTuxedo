#ifndef GUARD_CONSTANTS_WILD_ZONES_H
#define GUARD_CONSTANTS_WILD_ZONES_H

#include "constants/wild_families.h"

// One battle kind on a map.
// exclude       Channel vetoes (X_*). Family dropped if it shares any.
// biome         Positive match; family needs at least one shared B_*.
// climate       Climate weights and the remaining exclusions. See FamilyFitsZone.
//               At night a sunny zone is matched as dark.
// A missing pointer means this map does not have that kind of battle.
// Type masks are not part of a zone. A roll uses exclude, biome, and climate.
// Rock smash uses rock. Headbutt uses headbutt. Stock Johto headbutt tables
// live in the rock-smash slot, but the habitat pools are separate.
struct WildZonePool
{
    u8 exclude;
    u16 biome;
    u8 climate;
    u8 encounterRate;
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

extern const struct WildZoneInfo gWildZones[];
extern const u32 gWildZoneCount;

#endif // GUARD_CONSTANTS_WILD_ZONES_H
