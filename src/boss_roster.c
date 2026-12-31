
#include "global.h"
#include "pokemon.h"
#include "random.h"
#include "constants/species.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/abilities.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "battle.h"
#include "constants/battle.h"
#include "data.h"
#include "boss_roster.h"
#include "event_data.h"
#include "gameplay_data.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "battle_gimmick.h"
#include "item.h"
#include "move.h"
#include "constants/form_change_types.h"
#include "constants/hold_effects.h"
#include "constants/pokemon.h"
#include "wild_encounter.h"
#include "level_scale.h"

//================================================================//
// - KKKK - Boss battles
//================================================================//
// - KKKK4 - Gym draft versus rival draft
struct BossRosterInfo {
    const struct BossRosterPool *pool;
    u8 category;
    bool8 lockStarterAce;
};

// - KKKK1 - Draft size limits
#define BOSS_FILLER_POOL_MAX 96
#define BOSS_WORKING_SIZE 8
#define BOSS_FILLER_COUNT 6
#define BOSS_ACE_SLOT_A 6
#define BOSS_ACE_SLOT_B 7

// - KKKK4 / KKKK12 - Draft kinds
enum BossDraftKind
{
    BOSS_DRAFT_NORMAL,
    BOSS_DRAFT_SINGLE_ACE,
    BOSS_DRAFT_ACE_PAIR,
};

static u32 sBossSeed;
static const struct BossAceEntry *sWorkingAces[BOSS_WORKING_SIZE];
static bool8 sWorkingIsAce[BOSS_WORKING_SIZE];
static u8 sDraftKind;
static u8 sDraftCount;

static bool8 GetBossRosterInfo(u8 leaderId, struct BossRosterInfo *info);
static inline u8 GetBestBossMonCounter(struct Pokemon *playerMon, struct Pokemon *tempBossPool, u8 availableMask, u8 mode);

// - KKKK21 / HHHH7 - Boss level band
void ApplyDynamicBossScaling(struct Pokemon *pool, u8 poolSize, u16 trainerId, u8 leaderId)
{
    ApplyScaledBossPool(pool, poolSize, sWorkingIsAce, trainerId, leaderId);
}

// Evaluate all 4 moves of an AI boss and return the index of the best one based on type matching

