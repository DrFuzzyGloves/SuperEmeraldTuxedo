#include "global.h"
#include "level_scale.h"
#include "legend_hunt.h"
#include "player_level.h"
#include "clock.h"
#include "new_game.h"
#include "random.h"
#include "clock.h"
#include "pokemon.h"
#include "roamer.h"
#include "pokemon_size_record.h"
#include "script.h"
#include "lottery_corner.h"
#include "play_time.h"
#include "mauville_old_man.h"
#include "match_call.h"
#include "lilycove_lady.h"
#include "load_save.h"
#include "pokeblock.h"
#include "dewford_trend.h"
#include "berry.h"
#include "rtc.h"
#include "siirtc.h"
#include "constants/flags.h"
#include "easy_chat.h"
#include "event_data.h"
#include "money.h"
#include "trainer_hill.h"
#include "trainer_tower.h"
#include "tv.h"
#include "coins.h"
#include "text.h"
#include "overworld.h"
#include "regions.h"
#include "mail.h"
#include "battle_records.h"
#include "item.h"
#include "pokedex.h"
#include "apprentice.h"
#include "frontier_util.h"
#include "pokedex.h"
#include "save.h"
#include "link_rfu.h"
#include "main.h"
#include "contest.h"
#include "item_menu.h"
#include "constants/regions.h"
#include "new_game_survey.h"
#include "pokemon_storage_system.h"
#include "pokemon_jump.h"
#include "decoration_inventory.h"
#include "secret_base.h"
#include "string_util.h"
#include "player_pc.h"
#include "field_specials.h"
#include "berry_powder.h"
#include "mystery_gift.h"
#include "union_room_chat.h"
#include "constants/map_groups.h"
#include "constants/items.h"
#include "difficulty.h"
#include "follower_npc.h"
#include "wild_encounter.h"
#include "constants/nuzlocke.h"
#include "constants/enemy_rosters.h"
#include "constants/gameplay_data.h"
#include "constants/tuxedo_wild.h"
#include "constants/vars.h"

extern const u8 EventScript_ResetAllMapFlags[];
extern const u8 EventScript_ResetAllMapFlagsFrlg[];
extern const u8 EventScript_SE_SetupStartLab[];

static void ClearFrontierRecord(void);
static void WarpToTruck(void);
static void ResetMiniGamesRecords(void);
static void ResetItemFlags(void);
static void ResetDexNav(void);

static EWRAM_DATA u8 sResetStartRegion;
static EWRAM_DATA bool8 sResetPlusRun;
static EWRAM_DATA bool8 sProfessorStartOver;
static EWRAM_DATA u8 sRegionTravelLabReturn;

void Special_SetResetStartHoenn(void)
{
    sResetStartRegion = REGION_HOENN;
}

void Special_SetResetStartKanto(void)
{
    sResetStartRegion = REGION_KANTO;
}

void Special_SetResetStartCurrentRegion(void)
{
    sResetStartRegion = GetCurrentRegion();
}

void Special_MarkResetStandardRun(void)
{
    sResetPlusRun = FALSE;
}

void Special_GetResetStartRegion(void)
{
    gSpecialVar_Result = sResetStartRegion;
}

void Special_ClearRegionTravelLabReturn(void)
{
    sRegionTravelLabReturn = REGION_NONE;
}

void Special_TakeRegionTravelLabReturn(void)
{
    gSpecialVar_Result = sRegionTravelLabReturn;
    sRegionTravelLabReturn = REGION_NONE;
}

void SyncClockToSystemTime(void)
{
    struct SiiRtcInfo rtc;

    RtcGetDateTime(&rtc);
    RtcInitLocalTimeOffset(ConvertBcdToBinary(rtc.hour), ConvertBcdToBinary(rtc.minute));
    FlagSet(FLAG_SYS_CLOCK_SET);
}

EWRAM_DATA bool8 gDifferentSaveFile = FALSE;
EWRAM_DATA bool8 gEnableContestDebugging = FALSE;

static const struct ContestWinner sContestWinnerPicDummy =
{
    .monName = _(""),
    .trainerName = _("")
};

void SetTrainerId(u32 trainerId, u8 *dst)
{
    dst[0] = trainerId;
    dst[1] = trainerId >> 8;
    dst[2] = trainerId >> 16;
    dst[3] = trainerId >> 24;
}

