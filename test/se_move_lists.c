#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "item.h"
#include "move_relearner.h"
#include "pokemon.h"
#include "constants/items.h"
#include "constants/moves.h"

// Super Emerald: the TM, egg and tutor lists of the summary screen's move page.

static u32 StatusOf(struct BoxPokemon *mon, enum MoveRelearnerStates state, enum Move move)
{
    u16 moves[MAX_RELEARNER_MOVES];
    u8 status[MAX_RELEARNER_MOVES];
    u16 aux[MAX_RELEARNER_MOVES];
    u32 i, n = SE_BuildList(mon, state, moves, status, aux);
    for (i = 0; i < n; i++)
    {
        if (moves[i] == move)
            return status[i];
    }
    return 0xFF; // not in the list
}

static void SetMoves(struct Pokemon *mon, enum Move a, enum Move b, enum Move c, enum Move d)
{
    u16 m[4] = {a, b, c, d};
    u32 i;
    for (i = 0; i < 4; i++)
        SetMonData(mon, MON_DATA_MOVE1 + i, &m[i]);
}

TEST("SE move lists: TMs are listed owned or not, and known moves are marked")
{
    struct Pokemon mon;
    CreateMon(&mon, SPECIES_PIKACHU, 50, 0, OTID_STRUCT_PRESET(0));
    SetMoves(&mon, MOVE_THUNDERBOLT, MOVE_QUICK_ATTACK, MOVE_NONE, MOVE_NONE);
    AddBagItem(ITEM_TM_BRICK_BREAK, 1);

    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TM_MOVES, MOVE_BRICK_BREAK), SE_ENTRY_OK);
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TM_MOVES, MOVE_SHOCK_WAVE), SE_ENTRY_TM_MISSING);
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TM_MOVES, MOVE_THUNDERBOLT), SE_ENTRY_KNOWN);
    // not compatible: not listed at all
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TM_MOVES, MOVE_FLAMETHROWER), 0xFF);
}

TEST("SE move lists: egg moves come from the first stage and are for reference")
{
    struct Pokemon mon;
    CreateMon(&mon, SPECIES_PIKACHU, 50, 0, OTID_STRUCT_PRESET(0));
    SetMoves(&mon, MOVE_THUNDERBOLT, MOVE_NONE, MOVE_NONE, MOVE_NONE);
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_EGG_MOVES, MOVE_WISH), SE_ENTRY_EGG);
}

TEST("SE move lists: a tutor is locked until met, then once-only lessons get used up")
{
    struct Pokemon mon;
    CreateMon(&mon, SPECIES_PIKACHU, 50, 0, OTID_STRUCT_PRESET(0));
    SetMoves(&mon, MOVE_THUNDERBOLT, MOVE_NONE, MOVE_NONE, MOVE_NONE);

    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TUTOR_MOVES, MOVE_ROLLOUT), SE_ENTRY_LOCKED);
    VarSet(VAR_SE_TUTORS_MET_LO, 1 << 1); // Mauville
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TUTOR_MOVES, MOVE_ROLLOUT), SE_ENTRY_OK);
    FlagSet(FLAG_MOVE_TUTOR_TAUGHT_ROLLOUT);
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TUTOR_MOVES, MOVE_ROLLOUT), SE_ENTRY_USED);
}

TEST("SE move lists: shard and BP tutors need the price in hand")
{
    struct Pokemon mon;
    CreateMon(&mon, SPECIES_SNORLAX, 50, 0, OTID_STRUCT_PRESET(0));
    SetMoves(&mon, MOVE_BODY_SLAM, MOVE_NONE, MOVE_NONE, MOVE_NONE);
    VarSet(VAR_SE_TUTORS_MET_HI, 1 << 2); // Route 212
    FlagSet(FLAG_MET_FRONTIER_BEAUTY_MOVE_TUTOR);
    gSaveBlock2Ptr->frontier.battlePoints = 30;

    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TUTOR_MOVES, MOVE_ICE_PUNCH), SE_ENTRY_POOR);
    AddBagItem(ITEM_RED_SHARD, 2);
    AddBagItem(ITEM_BLUE_SHARD, 6);
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TUTOR_MOVES, MOVE_ICE_PUNCH), SE_ENTRY_OK);
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TUTOR_MOVES, MOVE_MEGA_PUNCH), SE_ENTRY_OK);     // 24 BP
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TUTOR_MOVES, MOVE_SEISMIC_TOSS), SE_ENTRY_OK);   // 24 BP
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TUTOR_MOVES, MOVE_COUNTER), SE_ENTRY_POOR);      // 48 BP
}

TEST("SE move lists: the Sinnoh tutors' moves are teachable (Draco Meteor, Frenzy Plant)")
{
    struct Pokemon mon;
    u8 friendship = MAX_FRIENDSHIP;
    EXPECT(CanLearnTeachableMove(SPECIES_DRAGONITE, MOVE_DRACO_METEOR));
    EXPECT(CanLearnTeachableMove(SPECIES_VENUSAUR, MOVE_FRENZY_PLANT));
    EXPECT(CanLearnTeachableMove(SPECIES_SNORLAX, MOVE_ZEN_HEADBUTT));

    CreateMon(&mon, SPECIES_DRAGONITE, 50, 0, OTID_STRUCT_PRESET(0));
    VarSet(VAR_SE_TUTORS_MET_HI, 1 << 6); // Route 210
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TUTOR_MOVES, MOVE_DRACO_METEOR), SE_ENTRY_FRIEND);
    SetMonData(&mon, MON_DATA_FRIENDSHIP, &friendship);
    EXPECT_EQ(StatusOf(&mon.box, MOVE_RELEARNER_TUTOR_MOVES, MOVE_DRACO_METEOR), SE_ENTRY_OK);
}