// - KKKK13 - Which trainer uses which pool
u8 GetLeaderIdFromTrainerId(u16 trainerId)
{
    switch (trainerId)
    {
        case TRAINER_ROXANNE_1:
        case TRAINER_ROXANNE_2:
        case TRAINER_ROXANNE_3:
        case TRAINER_ROXANNE_4:
        case TRAINER_ROXANNE_5:
            return 0;
        case TRAINER_BRAWLY_1:
        case TRAINER_BRAWLY_2:
        case TRAINER_BRAWLY_3:
        case TRAINER_BRAWLY_4:
        case TRAINER_BRAWLY_5:
            return 1;
        case TRAINER_WATTSON_1:
        case TRAINER_WATTSON_2:
        case TRAINER_WATTSON_3:
        case TRAINER_WATTSON_4:
        case TRAINER_WATTSON_5:
            return 2;
        case TRAINER_FLANNERY_1:
        case TRAINER_FLANNERY_2:
        case TRAINER_FLANNERY_3:
        case TRAINER_FLANNERY_4:
        case TRAINER_FLANNERY_5:
            return 3;
        case TRAINER_NORMAN_1:
        case TRAINER_NORMAN_2:
        case TRAINER_NORMAN_3:
        case TRAINER_NORMAN_4:
        case TRAINER_NORMAN_5:
            return 4;
        case TRAINER_WINONA_1:
        case TRAINER_WINONA_2:
        case TRAINER_WINONA_3:
        case TRAINER_WINONA_4:
        case TRAINER_WINONA_5:
            return 5;
        case TRAINER_TATE_AND_LIZA_1:
        case TRAINER_TATE_AND_LIZA_2:
        case TRAINER_TATE_AND_LIZA_3:
        case TRAINER_TATE_AND_LIZA_4:
        case TRAINER_TATE_AND_LIZA_5:
            return 6;
        case TRAINER_JUAN_1:
        case TRAINER_JUAN_2:
        case TRAINER_JUAN_3:
        case TRAINER_JUAN_4:
        case TRAINER_JUAN_5:
            return 7;
        case TRAINER_SIDNEY:
            return 8;
        case TRAINER_PHOEBE:
            return 9;
        case TRAINER_GLACIA:
            return 10;
        case TRAINER_DRAKE:
            return 11;
        case TRAINER_WALLACE:
            return BOSS_ROSTER_WALLACE;

        // Brendan and May share one pool. The trainer id says which starter is the ace.
        case TRAINER_BRENDAN_ROUTE_103_TREECKO:
        case TRAINER_BRENDAN_ROUTE_110_TREECKO:
        case TRAINER_BRENDAN_ROUTE_119_TREECKO:
        case TRAINER_BRENDAN_RUSTBORO_TREECKO:
        case TRAINER_BRENDAN_LILYCOVE_TREECKO:
        case TRAINER_BRENDAN_ROUTE_103_TORCHIC:
        case TRAINER_BRENDAN_ROUTE_110_TORCHIC:
        case TRAINER_BRENDAN_ROUTE_119_TORCHIC:
        case TRAINER_BRENDAN_RUSTBORO_TORCHIC:
        case TRAINER_BRENDAN_LILYCOVE_TORCHIC:
        case TRAINER_BRENDAN_ROUTE_103_MUDKIP:
        case TRAINER_BRENDAN_ROUTE_110_MUDKIP:
        case TRAINER_BRENDAN_ROUTE_119_MUDKIP:
        case TRAINER_BRENDAN_RUSTBORO_MUDKIP:
        case TRAINER_BRENDAN_LILYCOVE_MUDKIP:
        case TRAINER_MAY_ROUTE_103_TREECKO:
        case TRAINER_MAY_ROUTE_110_TREECKO:
        case TRAINER_MAY_ROUTE_119_TREECKO:
        case TRAINER_MAY_RUSTBORO_TREECKO:
        case TRAINER_MAY_LILYCOVE_TREECKO:
        case TRAINER_MAY_ROUTE_103_TORCHIC:
        case TRAINER_MAY_ROUTE_110_TORCHIC:
        case TRAINER_MAY_ROUTE_119_TORCHIC:
        case TRAINER_MAY_RUSTBORO_TORCHIC:
        case TRAINER_MAY_LILYCOVE_TORCHIC:
        case TRAINER_MAY_ROUTE_103_MUDKIP:
        case TRAINER_MAY_ROUTE_110_MUDKIP:
        case TRAINER_MAY_ROUTE_119_MUDKIP:
        case TRAINER_MAY_RUSTBORO_MUDKIP:
        case TRAINER_MAY_LILYCOVE_MUDKIP:
        case TRAINER_BRENDAN_PLACEHOLDER:
        case TRAINER_MAY_PLACEHOLDER:
        case TRAINER_SE_BRENDAN_EVERGRANDE_TREECKO:
        case TRAINER_SE_BRENDAN_EVERGRANDE_TORCHIC:
        case TRAINER_SE_BRENDAN_EVERGRANDE_MUDKIP:
        case TRAINER_SE_MAY_EVERGRANDE_TREECKO:
        case TRAINER_SE_MAY_EVERGRANDE_TORCHIC:
        case TRAINER_SE_MAY_EVERGRANDE_MUDKIP:
            return BOSS_ROSTER_RIVAL;

        case TRAINER_WALLY_MAUVILLE:
        case TRAINER_WALLY_VR_1:
        case TRAINER_WALLY_VR_2:
        case TRAINER_WALLY_VR_3:
        case TRAINER_WALLY_VR_4:
        case TRAINER_WALLY_VR_5:
            return BOSS_ROSTER_WALLY;

        case TRAINER_ARCHIE:
            return BOSS_ROSTER_ARCHIE;
        case TRAINER_MAXIE_MAGMA_HIDEOUT:
        case TRAINER_MAXIE_MT_CHIMNEY:
        case TRAINER_MAXIE_MOSSDEEP:
            return BOSS_ROSTER_MAXIE;
        case TRAINER_MATT:
            return BOSS_ROSTER_MATT;
        case TRAINER_SHELLY_WEATHER_INSTITUTE:
        case TRAINER_SHELLY_SEAFLOOR_CAVERN:
            return BOSS_ROSTER_SHELLY;
        case TRAINER_TABITHA_MT_CHIMNEY:
        case TRAINER_TABITHA_MAGMA_HIDEOUT:
        case TRAINER_TABITHA_MOSSDEEP:
            return BOSS_ROSTER_TABITHA;

        case TRAINER_STEVEN:
            return BOSS_ROSTER_STEVEN;

        // Kanto / FRLG gym leaders
        case TRAINER_LEADER_BROCK:
            return BOSS_ROSTER_BROCK;
        case TRAINER_LEADER_MISTY:
            return BOSS_ROSTER_MISTY;
        case TRAINER_LEADER_LT_SURGE:
            return BOSS_ROSTER_LT_SURGE;
        case TRAINER_LEADER_ERIKA:
            return BOSS_ROSTER_ERIKA;
        case TRAINER_LEADER_KOGA:
            return BOSS_ROSTER_KOGA;
        case TRAINER_LEADER_SABRINA:
            return BOSS_ROSTER_SABRINA;
        case TRAINER_LEADER_BLAINE:
            return BOSS_ROSTER_BLAINE;

        // Giovanni: Rocket hideout, Silph, and Viridian Gym share one pool
        case TRAINER_BOSS_GIOVANNI:
        case TRAINER_BOSS_GIOVANNI_2:
        case TRAINER_LEADER_GIOVANNI:
            return BOSS_ROSTER_GIOVANNI;

        // These league rooms keep the Kanto trainer IDs, but the fights are Johto's.
        case TRAINER_ELITE_FOUR_LORELEI:
        case TRAINER_ELITE_FOUR_LORELEI_2:
            return BOSS_ROSTER_WILL;
        case TRAINER_ELITE_FOUR_BRUNO:
        case TRAINER_ELITE_FOUR_BRUNO_2:
            return BOSS_ROSTER_KOGA_JOHTO;
        case TRAINER_ELITE_FOUR_AGATHA:
        case TRAINER_ELITE_FOUR_AGATHA_2:
            return BOSS_ROSTER_BRUNO_JOHTO;
        case TRAINER_ELITE_FOUR_LANCE:
        case TRAINER_ELITE_FOUR_LANCE_2:
            return BOSS_ROSTER_KAREN;

        // Blue / rival — suffix names the rival's starter
        case TRAINER_RIVAL_OAKS_LAB_SQUIRTLE:
        case TRAINER_RIVAL_OAKS_LAB_BULBASAUR:
        case TRAINER_RIVAL_OAKS_LAB_CHARMANDER:
        case TRAINER_RIVAL_ROUTE22_EARLY_SQUIRTLE:
        case TRAINER_RIVAL_ROUTE22_EARLY_BULBASAUR:
        case TRAINER_RIVAL_ROUTE22_EARLY_CHARMANDER:
        case TRAINER_RIVAL_CERULEAN_SQUIRTLE:
        case TRAINER_RIVAL_CERULEAN_BULBASAUR:
        case TRAINER_RIVAL_CERULEAN_CHARMANDER:
        case TRAINER_RIVAL_SS_ANNE_SQUIRTLE:
        case TRAINER_RIVAL_SS_ANNE_BULBASAUR:
        case TRAINER_RIVAL_SS_ANNE_CHARMANDER:
        case TRAINER_RIVAL_POKEMON_TOWER_SQUIRTLE:
        case TRAINER_RIVAL_POKEMON_TOWER_BULBASAUR:
        case TRAINER_RIVAL_POKEMON_TOWER_CHARMANDER:
        case TRAINER_RIVAL_SILPH_SQUIRTLE:
        case TRAINER_RIVAL_SILPH_BULBASAUR:
        case TRAINER_RIVAL_SILPH_CHARMANDER:
        case TRAINER_RIVAL_ROUTE22_LATE_SQUIRTLE:
        case TRAINER_RIVAL_ROUTE22_LATE_BULBASAUR:
        case TRAINER_RIVAL_ROUTE22_LATE_CHARMANDER:
        case TRAINER_SE_BLUE_REMATCH:
            return BOSS_ROSTER_RIVAL_KANTO;

        // - KKKK57 - These champion ids are Lance in this build and use the Johto Lance roster
        case TRAINER_CHAMPION_FIRST_SQUIRTLE:
        case TRAINER_CHAMPION_FIRST_BULBASAUR:
        case TRAINER_CHAMPION_FIRST_CHARMANDER:
        case TRAINER_CHAMPION_REMATCH_SQUIRTLE:
        case TRAINER_CHAMPION_REMATCH_BULBASAUR:
        case TRAINER_CHAMPION_REMATCH_CHARMANDER:
            return BOSS_ROSTER_LANCE_JOHTO;

        case TRAINER_SE_LEADER_FALKNER:
        case TRAINER_SE_LEADER_FALKNER_REMATCH:
            return BOSS_ROSTER_FALKNER;
        case TRAINER_SE_LEADER_BUGSY:
        case TRAINER_SE_LEADER_BUGSY_REMATCH:
            return BOSS_ROSTER_BUGSY;
        case TRAINER_SE_LEADER_WHITNEY:
        case TRAINER_SE_LEADER_WHITNEY_REMATCH:
            return BOSS_ROSTER_WHITNEY;
        case TRAINER_SE_LEADER_MORTY:
        case TRAINER_SE_LEADER_MORTY_REMATCH:
            return BOSS_ROSTER_MORTY;
        case TRAINER_SE_LEADER_CHUCK:
        case TRAINER_SE_LEADER_CHUCK_REMATCH:
            return BOSS_ROSTER_CHUCK;
        case TRAINER_SE_LEADER_JASMINE:
        case TRAINER_SE_LEADER_JASMINE_REMATCH:
            return BOSS_ROSTER_JASMINE;
        case TRAINER_SE_LEADER_PRYCE:
        case TRAINER_SE_LEADER_PRYCE_REMATCH:
            return BOSS_ROSTER_PRYCE;
        case TRAINER_SE_LEADER_CLAIR:
        case TRAINER_SE_LEADER_CLAIR_REMATCH:
            return BOSS_ROSTER_CLAIR;
        case TRAINER_SE_LEADER_ROARK:
        case TRAINER_SE_LEADER_ROARK_REMATCH:
            return BOSS_ROSTER_ROARK;
        case TRAINER_SE_LEADER_GARDENIA:
        case TRAINER_SE_LEADER_GARDENIA_REMATCH:
            return BOSS_ROSTER_GARDENIA;
        case TRAINER_SE_LEADER_MAYLENE:
        case TRAINER_SE_LEADER_MAYLENE_REMATCH:
            return BOSS_ROSTER_MAYLENE;
        case TRAINER_SE_LEADER_WAKE:
        case TRAINER_SE_LEADER_WAKE_REMATCH:
            return BOSS_ROSTER_WAKE;
        case TRAINER_SE_LEADER_FANTINA:
        case TRAINER_SE_LEADER_FANTINA_REMATCH:
            return BOSS_ROSTER_FANTINA;
        case TRAINER_SE_LEADER_BYRON:
        case TRAINER_SE_LEADER_BYRON_REMATCH:
            return BOSS_ROSTER_BYRON;
        case TRAINER_SE_LEADER_CANDICE:
        case TRAINER_SE_LEADER_CANDICE_REMATCH:
            return BOSS_ROSTER_CANDICE;
        case TRAINER_SE_LEADER_VOLKNER:
        case TRAINER_SE_LEADER_VOLKNER_REMATCH:
            return BOSS_ROSTER_VOLKNER;
        case TRAINER_SE_ELITE_FOUR_AARON:
        case TRAINER_SE_ELITE_FOUR_AARON_REMATCH:
            return BOSS_ROSTER_AARON;
        case TRAINER_SE_ELITE_FOUR_BERTHA:
        case TRAINER_SE_ELITE_FOUR_BERTHA_REMATCH:
            return BOSS_ROSTER_BERTHA;
        case TRAINER_SE_ELITE_FOUR_FLINT:
        case TRAINER_SE_ELITE_FOUR_FLINT_REMATCH:
            return BOSS_ROSTER_FLINT;
        case TRAINER_SE_ELITE_FOUR_LUCIAN:
        case TRAINER_SE_ELITE_FOUR_LUCIAN_REMATCH:
            return BOSS_ROSTER_LUCIAN;
        case TRAINER_SE_CHAMPION_CYNTHIA:
        case TRAINER_SE_CHAMPION_CYNTHIA_REMATCH:
            return BOSS_ROSTER_CYNTHIA;
        case TRAINER_SE_ORO_1_FERALIGATR:
        case TRAINER_SE_ORO_1_MEGANIUM:
        case TRAINER_SE_ORO_1_TYPHLOSION:
        case TRAINER_SE_ORO_2_FERALIGATR:
        case TRAINER_SE_ORO_2_MEGANIUM:
        case TRAINER_SE_ORO_2_TYPHLOSION:
        case TRAINER_SE_ORO_3_FERALIGATR:
        case TRAINER_SE_ORO_3_MEGANIUM:
        case TRAINER_SE_ORO_3_TYPHLOSION:
        case TRAINER_SE_ORO_REMATCH_FERALIGATR:
        case TRAINER_SE_ORO_REMATCH_MEGANIUM:
        case TRAINER_SE_ORO_REMATCH_TYPHLOSION:
            return BOSS_ROSTER_ORO;
        case TRAINER_SE_LUCAS_1_INFERNAPE:
        case TRAINER_SE_LUCAS_1_EMPOLEON:
        case TRAINER_SE_LUCAS_1_TORTERRA:
        case TRAINER_SE_LUCAS_2_INFERNAPE:
        case TRAINER_SE_LUCAS_2_EMPOLEON:
        case TRAINER_SE_LUCAS_2_TORTERRA:
        case TRAINER_SE_LUCAS_3_INFERNAPE:
        case TRAINER_SE_LUCAS_3_EMPOLEON:
        case TRAINER_SE_LUCAS_3_TORTERRA:
        case TRAINER_SE_LUCAS_REMATCH_INFERNAPE:
        case TRAINER_SE_LUCAS_REMATCH_EMPOLEON:
        case TRAINER_SE_LUCAS_REMATCH_TORTERRA:
            return BOSS_ROSTER_LUCAS;
        case TRAINER_SE_RED:
            return BOSS_ROSTER_RED;
        case TRAINER_SE_WALLY_KANTO:
        case TRAINER_SE_WALLY_SINNOH:
            return BOSS_ROSTER_WALLY;
        case TRAINER_SE_STEVEN_SINNOH:
            return BOSS_ROSTER_STEVEN;

        case TRAINER_PROTON_2_HNS:
        case TRAINER_SE_PROTON_RETURN:
        case TRAINER_SE_WAREHOUSE_ADMIN:
            return BOSS_ROSTER_PROTON;
        case TRAINER_SE_PETREL_RETURN:
            return BOSS_ROSTER_PETREL;
        case TRAINER_ARIANA_2_HNS:
        case TRAINER_SE_ARIANA_RETURN:
        case TRAINER_SE_ARIANA_FINAL:
            return BOSS_ROSTER_ARIANA;
        case TRAINER_SE_ARCHER_RETURN:
        case TRAINER_SE_ARCHER_FINAL:
            return BOSS_ROSTER_ARCHER;

        case TRAINER_SE_MARS_RETURN:
        case TRAINER_BENJAMIN_4_SINNOH:
        case TRAINER_DYLAN_3_SINNOH:
        case TRAINER_SOPHIE_SINNOH:
        case TRAINER_BRAXTON_SINNOH:
            return BOSS_ROSTER_MARS;
        case TRAINER_SE_JUPITER_RETURN:
        case TRAINER_DYLAN_4_SINNOH:
        case TRAINER_COBY_SINNOH:
        case TRAINER_PAXTON_SINNOH:
            return BOSS_ROSTER_JUPITER;
        case TRAINER_SE_SATURN_RETURN:
        case TRAINER_BENJAMIN_3_SINNOH:
        case TRAINER_ABIGAIL_4_SINNOH:
            return BOSS_ROSTER_SATURN;
        case TRAINER_SE_CYRUS_FINAL:
        case TRAINER_DYLAN_5_SINNOH:
        case TRAINER_ABIGAIL_5_SINNOH:
        case TRAINER_ELLIOT_2_SINNOH:
            return BOSS_ROSTER_CYRUS;

        case TRAINER_CALVIN_3_SINNOH:
        case TRAINER_CALVIN_4_SINNOH:
        case TRAINER_CALVIN_5_SINNOH:
        case TRAINER_ELLIOT_5_SINNOH:
        case TRAINER_BENJAMIN_1_SINNOH:
        case TRAINER_BENJAMIN_2_SINNOH:
        case TRAINER_PABLO_1_SINNOH:
        case TRAINER_ISAIAH_2_SINNOH:
        case TRAINER_ISAIAH_3_SINNOH:
        case TRAINER_CELINA_SINNOH:
        case TRAINER_HAYDEN_SINNOH:
        case TRAINER_BIANCA_SINNOH:
        case TRAINER_MARIA_1_SINNOH:
        case TRAINER_MARIA_2_SINNOH:
        case TRAINER_MARIA_3_SINNOH:
            return BOSS_ROSTER_BARRY;

        default: return 0xFF; // 0xFF means "This is just a normal route trainer"
    }
}


// - HHHH - Helpers for (D)Evolution
// GetSpeciesEvolutions returns the classic table or the rebalanced table for the Stat & Evolve choice.
static u8 EvolutionLevelTrigger(u16 method, u16 param)
{
    if (method != EVO_LEVEL && method != EVO_LEVEL_BATTLE_ONLY)
        return 0;
    if (param == 0 || param > MAX_LEVEL)
        return 0;
    return param;
}

static u8 GetRequiredEvolutionLevel(u16 preEvo, u16 targetSpecies)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(preEvo);
    u8 requiredLevel;
    int i;

    if (evolutions == NULL)
        return 0;

    targetSpecies = SanitizeSpeciesId(targetSpecies);
    for (i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
    {
        if (SanitizeSpeciesId(evolutions[i].targetSpecies) != targetSpecies)
            continue;

        requiredLevel = EvolutionLevelTrigger(evolutions[i].method, evolutions[i].param);
        if (requiredLevel > 0)
            return requiredLevel;
    }
    return 0;
}
// -------------------------------------

// - HHHH12 - Level Scaling - Regional form from a held item
// The plain form waits when the Pokémon is holding the item that takes the other form.
static bool8 RegionalItemClaimsPlainEvolution(const struct Evolution *evolutions, int index, u16 held)
{
    u16 method = evolutions[index].method;
    u16 param = evolutions[index].param;
    int k, p;

    if (evolutions[index].params != NULL)
        return FALSE;

    for (k = 0; evolutions[k].method != EVOLUTIONS_END; k++)
    {
        if (k == index || evolutions[k].params == NULL)
            continue;
        if (evolutions[k].method != method || evolutions[k].param != param)
            continue;
        for (p = 0; evolutions[k].params[p].condition != CONDITIONS_END; p++)
        {
            if (evolutions[k].params[p].condition == IF_HOLD_REGION_ITEM
             && ItemIsFromRegion(held, evolutions[k].params[p].arg1))
                return TRUE;
        }
    }
    return FALSE;
}

