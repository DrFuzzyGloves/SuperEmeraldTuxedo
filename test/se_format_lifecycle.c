#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "battle_dome.h"
#include "battle_tower.h"
#include "event_data.h"
#include "main.h"
#include "pokemon.h"
#include "se_pwt.h"
#include "constants/battle_dome.h"
#include "constants/battle_frontier.h"
#include "constants/battle_tower.h"
#include "constants/flags.h"
#include "constants/frontier_util.h"
#include "constants/map_groups.h"
#include "constants/se_pwt.h"
#include "constants/vars.h"

// Super Emerald (AUDIT pass 35): STANDARD / TACTICAL / FREE belong to the challenge entered, in the
// PWT, the Hoenn and Sinnoh Battle Towers and Hoenn's Battle Dome. Choosing, previewing, cancelling or
// looking at records doesn't make a format active nor change the one of a challenge entered.

void SE_UseSinnohTowerData(void);
void SE_UseHoennTowerData(void);
void CallBattleDomeFunction(void);

enum { HALL_TOWER_HOENN, HALL_TOWER_SINNOH, HALL_DOME, HALL_PWT, HALLS_COUNT };

static const u16 sLobbies[HALLS_COUNT] =
{
    [HALL_TOWER_HOENN]  = MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY,
    [HALL_TOWER_SINNOH] = MAP_BATTLE_TOWER_SINNOH,
    [HALL_DOME]         = MAP_BATTLE_FRONTIER_BATTLE_DOME_LOBBY,
    [HALL_PWT]          = MAP_POKEMON_WORLD_TOURNAMENT_LOBBY,
};

static const u16 sBattleRooms[HALLS_COUNT] =
{
    [HALL_TOWER_HOENN]  = MAP_BATTLE_FRONTIER_BATTLE_TOWER_BATTLE_ROOM,
    [HALL_TOWER_SINNOH] = MAP_BATTLE_TOWER_BATTLE_ROOM_SINNOH,
    [HALL_DOME]         = MAP_BATTLE_FRONTIER_BATTLE_DOME_BATTLE_ROOM,
    [HALL_PWT]          = MAP_POKEMON_WORLD_TOURNAMENT_ROOM,
};

static void SetMap(u16 map)
{
    gSaveBlock1Ptr->location.mapNum = map & 0xFF; // MAP_* = num | (group << 8)
    gSaveBlock1Ptr->location.mapGroup = map >> 8;
}

static void ResetAll(void)
{
    u32 i;
    struct BattleFrontier *f = &gSaveBlock2Ptr->frontier;

    memset(&gSaveBlock3Ptr->seFormats, 0, sizeof(gSaveBlock3Ptr->seFormats));
    FlagClear(FLAG_SE_TOWER_DATA_DMAX);
    FlagClear(FLAG_SE_DYNAMAX_BATTLE);
    FlagClear(FLAG_SE_TOWER_DATA_SINNOH);
    FlagClear(FLAG_SE_DOME_DATA_PWT);
    FlagClear(FLAG_SE_SINNOH_TOWER);
    for (i = 0; i < 5; i++)
        VarSet(VAR_SE_DMAX_TOWER_DATA + i, 0);
    memset(f->towerWinStreaks, 0, sizeof(f->towerWinStreaks));
    memset(f->towerRecordWinStreaks, 0, sizeof(f->towerRecordWinStreaks));
    memset(f->domeWinStreaks, 0, sizeof(f->domeWinStreaks));
    f->winStreakActiveFlags = 0;
    f->challengeStatus = 0;
    f->lvlMode = FRONTIER_LVL_50;
    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_STANDARD);
    VarSet(VAR_SE_FMT_CHALLENGE, 0);
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    gMain.inBattle = FALSE;
    SetMap(MAP_LITTLEROOT_TOWN);
}

// The player walks into the lobby (its map scripts load the right records)
static void EnterLobby(u32 hall)
{
    SetMap(sLobbies[hall]);
    if (hall == HALL_TOWER_SINNOH)
        SE_UseSinnohTowerData();
    else if (hall == HALL_TOWER_HOENN)
        SE_UseHoennTowerData();
    VarSet(VAR_FRONTIER_FACILITY, (hall == HALL_DOME || hall == HALL_PWT) ? FRONTIER_FACILITY_DOME : FRONTIER_FACILITY_TOWER);
}

