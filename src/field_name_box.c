#include "global.h"
#include "main.h"
#include "menu.h"
#include "bg.h"
#include "window.h"
#include "text.h"
#include "string_util.h"
#include "international_string_util.h"
#include "script_menu.h"
#include "field_message_box.h"
#include "graphics.h"
#include "script.h"
#include "field_name_box.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "match_call.h"
#include "malloc.h"
#include "data.h"
#include "pokemon.h"
#include "strings.h"
#include "battle_setup.h"
#include "battle_pyramid.h"
#include "battle_frontier.h"
#include "trainer_hill.h"
#include "trainer_see.h"
#include "constants/speaker_names.h"
#include "constants/event_objects.h"
#include "constants/script_commands.h"
#include "constants/trainer_types.h"
#include "constants/trainers.h"
#include "constants/opponents.h"
#include "constants/species.h"

EWRAM_DATA u8 gSeSpeakerNameBuffers[SE_SPEAKER_INLINE_COUNT][SE_SPEAKER_NAME_LENGTH + 1] = {0};
EWRAM_DATA bool8 gSeSpeakerFromScript = FALSE;

#include "data/speaker_names.h"

static EWRAM_INIT u8 sNameboxWindowId = WINDOW_NONE;
EWRAM_DATA const u8 *gSpeakerName = NULL;

static const u32 sNameBoxDefaultGfx[] = INCGFX_U32("graphics/text_window/name_box.png", ".4bpp");
static const u32 sNameBoxPokenavGfx[] = INCGFX_U32("graphics/pokenav/name_box.png", ".4bpp");

static void DestroyNameboxFrame(void);
static void WindowFunc_DrawNamebox(u32, u32, u32, u32, u32, u32, u32);
static void WindowFunc_ClearNamebox(u8, u8, u8, u8, u8, u8);

void PrepareNamebox(u32 tileNum)
{
    u8 *strbuf = AllocZeroed(32 * sizeof(u8));
    if (FlagGet(OW_FLAG_SUPPRESS_NAME_BOX) || !gSpeakerName || !strbuf)
    {
        // Re-check again in case anything but !strbuf is TRUE.
        if (strbuf)
            Free(strbuf);

        DestroyNamebox();
        RedrawDialogueFrame();
        return;
    }

    StringExpandPlaceholders(strbuf, gSpeakerName);

    u32 fontId = FONT_SMALL;
    u32 winWidth = OW_NAME_BOX_DEFAULT_WIDTH;

    if (OW_NAME_BOX_USE_DYNAMIC_WIDTH)
    {
        winWidth = ConvertPixelWidthToTileWidth(GetStringWidth(fontId, strbuf, -1));
        if (winWidth > OW_NAME_BOX_DEFAULT_WIDTH)
            winWidth = OW_NAME_BOX_DEFAULT_WIDTH;
    }

    if (sNameboxWindowId != WINDOW_NONE)
    {
        DestroyNameboxFrame();
        RedrawDialogueFrame();
    }

    bool32 matchCall = IsMatchCallTaskActive();

    struct WindowTemplate template =
    {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 13,
        .width = winWidth,
        .height = OW_NAME_BOX_DEFAULT_HEIGHT,
        .paletteNum = matchCall ? 14 : DLG_WINDOW_PALETTE_NUM,
        .baseBlock = tileNum,
    };

    sNameboxWindowId = AddWindow(&template);
    if (sNameboxWindowId == WINDOW_NONE)
    {
        Free(strbuf);
        return;
    }
    FillNamebox();

    u8 colors[3] = {TEXT_COLOR_TRANSPARENT, OW_NAME_BOX_FOREGROUND_COLOR, OW_NAME_BOX_SHADOW_COLOR};
    int strX = GetStringCenterAlignXOffset(fontId, strbuf, (winWidth * 8));
    if (matchCall)
    {
        colors[1] = 1;
        colors[2] = 0;
    }

    union TextColor savedTextColors = SaveTextColors();
    AddTextPrinterParameterized3(sNameboxWindowId, fontId, strX, 0, colors, TEXT_SKIP_DRAW, strbuf);
    RestoreTextColors(savedTextColors);
    Free(strbuf);
}

u32 GetNameboxWindowId(void)
{
    return sNameboxWindowId;
}

void ResetNameboxData(void)
{
    sNameboxWindowId = WINDOW_NONE;
    gSpeakerName = NULL;
}

static void DestroyNameboxFrame(void)
{
    ClearNamebox(sNameboxWindowId, FALSE);
    ClearWindowTilemap(sNameboxWindowId);
    RemoveWindow(sNameboxWindowId);
}

void DestroyNamebox(void)
{
    if (sNameboxWindowId == WINDOW_NONE)
        return;

    DestroyNameboxFrame();
    ResetNameboxData();
}

u32 GetNameboxWidth(void)
{
    return gWindows[sNameboxWindowId].window.width;
}

static const u32 *GetNameboxGraphics(void)
{
    if (IsMatchCallTaskActive())
        return sNameBoxPokenavGfx;
    else
        return sNameBoxDefaultGfx;
}

void FillNamebox(void)
{
    u32 winSize = GetNameboxWidth();
    const u32 *gfx = GetNameboxGraphics();

    for (u32 i = 0; i < winSize; i++)
    {
        #define TILE(x) (8 * x)
        CopyToWindowPixelBuffer(sNameboxWindowId, &gfx[TILE(1)], TILE_SIZE_4BPP, i);
        CopyToWindowPixelBuffer(sNameboxWindowId, &gfx[TILE(4)], TILE_SIZE_4BPP, i + winSize);
        #undef TILE
    }
}

void DrawNamebox(u32 windowId, u32 tileNum, bool32 copyToVram)
{
    // manual instead of using CallWindowFunction for extra tileNum param
    struct WindowTemplate *w = &gWindows[windowId].window;
    u32 size = TILE_OFFSET_4BPP(NAME_BOX_BASE_TILES_TOTAL);

    LoadBgTiles(GetWindowAttribute(sNameboxWindowId, WINDOW_BG), GetNameboxGraphics(), size, tileNum);
    WindowFunc_DrawNamebox(w->bg, w->tilemapLeft, w->tilemapTop, w->width, w->height, w->paletteNum, tileNum);
    PutWindowTilemap(windowId);
    if (copyToVram == TRUE)
        CopyWindowToVram(windowId, COPYWIN_FULL);
}