// - HHHH6 - Wild pre-evolution list
// Habitat and random rolls can land on these evolved species. The pre-evolution
// is listed here so the wild can start at the baby or base without scanning
// every species. Only level evolutions are listed. Friendship and item
// evolutions stay on the rolled species, matching the old reverse check.
static const u16 sHabitatWildPreEvo[][2] =
{
    { SPECIES_AVALUGG, SPECIES_BERGMITE },
    { SPECIES_AVALUGG_HISUI, SPECIES_BERGMITE },
    { SPECIES_BEAUTIFLY, SPECIES_SILCOON },
    { SPECIES_BRAVIARY, SPECIES_RUFFLET },
    { SPECIES_BRAVIARY_HISUI, SPECIES_RUFFLET },
    { SPECIES_CASCOON, SPECIES_WURMPLE },
    { SPECIES_COSMOEM, SPECIES_COSMOG },
    { SPECIES_DARTRIX, SPECIES_ROWLET },
    { SPECIES_DECIDUEYE, SPECIES_DARTRIX },
    { SPECIES_DECIDUEYE_HISUI, SPECIES_DARTRIX },
    { SPECIES_DEWOTT, SPECIES_OSHAWOTT },
    { SPECIES_DUSTOX, SPECIES_CASCOON },
    { SPECIES_ELECTABUZZ, SPECIES_ELEKID },
    { SPECIES_FROGADIER, SPECIES_FROAKIE },
    { SPECIES_GARDEVOIR, SPECIES_KIRLIA },
    { SPECIES_GASTRODON_EAST, SPECIES_SHELLOS_EAST },
    { SPECIES_GLALIE, SPECIES_SNORUNT },
    { SPECIES_GOODRA, SPECIES_SLIGGOO },
    { SPECIES_GOODRA_HISUI, SPECIES_SLIGGOO_HISUI },
    { SPECIES_GRENINJA, SPECIES_FROGADIER },
    { SPECIES_HITMONCHAN, SPECIES_TYROGUE },
    { SPECIES_HITMONLEE, SPECIES_TYROGUE },
    { SPECIES_HITMONTOP, SPECIES_TYROGUE },
    { SPECIES_JYNX, SPECIES_SMOOCHUM },
    { SPECIES_KIRLIA, SPECIES_RALTS },
    { SPECIES_LUNALA, SPECIES_COSMOEM },
    { SPECIES_LYCANROC_DUSK, SPECIES_ROCKRUFF_OWN_TEMPO },
    { SPECIES_LYCANROC_MIDNIGHT, SPECIES_ROCKRUFF },
    { SPECIES_MAGMAR, SPECIES_MAGBY },
    { SPECIES_MAROWAK, SPECIES_CUBONE },
    { SPECIES_MAROWAK_ALOLA, SPECIES_CUBONE },
    { SPECIES_MAUSHOLD_FOUR, SPECIES_TANDEMAUS },
    { SPECIES_MEOWSTIC_F, SPECIES_ESPURR },
    { SPECIES_MOTHIM_SANDY, SPECIES_BURMY_SANDY },
    { SPECIES_MOTHIM_TRASH, SPECIES_BURMY_TRASH },
    { SPECIES_NIDORINA, SPECIES_NIDORAN_F },
    { SPECIES_NIDORINO, SPECIES_NIDORAN_M },
    { SPECIES_OINKOLOGNE_F, SPECIES_LECHONK },
    { SPECIES_QUILAVA, SPECIES_CYNDAQUIL },
    { SPECIES_SAMUROTT, SPECIES_DEWOTT },
    { SPECIES_SAMUROTT_HISUI, SPECIES_DEWOTT },
    { SPECIES_SAWSBUCK_AUTUMN, SPECIES_DEERLING_AUTUMN },
    { SPECIES_SAWSBUCK_SUMMER, SPECIES_DEERLING_SUMMER },
    { SPECIES_SAWSBUCK_WINTER, SPECIES_DEERLING_WINTER },
    { SPECIES_SILCOON, SPECIES_WURMPLE },
    { SPECIES_SLIGGOO, SPECIES_GOOMY },
    { SPECIES_SLIGGOO_HISUI, SPECIES_GOOMY },
    { SPECIES_SLOWBRO, SPECIES_SLOWPOKE },
    { SPECIES_SOLGALEO, SPECIES_COSMOEM },
    { SPECIES_TOXTRICITY_LOW_KEY, SPECIES_TOXEL },
    { SPECIES_TYPHLOSION, SPECIES_QUILAVA },
    { SPECIES_TYPHLOSION_HISUI, SPECIES_QUILAVA },
    { SPECIES_WEEZING, SPECIES_KOFFING },
    { SPECIES_WEEZING_GALAR, SPECIES_KOFFING },
    { SPECIES_WOBBUFFET, SPECIES_WYNAUT },
    { SPECIES_WORMADAM_SANDY, SPECIES_BURMY_SANDY },
    { SPECIES_WORMADAM_TRASH, SPECIES_BURMY_TRASH },
};

static u16 GetHabitatWildPreEvolution(u16 species)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sHabitatWildPreEvo); i++)
    {
        if (sHabitatWildPreEvo[i][0] == species)
            return sHabitatWildPreEvo[i][1];
    }
    return SPECIES_NONE;
}

static void SetWildEvolutionSpecies(struct Pokemon *mon, u16 species)
{
    u16 maxHP;

    SetMonData(mon, MON_DATA_SPECIES, &species);
    CalculateMonStats(mon);
    maxHP = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &maxHP);
    SetMonData(mon, MON_DATA_NICKNAME, gSpeciesInfo[species].speciesName);
}

// - HHHH6 / HHHH8 / HHHH9 / KKKK22 - Devolve to the stage for this level
static void DevolveWildBySpeciesScan(struct Pokemon *mon)
{
    u16 currentSpecies = GetMonData(mon, MON_DATA_SPECIES);
    u8 level = GetMonData(mon, MON_DATA_LEVEL);
    bool8 devolved = TRUE;

    while (devolved)
    {
        u16 preEvo;

        devolved = FALSE;
        preEvo = GetSpeciesPreEvolution(currentSpecies);
        if (preEvo != SPECIES_NONE && preEvo != currentSpecies)
        {
            u8 requiredLevel = GetRequiredEvolutionLevel(preEvo, currentSpecies);

            if (requiredLevel > 0 && level < requiredLevel)
            {
                currentSpecies = preEvo;
                SetWildEvolutionSpecies(mon, currentSpecies);
                devolved = TRUE;
            }
        }
    }
}

// - HHHH6 - Start habitat wilds at the base stage
// Habitat and random rolls start at the baby or base of a level-evolution line.
// Forward evolution is then the only stage check.
static void StartHabitatWildAtBase(struct Pokemon *mon)
{
    u16 currentSpecies = GetMonData(mon, MON_DATA_SPECIES);
    bool8 stepped = TRUE;

    while (stepped)
    {
        u16 preEvo;

        stepped = FALSE;
        preEvo = GetHabitatWildPreEvolution(currentSpecies);
        if (preEvo != SPECIES_NONE && IsSpeciesEnabled(preEvo))
        {
            currentSpecies = preEvo;
            SetWildEvolutionSpecies(mon, currentSpecies);
            stepped = TRUE;
        }
    }
}

// - KKKK22 - Boss evolution
// - HHHH8 - Level Scaling - Boss evolve and devolve
// zeroEvoLevel is the stand-in when the data lists 0. A real level uses its own number.
// Wilds pass EVO_ZERO_LEVEL_WILD. Trainers pass 30 and bosses pass 25.
static void ApplyForwardEvolution(struct Pokemon *mon, u8 zeroEvoLevel)
{
    u16 currentSpecies = GetMonData(mon, MON_DATA_SPECIES);
    u8 level = GetMonData(mon, MON_DATA_LEVEL);

    // --- PART 2: FORWARD EVOLUTION ---
    bool8 evolved = TRUE;

    while (evolved)
    {
        evolved = FALSE;

        u16 possibleTargets[16];
        u8 possibleEvoLevels[16];
        u16 possibleEvoTypes[16];
        u8 validEvos = 0;

        // Selected Stat & Evolve table: rebalanced triggers when that option is on, otherwise classic.
        const struct Evolution *evolutions = GetSpeciesEvolutions(currentSpecies);

        if (evolutions != NULL)
        {
            for (int i = 0; evolutions[i].method != EVOLUTIONS_END && validEvos < 16; i++)
            {
                u16 method = evolutions[i].method;
                u16 param = evolutions[i].param;
                u16 target = evolutions[i].targetSpecies;
                u8 requiredLevel;
                u8 evoType;

                if (SanitizeSpeciesId(target) == SPECIES_NONE)
                    continue;

                // - HHHH10 - Level Scaling - A solo way to evolve
                // A real level that also asks for a held item only counts when the Pokémon is holding it.
                // A real level that also asks for missing health only counts when that much health is missing.
                // - HHHH12 - Level Scaling - Regional form from a held item
                {
                    u16 held = GetMonData(mon, MON_DATA_HELD_ITEM);

                    if (evolutions[i].params != NULL)
                    {
                        const struct EvolutionParam *extra = evolutions[i].params;
                        u32 hp = GetMonData(mon, MON_DATA_HP);
                        u32 maxHp = GetMonData(mon, MON_DATA_MAX_HP);
                        bool8 blocked = FALSE;
                        int p;

                        for (p = 0; extra[p].condition != CONDITIONS_END; p++)
                        {
                            if (extra[p].condition == IF_HOLD_REGION_ITEM && !ItemIsFromRegion(held, extra[p].arg1))
                                blocked = TRUE;
                            if ((method == EVO_LEVEL || method == EVO_LEVEL_BATTLE_ONLY) && param > 0)
                            {
                                if (extra[p].condition == IF_HOLD_ITEM && held != extra[p].arg1)
                                    blocked = TRUE;
                                if (extra[p].condition == IF_CURRENT_DAMAGE_GE && (hp == 0 || maxHp < extra[p].arg1 || maxHp - hp < extra[p].arg1))
                                    blocked = TRUE;
                            }
                        }
                        if (blocked)
                            continue;
                    }
                    else if (RegionalItemClaimsPlainEvolution(evolutions, i, held))
                    {
                        continue;
                    }
                }

                // 0 means a condition or a trade. 1 is that path, 0 is a real level, 2 is a stone or other item.
                // evoType follows the evolution method. It is not chosen from wild, trainer, or boss.
                if (param == 0)
                {
                    requiredLevel = zeroEvoLevel;
                    evoType = 1;
                    // - HHHH6 - A wild stand-in cannot replace a real level requirement.
                    // Haunter's trade path lists 0, but Stat & Evolve also lists level 42 for Gengar.
                    if (zeroEvoLevel == EVO_ZERO_LEVEL_WILD)
                    {
                        u8 levelReq = GetRequiredEvolutionLevel(currentSpecies, target);

                        if (levelReq > 0)
                            requiredLevel = levelReq;
                    }
                }
                else if (EvolutionLevelTrigger(method, param) > 0)
                {
                    requiredLevel = EvolutionLevelTrigger(method, param);
                    evoType = 0;
                }
                else if (method == EVO_LEVEL || method == EVO_LEVEL_BATTLE_ONLY)
                {
                    continue;
                }
                else
                {
                    // - HHHH11 - Evolution items / stones on scaled wild/trainer/boss mons
                    requiredLevel = 50;
                    evoType = 2;
                }

                if (level < requiredLevel)
                    continue;

                possibleTargets[validEvos] = target;
                possibleEvoLevels[validEvos] = requiredLevel;
                possibleEvoTypes[validEvos] = evoType;
                validEvos++;
            }
        }

        if (validEvos > 0)
        {
            u8 choice = Random() % validEvos;
            u16 targetSpecies = possibleTargets[choice];
            u8 evoReq = possibleEvoLevels[choice];
            u16 evoType = possibleEvoTypes[choice];
            s16 evoChance;

            // Wilds use the wild stand-in and the wild chance. Trainers and bosses
            // keep the method curves below. A wild level evolution still uses the
            // level-method curve, which is what leaves only a small Gastly chance
            // once the line is past its level.
            if (zeroEvoLevel == EVO_ZERO_LEVEL_WILD && evoType != 0)
                evoChance = 200 + ((level - evoReq) * 20);
            else if (evoType == 0)
                evoChance = 700 + ((level - evoReq) * 70);
            else if (evoType == 1)
                evoChance = 400 + ((level - evoReq) * 40);
            else
                evoChance = 200 + ((level - evoReq) * 20);

            if (evoChance < 0)
                evoChance = 0;
            if (evoType == 2)
            {
                if (evoChance > 500)
                    evoChance = 500;
            }
            else if (evoChance > 1010)
            {
                evoChance = 1010;
            }

            u16 roll = Random() & 1023;

            if (roll < evoChance)
            {
                currentSpecies = targetSpecies;

                SetMonData(mon, MON_DATA_SPECIES, &currentSpecies);

                CalculateMonStats(mon);
                u16 maxHP = GetMonData(mon, MON_DATA_MAX_HP);
                SetMonData(mon, MON_DATA_HP, &maxHP);
                SetMonData(mon, MON_DATA_NICKNAME, gSpeciesInfo[currentSpecies].speciesName);

                evolved = TRUE;
            }
            else if (evoType == 0 && evoChance == 1000 && GetMonData(mon, MON_DATA_HELD_ITEM) == ITEM_NONE)
            {
                u16 everstone = ITEM_EVERSTONE;
                SetMonData(mon, MON_DATA_HELD_ITEM, &everstone);
            }
        }
    }
}

