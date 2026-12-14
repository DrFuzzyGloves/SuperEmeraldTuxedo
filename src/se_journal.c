// Super Emerald: the PokéNav travel journal.
// NEXT OBJECTIVE opens first; B leads to the four sections (Main Quests, Side Quests,
// Helping People, Activities), A opens a list, then an entry's card. Everything is
// computed from the save each time the journal opens; reading it changes nothing.
#include "global.h"
#include "pokenav.h"
#include "bg.h"
#include "menu.h"
#include "palette.h"
#include "window.h"
#include "sound.h"
#include "string_util.h"
#include "text.h"
#include "se_journal.h"
#include "regions.h"
#include "constants/songs.h"

enum
{
    JOURNAL_FUNC_NONE,
    JOURNAL_FUNC_EXIT,
};

enum
{
    JOURNAL_VIEW_CARD,
    JOURNAL_VIEW_HOME,
    JOURNAL_VIEW_LIST,
};

#define JOURNAL_HOME_ITEMS (1 + JOURNAL_SECTION_COUNT)
#define LIST_ROWS 5

struct Pokenav_Journal
{
    u32 (*callback)(struct Pokenav_Journal *);
    u32 loopedTaskId;
    u16 winId;
    u8 view;
    u8 homeCursor;
    u8 section;
    u8 listCursor;
    u8 listTop;
    u8 cardFromList;
    u8 cardEntry;      // index into entries
    u8 nextCursor;     // which of the current main objectives the NEXT OBJECTIVE card shows
    u8 count;
    u8 sectionCount[JOURNAL_SECTION_COUNT];
    u8 sectionList[JOURNAL_SECTION_COUNT][JOURNAL_MAX_ENTRIES];
    u8 nextList[JOURNAL_MAX_NEXT];
    u8 nextCount;
    struct JournalEntry entries[JOURNAL_MAX_ENTRIES];
    u8 tilemap[BG_SCREEN_SIZE];
};

static u32 HandleJournalInput(struct Pokenav_Journal *);
static u32 Journal_ReturnToMainMenu(struct Pokenav_Journal *);
static u32 LoopedTask_OpenJournal(s32);
static u32 LoopedTask_JournalExit(s32);
static void DrawJournal(struct Pokenav_Journal *);

static const struct BgTemplate sJournalBgTemplate =
{
    .bg = 1,
    .charBaseIndex = 1,
    .mapBaseIndex = 0x06,
    .screenSize = 0,
    .paletteMode = 0,
    .priority = 2,
    .baseTile = 0
};

static const struct WindowTemplate sJournalWindowTemplate =
{
    .bg = 1,
    .tilemapLeft = 1,
    .tilemapTop = 3,
    .width = 28,
    .height = 15,
    .paletteNum = 15,
    .baseBlock = 2
};

static const LoopedTask sJournalLoopTaskFuncs[] =
{
    [JOURNAL_FUNC_NONE] = NULL,
    [JOURNAL_FUNC_EXIT] = LoopedTask_JournalExit,
};

static const u8 sColor_Normal[] = {TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};
static const u8 sColor_Title[]  = {TEXT_COLOR_WHITE, TEXT_COLOR_BLUE, TEXT_COLOR_LIGHT_BLUE};
static const u8 sColor_Place[]  = {TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_LIGHT_RED};
static const u8 sColor_Done[]   = {TEXT_COLOR_WHITE, TEXT_COLOR_LIGHT_GRAY, TEXT_COLOR_WHITE};

static const u8 sText_NextObjective[] = _("NEXT OBJECTIVE");
static const u8 sText_TravelJournal[] = _("TRAVEL JOURNAL");
static const u8 sText_NoEntries[] = _("Nothing here yet.");
static const u8 sText_Done[] = _("DONE");
static const u8 sText_Locked[] = _("LOCKED");
static const u8 sText_Discovered[] = _("DISCOVERED");
static const u8 sText_Available[] = _("AVAILABLE");
static const u8 *const sSectionNames[JOURNAL_SECTION_COUNT] =
{
    [JOURNAL_SECTION_MAIN]       = COMPOUND_STRING("Main Quests"),
    [JOURNAL_SECTION_SIDE]       = COMPOUND_STRING("Side Quests"),
    [JOURNAL_SECTION_HELP]       = COMPOUND_STRING("Helping People"),
    [JOURNAL_SECTION_ACTIVITIES] = COMPOUND_STRING("Activities"),
    [JOURNAL_SECTION_LEGENDARIES] = COMPOUND_STRING("Legendary Pokemon"),
};