u32 GetTrainerId(u8 *trainerId)
{
    return (trainerId[3] << 24) | (trainerId[2] << 16) | (trainerId[1] << 8) | (trainerId[0]);
}

void CopyTrainerId(u8 *dst, u8 *src)
{
    s32 i;
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
        dst[i] = src[i];
}

static void InitPlayerTrainerId(void)
{
    u32 trainerId = (Random() << 16) | GetGeneratedTrainerIdLower();
    SetTrainerId(trainerId, gSaveBlock2Ptr->playerTrainerId);
}

// L=A isnt set here for some reason.
// - NNNN2 - Default options
static void SetDefaultOptions(void)
{
    gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_MID;
    gSaveBlock2Ptr->optionsWindowFrameType = 0;
    gSaveBlock2Ptr->optionsSound = OPTIONS_SOUND_MONO;
    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
    gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;
    gSaveBlock2Ptr->regionMapZoom = FALSE;
    gSaveBlock2Ptr->optionsBattleSpeed = OPTIONS_BATTLE_SPEED_CLASSIC; // - WWWW - Default Battle Speed
    gSaveBlock2Ptr->optionsRunShoes = OPTIONS_RUN_B_TO_WALK; // - NNNN3 -
    gSaveBlock2Ptr->optionsFollowersLegacy = 0;
    gSaveBlock2Ptr->playerLevelMode = OPTIONS_PLAYER_LEVEL_NORMAL;
    gSaveBlock2Ptr->playerLevel = 1;
    gSaveBlock2Ptr->playerXp = 0;
    gSaveBlock2Ptr->xpRate = OPTIONS_XP_RATE_SMOOTH;
    gSaveBlock2Ptr->xpCap = OPTIONS_XP_CAP_CLASSIC;
    gSaveBlock2Ptr->battleItems = NUZ_ITEMS_CLASSIC;
    gSaveBlock2Ptr->wildWeightsOff = FALSE;
}

static void ClearPokedexFlags(void)
{
    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    memset(&gSaveBlock1Ptr->dexSeen, 0, sizeof(gSaveBlock1Ptr->dexSeen));
}

void ClearAllContestWinnerPics(void)
{
    s32 i;

    ClearContestWinnerPicsInContestHall();

    // Clear Museum paintings
    for (i = MUSEUM_CONTEST_WINNERS_START; i < NUM_CONTEST_WINNERS; i++)
        gSaveBlock1Ptr->contestWinners[i] = sContestWinnerPicDummy;
}

static void ClearFrontierRecord(void)
{
    CpuFill32(0, &gSaveBlock2Ptr->frontier, sizeof(gSaveBlock2Ptr->frontier));

    gSaveBlock2Ptr->frontier.opponentNames[0][0] = EOS;
    gSaveBlock2Ptr->frontier.opponentNames[1][0] = EOS;
}

static EWRAM_DATA u8 sChosenStartRegion;

void MarkRegionObedienceOff(u8 region)
{
    switch (region)
    {
    case REGION_KANTO:
        FlagSet(FLAG_SE_OBEDIENCE_OFF_KANTO);
        break;
    case REGION_JOHTO:
        FlagSet(FLAG_SE_OBEDIENCE_OFF_JOHTO);
        break;
    case REGION_SINNOH:
        FlagSet(FLAG_SE_OBEDIENCE_OFF_SINNOH);
        break;
    case REGION_HOENN:
    default:
        FlagSet(FLAG_SE_OBEDIENCE_OFF_HOENN);
        break;
    }
}

// - PPPP4 / PPPP3 - Per-region obedience switch
bool8 RegionObedienceIsOff(void)
{
    // Route 23, Victory Road, Indigo Plateau, and the Pokemon League can be
    // reached from either Kanto or Johto. Obedience stays on unless both
    // regions have it off.
    if (IsKantoJohtoObedienceArea())
        return FlagGet(FLAG_SE_OBEDIENCE_OFF_KANTO) && FlagGet(FLAG_SE_OBEDIENCE_OFF_JOHTO);

    switch (GetCurrentRegion())
    {
    case REGION_KANTO:
        return FlagGet(FLAG_SE_OBEDIENCE_OFF_KANTO);
    case REGION_JOHTO:
        return FlagGet(FLAG_SE_OBEDIENCE_OFF_JOHTO);
    case REGION_SINNOH:
        return FlagGet(FLAG_SE_OBEDIENCE_OFF_SINNOH);
    case REGION_HOENN:
    default:
        return FlagGet(FLAG_SE_OBEDIENCE_OFF_HOENN);
    }
}

