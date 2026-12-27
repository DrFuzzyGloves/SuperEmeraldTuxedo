#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "item.h"
#include "pokedex.h"
#include "se_journal.h"
#include "malloc.h"
#include "string_util.h"
#include "constants/items.h"
#include "pokemon.h"
#include "constants/species.h"

// Super Emerald: the PokéNav travel journal shows only what the game has introduced, and
// follows the events' own flags and vars.

// Copied out so the result stays valid after the heap buffer is freed. The buffer is not a
// static array: test globals live in IWRAM, where the stack needs its room (AUDIT pass 53).
static struct JournalEntry sFound;

static const struct JournalEntry *FindEntry(const u8 *title)
{
    struct JournalEntry *entries = AllocZeroed(sizeof(struct JournalEntry) * JOURNAL_MAX_ENTRIES);
    const struct JournalEntry *found = NULL;
    u32 i, n = SE_Journal_Build(entries, JOURNAL_MAX_ENTRIES);
    for (i = 0; i < n; i++)
    {
        if (StringCompare(entries[i].title, title) == 0)
        {
            sFound = entries[i];
            found = &sFound;
            break;
        }
    }
    Free(entries);
    return found;
}

static bool32 PlaceIs(const struct JournalEntry *e, const u8 *place)
{
    return e != NULL && e->place != NULL && StringCompare(e->place, place) == 0;
}

static void SetUpJohtoLeagueCleared(void)
{
    FlagSet(FLAG_SYS_GAME_CLEAR);
    AddBagItem(ITEM_REGION_TICKET, 1);
    FlagSet(FLAG_SE_RECEIVED_JOHTO_TICKET);
    FlagSet(FLAG_SE_JOHTO_INITIALIZED);
    VarSet(VAR_SE_JOHTO_ARRIVAL, 2);
    FlagSet(FLAG_SE_JOHTO_LEAGUE_CLEARED);
}

TEST("SE journal: the Rocket case appears with Elm's news, and the officer stops being the objective once he has talked")
{
    SetUpJohtoLeagueCleared();
    EXPECT(FindEntry(COMPOUND_STRING("Team Rocket's Return")) == NULL);
    EXPECT(FindEntry(COMPOUND_STRING("Kanto")) == NULL);
    EXPECT(FindEntry(COMPOUND_STRING("Sinnoh")) != NULL);

    AddBagItem(ITEM_PASS, 1); // Prof. Elm after the League
    EXPECT(PlaceIs(FindEntry(COMPOUND_STRING("Team Rocket's Return")), COMPOUND_STRING("JOHTO · GOLDENROD CITY")));
    EXPECT(FindEntry(COMPOUND_STRING("Kanto")) != NULL);
    EXPECT_EQ(FindEntry(COMPOUND_STRING("Sinnoh"))->status, JOURNAL_STATUS_DISCOVERED);

    FlagSet(FLAG_SE_JOURNAL_ROCKET_OFFICER);
    EXPECT(PlaceIs(FindEntry(COMPOUND_STRING("Team Rocket's Return")), COMPOUND_STRING("JOHTO · AZALEA TOWN")));

    // An older save that already beat Proton skips the officer, flag or not
    FlagClear(FLAG_SE_JOURNAL_ROCKET_OFFICER);
    VarSet(VAR_SE_ROCKET_QUEST, 1);
    EXPECT(PlaceIs(FindEntry(COMPOUND_STRING("Team Rocket's Return")), COMPOUND_STRING("JOHTO · LAKE OF RAGE")));
}

