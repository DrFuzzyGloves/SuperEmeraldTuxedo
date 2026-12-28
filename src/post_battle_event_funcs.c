#include "global.h"
#include "player_level.h"
#include "main.h"
#include "credits.h"
#include "event_data.h"
#include "hall_of_fame.h"
#include "hall_of_fame_frlg.h"
#include "load_save.h"
#include "overworld.h"
#include "script_pokemon_util.h"
#include "tv.h"
#include "pokedex.h"
#include "constants/heal_locations.h"
#include "reset_system.h"
#include "option_menu.h"

// Super Emerald: a legendary that runs away, or makes the player black out, is back the next time
// the player enters its map. One that was knocked out comes back after the next HALL OF FAME entry
// (any league), as Emerald already did for MEW, LATIAS/LATIOS, DEOXYS, LUGIA and HO-OH. A species
// the player has caught stays gone, which also keeps the captures of older saves.
// Not here: the story ones (KYOGRE, GROUDON, RAYQUAZA, DIALGA, PALKIA, SUICUNE...) and the ones that
// only ever leave when caught (the SE_LEG encounters, SOLGALEO/LUNALA, which already reset above).
struct SeLegendRespawn
{
    u16 species;
    u16 flags[3];
};

static const struct SeLegendRespawn sSeLegendRespawns[] =
{
    { SPECIES_REGIROCK,  { FLAG_DEFEATED_REGIROCK,       FLAG_HIDE_REGIROCK } },
    { SPECIES_REGICE,    { FLAG_DEFEATED_REGICE,         FLAG_HIDE_REGICE } },
    { SPECIES_REGISTEEL, { FLAG_DEFEATED_REGISTEEL,      FLAG_HIDE_REGISTEEL } },
    { SPECIES_MEWTWO,    { FLAG_FOUGHT_MEWTWO,           FLAG_HIDE_MEWTWO } },
    { SPECIES_ZAPDOS,    { FLAG_FOUGHT_ZAPDOS,           FLAG_HIDE_ZAPDOS } },
    { SPECIES_ARTICUNO,  { FLAG_FOUGHT_ARTICUNO,         FLAG_HIDE_ARTICUNO } },
    { SPECIES_REGIDRAGO, { FLAG_SFR_DEFEATED_REGIDRAGO,  FLAG_SFR_HIDE_REGIDRAGO } },
    { SPECIES_REGIELEKI, { FLAG_SFR_DEFEATED_REGIELEKI,  FLAG_SFR_HIDE_REGIELEKI } },
    { SPECIES_REGIGIGAS, { FLAG_SFR_DEFEATED_REGIGIGAS,  FLAG_SFR_HIDE_REGIGIGAS } },
    // SINNOH (se_sinnoh_legendaries.inc shows them again while their DONE flag is clear)
    { SPECIES_REGICE,    { FLAG_SN_DONE_REGICE,          FLAG_SN_HIDE_REGICE } },
    { SPECIES_REGIDRAGO, { FLAG_SN_DONE_REGIROCK,        FLAG_SN_HIDE_REGIROCK } },
    { SPECIES_REGIELEKI, { FLAG_SN_DONE_REGISTEEL,       FLAG_SN_HIDE_REGISTEEL } },
    { SPECIES_REGIGIGAS, { FLAG_SN_DONE_REGIGIGAS,       FLAG_SN_HIDE_REGIGIGAS } },
    { SPECIES_UXIE,      { FLAG_SN_DONE_UXIE,            FLAG_SN_HIDE_UXIE } },
    { SPECIES_AZELF,     { FLAG_SN_DONE_AZELF,           FLAG_SN_HIDE_AZELF } },
    { SPECIES_MESPRIT,   { FLAG_SE_DONE_MESPRIT,         FLAG_SN_HIDE_MESPRIT, FLAG_SE_MESPRIT_ROAMING } },
    { SPECIES_CRESSELIA, { FLAG_SE_DONE_CRESSELIA,       FLAG_SN_HIDE_CRESSELIA, FLAG_SE_CRESSELIA_ROAMING } },
    { SPECIES_DARKRAI,   { FLAG_SN_DONE_DARKRAI,         FLAG_SN_HIDE_DARKRAI } },
    { SPECIES_HEATRAN,   { FLAG_SN_DONE_HEATRAN,         FLAG_SN_HIDE_HEATRAN } },
    { SPECIES_GIRATINA,  { FLAG_SN_DONE_GIRATINA,        FLAG_SN_HIDE_GIRATINA } },
    { SPECIES_SHAYMIN,   { FLAG_SN_DONE_SHAYMIN,         FLAG_SN_HIDE_SHAYMIN } },
    { SPECIES_ARCEUS,    { FLAG_SN_DONE_ARCEUS,          FLAG_SN_HIDE_ARCEUS } },
};

void SeRespawnDefeatedLegendaries(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sSeLegendRespawns); i++)
    {
        const struct SeLegendRespawn *legend = &sSeLegendRespawns[i];

        if (!FlagGet(legend->flags[0]))
            continue;
        if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(legend->species), FLAG_GET_CAUGHT))
            continue;
        FlagClear(legend->flags[0]);
        FlagClear(legend->flags[1]);
        if (legend->flags[2] != 0)
            FlagClear(legend->flags[2]);
    }
}