void Special_MarkCurrentRegionFreshStart(void)
{
    MarkRegionObedienceOff(GetCurrentRegion());
}

// - MMMM1 / PPPP1 - Chosen start region
void SetChosenStartRegion(u8 region)
{
    if (region == REGION_KANTO || region == REGION_JOHTO || region == REGION_HOENN || region == REGION_SINNOH)
        sChosenStartRegion = region;
    else
        sChosenStartRegion = REGION_HOENN;
}

// - MMMM3 - Start warp to that region's professor lab
static void WarpToTruck(void)
{
    u16 map;

    if (sChosenStartRegion != REGION_KANTO
     && sChosenStartRegion != REGION_JOHTO
     && sChosenStartRegion != REGION_SINNOH)
        sChosenStartRegion = REGION_HOENN;

    switch (sChosenStartRegion)
    {
    case REGION_KANTO:
        map = MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB;
        break;
    case REGION_JOHTO:
        map = MAP_NEW_BARK_TOWN_LAB_HNS;
        break;
    case REGION_SINNOH:
        map = MAP_SANDGEM_TOWN_ROWANS_LAB_SINNOH;
        break;
    default:
        map = MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB;
        break;
    }
    SetWarpDestination(MAP_GROUP(map), MAP_NUM(map), WARP_ID_NONE, 6, 12);
    WarpIntoMap();
}

void Sav2_ClearSetDefault(void)
{
    ClearSav2();
    SetDefaultOptions();
}

void ResetMenuAndMonGlobals(void)
{
    gDifferentSaveFile = FALSE;
    ResetPokedexScrollPositions();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetBagScrollPositions();
    ResetPokeblockScrollPositions();
}

static void RaiseVarTo(u16 var, u16 value)
{
    if (VarGet(var) < value)
        VarSet(var, value);
}

// - MMMM3 - Start Hoenn past the Littleroot intro and the Birch rescue.
// The rival waits on Route 103. Safe to run again on any save.
void Special_SkipHoennIntro(void)
{
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2);
    FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_FAT_MAN);
    FlagSet(FLAG_SET_WALL_CLOCK);
    RaiseVarTo(VAR_LITTLEROOT_INTRO_STATE, 7);
    RaiseVarTo(VAR_LITTLEROOT_HOUSES_STATE_MAY, 2);
    RaiseVarTo(VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2);
    RaiseVarTo(VAR_LITTLEROOT_TOWN_STATE, 2);
    RaiseVarTo(VAR_LITTLEROOT_RIVAL_STATE, 3);
    // - MMMM3 - The Pokédex and Running Shoes are already owned, so Birch's
    // Pokédex scene and Mom's shoe scene never start.
    FlagSet(FLAG_ADVENTURE_STARTED);
    FlagSet(FLAG_RECEIVED_POKEDEX_FROM_BIRCH);
    if (VarGet(VAR_CABLE_CLUB_TUTORIAL_STATE) == 0)
        VarSet(VAR_CABLE_CLUB_TUTORIAL_STATE, 1);
    RaiseVarTo(VAR_LITTLEROOT_TOWN_STATE, 4);
    if (FlagGet(FLAG_DEFEATED_RIVAL_ROUTE103) || VarGet(VAR_BIRCH_LAB_STATE) >= 4)
    {
        RaiseVarTo(VAR_BIRCH_LAB_STATE, 5);
        RaiseVarTo(VAR_LITTLEROOT_RIVAL_STATE, 4);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL);
    }
    FlagSet(FLAG_MET_RIVAL_MOM);
    FlagSet(FLAG_RIVAL_LEFT_FOR_ROUTE103);
    if (VarGet(VAR_OLDALE_RIVAL_STATE) == 1)
    {
        VarSet(VAR_OLDALE_RIVAL_STATE, 2);
        FlagSet(FLAG_HIDE_OLDALE_TOWN_RIVAL);
    }

    if (gSaveBlock2Ptr->playerGender == MALE)
    {
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING);
    }
    else
    {
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING);
    }

    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL);
    if (!FlagGet(FLAG_MET_RIVAL_LILYCOVE))
    {
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM);
    }

    if (VarGet(VAR_ROUTE101_STATE) < 3)
    {
        if (VarGet(VAR_ROUTE101_STATE) != 0)
            FlagClear(FLAG_HIDE_MAP_NAME_POPUP);
        VarSet(VAR_ROUTE101_STATE, 3);
    }
    FlagSet(FLAG_RESCUED_BIRCH);
    FlagSet(FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE);
    FlagSet(FLAG_HIDE_ROUTE_101_ZIGZAGOON);
    FlagSet(FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG);
    FlagClear(FLAG_HIDE_ROUTE_101_BOY);

    if (VarGet(VAR_BIRCH_LAB_STATE) < 3)
    {
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH);
        VarSet(VAR_BIRCH_LAB_STATE, 3);
    }
}