// - HHHH6 / HHHH8 / HHHH9 / KKKK22 - Shared evolve and devolve pass
void ApplyDynamicEvolution(struct Pokemon *mon, u8 zeroEvoLevel)
{
    DevolveWildBySpeciesScan(mon);
    ApplyForwardEvolution(mon, zeroEvoLevel);
}

// - HHHH6 - Habitat and random wild evolution
// Habitat and random wilds skip the species-wide pre-evolution scan. The roll
// starts at the base of a level-evolution line, then only forward evolution runs.
void ApplyHabitatWildEvolution(struct Pokemon *mon, u8 zeroEvoLevel)
{
    StartHabitatWildAtBase(mon);
    ApplyForwardEvolution(mon, zeroEvoLevel);
}



// - KKKK11 - Seeded roll
static inline void InitBossSeed(u32 trainerId, u8 leaderId, u8 resetCount)
{
    sBossSeed = trainerId ^ (leaderId * 0x1A2B3C) ^ ((u32)resetCount * 0x01010101u);
}

static inline u16 GetBossRoll(u8 mode, u16 max)
{
    if (max == 0)
        return 0;
    if (mode == 1)
    {
        sBossSeed = (sBossSeed * 1103515245u) + 12345u;
        return ((sBossSeed >> 16) & 0xFFFF) % max;
    }
    return Random() % max;
}

static void ShuffleIndices(u8 *indices, u8 count, u8 mode)
{
    u8 i;
    for (i = count; i > 1; i--)
    {
        u16 roll = GetBossRoll(mode, i);
        u8 temp = indices[i - 1];
        indices[i - 1] = indices[roll];
        indices[roll] = temp;
    }
}

// - KKKK11 / RRRR10 - New seed after a story reset
static void BumpBossResetCount(void)
{
    u8 n = gSaveBlock3Ptr->bossResetCount;
    n = (n + 1) & 0xF;
    gSaveBlock3Ptr->bossResetCount = n;
}

// Exported for reset_system.c
void BossRoster_OnReset(void)
{
    BumpBossResetCount();
}

static bool8 SpeciesIsOneOf(u16 species, const u16 *line, u8 count)
{
    u8 i;

    for (i = 0; i < count; i++)
    {
        if (species == line[i])
            return TRUE;
    }
    return FALSE;
}

static bool8 PlayerOwnsStarterLine(const u16 *line, u8 count)
{
    u8 i;
    u8 box;
    u8 slot;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (SpeciesIsOneOf(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES), line, count))
            return TRUE;
    }
    for (box = 0; box < PLAYER_BOXES_COUNT; box++)
    {
        for (slot = 0; slot < IN_BOX_COUNT; slot++)
        {
            if (SpeciesIsOneOf(GetBoxMonDataAt(box, slot, MON_DATA_SPECIES), line, count))
                return TRUE;
        }
    }
    return FALSE;
}

// Blue's rematch has one trainer id, so read the Kanto starter the player owns.
// Ace slots: 0 Bulbasaur, 1 Charmander, 2 Squirtle. The ace is the starter weak to the player's.
static u8 BlueRematchAceSlot(void)
{
    static const u16 sBulbasaurLine[] = {SPECIES_BULBASAUR, SPECIES_IVYSAUR, SPECIES_VENUSAUR};
    static const u16 sCharmanderLine[] = {SPECIES_CHARMANDER, SPECIES_CHARMELEON, SPECIES_CHARIZARD};
    static const u16 sSquirtleLine[] = {SPECIES_SQUIRTLE, SPECIES_WARTORTLE, SPECIES_BLASTOISE};

    if (PlayerOwnsStarterLine(sBulbasaurLine, ARRAY_COUNT(sBulbasaurLine)))
        return 2;
    if (PlayerOwnsStarterLine(sCharmanderLine, ARRAY_COUNT(sCharmanderLine)))
        return 0;
    if (PlayerOwnsStarterLine(sSquirtleLine, ARRAY_COUNT(sSquirtleLine)))
        return 1;
    return 2;
}

// - KKKK12 - Rival's fixed starter ace
// Rival ace slots are the region's three starters in grass, fire, water order.
// The chosen ace is the starter that is weak to the one the player picked in that region.
static u8 RivalStarterAceSlot(u16 trainerId)
{
    switch (trainerId)
    {
    // Hoenn trainer ids name the player's starter.
    case TRAINER_BRENDAN_ROUTE_103_TREECKO:
    case TRAINER_BRENDAN_ROUTE_110_TREECKO:
    case TRAINER_BRENDAN_ROUTE_119_TREECKO:
    case TRAINER_BRENDAN_RUSTBORO_TREECKO:
    case TRAINER_BRENDAN_LILYCOVE_TREECKO:
    case TRAINER_MAY_ROUTE_103_TREECKO:
    case TRAINER_MAY_ROUTE_110_TREECKO:
    case TRAINER_MAY_ROUTE_119_TREECKO:
    case TRAINER_MAY_RUSTBORO_TREECKO:
    case TRAINER_MAY_LILYCOVE_TREECKO:
    case TRAINER_SE_BRENDAN_EVERGRANDE_TREECKO:
    case TRAINER_SE_MAY_EVERGRANDE_TREECKO:
        return 2; // Mudkip
    case TRAINER_BRENDAN_ROUTE_103_TORCHIC:
    case TRAINER_BRENDAN_ROUTE_110_TORCHIC:
    case TRAINER_BRENDAN_ROUTE_119_TORCHIC:
    case TRAINER_BRENDAN_RUSTBORO_TORCHIC:
    case TRAINER_BRENDAN_LILYCOVE_TORCHIC:
    case TRAINER_MAY_ROUTE_103_TORCHIC:
    case TRAINER_MAY_ROUTE_110_TORCHIC:
    case TRAINER_MAY_ROUTE_119_TORCHIC:
    case TRAINER_MAY_RUSTBORO_TORCHIC:
    case TRAINER_MAY_LILYCOVE_TORCHIC:
    case TRAINER_SE_BRENDAN_EVERGRANDE_TORCHIC:
    case TRAINER_SE_MAY_EVERGRANDE_TORCHIC:
        return 0; // Treecko
    case TRAINER_BRENDAN_ROUTE_103_MUDKIP:
    case TRAINER_BRENDAN_ROUTE_110_MUDKIP:
    case TRAINER_BRENDAN_ROUTE_119_MUDKIP:
    case TRAINER_BRENDAN_RUSTBORO_MUDKIP:
    case TRAINER_BRENDAN_LILYCOVE_MUDKIP:
    case TRAINER_MAY_ROUTE_103_MUDKIP:
    case TRAINER_MAY_ROUTE_110_MUDKIP:
    case TRAINER_MAY_ROUTE_119_MUDKIP:
    case TRAINER_MAY_RUSTBORO_MUDKIP:
    case TRAINER_MAY_LILYCOVE_MUDKIP:
    case TRAINER_SE_BRENDAN_EVERGRANDE_MUDKIP:
    case TRAINER_SE_MAY_EVERGRANDE_MUDKIP:
        return 1; // Torchic

    // Kanto trainer ids name the rival's usual counter starter. Use the starter weak to the player instead.
    case TRAINER_RIVAL_OAKS_LAB_BULBASAUR:
    case TRAINER_RIVAL_ROUTE22_EARLY_BULBASAUR:
    case TRAINER_RIVAL_CERULEAN_BULBASAUR:
    case TRAINER_RIVAL_SS_ANNE_BULBASAUR:
    case TRAINER_RIVAL_POKEMON_TOWER_BULBASAUR:
    case TRAINER_RIVAL_SILPH_BULBASAUR:
    case TRAINER_RIVAL_ROUTE22_LATE_BULBASAUR:
        return 1; // Charmander, player has Squirtle
    case TRAINER_RIVAL_OAKS_LAB_CHARMANDER:
    case TRAINER_RIVAL_ROUTE22_EARLY_CHARMANDER:
    case TRAINER_RIVAL_CERULEAN_CHARMANDER:
    case TRAINER_RIVAL_SS_ANNE_CHARMANDER:
    case TRAINER_RIVAL_POKEMON_TOWER_CHARMANDER:
    case TRAINER_RIVAL_SILPH_CHARMANDER:
    case TRAINER_RIVAL_ROUTE22_LATE_CHARMANDER:
        return 2; // Squirtle, player has Bulbasaur
    case TRAINER_RIVAL_OAKS_LAB_SQUIRTLE:
    case TRAINER_RIVAL_ROUTE22_EARLY_SQUIRTLE:
    case TRAINER_RIVAL_CERULEAN_SQUIRTLE:
    case TRAINER_RIVAL_SS_ANNE_SQUIRTLE:
    case TRAINER_RIVAL_POKEMON_TOWER_SQUIRTLE:
    case TRAINER_RIVAL_SILPH_SQUIRTLE:
    case TRAINER_RIVAL_ROUTE22_LATE_SQUIRTLE:
        return 0; // Bulbasaur, player has Charmander
    case TRAINER_SE_BLUE_REMATCH:
        return BlueRematchAceSlot();

    // Oro and Lucas trainer ids name the rival's usual counter starter.
    case TRAINER_SE_ORO_1_MEGANIUM:
    case TRAINER_SE_ORO_2_MEGANIUM:
    case TRAINER_SE_ORO_3_MEGANIUM:
    case TRAINER_SE_ORO_REMATCH_MEGANIUM:
        return 1; // Cyndaquil, player has Totodile
    case TRAINER_SE_ORO_1_TYPHLOSION:
    case TRAINER_SE_ORO_2_TYPHLOSION:
    case TRAINER_SE_ORO_3_TYPHLOSION:
    case TRAINER_SE_ORO_REMATCH_TYPHLOSION:
        return 2; // Totodile, player has Chikorita
    case TRAINER_SE_ORO_1_FERALIGATR:
    case TRAINER_SE_ORO_2_FERALIGATR:
    case TRAINER_SE_ORO_3_FERALIGATR:
    case TRAINER_SE_ORO_REMATCH_FERALIGATR:
        return 0; // Chikorita, player has Cyndaquil

    case TRAINER_SE_LUCAS_1_TORTERRA:
    case TRAINER_SE_LUCAS_2_TORTERRA:
    case TRAINER_SE_LUCAS_3_TORTERRA:
    case TRAINER_SE_LUCAS_REMATCH_TORTERRA:
        return 1; // Chimchar, player has Piplup
    case TRAINER_SE_LUCAS_1_INFERNAPE:
    case TRAINER_SE_LUCAS_2_INFERNAPE:
    case TRAINER_SE_LUCAS_3_INFERNAPE:
    case TRAINER_SE_LUCAS_REMATCH_INFERNAPE:
        return 2; // Piplup, player has Turtwig
    case TRAINER_SE_LUCAS_1_EMPOLEON:
    case TRAINER_SE_LUCAS_2_EMPOLEON:
    case TRAINER_SE_LUCAS_3_EMPOLEON:
    case TRAINER_SE_LUCAS_REMATCH_EMPOLEON:
        return 0; // Turtwig, player has Chimchar

    // Barry trainer ids already select the starter weak to the player's Sinnoh starter.
    case TRAINER_CALVIN_4_SINNOH:
    case TRAINER_BENJAMIN_1_SINNOH:
    case TRAINER_ISAIAH_2_SINNOH:
    case TRAINER_BIANCA_SINNOH:
    case TRAINER_MARIA_2_SINNOH:
        return 0; // Torterra
    case TRAINER_CALVIN_5_SINNOH:
    case TRAINER_BENJAMIN_2_SINNOH:
    case TRAINER_ISAIAH_3_SINNOH:
    case TRAINER_HAYDEN_SINNOH:
    case TRAINER_MARIA_3_SINNOH:
        return 1; // Infernape
    case TRAINER_CALVIN_3_SINNOH:
    case TRAINER_ELLIOT_5_SINNOH:
    case TRAINER_PABLO_1_SINNOH:
    case TRAINER_CELINA_SINNOH:
    case TRAINER_MARIA_1_SINNOH:
        return 2; // Empoleon

    default:
        return 0;
    }
}

