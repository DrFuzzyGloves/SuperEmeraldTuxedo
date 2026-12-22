#ifndef GUARD_FOLLOWER_SMART_EXCEPTIONS_H
#define GUARD_FOLLOWER_SMART_EXCEPTIONS_H

#include "global.h"
#include "constants/region_map_sections.h"
#include "constants/maps.h"

// SMART follower mode: hide the party lead on building primary tilesets
// (marts, centers, houses, gyms, and similar indoors).
// Add entries here to keep the follower out anyway (battle dungeons, etc.).

struct FollowerSmartMapException
{
    u8 mapGroup;
    u8 mapNum;
};

// Terminator: mapGroup == 0xFF
static const struct FollowerSmartMapException sFollowerSmartMapExceptions[] =
{
    // Example: { MAP_GROUP(MAP_ROCKET_HIDEOUT_B1F), MAP_NUM(MAP_ROCKET_HIDEOUT_B1F) },
    { 0xFF, 0xFF },
};

// Terminator: MAPSEC_NONE. u16 so Johto/Sinnoh sections (>= 0x100) can be listed.
static const u16 sFollowerSmartZoneExceptions[] =
{
    // Example: MAPSEC_ROCKET_HIDEOUT,
    MAPSEC_NONE,
};

#endif // GUARD_FOLLOWER_SMART_EXCEPTIONS_H