// - MMMM3 - Petalburg Gym is open for a challenge on the first visit.
// Skips the first-room meeting with Norman and Wally's catching tutorial.
void Special_ReadyPetalburgGym(void)
{
    u16 gymState = VarGet(VAR_PETALBURG_GYM_STATE);
    u16 cityState = VarGet(VAR_PETALBURG_CITY_STATE);

    if (gymState >= 6)
        return;

    if (gymState < 2)
    {
        FlagSet(FLAG_HIDE_PETALBURG_CITY_WALLYS_MOM);
        if (VarGet(VAR_BIRCH_LAB_STATE) >= 5)
            FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL);
        VarSet(VAR_BIRCH_STATE, 0);
    }
    FlagSet(FLAG_HIDE_PETALBURG_CITY_WALLY);
    FlagSet(FLAG_HIDE_PETALBURG_GYM_WALLY);

    if (cityState < 3)
    {
        if (cityState == 2)
        {
            FlagClear(FLAG_HIDE_MAP_NAME_POPUP);
            FlagClear(FLAG_DONT_TRANSITION_MUSIC);
        }
        VarSet(VAR_PETALBURG_CITY_STATE, 3);
    }

    VarSet(VAR_PETALBURG_GYM_STATE, 6);
    if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        FlagClear(FLAG_HIDE_PETALBURG_GYM_GREETER);
}

