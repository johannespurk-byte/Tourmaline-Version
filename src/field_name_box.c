#include "global.h"
#include "main.h"
#include "battle_message.h"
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
#include "match_call.h"
#include "malloc.h"
#include "constants/speaker_names.h"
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

    u32 fontId = GetFontIdToFit(strbuf, FONT_SMALL, 0, OW_NAME_BOX_DEFAULT_WIDTH * TILE_WIDTH);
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
    if (sNameboxWindowId == WINDOW_NONE)
        return;
    DrawNamebox(sNameboxWindowId, tileNum - NAME_BOX_BASE_TILES_TOTAL, TRUE);
}

// Tourmaline: a text names its speaker as {TM_NAME}MOM: Hello! Reads the name; returns what follows, or NULL without a name.
#define SPEAKER_LENGTH 24
static EWRAM_DATA u8 sTextSpeaker[SPEAKER_LENGTH] = {0};
static EWRAM_INIT u8 sBattleSpeakerWindowId = WINDOW_NONE;
static EWRAM_DATA u16 sTilesUnderSpeaker[2][2 + OW_NAME_BOX_DEFAULT_WIDTH] = {0}; // the frame of the battle's text is on the same BG

static const u8 *ReadSpeaker(const u8 *str, u8 *name)
{
    for (u32 i = 0; i < SPEAKER_LENGTH; i++)
    {
        if (str[i] == CHAR_COLON)
        {
            name[i] = EOS;
            str += i + 1;
            return (*str == CHAR_SPACE || *str == CHAR_NBSP || *str == CHAR_NEWLINE) ? str + 1 : str;
        }
        if (str[i] == EOS)
            break;
        name[i] = str[i];
    }
    return NULL;
}

static const u8 *FindSpeaker(const u8 *str)
{
    while (*str != EOS)
    {
        if (*str != EXT_CTRL_CODE_BEGIN)
            str++;
        else if (str[1] == EXT_CTRL_CODE_TM_NAME)
            return str;
        else if (str[1] == EXT_CTRL_CODE_SPEAKER)
            str += 3;
        else
            str += 1 + GetExtCtrlCodeLength(str[1]);
    }
    return NULL;
}

// Tourmaline: for boxes that show who is speaking anyway: takes the name out of the text, unless there are several speakers.
void Tourmaline_RemoveSpeaker(u8 *str)
{
    u8 first[SPEAKER_LENGTH], name[SPEAKER_LENGTH];
    u8 *at = (u8 *)FindSpeaker(str);
    const u8 *rest;

    if (at == NULL || ReadSpeaker(at + 2, first) == NULL)
        return;
    for (const u8 *next = at; next != NULL; next = FindSpeaker(next + 2))
    {
        if (ReadSpeaker(next + 2, name) != NULL && name[0] != EOS && StringCompare(first, name))
            return;
    }
    for (; at != NULL; at = (u8 *)FindSpeaker(at))
    {
        rest = ReadSpeaker(at + 2, name);
        if (rest == NULL)
            return;
        memmove(at, rest, StringLength(rest) + 1);
    }
}