// The counter's menu chose `format` (VAR_SE_PWT_FORMAT), the party is entered and the game saved:
// tower_init / dome_init, as the lobby scripts do
static void EnterChallenge(u32 hall, u32 mode, u32 format)
{
    VarSet(VAR_SE_PWT_FORMAT, format);
    VarSet(VAR_FRONTIER_BATTLE_MODE, mode);
    gSpecialVar_0x8004 = 0; // BATTLE_TOWER_FUNC_INIT / BATTLE_DOME_FUNC_INIT
    if (hall == HALL_DOME || hall == HALL_PWT)
    {
        CallBattleDomeFunction();
        gSaveBlock2Ptr->frontier.challengeStatus = CHALLENGE_STATUS_SAVING; // frontier_set in the script
    }
    else
    {
        CallBattleTowerFunc();
    }
}

static u16 *Streak(u32 hall, u32 mode)
{
    if (hall == HALL_DOME || hall == HALL_PWT)
        return &gSaveBlock2Ptr->frontier.domeWinStreaks[mode][FRONTIER_LVL_50];
    return &gSaveBlock2Ptr->frontier.towerWinStreaks[mode][FRONTIER_LVL_50];
}

TEST("SE format lifecycle: no format is active in a lobby until a challenge is entered")
{
    u32 hall, format;

    for (hall = 0; hall < HALLS_COUNT; hall++)
    {
        for (format = 0; format < SE_PWT_FORMATS_COUNT; format++)
        {
            ResetAll();
            EnterLobby(hall);
            VarSet(VAR_SE_PWT_FORMAT, format); // last choice (or a preview)
            EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_NONE);
            EXPECT(!SE_PwtDynamaxAllowed());
            EXPECT(!SE_PwtTacticalRules());
            EnterChallenge(hall, FRONTIER_MODE_SINGLES, format);
            EXPECT_EQ(SE_ActiveFormat(), format); // STANDARD active is not "none"
            SetMap(sBattleRooms[hall]);
            EXPECT_EQ(SE_ActiveFormat(), format);
        }
    }
    ResetAll();
}

TEST("SE format lifecycle: entering TACTICAL and retiring leaves no format active in the lobby")
{
    u32 hall;

    for (hall = 0; hall < HALLS_COUNT; hall++)
    {
        ResetAll();
        EnterLobby(hall);
        EnterChallenge(hall, FRONTIER_MODE_SINGLES, SE_PWT_FORMAT_TACTICAL);
        EXPECT(SE_PwtTacticalRules());
        gSaveBlock2Ptr->frontier.challengeStatus = CHALLENGE_STATUS_LOST; // retire (or a battle lost)
        SetMap(sLobbies[hall]);
        EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_NONE);
        EXPECT(!SE_PwtTacticalRules());
        gSaveBlock2Ptr->frontier.challengeStatus = 0; // the lobby's frame script
        EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_NONE);
    }
    ResetAll();
}

TEST("SE format lifecycle: winning ends the format; a cancelled choice changes nothing")
{
    u32 hall;

    for (hall = 0; hall < HALLS_COUNT; hall++)
    {
        ResetAll();
        EnterLobby(hall);
        EnterChallenge(hall, FRONTIER_MODE_DOUBLES, SE_PWT_FORMAT_FREE);
        gSaveBlock2Ptr->frontier.challengeStatus = CHALLENGE_STATUS_WON;
        EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_NONE);
        gSaveBlock2Ptr->frontier.challengeStatus = 0;
        // Next visit: the menu previews TACTICAL, then the player cancels
        VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_TACTICAL);
        EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_NONE);
        EXPECT_EQ(VarGet(VAR_SE_FMT_CHALLENGE), SE_PWT_FORMAT_FREE + 1); // the last challenge's format is untouched
        if (hall == HALL_DOME)
            EXPECT_EQ(gSaveBlock3Ptr->seFormats.domeLive, SE_PWT_FORMAT_FREE);
        else if (hall != HALL_PWT)
            EXPECT_EQ(gSaveBlock3Ptr->seFormats.towerLive, SE_PWT_FORMAT_FREE);
    }
    ResetAll();
}

TEST("SE format lifecycle: a paused challenge has no format outside and gets it back on resuming")
{
    u32 hall;

    for (hall = 0; hall < HALLS_COUNT; hall++)
    {
        ResetAll();
        EnterLobby(hall);
        EnterChallenge(hall, FRONTIER_MODE_SINGLES, SE_PWT_FORMAT_TACTICAL);
        gSaveBlock2Ptr->frontier.challengeStatus = CHALLENGE_STATUS_PAUSED; // saved to quit
        VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_FREE); // e.g. a menu used elsewhere
        SetMap(MAP_LITTLEROOT_TOWN);
        EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_NONE);
        EnterLobby(hall);
        SE_ResumeChallengeFormat();
        EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_TACTICAL);
        gSaveBlock2Ptr->frontier.challengeStatus = CHALLENGE_STATUS_SAVING; // the lobby saves and goes on
        gSaveBlock2Ptr->frontier.curChallengeBattleNum++;                   // next round
        SetMap(sBattleRooms[hall]);
        EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_TACTICAL);
    }
    ResetAll();
}