void NewGameInitData(void)
{
    if (gSaveFileStatus == SAVE_STATUS_EMPTY || gSaveFileStatus == SAVE_STATUS_CORRUPT)
        RtcReset();

    gDifferentSaveFile = TRUE;
    gSaveBlock2Ptr->encryptionKey = 0;
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetPokedex();
    ClearFrontierRecord();
    ClearSav1();
    ClearSav3();
    ClearAllMail();
    gSaveBlock2Ptr->specialSaveWarpFlags = 0;
    gSaveBlock2Ptr->gcnLinkFlags = 0;
    InitPlayerTrainerId();
    PlayTimeCounter_Reset();
    ClearPokedexFlags();
    InitEventData();
    ClearTVShowData();
    ResetGabbyAndTy();
    ClearSecretBases();
    ClearBerryTrees();
    SetMoney(&gSaveBlock1Ptr->money, 3000);
    SetCoins(0);
    ResetLinkContestBoolean();
    ResetGameStats();
    ClearAllContestWinnerPics();
    ClearPlayerLinkBattleRecords();
    InitSeedotSizeRecord();
    InitLotadSizeRecord();
    gPartiesCount[B_TRAINER_PLAYER] = 0;
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    DeactivateAllRoamers();
    gSaveBlock1Ptr->registeredItem = ITEM_NONE;
    ClearBag();
    gSaveBlock3Ptr->seTMsHMsMoved = TRUE; // Super Emerald: the TM/HM pocket is in SaveBlock3
    gSaveBlock1Ptr->seItemPocketsMoved = TRUE; // Super Emerald: Items and Key Items too
    memset(&gSaveBlock3Ptr->seFormats, 0, sizeof(gSaveBlock3Ptr->seFormats));
    NewGameInitPCItems();
    ClearPokeblocks();
    ClearDecorationInventories();
    InitEasyChatPhrases();
    SetMauvilleOldMan();
    InitDewfordTrend();
    ResetFanClub();
    ResetLotteryCorner();
    UpdateDailySeed();
    WarpToTruck();
    // Super Fire Red: both regions start with their map flags set
    RunScriptImmediately(EventScript_ResetAllMapFlagsFrlg);
    RunScriptImmediately(EventScript_ResetAllMapFlags);
    // Rival name is assigned here because NewGameInitData runs after Oak's speech.
    {
        static const u8 sText_Gary[] = _("GARY");
        StringCopy(gSaveBlock1Ptr->rivalName, sText_Gary);
    }
    ResetMiniGamesRecords();
    InitUnionRoomChatRegisteredTexts();
    InitLilycoveLady();
    ResetAllApprenticeData();
    ClearRankingHallRecords();
    InitMatchCallCounters();
    ClearMysteryGift();
    WipeTrainerNameRecords();
    ResetTrainerHillResults();
    ResetTrainerTowerResults();
    ResetContestLinkResults();
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    ResetItemFlags();
    ResetDexNav();
    ClearFollowerNPCData();
    if (sChosenStartRegion != REGION_KANTO
     && sChosenStartRegion != REGION_JOHTO
     && sChosenStartRegion != REGION_SINNOH)
        sChosenStartRegion = REGION_HOENN;
    // - PPPP1 - Save the start region
    gSaveBlock2Ptr->playerRegion = sChosenStartRegion;
    SE_SetStartProfessorHeal();
    // - NNNN - Start conditions
    // - NNNN2 - New game defaults
    // - JJJJ1 - New game writes the starting difficulty
    gSaveBlock2Ptr->diffShop = 0;
    gSaveBlock2Ptr->diffAI = 3;
    gSaveBlock2Ptr->diffLevel = 3;
    gSaveBlock2Ptr->enemyLvlScale = ENEMY_LVL_WEIGHTED;
    gSaveBlock3Ptr->enemyLvlScaleSet = TRUE;
    gSaveBlock2Ptr->diffBossRosters = 1;
    gSaveBlock2Ptr->enemyRosters = ENEMY_ROSTERS_SEEDED;
    gSaveBlock2Ptr->diffStatEvolve = 1;
    gSaveBlock2Ptr->isDifficultyLocked = FALSE;
    gSaveBlock2Ptr->wildEncounter = WILD_ENCOUNTER_HABITAT & 3;
    gSaveBlock2Ptr->wildEncounterHi = WILD_ENCOUNTER_HABITAT >> 2;
    gSaveBlock2Ptr->overworldWild = OPTIONS_OW_WILD_ON;
    gSaveBlock2Ptr->playerLevelMode = OPTIONS_PLAYER_LEVEL_NORMAL;
    gSaveBlock2Ptr->playerLevel = 1;
    gSaveBlock2Ptr->playerXp = 0;
    gSaveBlock2Ptr->xpRate = OPTIONS_XP_RATE_SMOOTH;
    gSaveBlock2Ptr->xpCap = OPTIONS_XP_CAP_CLASSIC;
    gSaveBlock2Ptr->battleItems = NUZ_ITEMS_CLASSIC;
    gSaveBlock3Ptr->physSpecSplit = PHYS_SPEC_ON;
    gSaveBlock3Ptr->gen1To = GEN1_TO_9;
    gSaveBlock3Ptr->grindMode = OPTIONS_GRIND_CLASSIC;
    gSaveBlock3Ptr->shinyOdds = OPTIONS_SHINY_CLASSIC;
    gSaveBlock3Ptr->xpShare = OPTIONS_XP_SHARE_ON;
    gSaveBlock3Ptr->optionsFollowers = OPTIONS_FOLLOWERS_SMART;
    gSaveBlock3Ptr->optionsVolume = OPTIONS_VOLUME_100;
    gSaveBlock3Ptr->followersMigrated = TRUE;
    gSaveBlock3Ptr->bossResetCount = 0;
    memset(&gNuzlockeSave, 0, sizeof(gNuzlockeSave));
    LegendHunt_OnStoryReset();

    FlagSet(FLAG_SYS_POKEDEX_GET);
    EnableNationalPokedex();
    FlagSet(FLAG_RECEIVED_POKEDEX_FROM_BIRCH);
    FlagSet(FLAG_ADVENTURE_STARTED);
    FlagSet(FLAG_SYS_POKENAV_GET);
    FlagSet(FLAG_RECEIVED_POKENAV);
    // - NNNN3 - Running shoes
    FlagSet(FLAG_SYS_B_DASH);
    FlagSet(FLAG_RECEIVED_RUNNING_SHOES);
    if (gSaveBlock2Ptr->optionsRunShoes == OPTIONS_RUN_B_TO_WALK)
        FlagSet(FLAG_SE_AUTO_RUN);
    else
        FlagClear(FLAG_SE_AUTO_RUN);

    // - MMMM4 / JJJJ1 / MMMM3 - Apply the survey and set up the start lab
    ApplyStagedNewGameSurvey();
    ApplyBattleStyleFromAiDifficulty();
    RunScriptImmediately(EventScript_SE_SetupStartLab);
}

