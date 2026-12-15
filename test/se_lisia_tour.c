#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "contest.h"
#include "event_data.h"
#include "pokemon.h"
#include "constants/event_objects.h"
#include "constants/species.h"

TEST("SE Lisia tour: Lisia gets one place in each rank during a challenge")
{
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_MUDKIP, 10, 0, OTID_STRUCT_PLAYER_ID);
    gContestMonPartyIndex = 0;
    gLinkContestFlags = 0;
    FlagSet(FLAG_SYS_GAME_CLEAR);
    SE_StartLisiaTourContest();

    for (u32 city = 0; city < 2; city++)
    {
        if (city != 0)
            FlagSet(FLAG_SE_HEARTHOME_CONTEST);
        for (u32 rank = CONTEST_RANK_NORMAL; rank <= CONTEST_RANK_MASTER; rank++)
        {
            SetContestants(CONTEST_CATEGORY_CUTE, rank);
            EXPECT_EQ(gContestMons[0].trainerGfxId, OBJ_EVENT_GFX_SE_LISIA);
            EXPECT_EQ(gContestMons[0].species, SPECIES_ALTARIA);
            EXPECT_EQ((u32)gContestMons[0].whichRank, rank);
            for (u32 slot = 1; slot < CONTESTANT_COUNT; slot++)
                EXPECT(gContestMons[slot].trainerGfxId != OBJ_EVENT_GFX_SE_LISIA);
        }
    }

    SE_ClearLisiaTourContest();
}

TEST("SE Lisia tour: stage one requires beating Lisia and the finale requires winning")
{
    gContestPlayerMonIndex = CONTESTANT_COUNT - 1;

    // A normal contest cannot progress the tour.
    SE_ClearLisiaTourContest();
    gContestFinalStandings[0] = 2;
    gContestFinalStandings[gContestPlayerMonIndex] = 1;
    SE_FinishLisiaTourContest();
    EXPECT(!FlagGet(FLAG_SE_LISIA_TOUR_LILYCOVE));

    SE_StartLisiaTourContest();
    gContestFinalStandings[0] = 0;
    SE_FinishLisiaTourContest();
    EXPECT(!FlagGet(FLAG_SE_LISIA_TOUR_LILYCOVE));
    EXPECT(!SE_IsLisiaTourContest());

    SE_StartLisiaTourContest();
    gContestFinalStandings[0] = 2;
    SE_FinishLisiaTourContest();
    EXPECT(FlagGet(FLAG_SE_LISIA_TOUR_LILYCOVE));
    EXPECT(!FlagGet(FLAG_SE_LISIA_TOUR_DONE));

    FlagSet(FLAG_SE_HEARTHOME_CONTEST);
    SE_StartLisiaTourContest();
    SE_FinishLisiaTourContest();
    EXPECT(!FlagGet(FLAG_SE_LISIA_TOUR_DONE));

    SE_StartLisiaTourContest();
    gContestFinalStandings[gContestPlayerMonIndex] = 0;
    SE_FinishLisiaTourContest();
    EXPECT(FlagGet(FLAG_SE_LISIA_TOUR_DONE));
    EXPECT(!SE_IsLisiaTourContest());
}