TEST("SE format lifecycle: looking at FREE records keeps a TACTICAL streak and its rules")
{
    u32 hall;

    for (hall = 0; hall < HALL_PWT; hall++) // the PWT has one set of records
    {
        ResetAll();
        EnterLobby(hall);
        EnterChallenge(hall, FRONTIER_MODE_SINGLES, SE_PWT_FORMAT_TACTICAL);
        *Streak(hall, FRONTIER_MODE_SINGLES) = 5;
        gSaveBlock2Ptr->frontier.challengeStatus = CHALLENGE_STATUS_PAUSED;
        gSpecialVar_Result = SE_PWT_FORMAT_FREE;
        if (hall == HALL_DOME)
            SE_ViewDomeRecords();
        else
            SE_ViewTowerRecords();
        EXPECT_EQ(*Streak(hall, FRONTIER_MODE_SINGLES), 0); // FREE's records on the board
        EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_TACTICAL);
        if (hall == HALL_DOME)
            SE_EndViewDomeRecords();
        else
            SE_EndViewTowerRecords();
        EXPECT_EQ(*Streak(hall, FRONTIER_MODE_SINGLES), 5);
        SE_ResumeChallengeFormat();
        EXPECT_EQ(*Streak(hall, FRONTIER_MODE_SINGLES), 5);
        EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_TACTICAL);
        EXPECT_EQ(VarGet(VAR_SE_FMT_CHALLENGE), SE_PWT_FORMAT_TACTICAL + 1);
    }
    ResetAll();
}

TEST("SE format lifecycle: a TACTICAL streak between challenges survives looking at FREE records")
{
    struct BattleFrontier *f = &gSaveBlock2Ptr->frontier;

    ResetAll();
    EnterLobby(HALL_TOWER_HOENN);
    EnterChallenge(HALL_TOWER_HOENN, FRONTIER_MODE_SINGLES, SE_PWT_FORMAT_TACTICAL);
    f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50] = 7;
    f->winStreakActiveFlags |= STREAK_TOWER_SINGLES_50; // seven wins: the streak goes on next time
    f->challengeStatus = 0;
    gSpecialVar_Result = SE_PWT_FORMAT_FREE;
    SE_ViewTowerRecords();
    SE_EndViewTowerRecords();
    EnterChallenge(HALL_TOWER_HOENN, FRONTIER_MODE_SINGLES, SE_PWT_FORMAT_FREE); // FREE: its own streak
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 0);
    f->challengeStatus = 0;
    EnterChallenge(HALL_TOWER_HOENN, FRONTIER_MODE_SINGLES, SE_PWT_FORMAT_TACTICAL);
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 7);
    ResetAll();
}

TEST("SE format lifecycle: Tower multi battles are entered in STANDARD")
{
    ResetAll();
    EnterLobby(HALL_TOWER_HOENN);
    EnterChallenge(HALL_TOWER_HOENN, FRONTIER_MODE_MULTIS, SE_PWT_FORMAT_FREE);
    EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_STANDARD);
    EXPECT(!SE_PwtDynamaxAllowed());
    ResetAll();
}

TEST("SE format lifecycle: in battle the battle type and the challenge's format decide")
{
    ResetAll();
    EnterLobby(HALL_TOWER_SINNOH);
    EnterChallenge(HALL_TOWER_SINNOH, FRONTIER_MODE_DOUBLES, SE_PWT_FORMAT_FREE);
    SetMap(MAP_LITTLEROOT_TOWN); // the battle type is what counts in battle
    gMain.inBattle = TRUE;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE | BATTLE_TYPE_BATTLE_TOWER;
    EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_FREE);
    gBattleTypeFlags |= BATTLE_TYPE_LINK;
    EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_NONE);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER; // an ordinary battle
    EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_NONE);
    gBattleTypeFlags = 0;
    ResetAll();
}

