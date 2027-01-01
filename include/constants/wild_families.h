#ifndef GUARD_CONSTANTS_WILD_FAMILIES_H
#define GUARD_CONSTANTS_WILD_FAMILIES_H

#include "gba/types.h"
#include "constants/species.h"
#include "constants/pokemon.h"
#include "constants/tuning_values.h"

// - OOOO3 / OOOO12 - Wild family tags
// Three-layer wild tags. Join flags within a layer with |.
//
// Exclude (channel veto): land and/or open air, or underwater. Zones exclude the
// opposite channel. Never a positive match bit.
// X_NONE is 0, so a family with X_NONE passes every exclude check. The family
// still needs a shared biome, and the cave/sunny and water/dry bans still apply.
#define X_NONE          0
#define X_LAND          (1 << 0)
#define X_OPENAIR       (1 << 1)
#define X_UNDERWATER    (1 << 2)

// Biome (positive match): family must share at least one with the zone.
// Sharing more than one adds no extra tickets.
// Prefer specific biomes; B_GRASS is the catch-all for commons.
#define B_NONE          0
#define B_CAVE          (1 << 0)
#define B_FOREST        (1 << 1)
#define B_SAFARI        (1 << 2)
#define B_ROCKY         (1 << 3)
#define B_WATER         (1 << 4)
#define B_URBAN         (1 << 5)
#define B_GRASS         (1 << 6)

// Climate (after biome):
// Cave zones never include a sunny-tagged family. Water zones never include a dry-tagged family.
// A family with neither sunny nor dark can enter a cave. A family with neither wet nor dry can enter water.
// Each group gives at most one match: wet/dry, sunny/dark, and hot/cold/mild.
// Mild matches when neither the zone nor the family is hot or cold.
// A zone with neither hot nor cold still allows hot and cold families.
// Those families get no temperature match and no temperature multiplier.
// tickets = (tickets + 4 * matches) * full matches (x1 with no full match).
// A dark zone matches dark families at every hour. A sunny zone shifts:
//   Day      sunny is full.
//   Evening  sunny is full, dark is partial.
//   Night    dark is full.
//   Morning  dark is full, sunny is partial.
// A partial match adds 4 tickets but does not raise the multiplier.
// A family with neither sunny nor dark gets one partial light match when this
// roll has a sunny or dark tag in play. Evening and morning still give only
// one partial light match, so that family does not also take the full light flat.
// A family with neither wet nor dry gets one partial wetness match when the
// zone has wet or dry. A family that has sunny, dark, wet, or dry keeps the
// full or partial rules above.
// Those tags do not exclude the opposite, except hot zones exclude cold and cold zones exclude hot.
// The empty-pool fallback still keeps that hot/cold bar.
#define C_NONE          0
#define C_WET           (1 << 0)
#define C_DRY           (1 << 1)
#define C_SUNNY         (1 << 2)
#define C_DARK          (1 << 3)
#define C_HOT           (1 << 4)
#define C_COLD          (1 << 5)

// - OOOO2 / OOOO12 - Family tiers
// Tiers. One per family.
// T_0 means the tier has not been set.
// T_1 through T_4 are the normal wild bands.
// T_5 is a sub-legend, T_6 is a legend, T_7 is a mythical.
#define T_0  0
#define T_1  1
#define T_2  2
#define T_3  3
#define T_4  4
#define T_5  5
#define T_6  6
#define T_7  7

// Type flags. Same idea as biomes: join every type the family has with |.
// Kept on families. Zone rolls do not filter by type.
#define F_NORMAL    (1u << TYPE_NORMAL)
#define F_FIGHTING  (1u << TYPE_FIGHTING)
#define F_FLYING    (1u << TYPE_FLYING)
#define F_POISON    (1u << TYPE_POISON)
#define F_GROUND    (1u << TYPE_GROUND)
#define F_ROCK      (1u << TYPE_ROCK)
#define F_BUG       (1u << TYPE_BUG)
#define F_GHOST     (1u << TYPE_GHOST)
#define F_STEEL     (1u << TYPE_STEEL)
#define F_FIRE      (1u << TYPE_FIRE)
#define F_WATER     (1u << TYPE_WATER)
#define F_GRASS     (1u << TYPE_GRASS)
#define F_ELECTRIC  (1u << TYPE_ELECTRIC)
#define F_PSYCHIC   (1u << TYPE_PSYCHIC)
#define F_ICE       (1u << TYPE_ICE)
#define F_DRAGON    (1u << TYPE_DRAGON)
#define F_DARK      (1u << TYPE_DARK)
#define F_FAIRY     (1u << TYPE_FAIRY)
#define F_STELLAR   (1u << TYPE_STELLAR)

// - OOOO9 / SSSS2 - Form rolls
// A same-species form roll. Rolls are 0 through WILD_FORM_LAST.
// start and end are the first and last roll that still picks that form.
// WILD_FORM_LAST lives in include/constants/tuning_values.h

struct WildFamilyForm
{
    enum Species species;
    u16 start;
    u16 end;
};

// One stage of a family, and the form pool that belongs only to that stage.
// stage is the species the level check landed on. forms is that stage's pool.
struct WildFamilyStageForms
{
    enum Species stage;
    const struct WildFamilyForm *forms;
};

// One species in a family, and the channel veto that species uses.
// A species missing from the list keeps the family exclude.
struct WildStageZone
{
    enum Species species;
    u8 exclude;
};

// - OOOO12 - Family sheet entry
struct WildFamilyInfo
{
    enum Species spawn;
    u8 exclude;
    u16 biome;
    u8 climate;
    u8 tier;
    u32 types;
    u8 headbutt;  // TRUE if this family can be pulled by a headbutt roll.
    u8 rockSmash; // TRUE if this family can be pulled by a rock smash roll.
    const struct WildFamilyForm *forms;
    const struct WildFamilyStageForms *stageForms;
    const struct WildStageZone *stageZones; // Omitted means every stage uses the family exclude.
};

// No extra forms. The spawn is the only Pokémon this family sends out.
#define NO_FORMS NULL

// End the list with an empty entry so the roll knows where to stop.
#define FORMS(...) (const struct WildFamilyForm[]){ __VA_ARGS__ { SPECIES_NONE, 0, 0 } }

// One stage and the pool to roll after the level check lands on that species.
#define STAGE(species, formList) { species, formList }

// A family whose stages each have their own form pool.
// Same comma rule as FORMS: the last STAGE keeps the comma before the closing paren.
#define STAGES(...) (const struct WildFamilyStageForms[]){ __VA_ARGS__ { SPECIES_NONE, NULL } }

// Per-species channel vetoes. The last entry keeps the comma before the closing paren.
#define STAGE_ZONES(...) (const struct WildStageZone[]){ __VA_ARGS__ { SPECIES_NONE, 0 } }

extern const struct WildFamilyInfo gWildFamilies[];
extern const u32 gWildFamilyCount;

#endif // GUARD_CONSTANTS_WILD_FAMILIES_H
