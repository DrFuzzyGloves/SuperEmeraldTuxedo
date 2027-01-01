//
// - OOOO6 - Zone sheet
// Wild zone sheet (Exclude / Biome / Climate).
// Rolls use exclude, biome, climate, the optional preferredSpecies,
// and the optional preferredType.
//
// One block is one map. Hoenn, then FireRed, Johto, and Sinnoh. LeafGreen shares Kanto maps.
//
// exclude       X_* channel vetoes (required). Land/rock/headbutt: X_UNDERWATER;
//               water: X_LAND; fishing: X_LAND|X_OPENAIR; caves/interiors: +X_OPENAIR.
//               Headbutt is an open-air tree pool. Rock smash stays on rock.
// biome         Prefer one B_* (Cave/Forest/Safari/Rocky/Water/Urban/Grass).
// climate       C_WET xor C_DRY; C_SUNNY xor C_DARK; C_HOT or C_COLD or neither.
//               Hot excludes cold, cold excludes hot. A zone with neither still
//               allows hot and cold families, with no temperature match or
//               temperature multiplier. Mild matches when neither is hot nor cold.
//               The empty-pool fallback still keeps the hot/cold bar.
//               Cave excludes sunny-tagged families. Water excludes dry-tagged families.
// encounterRate  unchanged.
//
// - OOOO3 - Wild tickets
//               A fitting family starts with 1 ticket, however many biomes match.
//               tickets = (tickets + 4 * matches) * full matches (x1 with none).
//               One match at most from each of wet/dry, sunny/dark, hot/cold/mild.
//               C_DARK maps match dark families at every hour. On a C_SUNNY map
//               day matches sunny; evening matches sunny, dark partial;
//               morning matches dark, sunny partial; night matches dark.
//               A partial match adds 4 but does not raise the multiplier.
// preferredType Optional: .preferredType = F_WATER,
//               Omit it for none. Uses the same F_* flags as the family sheet.
//               A family matches when its types share a bit with this field.
//               A dual-type family matches once. Omitted means none.
//               On a match, after climate and before home region:
//               tickets = (tickets + 4) * 2.
//               This weights families already in the roll. It does not admit
//               a family that failed the habitat filters.
// - OOOO7 - Home-region tickets
//               Home-region families then get (tickets + 5) * 2.
//               0/1/2/3 matches: 1/5/18/39 tickets, or 12/20/46/88 at home.
//               A matching preferred type after a 1-ticket no-climate result
//               becomes (1 + 4) * 2 = 10, or (10 + 5) * 2 = 30 at home.
//
// - OOOO13 - Preferred species (Habitat modes only)
// preferredSpecies  Optional: .preferredSpecies = PREFERRED(SPECIES_X, SPECIES_Y),
//               Omit it for none. Put this line inside one ZONE(...) and leave
//               no comma after the last species within PREFERRED(...).
//               Each species picks its wild family, so an evolved, baby, or
//               alternate member works too. The family spawns as usual.
//               Up to WILD_PREFERRED_MAX (8) families per pool.
//               It ignores this pool's exclude, biome, and climate ticket filters
//               and needs no headbutt or rockSmash flag. The hot/cold bar still
//               applies. Generation cap, disabled species, max tier, and caught
//               legend rules still apply.
//               It starts with WILD_PREFERRED_BONUS_TICKETS (20) tickets, or 21
//               if it fits the pool anyway, before the climate, preferred type,
//               and home steps. A preferred family still gets the preferred type
//               bonus when its family types match.
//               T_1..T_4 families join every T_1..T_4 roll. T_5..T_7 families
//               are only boosted inside their own tier.
//               Wild Weights Off admits it at the usual one ticket.
//
#include "constants/wild_zones.h"
const struct WildZoneInfo gWildZones[] =
{
// Hoenn
{ .map = MAP_ROUTE101, // gRoute101
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE102, // gRoute102
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE103, // gRoute103
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE104, // gRoute104
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE105, // gRoute105
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE110, // gRoute110
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE111, // gRoute111
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY | C_HOT,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY | C_HOT,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE112, // gRoute112
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY | C_HOT,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE113, // gRoute113
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE114, // gRoute114
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_DARK | C_HOT,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_HOT,
.encounterRate = 30,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE116, // gRoute116
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE117, // gRoute117
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE118, // gRoute118
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE124, // gRoute124
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_PETALBURG_WOODS, // gPetalburgWoods
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_RUSTURF_TUNNEL, // gRusturfTunnel
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_GRANITE_CAVE_1F, // gGraniteCave_1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_GRANITE_CAVE_B1F, // gGraniteCave_B1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_PYRE_1F, // gMtPyre_1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_VICTORY_ROAD_1F, // gVictoryRoad_1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_SAFARI_ZONE_SOUTH, // gSafariZone_South
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 25,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_UNDERWATER_ROUTE126, // gUnderwater_Route126
.water = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 4,
),
},
{ .map = MAP_ABANDONED_SHIP_ROOMS_B1F, // gAbandonedShip_Rooms_B1F
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_GRANITE_CAVE_B2F, // gGraniteCave_B2F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 20,
),
},
{ .map = MAP_FIERY_PATH, // gFieryPath
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_METEOR_FALLS_B1F_2R, // gMeteorFalls_B1F_2R
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 30,
),
},
{ .map = MAP_JAGGED_PASS, // gJaggedPass
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE106, // gRoute106
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE107, // gRoute107
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE108, // gRoute108
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE109, // gRoute109
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE115, // gRoute115
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_NEW_MAUVILLE_INSIDE, // gNewMauville_Inside
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_ROUTE119, // gRoute119
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_WET | C_SUNNY,
.encounterRate = 15,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE120, // gRoute120
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE121, // gRoute121
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE122, // gRoute122
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE123, // gRoute123
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_MT_PYRE_2F, // gMtPyre_2F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_PYRE_3F, // gMtPyre_3F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_PYRE_4F, // gMtPyre_4F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_PYRE_5F, // gMtPyre_5F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_PYRE_6F, // gMtPyre_6F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_PYRE_EXTERIOR, // gMtPyre_Exterior
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_PYRE_SUMMIT, // gMtPyre_Summit
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_GRANITE_CAVE_STEVENS_ROOM, // gGraniteCave_StevensRoom
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_ROUTE125, // gRoute125
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE126, // gRoute126
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE127, // gRoute127
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE128, // gRoute128
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE129, // gRoute129
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE130, // gRoute130
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE131, // gRoute131
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE132, // gRoute132
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE133, // gRoute133
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE134, // gRoute134
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
},
{ .map = MAP_ABANDONED_SHIP_HIDDEN_FLOOR_CORRIDORS, // gAbandonedShip_HiddenFloorCorridors
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_SEAFLOOR_CAVERN_ROOM1, // gSeafloorCavern_Room1
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 20,
),
},
{ .map = MAP_SEAFLOOR_CAVERN_ROOM2, // gSeafloorCavern_Room2
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 20,
),
},
{ .map = MAP_SEAFLOOR_CAVERN_ROOM3, // gSeafloorCavern_Room3
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 20,
),
},
{ .map = MAP_SEAFLOOR_CAVERN_ROOM4, // gSeafloorCavern_Room4
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 20,
),
},
{ .map = MAP_SEAFLOOR_CAVERN_ROOM5, // gSeafloorCavern_Room5
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 30,
),
},
{ .map = MAP_SEAFLOOR_CAVERN_ROOM6, // gSeafloorCavern_Room6
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_SEAFLOOR_CAVERN_ROOM7, // gSeafloorCavern_Room7
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_SEAFLOOR_CAVERN_ROOM8, // gSeafloorCavern_Room8
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 30,
),
},
{ .map = MAP_SEAFLOOR_CAVERN_ENTRANCE, // gSeafloorCavern_Entrance
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_CAVE_OF_ORIGIN_ENTRANCE, // gCaveOfOrigin_Entrance
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 4,
),
},
{ .map = MAP_CAVE_OF_ORIGIN_1F, // gCaveOfOrigin_1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 4,
),
},
{ .map = MAP_CAVE_OF_ORIGIN_UNUSED_RUBY_SAPPHIRE_MAP1, // gCaveOfOrigin_UnusedRubySapphireMap1
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 4,
),
},
{ .map = MAP_CAVE_OF_ORIGIN_UNUSED_RUBY_SAPPHIRE_MAP2, // gCaveOfOrigin_UnusedRubySapphireMap2
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 4,
),
},
{ .map = MAP_CAVE_OF_ORIGIN_UNUSED_RUBY_SAPPHIRE_MAP3, // gCaveOfOrigin_UnusedRubySapphireMap3
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 4,
),
},
{ .map = MAP_NEW_MAUVILLE_ENTRANCE, // gNewMauville_Entrance
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SAFARI_ZONE_SOUTHWEST, // gSafariZone_Southwest
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 25,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 9,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 35,
),
},
{ .map = MAP_SAFARI_ZONE_NORTH, // gSafariZone_North
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 25,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 25,
),
},
{ .map = MAP_SAFARI_ZONE_NORTHWEST, // gSafariZone_Northwest
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 25,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 9,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 35,
),
},
{ .map = MAP_VICTORY_ROAD_B1F, // gVictoryRoad_B1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_VICTORY_ROAD_B2F, // gVictoryRoad_B2F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_METEOR_FALLS_1F_1R, // gMeteorFalls_1F_1R
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 30,
),
},
{ .map = MAP_METEOR_FALLS_1F_2R, // gMeteorFalls_1F_2R
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 30,
),
},
{ .map = MAP_METEOR_FALLS_B1F_1R, // gMeteorFalls_B1F_1R
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 30,
),
},
{ .map = MAP_SHOAL_CAVE_LOW_TIDE_STAIRS_ROOM, // gShoalCave_LowTideStairsRoom
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_SHOAL_CAVE_LOW_TIDE_LOWER_ROOM, // gShoalCave_LowTideLowerRoom
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_SHOAL_CAVE_LOW_TIDE_INNER_ROOM, // gShoalCave_LowTideInnerRoom
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM, // gShoalCave_LowTideEntranceRoom
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_LILYCOVE_CITY, // gLilycoveCity
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_DEWFORD_TOWN, // gDewfordTown
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_SLATEPORT_CITY, // gSlateportCity
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MOSSDEEP_CITY, // gMossdeepCity
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_PACIFIDLOG_TOWN, // gPacifidlogTown
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_EVER_GRANDE_CITY, // gEverGrandeCity
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_PETALBURG_CITY, // gPetalburgCity
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 1,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_UNDERWATER_ROUTE124, // gUnderwater_Route124
.water = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 4,
),
},
{ .map = MAP_SHOAL_CAVE_LOW_TIDE_ICE_ROOM, // gShoalCave_LowTideIceRoom
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_SKY_PILLAR_1F, // gSkyPillar_1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_SOOTOPOLIS_CITY, // gSootopolisCity
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 1,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SKY_PILLAR_3F, // gSkyPillar_3F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_SKY_PILLAR_5F, // gSkyPillar_5F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_SAFARI_ZONE_SOUTHEAST, // gSafariZone_Southeast
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 25,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 9,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 35,
),
},
{ .map = MAP_SAFARI_ZONE_NORTHEAST, // gSafariZone_Northeast
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 25,
),
.rock = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 25,
),
},
{ .map = MAP_MAGMA_HIDEOUT_1F, // gMagmaHideout_1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MAGMA_HIDEOUT_2F_1R, // gMagmaHideout_2F_1R
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MAGMA_HIDEOUT_2F_2R, // gMagmaHideout_2F_2R
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MAGMA_HIDEOUT_3F_1R, // gMagmaHideout_3F_1R
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MAGMA_HIDEOUT_3F_2R, // gMagmaHideout_3F_2R
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MAGMA_HIDEOUT_4F, // gMagmaHideout_4F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MAGMA_HIDEOUT_3F_3R, // gMagmaHideout_3F_3R
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MAGMA_HIDEOUT_2F_3R, // gMagmaHideout_2F_3R
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MIRAGE_TOWER_1F, // gMirageTower_1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MIRAGE_TOWER_2F, // gMirageTower_2F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MIRAGE_TOWER_3F, // gMirageTower_3F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_MIRAGE_TOWER_4F, // gMirageTower_4F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_DESERT_UNDERPASS, // gDesertUnderpass
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_ARTISAN_CAVE_B1F, // gArtisanCave_B1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_ARTISAN_CAVE_1F, // gArtisanCave_1F
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_METEOR_FALLS_STEVENS_CAVE, // gMeteorFalls_StevensCave
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 30,
),
},
{ .map = MAP_ALTERING_CAVE, // gAlteringCave
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
// FireRed
{ .map = MAP_VIRIDIAN_FOREST, // sViridianForest_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_DARK,
.encounterRate = 14,
),
},
{ .map = MAP_MT_MOON_1F, // sMtMoon1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_MT_MOON_B1F, // sMtMoonB1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 5,
),
},
{ .map = MAP_MT_MOON_B2F, // sMtMoonB2F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_SSANNE_EXTERIOR, // sSSAnneExterior_FireRed
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 1,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_DIGLETTS_CAVE_B1F, // sDiglettsCaveB1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 5,
),
},
{ .map = MAP_VICTORY_ROAD_1F_FRLG, // sVictoryRoad1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_VICTORY_ROAD_2F, // sVictoryRoad2F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_VICTORY_ROAD_3F, // sVictoryRoad3F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_POKEMON_MANSION_1F, // sPokemonMansion1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_POKEMON_MANSION_2F, // sPokemonMansion2F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_POKEMON_MANSION_3F, // sPokemonMansion3F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_POKEMON_MANSION_B1F, // sPokemonMansionB1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 5,
),
},
{ .map = MAP_SAFARI_ZONE_CENTER, // sSafariZoneCenter_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_SAFARI_ZONE_EAST, // sSafariZoneEast_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_SAFARI_ZONE_NORTH_FRLG, // sSafariZoneNorth_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_SAFARI_ZONE_WEST, // sSafariZoneWest_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_CERULEAN_CAVE_1F, // sCeruleanCave1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 20,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 50,
),
},
{ .map = MAP_CERULEAN_CAVE_2F, // sCeruleanCave2F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 50,
),
},
{ .map = MAP_CERULEAN_CAVE_B1F, // sCeruleanCaveB1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 20,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 50,
),
},
{ .map = MAP_ROCK_TUNNEL_1F, // sRockTunnel1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_ROCK_TUNNEL_B1F, // sRockTunnelB1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 50,
),
},
{ .map = MAP_SEAFOAM_ISLANDS_1F, // sSeafoamIslands1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_SEAFOAM_ISLANDS_B1F, // sSeafoamIslandsB1F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_SEAFOAM_ISLANDS_B2F, // sSeafoamIslandsB2F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_SEAFOAM_ISLANDS_B3F, // sSeafoamIslandsB3F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_SEAFOAM_ISLANDS_B4F, // sSeafoamIslandsB4F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_POKEMON_TOWER_3F, // sPokemonTower3F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 2,
),
},
{ .map = MAP_POKEMON_TOWER_4F, // sPokemonTower4F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 4,
),
},
{ .map = MAP_POKEMON_TOWER_5F, // sPokemonTower5F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 6,
),
},
{ .map = MAP_POKEMON_TOWER_6F, // sPokemonTower6F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 8,
),
},
{ .map = MAP_POKEMON_TOWER_7F, // sPokemonTower7F_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_POWER_PLANT, // sPowerPlant_FireRed
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 7,
),
},
{ .map = MAP_ROUTE1, // sRoute1_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE2, // sRoute2_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE3, // sRoute3_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE4, // sRoute4_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE5, // sRoute5_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE6, // sRoute6_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE7, // sRoute7_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE8, // sRoute8_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE9, // sRoute9_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE10, // sRoute10_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE11, // sRoute11_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE12, // sRoute12_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE13, // sRoute13_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE14, // sRoute14_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE15, // sRoute15_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE16, // sRoute16_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE17, // sRoute17_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE18, // sRoute18_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 21,
),
},
{ .map = MAP_ROUTE19, // sRoute19_FireRed
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE20, // sRoute20_FireRed
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE21_NORTH, // sRoute21North_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 14,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE21_SOUTH, // sRoute21South_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 14,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE22, // sRoute22_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE23, // sRoute23_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE24, // sRoute24_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE25, // sRoute25_FireRed
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_WET | C_SUNNY,
.encounterRate = 21,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 2,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_PALLET_TOWN, // sPalletTown_FireRed
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 1,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_VIRIDIAN_CITY, // sViridianCity_FireRed
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 1,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_CERULEAN_CITY, // sCeruleanCity_FireRed
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 1,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_VERMILION_CITY, // sVermilionCity_FireRed
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 1,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_CELADON_CITY, // sCeladonCity_FireRed
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 1,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_FUCHSIA_CITY, // sFuchsiaCity_FireRed
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 1,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_CINNABAR_ISLAND, // sCinnabarIsland_FireRed
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 1,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 10,
),
},
// Johto
{ .map = MAP_AZALEA_TOWN_HNS, // MAP_AZALEA_TOWN_HNS
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_BLACKTHORN_CITY_HNS, // MAP_BLACKTHORN_CITY_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 0,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_BURNED_TOWER_1F_HNS, // MAP_BURNED_TOWER_1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_BURNED_TOWER_B1F_HNS, // MAP_BURNED_TOWER_B1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_CHERRYGROVE_CITY_HNS, // MAP_CHERRYGROVE_CITY_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 0,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_CIANWOOD_CITY_HNS, // MAP_CIANWOOD_CITY_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 0,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_CLIFF_EDGE_CAVE_HNS, // MAP_CLIFF_EDGE_CAVE_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_CLIFF_EDGE_GATE_HNS, // MAP_CLIFF_EDGE_GATE_HNS
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
},
{ .map = MAP_DARK_CAVE_NORTH_SIDE_HNS, // MAP_DARK_CAVE_NORTH_SIDE_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_DARK_CAVE_SOUTH_SIDE_HNS, // MAP_DARK_CAVE_SOUTH_SIDE_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 5,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_DRAGONS_DEN_CAVERN_HNS, // MAP_DRAGONS_DEN_CAVERN_HNS
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_ECRUTEAK_CITY_HNS, // MAP_ECRUTEAK_CITY_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 0,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_GOLDENROD_CITY_HNS, // MAP_GOLDENROD_CITY_HNS
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ICE_PATH_1F_HNS, // MAP_ICE_PATH_1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_ICE_PATH_B1F_HNS, // MAP_ICE_PATH_B1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_ICE_PATH_B2F_HNS, // MAP_ICE_PATH_B2F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_ICE_PATH_B3F_HNS, // MAP_ICE_PATH_B3F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_ICE_PATH_B4F_HNS, // MAP_ICE_PATH_B4F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_ILEX_FOREST_HNS, // MAP_ILEX_FOREST_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_LAKE_OF_RAGE_HNS, // MAP_LAKE_OF_RAGE_HNS
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_WET | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_LAKE_OF_RAGE_LOW_TIDE_HNS, // MAP_LAKE_OF_RAGE_LOW_TIDE_HNS
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_WET | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_MAHOGANYTOWN_HNS, // MAP_MAHOGANYTOWN_HNS
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_MT_MORTAR_1F_NORTH_HNS, // MAP_MT_MORTAR_1F_NORTH_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_MT_MORTAR_1F_SOUTH_HNS, // MAP_MT_MORTAR_1F_SOUTH_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_MT_MORTAR_2F_HNS, // MAP_MT_MORTAR_2F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_MT_MORTAR_B1F_HNS, // MAP_MT_MORTAR_B1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_MT_SILVER_1F_ITEM_ROOM_HNS, // MAP_MT_SILVER_1F_ITEM_ROOM_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_MT_SILVER_1F_MOLTRES_ROOM_HNS, // MAP_MT_SILVER_1F_MOLTRES_ROOM_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_MT_SILVER_1F_WATERFALL_ROOM_HNS, // MAP_MT_SILVER_1F_WATERFALL_ROOM_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_MT_SILVER_2F_HNS, // MAP_MT_SILVER_2F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_MT_SILVER_3F_HNS, // MAP_MT_SILVER_3F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_SILVER_MOUNTAIN_SIDE_HNS, // MAP_MT_SILVER_MOUNTAIN_SIDE_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_ROCKY,
.climate = C_DRY | C_DARK,
.encounterRate = 60,
),
},
{ .map = MAP_MT_SILVER_OUTSIDE_HNS, // MAP_MT_SILVER_OUTSIDE_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_ROCKY,
.climate = C_DRY | C_DARK,
.encounterRate = 60,
),
},
{ .map = MAP_MT_SILVER_SNOW_HNS, // MAP_MT_SILVER_SNOW_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 20,
),
},
{ .map = MAP_NATIONAL_PARK_BUG_CONTEST_HNS, // MAP_NATIONAL_PARK_BUG_CONTEST_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_NATIONAL_PARK_NORMAL_HNS, // MAP_NATIONAL_PARK_NORMAL_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_NEW_BARK_TOWN_HNS, // MAP_NEW_BARK_TOWN_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 0,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_OLIVINE_CITY_HNS, // MAP_OLIVINE_CITY_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 0,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS, // MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 0,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROCKET_HIDEOUT_B1F_HNS, // MAP_ROCKET_HIDEOUT_B1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 100,
),
},
{ .map = MAP_ROUTE26_HNS, // MAP_ROUTE26_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE26NORTH_HNS, // MAP_ROUTE26NORTH_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE27_HNS, // MAP_ROUTE27_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE28_HNS, // MAP_ROUTE28_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE29_HNS, // MAP_ROUTE29_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE30_HNS, // MAP_ROUTE30_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE31_HNS, // MAP_ROUTE31_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE32_HNS, // MAP_ROUTE32_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE33_HNS, // MAP_ROUTE33_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE34_HNS, // MAP_ROUTE34_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE35_HNS, // MAP_ROUTE35_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE36_HNS, // MAP_ROUTE36_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE37_HNS, // MAP_ROUTE37_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE38_HNS, // MAP_ROUTE38_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE39_HNS, // MAP_ROUTE39_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE40_HNS, // MAP_ROUTE40_HNS
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE41_HNS, // MAP_ROUTE41_HNS
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE42_HNS, // MAP_ROUTE42_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE43_HNS, // MAP_ROUTE43_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE44_HNS, // MAP_ROUTE44_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE45_HNS, // MAP_ROUTE45_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE46_HNS, // MAP_ROUTE46_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE47_HNS, // MAP_ROUTE47_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_ROUTE48_HNS, // MAP_ROUTE48_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_RUINS_OF_ALPH_B1F_HNS, // MAP_RUINS_OF_ALPH_B1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_RUINS_OF_ALPH_OUTSIDE_HNS, // MAP_RUINS_OF_ALPH_OUTSIDE_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN | B_SAFARI,
.climate = C_DRY | C_DARK,
.encounterRate = 60,
),
},
{ .map = MAP_SAFARI_ZONE_GATE_HNS, // MAP_SAFARI_ZONE_GATE_HNS
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_SAFARI_ZONE_LOW_LEFT_HNS, // MAP_SAFARI_ZONE_LOW_LEFT_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_SAFARI_ZONE_LOW_MID_HNS, // MAP_SAFARI_ZONE_LOW_MID_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_SAFARI_ZONE_LOW_RIGHT_HNS, // MAP_SAFARI_ZONE_LOW_RIGHT_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 5,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_SAFARI_ZONE_TOP_LEFT_HNS, // MAP_SAFARI_ZONE_TOP_LEFT_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_SAFARI_ZONE_TOP_MID_HNS, // MAP_SAFARI_ZONE_TOP_MID_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_SAFARI_ZONE_TOP_RIGHT_HNS, // MAP_SAFARI_ZONE_TOP_RIGHT_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 4,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_SLOWPOKE_WELL_B1F_HNS, // MAP_SLOWPOKE_WELL_B1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_SLOWPOKE_WELL_B2F_HNS, // MAP_SLOWPOKE_WELL_B2F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_SPROUT_TOWER_2F_HNS, // MAP_SPROUT_TOWER_2F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SPROUT_TOWER_3F_HNS, // MAP_SPROUT_TOWER_3F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_TIN_TOWER_3F_HNS, // MAP_TIN_TOWER_3F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_TIN_TOWER_4F_HNS, // MAP_TIN_TOWER_4F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_TIN_TOWER_5F_HNS, // MAP_TIN_TOWER_5F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_TIN_TOWER_6F_HNS, // MAP_TIN_TOWER_6F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_TIN_TOWER_7F_HNS, // MAP_TIN_TOWER_7F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_TIN_TOWER_8F_HNS, // MAP_TIN_TOWER_8F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_TIN_TOWER_9F_HNS, // MAP_TIN_TOWER_9F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 20,
),
},
{ .map = MAP_TOHJO_FALLS_CAVERN_HNS, // MAP_TOHJO_FALLS_CAVERN_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_UNION_CAVE_1F_HNS, // MAP_UNION_CAVE_1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_UNION_CAVE_B1F_HNS, // MAP_UNION_CAVE_B1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_UNION_CAVE_B2F_HNS, // MAP_UNION_CAVE_B2F_HNS
.land = ZONE(
.exclude = X_UNDERWATER | X_OPENAIR,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 30,
),
},
{ .map = MAP_VICTORY_ROAD_KANTO_1F_HNS, // MAP_VICTORY_ROAD_KANTO_1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_VICTORY_ROAD_KANTO_B1F_HNS, // MAP_VICTORY_ROAD_KANTO_B1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_VICTORY_ROAD_KANTO_B2F_HNS, // MAP_VICTORY_ROAD_KANTO_B2F_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
.rock = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_VIOLET_CITY_HNS, // MAP_VIOLET_CITY_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 0,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.headbutt = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST | B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 60,
),
},
{ .map = MAP_WHIRL_ISLANDS_1F_HNS, // MAP_WHIRL_ISLANDS_1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_WHIRL_ISLANDS_B1F_HNS, // MAP_WHIRL_ISLANDS_B1F_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_WHIRL_ISLANDS_B1F_INNER_HNS, // MAP_WHIRL_ISLANDS_B1F_INNER_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_WHIRL_ISLANDS_B2F_HNS, // MAP_WHIRL_ISLANDS_B2F_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_WHIRL_ISLANDS_B3F_HNS, // MAP_WHIRL_ISLANDS_B3F_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_WHIRL_ISLANDS_DESCENT_HNS, // MAP_WHIRL_ISLANDS_DESCENT_HNS
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 7,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
// Sinnoh
{ .map = MAP_ACUITY_LAKEFRONT_SINNOH, // MAP_ACUITY_LAKEFRONT_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY | C_COLD,
.encounterRate = 30,
),
},
{ .map = MAP_CANALAVE_CITY_SINNOH, // MAP_CANALAVE_CITY_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_CELESTIC_TOWN_SINNOH, // MAP_CELESTIC_TOWN_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ETERNA_CITY_SINNOH, // MAP_ETERNA_CITY_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ETERNA_FOREST_SINNOH, // MAP_ETERNA_FOREST_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_FUEGO_IRONWORKS_SINNOH, // MAP_FUEGO_IRONWORKS_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_GREAT_MARSH_SINNOH, // MAP_GREAT_MARSH_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_WET | C_SUNNY,
.encounterRate = 35,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_IRON_ISLAND_1F_SINNOH, // MAP_IRON_ISLAND_1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_IRON_ISLAND_B1F_LEFT_SINNOH, // MAP_IRON_ISLAND_B1F_LEFT_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_IRON_ISLAND_B1F_RIGHT_SINNOH, // MAP_IRON_ISLAND_B1F_RIGHT_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_IRON_ISLAND_B2F_LEFT_SINNOH, // MAP_IRON_ISLAND_B2F_LEFT_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_IRON_ISLAND_B2F_RIGHT_SINNOH, // MAP_IRON_ISLAND_B2F_RIGHT_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_IRON_ISLAND_B3F_SINNOH, // MAP_IRON_ISLAND_B3F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_IRON_ISLAND_SINNOH, // MAP_IRON_ISLAND_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_LAKE_ACUITY_SINNOH, // MAP_LAKE_ACUITY_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_COLD,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_COLD,
.encounterRate = 50,
),
},
{ .map = MAP_LAKE_VALOR_SINNOH, // MAP_LAKE_VALOR_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_LAKE_VERITY_SINNOH, // MAP_LAKE_VERITY_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_LOST_TOWER_1F_SINNOH, // MAP_LOST_TOWER_1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_LOST_TOWER_2F_SINNOH, // MAP_LOST_TOWER_2F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_LOST_TOWER_3F_SINNOH, // MAP_LOST_TOWER_3F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_LOST_TOWER_4F_SINNOH, // MAP_LOST_TOWER_4F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_LOST_TOWER_5F_SINNOH, // MAP_LOST_TOWER_5F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MANIAC_TUNNEL_SINNOH, // MAP_MANIAC_TUNNEL_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_CORONET_1F_NORTH_ROOM1_SINNOH, // MAP_MT_CORONET_1F_NORTH_ROOM1_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_MT_CORONET_1F_NORTH_ROOM2_SINNOH, // MAP_MT_CORONET_1F_NORTH_ROOM2_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_MT_CORONET_1F_SOUTH_SINNOH, // MAP_MT_CORONET_1F_SOUTH_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 50,
),
},
{ .map = MAP_MT_CORONET_1F_TUNNEL_ROOM_SINNOH, // MAP_MT_CORONET_1F_TUNNEL_ROOM_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_CORONET_2F_SINNOH, // MAP_MT_CORONET_2F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_CORONET_3F_SINNOH, // MAP_MT_CORONET_3F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_MT_CORONET_4F_ROOM1_SINNOH, // MAP_MT_CORONET_4F_ROOM1_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 50,
),
},
{ .map = MAP_MT_CORONET_4F_ROOM3_SINNOH, // MAP_MT_CORONET_4F_ROOM3_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 15,
),
},
{ .map = MAP_MT_CORONET_5F_SINNOH, // MAP_MT_CORONET_5F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 15,
),
},
{ .map = MAP_MT_CORONET_6F_SINNOH, // MAP_MT_CORONET_6F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 15,
),
},
{ .map = MAP_MT_CORONET_B1F_SINNOH, // MAP_MT_CORONET_B1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK | C_COLD,
.encounterRate = 50,
),
},
{ .map = MAP_MT_CORONET_OUTSIDE_NORTH_SINNOH, // MAP_MT_CORONET_OUTSIDE_NORTH_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_MT_CORONET_OUTSIDE_SOUTH_SINNOH, // MAP_MT_CORONET_OUTSIDE_SOUTH_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_OLD_CHATEAU_2F_SINNOH, // MAP_OLD_CHATEAU_2F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_OLD_CHATEAU_DINING_ROOM_SINNOH, // MAP_OLD_CHATEAU_DINING_ROOM_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_OLD_CHATEAU_ENTRANCE_SINNOH, // MAP_OLD_CHATEAU_ENTRANCE_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_OLD_CHATEAU_SIDE_ROOM_1_SINNOH, // MAP_OLD_CHATEAU_SIDE_ROOM_1_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_OLD_CHATEAU_SIDE_ROOM_2_SINNOH, // MAP_OLD_CHATEAU_SIDE_ROOM_2_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 10,
),
},
{ .map = MAP_OREBURGH_GATE_1F_SINNOH, // MAP_OREBURGH_GATE_1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_OREBURGH_GATE_B1F_SINNOH, // MAP_OREBURGH_GATE_B1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 50,
),
},
{ .map = MAP_OREBURGH_MINE_B1F_SINNOH, // MAP_OREBURGH_MINE_B1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_OREBURGH_MINE_B2F_SINNOH, // MAP_OREBURGH_MINE_B2F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_PAL_PARK_SINNOH, // MAP_PAL_PARK_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 25,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_PASTORIA_CITY_SINNOH, // MAP_PASTORIA_CITY_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_POKMON_LEAGUE_SINNOH, // MAP_POKMON_LEAGUE_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_RAVAGED_PATH_SINNOH, // MAP_RAVAGED_PATH_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 50,
),
},
{ .map = MAP_RESORT_AREA_SINNOH, // MAP_RESORT_AREA_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE201_SINNOH, // MAP_ROUTE201_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE202_SINNOH, // MAP_ROUTE202_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_ROUTE203_SINNOH, // MAP_ROUTE203_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE204_SINNOH, // MAP_ROUTE204_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE205_NORTH_SINNOH, // MAP_ROUTE205_NORTH_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE205_SOUTH_SINNOH, // MAP_ROUTE205_SOUTH_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE206_SINNOH, // MAP_ROUTE206_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_DRY | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE207_SINNOH, // MAP_ROUTE207_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE208_SINNOH, // MAP_ROUTE208_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE209_SINNOH, // MAP_ROUTE209_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE210_NORTH_SINNOH, // MAP_ROUTE210_NORTH_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE210_SOUTH_SINNOH, // MAP_ROUTE210_SOUTH_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE211_EAST_SINNOH, // MAP_ROUTE211_EAST_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE211_WEST_SINNOH, // MAP_ROUTE211_WEST_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE212_NORTH_SINNOH, // MAP_ROUTE212_NORTH_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE212_SOUTH_SINNOH, // MAP_ROUTE212_SOUTH_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE213_SINNOH, // MAP_ROUTE213_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE214_SINNOH, // MAP_ROUTE214_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE215_SINNOH, // MAP_ROUTE215_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE216_SINNOH, // MAP_ROUTE216_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY | C_COLD,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE217_SINNOH, // MAP_ROUTE217_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY | C_COLD,
.encounterRate = 30,
),
},
{ .map = MAP_ROUTE218_SINNOH, // MAP_ROUTE218_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE219_SINNOH, // MAP_ROUTE219_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE220_SINNOH, // MAP_ROUTE220_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE221_SINNOH, // MAP_ROUTE221_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE222_SINNOH, // MAP_ROUTE222_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_SAFARI,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE223_SINNOH, // MAP_ROUTE223_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE224_SINNOH, // MAP_ROUTE224_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE225_SINNOH, // MAP_ROUTE225_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE226_SINNOH, // MAP_ROUTE226_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE227_SINNOH, // MAP_ROUTE227_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE228_SINNOH, // MAP_ROUTE228_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY | C_HOT,
.encounterRate = 10,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE229_SINNOH, // MAP_ROUTE229_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_ROUTE230_SINNOH, // MAP_ROUTE230_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_SENDOFF_SPRING_SINNOH, // MAP_SENDOFF_SPRING_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 30,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY | C_HOT,
.encounterRate = 50,
),
},
{ .map = MAP_SINNOH_VICTORY_ROAD_1F_ROOM1_SINNOH, // MAP_SINNOH_VICTORY_ROAD_1F_ROOM1_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 15,
),
},
{ .map = MAP_SINNOH_VICTORY_ROAD_1F_ROOM2_SINNOH, // MAP_SINNOH_VICTORY_ROAD_1F_ROOM2_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 15,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 15,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 55,
),
},
{ .map = MAP_SINNOH_VICTORY_ROAD_1F_ROOM3_SINNOH, // MAP_SINNOH_VICTORY_ROAD_1F_ROOM3_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 15,
),
},
{ .map = MAP_SINNOH_VICTORY_ROAD_1F_SINNOH, // MAP_SINNOH_VICTORY_ROAD_1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 15,
),
},
{ .map = MAP_SINNOH_VICTORY_ROAD_2F_SINNOH, // MAP_SINNOH_VICTORY_ROAD_2F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 15,
),
},
{ .map = MAP_SINNOH_VICTORY_ROAD_B1F_SINNOH, // MAP_SINNOH_VICTORY_ROAD_B1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_WET | C_DARK,
.encounterRate = 15,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 15,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_DARK,
.encounterRate = 55,
),
},
{ .map = MAP_SNOWPOINT_TEMPLE_1F_SINNOH, // MAP_SNOWPOINT_TEMPLE_1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 5,
),
},
{ .map = MAP_SNOWPOINT_TEMPLE_B1F_SINNOH, // MAP_SNOWPOINT_TEMPLE_B1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 5,
),
},
{ .map = MAP_SNOWPOINT_TEMPLE_B2F_SINNOH, // MAP_SNOWPOINT_TEMPLE_B2F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 5,
),
},
{ .map = MAP_SNOWPOINT_TEMPLE_B3F_SINNOH, // MAP_SNOWPOINT_TEMPLE_B3F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 5,
),
},
{ .map = MAP_SNOWPOINT_TEMPLE_B4F_SINNOH, // MAP_SNOWPOINT_TEMPLE_B4F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 5,
),
},
{ .map = MAP_SNOWPOINT_TEMPLE_B5F_SINNOH, // MAP_SNOWPOINT_TEMPLE_B5F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK | C_COLD,
.encounterRate = 5,
),
},
{ .map = MAP_SOLACEON_RUINS_MANIAC_TUNNEL_ROOM_SINNOH, // MAP_SOLACEON_RUINS_MANIAC_TUNNEL_ROOM_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM1_NORTHWEST_SINNOH, // MAP_SOLACEON_RUINS_ROOM1_NORTHWEST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM1_SOUTHEAST_SINNOH, // MAP_SOLACEON_RUINS_ROOM1_SOUTHEAST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM2_NORTHEAST_SINNOH, // MAP_SOLACEON_RUINS_ROOM2_NORTHEAST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM2_SINNOH, // MAP_SOLACEON_RUINS_ROOM2_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM2_SOUTHEAST_SINNOH, // MAP_SOLACEON_RUINS_ROOM2_SOUTHEAST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM3_NORTHWEST_SINNOH, // MAP_SOLACEON_RUINS_ROOM3_NORTHWEST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM3_SINNOH, // MAP_SOLACEON_RUINS_ROOM3_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM3_SOUTHWEST_SINNOH, // MAP_SOLACEON_RUINS_ROOM3_SOUTHWEST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM4_SINNOH, // MAP_SOLACEON_RUINS_ROOM4_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM4_SOUTHEAST_SINNOH, // MAP_SOLACEON_RUINS_ROOM4_SOUTHEAST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM5_SINNOH, // MAP_SOLACEON_RUINS_ROOM5_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM5_SOUTHEAST_SINNOH, // MAP_SOLACEON_RUINS_ROOM5_SOUTHEAST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM5_SOUTHWEST_SINNOH, // MAP_SOLACEON_RUINS_ROOM5_SOUTHWEST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM6_NORTHWEST_SINNOH, // MAP_SOLACEON_RUINS_ROOM6_NORTHWEST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM6_SINNOH, // MAP_SOLACEON_RUINS_ROOM6_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM6_SOUTHEAST_SINNOH, // MAP_SOLACEON_RUINS_ROOM6_SOUTHEAST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_SOLACEON_RUINS_ROOM7_SINNOH, // MAP_SOLACEON_RUINS_ROOM7_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_STARK_MOUNTAIN_ROOM1_SINNOH, // MAP_STARK_MOUNTAIN_ROOM1_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_STARK_MOUNTAIN_ROOM2_EAST_SINNOH, // MAP_STARK_MOUNTAIN_ROOM2_EAST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_STARK_MOUNTAIN_ROOM2_WEST_SINNOH, // MAP_STARK_MOUNTAIN_ROOM2_WEST_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_STARK_MOUNTAIN_SINNOH, // MAP_STARK_MOUNTAIN_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_ROCKY,
.climate = C_DRY | C_SUNNY | C_HOT,
.encounterRate = 10,
),
},
{ .map = MAP_SUNYSHORE_CITY_SINNOH, // MAP_SUNYSHORE_CITY_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_TROPHY_GARDEN_SINNOH, // MAP_TROPHY_GARDEN_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 10,
),
},
{ .map = MAP_TURNBACK_CAVE_ROOM1_SINNOH, // MAP_TURNBACK_CAVE_ROOM1_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 15,
),
},
{ .map = MAP_TURNBACK_CAVE_ROOM2_SINNOH, // MAP_TURNBACK_CAVE_ROOM2_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 15,
),
},
{ .map = MAP_TURNBACK_CAVE_ROOM3_SINNOH, // MAP_TURNBACK_CAVE_ROOM3_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 15,
),
},
{ .map = MAP_TWINLEAF_TOWN_SINNOH, // MAP_TWINLEAF_TOWN_SINNOH
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_VALLEY_WINDWORKS_SINNOH, // MAP_VALLEY_WINDWORKS_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_URBAN,
.climate = C_WET | C_SUNNY,
.encounterRate = 20,
),
.water = ZONE(
.exclude = X_LAND,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 10,
),
.fishing = ZONE(
.exclude = X_LAND | X_OPENAIR,
.biome = B_WATER,
.climate = C_WET | C_SUNNY,
.encounterRate = 50,
),
},
{ .map = MAP_VALOR_LAKEFRONT_SINNOH, // MAP_VALOR_LAKEFRONT_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_FOREST,
.climate = C_DRY | C_SUNNY,
.encounterRate = 30,
),
},
{ .map = MAP_VERITY_LAKEFRONT_SINNOH, // MAP_VERITY_LAKEFRONT_SINNOH
.land = ZONE(
.exclude = X_UNDERWATER,
.biome = B_GRASS,
.climate = C_DRY | C_SUNNY,
.encounterRate = 20,
),
},
{ .map = MAP_WAYWARD_CAVE_1F_SINNOH, // MAP_WAYWARD_CAVE_1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
{ .map = MAP_WAYWARD_CAVE_B1F_SINNOH, // MAP_WAYWARD_CAVE_B1F_SINNOH
.land = ZONE(
.exclude = X_OPENAIR | X_UNDERWATER,
.biome = B_CAVE,
.climate = C_DRY | C_DARK,
.encounterRate = 10,
),
},
};
const u32 gWildZoneCount = ARRAY_COUNT(gWildZones);