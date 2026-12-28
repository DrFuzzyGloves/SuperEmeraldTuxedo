#ifndef GUARD_BOSS_ROSTER_H
#define GUARD_BOSS_ROSTER_H

#include "global.h"
#include "pokemon.h"
#include "constants/species.h"
#include "constants/moves.h"
#include "constants/items.h"

u8 GetLeaderIdFromTrainerId(u16 trainerId);

  //================================================================//
 // - KKKK - Boss battles                                          //
//================================================================//
// Slim ace pools + runtime fillers from each boss's species list.
// Bands: 1-15 / 16-24 / 25-35 / 36-100.
// Per band: moves, item, abilityNum (0/1/2), forcedSpecies (NONE = family + evo).

// - KKKK1 - Ace counts and level bands
#define BOSS_ACE_COUNT 8
#define BOSS_RIVAL_ACE_COUNT 3
#define BOSS_ACE_BAND_COUNT 4

// - KKKK3 - One Pokemon's band data
struct BossAceBand {
    u16 moves[4];
    u16 heldItem;
    u8 abilityNum;
    enum Species forcedSpecies; // SPECIES_NONE = defer to family + (d)evolve
};

// - KKKK3 - Packed band layout
// Each stored band is 64 bits:
// moves 10+10+10+10, item 10, ability 2, forced species 11.
#define BOSS_ACE_BAND_PACKED_SIZE 8
#define BOSS_ACE_MOVE_BITS 10
#define BOSS_ACE_ITEM_BITS 10
#define BOSS_ACE_ABILITY_BITS 2
#define BOSS_ACE_SPECIES_BITS 11

struct BossAceBandPacked {
    u8 bytes[BOSS_ACE_BAND_PACKED_SIZE];
};

// - KKKK5 - Packing macro
#define BOSS_ACE_PACK_BITS(m0, m1, m2, m3, item, ability, species) \
    ((u64)(m0) \
    | ((u64)(m1) << 10) \
    | ((u64)(m2) << 20) \
    | ((u64)(m3) << 30) \
    | ((u64)(item) << 40) \
    | ((u64)(ability) << 50) \
    | ((u64)(species) << 52))

#define BOSS_PACKED_BAND(m0, m1, m2, m3, item, ability, species) \
{ \
    .bytes = { \
        (u8)(BOSS_ACE_PACK_BITS(m0, m1, m2, m3, item, ability, species) >> 0), \
        (u8)(BOSS_ACE_PACK_BITS(m0, m1, m2, m3, item, ability, species) >> 8), \
        (u8)(BOSS_ACE_PACK_BITS(m0, m1, m2, m3, item, ability, species) >> 16), \
        (u8)(BOSS_ACE_PACK_BITS(m0, m1, m2, m3, item, ability, species) >> 24), \
        (u8)(BOSS_ACE_PACK_BITS(m0, m1, m2, m3, item, ability, species) >> 32), \
        (u8)(BOSS_ACE_PACK_BITS(m0, m1, m2, m3, item, ability, species) >> 40), \
        (u8)(BOSS_ACE_PACK_BITS(m0, m1, m2, m3, item, ability, species) >> 48), \
        (u8)(BOSS_ACE_PACK_BITS(m0, m1, m2, m3, item, ability, species) >> 56), \
    } \
}

struct BossAceEntry {
    enum Species family;
    struct BossAceBandPacked bands[BOSS_ACE_BAND_COUNT];
};

// - KKKK2 - Saved static roster
struct BossRosterPool {
    const enum Species *viableFamilies; // SPECIES_NONE-terminated filler list
    const struct BossAceEntry *aces;
    u8 aceCount;
};

// - KKKK4 - Gym draft versus rival draft
enum BossTypes {
    BOSS_TYPE_NORMAL,
    BOSS_TYPE_RIVAL,
    BOSS_TYPE_CHAMPION
};

enum BossCategory {
    BOSS_CATEGORY_LEADER,
    BOSS_CATEGORY_RIVAL,
};