// - JJJJ8 - Hall of Fame unlocks (Hoenn GameClear path)
int GameClear(void)
{
    int i;
    bool32 ribbonGet;
    struct RibbonCounter {
        u8 partyIndex;
        u8 count;
    } ribbonCounts[6];

    HealPlayerParty();
    SeRespawnDefeatedLegendaries();

    if (FlagGet(FLAG_SYS_GAME_CLEAR) == TRUE)
    {
        gHasHallOfFameRecords = TRUE;
    }
    else
    {
        gHasHallOfFameRecords = FALSE;
        FlagSet(FLAG_SYS_GAME_CLEAR);
    }

    if (GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME) == 0)
        SetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME, (gSaveBlock2Ptr->playTimeHours << 16) | (gSaveBlock2Ptr->playTimeMinutes << 8) | gSaveBlock2Ptr->playTimeSeconds);

    SetContinueGameWarpStatus();
    FlagClear(FLAG_RESET_PLUS_RUN);
    // - RRRR7 / RRRR2 - Champion returns stored XP, items, and cash and unlocks boxes
    RestoreBankedPlayerXp();
    ReleaseResetArchive();
    // - JJJJ8 / JJJJ9 - Award the clear mark and unlock difficulty
    if (gSaveBlock2Ptr->isDifficultyLocked || FlagGet(FLAG_DIFF_LOCKED))
    {
        AwardLockedClearMark();
        UnlockDifficulty();
        FlagClear(FLAG_DIFF_LOCKED);
    }

    if (gSaveBlock2Ptr->playerGender == MALE)
        SetContinueGameWarpToHealLocation(HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F);
    else
        SetContinueGameWarpToHealLocation(HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F);

    ribbonGet = FALSE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        ribbonCounts[i].partyIndex = i;
        ribbonCounts[i].count = 0;

        if (GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES)
         && !GetMonData(mon, MON_DATA_SANITY_IS_EGG)
         && !GetMonData(mon, MON_DATA_CHAMPION_RIBBON))
        {
            u8 val[1] = {TRUE};
            SetMonData(mon, MON_DATA_CHAMPION_RIBBON, val);
            ribbonCounts[i].count = GetMonData(mon, MON_DATA_RIBBON_COUNT);
            ribbonGet = TRUE;
        }
    }

    if (ribbonGet == TRUE)
    {
        IncrementGameStat(GAME_STAT_RECEIVED_RIBBONS);
        FlagSet(FLAG_SYS_RIBBON_GET);

        for (i = 1; i < 6; i++)
        {
            if (ribbonCounts[i].count > ribbonCounts[0].count)
            {
                struct RibbonCounter prevBest = ribbonCounts[0];
                ribbonCounts[0] = ribbonCounts[i];
                ribbonCounts[i] = prevBest;
            }
        }

        if (ribbonCounts[0].count > NUM_CUTIES_RIBBONS)
        {
            TryPutSpotTheCutiesOnAir(&gParties[B_TRAINER_PLAYER][ribbonCounts[0].partyIndex], MON_DATA_CHAMPION_RIBBON);
        }
    }

    SetMainCallback2(CB2_DoHallOfFameScreen);
    return 0;
}

bool8 SetCB2WhiteOut(void)
{
    SetMainCallback2(CB2_WhiteOut);
    return FALSE;
}

bool8 EnterHallOfFame(void)
{
    bool8 ribbonState;
    bool8 *r7;
    int i;
    bool8 gaveAtLeastOneRibbon;
    HealPlayerParty();
    SeRespawnDefeatedLegendaries();
    if (FlagGet(FLAG_SYS_GAME_CLEAR) == TRUE)
    {
        gHasHallOfFameRecords = TRUE;
    }
    else
    {
        gHasHallOfFameRecords = FALSE;
        FlagSet(FLAG_SYS_GAME_CLEAR);
    }
    if (GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME) == 0)
    {
        SetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME, (gSaveBlock2Ptr->playTimeHours << 16) | (gSaveBlock2Ptr->playTimeMinutes << 8) | gSaveBlock2Ptr->playTimeSeconds);
    }
    SetContinueGameWarpStatus();
    FlagClear(FLAG_RESET_PLUS_RUN);
    // - RRRR7 / RRRR2 - Champion returns stored XP, items, and cash and unlocks boxes
    RestoreBankedPlayerXp();
    ReleaseResetArchive();
    // - JJJJ8 / JJJJ9 - Award the clear mark and unlock difficulty
    if (gSaveBlock2Ptr->isDifficultyLocked || FlagGet(FLAG_DIFF_LOCKED))
    {
        AwardLockedClearMark();
        UnlockDifficulty();
        FlagClear(FLAG_DIFF_LOCKED);
    }
    // Super Emerald: continue where the League script set the respawn (SE_EventScript_HallOfFameRespawn):
    // NEW BARK after the first JOHTO LEAGUE win, PALLET after the KANTO rematch
    gSaveBlock1Ptr->continueGameWarp = gSaveBlock1Ptr->lastHealLocation;
    gaveAtLeastOneRibbon = FALSE;
    for (i = 0, r7 = &ribbonState; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SANITY_HAS_SPECIES) && !GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SANITY_IS_EGG))
        {
            if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_CHAMPION_RIBBON))
            {
                *r7 = TRUE;
                SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_CHAMPION_RIBBON, &ribbonState);
                gaveAtLeastOneRibbon = TRUE;
            }
        }
    }
    if (gaveAtLeastOneRibbon == TRUE)
    {
        IncrementGameStat(GAME_STAT_RECEIVED_RIBBONS);
        FlagSet(FLAG_SYS_RIBBON_GET);
    }
    SetMainCallback2(CB2_DoHallOfFameScreenFrlg);
    return FALSE;
}