// - KKKK8 - IVs
static inline void ApplyBossIVs(struct Pokemon *mon)
{
    u8 diffLevel = gSaveBlock2Ptr->diffLevel;
    u8 ivVal;

    if (diffLevel > 7)
        diffLevel = 7;
    ivVal = 1 + (5 * diffLevel);
    if (ivVal > 31)
        ivVal = 31;
    SetMonData(mon, MON_DATA_HP_IV, &ivVal);
    SetMonData(mon, MON_DATA_ATK_IV, &ivVal);
    SetMonData(mon, MON_DATA_DEF_IV, &ivVal);
    SetMonData(mon, MON_DATA_SPATK_IV, &ivVal);
    SetMonData(mon, MON_DATA_SPDEF_IV, &ivVal);
    SetMonData(mon, MON_DATA_SPEED_IV, &ivVal);
}

// - KKKK7 - EV spread
// 52 + 2*level to top 2 non-HP base stats; 6 to 3rd. Ties: Atk, Def, SpA, SpD, Spe.
static void ApplyBossAutoEVs(struct Pokemon *mon)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u8 level = GetMonData(mon, MON_DATA_LEVEL);
    u16 bases[5];
    u8 order[5] = {0, 1, 2, 3, 4}; // Atk Def SpA SpD Spe
    u16 evs[6] = {0};
    u16 per;
    u8 i, j;
    u8 tmp;

    bases[0] = GetSpeciesBaseAttack(species);
    bases[1] = GetSpeciesBaseDefense(species);
    bases[2] = GetSpeciesBaseSpAttack(species);
    bases[3] = GetSpeciesBaseSpDefense(species);
    bases[4] = GetSpeciesBaseSpeed(species);

    for (i = 0; i < 4; i++)
    {
        for (j = i + 1; j < 5; j++)
        {
            if (bases[order[j]] > bases[order[i]]
             || (bases[order[j]] == bases[order[i]] && order[j] < order[i]))
            {
                tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }

    per = 52 + (2 * level);
    if (per > 252)
        per = 252;
    evs[order[0] + 1] = per;
    evs[order[1] + 1] = per;
    evs[order[2] + 1] = 6;

    SetMonData(mon, MON_DATA_HP_EV, &evs[0]);
    SetMonData(mon, MON_DATA_ATK_EV, &evs[1]);
    SetMonData(mon, MON_DATA_DEF_EV, &evs[2]);
    SetMonData(mon, MON_DATA_SPATK_EV, &evs[3]);
    SetMonData(mon, MON_DATA_SPDEF_EV, &evs[4]);
    SetMonData(mon, MON_DATA_SPEED_EV, &evs[5]);
}

// - KKKK9 - Nature
static u8 NatureBoostingHighestLoweringLowest(enum Species species)
{
    u16 bases[5];
    u8 high = 0;
    u8 low = 0;
    u8 i;
    u8 nature;

    // Map: 0 Atk 1 Def 2 SpA 3 SpD 4 Spe -> STAT_ATK..STAT_SPEED
    bases[0] = GetSpeciesBaseAttack(species);
    bases[1] = GetSpeciesBaseDefense(species);
    bases[2] = GetSpeciesBaseSpAttack(species);
    bases[3] = GetSpeciesBaseSpDefense(species);
    bases[4] = GetSpeciesBaseSpeed(species);

    for (i = 1; i < 5; i++)
    {
        if (bases[i] > bases[high] || (bases[i] == bases[high] && i < high))
            high = i;
        if (bases[i] < bases[low] || (bases[i] == bases[low] && i < low))
            low = i;
    }

    if (high == low)
        return NATURE_HARDY;

    // STAT_ATK=1 .. STAT_SPEED=5
    for (nature = 0; nature < NUM_NATURES; nature++)
    {
        if (gNaturesInfo[nature].statUp == (enum Stat)(high + 1)
         && gNaturesInfo[nature].statDown == (enum Stat)(low + 1))
            return nature;
    }
    return NATURE_HARDY;
}

static u32 RollBossPersonalityForNature(u8 nature)
{
    u32 personality;
    do {
        personality = (Random() << 16) | Random();
    } while ((personality % NUM_NATURES) != nature);
    return personality;
}

// - KKKK10 - Level bands for ace moves
static u8 AceBandForLevel(u8 level)
{
    if (level <= 15)
        return 0;
    if (level <= 24)
        return 1;
    if (level <= 35)
        return 2;
    return 3;
}

// - KKKK6 - Move library: packed bands store raw move ids, so any move fits
STATIC_ASSERT(MOVES_COUNT <= (1 << BOSS_ACE_MOVE_BITS), BossRosterMovesFitPackedBand);
STATIC_ASSERT(ITEMS_COUNT <= (1 << BOSS_ACE_ITEM_BITS), BossRosterItemsFitPackedBand);
STATIC_ASSERT(NUM_SPECIES <= (1 << BOSS_ACE_SPECIES_BITS), BossRosterSpeciesFitPackedBand);
STATIC_ASSERT(sizeof(struct BossAceBandPacked) == BOSS_ACE_BAND_PACKED_SIZE, BossRosterPackedBandSize);

static u16 ReadPackedField(const u8 *bytes, u8 shift, u8 width)
{
    u64 bits = 0;
    u8 i;

    for (i = 0; i < BOSS_ACE_BAND_PACKED_SIZE; i++)
        bits |= (u64)bytes[i] << (8 * i);
    return (bits >> shift) & ((1u << width) - 1);
}

// - KKKK3 / KKKK5 - Unpack one band
static struct BossAceBand GetAceBand(const struct BossAceEntry *ace, u8 level)
{
    const u8 *bytes = ace->bands[AceBandForLevel(level)].bytes;
    struct BossAceBand band;

    band.moves[0] = ReadPackedField(bytes, 0, BOSS_ACE_MOVE_BITS);
    band.moves[1] = ReadPackedField(bytes, 10, BOSS_ACE_MOVE_BITS);
    band.moves[2] = ReadPackedField(bytes, 20, BOSS_ACE_MOVE_BITS);
    band.moves[3] = ReadPackedField(bytes, 30, BOSS_ACE_MOVE_BITS);
    band.heldItem = ReadPackedField(bytes, 40, BOSS_ACE_ITEM_BITS);
    band.abilityNum = ReadPackedField(bytes, 50, BOSS_ACE_ABILITY_BITS);
    band.forcedSpecies = ReadPackedField(bytes, 52, BOSS_ACE_SPECIES_BITS);
    return band;
}

// - KKKK10 - Moves for the level band
// - KKKK9 - Ability
static void ApplyAceBandLoadout(struct Pokemon *mon, const struct BossAceEntry *ace, u8 level)
{
    struct BossAceBand band = GetAceBand(ace, level);
    u8 i;
    u16 item;
    u8 abilityNum = band.abilityNum;

    for (i = 0; i < 4; i++)
        SetMonMoveSlot(mon, band.moves[i], i);

    item = band.heldItem;
    if (item != ITEM_NONE)
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);

    SetMonData(mon, MON_DATA_ABILITY_NUM, &abilityNum);
}

// First mega stone listed for the species, or ITEM_NONE.
static enum Item GetMegaStoneForSpecies(enum Species species)
{
    const struct FormChange *formChanges = GetSpeciesFormChanges(species);
    u32 i;

    if (formChanges == NULL)
        return ITEM_NONE;

    for (i = 0; formChanges[i].method != FORM_CHANGE_TERMINATOR; i++)
    {
        if (formChanges[i].method == FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM)
            return formChanges[i].param1;
    }
    return ITEM_NONE;
}

static bool8 SpeciesCanMegaEvolve(enum Species species)
{
    if (GetMegaStoneForSpecies(species) != ITEM_NONE)
        return TRUE;
    return DoesSpeciesHaveFormChangeMethod(species, FORM_CHANGE_BATTLE_MEGA_EVOLUTION_MOVE);
}

static enum Item GetTypeZCrystal(enum Type type)
{
    static const u16 sTypeZCrystals[NUMBER_OF_MON_TYPES] =
    {
        [TYPE_NORMAL] = ITEM_NORMALIUM_Z,
        [TYPE_FIGHTING] = ITEM_FIGHTINIUM_Z,
        [TYPE_FLYING] = ITEM_FLYINIUM_Z,
        [TYPE_POISON] = ITEM_POISONIUM_Z,
        [TYPE_GROUND] = ITEM_GROUNDIUM_Z,
        [TYPE_ROCK] = ITEM_ROCKIUM_Z,
        [TYPE_BUG] = ITEM_BUGINIUM_Z,
        [TYPE_GHOST] = ITEM_GHOSTIUM_Z,
        [TYPE_STEEL] = ITEM_STEELIUM_Z,
        [TYPE_FIRE] = ITEM_FIRIUM_Z,
        [TYPE_WATER] = ITEM_WATERIUM_Z,
        [TYPE_GRASS] = ITEM_GRASSIUM_Z,
        [TYPE_ELECTRIC] = ITEM_ELECTRIUM_Z,
        [TYPE_PSYCHIC] = ITEM_PSYCHIUM_Z,
        [TYPE_ICE] = ITEM_ICIUM_Z,
        [TYPE_DRAGON] = ITEM_DRAGONIUM_Z,
        [TYPE_DARK] = ITEM_DARKINIUM_Z,
        [TYPE_FAIRY] = ITEM_FAIRIUM_Z,
    };