TEST("SE format lifecycle: the first and later opponents get the challenge's Dynamax rules")
{
    struct Pokemon party[3];
    u32 i, format, hall;

    for (hall = 0; hall < HALLS_COUNT; hall++)
    {
        for (format = 0; format < SE_PWT_FORMATS_COUNT; format++)
        {
            ResetAll();
            EnterLobby(hall);
            EnterChallenge(hall, FRONTIER_MODE_SINGLES, format);
            VarSet(VAR_SE_PWT_FORMAT, (format + 1) % SE_PWT_FORMATS_COUNT); // the menu var doesn't count
            SetMap(sBattleRooms[hall]);
            for (i = 0; i < 3; i++)
                CreateMon(&party[i], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PRESET(0));
            SE_ApplyFormatDynamaxAce(party, 3);
            if (format == SE_PWT_FORMAT_STANDARD)
                EXPECT_EQ(GetMonData(&party[2], MON_DATA_DYNAMAX_LEVEL), 0);
            else
                EXPECT_EQ(GetMonData(&party[2], MON_DATA_DYNAMAX_LEVEL), MAX_DYNAMAX_LEVEL);
            gSaveBlock2Ptr->frontier.curChallengeBattleNum++; // next round: same rules
            EXPECT_EQ(SE_ActiveFormat(), format);
        }
    }
    ResetAll();
}

TEST("SE format lifecycle: a crystal holder keeps its Z-Move and an eligible teammate can Dynamax")
{
    struct Pokemon party[3];
    u32 item, gmax = TRUE;

    ResetAll();
    EnterLobby(HALL_PWT);
    EnterChallenge(HALL_PWT, FRONTIER_MODE_SINGLES, SE_PWT_FORMAT_FREE);
    CreateMon(&party[0], SPECIES_CHARIZARD, 50, 0, OTID_STRUCT_PRESET(0));
    CreateMon(&party[1], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PRESET(0));
    CreateMon(&party[2], SPECIES_TSAREENA, 50, 0, OTID_STRUCT_PRESET(0));
    item = ITEM_GRASSIUM_Z;
    SetMonData(&party[2], MON_DATA_HELD_ITEM, &item);
    SE_ApplyFormatDynamaxAce(party, ARRAY_COUNT(party));
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_DYNAMAX_LEVEL), MAX_DYNAMAX_LEVEL);
    EXPECT_EQ(GetMonData(&party[2], MON_DATA_DYNAMAX_LEVEL), BLOCK_AI_DYNAMAX);
    EXPECT_EQ(GetMonData(&party[2], MON_DATA_HELD_ITEM), ITEM_GRASSIUM_Z);

    SetMonData(&party[0], MON_DATA_GIGANTAMAX_FACTOR, &gmax);
    SE_ApplyFormatDynamaxAce(party, ARRAY_COUNT(party));
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_DYNAMAX_LEVEL), MAX_DYNAMAX_LEVEL);
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_DYNAMAX_LEVEL), BLOCK_AI_DYNAMAX);

    item = ITEM_MEGITE_X;
    SetMonData(&party[0], MON_DATA_HELD_ITEM, &item);
    SetMonData(&party[1], MON_DATA_HELD_ITEM, &item);
    SE_ApplyFormatDynamaxAce(party, ARRAY_COUNT(party));
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_DYNAMAX_LEVEL), BLOCK_AI_DYNAMAX);
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_DYNAMAX_LEVEL), BLOCK_AI_DYNAMAX);
    EXPECT_EQ(GetMonData(&party[2], MON_DATA_DYNAMAX_LEVEL), BLOCK_AI_DYNAMAX);
    ResetAll();
}

TEST("SE format lifecycle: a paused challenge from an older save keeps its format and streak")
{
    ResetAll();
    // Before this change the counter loaded the chosen format's records: TACTICAL is loaded
    EnterLobby(HALL_TOWER_HOENN);
    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_TACTICAL);
    SE_SetTowerFormat();
    gSaveBlock2Ptr->frontier.towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50] = 3;
    gSaveBlock2Ptr->frontier.challengeStatus = CHALLENGE_STATUS_PAUSED;
    VarSet(VAR_SE_FMT_CHALLENGE, 0); // not in older saves
    EXPECT_EQ(SE_ChallengeFormat(), SE_PWT_FORMAT_TACTICAL);
    SE_ResumeChallengeFormat();
    EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_TACTICAL);
    EXPECT_EQ(gSaveBlock2Ptr->frontier.towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 3);

    ResetAll();
    EnterLobby(HALL_DOME);
    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_FREE);
    SE_SetDomeFormat();
    gSaveBlock2Ptr->frontier.challengeStatus = CHALLENGE_STATUS_PAUSED;
    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_STANDARD);
    EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_FREE);

    ResetAll();
    EnterLobby(HALL_PWT);
    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_TACTICAL); // the PWT's choice was its rules
    gSaveBlock2Ptr->frontier.challengeStatus = CHALLENGE_STATUS_PAUSED;
    EXPECT_EQ(SE_ActiveFormat(), SE_PWT_FORMAT_TACTICAL);
    ResetAll();
}