// The place line starts with the region's name ("KANTO · CELADON CITY"); the Sevii Islands count as Kanto
static bool32 PlaceIsInCurrentRegion(const u8 *place)
{
    static const u8 sHoenn[] = _("HOENN");
    static const u8 sJohto[] = _("JOHTO");
    static const u8 sKanto[] = _("KANTO");
    static const u8 sSevii[] = _("SEVII");
    static const u8 sSinnoh[] = _("SINNOH");

    if (place == NULL)
        return FALSE;
    switch (GetCurrentRegion())
    {
    case REGION_HOENN:  return StringCompareN(place, sHoenn, 5) == 0;
    case REGION_JOHTO:  return StringCompareN(place, sJohto, 5) == 0;
    case REGION_KANTO:  return StringCompareN(place, sKanto, 5) == 0 || StringCompareN(place, sSevii, 5) == 0;
    case REGION_SINNOH: return StringCompareN(place, sSinnoh, 6) == 0;
    default:            return FALSE;
    }
}

bool32 PokenavCallback_Init_Journal(void)
{
    u32 i, pass;
    struct Pokenav_Journal *journal = AllocSubstruct(POKENAV_SUBSTRUCT_JOURNAL, sizeof(struct Pokenav_Journal));
    if (journal == NULL)
        return FALSE;

    journal->count = SE_Journal_Build(journal->entries, JOURNAL_MAX_ENTRIES);
    for (i = 0; i < JOURNAL_SECTION_COUNT; i++)
        journal->sectionCount[i] = 0;
    journal->nextCount = 0;
    // Active entries first, then the completed ones, in the order they were built
    for (i = 0; i < journal->count; i++)
    {
        u32 s = journal->entries[i].section;
        if (journal->entries[i].status != JOURNAL_STATUS_DONE)
            journal->sectionList[s][journal->sectionCount[s]++] = i;
    }
    for (i = 0; i < journal->count; i++)
    {
        u32 s = journal->entries[i].section;
        if (journal->entries[i].status == JOURNAL_STATUS_DONE)
            journal->sectionList[s][journal->sectionCount[s]++] = i;
    }
    // NEXT OBJECTIVE: what the player can do now in the region they're in, then what they can do
    // elsewhere, then routes still waiting for a requirement; each group keeps the build order
    for (pass = 0; pass < 3; pass++)
    {
        for (i = 0; i < journal->count && journal->nextCount < JOURNAL_MAX_NEXT; i++)
        {
            const struct JournalEntry *e = &journal->entries[i];
            u32 group;
            if (!e->isNext)
                continue;
            if (e->status == JOURNAL_STATUS_DISCOVERED)
                group = 2;
            else if (PlaceIsInCurrentRegion(e->place))
                group = 0;
            else
                group = 1;
            if (group == pass)
                journal->nextList[journal->nextCount++] = i;
        }
    }
    journal->view = JOURNAL_VIEW_CARD;
    journal->cardFromList = FALSE;
    journal->nextCursor = 0;
    journal->homeCursor = 0;
    journal->section = 0;
    journal->listCursor = 0;
    journal->listTop = 0;
    journal->callback = HandleJournalInput;
    return TRUE;
}

u32 GetJournalCallback(void)
{
    struct Pokenav_Journal *journal = GetSubstructPtr(POKENAV_SUBSTRUCT_JOURNAL);
    return journal->callback(journal);
}

bool32 OpenJournal(void)
{
    struct Pokenav_Journal *journal = GetSubstructPtr(POKENAV_SUBSTRUCT_JOURNAL);
    journal->loopedTaskId = CreateLoopedTask(LoopedTask_OpenJournal, 1);
    return TRUE;
}

void CreateJournalLoopedTask(s32 idx)
{
    struct Pokenav_Journal *journal = GetSubstructPtr(POKENAV_SUBSTRUCT_JOURNAL);
    journal->loopedTaskId = CreateLoopedTask(sJournalLoopTaskFuncs[idx], 1);
}