    if (type <= TYPE_NONE || type >= NUMBER_OF_MON_TYPES)
        return ITEM_NONE;
    return sTypeZCrystals[type];
}

static enum Item GetZCrystalForMon(struct Pokemon *mon)
{
    u8 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = GetMonData(mon, MON_DATA_MOVE1 + i);
        enum Item crystal;
        if (move == MOVE_NONE)
            continue;
        if (GetMovePower(move) == 0)
            continue;
        crystal = GetTypeZCrystal(GetMoveType(move));
        if (crystal != ITEM_NONE)
            return crystal;
    }
    return GetTypeZCrystal(GetSpeciesType(GetMonData(mon, MON_DATA_SPECIES), 0));
}

// - JJJJ14 / KKKK15 - Boss gimmicks
// Give bosses access to whatever gimmicks the player enabled, when a viable mon exists.
static void ApplyBossPartyGimmicks(struct Pokemon *party, u8 partySize)
{
    u8 aceIndex = partySize - 1;
    u8 i;
    u8 usedSlots = 0; // bit per party index already assigned a gimmick item/role

    if (partySize == 0)
        return;

    if (gSaveBlock2Ptr->gimmickMega)
    {
        enum Species aceSpecies = GetMonData(&party[aceIndex], MON_DATA_SPECIES);
        enum Item megaStone = GetMegaStoneForSpecies(aceSpecies);

        if (megaStone != ITEM_NONE)
        {
            SetMonData(&party[aceIndex], MON_DATA_HELD_ITEM, &megaStone);
            usedSlots |= (1u << aceIndex);
        }
        else if (SpeciesCanMegaEvolve(aceSpecies))
        {
            // Wish mega / move mega — no stone override needed.
            usedSlots |= (1u << aceIndex);
        }
    }

    if (gSaveBlock2Ptr->gimmickTera && gBattleStruct != NULL)
    {
        for (i = 0; i < partySize; i++)
        {
            u8 slot = (aceIndex + i) % partySize;
            enum Species species;
            enum Type teraType;
            enum Item held;

            if (usedSlots & (1u << slot))
                continue;
            held = GetMonData(&party[slot], MON_DATA_HELD_ITEM);
            if (held != ITEM_NONE && GetItemHoldEffect(held) == HOLD_EFFECT_MEGA_STONE)
                continue;

            species = GetMonData(&party[slot], MON_DATA_SPECIES);
            teraType = GetSpeciesType(species, 0);
            if (teraType == TYPE_NONE)
                teraType = TYPE_NORMAL;
            SetMonData(&party[slot], MON_DATA_TERA_TYPE, &teraType);
            gBattleStruct->opponentMonCanTera |= (1u << slot);
            usedSlots |= (1u << slot);
            break;
        }
    }

    if (gSaveBlock2Ptr->gimmickDynamax && gBattleStruct != NULL)
    {
        for (i = 0; i < partySize; i++)
        {
            u8 slot = (aceIndex + i) % partySize;
            u32 dynamaxLevel = 10;
            enum Item held;

            if (usedSlots & (1u << slot))
                continue;
            held = GetMonData(&party[slot], MON_DATA_HELD_ITEM);
            if (held != ITEM_NONE && GetItemHoldEffect(held) == HOLD_EFFECT_MEGA_STONE)
                continue;

            SetMonData(&party[slot], MON_DATA_DYNAMAX_LEVEL, &dynamaxLevel);
            gBattleStruct->opponentMonCanDynamax |= (1u << slot);
            usedSlots |= (1u << slot);
            break;
        }
    }

    if (gSaveBlock2Ptr->gimmickZMoves)
    {
        for (i = 0; i < partySize; i++)
        {
            u8 slot = (aceIndex + i) % partySize;
            enum Item crystal;
            enum Item held;

            if (usedSlots & (1u << slot))
                continue;
            held = GetMonData(&party[slot], MON_DATA_HELD_ITEM);
            if (held != ITEM_NONE && GetItemHoldEffect(held) == HOLD_EFFECT_MEGA_STONE)
                continue;

            crystal = GetZCrystalForMon(&party[slot]);
            if (crystal == ITEM_NONE)
                continue;
            SetMonData(&party[slot], MON_DATA_HELD_ITEM, &crystal);
            usedSlots |= (1u << slot);
            break;
        }
    }
}

// - KKKK22 / HHHH8 - Forced species or boss evolution
// SPECIES_NONE = keep family and run normal (d)evolve. Anything else replaces the mon.
static void ApplyBossStageOrEvolution(struct Pokemon *mon, const struct BossAceEntry *ace, bool8 isAce, u8 level)
{
    if (isAce && ace != NULL)
    {
        struct BossAceBand band = GetAceBand(ace, level);
        enum Species forced = band.forcedSpecies;
        u16 maxHP;

        if (forced != SPECIES_NONE)
        {
            if (forced != GetMonData(mon, MON_DATA_SPECIES))
            {
                SetMonData(mon, MON_DATA_SPECIES, &forced);
                SetMonData(mon, MON_DATA_NICKNAME, gSpeciesInfo[forced].speciesName);
                CalculateMonStats(mon);
                maxHP = GetMonData(mon, MON_DATA_MAX_HP);
                SetMonData(mon, MON_DATA_HP, &maxHP);
            }
            return;
        }
    }
    ApplyDynamicEvolution(mon, EVO_ZERO_LEVEL_BOSS);
}

// - KKKK12 / XXXX5 - Aces allowed by the generation cap
static u8 CollectLegalAceIndices(const struct BossRosterPool *pool, u8 *out)
{
    u8 count = 0;
    u8 i;

    for (i = 0; i < pool->aceCount && i < BOSS_ACE_COUNT; i++)
    {
        if (pool->aces[i].family == SPECIES_NONE)
            continue;
        if (!IsSpeciesAllowedByGenCap(pool->aces[i].family))
            continue;
        out[count++] = i;
    }
    return count;
}

static bool8 FamilyListHasEntries(const enum Species *list)
{
    return list != NULL && list[0] != SPECIES_NONE;
}

// - KKKK12 / XXXX5 - Pick a filler family
static enum Species PickListedFamily(const enum Species *list, u8 mode,
                                     const enum Species *used, u8 usedCount)
{
    enum Species choices[BOSS_FILLER_POOL_MAX];
    u8 count = 0;
    u8 i;
    u8 j;

    if (list == NULL)
        return SPECIES_NONE;

    for (i = 0; list[i] != SPECIES_NONE && count < BOSS_FILLER_POOL_MAX; i++)
    {
        bool8 taken = FALSE;

        if (!IsSpeciesAllowedByGenCap(list[i]))
            continue;
        for (j = 0; j < usedCount; j++)
        {
            if (used[j] == list[i])
            {
                taken = TRUE;
                break;
            }
        }
        if (!taken)
            choices[count++] = list[i];
    }

    if (count == 0)
        return SPECIES_NONE;
    return choices[GetBossRoll(mode, count)];
}

static bool8 AceFamilyIsLegal(const struct BossRosterPool *pool, u8 aceIndex)
{
    if (aceIndex >= pool->aceCount || aceIndex >= BOSS_ACE_COUNT)
        return FALSE;
    if (pool->aces[aceIndex].family == SPECIES_NONE)
        return FALSE;
    return IsSpeciesAllowedByGenCap(pool->aces[aceIndex].family);
}

static void WriteFillerSlot(enum Species pick, u8 level, u8 slot,
                            enum Species *outSpecies, u8 *outLevels,
                            const struct BossAceEntry **outAceRefs, bool8 *outIsAce)
{
    outSpecies[slot] = pick;
    outLevels[slot] = level;
    outAceRefs[slot] = NULL;
    outIsAce[slot] = FALSE;
}

static void WriteAceSlot(const struct BossRosterPool *pool, u8 aceIndex, u8 slot, u8 aceLevel,
                         enum Species *outSpecies, u8 *outLevels,
                         const struct BossAceEntry **outAceRefs, bool8 *outIsAce)
{
    outSpecies[slot] = pool->aces[aceIndex].family;
    outLevels[slot] = aceLevel;
    outAceRefs[slot] = &pool->aces[aceIndex];
    outIsAce[slot] = TRUE;
}

// - KKKK12 - Draft the working pool
static bool8 DraftBossWorkingPool(u8 leaderId, u16 trainerId,
                                  enum Species *outSpecies, u8 *outLevels,
                                  const struct BossAceEntry **outAceRefs, bool8 *outIsAce)
{
    struct BossRosterInfo info;
    const struct BossRosterPool *pool;
    u8 mode = gSaveBlock2Ptr->diffBossRosters;
    enum Species used[BOSS_WORKING_SIZE];
    u8 usedCount = 0;
    u8 aceIndices[BOSS_ACE_COUNT];
    u8 aceCount;
    u8 acePick;
    u8 pairStarts[4];
    u8 pairCount = 0;
    u8 i;

    sDraftKind = BOSS_DRAFT_NORMAL;
    sDraftCount = 0;

    if (mode == 0)
        return FALSE;
    if (!GetBossRosterInfo(leaderId, &info) || info.pool == NULL)
        return FALSE;

    pool = info.pool;
    aceCount = CollectLegalAceIndices(pool, aceIndices);
    if (aceCount == 0)
        return FALSE;
    if (!FamilyListHasEntries(pool->viableFamilies))
        return FALSE;

    // - KKKK11 - Seed the draft
    if (mode == 1)
    {
        u32 tId = (gSaveBlock2Ptr->playerTrainerId[0])
                | (gSaveBlock2Ptr->playerTrainerId[1] << 8)
                | (gSaveBlock2Ptr->playerTrainerId[2] << 16)
                | (gSaveBlock2Ptr->playerTrainerId[3] << 24);
        InitBossSeed(tId, leaderId, gSaveBlock3Ptr->bossResetCount);
    }

    for (i = 0; i < BOSS_FILLER_COUNT; i++)
    {
        enum Species pick = PickListedFamily(pool->viableFamilies, mode, used, usedCount);

        if (pick == SPECIES_NONE)
            return FALSE;
        WriteFillerSlot(pick, 1, i, outSpecies, outLevels, outAceRefs, outIsAce);
        used[usedCount++] = pick;
    }

    // - KKKK29 / KKKK12 - Tate and Liza ace pairs
    if (leaderId == BOSS_ROSTER_TATE_AND_LIZA)
    {
        // Aces 1 and 2 stay together, and aces 3 and 4 stay together.
        for (i = 0; i < 2; i++)
        {
            u8 first = i * 2;
            if (AceFamilyIsLegal(pool, first) && AceFamilyIsLegal(pool, first + 1))
                pairStarts[pairCount++] = first;
        }

        if (pairCount != 0)
        {
            u8 pair = pairStarts[GetBossRoll(mode, pairCount)];
            WriteAceSlot(pool, pair, BOSS_ACE_SLOT_A, 1, outSpecies, outLevels, outAceRefs, outIsAce);
            WriteAceSlot(pool, pair + 1, BOSS_ACE_SLOT_B, 1, outSpecies, outLevels, outAceRefs, outIsAce);
            sDraftKind = BOSS_DRAFT_ACE_PAIR;
            sDraftCount = BOSS_WORKING_SIZE;
            return TRUE;
        }
    }

    // - KKKK12 - Rival's fixed starter ace
    if (info.lockStarterAce)
    {
        // Rival: slots 0-2 are the three starters. The ace is the one weak to the player's starter.
        acePick = RivalStarterAceSlot(trainerId);
        if (acePick >= BOSS_RIVAL_ACE_COUNT || !AceFamilyIsLegal(pool, acePick))
            acePick = aceIndices[0];
        WriteAceSlot(pool, acePick, BOSS_ACE_SLOT_A, 1, outSpecies, outLevels, outAceRefs, outIsAce);
        sDraftKind = BOSS_DRAFT_SINGLE_ACE;
        sDraftCount = BOSS_ACE_SLOT_A + 1;
        return TRUE;
    }

    // - KKKK37 / KKKK12 - Wally's fixed ace
    if (leaderId == BOSS_ROSTER_WALLY)
    {
        if (!AceFamilyIsLegal(pool, 0))
            return FALSE;
        WriteAceSlot(pool, 0, BOSS_ACE_SLOT_A, 1, outSpecies, outLevels, outAceRefs, outIsAce);
        sDraftKind = BOSS_DRAFT_SINGLE_ACE;
        sDraftCount = BOSS_ACE_SLOT_A + 1;
        return TRUE;
    }

    if (aceCount < 2)
    {
        ShuffleIndices(aceIndices, aceCount, mode);
        WriteAceSlot(pool, aceIndices[0], BOSS_ACE_SLOT_A, 1, outSpecies, outLevels, outAceRefs, outIsAce);
        sDraftKind = BOSS_DRAFT_SINGLE_ACE;
        sDraftCount = BOSS_ACE_SLOT_A + 1;
        return TRUE;
    }

    ShuffleIndices(aceIndices, aceCount, mode);
    WriteAceSlot(pool, aceIndices[0], BOSS_ACE_SLOT_A, 1, outSpecies, outLevels, outAceRefs, outIsAce);
    WriteAceSlot(pool, aceIndices[1], BOSS_ACE_SLOT_B, 1, outSpecies, outLevels, outAceRefs, outIsAce);
    sDraftKind = BOSS_DRAFT_NORMAL;
    sDraftCount = BOSS_WORKING_SIZE;
    return TRUE;
}

