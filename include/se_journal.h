#ifndef GUARD_SE_JOURNAL_H
#define GUARD_SE_JOURNAL_H

// Super Emerald: PokéNav travel journal

enum
{
    JOURNAL_SECTION_MAIN,
    JOURNAL_SECTION_SIDE,
    JOURNAL_SECTION_HELP,
    JOURNAL_SECTION_ACTIVITIES,
    JOURNAL_SECTION_LEGENDARIES,
    JOURNAL_SECTION_COUNT
};

#define JOURNAL_MAX_ENTRIES 96
#define JOURNAL_MAX_NEXT    6

enum
{
    JOURNAL_STATUS_ACTIVE,     // in progress, or an activity that is available
    JOURNAL_STATUS_DONE,       // completed (kept at the end of its list)
    JOURNAL_STATUS_DISCOVERED, // known, but a requirement is still missing
};

struct JournalEntry
{
    const u8 *title;  // list name and card title
    const u8 *place;  // "REGION · PLACE", in capitals
    const u8 *text;   // up to four lines split with \n
    u8 section;
    u8 status;
    u8 isNext;        // shown on the NEXT OBJECTIVE card (main quests in progress)
    u8 progress;
    u8 total;         // 0: no counter
};

struct JournalBuilder
{
    struct JournalEntry *entries;
    u32 count;
    u32 max;
};

u32 SE_Journal_Build(struct JournalEntry *entries, u32 max);
struct JournalEntry *SE_Journal_Add(struct JournalBuilder *b, u32 section, const u8 *title);
void SE_Journal_BuildSide(struct JournalBuilder *b);
void SE_Journal_BuildHelp(struct JournalBuilder *b);
void SE_Journal_BuildActivities(struct JournalBuilder *b);
u32 SE_Journal_CountFlags(u32 first, u32 n);

#define JOURNAL_SET(e, p, t) do { if ((e) != NULL) { (e)->place = COMPOUND_STRING(p); (e)->text = COMPOUND_STRING(t); } } while (0)

#endif // GUARD_SE_JOURNAL_H
