#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "pokemon.h"
#include "pokedex.h"
#include "constants/pokedex.h"
#include "constants/vars.h"
#include "random.h"
#include "sinnoh_specials.h"
#include "constants/trainers.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "string_util.h"
#include "battle.h"
#include "constants/event_objects.h"
#include "script_pokemon_util.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
#include "pokemon_icon.h"
#include "pokemon_storage_system.h"

// Proyecto Sinnoh: specials propios para eventos de Platino.

static const u16 sRotomForms[] = {
    SPECIES_ROTOM, SPECIES_ROTOM_HEAT, SPECIES_ROTOM_WASH, SPECIES_ROTOM_FROST, SPECIES_ROTOM_FAN, SPECIES_ROTOM_MOW,
};
static const u16 sRotomMoves[] = {
    MOVE_THUNDER_SHOCK, MOVE_OVERHEAT, MOVE_HYDRO_PUMP, MOVE_BLIZZARD, MOVE_AIR_SLASH, MOVE_LEAF_STORM,
};

static s32 FindRotomForm(u16 species)
{
    for (u32 i = 0; i < ARRAY_COUNT(sRotomForms); i++)
        if (sRotomForms[i] == species)
            return i;
    return -1;
}

// VAR_RESULT: TRUE si hay un Rotom (de cualquier forma) en el equipo.
void SinnohPartyHasRotom(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (!GetMonData(mon, MON_DATA_IS_EGG) && FindRotomForm(GetMonData(mon, MON_DATA_SPECIES)) >= 0)
            gSpecialVar_Result = TRUE;
    }
}

// VAR_0x8004 = forma (0 normal, 1 calor, 2 lavado, 3 frío, 4 ventilador, 5 corte).
// Cambia el primer Rotom del equipo; VAR_RESULT = 0 sin Rotom, 1 cambiado, 2 ya tenía esa forma.
void SinnohRotomAppliance(void)
{
    u32 target = gSpecialVar_0x8004;
    gSpecialVar_Result = 0;
    if (target >= ARRAY_COUNT(sRotomForms))
        return;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        s32 form;
        if (GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        form = FindRotomForm(GetMonData(mon, MON_DATA_SPECIES));
        if (form < 0)
            continue;
        if ((u32)form == target)
        {
            gSpecialVar_Result = 2;
            return;
        }
        u16 species = sRotomForms[target];
        SetMonData(mon, MON_DATA_SPECIES, &species);
        CalculateMonStats(mon);
        // cambia el movimiento propio de la forma anterior por el de la nueva
        u16 oldMove = sRotomMoves[form], newMove = sRotomMoves[target];
        u32 slot, empty = MAX_MON_MOVES;
        for (slot = 0; slot < MAX_MON_MOVES; slot++)
        {
            u16 move = GetMonData(mon, MON_DATA_MOVE1 + slot);
            if (move == oldMove && form != 0)
                break;
            if (move == MOVE_NONE && empty == MAX_MON_MOVES)
                empty = slot;
        }
        if (target == 0)
        {
            if (slot < MAX_MON_MOVES)
                SetMonMoveSlot(mon, newMove, slot);
        }
        else if (slot < MAX_MON_MOVES)
            SetMonMoveSlot(mon, newMove, slot);
        else if (empty < MAX_MON_MOVES)
            SetMonMoveSlot(mon, newMove, empty);
        else
            SetMonMoveSlot(mon, newMove, 0);
        gSpecialVar_0x8005 = i;
        gSpecialVar_Result = 1;
        return;
    }
}