TEST("SE journal: Kukui's trials count the ones won, in any order")
{
    const struct JournalEntry *e;

    EXPECT(FindEntry(COMPOUND_STRING("Kukui's Expedition")) == NULL);
    VarSet(VAR_SE_ZQ_STATE, 2);
    FlagSet(FLAG_SE_ZQ_TRIAL_MINA);
    FlagSet(FLAG_SE_ZQ_TRIAL_KIAWE);
    e = FindEntry(COMPOUND_STRING("Kukui's Expedition"));
    EXPECT_EQ(e->progress, 2);
    EXPECT(PlaceIs(e, COMPOUND_STRING("SEVII · TWO ISLAND"))); // Sophocles is next on Burnet's list

    FlagSet(FLAG_SE_ZQ_TRIAL_SOPHOCLES);
    FlagSet(FLAG_SE_ZQ_TRIAL_MALLOW);
    FlagSet(FLAG_SE_ZQ_TRIAL_LANA);
    FlagSet(FLAG_SE_ZQ_TRIAL_ILIMA);
    FlagSet(FLAG_SE_ZQ_TRIAL_OLIVIA);
    e = FindEntry(COMPOUND_STRING("Kukui's Expedition"));
    EXPECT_EQ(e->progress, 7);
    EXPECT(PlaceIs(e, COMPOUND_STRING("SEVII · ONE ISLAND")));
    EXPECT_EQ(e->status, JOURNAL_STATUS_ACTIVE);
}

TEST("SE journal: Wattson's request goes from the generator to the report, then to done")
{
    const struct JournalEntry *e;

    EXPECT(FindEntry(COMPOUND_STRING("Wattson's Request")) == NULL);
    FlagSet(FLAG_GOT_BASEMENT_KEY_FROM_WATTSON);
    EXPECT(PlaceIs(FindEntry(COMPOUND_STRING("Wattson's Request")), COMPOUND_STRING("HOENN · NEW MAUVILLE")));
    VarSet(VAR_NEW_MAUVILLE_STATE, 2);
    e = FindEntry(COMPOUND_STRING("Wattson's Request"));
    EXPECT(PlaceIs(e, COMPOUND_STRING("HOENN · MAUVILLE CITY")));
    EXPECT_EQ(e->status, JOURNAL_STATUS_ACTIVE);
    FlagSet(FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON);
    EXPECT_EQ(FindEntry(COMPOUND_STRING("Wattson's Request"))->status, JOURNAL_STATUS_DONE);
}

TEST("SE journal: an old save past a badge is never sent back for a side flag")
{
    u32 i;
    for (i = 0; i < 6; i++)
        FlagSet(FLAG_BADGE01_GET + i);
    // No letter, no Devon Goods, no Surf: six badges still mean Mt. Pyre comes next
    EXPECT(PlaceIs(FindEntry(COMPOUND_STRING("Hoenn")), COMPOUND_STRING("HOENN · MT. PYRE")));
}

TEST("SE journal: Slateport points to Dock before the museum")
{
    const u8 *hoenn = COMPOUND_STRING("Hoenn");
    FlagSet(FLAG_DELIVERED_STEVEN_LETTER);
    FlagSet(FLAG_BADGE02_GET);

    EXPECT(StringCompare(FindEntry(hoenn)->text, COMPOUND_STRING("Sail to Slateport with Mr. Briney.\nTalk to Dock at Stern's Shipyard\nto clear the museum entrance.")) == 0);

    FlagSet(FLAG_DOCK_REJECTED_DEVON_GOODS);
    EXPECT(StringCompare(FindEntry(hoenn)->text, COMPOUND_STRING("Find Capt. Stern upstairs in the\nOceanic Museum. Bring him the\nDevon Parts.")) == 0);

    FlagSet(FLAG_DELIVERED_DEVON_GOODS);
    EXPECT(PlaceIs(FindEntry(hoenn), COMPOUND_STRING("HOENN · MAUVILLE CITY")));
}