bool32 IsJournalLoopedTaskActive(void)
{
    struct Pokenav_Journal *journal = GetSubstructPtr(POKENAV_SUBSTRUCT_JOURNAL);
    return IsLoopedTaskActive(journal->loopedTaskId);
}

// The PokéNav calls free2 before free1
void FreeJournalSubstruct1(void)
{
}

void FreeJournalSubstruct2(void)
{
    struct Pokenav_Journal *journal = GetSubstructPtr(POKENAV_SUBSTRUCT_JOURNAL);
    RemoveWindow(journal->winId);
    UnsetBgTilemapBuffer(1);
    FreePokenavSubstruct(POKENAV_SUBSTRUCT_JOURNAL);
}

static u32 Journal_ReturnToMainMenu(struct Pokenav_Journal *journal)
{
    return POKENAV_MAIN_MENU_CURSOR_ON_JOURNAL;
}

static void OpenCard(struct Pokenav_Journal *journal, u32 entry, bool32 fromList)
{
    journal->view = JOURNAL_VIEW_CARD;
    journal->cardEntry = entry;
    journal->cardFromList = fromList;
}

static u32 HandleJournalInput(struct Pokenav_Journal *journal)
{
    bool32 redraw = FALSE;

    switch (journal->view)
    {
    case JOURNAL_VIEW_CARD:
        if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            journal->view = journal->cardFromList ? JOURNAL_VIEW_LIST : JOURNAL_VIEW_HOME;
            redraw = TRUE;
        }
        else if (!journal->cardFromList && journal->nextCount > 1 && JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
        {
            PlaySE(SE_SELECT);
            if (JOY_NEW(DPAD_RIGHT))
                journal->nextCursor = (journal->nextCursor + 1) % journal->nextCount;
            else
                journal->nextCursor = (journal->nextCursor + journal->nextCount - 1) % journal->nextCount;
            redraw = TRUE;
        }
        break;
    case JOURNAL_VIEW_HOME:
        if (JOY_NEW(B_BUTTON))
        {
            journal->callback = Journal_ReturnToMainMenu;
            return JOURNAL_FUNC_EXIT;
        }
        if (JOY_REPEAT(DPAD_UP))
        {
            PlaySE(SE_SELECT);
            journal->homeCursor = (journal->homeCursor + JOURNAL_HOME_ITEMS - 1) % JOURNAL_HOME_ITEMS;
            redraw = TRUE;
        }
        else if (JOY_REPEAT(DPAD_DOWN))
        {
            PlaySE(SE_SELECT);
            journal->homeCursor = (journal->homeCursor + 1) % JOURNAL_HOME_ITEMS;
            redraw = TRUE;
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (journal->homeCursor == 0)
            {
                journal->view = JOURNAL_VIEW_CARD;
                journal->cardFromList = FALSE;
            }
            else
            {
                journal->section = journal->homeCursor - 1;
                journal->listCursor = 0;
                journal->listTop = 0;
                journal->view = JOURNAL_VIEW_LIST;
            }
            redraw = TRUE;
        }
        break;
    case JOURNAL_VIEW_LIST:
    {
        u32 n = journal->sectionCount[journal->section];
        if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            journal->view = JOURNAL_VIEW_HOME;
            redraw = TRUE;
        }
        else if (n != 0 && JOY_REPEAT(DPAD_UP) && journal->listCursor > 0)
        {
            PlaySE(SE_SELECT);
            journal->listCursor--;
            redraw = TRUE;
        }
        else if (n != 0 && JOY_REPEAT(DPAD_DOWN) && journal->listCursor + 1 < n)
        {
            PlaySE(SE_SELECT);
            journal->listCursor++;
            redraw = TRUE;
        }
        else if (n != 0 && JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            OpenCard(journal, journal->sectionList[journal->section][journal->listCursor], TRUE);
            redraw = TRUE;
        }
        if (journal->listCursor < journal->listTop)
            journal->listTop = journal->listCursor;
        if (journal->listCursor >= journal->listTop + LIST_ROWS)
            journal->listTop = journal->listCursor - LIST_ROWS + 1;
        break;
    }
    }

    if (redraw)
        DrawJournal(journal);
    return JOURNAL_FUNC_NONE;
}