// VAR_0x8004: 0 = solo fósiles de Sinnoh; 1 = todos. Devuelve el objeto en VAR_RESULT.
void SinnohRandomFossil(void)
{
    static const u16 sSinnoh[] = { ITEM_SKULL_FOSSIL, ITEM_ARMOR_FOSSIL };
    static const u16 sAll[] = { ITEM_SKULL_FOSSIL, ITEM_ARMOR_FOSSIL, ITEM_HELIX_FOSSIL, ITEM_DOME_FOSSIL, ITEM_OLD_AMBER, ITEM_ROOT_FOSSIL, ITEM_CLAW_FOSSIL };
    if (gSpecialVar_0x8004)
        gSpecialVar_Result = sAll[Random() % ARRAY_COUNT(sAll)];
    else
        gSpecialVar_Result = sSinnoh[Random() % ARRAY_COUNT(sSinnoh)];
}

// ---------------------------------------------------------------- Plaza Amistad
// VAR_RESULT = TRUE si el primer Pokémon del equipo (no huevo) puede entrar en la Plaza Amistad.
static const u16 sAmitySpecies[] = {
    SPECIES_PIKACHU, SPECIES_CLEFAIRY, SPECIES_PSYDUCK, SPECIES_TOGEPI, SPECIES_SHROOMISH, SPECIES_SKITTY,
    SPECIES_TORCHIC, SPECIES_PACHIRISU, SPECIES_DRIFLOON, SPECIES_BUNEARY, SPECIES_HAPPINY, SPECIES_JIGGLYPUFF,
    SPECIES_TURTWIG, SPECIES_GROTLE, SPECIES_TORTERRA, SPECIES_CHIMCHAR, SPECIES_MONFERNO, SPECIES_INFERNAPE,
    SPECIES_PIPLUP, SPECIES_PRINPLUP, SPECIES_EMPOLEON,
};
void SinnohLeadMonIsCute(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_IS_EGG) || GetMonData(mon, MON_DATA_HP) == 0)
            continue;
        u16 species = GetMonData(mon, MON_DATA_SPECIES);
        for (u32 j = 0; j < ARRAY_COUNT(sAmitySpecies); j++)
            if (sAmitySpecies[j] == species)
                gSpecialVar_Result = TRUE;
        return;
    }
}

// ---------------------------------------------------------------- Gaceta Pokémon de Sosiego
// Elige el Pokémon del día entre los de la Pokédex regional que el jugador ha visto (VAR_0x8004).
void SinnohNewsPressPick(void)
{
    u16 seen[HOENN_DEX_COUNT];
    u32 count = 0;
    u16 species = VarGet(VAR_SN_NEWSPRESS_SPECIES);

    if (species > SPECIES_NONE && species < NUM_SPECIES)
    {
        gSpecialVar_0x8004 = species;
        return;
    }

    for (u32 i = 1; i < HOENN_DEX_COUNT; i++)
    {
        enum NationalDexOrder nat = HoennToNationalOrder(i);
        if (nat == NATIONAL_DEX_NONE || !GetSetPokedexFlag(nat, FLAG_GET_SEEN))
            continue;

        enum Species candidate = NationalPokedexNumToSpecies(nat);
        if (candidate != SPECIES_NONE)
            seen[count++] = candidate;
    }
    if (count == 0)
        species = SPECIES_BIDOOF;
    else
        species = seen[(VarGet(VAR_DAYS) * 7 + 3) % count];
    VarSet(VAR_SN_NEWSPRESS_SPECIES, species);
    gSpecialVar_0x8004 = species;
}

// VAR_RESULT = TRUE si hay un VAR_0x8004 en el equipo.
void SinnohPartyHasSpecies(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
        if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG) && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) == gSpecialVar_0x8004)
            gSpecialVar_Result = TRUE;
}

