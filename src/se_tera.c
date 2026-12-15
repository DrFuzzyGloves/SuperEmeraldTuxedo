// Super Emerald: Terastallization in Johto (AUDIT pass 44). Geeta, Paldea's Champion, gives the Tera Orb at
// the Safari Zone gate and meets the player again in Blackthorn City and on Route 26; a researcher at the gate
// changes a Pokémon's Tera Type for Tera Shards.
#include "global.h"
#include "event_data.h"
#include "item.h"
#include "battle_main.h"
#include "party_menu.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/pokemon.h"

#define TERA_SHARDS_NEEDED 10

static const u16 sTeraShards[NUMBER_OF_MON_TYPES] =
{
    [TYPE_NORMAL]   = ITEM_NORMAL_TERA_SHARD,
    [TYPE_FIGHTING] = ITEM_FIGHTING_TERA_SHARD,
    [TYPE_FLYING]   = ITEM_FLYING_TERA_SHARD,
    [TYPE_POISON]   = ITEM_POISON_TERA_SHARD,
    [TYPE_GROUND]   = ITEM_GROUND_TERA_SHARD,
    [TYPE_ROCK]     = ITEM_ROCK_TERA_SHARD,
    [TYPE_BUG]      = ITEM_BUG_TERA_SHARD,
    [TYPE_GHOST]    = ITEM_GHOST_TERA_SHARD,
    [TYPE_STEEL]    = ITEM_STEEL_TERA_SHARD,
    [TYPE_FIRE]     = ITEM_FIRE_TERA_SHARD,
    [TYPE_WATER]    = ITEM_WATER_TERA_SHARD,
    [TYPE_GRASS]    = ITEM_GRASS_TERA_SHARD,
    [TYPE_ELECTRIC] = ITEM_ELECTRIC_TERA_SHARD,
    [TYPE_PSYCHIC]  = ITEM_PSYCHIC_TERA_SHARD,
    [TYPE_ICE]      = ITEM_ICE_TERA_SHARD,
    [TYPE_DRAGON]   = ITEM_DRAGON_TERA_SHARD,
    [TYPE_DARK]     = ITEM_DARK_TERA_SHARD,
    [TYPE_FAIRY]    = ITEM_FAIRY_TERA_SHARD,
};

static bool32 IsShardType(u32 type)
{
    return type < NUMBER_OF_MON_TYPES && sTeraShards[type] != ITEM_NONE;
}

// In: VAR_0x8005 = type. Out: VAR_RESULT = its Tera Shard (ITEM_NONE for other types); STR_VAR_2 = type name.
void SE_TERA_ShardItem(void)
{
    u32 type = gSpecialVar_0x8005;
    gSpecialVar_Result = IsShardType(type) ? sTeraShards[type] : ITEM_NONE;
    if (type < NUMBER_OF_MON_TYPES)
        StringCopy(gStringVar2, gTypesInfo[type].name);
}

// In: VAR_0x8004 = party slot. Out: VAR_RESULT = its Tera Type; STR_VAR_1 = nickname, STR_VAR_2 = type name.
void SE_TERA_BufferTeraType(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    u32 type = GetMonData(mon, MON_DATA_TERA_TYPE);
    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, gTypesInfo[type].name);
    gSpecialVar_Result = type;
}

// In: VAR_0x8004 = party slot, VAR_0x8005 = new Tera Type (one with a Tera Shard)
void SE_TERA_SetTeraType(void)
{
    u32 type = gSpecialVar_0x8005;
    if (gSpecialVar_0x8004 < PARTY_SIZE && IsShardType(type))
        SetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_TERA_TYPE, &type);
}

// Out: VAR_RESULT = TRUE if the species of the party slot in VAR_0x8004 has a fixed Tera Type (Ogerpon, Terapagos)
// or the slot holds an Egg
void SE_TERA_CannotChange(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    gSpecialVar_Result = GetMonData(mon, MON_DATA_IS_EGG) || gSpeciesInfo[species].forceTeraType != TYPE_NONE;
}

// Geeta and the researcher (FLAG_SE_TOBJ_*): TRUE if hidden at this point
bool32 SE_TERA_IsObjectHidden(u16 flagId)
{
    switch (flagId)
    {
    case FLAG_SE_TOBJ_GEETA_SAFARI:
        return FlagGet(FLAG_SE_TERA_GEETA_MET) && !FlagGet(FLAG_SE_TERA_GEETA_REMATCH);
    case FLAG_SE_TOBJ_GEETA_BLACKTHORN:
        return !FlagGet(FLAG_SE_TERA_GEETA_MET) || FlagGet(FLAG_SE_TERA_GEETA_BLACKTHORN) || FlagGet(FLAG_SE_TERA_GEETA_REMATCH);
    case FLAG_SE_TOBJ_GEETA_ROUTE26:
        return !FlagGet(FLAG_SE_TERA_GEETA_MET) || FlagGet(FLAG_SE_TERA_GEETA_REMATCH);
    case FLAG_SE_TOBJ_TERA_RESEARCHER:
        return !CheckBagHasItem(ITEM_TERA_ORB, 1);
    }
    return FALSE;
}