void ClearNamebox(u32 windowId, bool32 copyToVram)
{
    CallWindowFunction(windowId, WindowFunc_ClearNamebox);
    ClearWindowTilemap(windowId);
    if (copyToVram == TRUE)
        CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void WindowFunc_DrawNamebox(u32 bg, u32 L, u32 T, u32 w, u32 h, u32 p, u32 tileNum)
{
    // left-most
    FillBgTilemapBufferRect(bg, tileNum,     L - 1, T,     1, 1, p);
    FillBgTilemapBufferRect(bg, tileNum + 3, L - 1, T + 1, 1, 1, p);

    // right-most
    FillBgTilemapBufferRect(bg, tileNum + 2, L + w, T,     1, 1, p);
    FillBgTilemapBufferRect(bg, tileNum + 5, L + w, T + 1, 1, 1, p);
}

static void WindowFunc_ClearNamebox(u8 bg, u8 L, u8 T, u8 w, u8 h, u8 p)
{
    FillBgTilemapBufferRect(bg, 0, L - 1, T, w + 2, h, 0); // palette doesn't matter
}

void SetSpeaker(struct ScriptContext *ctx)
{
    u32 arg = ScriptReadWord(ctx);
    const u8 *speaker = NULL;

    if (arg < SP_NAME_COUNT)
        speaker = gSpeakerNamesTable[arg];
    else if (arg >= ROM_START && arg < ROM_END)
        speaker = (const u8 *)arg;

    gSpeakerName = speaker;
    gSeSpeakerFromScript = (speaker != NULL);
}

// useful for other context e.g. match call
void TrySpawnAndShowNamebox(const u8 *speaker, u32 tileNum)
{
    gSpeakerName = speaker;
    if (sNameboxWindowId != WINDOW_NONE && gSpeakerName == NULL)
    {
        ClearNamebox(sNameboxWindowId, TRUE);
        DestroyNamebox();
        RedrawDialogueFrame();
        return;
    }
    else if (gSpeakerName == NULL)
    {
        return;
    }

    PrepareNamebox(tileNum);
    if (sNameboxWindowId != WINDOW_NONE)
        DrawNamebox(sNameboxWindowId, tileNum - NAME_BOX_BASE_TILES_TOTAL, TRUE);
}

bool32 IsSpeakerBuffered(const u8 *str)
{
    if (str[0] == EXT_CTRL_CODE_BEGIN
     && str[1] == EXT_CTRL_CODE_SPEAKER
     && str[2] < SP_NAME_COUNT)
    {
        gSpeakerName = gSpeakerNamesTable[str[2]];
    }

    u32 res = FALSE;
    if (gSpeakerName)
        res = TRUE;

    return res;
}

// Super Emerald: the dialogue used to name the speaker inline, as
// "{TEXT_COLORS x y z}Name:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} text".
// Move the prefix into the namebox. When a speaker changes mid-page, start a
// new page so the box always names the speaker of the visible dialogue.
static bool32 SE_IsDefaultTextColors(const u8 *s)
{
    return s[0] == EXT_CTRL_CODE_BEGIN && s[1] == EXT_CTRL_CODE_TEXT_COLORS
        && s[2] == TEXT_COLOR_DARK_GRAY && s[3] == TEXT_COLOR_LIGHT_GRAY && s[4] == TEXT_COLOR_WHITE;
}

static bool32 SE_TryCutSpeakerPrefix(u8 *str, u32 pos, u32 *nameCount)
{
    u32 q = pos, nameStart, nameEnd, end, len, i, slot;

    // skip font and similar codes in front of the name
    while (str[q] == EXT_CTRL_CODE_BEGIN && str[q + 1] != EXT_CTRL_CODE_TEXT_COLORS && str[q + 1] != EXT_CTRL_CODE_SPEAKER)
        q += 1 + max(1, GetExtCtrlCodeLength(str[q + 1]));
    if (str[q] != EXT_CTRL_CODE_BEGIN || str[q + 1] != EXT_CTRL_CODE_TEXT_COLORS)
        return 0;
    nameStart = q + 5;
    for (nameEnd = nameStart; nameEnd < nameStart + SE_SPEAKER_NAME_LENGTH; nameEnd++)
    {
        u8 c = str[nameEnd];
        if (c == CHAR_COLON || c == EOS || c == EXT_CTRL_CODE_BEGIN || c == CHAR_NEWLINE
         || c == CHAR_PROMPT_CLEAR || c == CHAR_PROMPT_SCROLL)
            break;
    }
    if (str[nameEnd] != CHAR_COLON || nameEnd == nameStart || !SE_IsDefaultTextColors(&str[nameEnd + 1]))
        return 0;
    end = nameEnd + 6;
    if (str[end] == CHAR_SPACE)
        end++;

    len = nameEnd - nameStart;
    for (slot = 0; slot < *nameCount; slot++)
    {
        const u8 *name = gSeSpeakerNameBuffers[slot];
        for (i = 0; i < len && name[i] == str[nameStart + i]; i++)
            ;
        if (i == len && name[i] == EOS)
            break;
    }

    if (slot == *nameCount)
    {
        if (slot == SE_SPEAKER_INLINE_COUNT)
            return FALSE;
        for (i = 0; i < len; i++)
            gSeSpeakerNameBuffers[slot][i] = str[nameStart + i];
        gSeSpeakerNameBuffers[slot][len] = EOS;
        ++*nameCount;
    }

    // [q, end) becomes {SPEAKER slot}
    str[q] = EXT_CTRL_CODE_BEGIN;
    str[q + 1] = EXT_CTRL_CODE_SPEAKER;
    str[q + 2] = SP_NAME_SE_INLINE_0 + slot;
    i = q + 3;
    while (str[end] != EOS)
        str[i++] = str[end++];
    str[i] = EOS;
    return TRUE;
}

void SE_MoveSpeakerNamesToNamebox(u8 *str)
{
    u32 i, nameCount = 0;

    if (!gSeSpeakerFromScript)
        gSpeakerName = NULL;
    gSeSpeakerFromScript = FALSE;

    bool32 atLineStart = TRUE;
    for (i = 0; str[i] != EOS; i++)
    {
        if (atLineStart && SE_TryCutSpeakerPrefix(str, i, &nameCount) && i != 0)
            str[i - 1] = CHAR_PROMPT_CLEAR;

        atLineStart = str[i] == CHAR_NEWLINE || str[i] == CHAR_PROMPT_SCROLL || str[i] == CHAR_PROMPT_CLEAR;
        if (str[i] == EXT_CTRL_CODE_BEGIN)
            i += max(1, GetExtCtrlCodeLength(str[i + 1]));
    }
}

static EWRAM_DATA u8 sSeDefaultSpeakerName[SE_SPEAKER_NAME_LENGTH + 1] = {0};

static const u8 sText_RoleBoy[] = _("Boy");
static const u8 sText_RoleGirl[] = _("Girl");
static const u8 sText_RoleMan[] = _("Man");
static const u8 sText_RoleWoman[] = _("Woman");
static const u8 sText_RoleOldMan[] = _("Old Man");
static const u8 sText_RoleOldWoman[] = _("Old Woman");
static const u8 sText_RoleNurse[] = _("Nurse");
static const u8 sText_RoleClerk[] = _("Clerk");
static const u8 sText_RoleCook[] = _("Cook");
static const u8 sText_RoleFatMan[] = _("Man");
static const u8 sText_RoleBaldingMan[] = _("Man");
static const u8 sText_RoleGameBoyKid[] = _("Boy");
static const u8 sText_RoleWorker[] = _("Worker");
static const u8 sText_RoleScientist[] = _("Scientist");
static const u8 sText_RolePoliceman[] = _("Policeman");
static const u8 sText_RoleCaptain[] = _("Captain");
static const u8 sText_RoleReceptionist[] = _("Receptionist");
static const u8 sText_RoleDeliveryman[] = _("Deliveryman");
static const u8 sText_RoleLittleBoy[] = _("Boy");
static const u8 sText_RoleLittleGirl[] = _("Girl");
static const u8 sText_RoleReporter[] = _("Reporter");
static const u8 sText_RoleArtist[] = _("Artist");
static const u8 sText_RoleGymGuy[] = _("Gym Guy");
static const u8 sText_RoleAttendant[] = _("Attendant");
static const u8 sText_RoleWaiter[] = _("Waiter");
static const u8 sText_RoleWaitress[] = _("Waitress");
static const u8 sText_RoleClown[] = _("Clown");
static const u8 sText_RoleMaid[] = _("Maid");
static const u8 sText_RolePokefan[] = _("PokéFan");
static const u8 sText_RoleTuber[] = _("Tuber");
static const u8 sText_RoleBeauty[] = _("Beauty");
static const u8 sText_RoleLady[] = _("Lady");
static const u8 sText_RoleDreamer[] = _("Dreamer");
static const u8 sText_NameProfBirch[] = _("Prof. Birch");
static const u8 sText_NameProfOak[] = _("Prof. Oak");
static const u8 sText_NameProfElm[] = _("Prof. Elm");
static const u8 sText_NameProfRowan[] = _("Prof. Rowan");
static const u8 sText_NameMay[] = _("May");
static const u8 sText_NameBrendan[] = _("Brendan");
static const u8 sText_NameWally[] = _("Wally");
static const u8 sText_NameSteven[] = _("Steven");
static const u8 sText_NameScott[] = _("Scott");
static const u8 sText_NameArchie[] = _("Archie");
static const u8 sText_NameMaxie[] = _("Maxie");
static const u8 sText_NameRed[] = _("Red");
static const u8 sText_NameLeaf[] = _("Leaf");

static bool32 SE_StringStartsWith(const u8 *str, const u8 *prefix)
{
    u32 i;

    for (i = 0; prefix[i] != EOS; i++)
    {
        if (str[i] != prefix[i])
            return FALSE;
    }
    return TRUE;
}

static bool32 SE_StringContains(const u8 *str, const u8 *needle)
{
    u32 i, j;

    for (i = 0; str[i] != EOS; i++)
    {
        for (j = 0; needle[j] != EOS && str[i + j] == needle[j]; j++)
            ;
        if (needle[j] == EOS)
            return TRUE;
    }
    return FALSE;
}

static bool32 SE_IsSystemFieldMessage(const u8 *str)
{
    static const u8 sObtained[] = _("Obtained ");
    static const u8 sBagFull[] = _("The Bag is full");
    static const u8 sTooBad[] = _("Too bad");
    static const u8 sFound[] = _(" found ");
    static const u8 sPut[] = _(" put ");
    static const u8 sTransferred[] = _(" was transferred");
    u32 nameLen = 0;

    if (str == NULL || str[0] == EOS)
        return TRUE;
    if (SE_StringStartsWith(str, sObtained)
     || SE_StringStartsWith(str, sBagFull)
     || SE_StringStartsWith(str, sTooBad)
     || SE_StringContains(str, sTransferred))
        return TRUE;

    while (gSaveBlock2Ptr->playerName[nameLen] != EOS)
        nameLen++;
    if (nameLen != 0 && SE_StringStartsWith(str, gSaveBlock2Ptr->playerName)
     && (SE_StringContains(str, sFound) || SE_StringContains(str, sPut)))
        return TRUE;

    return FALSE;
}

static u16 SE_ReadTrainerIdFromScript(const u8 *script, bool32 trainerObject)
{
    u32 i;
    u32 limit = trainerObject ? 128 : 64;

    if (script == NULL)
        return TRAINER_NONE;

    for (i = 0; i < limit; i++)
    {
        if (script[i] == SCR_OP_END || script[i] == SCR_OP_RETURN)
            break;
        if (script[i] == SCR_OP_TRAINERBATTLE)
        {
            u16 trainerId = script[i + 3] | (script[i + 4] << 8);
            if (trainerId != TRAINER_NONE && trainerId < TRAINERS_COUNT)
                return trainerId;
            return TRAINER_NONE;
        }
        if (!trainerObject && (script[i] == SCR_OP_GOTO || script[i] == SCR_OP_CALL))
            break;
    }
    return TRAINER_NONE;
}

static const u8 *SE_CopySpeakerName(const u8 *src)
{
    u32 i;

    if (src == NULL)
        return NULL;
    for (i = 0; i < SE_SPEAKER_NAME_LENGTH && src[i] != EOS; i++)
        sSeDefaultSpeakerName[i] = src[i];
    sSeDefaultSpeakerName[i] = EOS;
    if (sSeDefaultSpeakerName[0] == EOS)
        return NULL;
    return sSeDefaultSpeakerName;
}

static const u8 *SE_GetPokemonSpeakerName(u16 graphicsId)
{
    enum Species species = SPECIES_NONE;

    if (graphicsId & OBJ_EVENT_MON)
        species = graphicsId & OBJ_EVENT_MON_SPECIES_MASK;

    switch (graphicsId)
    {
    case OBJ_EVENT_GFX_ZIGZAGOON_1:
    case OBJ_EVENT_GFX_ZIGZAGOON_2:
        species = SPECIES_ZIGZAGOON;
        break;
    case OBJ_EVENT_GFX_PIKACHU:
    case OBJ_EVENT_GFX_PIKACHU_FRLG:
        species = SPECIES_PIKACHU;
        break;
    case OBJ_EVENT_GFX_AZUMARILL:
        species = SPECIES_AZUMARILL;
        break;
    case OBJ_EVENT_GFX_WINGULL:
        species = SPECIES_WINGULL;
        break;
    case OBJ_EVENT_GFX_AZURILL:
        species = SPECIES_AZURILL;
        break;
    case OBJ_EVENT_GFX_POOCHYENA:
        species = SPECIES_POOCHYENA;
        break;
    case OBJ_EVENT_GFX_KIRLIA:
        species = SPECIES_KIRLIA;
        break;
    case OBJ_EVENT_GFX_DUSCLOPS:
        species = SPECIES_DUSCLOPS;
        break;
    case OBJ_EVENT_GFX_SKITTY:
        species = SPECIES_SKITTY;
        break;
    case OBJ_EVENT_GFX_KECLEON:
        species = SPECIES_KECLEON;
        break;
    case OBJ_EVENT_GFX_SUDOWOODO:
        species = SPECIES_SUDOWOODO;
        break;
    case OBJ_EVENT_GFX_MEW:
        species = SPECIES_MEW;
        break;
    case OBJ_EVENT_GFX_LATIAS:
        species = SPECIES_LATIAS;
        break;
    case OBJ_EVENT_GFX_LATIOS:
        species = SPECIES_LATIOS;
        break;
    case OBJ_EVENT_GFX_KYOGRE_FRONT:
    case OBJ_EVENT_GFX_KYOGRE_ASLEEP:
    case OBJ_EVENT_GFX_KYOGRE_SIDE:
        species = SPECIES_KYOGRE;
        break;
    case OBJ_EVENT_GFX_GROUDON_FRONT:
    case OBJ_EVENT_GFX_GROUDON_ASLEEP:
    case OBJ_EVENT_GFX_GROUDON_SIDE:
        species = SPECIES_GROUDON;
        break;
    case OBJ_EVENT_GFX_RAYQUAZA:
    case OBJ_EVENT_GFX_RAYQUAZA_STILL:
        species = SPECIES_RAYQUAZA;
        break;
    case OBJ_EVENT_GFX_REGIROCK:
        species = SPECIES_REGIROCK;
        break;
    case OBJ_EVENT_GFX_REGICE:
        species = SPECIES_REGICE;
        break;
    case OBJ_EVENT_GFX_REGISTEEL:
        species = SPECIES_REGISTEEL;
        break;
    case OBJ_EVENT_GFX_DEOXYS:
    case OBJ_EVENT_GFX_DEOXYS_TRIANGLE:
    case OBJ_EVENT_GFX_DEOXYS_D:
    case OBJ_EVENT_GFX_DEOXYS_A:
    case OBJ_EVENT_GFX_DEOXYS_N:
        species = SPECIES_DEOXYS;
        break;
    case OBJ_EVENT_GFX_LUGIA:
        species = SPECIES_LUGIA;
        break;
    case OBJ_EVENT_GFX_HOOH:
        species = SPECIES_HO_OH;
        break;
    case OBJ_EVENT_GFX_SNORLAX:
    case OBJ_EVENT_GFX_SLEEPING_SNORLAX_HNS:
        species = SPECIES_SNORLAX;
        break;
    case OBJ_EVENT_GFX_SPEAROW:
        species = SPECIES_SPEAROW;
        break;
    case OBJ_EVENT_GFX_CUBONE:
        species = SPECIES_CUBONE;
        break;
    case OBJ_EVENT_GFX_POLIWRATH:
        species = SPECIES_POLIWRATH;
        break;
    case OBJ_EVENT_GFX_CLEFAIRY:
        species = SPECIES_CLEFAIRY;
        break;
    case OBJ_EVENT_GFX_PIDGEOT:
        species = SPECIES_PIDGEOT;
        break;
    case OBJ_EVENT_GFX_JIGGLYPUFF:
        species = SPECIES_JIGGLYPUFF;
        break;
    case OBJ_EVENT_GFX_PIDGEY:
        species = SPECIES_PIDGEY;
        break;
    case OBJ_EVENT_GFX_CHANSEY:
        species = SPECIES_CHANSEY;
        break;
    case OBJ_EVENT_GFX_OMANYTE:
        species = SPECIES_OMANYTE;
        break;
    case OBJ_EVENT_GFX_KANGASKHAN:
        species = SPECIES_KANGASKHAN;
        break;
    case OBJ_EVENT_GFX_PSYDUCK:
        species = SPECIES_PSYDUCK;
        break;
    case OBJ_EVENT_GFX_NIDORAN_F:
        species = SPECIES_NIDORAN_F;
        break;
    case OBJ_EVENT_GFX_NIDORAN_M:
        species = SPECIES_NIDORAN_M;
        break;
    case OBJ_EVENT_GFX_NIDORINO:
        species = SPECIES_NIDORINO;
        break;
    case OBJ_EVENT_GFX_MEOWTH:
        species = SPECIES_MEOWTH;
        break;
    case OBJ_EVENT_GFX_SEEL:
        species = SPECIES_SEEL;
        break;
    case OBJ_EVENT_GFX_VOLTORB:
        species = SPECIES_VOLTORB;
        break;
    case OBJ_EVENT_GFX_SLOWPOKE:
    case OBJ_EVENT_GFX_NO_TAIL_SLOWPOKE_HNS:
        species = SPECIES_SLOWPOKE;
        break;
    case OBJ_EVENT_GFX_SLOWBRO:
        species = SPECIES_SLOWBRO;
        break;
    case OBJ_EVENT_GFX_MACHOP:
        species = SPECIES_MACHOP;
        break;
    case OBJ_EVENT_GFX_WIGGLYTUFF:
        species = SPECIES_WIGGLYTUFF;
        break;
    case OBJ_EVENT_GFX_DODUO:
        species = SPECIES_DODUO;
        break;
    case OBJ_EVENT_GFX_FEAROW:
        species = SPECIES_FEAROW;
        break;
    case OBJ_EVENT_GFX_MACHOKE:
        species = SPECIES_MACHOKE;
        break;
    case OBJ_EVENT_GFX_LAPRAS:
    case OBJ_EVENT_GFX_SWIMMING_LAPRAS_HNS:
        species = SPECIES_LAPRAS;
        break;
    case OBJ_EVENT_GFX_ZAPDOS:
        species = SPECIES_ZAPDOS;
        break;
    case OBJ_EVENT_GFX_MOLTRES:
        species = SPECIES_MOLTRES;
        break;
    case OBJ_EVENT_GFX_ARTICUNO:
        species = SPECIES_ARTICUNO;
        break;
    case OBJ_EVENT_GFX_MEWTWO:
        species = SPECIES_MEWTWO;
        break;
    case OBJ_EVENT_GFX_ENTEI:
        species = SPECIES_ENTEI;
        break;
    case OBJ_EVENT_GFX_SUICUNE:
        species = SPECIES_SUICUNE;
        break;
    case OBJ_EVENT_GFX_RAIKOU:
        species = SPECIES_RAIKOU;
        break;
    case OBJ_EVENT_GFX_CELEBI:
        species = SPECIES_CELEBI;
        break;
    case OBJ_EVENT_GFX_KABUTO:
        species = SPECIES_KABUTO;
        break;
    case OBJ_EVENT_GFX_SHINY_GYARADOS_HNS:
        species = SPECIES_GYARADOS;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_ARCEUS:
        species = SPECIES_ARCEUS;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_AZELF:
        species = SPECIES_AZELF;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_BUNEARY:
        species = SPECIES_BUNEARY;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_CLEFAIRY:
        species = SPECIES_CLEFAIRY;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_CRESSELIA:
        species = SPECIES_CRESSELIA;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_DARKRAI:
        species = SPECIES_DARKRAI;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_DIALGA:
        species = SPECIES_DIALGA;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_DRIFLOON:
        species = SPECIES_DRIFLOON;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_GIRATINA_ALTERED:
        species = SPECIES_GIRATINA;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_HAPPINY:
        species = SPECIES_HAPPINY;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_HEATRAN:
        species = SPECIES_HEATRAN;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_MACHOP:
        species = SPECIES_MACHOP;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_MAGIKARP:
        species = SPECIES_MAGIKARP;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_MESPRIT:
        species = SPECIES_MESPRIT;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_PACHIRISU:
        species = SPECIES_PACHIRISU;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_PALKIA:
        species = SPECIES_PALKIA;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_PIKACHU:
        species = SPECIES_PIKACHU;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_PSYDUCK:
        species = SPECIES_PSYDUCK;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_REGIGIGAS:
        species = SPECIES_REGIGIGAS;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_SHAYMIN:
        species = SPECIES_SHAYMIN;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_SHROOMISH:
        species = SPECIES_SHROOMISH;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_SKITTY:
        species = SPECIES_SKITTY;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_TORCHIC:
        species = SPECIES_TORCHIC;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_UXIE:
        species = SPECIES_UXIE;
        break;
    default:
        break;
    }

    if (species != SPECIES_NONE)
        return GetSpeciesName(species);
    return NULL;
}

static const u8 *SE_GetRoleLabelFromGraphics(u16 graphicsId)
{
    switch (graphicsId)
    {
    case OBJ_EVENT_GFX_MOM:
    case OBJ_EVENT_GFX_MOM_FRLG:
    case OBJ_EVENT_GFX_MOM_HNS:
        return gSpeakerNamesTable[SP_NAME_MOM];
    case OBJ_EVENT_GFX_NURSE:
    case OBJ_EVENT_GFX_NURSE_FRLG:
    case OBJ_EVENT_GFX_NURSE_HNS:
    case OBJ_EVENT_GFX_NURSE_CHANSEY_HNS:
    case OBJ_EVENT_GFX_UNION_ROOM_NURSE:
        return sText_RoleNurse;
    case OBJ_EVENT_GFX_MART_EMPLOYEE:
    case OBJ_EVENT_GFX_MART_EMPLOYEE_HNS:
    case OBJ_EVENT_GFX_CLERK:
        return sText_RoleClerk;
    case OBJ_EVENT_GFX_BOY_1:
    case OBJ_EVENT_GFX_BOY_2:
    case OBJ_EVENT_GFX_BOY_3:
    case OBJ_EVENT_GFX_BOY:
    case OBJ_EVENT_GFX_BOY_2_HNS:
        return sText_RoleBoy;
    case OBJ_EVENT_GFX_GIRL_1:
    case OBJ_EVENT_GFX_GIRL_2:
    case OBJ_EVENT_GFX_GIRL_3:
    case OBJ_EVENT_GFX_GIRL_1_HNS:
        return sText_RoleGirl;
    case OBJ_EVENT_GFX_LITTLE_BOY:
    case OBJ_EVENT_GFX_LITTLE_BOY_3:
    case OBJ_EVENT_GFX_LITTLE_BOY_FRLG:
    case OBJ_EVENT_GFX_LITTLE_BOY_HNS:
        return sText_RoleLittleBoy;
    case OBJ_EVENT_GFX_LITTLE_GIRL:
    case OBJ_EVENT_GFX_LITTLE_GIRL_FRLG:
    case OBJ_EVENT_GFX_LITTLE_GIRL_HNS:
        return sText_RoleLittleGirl;
    case OBJ_EVENT_GFX_MAN_1:
    case OBJ_EVENT_GFX_MAN_2:
    case OBJ_EVENT_GFX_MAN_3:
    case OBJ_EVENT_GFX_MAN_4:
    case OBJ_EVENT_GFX_MAN_5:
    case OBJ_EVENT_GFX_MAN:
    case OBJ_EVENT_GFX_MAN_HNS:
        return sText_RoleMan;
    case OBJ_EVENT_GFX_WOMAN_1:
    case OBJ_EVENT_GFX_WOMAN_2:
    case OBJ_EVENT_GFX_WOMAN_3:
    case OBJ_EVENT_GFX_WOMAN_4:
    case OBJ_EVENT_GFX_WOMAN_5:
    case OBJ_EVENT_GFX_WOMAN_1_FRLG:
    case OBJ_EVENT_GFX_WOMAN_2_FRLG:
    case OBJ_EVENT_GFX_WOMAN_3_FRLG:
    case OBJ_EVENT_GFX_WOMAN_1_HNS:
    case OBJ_EVENT_GFX_WOMAN_2_HNS:
    case OBJ_EVENT_GFX_WOMAN_3_HNS:
    case OBJ_EVENT_GFX_ROOFTOP_SALE_WOMAN:
    case OBJ_EVENT_GFX_SINNOH_MIDDLE_AGED_WOMAN:
        return sText_RoleWoman;
    case OBJ_EVENT_GFX_FAT_MAN:
    case OBJ_EVENT_GFX_FAT_MAN_FRLG:
    case OBJ_EVENT_GFX_FAT_MAN_HNS:
    case OBJ_EVENT_GFX_SINNOH_FAT_MAN:
        return sText_RoleFatMan;
    case OBJ_EVENT_GFX_OLD_MAN:
    case OBJ_EVENT_GFX_OLD_MAN_1:
    case OBJ_EVENT_GFX_OLD_MAN_2:
    case OBJ_EVENT_GFX_OLD_MAN_LYING_DOWN:
    case OBJ_EVENT_GFX_OLD_MAN_HNS:
    case OBJ_EVENT_GFX_OLD_MAN_2_HNS:
        return sText_RoleOldMan;
    case OBJ_EVENT_GFX_OLD_WOMAN:
    case OBJ_EVENT_GFX_OLD_WOMAN_FRLG:
    case OBJ_EVENT_GFX_OLD_WOMAN_HNS:
    case OBJ_EVENT_GFX_HOT_SPRINGS_OLD_WOMAN:
        return sText_RoleOldWoman;
    case OBJ_EVENT_GFX_BALDING_MAN:
    case OBJ_EVENT_GFX_BALDING_MAN_HNS:
        return sText_RoleBaldingMan;
    case OBJ_EVENT_GFX_COOK:
    case OBJ_EVENT_GFX_COOK_HNS:
    case OBJ_EVENT_GFX_CHEF:
        return sText_RoleCook;
    case OBJ_EVENT_GFX_GAMEBOY_KID:
    case OBJ_EVENT_GFX_GBA_KID:
    case OBJ_EVENT_GFX_GAMEBOY_KID_HNS:
        return sText_RoleGameBoyKid;
    case OBJ_EVENT_GFX_WORKER_M:
    case OBJ_EVENT_GFX_WORKER_F:
    case OBJ_EVENT_GFX_WORKER_M_HNS:
    case OBJ_EVENT_GFX_WORKER_F_HNS:
    case OBJ_EVENT_GFX_SINNOH_WORKER:
        return sText_RoleWorker;
    case OBJ_EVENT_GFX_SCIENTIST_1:
    case OBJ_EVENT_GFX_SCIENTIST_2:
    case OBJ_EVENT_GFX_SCIENTIST:
    case OBJ_EVENT_GFX_SCIENTIST_M_HNS:
    case OBJ_EVENT_GFX_SCIENTIST_F_HNS:
    case OBJ_EVENT_GFX_SINNOH_SCIENTIST_M:
    case OBJ_EVENT_GFX_SINNOH_SCIENTIST_F:
    case OBJ_EVENT_GFX_DEVON_EMPLOYEE:
        return sText_RoleScientist;
    case OBJ_EVENT_GFX_POLICEMAN:
    case OBJ_EVENT_GFX_OFFICER_HNS:
    case OBJ_EVENT_GFX_SINNOH_POLICEMAN:
        return sText_RolePoliceman;
    case OBJ_EVENT_GFX_CAPTAIN:
    case OBJ_EVENT_GFX_CAPTAIN_HNS:
        return sText_RoleCaptain;
    case OBJ_EVENT_GFX_LINK_RECEPTIONIST:
    case OBJ_EVENT_GFX_CABLE_CLUB_RECEPTIONIST:
    case OBJ_EVENT_GFX_UNION_ROOM_RECEPTIONIST:
    case OBJ_EVENT_GFX_LINK_RECEPTIONIST_HNS:
    case OBJ_EVENT_GFX_SINNOH_RECEPTIONIST:
    case OBJ_EVENT_GFX_SE_RECEPTIONIST_COUNTER:
        return sText_RoleReceptionist;
    case OBJ_EVENT_GFX_MG_DELIVERYMAN:
    case OBJ_EVENT_GFX_MYSTERY_GIFT_MAN:
    case OBJ_EVENT_GFX_MYSTERY_EVENT_DELIVERYMAN_HNS:
        return sText_RoleDeliveryman;
    case OBJ_EVENT_GFX_REPORTER_M:
    case OBJ_EVENT_GFX_REPORTER_F:
        return sText_RoleReporter;
    case OBJ_EVENT_GFX_ARTIST:
    case OBJ_EVENT_GFX_SINNOH_ARTIST:
        return sText_RoleArtist;
    case OBJ_EVENT_GFX_GYM_GUY:
    case OBJ_EVENT_GFX_GYM_GUY_HNS:
        return sText_RoleGymGuy;
    case OBJ_EVENT_GFX_ATTENDANT_F_HNS:
    case OBJ_EVENT_GFX_ATTENDANT_M_HNS:
        return sText_RoleAttendant;
    case OBJ_EVENT_GFX_SINNOH_WAITER:
        return sText_RoleWaiter;
    case OBJ_EVENT_GFX_SINNOH_WAITRESS:
        return sText_RoleWaitress;
    case OBJ_EVENT_GFX_SINNOH_CLOWN:
        return sText_RoleClown;
    case OBJ_EVENT_GFX_SINNOH_MAID:
        return sText_RoleMaid;
    case OBJ_EVENT_GFX_POKEFAN_M:
    case OBJ_EVENT_GFX_POKEFAN_F:
    case OBJ_EVENT_GFX_SINNOH_POKEFAN_M:
    case OBJ_EVENT_GFX_SINNOH_POKEFAN_F:
        return sText_RolePokefan;
    case OBJ_EVENT_GFX_TUBER_M:
    case OBJ_EVENT_GFX_TUBER_F:
    case OBJ_EVENT_GFX_TUBER_M_LAND:
    case OBJ_EVENT_GFX_TUBER_M_WATER:
    case OBJ_EVENT_GFX_TUBER_F_FRLG:
    case OBJ_EVENT_GFX_TUBER_M_HNS:
    case OBJ_EVENT_GFX_TUBER_M_SWIMMING:
        return sText_RoleTuber;
    case OBJ_EVENT_GFX_BEAUTY:
    case OBJ_EVENT_GFX_BEAUTY_FRLG:
    case OBJ_EVENT_GFX_BEAUTY_HNS:
    case OBJ_EVENT_GFX_SINNOH_BEAUTY:
        return sText_RoleBeauty;
    case OBJ_EVENT_GFX_SINNOH_LADY:
        return sText_RoleLady;
    case OBJ_EVENT_GFX_YOUNGSTER:
    case OBJ_EVENT_GFX_YOUNGSTER_FRLG:
    case OBJ_EVENT_GFX_YOUNGSTER_HNS:
        return gTrainerClasses[TRAINER_CLASS_YOUNGSTER].name;
    case OBJ_EVENT_GFX_BUG_CATCHER:
    case OBJ_EVENT_GFX_BUG_CATCHER_FRLG:
    case OBJ_EVENT_GFX_BUG_CATCHER_HNS:
    case OBJ_EVENT_GFX_SINNOH_BUG_CATCHER:
        return gTrainerClasses[TRAINER_CLASS_BUG_CATCHER].name;
    case OBJ_EVENT_GFX_LASS:
    case OBJ_EVENT_GFX_LASS_FRLG:
    case OBJ_EVENT_GFX_LASS_HNS:
    case OBJ_EVENT_GFX_SINNOH_LASS:
        return gTrainerClasses[TRAINER_CLASS_LASS].name;
    case OBJ_EVENT_GFX_CAMPER:
    case OBJ_EVENT_GFX_CAMPER_FRLG:
    case OBJ_EVENT_GFX_CAMPER_HNS:
        return gTrainerClasses[TRAINER_CLASS_CAMPER].name;
    case OBJ_EVENT_GFX_PICNICKER:
    case OBJ_EVENT_GFX_PICNICKER_FRLG:
    case OBJ_EVENT_GFX_PICNICKER_HNS:
        return gTrainerClasses[TRAINER_CLASS_PICNICKER].name;
    case OBJ_EVENT_GFX_HIKER:
    case OBJ_EVENT_GFX_HIKER_FRLG:
    case OBJ_EVENT_GFX_HIKER_HNS:
    case OBJ_EVENT_GFX_SINNOH_HIKER:
        return gTrainerClasses[TRAINER_CLASS_HIKER].name;
    case OBJ_EVENT_GFX_FISHERMAN:
    case OBJ_EVENT_GFX_FISHER:
    case OBJ_EVENT_GFX_FISHERMAN_HNS:
        return gTrainerClasses[TRAINER_CLASS_FISHERMAN].name;
    case OBJ_EVENT_GFX_SAILOR:
    case OBJ_EVENT_GFX_SAILOR_FRLG:
    case OBJ_EVENT_GFX_SAILOR_HNS:
        return gTrainerClasses[TRAINER_CLASS_SAILOR].name;
    case OBJ_EVENT_GFX_GENTLEMAN:
    case OBJ_EVENT_GFX_GENTLEMAN_FRLG:
    case OBJ_EVENT_GFX_GENTLEMAN_HNS:
    case OBJ_EVENT_GFX_SINNOH_GENTLEMAN:
        return gTrainerClasses[TRAINER_CLASS_GENTLEMAN].name;
    case OBJ_EVENT_GFX_BLACK_BELT:
    case OBJ_EVENT_GFX_BLACK_BELT_FRLG:
    case OBJ_EVENT_GFX_BLACK_BELT_HNS:
        return gTrainerClasses[TRAINER_CLASS_BLACK_BELT].name;
    case OBJ_EVENT_GFX_SWIMMER_M:
    case OBJ_EVENT_GFX_SWIMMER_M_LAND:
    case OBJ_EVENT_GFX_SWIMMER_M_WATER:
    case OBJ_EVENT_GFX_SWIMMER_M_HNS:
        return gTrainerClasses[TRAINER_CLASS_SWIMMER_M].name;
    case OBJ_EVENT_GFX_SWIMMER_F:
    case OBJ_EVENT_GFX_SWIMMER_F_LAND:
    case OBJ_EVENT_GFX_SWIMMER_F_WATER:
    case OBJ_EVENT_GFX_SWIMMER_F_HNS:
        return gTrainerClasses[TRAINER_CLASS_SWIMMER_F].name;
    case OBJ_EVENT_GFX_PSYCHIC_M:
    case OBJ_EVENT_GFX_PSYCHIC_M_HNS:
    case OBJ_EVENT_GFX_SINNOH_PSYCHIC_M:
        return gTrainerClasses[TRAINER_CLASS_PSYCHIC].name;
    case OBJ_EVENT_GFX_HEX_MANIAC:
        return gTrainerClasses[TRAINER_CLASS_HEX_MANIAC].name;
    case OBJ_EVENT_GFX_SCHOOL_KID_M:
    case OBJ_EVENT_GFX_SINNOH_SCHOOL_KID_F:
        return gTrainerClasses[TRAINER_CLASS_SCHOOL_KID].name;
    case OBJ_EVENT_GFX_RICH_BOY:
    case OBJ_EVENT_GFX_SINNOH_RICH_BOY:
        return gTrainerClasses[TRAINER_CLASS_RICH_BOY].name;
    case OBJ_EVENT_GFX_NINJA_BOY:
        return gTrainerClasses[TRAINER_CLASS_NINJA_BOY].name;
    case OBJ_EVENT_GFX_MANIAC:
    case OBJ_EVENT_GFX_POKE_MANIAC_FRLG:
        return gTrainerClasses[TRAINER_CLASS_POKEMANIAC].name;
    case OBJ_EVENT_GFX_COOLTRAINER_M:
    case OBJ_EVENT_GFX_COOLTRAINER_M_HNS:
        return gTrainerClasses[TRAINER_CLASS_COOLTRAINER].name;
    case OBJ_EVENT_GFX_COOLTRAINER_F:
    case OBJ_EVENT_GFX_COOLTRAINER_F_HNS:
        return gTrainerClasses[TRAINER_CLASS_COOLTRAINER].name;
    case OBJ_EVENT_GFX_RUNNING_TRIATHLETE_M:
    case OBJ_EVENT_GFX_RUNNING_TRIATHLETE_F:
    case OBJ_EVENT_GFX_CYCLING_TRIATHLETE_M:
    case OBJ_EVENT_GFX_CYCLING_TRIATHLETE_F:
        return gTrainerClasses[TRAINER_CLASS_TRIATHLETE].name;
    case OBJ_EVENT_GFX_EXPERT_M:
    case OBJ_EVENT_GFX_EXPERT_F:
        return gTrainerClasses[TRAINER_CLASS_EXPERT].name;
    case OBJ_EVENT_GFX_AQUA_MEMBER_M:
    case OBJ_EVENT_GFX_AQUA_MEMBER_F:
        return gTrainerClasses[TRAINER_CLASS_TEAM_AQUA].name;
    case OBJ_EVENT_GFX_MAGMA_MEMBER_M:
    case OBJ_EVENT_GFX_MAGMA_MEMBER_F:
        return gTrainerClasses[TRAINER_CLASS_TEAM_MAGMA].name;
    case OBJ_EVENT_GFX_ROCKET_M:
    case OBJ_EVENT_GFX_ROCKET_F:
    case OBJ_EVENT_GFX_ROCKET_M_HNS:
    case OBJ_EVENT_GFX_ROCKET_F_HNS:
        return gTrainerClasses[TRAINER_CLASS_TEAM_ROCKET_FRLG].name;
    case OBJ_EVENT_GFX_BIKER:
    case OBJ_EVENT_GFX_BIKER_HNS:
        return gTrainerClasses[TRAINER_CLASS_BIKER_FRLG].name;
    case OBJ_EVENT_GFX_CHANNELER:
    case OBJ_EVENT_GFX_CHANNELER_HNS:
        return gTrainerClasses[TRAINER_CLASS_CHANNELER_FRLG].name;
    case OBJ_EVENT_GFX_BURGLAR_HNS:
        return gTrainerClasses[TRAINER_CLASS_BURGLAR_FRLG].name;
    case OBJ_EVENT_GFX_ENGINEER_HNS:
        return gTrainerClasses[TRAINER_CLASS_ENGINEER_FRLG].name;
    case OBJ_EVENT_GFX_SUPER_NERD_HNS:
        return gTrainerClasses[TRAINER_CLASS_SUPER_NERD_FRLG].name;
    case OBJ_EVENT_GFX_JUGGLER_HNS:
        return gTrainerClasses[TRAINER_CLASS_JUGGLER_FRLG].name;
    case OBJ_EVENT_GFX_FIREBREATHER_HNS:
        return gTrainerClasses[TRAINER_CLASS_KINDLER].name;
    case OBJ_EVENT_GFX_SAGE_HNS:
    case OBJ_EVENT_GFX_SAGE_ELDER_HNS:
        return gTrainerClasses[TRAINER_CLASS_SAGE].name;
    case OBJ_EVENT_GFX_KIMONO_HNS:
        return gTrainerClasses[TRAINER_CLASS_KIMONO_GIRL].name;
    case OBJ_EVENT_GFX_SKIER_M_HNS:
    case OBJ_EVENT_GFX_SKIER_F_HNS:
    case OBJ_EVENT_GFX_SINNOH_SKIER_M:
    case OBJ_EVENT_GFX_SINNOH_SKIER_F:
        return gTrainerClasses[TRAINER_CLASS_SKIER].name;
    case OBJ_EVENT_GFX_BATTLE_GIRL_HNS:
    case OBJ_EVENT_GFX_SINNOH_BATTLE_GIRL:
        return gTrainerClasses[TRAINER_CLASS_BATTLE_GIRL].name;
    case OBJ_EVENT_GFX_TWIN:
    case OBJ_EVENT_GFX_TWIN_HNS:
        return gTrainerClasses[TRAINER_CLASS_TWINS].name;
    case OBJ_EVENT_GFX_ROCKER:
    case OBJ_EVENT_GFX_ROCKER_HNS:
        return gTrainerClasses[TRAINER_CLASS_ROCKER_FRLG].name;
    case OBJ_EVENT_GFX_CRUSH_GIRL:
        return gTrainerClasses[TRAINER_CLASS_CRUSH_GIRL_FRLG].name;
    case OBJ_EVENT_GFX_SINNOH_ACE_TRAINER_M:
    case OBJ_EVENT_GFX_SINNOH_ACE_TRAINER_F:
    case OBJ_EVENT_GFX_SINNOH_ACE_TRAINER_SNOW_M:
    case OBJ_EVENT_GFX_SINNOH_ACE_TRAINER_SNOW_F:
        return gTrainerClasses[TRAINER_CLASS_ACE_TRAINER].name;
    case OBJ_EVENT_GFX_SINNOH_AROMA_LADY:
        return gTrainerClasses[TRAINER_CLASS_AROMA_LADY].name;
    case OBJ_EVENT_GFX_SINNOH_BIRD_KEEPER:
        return gTrainerClasses[TRAINER_CLASS_BIRD_KEEPER].name;
    case OBJ_EVENT_GFX_SINNOH_BREEDER_M:
    case OBJ_EVENT_GFX_SINNOH_BREEDER_F:
        return gTrainerClasses[TRAINER_CLASS_PKMN_BREEDER].name;
    case OBJ_EVENT_GFX_SINNOH_COLLECTOR:
        return gTrainerClasses[TRAINER_CLASS_COLLECTOR].name;
    case OBJ_EVENT_GFX_SINNOH_CYCLIST_M:
        return gTrainerClasses[TRAINER_CLASS_CYCLIST].name;
    case OBJ_EVENT_GFX_SINNOH_DRAGON_TAMER:
        return gTrainerClasses[TRAINER_CLASS_DRAGON_TAMER].name;
    case OBJ_EVENT_GFX_SINNOH_GALAXY_GRUNT_M:
    case OBJ_EVENT_GFX_SINNOH_GALAXY_GRUNT_F:
        return gTrainerClasses[TRAINER_CLASS_TEAM_GALACTIC].name;
    case OBJ_EVENT_GFX_SINNOH_GUITARIST:
        return gTrainerClasses[TRAINER_CLASS_GUITARIST].name;
    case OBJ_EVENT_GFX_SINNOH_PARASOL_LADY:
        return gTrainerClasses[TRAINER_CLASS_PARASOL_LADY].name;
    case OBJ_EVENT_GFX_SINNOH_POKE_KID:
        return gTrainerClasses[TRAINER_CLASS_POKE_KID].name;
    case OBJ_EVENT_GFX_SINNOH_PSYCHIC_F:
        return gTrainerClasses[TRAINER_CLASS_PSYCHIC].name;
    case OBJ_EVENT_GFX_SINNOH_RANGER_M:
    case OBJ_EVENT_GFX_SINNOH_RANGER_F:
        return gTrainerClasses[TRAINER_CLASS_PKMN_RANGER].name;
    case OBJ_EVENT_GFX_SINNOH_RUIN_MANIAC:
        return gTrainerClasses[TRAINER_CLASS_RUIN_MANIAC].name;
    case OBJ_EVENT_GFX_SINNOH_SOCIALITE:
        return gTrainerClasses[TRAINER_CLASS_SOCIALITE].name;
    case OBJ_EVENT_GFX_SE_DREAMER:
        return sText_RoleDreamer;
    default:
        return NULL;
    }
}

static const u8 *SE_GetNamedCharacterLabel(u16 graphicsId)
{
    switch (graphicsId)
    {
    case OBJ_EVENT_GFX_PROF_BIRCH:
        return sText_NameProfBirch;
    case OBJ_EVENT_GFX_PROF_OAK:
    case OBJ_EVENT_GFX_PROF_OAK_HNS:
        return sText_NameProfOak;
    case OBJ_EVENT_GFX_ELM_HNS:
        return sText_NameProfElm;
    case OBJ_EVENT_GFX_SINNOH_ROWAN:
        return sText_NameProfRowan;
    case OBJ_EVENT_GFX_MAY_NORMAL:
        return sText_NameMay;
    case OBJ_EVENT_GFX_BRENDAN_NORMAL:
        return sText_NameBrendan;
    case OBJ_EVENT_GFX_WALLY:
        return sText_NameWally;
    case OBJ_EVENT_GFX_STEVEN:
    case OBJ_EVENT_GFX_STEVEN_HNS:
        return sText_NameSteven;
    case OBJ_EVENT_GFX_SCOTT:
        return sText_NameScott;
    case OBJ_EVENT_GFX_ARCHIE:
        return sText_NameArchie;
    case OBJ_EVENT_GFX_MAXIE:
        return sText_NameMaxie;
    case OBJ_EVENT_GFX_RED:
    case OBJ_EVENT_GFX_RED_NORMAL_HNS:
        return sText_NameRed;
    case OBJ_EVENT_GFX_LEAF:
        return sText_NameLeaf;
    default:
        return NULL;
    }
}

static struct ObjectEvent *SE_GetTalkedNpc(void)
{
    u8 objectEventId;

    if (gSpecialVar_LastTalked == LOCALID_NONE || gSpecialVar_LastTalked == LOCALID_PLAYER)
        return NULL;
    if (TryGetObjectEventIdByLocalIdAndMap(gSpecialVar_LastTalked, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &objectEventId))
        return NULL;
    if (!gObjectEvents[objectEventId].active || gObjectEvents[objectEventId].isPlayer)
        return NULL;
    return &gObjectEvents[objectEventId];
}

static bool32 SE_IsTalkingPerson(struct ObjectEvent *objectEvent)
{
    const struct ObjectEventGraphicsInfo *info;

    if (objectEvent == NULL)
        return FALSE;
    if (objectEvent->inanimate)
        return FALSE;
    info = GetObjectEventGraphicsInfo(objectEvent->graphicsId);
    if (info != NULL && info->inanimate)
        return FALSE;
    return TRUE;
}

static const u8 *SE_GetFacilityTrainerName(void)
{
    u16 trainerId;

    if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE)
    {
        trainerId = LocalIdToPyramidTrainerId(gSpecialVar_LastTalked);
        return SE_CopySpeakerName(gFacilityTrainers[trainerId].trainerName);
    }
    if (InTrainerHillChallenge())
    {
        GetTrainerHillTrainerName(sSeDefaultSpeakerName, LocalIdToHillTrainerId(gSpecialVar_LastTalked));
        if (sSeDefaultSpeakerName[0] != EOS)
            return sSeDefaultSpeakerName;
    }
    return NULL;
}