// Jardín Trofeo: Pokémon del día (VAR_SN_TROPHY_SPECIES) y su nombre en STR_VAR_1.
static const u16 sTrophyGardenMons[] = {
    SPECIES_PIKACHU, SPECIES_CLEFAIRY, SPECIES_JIGGLYPUFF, SPECIES_MEOWTH, SPECIES_CHANSEY, SPECIES_DITTO,
    SPECIES_EEVEE, SPECIES_PORYGON, SPECIES_PICHU, SPECIES_CLEFFA, SPECIES_IGGLYBUFF, SPECIES_AZURILL,
    SPECIES_PLUSLE, SPECIES_MINUN, SPECIES_CASTFORM, SPECIES_WYNAUT,
};
void SinnohTrophyGardenPick(void)
{
    if (!FlagGet(FLAG_DAILY_SN_TROPHY) || VarGet(VAR_SN_TROPHY_SPECIES) == SPECIES_NONE)
    {
        VarSet(VAR_SN_TROPHY_SPECIES, sTrophyGardenMons[Random() % ARRAY_COUNT(sTrophyGardenMons)]);
        FlagSet(FLAG_DAILY_SN_TROPHY);
    }
    StringCopy(gStringVar1, GetSpeciesName(VarGet(VAR_SN_TROPHY_SPECIES)));
}

// Especie que aparece en el Jardín Trofeo en lugar de la normal (o SPECIES_NONE).
u16 SinnohTrophyGardenOverride(void)
{
    u16 sp = VarGet(VAR_SN_TROPHY_SPECIES);
    if (!FlagGet(FLAG_DAILY_SN_TROPHY) || sp == SPECIES_NONE
     || gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_TROPHY_GARDEN_SINNOH)
     || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_TROPHY_GARDEN_SINNOH))
        return SPECIES_NONE;
    if (Random() % 100 < 25)
        return sp;
    return SPECIES_NONE;
}

// Árbol de miel: VAR_0x8004 = especie que aparece (tabla de Platino), VAR_0x8005 = nivel.
static const u16 sHoneyMons[] = {
    // Super Emerald: Sinnoh is post-game, so the honey trees attract the evolved forms
    SPECIES_BEAUTIFLY, SPECIES_DUSTOX, SPECIES_BEAUTIFLY, SPECIES_DUSTOX, SPECIES_WORMADAM, SPECIES_COMBEE,
    SPECIES_VESPIQUEN, SPECIES_AMBIPOM, SPECIES_AMBIPOM, SPECIES_HERACROSS, SPECIES_MOTHIM, SPECIES_COMBEE,
};
void SinnohHoneyTreeMon(void)
{
    if (Random() % 100 == 0)
        gSpecialVar_0x8004 = SPECIES_MUNCHLAX;
    else
        gSpecialVar_0x8004 = sHoneyMons[Random() % ARRAY_COUNT(sHoneyMons)];
    gSpecialVar_0x8005 = 45 + Random() % 11;
    CreateScriptedWildMon(gSpecialVar_0x8004, gSpecialVar_0x8005, ITEM_NONE);
    StringCopy(gStringVar1, GetSpeciesName(gSpecialVar_0x8004));
}

// Tree indices in map scripts are 1-21. Each pair of variables is a bitset.
#define HONEY_TREE_COUNT 21

void SinnohHoneyState(void)
{
    u32 tree = gSpecialVar_0x8004 - 1u;
    gSpecialVar_Result = 0;
    if (tree >= HONEY_TREE_COUNT)
        return;

    u16 pending = VAR_SN_HONEY_PENDING + tree / 16;
    u16 ready = VAR_SN_HONEY_READY + tree / 16;
    u16 bit = 1u << (tree % 16);

    // Older saves stored only one tree. Recover it when the player next checks it.
    if (VarGet(VAR_SN_HONEY_TREE) == gSpecialVar_0x8004)
    {
        u16 target = VarGet(VAR_DAYS) == VarGet(VAR_SN_HONEY_DAY) ? pending : ready;
        VarSet(target, VarGet(target) | bit);
        VarSet(VAR_SN_HONEY_TREE, 0);
    }

    if (VarGet(ready) & bit)
        gSpecialVar_Result = 2;
    else if (VarGet(pending) & bit)
        gSpecialVar_Result = 1;
}