// - KKKK13 / KKKK4 - Roster id to pool and draft kind
static bool8 GetBossRosterInfo(u8 leaderId, struct BossRosterInfo *info)
{
    struct BossRosterInfo leader = {NULL, BOSS_CATEGORY_LEADER, FALSE};
    struct BossRosterInfo rival = {NULL, BOSS_CATEGORY_RIVAL, FALSE};
    struct BossRosterInfo rivalStarter = {NULL, BOSS_CATEGORY_RIVAL, TRUE};

    switch (leaderId)
    {
    case BOSS_ROSTER_ROXANNE: leader.pool = &gRoxanneBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_BRAWLY: leader.pool = &gBrawlyBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_WATTSON: leader.pool = &gWattsonBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_FLANNERY: leader.pool = &gFlanneryBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_NORMAN: leader.pool = &gNormanBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_WINONA: leader.pool = &gWinonaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_TATE_AND_LIZA: leader.pool = &gTateAndLizaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_JUAN: leader.pool = &gJuanBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_SIDNEY: leader.pool = &gSidneyBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_PHOEBE: leader.pool = &gPhoebeBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_GLACIA: leader.pool = &gGlaciaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_DRAKE: leader.pool = &gDrakeBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_WALLACE: leader.pool = &gWallaceBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_RIVAL: rivalStarter.pool = &gRivalBossPool; *info = rivalStarter; return TRUE;
    case BOSS_ROSTER_WALLY: rival.pool = &gWallyBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_ARCHIE: rival.pool = &gArchieBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_MAXIE: rival.pool = &gMaxieBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_MATT: rival.pool = &gMattBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_SHELLY: rival.pool = &gShellyBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_TABITHA: rival.pool = &gTabithaBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_STEVEN: rival.pool = &gStevenBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_BROCK: leader.pool = &gBrockBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_MISTY: leader.pool = &gMistyBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_LT_SURGE: leader.pool = &gLtSurgeBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_ERIKA: leader.pool = &gErikaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_KOGA: leader.pool = &gKogaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_SABRINA: leader.pool = &gSabrinaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_BLAINE: leader.pool = &gBlaineBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_GIOVANNI: rival.pool = &gGiovanniBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_LORELEI: leader.pool = &gLoreleiBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_BRUNO_KANTO: leader.pool = &gBrunoKantoBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_AGATHA: leader.pool = &gAgathaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_LANCE_KANTO: leader.pool = &gLanceKantoBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_RIVAL_KANTO: rivalStarter.pool = &gRivalKantoBossPool; *info = rivalStarter; return TRUE;
    // - KKKK57 - Champion (Kanto) shares the Blue roster
    case BOSS_ROSTER_CHAMPION_KANTO: rivalStarter.pool = &gRivalKantoBossPool; *info = rivalStarter; return TRUE;
    case BOSS_ROSTER_FALKNER: leader.pool = &gFalknerBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_BUGSY: leader.pool = &gBugsyBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_WHITNEY: leader.pool = &gWhitneyBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_MORTY: leader.pool = &gMortyBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_CHUCK: leader.pool = &gChuckBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_JASMINE: leader.pool = &gJasmineBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_PRYCE: leader.pool = &gPryceBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_CLAIR: leader.pool = &gClairBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_ROARK: leader.pool = &gRoarkBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_GARDENIA: leader.pool = &gGardeniaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_MAYLENE: leader.pool = &gMayleneBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_WAKE: leader.pool = &gWakeBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_FANTINA: leader.pool = &gFantinaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_BYRON: leader.pool = &gByronBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_CANDICE: leader.pool = &gCandiceBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_VOLKNER: leader.pool = &gVolknerBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_AARON: leader.pool = &gAaronBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_BERTHA: leader.pool = &gBerthaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_FLINT: leader.pool = &gFlintBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_LUCIAN: leader.pool = &gLucianBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_CYNTHIA: leader.pool = &gCynthiaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_ORO: rivalStarter.pool = &gOroBossPool; *info = rivalStarter; return TRUE;
    case BOSS_ROSTER_LUCAS: rivalStarter.pool = &gLucasBossPool; *info = rivalStarter; return TRUE;
    case BOSS_ROSTER_RED: rival.pool = &gRedBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_WILL: leader.pool = &gWillBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_KOGA_JOHTO: leader.pool = &gKogaJohtoBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_BRUNO_JOHTO: leader.pool = &gBrunoJohtoBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_KAREN: leader.pool = &gKarenBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_LANCE_JOHTO: leader.pool = &gLanceJohtoBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_SILVER: rivalStarter.pool = &gSilverBossPool; *info = rivalStarter; return TRUE;
    case BOSS_ROSTER_ARCHER: rival.pool = &gArcherBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_ARIANA: rival.pool = &gArianaBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_PROTON: rival.pool = &gProtonBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_PETREL: rival.pool = &gPetrelBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_COURTNEY: rival.pool = &gCourtneyBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_CYRUS: rival.pool = &gCyrusBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_MARS: rival.pool = &gMarsBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_JUPITER: rival.pool = &gJupiterBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_SATURN: rival.pool = &gSaturnBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_BARRY: rivalStarter.pool = &gBarryBossPool; *info = rivalStarter; return TRUE;
    default: return FALSE;
    }
}


static inline u8 GetRandomAvailableMon(u8 availableMask, u8 mode) {
    u8 count = 0;
    u8 availableIndices[8];
    
    // Check which bits are still 1 (meaning the mon is available)
    for (u8 i = 0; i < 8; i++) {
        if ((availableMask >> i) & 1) {
            availableIndices[count] = i;
            count++;
        }
    }
    
    // Roll against the remaining available options using our custom RNG hook
    u16 roll = GetBossRoll(mode, count);
    return availableIndices[roll];
}

// External hook to Emerald's type effectiveness calculator
// (Check your expansion's exact function name, often found in battle_ai_switch_items.c or battle_util.c)
extern u8 TypeCalc(u16 move, u8 attackerSpecies, u8 defenderSpecies);

// - KKKK14 - Counterpick ---
static inline u8 GetBestBossMonCounter(struct Pokemon *playerMon, struct Pokemon *tempBossPool, u8 availableMask, u8 mode) {
    u8 bestIdx = 0xFF;
    uq4_12_t bestScore = UQ_4_12(0.0);
    u8 fallbackIdx = 0xFF;
    
    u16 playerSpecies = GetMonData(playerMon, MON_DATA_SPECIES);
    if (playerSpecies == SPECIES_NONE || GetMonData(playerMon, MON_DATA_IS_EGG)) {
        return GetRandomAvailableMon(availableMask, mode);
    }

    u8 playerType1 = GetSpeciesType(playerSpecies, 0);
    u8 playerType2 = GetSpeciesType(playerSpecies, 1);

    for (u8 i = 0; i < 8; i++) {
        if (!((availableMask >> i) & 1)) continue;

        if (fallbackIdx == 0xFF) fallbackIdx = i;

        uq4_12_t currentScore = UQ_4_12(0.0);

        // Check the Boss Mon's 4 moves against the player's types
        for (u8 m = 0; m < 4; m++) {
            u16 move = GetMonData(&tempBossPool[i], MON_DATA_MOVE1 + m);
            if (move != MOVE_NONE) {
                u8 moveType = gMovesInfo[move].type;

                // Multiply effectiveness across both defender types
                uq4_12_t mult1 = gTypeEffectivenessTable[moveType][playerType1];
                uq4_12_t mult2 = (playerType1 != playerType2) ? gTypeEffectivenessTable[moveType][playerType2] : UQ_4_12(1.0);
                
                uq4_12_t effectiveness = (mult1 * mult2) / UQ_4_12(1.0);

                if (effectiveness > currentScore) {
                    currentScore = effectiveness;
                }
            }
        }

        if (currentScore > bestScore) {
            bestScore = currentScore;
            bestIdx = i;
        }
    }

    if (bestIdx != 0xFF) {
        return bestIdx;
    }
    
    return fallbackIdx;
}


static bool8 IsRoute103Rival(u16 trainerId)
{
    switch (trainerId)
    {
    case TRAINER_BRENDAN_ROUTE_103_TREECKO:
    case TRAINER_BRENDAN_ROUTE_103_TORCHIC:
    case TRAINER_BRENDAN_ROUTE_103_MUDKIP:
    case TRAINER_MAY_ROUTE_103_TREECKO:
    case TRAINER_MAY_ROUTE_103_TORCHIC:
    case TRAINER_MAY_ROUTE_103_MUDKIP:
    case TRAINER_RIVAL_OAKS_LAB_SQUIRTLE:
    case TRAINER_RIVAL_OAKS_LAB_BULBASAUR:
    case TRAINER_RIVAL_OAKS_LAB_CHARMANDER:
        return TRUE;
    default:
        return FALSE;
    }
}

// - KKKK36 / KKKK21 - Route 103 rival level cap
static void CapRoute103RivalLevels(struct Pokemon *pool, u8 poolSize)
{
    u8 playerAvg;
    u8 cap;
    u8 diffLevel = gSaveBlock2Ptr->diffLevel;
    u8 i;

    playerAvg = GetPlayerEffectiveAverage();
    if (diffLevel >= 4) // Experienced through Impossible
        cap = playerAvg;
    else // Casual through Average
        cap = (playerAvg > 1) ? playerAvg - 1 : 1;

    for (i = 0; i < poolSize; i++)
    {
        u8 level;
        u16 species;
        u32 newExp;
        u16 maxHP;

        if (GetMonData(&pool[i], MON_DATA_SPECIES) == SPECIES_NONE
         || GetMonData(&pool[i], MON_DATA_IS_EGG))
            continue;

        level = GetMonData(&pool[i], MON_DATA_LEVEL);
        if (level <= cap)
            continue;

        SetMonData(&pool[i], MON_DATA_LEVEL, &cap);
        species = GetMonData(&pool[i], MON_DATA_SPECIES);
        newExp = gExperienceTables[gSpeciesInfo[species].growthRate][cap];
        SetMonData(&pool[i], MON_DATA_EXP, &newExp);
        CalculateMonStats(&pool[i]);
        maxHP = GetMonData(&pool[i], MON_DATA_MAX_HP);
        SetMonData(&pool[i], MON_DATA_HP, &maxHP);
    }
}


