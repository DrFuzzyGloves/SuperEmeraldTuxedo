#ifndef GUARD_WILD_ENCOUNTER_H
#define GUARD_WILD_ENCOUNTER_H

#include "rtc.h"
#include "constants/wild_encounter.h"
#include "constants/tuning_values.h"
#include "wild_encounter_ow.h"

#define HEADER_NONE 0xFFFF

// - SSSS - Wild tables
// - SSSS1 - Slot counts are generated from src/data/wild_encounters.json into constants/wild_encounter.h
enum WildPokemonArea {
    WILD_AREA_LAND,
    WILD_AREA_WATER,
    WILD_AREA_ROCKS,
    WILD_AREA_FISHING,
    WILD_AREA_HIDDEN,
    WILD_AREA_HEADBUTT
};

struct WildPokemon
{
    enum Species species;
};

struct WildPokemonInfo
{
    u8 encounterRate;
    const struct WildPokemon *wildPokemon;
};

struct WildEncounterTypes
{
    const struct WildPokemonInfo *landMonsInfo;
    const struct WildPokemonInfo *waterMonsInfo;
    const struct WildPokemonInfo *rockSmashMonsInfo;
    const struct WildPokemonInfo *fishingMonsInfo;
    const struct WildPokemonInfo *hiddenMonsInfo;
};

struct WildPokemonHeader
{
    u8 mapGroup;
    u8 mapNum;
    const struct WildEncounterTypes encounterTypes[TIMES_OF_DAY_COUNT];
};


extern const struct WildPokemonHeader gWildMonHeaders[];

// - OOOO1 - Wild table mode
u8 GetWildEncounterMode(void);
void SetWildEncounterMode(u8 mode);
const struct WildPokemonHeader *GetWildMonHeaders(void);
bool8 WildEncounterUsesZones(void);
bool8 WildEncounterIgnoresHabitat(void);
bool8 WildEncounterWeightsOff(void);
bool8 TryPrepareIdleOwWildEncounter(bool8 *outSurfing);
bool8 TryPrepareOwWildEncounterArea(bool8 water, bool8 *outSurfing);
u8 ApplyEncounterLevelVariance(u8 level);
extern const struct WildPokemonHeader gBattlePikeWildMonHeaders[];
extern const struct WildPokemonHeader gBattlePyramidWildMonHeaders[];
extern const struct WildPokemon gWildFeebas;
extern bool8 gIsFishingEncounter;
extern bool8 gIsSurfingEncounter;
extern u8 gChainFishingDexNavStreak;

struct WildFamilyInfo;
struct WildZoneRoll
{
    const struct WildFamilyInfo *family;
    enum Species species;
};
u8 RollWildZoneMon(enum WildPokemonArea area, bool8 ignoreHabitat, struct WildZoneRoll *out);
u8 RollWildFishingZoneMon(u8 rod, bool8 ignoreHabitat, struct WildZoneRoll *out);
void ApplyWildStageForm(const struct WildFamilyInfo *family);
// - OOOO14 - Stage-zone ban count lives in include/constants/tuning_values.h
void ClearWildStageZoneBans(void);
void BanWildStageZoneFamily(const struct WildFamilyInfo *family);
bool8 ResolveWildStageZone(const struct WildFamilyInfo *family, enum WildPokemonArea area, bool8 ignoreHabitat);
bool8 TryGetZoneEncounterRate(enum WildPokemonArea area, u8 *encounterRate);

u8 ChooseWildMonLevel(const struct WildPokemon *wildPokemon, u8 wildMonIndex, enum WildPokemonArea area);
bool8 StandardWildEncounter(u16 curMetatileBehavior, u16 prevMetatileBehavior);
bool8 SweetScentWildEncounter(void);
void RockSmashWildEncounter(void);
void HeadbuttWildEncounter(void);
bool8 DoesCurrentMapHaveFishingMons(void);
void PrepareFishingWildEncounter(u8 rod);
void FishingWildEncounter(u8 rod);
u16 GetLocalWildMon(bool8 *isWaterMon);
u16 GetLocalWaterMon(void);
bool8 UpdateRepelCounter(void);
bool8 IsWildLevelAllowedByRepel(u8 wildLevel);
bool8 IsAbilityAllowingEncounter(u8 level);
bool8 TryDoDoubleWildBattle(void);
u32 CalculateChainFishingShinyRolls(void);
void CreateWildMon(enum Species species, u8 level);
bool8 TryGenerateWildMon(const struct WildPokemonInfo *wildMonInfo, enum WildPokemonArea area, u8 flags);
bool8 AreLegendariesInSootopolisPreventingEncounters(void);
u16 GetCurrentMapWildMonHeaderId(void);
bool8 CheckFeebasAtCoords(s16 x, s16 y);
bool32 SE_IsRoute119FeebasBite(void);
u32 ChooseWildMonIndex_Land(void);
u32 ChooseWildMonIndex_Water(void);
u32 ChooseWildMonIndex_Rocks(void);
u32 ChooseHiddenMonIndex(void);
bool32 MapHasNoEncounterData(void);
enum TimeOfDay GetTimeOfDayForEncounters(u32 headerId, enum WildPokemonArea area);

u8 GetLandEncounterSlotForMatchCall(void);
u8 GetWaterEncounterSlotForMatchCall(void);

#endif // GUARD_WILD_ENCOUNTER_H