void SinnohHoneySlather(void)
{
    u32 tree = gSpecialVar_0x8004 - 1u;
    if (tree >= HONEY_TREE_COUNT)
        return;
    u16 var = VAR_SN_HONEY_PENDING + tree / 16;
    VarSet(var, VarGet(var) | (1u << (tree % 16)));
}

void SinnohHoneyClear(void)
{
    u32 tree = gSpecialVar_0x8004 - 1u;
    if (tree >= HONEY_TREE_COUNT)
        return;
    u16 var = VAR_SN_HONEY_READY + tree / 16;
    VarSet(var, VarGet(var) & ~(1u << (tree % 16)));
}

void SinnohHoneyAdvanceDay(void)
{
    for (u32 i = 0; i < (HONEY_TREE_COUNT + 15) / 16; i++)
    {
        VarSet(VAR_SN_HONEY_READY + i, VarGet(VAR_SN_HONEY_READY + i) | VarGet(VAR_SN_HONEY_PENDING + i));
        VarSet(VAR_SN_HONEY_PENDING + i, 0);
    }
}

// VAR_RESULT = día de la semana (0-6) según el contador de días.
void SinnohDayOfWeek(void)
{
    gSpecialVar_Result = VarGet(VAR_DAYS) % 7;
}

// VAR_RESULT = mayor número de cintas de un Pokémon del equipo.
void SinnohPartyMaxRibbons(void)
{
    u32 best = 0;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        u32 n = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_RIBBON_COUNT);
        if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG) && n > best)
            best = n;
    }
    gSpecialVar_Result = best;
}

// Tratamiento del spa del Sindicato Cinta: amistad del primer Pokémon (+30), nombre en STR_VAR_1.
void SinnohSpaTreatment(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u32 f = GetMonData(mon, MON_DATA_FRIENDSHIP) + 30;
    if (f > 255)
        f = 255;
    SetMonData(mon, MON_DATA_FRIENDSHIP, &f);
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
}

// VAR_RESULT = número de formas distintas de Unown que tienes (equipo y cajas).
static u32 UnownLetterOf(u32 species, u32 personality)
{
    if (species == SPECIES_UNOWN)
        return GetUnownLetterByPersonality(personality);
    if (species >= SPECIES_UNOWN_B && species <= SPECIES_UNOWN_QUESTION)
        return species - SPECIES_UNOWN_B + 1;
    return 0xFF;
}

void SinnohUnownFormsCount(void)
{
    u32 seen = 0, i, box, pos, n = 0;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 sp = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);
        u32 l = UnownLetterOf(sp, GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_PERSONALITY));
        if (l < 32) seen |= 1u << l;
    }
    for (box = 0; box < PLAYER_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            u32 sp = GetBoxMonDataAt(box, pos, MON_DATA_SPECIES);
            if (sp == SPECIES_NONE)
                continue;
            {
                u32 l = UnownLetterOf(sp, GetBoxMonDataAt(box, pos, MON_DATA_PERSONALITY));
                if (l < 32) seen |= 1u << l;
            }
        }
    }
    for (i = 0; i < 32; i++)
        if (seen & (1u << i)) n++;
    gSpecialVar_Result = n;
}

// VAR_RESULT = Pokémon que tienes en total (equipo y cajas).
void SinnohCountAllMons(void)
{
    u32 i, box, pos, n = 0;
    for (i = 0; i < PARTY_SIZE; i++)
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE)
            n++;
    for (box = 0; box < PLAYER_BOXES_COUNT; box++)
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
            if (GetBoxMonDataAt(box, pos, MON_DATA_SPECIES) != SPECIES_NONE)
                n++;
    gSpecialVar_Result = n;
}