// Tourmaline: a name box in a window of its own, two tiles high; colorMap: palette index for each index of name_box.png
void Tourmaline_DrawNameWindow(u32 windowId, const u8 *name, const u8 *colorMap, const u8 *textColors)
{
    u32 width = gWindows[windowId].window.width;
    u32 space = (width - 2) * TILE_WIDTH;
    u32 fontId = GetFontIdToFit(name, FONT_SMALL, 0, space);
    union TextColor savedTextColors = SaveTextColors();

    for (u32 y = 0; y < 2; y++)
    {
        for (u32 x = 0; x < width; x++)
        {
            const u8 *src = (const u8 *)&sNameBoxDefaultGfx[8 * (y * 3 + (x == 0 ? 0 : x == width - 1 ? 2 : 1))];
            u8 tile[TILE_SIZE_4BPP];

            for (u32 i = 0; i < TILE_SIZE_4BPP; i++)
                tile[i] = colorMap[src[i] & 0xF] | (colorMap[src[i] >> 4] << 4);
            CopyToWindowPixelBuffer(windowId, tile, TILE_SIZE_4BPP, y * width + x);
        }
    }
    AddTextPrinterParameterized3(windowId, fontId, TILE_WIDTH + GetStringCenterAlignXOffset(fontId, name, space), 0, textColors, TEXT_SKIP_DRAW, name);
    RestoreTextColors(savedTextColors);
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

void Tourmaline_ResetBattleSpeaker(void)
{
    sBattleSpeakerWindowId = WINDOW_NONE;
}

static void CopyTilesUnderSpeaker(const struct WindowTemplate *window, bool32 restore)
{
    u16 *tilemap = GetBgTilemapBuffer(window->bg);

    for (u32 y = 0; y < window->height; y++)
    {
        u16 *row = &tilemap[(window->tilemapTop + y) * 32 + window->tilemapLeft];

        if (restore)
            CpuCopy16(sTilesUnderSpeaker[y], row, window->width * sizeof(u16));
        else
            CpuCopy16(row, sTilesUnderSpeaker[y], window->width * sizeof(u16));
    }
}

void Tourmaline_HideBattleSpeaker(void)
{
    if (sBattleSpeakerWindowId == WINDOW_NONE)
        return;
    CopyTilesUnderSpeaker(&gWindows[sBattleSpeakerWindowId].window, TRUE);
    CopyWindowToVram(sBattleSpeakerWindowId, COPYWIN_MAP);
    RemoveWindow(sBattleSpeakerWindowId);
    sBattleSpeakerWindowId = WINDOW_NONE;
}

static void ShowBattleSpeaker(const u8 *name)
{
    // colors of the second half of gBattleTextboxPalette
    static const u8 sColorMap[16] = {[1] = 5, [2] = 12, [5] = 2, [10] = 15, [11] = 6, [13] = 13, [14] = 14, [15] = 3};
    static const u8 sTextColors[] = {TEXT_COLOR_TRANSPARENT, 12, 1};
    struct WindowTemplate template =
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 13,
        .height = 2,
        .paletteNum = 1,
        .baseBlock = 0x1C0, // tiles of the action menu (battle_bg.c), which is drawn anew each time
    };

    Tourmaline_HideBattleSpeaker();
    if (name[0] == EOS)
        return;
    template.width = 2 + min(OW_NAME_BOX_DEFAULT_WIDTH, ConvertPixelWidthToTileWidth(GetStringWidth(FONT_SMALL, name, 0)));
    sBattleSpeakerWindowId = AddWindow(&template);
    if (sBattleSpeakerWindowId == WINDOW_NONE)
        return;
    CopyTilesUnderSpeaker(&template, FALSE);
    Tourmaline_DrawNameWindow(sBattleSpeakerWindowId, name, sColorMap, sTextColors);
}

// Tourmaline: the text printer has met {TM_NAME}; str: the name. Returns where the text goes on.
const u8 *Tourmaline_PrintSpeaker(u32 windowId, const u8 *str)
{
    u8 name[SPEAKER_LENGTH];
    const u8 *rest = ReadSpeaker(str, name);

    if (rest == NULL)
        return str;
    if (gMain.inBattle)
    {
        if (windowId != B_WIN_MSG)
            return name[0] == EOS ? rest : str;
        ShowBattleSpeaker(name);
        return rest;
    }
    if (!IsMatchCallTaskActive() && (windowId != 0 || IsFieldMessageBoxHidden()))
        return name[0] == EOS ? rest : str; // no name box here: the name stays in the text
    if (name[0] == EOS)
    {
        TrySpawnAndShowNamebox(NULL, NAME_BOX_BASE_TILE_NUM);
    }
    else if (sNameboxWindowId == WINDOW_NONE || gSpeakerName != sTextSpeaker || StringCompare(name, sTextSpeaker))
    {
        StringCopy(sTextSpeaker, name);
        TrySpawnAndShowNamebox(sTextSpeaker, NAME_BOX_BASE_TILE_NUM);
    }
    return rest;
}

bool32 IsSpeakerBuffered(const u8 *str)
{
    if (gSpeakerName == sTextSpeaker)
        gSpeakerName = NULL; // the name was meant for the text before
    if (str[0] == EXT_CTRL_CODE_BEGIN && str[1] == EXT_CTRL_CODE_TM_NAME
     && ReadSpeaker(str + 2, sTextSpeaker) != NULL && sTextSpeaker[0] != EOS)
        gSpeakerName = sTextSpeaker;

    if (str[0] == EXT_CTRL_CODE_BEGIN
     && str[1] == EXT_CTRL_CODE_SPEAKER
     && str[2] >= SP_NAME_NONE)
    {
        gSpeakerName = gSpeakerNamesTable[str[2]];
    }

    u32 res = FALSE;
    if (gSpeakerName)
        res = TRUE;

    return res;
}