// - PPPP1 - Read the saved start region
void GetPlayerStartRegion(void)
{
    gSpecialVar_Result = gSaveBlock2Ptr->playerRegion;
}

// - RRRR7 - Bank player XP for the reset
void Special_MarkResetPlusRun(void)
{
    sResetPlusRun = TRUE;
    BankPlayerXpForReset();
}

// - RRRR8 / JJJJ1 - Apply the reset difficulty
void SyncDifficultyToSaveBlock(void)
{
    u16 difficultyChoice = VarGet(VAR_0x8004);

    if (gSaveBlock2Ptr->preserveOptions)
    {
        gSaveBlock2Ptr->preserveOptions = FALSE;
        return;
    }

    ApplyDifficultyPreset(difficultyChoice);
    gSaveBlock2Ptr->isDifficultyLocked = FlagGet(FLAG_DIFF_LOCKED);
}

// - RRRR10 - Story flags reset, the rest of the save stays
void ResetPlusInitData(void)
{
    bool8 keepPokemonGet = FlagGet(FLAG_SYS_POKEMON_GET);

    InitEventData();
    ClearTVShowData();
    ResetGabbyAndTy();
    ClearSecretBases();
    ClearBerryTrees();
    ResetLinkContestBoolean();
    DeactivateAllRoamers();
    ClearPokeblocks();
    ClearDecorationInventories();
    InitDewfordTrend();
    ResetFanClub();
    ResetLotteryCorner();
    RunScriptImmediately(EventScript_ResetAllMapFlagsFrlg);
    RunScriptImmediately(EventScript_ResetAllMapFlags);
    gSaveBlock2Ptr->playerRegion = sResetStartRegion;
    SE_SetStartProfessorHeal();
    RunScriptImmediately(EventScript_SE_SetupStartLab);
    InitMatchCallCounters();
    ClearMysteryGift();
    ResetItemFlags();
    ResetDexNav();
    ClearFollowerNPCData();

    FlagSet(FLAG_SYS_POKEDEX_GET);
    EnableNationalPokedex();
    FlagSet(FLAG_RECEIVED_POKEDEX_FROM_BIRCH);
    FlagSet(FLAG_ADVENTURE_STARTED);
    if (keepPokemonGet)
        FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_SYS_POKENAV_GET);
    FlagSet(FLAG_RECEIVED_POKENAV);
    // - NNNN3 - Running shoes
    FlagSet(FLAG_SYS_B_DASH);
    FlagSet(FLAG_RECEIVED_RUNNING_SHOES);
    if (gSaveBlock2Ptr->optionsRunShoes == OPTIONS_RUN_B_TO_WALK)
        FlagSet(FLAG_SE_AUTO_RUN);
    else
        FlagClear(FLAG_SE_AUTO_RUN);
    FlagSet(FLAG_SET_WALL_CLOCK);
    SyncClockToSystemTime();
    ApplyBattleStyleFromAiDifficulty();

    BankPlayerXpForReset();
    if (sResetPlusRun)
    {
        FlagSet(FLAG_RESET_PLUS_RUN);
        if (!sProfessorStartOver)
            MarkRegionObedienceOff(sResetStartRegion);
    }

    // - RRRR12 / TTTT10 - Each region path below clears the legend hunt
    if (sResetStartRegion == REGION_KANTO)
    {
        FlagSet(FLAG_KANTO_LATER_VISIT);
        VarSet(VAR_MAP_SCENE_PALLET_TOWN_OAK, 1);
        VarSet(VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 0);
        LegendHunt_OnStoryReset();
        sResetPlusRun = FALSE;
        return;
    }

    if (sResetStartRegion == REGION_JOHTO || sResetStartRegion == REGION_SINNOH)
    {
        LegendHunt_OnStoryReset();
        sResetPlusRun = FALSE;
        return;
    }

    FlagSet(FLAG_HOENN_SECOND_PASS);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_CHIKORITA);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_CYNDAQUIL);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_TOTODILE);
    FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH);
    FlagSet(FLAG_HIDE_ROUTE_101_BIRCH);

    LegendHunt_OnStoryReset();
    sResetPlusRun = FALSE;
    ApplyStagedNewGameSurvey();
    ApplyBattleStyleFromAiDifficulty();
}