// Campo de Batalla: cada día salen hasta tres líderes y un entrenador más (como en Platino).
// Se llama después de las comprobaciones de visibilidad; oculta a los que no tocan hoy.
static const u16 sBattlegroundLeaderFlags[] = {
    FLAG_SN_HIDE_BG_ROARK, FLAG_SN_HIDE_BG_GARDENIA, FLAG_SN_HIDE_BG_WAKE, FLAG_SN_HIDE_BG_MAYLENE,
    FLAG_SN_HIDE_BG_FANTINA, FLAG_SN_HIDE_BG_CANDICE, FLAG_SN_HIDE_BG_BYRON, FLAG_SN_HIDE_BG_VOLKNER,
};
static const u16 sBattlegroundOtherFlags[] = {
    FLAG_SN_HIDE_BG_CHERYL, FLAG_SN_HIDE_BG_RILEY, FLAG_SN_HIDE_BG_MARLEY, FLAG_SN_HIDE_BG_BUCK, FLAG_SN_HIDE_BG_MIRA,
};

// Super Emerald: the three leaders of the day as a bitmask of sBattlegroundLeaderFlags, without
// touching any flag (the POKéNAV rematch card asks it too). Advances *seed like the selection does.
u32 SeGetBattlegroundLeadersToday(u32 *seedPtr)
{
    u32 i, picked = 0, seed = seedPtr != NULL ? *seedPtr : (VarGet(VAR_DAYS) + 1) * 2654435761u;

    for (i = 0; i < 3; i++)
    {
        u32 k;
        seed = seed * 1103515245u + 12345u;
        k = (seed >> 16) % ARRAY_COUNT(sBattlegroundLeaderFlags);
        while (picked & (1u << k))
            k = (k + 1) % ARRAY_COUNT(sBattlegroundLeaderFlags);
        picked |= 1u << k;
    }
    if (seedPtr != NULL)
        *seedPtr = seed;
    return picked;
}

void SinnohBattlegroundSelect(void)
{
    u32 seed = (VarGet(VAR_DAYS) + 1) * 2654435761u;
    u32 i, n, picked = 0, eligible[ARRAY_COUNT(sBattlegroundOtherFlags)];

    // Requisitos de los entrenadores que no son líderes
    if (!FlagGet(FLAG_HIDE_FOREST_CHERYL))
        FlagSet(FLAG_SN_HIDE_BG_CHERYL);
#ifdef FLAG_SN_RECEIVED_RIOLU_EGG
    if (!FlagGet(FLAG_SN_RECEIVED_RIOLU_EGG))
        FlagSet(FLAG_SN_HIDE_BG_RILEY);
#endif
#ifdef FLAG_SN_MARLEY_ESCORTED
    if (!FlagGet(FLAG_SN_MARLEY_ESCORTED))
        FlagSet(FLAG_SN_HIDE_BG_MARLEY);
#endif
#ifdef FLAG_SN_BG_BUCK_LEFT
    if (!FlagGet(FLAG_SN_BG_BUCK_LEFT))
        FlagSet(FLAG_SN_HIDE_BG_BUCK);
#endif
#ifdef FLAG_SN_MIRA_ESCORTED
    if (!FlagGet(FLAG_SN_MIRA_ESCORTED))
        FlagSet(FLAG_SN_HIDE_BG_MIRA);
#endif

    // Tres líderes distintos
    picked = SeGetBattlegroundLeadersToday(&seed);
    for (i = 0; i < ARRAY_COUNT(sBattlegroundLeaderFlags); i++)
    {
        if (!(picked & (1u << i)))
            FlagSet(sBattlegroundLeaderFlags[i]);
    }

    // Un entrenador más entre los que se pueden ver
    for (i = 0, n = 0; i < ARRAY_COUNT(sBattlegroundOtherFlags); i++)
    {
        if (!FlagGet(sBattlegroundOtherFlags[i]))
            eligible[n++] = i;
    }
    if (n != 0)
    {
        seed = seed * 1103515245u + 12345u;
        picked = eligible[(seed >> 16) % n];
        for (i = 0; i < ARRAY_COUNT(sBattlegroundOtherFlags); i++)
        {
            if (i != picked)
                FlagSet(sBattlegroundOtherFlags[i]);
        }
    }
}

