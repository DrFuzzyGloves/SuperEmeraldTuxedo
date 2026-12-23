#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "level_scale.h"
#include "regions.h"
#include "trainer_card.h"
#include "constants/flags.h"
#include "constants/region_map_sections.h"
#include "constants/regions.h"

// Super Emerald: the trainer card L/R pages cover Kanto, Johto, Hoenn, and Sinnoh,
// and badge scaling uses the badges of the region the player is in.

static void ClearRegionBadgesAndVisits(void)
{
    u32 i;
    static const u16 firsts[] = {FLAG_BADGE01_GET, FLAG_BADGE09_GET, FLAG_JOHTO_BADGE1_GET, FLAG_SINNOH_BADGE1_GET};

    for (i = 0; i < ARRAY_COUNT(firsts); i++)
    {
        u32 j;
        for (j = 0; j < 8; j++)
            FlagClear(firsts[i] + j);
    }
    FlagClear(FLAG_SE_VISITED_KANTO);
    FlagClear(FLAG_SE_VISITED_JOHTO);
    FlagClear(FLAG_SE_VISITED_SINNOH);
}

TEST("SE card: L/R cycles Kanto, Johto, Hoenn, and Sinnoh")
{
    ClearRegionBadgesAndVisits();
    gMapHeader.regionMapSectionId = MAPSEC_OREBURGH_CITY;

    EXPECT(SE_TestIsBadgeRegionVisible(REGION_KANTO));
    EXPECT(SE_TestIsBadgeRegionVisible(REGION_JOHTO));
    EXPECT(SE_TestIsBadgeRegionVisible(REGION_HOENN));
    EXPECT(SE_TestIsBadgeRegionVisible(REGION_SINNOH));
    EXPECT_EQ(SE_TestNextBadgeRegion(REGION_KANTO, 1), REGION_JOHTO);
    EXPECT_EQ(SE_TestNextBadgeRegion(REGION_JOHTO, 1), REGION_HOENN);
    EXPECT_EQ(SE_TestNextBadgeRegion(REGION_HOENN, 1), REGION_SINNOH);
    EXPECT_EQ(SE_TestNextBadgeRegion(REGION_SINNOH, 1), REGION_KANTO);
    EXPECT_EQ(SE_TestNextBadgeRegion(REGION_KANTO, -1), REGION_SINNOH);
}

TEST("SE card: Kanto and Sinnoh badges stay on their own flags")
{
    ClearRegionBadgesAndVisits();
    FlagSet(FLAG_BADGE09_GET);
    FlagSet(FLAG_SINNOH_BADGE1_GET);
    FlagSet(FLAG_SE_VISITED_KANTO);
    FlagSet(FLAG_SE_VISITED_SINNOH);

    EXPECT(FlagGet(FLAG_BADGE09_GET));
    EXPECT(FlagGet(FLAG_SINNOH_BADGE1_GET));
    EXPECT(!FlagGet(FLAG_BADGE01_GET));
    EXPECT(!FlagGet(FLAG_JOHTO_BADGE1_GET));
}

TEST("SE card: level scaling and the XP cap use Kanto and Sinnoh badges")
{
    ClearRegionBadgesAndVisits();

    gMapHeader.regionMapSectionId = MAPSEC_PALLET_TOWN;
    FlagSet(FLAG_BADGE09_GET);
    FlagSet(FLAG_BADGE01_GET);
    FlagSet(FLAG_BADGE02_GET);
    EXPECT_EQ(GetCurrentRegionBadgeCount(), 1);
    EXPECT_EQ(GetBadgeLevelBase(), 11);
    EXPECT_EQ(GetBadgeXpCapBase(), 21);

    gMapHeader.regionMapSectionId = MAPSEC_OREBURGH_CITY;
    FlagSet(FLAG_SINNOH_BADGE1_GET);
    EXPECT_EQ(GetCurrentRegionBadgeCount(), 1);
    EXPECT_EQ(GetBadgeLevelBase(), 11);
    EXPECT_EQ(GetBadgeXpCapBase(), 21);

    gMapHeader.regionMapSectionId = MAPSEC_RUSTBORO_CITY;
    EXPECT_EQ(GetCurrentRegionBadgeCount(), 2);
    EXPECT_EQ(GetBadgeLevelBase(), 17);
    EXPECT_EQ(GetBadgeXpCapBase(), 27);
}