void ApplyBattleStyleFromAiDifficulty(void)
{
    // Battle Style is its own option. Presets set it; later AI changes leave it alone.
}

// - JJJJ1 - Difficulty presets
// - NNNN2 - Preset defaults
void ApplyDifficultyPreset(u8 level)
{
    u8 shop = 0;
    u8 items = NUZ_ITEMS_CLASSIC;
    u8 playerLevel = OPTIONS_PLAYER_LEVEL_NORMAL;
    u8 rosters = ENEMY_ROSTERS_SEEDED;
    u8 style = OPTIONS_BATTLE_STYLE_SHIFT;

    if (level < 1 || level > 7)
        level = 3;

    gSaveBlock2Ptr->xpCap = OPTIONS_XP_CAP_CLASSIC;
    gSaveBlock3Ptr->grindMode = OPTIONS_GRIND_CLASSIC;
    gSaveBlock2Ptr->enemyLvlScale = ENEMY_LVL_WEIGHTED;
    gSaveBlock3Ptr->enemyLvlScaleSet = TRUE;
    SetWildEncounterMode(WILD_ENCOUNTER_HABITAT);
    gSaveBlock2Ptr->wildWeightsOff = FALSE;
    gSaveBlock2Ptr->diffStatEvolve = 1;
    gSaveBlock3Ptr->gen1To = GEN1_TO_9;
    gSaveBlock3Ptr->physSpecSplit = PHYS_SPEC_ON;
    gSaveBlock2Ptr->gimmickZMoves = FALSE;
    gSaveBlock2Ptr->gimmickMega = FALSE;
    gSaveBlock3Ptr->gimmickMegaPermanent = FALSE;
    gSaveBlock2Ptr->gimmickDynamax = FALSE;
    gSaveBlock2Ptr->gimmickTera = FALSE;
    gSaveBlock3Ptr->gimmickTeraRefresh = FALSE;

    switch (level)
    {
    case 1:
        shop = 1;
        playerLevel = OPTIONS_PLAYER_LEVEL_FAST;
        break;
    case 2:
        shop = 2;
        playerLevel = OPTIONS_PLAYER_LEVEL_FAST;
        break;
    case 3:
        shop = 0;
        break;
    case 4:
        shop = 3;
        style = OPTIONS_BATTLE_STYLE_SET;
        break;
    case 5:
        shop = 4;
        style = OPTIONS_BATTLE_STYLE_SET;
        break;
    case 6:
        shop = 5;
        items = NUZ_ITEMS_ONE;
        rosters = ENEMY_ROSTERS_DYNAMIC;
        style = OPTIONS_BATTLE_STYLE_SET;
        break;
    case 7:
        shop = 6;
        items = NUZ_ITEMS_OFF;
        rosters = ENEMY_ROSTERS_DYNAMIC;
        style = OPTIONS_BATTLE_STYLE_SET;
        break;
    }

    gSaveBlock2Ptr->diffShop = shop;
    gSaveBlock2Ptr->diffAI = level;
    gSaveBlock2Ptr->diffLevel = level;
    gSaveBlock2Ptr->battleItems = items;
    gSaveBlock2Ptr->playerLevelMode = playerLevel;
    gSaveBlock2Ptr->enemyRosters = rosters;
    gSaveBlock2Ptr->diffBossRosters = rosters;
    gSaveBlock2Ptr->optionsBattleStyle = style;
}

void Special_ApplyDifficultyPreset(void)
{
    ApplyDifficultyPreset(VarGet(VAR_0x8004));
}

// - RRRR10 - Professor start over
void Special_BeginProfessorStartOver(void)
{
    sProfessorStartOver = TRUE;
    sResetStartRegion = VarGet(VAR_0x8004);
    sResetPlusRun = TRUE;
}