TEST("SE journal: Sootopolis advances after Rayquaza returns")
{
    const u8 *hoenn = COMPOUND_STRING("Hoenn");
    FlagSet(FLAG_BADGE07_GET);
    FlagSet(FLAG_DEFEATED_MAGMA_SPACE_CENTER);
    FlagSet(FLAG_RECEIVED_HM_DIVE);
    FlagSet(FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN);
    VarSet(VAR_SOOTOPOLIS_CITY_STATE, 4);
    EXPECT(PlaceIs(FindEntry(hoenn), COMPOUND_STRING("HOENN · SKY PILLAR")));

    VarSet(VAR_SOOTOPOLIS_CITY_STATE, 5);
    VarSet(VAR_SKY_PILLAR_STATE, 1);
    EXPECT(StringCompare(FindEntry(hoenn)->text, COMPOUND_STRING("Hurry back to Sootopolis City.")) == 0);

    VarSet(VAR_SKY_PILLAR_STATE, 2);
    EXPECT(StringCompare(FindEntry(hoenn)->text, COMPOUND_STRING("Speak to Archie and Maxie near the\nSootopolis City Gym.")) == 0);

    FlagSet(FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE);
    EXPECT(StringCompare(FindEntry(hoenn)->text, COMPOUND_STRING("Speak to Wallace outside the Gym.\nHe has Waterfall for you.")) == 0);

    FlagSet(FLAG_RECEIVED_HM_WATERFALL);
    EXPECT(StringCompare(FindEntry(hoenn)->text, COMPOUND_STRING("Challenge Wallace at the Sootopolis\nCity Gym.")) == 0);

    FlagSet(FLAG_BADGE08_GET);
    EXPECT(PlaceIs(FindEntry(hoenn), COMPOUND_STRING("HOENN · EVER GRANDE CITY")));
}

TEST("SE journal: Cynthia's investigation opens after Looker's case and counts either clue")
{
    const u8 *title = COMPOUND_STRING("Echoes of Mt. Coronet");

    FlagSet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(FindEntry(title) == NULL);

    VarSet(VAR_SE_GALACTIC_QUEST, 9);
    EXPECT_EQ(FindEntry(title)->status, JOURNAL_STATUS_DISCOVERED);

    FlagSet(FLAG_SE_CORONET_STARTED);
    FlagSet(FLAG_SE_CORONET_CAVE_NOTE);
    EXPECT_EQ(FindEntry(title)->progress, 1);
    EXPECT(PlaceIs(FindEntry(title), COMPOUND_STRING("SINNOH · SPEAR PILLAR")));

    FlagSet(FLAG_SE_CORONET_PILLAR_NOTE);
    EXPECT_EQ(FindEntry(title)->progress, 2);
    EXPECT(PlaceIs(FindEntry(title), COMPOUND_STRING("SINNOH · CELESTIC TOWN")));
    EXPECT_EQ(FindEntry(title)->status, JOURNAL_STATUS_ACTIVE);

    FlagSet(FLAG_SE_CORONET_COMPLETED);
    EXPECT_EQ(FindEntry(title)->status, JOURNAL_STATUS_DONE);
}

TEST("SE journal: legendary hints unlock with progress and recognise captures from existing saves")
{
    const u8 *groudon = COMPOUND_STRING("Groudon");
    const u8 *mew = COMPOUND_STRING("Mew");
    const u8 *tapu = COMPOUND_STRING("Tapu Koko");

    EXPECT(FindEntry(groudon) == NULL);
    EXPECT(FindEntry(mew) == NULL);
    EXPECT(FindEntry(tapu) == NULL);

    FlagSet(FLAG_SYS_GAME_CLEAR);
    EXPECT_EQ(FindEntry(groudon)->section, JOURNAL_SECTION_LEGENDARIES);
    EXPECT_EQ(FindEntry(groudon)->status, JOURNAL_STATUS_ACTIVE);
    EXPECT(FindEntry(mew) == NULL);

    FlagSet(FLAG_DEFEATED_GROUDON);
    EXPECT_EQ(FindEntry(groudon)->status, JOURNAL_STATUS_DONE);
    EXPECT(StringCompare(FindEntry(groudon)->text, COMPOUND_STRING("You finished the encounter.\nCaught data is still missing.")) == 0);

    GetSetPokedexFlag(NATIONAL_DEX_MEW, FLAG_SET_CAUGHT);
    EXPECT_EQ(FindEntry(mew)->status, JOURNAL_STATUS_DONE);
    EXPECT(StringCompare(FindEntry(mew)->text, COMPOUND_STRING("Registered as caught in the Pokédex.")) == 0);

    FlagSet(FLAG_SE_ZQ_REPORTED);
    EXPECT_EQ(FindEntry(tapu)->status, JOURNAL_STATUS_ACTIVE);
}