// - KKKK4 / KKKK1 - Roster ids
enum BossRosterId {
    BOSS_ROSTER_ROXANNE = 0,
    BOSS_ROSTER_BRAWLY,
    BOSS_ROSTER_WATTSON,
    BOSS_ROSTER_FLANNERY,
    BOSS_ROSTER_NORMAN,
    BOSS_ROSTER_WINONA,
    BOSS_ROSTER_TATE_AND_LIZA,
    BOSS_ROSTER_JUAN,
    BOSS_ROSTER_SIDNEY,
    BOSS_ROSTER_PHOEBE,
    BOSS_ROSTER_GLACIA,
    BOSS_ROSTER_DRAKE,
    BOSS_ROSTER_WALLACE,
    BOSS_ROSTER_RIVAL,
    BOSS_ROSTER_WALLY,
    BOSS_ROSTER_ARCHIE,
    BOSS_ROSTER_MAXIE,
    BOSS_ROSTER_MATT,
    BOSS_ROSTER_SHELLY,
    BOSS_ROSTER_TABITHA,
    BOSS_ROSTER_STEVEN,
    BOSS_ROSTER_BROCK,
    BOSS_ROSTER_MISTY,
    BOSS_ROSTER_LT_SURGE,
    BOSS_ROSTER_ERIKA,
    BOSS_ROSTER_KOGA,
    BOSS_ROSTER_SABRINA,
    BOSS_ROSTER_BLAINE,
    BOSS_ROSTER_GIOVANNI,
    BOSS_ROSTER_LORELEI,
    BOSS_ROSTER_BRUNO_KANTO,
    BOSS_ROSTER_AGATHA,
    BOSS_ROSTER_LANCE_KANTO,
    BOSS_ROSTER_RIVAL_KANTO,
    BOSS_ROSTER_CHAMPION_KANTO, // - KKKK57 - Champion (Kanto), shares the Blue roster
    BOSS_ROSTER_FALKNER,
    BOSS_ROSTER_BUGSY,
    BOSS_ROSTER_WHITNEY,
    BOSS_ROSTER_MORTY,
    BOSS_ROSTER_CHUCK,
    BOSS_ROSTER_JASMINE,
    BOSS_ROSTER_PRYCE,
    BOSS_ROSTER_CLAIR,
    BOSS_ROSTER_ROARK,
    BOSS_ROSTER_GARDENIA,
    BOSS_ROSTER_MAYLENE,
    BOSS_ROSTER_WAKE,
    BOSS_ROSTER_FANTINA,
    BOSS_ROSTER_BYRON,
    BOSS_ROSTER_CANDICE,
    BOSS_ROSTER_VOLKNER,
    BOSS_ROSTER_AARON,
    BOSS_ROSTER_BERTHA,
    BOSS_ROSTER_FLINT,
    BOSS_ROSTER_LUCIAN,
    BOSS_ROSTER_CYNTHIA,
    BOSS_ROSTER_ORO,
    BOSS_ROSTER_LUCAS,
    BOSS_ROSTER_RED,
    BOSS_ROSTER_WILL,
    BOSS_ROSTER_KOGA_JOHTO,
    BOSS_ROSTER_BRUNO_JOHTO,
    BOSS_ROSTER_KAREN,
    BOSS_ROSTER_LANCE_JOHTO,
    BOSS_ROSTER_SILVER,
    BOSS_ROSTER_ARCHER,
    BOSS_ROSTER_ARIANA,
    BOSS_ROSTER_PROTON,
    BOSS_ROSTER_PETREL,
    BOSS_ROSTER_COURTNEY,
    BOSS_ROSTER_CYRUS,
    BOSS_ROSTER_MARS,
    BOSS_ROSTER_JUPITER,
    BOSS_ROSTER_SATURN,
    BOSS_ROSTER_BARRY,
    BOSS_ROSTER_COUNT,
};

// - HHHH6 / HHHH8 / HHHH9 / KKKK22 - Stand-in levels for evolutions listed at 0
#define EVO_ZERO_LEVEL_BOSS 25
#define EVO_ZERO_LEVEL_TRAINER 30
#define EVO_ZERO_LEVEL_WILD 35