static const u8 *SE_GetTrainerSpeakerName(struct ObjectEvent *objectEvent)
{
    u16 trainerId = TRAINER_NONE;
    const u8 *script;

    if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE
     || InTrainerHillChallenge())
        return SE_GetFacilityTrainerName();

    script = GetObjectEventScriptPointerByObjectEventId(objectEvent - gObjectEvents);
    trainerId = SE_ReadTrainerIdFromScript(script, objectEvent->trainerType != TRAINER_TYPE_NONE
                                               && objectEvent->trainerType != TRAINER_TYPE_OW_WILD_ENCOUNTER);

    if (trainerId == TRAINER_NONE
     && TRAINER_BATTLE_PARAM.objEventLocalIdA == objectEvent->localId
     && TRAINER_BATTLE_PARAM.opponentA != TRAINER_NONE
     && TRAINER_BATTLE_PARAM.opponentA < TRAINERS_COUNT)
        trainerId = TRAINER_BATTLE_PARAM.opponentA;
    else if (trainerId == TRAINER_NONE
          && TRAINER_BATTLE_PARAM.objEventLocalIdB == objectEvent->localId
          && TRAINER_BATTLE_PARAM.opponentB != TRAINER_NONE
          && TRAINER_BATTLE_PARAM.opponentB < TRAINERS_COUNT)
        trainerId = TRAINER_BATTLE_PARAM.opponentB;

    if (trainerId != TRAINER_NONE)
        return GetTrainerNameFromId(trainerId);
    return NULL;
}

void SE_TryAssignDefaultNpcSpeaker(const u8 *str)
{
    struct ObjectEvent *objectEvent;
    const u8 *speaker;

    if (gSpeakerName != NULL)
        return;
    if (gMsgIsSignPost)
        return;
    if (SE_IsSystemFieldMessage(str))
        return;

    objectEvent = SE_GetTalkedNpc();
    if (!SE_IsTalkingPerson(objectEvent))
        return;

    speaker = SE_GetTrainerSpeakerName(objectEvent);
    if (speaker == NULL)
        speaker = SE_GetPokemonSpeakerName(objectEvent->graphicsId);
    if (speaker == NULL)
        speaker = SE_GetNamedCharacterLabel(objectEvent->graphicsId);
    if (speaker == NULL)
        speaker = SE_GetRoleLabelFromGraphics(objectEvent->graphicsId);

    if (speaker != NULL)
        gSpeakerName = speaker;
}