static u32 LoopedTask_OpenJournal(s32 state)
{
    struct Pokenav_Journal *journal = GetSubstructPtr(POKENAV_SUBSTRUCT_JOURNAL);
    switch (state)
    {
    case 0:
        InitBgTemplates(&sJournalBgTemplate, 1);
        SetBgTilemapBuffer(1, journal->tilemap);
        FillBgTilemapBufferRect_Palette0(1, 0, 0, 0, 32, 32);
        LoadPalette(gStandardMenuPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        journal->winId = AddWindow(&sJournalWindowTemplate);
        PutWindowTilemap(journal->winId);
        DrawJournal(journal);
        CopyBgTilemapBufferToVram(1);
        return LT_INC_AND_PAUSE;
    case 1:
        if (FreeTempTileDataBuffersIfPossible())
            return LT_PAUSE;
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        ShowBg(1);
        HideBg(2);
        PrintHelpBarText(HELPBAR_JOURNAL);
        PokenavFadeScreen(POKENAV_FADE_FROM_BLACK);
        LoadLeftHeaderGfxForIndex(POKENAV_GFX_JOURNAL_MENU);
        ShowLeftHeaderGfx(POKENAV_GFX_JOURNAL_MENU, TRUE, FALSE);
        return LT_INC_AND_PAUSE;
    case 2:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        if (AreLeftHeaderSpritesMoving())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_JournalExit(s32 state)
{
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        PokenavFadeScreen(POKENAV_FADE_TO_BLACK);
        SlideMenuHeaderDown();
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        if (MainMenuLoopedTaskIsBusy())
            return LT_PAUSE;
        SetLeftHeaderSpritesInvisibility();
        break;
    }
    return LT_FINISH;
}

// Prints text with '\n' line breaks, one line every 16 pixels
static void PrintLines(u32 winId, const u8 *text, u32 x, u32 y, const u8 *color)
{
    AddTextPrinterParameterized4(winId, FONT_NORMAL, x, y, 0, 3, color, TEXT_SKIP_DRAW, text);
}

static void PrintRight(u32 winId, const u8 *text, u32 y, const u8 *color)
{
    PrintLines(winId, text, 224 - 6 - GetStringWidth(FONT_NORMAL, text, 0), y, color);
}

static void PrintCounter(u32 winId, const struct JournalEntry *entry, u32 y)
{
    u8 *str = ConvertIntToDecimalStringN(gStringVar1, entry->progress, STR_CONV_MODE_LEFT_ALIGN, 2);
    *str++ = CHAR_SLASH;
    ConvertIntToDecimalStringN(str, entry->total, STR_CONV_MODE_LEFT_ALIGN, 2);
    PrintRight(winId, gStringVar1, y, sColor_Normal);
}

static void DrawCard(struct Pokenav_Journal *journal)
{
    u32 win = journal->winId;
    const struct JournalEntry *entry;
    u8 *str;

    if (!journal->cardFromList)
    {
        if (journal->nextCount == 0)
        {
            PrintLines(win, sText_NextObjective, 4, 0, sColor_Title);
            PrintLines(win, sText_NoEntries, 4, 40, sColor_Normal);
            return;
        }
        entry = &journal->entries[journal->nextList[journal->nextCursor]];
        PrintLines(win, sText_NextObjective, 4, 0, sColor_Title);
        if (journal->nextCount > 1)
        {
            str = StringCopy(gStringVar1, COMPOUND_STRING("{DPAD_LEFTRIGHT} "));
            str = ConvertIntToDecimalStringN(str, journal->nextCursor + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
            *str++ = CHAR_SLASH;
            ConvertIntToDecimalStringN(str, journal->nextCount, STR_CONV_MODE_LEFT_ALIGN, 1);
            PrintLines(win, gStringVar1, 224 - 6 - GetStringWidth(FONT_NORMAL, gStringVar1, 0), 0, sColor_Normal);
        }
    }
    else
    {
        entry = &journal->entries[journal->cardEntry];
        PrintLines(win, entry->title, 4, 0, sColor_Title);
        if (entry->status == JOURNAL_STATUS_DONE)
            PrintRight(win, sText_Done, 0, sColor_Done);
        else if (entry->status == JOURNAL_STATUS_DISCOVERED)
            PrintRight(win, sText_Discovered, 0, sColor_Place);
        else if (entry->section == JOURNAL_SECTION_ACTIVITIES)
            PrintRight(win, sText_Available, 0, sColor_Title);
        else if (entry->total != 0)
            PrintCounter(win, entry, 0);
    }
    if (entry->place != NULL)
        PrintLines(win, entry->place, 4, 16, sColor_Place);
    if (entry->text != NULL)
    {
        StringExpandPlaceholders(gStringVar4, entry->text);
        PrintLines(win, gStringVar4, 4, 40, (entry->status == JOURNAL_STATUS_DONE && journal->cardFromList) ? sColor_Done : sColor_Normal);
    }
}

static void DrawHome(struct Pokenav_Journal *journal)
{
    u32 win = journal->winId;
    u32 i, y;

    PrintLines(win, sText_TravelJournal, 4, 0, sColor_Title);
    for (i = 0; i < JOURNAL_HOME_ITEMS; i++)
    {
        y = 22 + i * 16;
        if (i == journal->homeCursor)
            PrintLines(win, COMPOUND_STRING("▶"), 4, y, sColor_Normal);
        PrintLines(win, i == 0 ? sText_NextObjective : sSectionNames[i - 1], 14, y, sColor_Normal);
        if (i != 0)
        {
            u32 s = i - 1, active = 0, j;
            for (j = 0; j < journal->sectionCount[s]; j++)
                if (journal->entries[journal->sectionList[s][j]].status != JOURNAL_STATUS_DONE)
                    active++;
            ConvertIntToDecimalStringN(gStringVar1, active, STR_CONV_MODE_LEFT_ALIGN, 2);
            PrintLines(win, gStringVar1, 224 - 6 - GetStringWidth(FONT_NORMAL, gStringVar1, 0), y, sColor_Normal);
        }
    }
}

static void DrawList(struct Pokenav_Journal *journal)
{
    u32 win = journal->winId;
    u32 s = journal->section;
    u32 n = journal->sectionCount[s];
    u32 i;

    PrintLines(win, sSectionNames[s], 4, 0, sColor_Title);
    if (n == 0)
    {
        PrintLines(win, sText_NoEntries, 14, 24, sColor_Normal);
        return;
    }
    for (i = 0; i < LIST_ROWS && journal->listTop + i < n; i++)
    {
        u32 idx = journal->listTop + i;
        const struct JournalEntry *entry = &journal->entries[journal->sectionList[s][idx]];
        u32 y = 20 + i * 16;
        if (idx == journal->listCursor)
            PrintLines(win, COMPOUND_STRING("▶"), 4, y, sColor_Normal);
        PrintLines(win, entry->title, 14, y, entry->status == JOURNAL_STATUS_DONE ? sColor_Done : sColor_Normal);
        if (entry->status == JOURNAL_STATUS_DONE)
            PrintRight(win, sText_Done, y, sColor_Done);
        else if (entry->status == JOURNAL_STATUS_DISCOVERED)
            PrintRight(win, sText_Locked, y, sColor_Place);
        else if (entry->total != 0)
            PrintCounter(win, entry, y);
    }
    if (journal->listTop > 0)
        PrintLines(win, COMPOUND_STRING("{UP_ARROW}"), 160, 0, sColor_Normal);
    if (journal->listTop + LIST_ROWS < n)
        PrintLines(win, COMPOUND_STRING("{DOWN_ARROW}"), 108, 104, sColor_Normal);
}

static void DrawJournal(struct Pokenav_Journal *journal)
{
    FillWindowPixelBuffer(journal->winId, PIXEL_FILL(TEXT_COLOR_WHITE));
    switch (journal->view)
    {
    case JOURNAL_VIEW_CARD:
        DrawCard(journal);
        break;
    case JOURNAL_VIEW_HOME:
        DrawHome(journal);
        break;
    case JOURNAL_VIEW_LIST:
        DrawList(journal);
        break;
    }
    CopyWindowToVram(journal->winId, COPYWIN_FULL);
}