// - KKKK2 - Static rosters live in src/data/boss_rosters.h
extern const struct BossRosterPool gRoxanneBossPool;
extern const struct BossRosterPool gBrawlyBossPool;
extern const struct BossRosterPool gWattsonBossPool;
extern const struct BossRosterPool gFlanneryBossPool;
extern const struct BossRosterPool gNormanBossPool;
extern const struct BossRosterPool gWinonaBossPool;
extern const struct BossRosterPool gTateAndLizaBossPool;
extern const struct BossRosterPool gJuanBossPool;
extern const struct BossRosterPool gSidneyBossPool;
extern const struct BossRosterPool gPhoebeBossPool;
extern const struct BossRosterPool gGlaciaBossPool;
extern const struct BossRosterPool gDrakeBossPool;
extern const struct BossRosterPool gWallaceBossPool;
extern const struct BossRosterPool gRivalBossPool;
extern const struct BossRosterPool gWallyBossPool;
extern const struct BossRosterPool gArchieBossPool;
extern const struct BossRosterPool gMaxieBossPool;
extern const struct BossRosterPool gMattBossPool;
extern const struct BossRosterPool gShellyBossPool;
extern const struct BossRosterPool gTabithaBossPool;
extern const struct BossRosterPool gStevenBossPool;
extern const struct BossRosterPool gBrockBossPool;
extern const struct BossRosterPool gMistyBossPool;
extern const struct BossRosterPool gLtSurgeBossPool;
extern const struct BossRosterPool gErikaBossPool;
extern const struct BossRosterPool gKogaBossPool;
extern const struct BossRosterPool gSabrinaBossPool;
extern const struct BossRosterPool gBlaineBossPool;
extern const struct BossRosterPool gGiovanniBossPool;
extern const struct BossRosterPool gLoreleiBossPool;
extern const struct BossRosterPool gBrunoKantoBossPool;
extern const struct BossRosterPool gAgathaBossPool;
extern const struct BossRosterPool gLanceKantoBossPool;
extern const struct BossRosterPool gRivalKantoBossPool;
extern const struct BossRosterPool gFalknerBossPool;
extern const struct BossRosterPool gBugsyBossPool;
extern const struct BossRosterPool gWhitneyBossPool;
extern const struct BossRosterPool gMortyBossPool;
extern const struct BossRosterPool gChuckBossPool;
extern const struct BossRosterPool gJasmineBossPool;
extern const struct BossRosterPool gPryceBossPool;
extern const struct BossRosterPool gClairBossPool;
extern const struct BossRosterPool gRoarkBossPool;
extern const struct BossRosterPool gGardeniaBossPool;
extern const struct BossRosterPool gMayleneBossPool;
extern const struct BossRosterPool gWakeBossPool;
extern const struct BossRosterPool gFantinaBossPool;
extern const struct BossRosterPool gByronBossPool;
extern const struct BossRosterPool gCandiceBossPool;
extern const struct BossRosterPool gVolknerBossPool;
extern const struct BossRosterPool gAaronBossPool;
extern const struct BossRosterPool gBerthaBossPool;
extern const struct BossRosterPool gFlintBossPool;
extern const struct BossRosterPool gLucianBossPool;
extern const struct BossRosterPool gCynthiaBossPool;
extern const struct BossRosterPool gOroBossPool;
extern const struct BossRosterPool gLucasBossPool;
extern const struct BossRosterPool gRedBossPool;
extern const struct BossRosterPool gWillBossPool;
extern const struct BossRosterPool gKogaJohtoBossPool;
extern const struct BossRosterPool gBrunoJohtoBossPool;
extern const struct BossRosterPool gKarenBossPool;
extern const struct BossRosterPool gLanceJohtoBossPool;
extern const struct BossRosterPool gSilverBossPool;
extern const struct BossRosterPool gArcherBossPool;
extern const struct BossRosterPool gArianaBossPool;
extern const struct BossRosterPool gProtonBossPool;
extern const struct BossRosterPool gPetrelBossPool;
extern const struct BossRosterPool gCourtneyBossPool;
extern const struct BossRosterPool gCyrusBossPool;
extern const struct BossRosterPool gMarsBossPool;
extern const struct BossRosterPool gJupiterBossPool;
extern const struct BossRosterPool gSaturnBossPool;
extern const struct BossRosterPool gBarryBossPool;

bool8 BuildDynamicBossParty(u8 leaderId, u8 bossType, u16 trainerId, struct Pokemon *enemyParty);
void ApplyDynamicEvolution(struct Pokemon *mon, u8 zeroEvoLevel);
void ApplyHabitatWildEvolution(struct Pokemon *mon, u8 zeroEvoLevel);
void BossRoster_OnReset(void);
bool8 BossRosterBattleAsksFormat(u16 trainerId);
u8 BossRosterChosenBattleFormat(void);
void BossRoster_ShouldAskFormat(void);
void BossRoster_PrepareFormatChoice(void);
void BossRoster_ApplyChosenFormat(void);
void BossRoster_ClearBattleFormat(void);
void Special_ArmBossRosterBattle(void);
void Special_ChooseBossRosterParty(void);
bool8 BossRosterPartySelectActive(void);
void TryTrimPlayerPartyForBossRoster(void);
void RestorePartyAfterBossRosterBattle(void);
bool8 BossRosterBattleLimitedTheParty(void);

#endif // GUARD_BOSS_ROSTER_H