// - KKKK15 - Build the party
bool8 BuildDynamicBossParty(u8 leaderId, u8 bossType, u16 trainerId, struct Pokemon *enemyParty)
{
    struct BossRosterInfo info;
    enum Species species[BOSS_WORKING_SIZE];
    u8 levels[BOSS_WORKING_SIZE];
    const struct BossAceEntry *aceRefs[BOSS_WORKING_SIZE];
    bool8 isAce[BOSS_WORKING_SIZE];
    struct Pokemon tempBossPool[BOSS_WORKING_SIZE];
    u8 mode = gSaveBlock2Ptr->diffBossRosters;
    u8 partySize;
    u8 i;
    u16 diffAI = gSaveBlock2Ptr->diffAI;
    // - KKKK14 - Counterpick chance from Trainer AI
    u16 threshold = 250 + (75 * diffAI);
    u8 fillerMask = 0x3F;
    u8 reserved;
    u8 fillerSlots;

    if (!GetBossRosterInfo(leaderId, &info))
        return FALSE;
    if (!DraftBossWorkingPool(leaderId, trainerId, species, levels, aceRefs, isAce))
        return FALSE;

    for (i = 0; i < sDraftCount; i++)
    {
        u8 nature = NatureBoostingHighestLoweringLowest(species[i]);
        u32 personality = RollBossPersonalityForNature(nature);

        CreateMon(&tempBossPool[i], species[i], levels[i], personality, OTID_STRUCT_PLAYER_ID);
        ApplyBossAutoEVs(&tempBossPool[i]);
        ApplyBossIVs(&tempBossPool[i]);
        sWorkingAces[i] = aceRefs[i];
        sWorkingIsAce[i] = isAce[i];
    }

    ApplyDynamicBossScaling(tempBossPool, sDraftCount, trainerId, leaderId);
    if (IsRoute103Rival(trainerId))
        CapRoute103RivalLevels(tempBossPool, sDraftCount);

    for (i = 0; i < sDraftCount; i++)
    {
        u8 scaledLevel = GetMonData(&tempBossPool[i], MON_DATA_LEVEL);

        ApplyBossStageOrEvolution(&tempBossPool[i], aceRefs[i], isAce[i], scaledLevel);
        if (isAce[i] && aceRefs[i] != NULL)
            ApplyAceBandLoadout(&tempBossPool[i], aceRefs[i], scaledLevel);
        else
            GiveMonInitialMoveset(&tempBossPool[i]);
        CalculateMonStats(&tempBossPool[i]);
    }

    // - KKKK15 / KKKK16 - Boss party size follows the chosen player party
    partySize = CalculatePlayerPartyCount();
    if (gSpecialVar_0x8005 >= 1 && gSpecialVar_0x8005 < partySize)
        partySize = gSpecialVar_0x8005;
    if (bossType == BOSS_TYPE_CHAMPION)
        partySize = 6;
    if (partySize < 1)
        partySize = 1;
    if (partySize > PARTY_SIZE)
        partySize = PARTY_SIZE;

    reserved = (sDraftKind == BOSS_DRAFT_ACE_PAIR && partySize >= 2) ? 2 : 1;
    if (reserved > partySize)
        reserved = partySize;
    fillerSlots = partySize - reserved;

    // - KKKK14 - Counterpick or random filler
    for (i = 0; i < fillerSlots; i++)
    {
        u8 selectedIdx;
        u16 aiRoll = GetBossRoll(mode, 1024);
        struct Pokemon *playerMon = &gParties[B_TRAINER_PLAYER][i];

        if (fillerMask == 0)
            break;
        if (aiRoll > threshold)
            selectedIdx = GetRandomAvailableMon(fillerMask, mode);
        else
            selectedIdx = GetBestBossMonCounter(playerMon, tempBossPool, fillerMask, mode);

        enemyParty[i] = tempBossPool[selectedIdx];
        fillerMask &= ~(1u << selectedIdx);
    }

    if (sDraftKind == BOSS_DRAFT_ACE_PAIR && reserved == 2)
    {
        enemyParty[partySize - 2] = tempBossPool[BOSS_ACE_SLOT_A];
        enemyParty[partySize - 1] = tempBossPool[BOSS_ACE_SLOT_B];
    }
    else if (sDraftKind == BOSS_DRAFT_NORMAL)
    {
        u8 aceMask = (1u << BOSS_ACE_SLOT_A) | (1u << BOSS_ACE_SLOT_B);
        struct Pokemon *playerMon = &gParties[B_TRAINER_PLAYER][partySize - 1];
        u8 selectedIdx = GetBestBossMonCounter(playerMon, tempBossPool, aceMask, mode);

        enemyParty[partySize - 1] = tempBossPool[selectedIdx];
    }
    else
    {
        enemyParty[partySize - 1] = tempBossPool[BOSS_ACE_SLOT_A];
    }

    for (i = partySize; i < PARTY_SIZE; i++)
        ZeroMonData(&enemyParty[i]);

    ApplyBossPartyGimmicks(enemyParty, partySize);
    return TRUE;
}

static EWRAM_DATA u8 sBossRosterBattleFormat = 0; // 0 unset, 1 single, 2 double

static u8 CountAbleBossRosterMons(void)
{
    u8 i;
    u8 count = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            continue;
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HP) == 0)
            continue;
        count++;
    }
    return count;
}

static void MoveAbleBossRosterMonsToFront(void)
{
    struct Pokemon ordered[PARTY_SIZE];
    u8 used[PARTY_SIZE] = {0};
    u8 count = 0;
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        ZeroMonData(&ordered[i]);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            continue;
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HP) == 0)
            continue;
        CopyMon(&ordered[count], &gParties[B_TRAINER_PLAYER][i], sizeof(struct Pokemon));
        used[i] = TRUE;
        count++;
    }

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (used[i])
            continue;
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        CopyMon(&ordered[count], &gParties[B_TRAINER_PLAYER][i], sizeof(struct Pokemon));
        count++;
    }

    for (i = 0; i < PARTY_SIZE; i++)
        CopyMon(&gParties[B_TRAINER_PLAYER][i], &ordered[i], sizeof(struct Pokemon));

    CalculatePlayerPartyCount();
}

// - KKKK18 - Single or double choice
bool8 BossRosterBattleAsksFormat(u16 trainerId)
{
    u8 leaderId;
    struct BossRosterInfo info;

    if (gSaveBlock2Ptr->diffBossRosters == 0)
        return FALSE;

    leaderId = GetLeaderIdFromTrainerId(trainerId);
    if (leaderId == 0xFF || !GetBossRosterInfo(leaderId, &info))
        return FALSE;

    // Viridian Gym is a gym battle even though Giovanni's other fights are team-leader battles.
    if (trainerId == TRAINER_LEADER_GIOVANNI)
        return TRUE;
    return info.category == BOSS_CATEGORY_LEADER;
}

u8 BossRosterChosenBattleFormat(void)
{
    return sBossRosterBattleFormat;
}

void BossRoster_ShouldAskFormat(void)
{
    gSpecialVar_Result = BossRosterBattleAsksFormat(TRAINER_BATTLE_PARAM.opponentA);
}

// - KKKK18 / KKKK16 - 3v3 single or 4v4 double
void BossRoster_PrepareFormatChoice(void)
{
    u8 able = CountAbleBossRosterMons();
    u8 required = (gSpecialVar_0x8009 == 1) ? 4 : 3;

    if (gSpecialVar_0x8009 == 1 && able < 2)
    {
        gSpecialVar_Result = 0;
        return;
    }
    if (able == 0)
    {
        gSpecialVar_Result = 0;
        return;
    }
    if (able < required)
        required = able;

    gSpecialVar_0x8005 = required;
    if (able > required)
    {
        gSpecialVar_Result = 1;
        return;
    }

    MoveAbleBossRosterMonsToFront();
    gSpecialVar_Result = 2;
}

// - KKKK18 - Store the chosen format
void BossRoster_ApplyChosenFormat(void)
{
    sBossRosterBattleFormat = (gSpecialVar_0x8009 == 1) ? 2 : 1;
}

void BossRoster_ClearBattleFormat(void)
{
    sBossRosterBattleFormat = 0;
    gSpecialVar_0x8005 = 0;
}

static EWRAM_DATA struct Pokemon sBossRosterFullParty[PARTY_SIZE] = {0};
static EWRAM_DATA u8 sBossRosterFullPartyCount = 0;
static EWRAM_DATA bool8 sBossRosterTrimArmed = FALSE;
static EWRAM_DATA bool8 sBossRosterPartyTrimmed = FALSE;

// - KKKK16 - Arm the party trim
void Special_ArmBossRosterBattle(void)
{
    sBossRosterTrimArmed = TRUE;
}

// - KKKK16 - Trim the player's party to the chosen size
// Called when the battle is actually starting. The chosen Pokémon stay in
// front. Everyone else is stored and removed so they cannot be sent out.
void TryTrimPlayerPartyForBossRoster(void)
{
    u8 keep;
    u8 i;

    if (!sBossRosterTrimArmed)
        return;

    sBossRosterTrimArmed = FALSE;
    keep = gSpecialVar_0x8005;
    if (keep == 0 || keep >= PARTY_SIZE)
        return;

    CalculatePlayerPartyCount();
    if (gPartiesCount[B_TRAINER_PLAYER] <= keep)
        return;

    for (i = 0; i < PARTY_SIZE; i++)
        CopyMon(&sBossRosterFullParty[i], &gParties[B_TRAINER_PLAYER][i], sizeof(struct Pokemon));

    sBossRosterFullPartyCount = gPartiesCount[B_TRAINER_PLAYER];

    for (i = keep; i < PARTY_SIZE; i++)
        ZeroMonData(&gParties[B_TRAINER_PLAYER][i]);

    CalculatePlayerPartyCount();
    sBossRosterPartyTrimmed = TRUE;
}

// - KKKK20 - A loss with a trimmed party still counts as a loss
// True while the chosen battle team is the only party in play. The bench
// is restored at the end, so this has to be read before that restore.
bool8 BossRosterBattleLimitedTheParty(void)
{
    return sBossRosterPartyTrimmed;
}

// - KKKK16 - Restore the trimmed party
// Puts the benched Pokémon back. The ones that fought keep their battle
// results: HP, status, experience, and any evolution.
void RestorePartyAfterBossRosterBattle(void)
{
    u8 fought;
    u8 i;

    sBossRosterTrimArmed = FALSE;
    if (!sBossRosterPartyTrimmed)
        return;

    fought = gPartiesCount[B_TRAINER_PLAYER];
    if (fought > PARTY_SIZE)
        fought = PARTY_SIZE;

    for (i = 0; i < fought; i++)
        CopyMon(&sBossRosterFullParty[i], &gParties[B_TRAINER_PLAYER][i], sizeof(struct Pokemon));

    for (i = 0; i < PARTY_SIZE; i++)
        CopyMon(&gParties[B_TRAINER_PLAYER][i], &sBossRosterFullParty[i], sizeof(struct Pokemon));

    gPartiesCount[B_TRAINER_PLAYER] = sBossRosterFullPartyCount;
    CalculatePlayerPartyCount();
    sBossRosterPartyTrimmed = FALSE;
}


// - KKKK2 - Static rosters from src/data/boss_rosters.h
#include "boss_rosters_build.h"