// Campo de Batalla: juego de frases del día (0 o 1) en VAR_TEMP_4, como el mensaje aleatorio diario de Platino.
void SinnohBattlegroundMsgSet(void)
{
    VarSet(VAR_TEMP_4, ((VarGet(VAR_DAYS) + 7) * 2654435761u >> 20) & 1);
}

// Reto de las 5 doncellas (Mansión Pokémon)
// VAR_RESULT = turnos objetivo del día (5-9) y STR_VAR_1 con el número.
void SinnohMaidTarget(void)
{
    u32 t = 5 + ((VarGet(VAR_DAYS) + 3) * 2654435761u >> 28) % 5;
    gSpecialVar_Result = t;
    ConvertIntToDecimalStringN(gStringVar1, t, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// Suma a VAR_0x8005 los turnos del último combate y pone el total en STR_VAR_2.
void SinnohAddBattleTurns(void)
{
    gSpecialVar_0x8005 += gBattleResults.battleTurnCounter;
    ConvertIntToDecimalStringN(gStringVar2, gSpecialVar_0x8005, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// Restaurante del Lago Valor: cada día se sientan cinco de las nueve parejas.
static const u16 sRestaurantGfx[][2] = {
    {OBJ_EVENT_GFX_SINNOH_ARTIST, OBJ_EVENT_GFX_SINNOH_BEAUTY},
    {OBJ_EVENT_GFX_SINNOH_RICH_BOY, OBJ_EVENT_GFX_SINNOH_LADY},
    {OBJ_EVENT_GFX_SINNOH_GENTLEMAN, OBJ_EVENT_GFX_SINNOH_SOCIALITE},
    {OBJ_EVENT_GFX_SINNOH_COLLECTOR, OBJ_EVENT_GFX_SINNOH_AROMA_LADY},
    {OBJ_EVENT_GFX_SCHOOL_KID_M, OBJ_EVENT_GFX_SINNOH_POKEFAN_F},
    {OBJ_EVENT_GFX_EXPERT_M, OBJ_EVENT_GFX_SINNOH_LASS},
    {OBJ_EVENT_GFX_CAMERAMAN, OBJ_EVENT_GFX_REPORTER_F},
    {OBJ_EVENT_GFX_SINNOH_RICH_BOY, OBJ_EVENT_GFX_SINNOH_BEAUTY},
    {OBJ_EVENT_GFX_SINNOH_SCIENTIST_M, OBJ_EVENT_GFX_SINNOH_BREEDER_F},
};

static void RestaurantPick(u8 *out)
{
    u32 seed = (VarGet(VAR_DAYS) + 7) * 2654435761u, picked = 0, i;
    for (i = 0; i < 5; i++)
    {
        u32 k;
        seed = seed * 1103515245u + 12345u;
        k = (seed >> 16) % ARRAY_COUNT(sRestaurantGfx);
        while (picked & (1u << k))
            k = (k + 1) % ARRAY_COUNT(sRestaurantGfx);
        picked |= 1u << k;
        out[i] = k;
    }
}

void SinnohRestaurantSetup(void)
{
    u8 tables[5];
    u32 i;
    RestaurantPick(tables);
    for (i = 0; i < 5; i++)
    {
        VarSet(VAR_OBJ_GFX_ID_0 + 2 * i, sRestaurantGfx[tables[i]][0]);
        VarSet(VAR_OBJ_GFX_ID_0 + 2 * i + 1, sRestaurantGfx[tables[i]][1]);
    }
    VarSet(VAR_TEMP_6, VarGet(VAR_DAYS));
    RefreshSavedVariableObjectGraphics();
}

// VAR_RESULT = pareja sentada en la mesa VAR_0x8004
void SinnohRestaurantCouple(void)
{
    u8 tables[5];
    RestaurantPick(tables);
    gSpecialVar_Result = tables[gSpecialVar_0x8004 % 5];
}

// VAR_RESULT = variante de las frases de hoy (0-2)
void SinnohRestaurantVariant(void)
{
    gSpecialVar_Result = VarGet(VAR_DAYS) % 3;
}

// Super Emerald: four Gym Leaders of Kanto and Johto wait at the Saffron Dojo, a different
// group each day. VAR_TEMP_4-7 get the leader numbers (0-7 Kanto, 8-15 Johto) and
// VAR_OBJ_GFX_ID_0-3 their sprites; FLAG_TEMP_11-14 hide the slots before Red is beaten.
static const u16 sSEDojoLeaderGfx[16] =
{
    OBJ_EVENT_GFX_BROCK, OBJ_EVENT_GFX_MISTY, OBJ_EVENT_GFX_LT_SURGE, OBJ_EVENT_GFX_ERIKA,
    OBJ_EVENT_GFX_KOGA, OBJ_EVENT_GFX_SABRINA, OBJ_EVENT_GFX_BLAINE, OBJ_EVENT_GFX_BLUE,
    OBJ_EVENT_GFX_FALKNER_HNS, OBJ_EVENT_GFX_BUGSY_HNS, OBJ_EVENT_GFX_WHITNEY_HNS, OBJ_EVENT_GFX_MORTY_HNS,
    OBJ_EVENT_GFX_CHUCK_HNS, OBJ_EVENT_GFX_JASMINE_HNS, OBJ_EVENT_GFX_PRYCE_HNS, OBJ_EVENT_GFX_CLAIR_HNS,
};

// Super Emerald: the four leaders of the day (indexes of sSEDojoLeaderGfx), also for the POKéNAV
void SeGetDojoLeadersToday(u8 *leaders)
{
    u32 seed = gSaveBlock1Ptr->dailySeed;
    u8 order[16];
    u32 i, j, tmp;

    for (i = 0; i < 16; i++)
        order[i] = i;
    // shuffle with the daily seed, so the group only changes from one day to the next
    for (i = 15; i > 0; i--)
    {
        seed = seed * 1103515245 + 12345;
        j = (seed >> 16) % (i + 1);
        tmp = order[i];
        order[i] = order[j];
        order[j] = tmp;
    }
    for (i = 0; i < 4; i++)
        leaders[i] = order[i];
}

void SE_DojoSelectLeaders(void)
{
    u8 leaders[4];
    u32 i;

    SeGetDojoLeadersToday(leaders);
    for (i = 0; i < 4; i++)
    {
        VarSet(VAR_TEMP_4 + i, leaders[i]);
        VarSet(VAR_OBJ_GFX_ID_0 + i, sSEDojoLeaderGfx[leaders[i]]);
        if (!FlagGet(FLAG_SE_KANTO_CHAMPION))
            FlagSet(FLAG_TEMP_11 + i);
        else
            FlagClear(FLAG_TEMP_11 + i);
    }
    VarSet(VAR_TEMP_8, VarGet(VAR_DAYS));
    RefreshSavedVariableObjectGraphics();
}

// Super Emerald: Common_EventScript_TransferredToPC names VAR_TEMP_TRANSFERRED_SPECIES, which the
// FireRed gift scripts and Oak's starters never set ("?????????? was transferred to ... PC").
// The mon that was just stored is at gSpecialVar_MonBoxId / gSpecialVar_MonBoxPos.
void SE_SetTransferredSpeciesFromBox(void)
{
    u16 species = GetBoxMonDataAt(gSpecialVar_MonBoxId, gSpecialVar_MonBoxPos, MON_DATA_SPECIES);
    if (species != SPECIES_NONE)
        VarSet(VAR_TEMP_TRANSFERRED_SPECIES, species);
}