TEST("SE journal: Zinnia's quest follows Meteor Falls, the Space Center, Sky Pillar and Birth Island")
{
    const u8 *title = COMPOUND_STRING("The Falling Star");

    EXPECT(FindEntry(title) == NULL);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    EXPECT(PlaceIs(FindEntry(title), COMPOUND_STRING("HOENN · METEOR FALLS")));
    FlagSet(FLAG_SE_ZINNIA_MET_FALLS);
    EXPECT(PlaceIs(FindEntry(title), COMPOUND_STRING("HOENN · MOSSDEEP CITY")));
    FlagSet(FLAG_SE_ZINNIA_SPACE_CENTER);
    EXPECT(PlaceIs(FindEntry(title), COMPOUND_STRING("HOENN · SKY PILLAR")));
    FlagSet(FLAG_SE_ZINNIA_SKY_PILLAR);
    EXPECT(PlaceIs(FindEntry(title), COMPOUND_STRING("HOENN · MOSSDEEP CITY")));
    EXPECT_EQ(FindEntry(title)->status, JOURNAL_STATUS_ACTIVE);
    FlagSet(FLAG_SE_ZINNIA_EPILOGUE);
    EXPECT_EQ(FindEntry(title)->status, JOURNAL_STATUS_DONE);
}

TEST("SE journal: the ancient orbs are owed once Groudon or Kyogre has been faced")
{
    const u8 *title = COMPOUND_STRING("The Ancient Orbs");

    EXPECT(FindEntry(title) == NULL);
    FlagSet(FLAG_DEFEATED_GROUDON);
    EXPECT_EQ(FindEntry(title)->status, JOURNAL_STATUS_ACTIVE);
    FlagSet(FLAG_SE_RECEIVED_RED_ORB);
    EXPECT_EQ(FindEntry(title)->status, JOURNAL_STATUS_DONE);
    FlagSet(FLAG_DEFEATED_KYOGRE);
    EXPECT_EQ(FindEntry(title)->status, JOURNAL_STATUS_ACTIVE);
    FlagSet(FLAG_SE_RECEIVED_BLUE_ORB);
    EXPECT_EQ(FindEntry(title)->status, JOURNAL_STATUS_DONE);
}

TEST("SE journal: the Plates count those in the Bag and held by the party")
{
    const u8 *title = COMPOUND_STRING("The Seventeen Plates");
    u16 item = ITEM_IRON_PLATE;
    u32 it;

    EXPECT(FindEntry(title) == NULL);
    FlagSet(FLAG_SE_PLATES_STARTED);
    EXPECT_EQ(FindEntry(title)->progress, 0);
    EXPECT_EQ(FindEntry(title)->total, 17);
    for (it = ITEM_FLAME_PLATE; it <= ITEM_PIXIE_PLATE; it++)
    {
        if (it != ITEM_IRON_PLATE)
            AddBagItem(it, 1);
    }
    EXPECT_EQ(FindEntry(title)->progress, 16);
    CreateMon(&gPlayerParty[0], SPECIES_ARCEUS, 80, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    EXPECT_EQ(FindEntry(title)->progress, 17);
    EXPECT(PlaceIs(FindEntry(title), COMPOUND_STRING("SINNOH · HALL OF ORIGIN")));
    FlagSet(FLAG_SE_PLATES_REWARD);
    EXPECT_EQ(FindEntry(title)->status, JOURNAL_STATUS_DONE);
}

TEST("SE journal: the regional legend counters count Pokédex catches and the Galarian birds' flags")
{
    const u8 *hoenn = COMPOUND_STRING("Legends of Hoenn");
    const u8 *sinnoh = COMPOUND_STRING("Legends of Sinnoh");

    EXPECT(FindEntry(hoenn) == NULL);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    EXPECT_EQ(FindEntry(hoenn)->progress, 0);
    EXPECT_EQ(FindEntry(hoenn)->total, 18);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_JIRACHI), FLAG_SET_CAUGHT);
    EXPECT_EQ(FindEntry(hoenn)->progress, 1);

    EXPECT(FindEntry(sinnoh) == NULL);
    FlagSet(FLAG_SE_LEG_ZAPDOS_GALAR);
    EXPECT_EQ(FindEntry(sinnoh)->progress, 1);
    EXPECT_EQ(FindEntry(sinnoh)->total, 29);
}