// - RRRR7 / RRRR10 - Fresh cash and XP after start over
void Special_FinishProfessorStartOver(void)
{
    SetMoney(&gSaveBlock1Ptr->money, 3000);
    gSaveBlock2Ptr->playerXp = 0;
    gSaveBlock2Ptr->playerLevel = PLAYER_LEVEL_MIN;
    FlagClear(FLAG_SE_OBEY_HIGHEST_BADGES);
    FlagClear(FLAG_SE_PROFESSOR_CHALLENGE);
    FlagSet(FLAG_SE_RECEIVED_SINNOH_STARTER);
    FlagSet(FLAG_SFR_RECEIVED_SINNOH_STARTER);
    VarSet(VAR_SE_KANTO_ARRIVAL, 2);
    VarSet(VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6);
    VarSet(VAR_SE_PROFESSOR_TRAVEL, 0);
    VarSet(VAR_SE_PROFESSOR_PROMPT, 0);
    RunScriptImmediately(EventScript_SE_SetupStartLab);
    VarSet(VAR_SE_START_LAB_STATE, 1);
    sProfessorStartOver = FALSE;
}

// - PPPP1 - Update the saved region on arrival
void Special_PrepareProfessorLabArrival(void)
{
    u16 dest = VarGet(VAR_SE_PROFESSOR_TRAVEL);

    if (dest == 1)
        gSaveBlock2Ptr->playerRegion = REGION_JOHTO;
    else if (dest == 2)
        gSaveBlock2Ptr->playerRegion = REGION_HOENN;
    else if (dest == 3)
        gSaveBlock2Ptr->playerRegion = REGION_KANTO;
    else if (dest == 4)
        gSaveBlock2Ptr->playerRegion = REGION_SINNOH;

    if (dest == 3)
        VarSet(VAR_SE_KANTO_ARRIVAL, 2);
    if (dest == 4)
        VarSet(VAR_SE_SINNOH_ARRIVAL, 2);
    FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH);
    FlagClear(FLAG_HIDE_OAK_IN_HIS_LAB);
    FlagSet(FLAG_SE_PROFESSOR_CHALLENGE);
    VarSet(VAR_SE_PROFESSOR_PROMPT, 1);
    VarSet(VAR_SE_PROFESSOR_TRAVEL, 0);
}

void Special_ArmProfessorPrompt(void)
{
    if (FlagGet(FLAG_SE_PROFESSOR_CHALLENGE))
        VarSet(VAR_SE_PROFESSOR_PROMPT, 1);
}

void Special_MigrateRegionTicket(void)
{
    if (CheckBagHasItem(ITEM_REGION_TICKET, 1))
        return;
    if (CheckBagHasItem(ITEM_JOHTO_TICKET, 1) || CheckBagHasItem(ITEM_CANALAVE_TICKET, 1))
        AddBagItem(ITEM_REGION_TICKET, 1);
}

// - PPPP - Region Ticket
void Special_TryAwardRegionTicket(void)
{
    if (CheckBagHasItem(ITEM_REGION_TICKET, 1))
    {
        FlagClear(FLAG_SE_REGION_TICKET_PENDING);
        gSpecialVar_Result = 2;
        return;
    }

    if (AddBagItem(ITEM_REGION_TICKET, 1))
    {
        FlagClear(FLAG_SE_REGION_TICKET_PENDING);
        gSpecialVar_Result = 1;
        return;
    }

    FlagSet(FLAG_SE_REGION_TICKET_PENDING);
    gSpecialVar_Result = 0;
}

static void ResetMiniGamesRecords(void)
{
    CpuFill16(0, &gSaveBlock2Ptr->berryCrush, sizeof(struct BerryCrush));
    SetBerryPowder(&gSaveBlock2Ptr->berryCrush.berryPowderAmount, 0);
    ResetPokemonJumpRecords();
    CpuFill16(0, &gSaveBlock2Ptr->berryPick, sizeof(struct BerryPickingResults));
}

static void ResetItemFlags(void)
{
#if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_FIRST_TIME
    memset(&gSaveBlock3Ptr->itemFlags, 0, sizeof(gSaveBlock3Ptr->itemFlags));
#endif
}

static void ResetDexNav(void)
{
#if USE_DEXNAV_SEARCH_LEVELS == TRUE
    memset(gSaveBlock3Ptr->dexNavSearchLevels, 0, sizeof(gSaveBlock3Ptr->dexNavSearchLevels));
#endif
    gSaveBlock3Ptr->dexNavChain = 0;
}
