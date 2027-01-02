#include "global.h"
#include "battle.h"
#include "bg.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "string_util.h"
#include "text.h"
#include "trig.h"
#include "window.h"
#include "tourmaline_battle_menu.h"
#include "tourmaline_lang.h"
#include "constants/battle.h"
#include "constants/rgb.h"

enum
{
    ICON_FIGHT = NUMBER_OF_MON_TYPES,
    ICON_BAG,
    ICON_BALL,
    ICON_RUN,
};

#include "../data/tourmaline_battle_icons.h"

// the colours of a button
enum
{
    C_NONE,
    C_PANEL,        // around the button
    C_EDGE,         // glows while the button is chosen
    C_LIGHT,
    C_BODY,
    C_LOW,
    C_TAB,          // behind the icon
    C_TEXT,
    C_SHADOW,
    C_PP,
    C_SIGN,         // how well it works
    C_SIGN_SHADOW,
    C_ICON,
    C_DETAIL,
};

#define PANEL_COLOR RGB(2, 3, 6)

#define MOVE_WIN        B_WIN_MOVE_NAME_1
#define CARD_TILES      15
#define CARD_WIDTH      (CARD_TILES * 8)
#define MOVE_MAP_TOP    54
#define ACTION_MAP_LEFT 14
#define ACTION_MAP_TOP  34

// the palettes of the action menu. They are only used for other things when it is off the screen.
static const u8 sActionPalettes[] = {6, 7, 14, 15};
#define MOVE_PALETTE(slot) (10 + (slot))

static const u16 sTypeColors[NUMBER_OF_MON_TYPES] =
{
    [TYPE_NONE]     = RGB(12, 13, 17),
    [TYPE_NORMAL]   = RGB(18, 18, 16),
    [TYPE_FIGHTING] = RGB(25, 8, 9),
    [TYPE_FLYING]   = RGB(14, 19, 29),
    [TYPE_POISON]   = RGB(21, 9, 25),
    [TYPE_GROUND]   = RGB(25, 16, 7),
    [TYPE_ROCK]     = RGB(21, 18, 11),
    [TYPE_BUG]      = RGB(16, 22, 5),
    [TYPE_GHOST]    = RGB(13, 10, 23),
    [TYPE_STEEL]    = RGB(12, 19, 23),
    [TYPE_MYSTERY]  = RGB(8, 19, 18),
    [TYPE_FIRE]     = RGB(30, 14, 6),
    [TYPE_WATER]    = RGB(8, 17, 30),
    [TYPE_GRASS]    = RGB(9, 23, 10),
    [TYPE_ELECTRIC] = RGB(28, 22, 4),
    [TYPE_PSYCHIC]  = RGB(30, 11, 18),
    [TYPE_ICE]      = RGB(10, 24, 25),
    [TYPE_DRAGON]   = RGB(10, 11, 30),
    [TYPE_DARK]     = RGB(11, 10, 14),
    [TYPE_FAIRY]    = RGB(29, 15, 26),
    [TYPE_STELLAR]  = RGB(14, 21, 27),
    [TYPE_SOUND]    = RGB(24, 12, 21),
};

static const u16 sSignColors[] =
{
    [EFFECTIVENESS_CANNOT_VIEW]         = RGB(20, 21, 25),
    [EFFECTIVENESS_NO_EFFECT]           = RGB(23, 24, 27),
    [EFFECTIVENESS_MOSTLY_INEFFECTIVE]  = RGB(31, 14, 14),
    [EFFECTIVENESS_NOT_VERY_EFFECTIVE]  = RGB(31, 19, 13),
    [EFFECTIVENESS_NORMAL]              = RGB(28, 29, 31),
    [EFFECTIVENESS_SUPER_EFFECTIVE]     = RGB(17, 31, 18),
    [EFFECTIVENESS_EXTREMELY_EFFECTIVE] = RGB(31, 31, 12),
};

struct ActionButton
{
    const u8 *en;
    const u8 *de;
    u8 icon;
    u16 color;
};

static const struct ActionButton sActionButtons[][4] =
{
    [TM_ACTIONS_BATTLE] =
    {
        {COMPOUND_STRING("Fight"), COMPOUND_STRING("Kampf"), ICON_FIGHT, RGB(29, 9, 11)},
        {COMPOUND_STRING("Bag"), COMPOUND_STRING("Beutel"), ICON_BAG, RGB(28, 18, 5)},
        {COMPOUND_STRING("Pokémon"), COMPOUND_STRING("Pokémon"), ICON_BALL, RGB(8, 22, 12)},
        {COMPOUND_STRING("Run"), COMPOUND_STRING("Flucht"), ICON_RUN, RGB(9, 15, 29)},
    },
    [TM_ACTIONS_SAFARI] =
    {
        {COMPOUND_STRING("Ball"), COMPOUND_STRING("Ball"), ICON_BALL, RGB(29, 9, 11)},
        {COMPOUND_STRING("{POKEBLOCK}"), COMPOUND_STRING("{POKEBLOCK}"), ICON_BAG, RGB(28, 18, 5)},
        {COMPOUND_STRING("Go Near"), COMPOUND_STRING("Annähern"), TYPE_NORMAL, RGB(8, 22, 12)},
        {COMPOUND_STRING("Run"), COMPOUND_STRING("Flucht"), ICON_RUN, RGB(9, 15, 29)},
    },
    [TM_ACTIONS_SAFARI_FRLG] =
    {
        {COMPOUND_STRING("Ball"), COMPOUND_STRING("Ball"), ICON_BALL, RGB(29, 9, 11)},
        {COMPOUND_STRING("Bait"), COMPOUND_STRING("Köder"), ICON_BAG, RGB(28, 18, 5)},
        {COMPOUND_STRING("Rock"), COMPOUND_STRING("Stein"), TYPE_ROCK, RGB(8, 22, 12)},
        {COMPOUND_STRING("Run"), COMPOUND_STRING("Flucht"), ICON_RUN, RGB(9, 15, 29)},
    },
};

struct ButtonLook
{
    u16 color;
    u16 sign;
    u8 ppState;     // 0 = a lot, 1 = half, 2 = few, 3 = none
    bool8 off;
};

static EWRAM_DATA struct ButtonLook sMoveLooks[4] = {0};
static EWRAM_DATA u8 sActionSet = 0;
static EWRAM_DATA u8 sGlow = 0;

static u32 Mix(u32 a, u32 b, u32 part) // part/16 of b
{
    u32 r = (GET_R(a) * (16 - part) + GET_R(b) * part) / 16;
    u32 g = (GET_G(a) * (16 - part) + GET_G(b) * part) / 16;
    u32 bl = (GET_B(a) * (16 - part) + GET_B(b) * part) / 16;

    return RGB2(r, g, bl);
}

static void LoadButtonPalette(u32 palette, const struct ButtonLook *look, bool32 chosen)
{
    static const u16 sPpColors[] = {RGB(28, 29, 31), RGB(31, 28, 9), RGB(31, 20, 8), RGB(31, 11, 10)};
    u16 pal[16] = {0};
    u32 color = look->color;

    if (look->off)
        color = RGB(9, 10, 14);
    if (!chosen)
        color = Mix(color, PANEL_COLOR, 7);

    pal[C_PANEL] = PANEL_COLOR;
    pal[C_EDGE] = chosen ? RGB_WHITE : Mix(color, PANEL_COLOR, 9);
    pal[C_LIGHT] = Mix(color, RGB_WHITE, chosen ? 5 : 2);
    pal[C_BODY] = color;
    pal[C_LOW] = Mix(color, RGB_BLACK, 3);
    pal[C_TAB] = Mix(color, RGB_BLACK, chosen ? 7 : 6);
    pal[C_SHADOW] = Mix(color, RGB_BLACK, 10);
    pal[C_SIGN_SHADOW] = pal[C_SHADOW];
    pal[C_TEXT] = look->off ? RGB(20, 21, 24) : RGB_WHITE;
    pal[C_ICON] = chosen ? RGB_WHITE : Mix(RGB_WHITE, color, 4);
    pal[C_DETAIL] = Mix(RGB_WHITE, color, chosen ? 2 : 4);
    pal[C_PP] = sPpColors[look->ppState];
    pal[C_SIGN] = look->sign;
    if (!chosen)
    {
        pal[C_TEXT] = Mix(pal[C_TEXT], color, 2);
        pal[C_PP] = Mix(pal[C_PP], color, 2);
        pal[C_SIGN] = Mix(pal[C_SIGN], color, 1);
    }
    LoadPalette(pal, BG_PLTT_ID(palette), PLTT_SIZE_4BPP);
}

static void PutPixel(u32 window, u32 x, u32 y, u32 color)
{
    FillWindowPixelRect(window, PIXEL_FILL(color), x, y, 1, 1);
}

static void DrawBits(u32 window, const u16 *rows, u32 size, u32 x, u32 y, u32 color)
{
    for (u32 v = 0; v < size; v++)
    {
        for (u32 u = 0; u < size; u++)
        {
            if (rows[v] & (1 << u))
                PutPixel(window, x + u, y + v, color);
        }
    }
}

static void DrawButton(u32 window, u32 x, u32 y, u32 w, u32 icon)
{
    const u32 h = 24, tab = 17;

    FillWindowPixelRect(window, PIXEL_FILL(C_PANEL), x, y, w, h);
    x += 1, w -= 2;
    // the edge, with round corners
    FillWindowPixelRect(window, PIXEL_FILL(C_EDGE), x + 2, y + 1, w - 4, h - 2);
    FillWindowPixelRect(window, PIXEL_FILL(C_EDGE), x + 1, y + 2, w - 2, h - 4);
    FillWindowPixelRect(window, PIXEL_FILL(C_EDGE), x, y + 3, w, h - 6);
    // the body
    FillWindowPixelRect(window, PIXEL_FILL(C_BODY), x + 2, y + 2, w - 4, h - 4);
    FillWindowPixelRect(window, PIXEL_FILL(C_BODY), x + 1, y + 3, w - 2, h - 6);
    FillWindowPixelRect(window, PIXEL_FILL(C_LIGHT), x + 2, y + 2, w - 4, 1);
    FillWindowPixelRect(window, PIXEL_FILL(C_LOW), x + 1, y + 13, w - 2, h - 16);
    FillWindowPixelRect(window, PIXEL_FILL(C_LOW), x + 2, y + h - 3, w - 4, 1);
    // the icon stands on a slanted tab
    for (u32 v = 2; v < h - 2; v++)
    {
        u32 left = (v == 2 || v == h - 3) ? 2 : 1;
        FillWindowPixelRect(window, PIXEL_FILL(C_TAB), x + left, y + v, tab + 3 - v / 4 - left, 1);
    }
    DrawBits(window, sBattleIcons[icon], 12, x + 3, y + 7, C_SHADOW);
    DrawBits(window, sBattleIcons[icon], 12, x + 3, y + 6, C_ICON);
}

static void Print(u32 window, u32 font, u32 x, u32 y, u32 color, const u8 *text)
{
    u8 colors[3] = {TEXT_COLOR_TRANSPARENT, color, C_SHADOW};

    AddTextPrinterParameterized4(window, font, x, y, 0, 0, colors, TEXT_SKIP_DRAW, text);
}

// ---------------------------------------------------------------------------- fight, bag, ...

void Tourmaline_SetActionCursor(u32 slot, bool32 chosen)
{
    struct ButtonLook look = {.color = sActionButtons[sActionSet][slot].color};

    LoadButtonPalette(sActionPalettes[slot], &look, chosen);
}

void Tourmaline_DrawActionMenu(enum TmActionSet set)
{
    u32 tile = GetWindowAttribute(B_WIN_ACTION_MENU, WINDOW_BASE_BLOCK);

    sActionSet = set;
    for (u32 i = 0; i < 4; i++)
    {
        const struct ActionButton *button = &sActionButtons[set][i];
        const u8 *name = TM_TEXT(button->en, button->de);
        u32 x = (i & 1) * 64, y = (i >> 1) * 24;
        u32 font = GetFontIdToFit(name, FONT_NARROW, 0, 41);

        DrawButton(B_WIN_ACTION_MENU, x, y, 64, button->icon);
        Print(B_WIN_ACTION_MENU, font, x + 21, y + 4, C_TEXT, name);
        for (u32 row = 0; row < 3; row++)
            WriteSequenceToBgTilemapBuffer(0, tile + (i & 1) * 8 + ((i >> 1) * 3 + row) * 16,
                                           ACTION_MAP_LEFT + (i & 1) * 8, ACTION_MAP_TOP + (i >> 1) * 3 + row, 8, 1, sActionPalettes[i], 1);
        Tourmaline_SetActionCursor(i, FALSE);
    }
    CopyWindowToVram(B_WIN_ACTION_MENU, COPYWIN_GFX);
    CopyBgTilemapBufferToVram(0);
}

// ------------------------------------------------------------------------------------- moves

static void ShowCard(u32 slot, u32 width)
{
    u32 tile = GetWindowAttribute(MOVE_WIN, WINDOW_BASE_BLOCK);

    for (u32 row = 0; row < 3; row++)
        WriteSequenceToBgTilemapBuffer(0, tile + (slot & 1) * CARD_TILES + ((slot >> 1) * 3 + row) * CARD_TILES * 2,
                                       (slot & 1) * CARD_TILES, MOVE_MAP_TOP + (slot >> 1) * 3 + row, width, 1, MOVE_PALETTE(slot), 1);
}

static void SetLook(u32 slot, const struct TmMoveCard *card)
{
    struct ButtonLook *look = &sMoveLooks[slot];

    look->color = sTypeColors[card->type];
    look->sign = sSignColors[card->effect];
    look->off = card->unusable || (card->pp == 0 && !card->hidePp);
    if (card->pp == 0)
        look->ppState = 3;
    else if (card->pp * 4 <= card->maxPp)
        look->ppState = 2;
    else if (card->pp * 2 <= card->maxPp)
        look->ppState = 1;
    else
        look->ppState = 0;
}

static void DrawCard(u32 x, u32 y, u32 w, const struct TmMoveCard *card)
{
    u8 text[16];
    u32 right = x + w - 6;

    DrawButton(MOVE_WIN, x, y, w, card->type);
    if (card->effect != EFFECTIVENESS_CANNOT_VIEW)
    {
        const u16 *sign = sEffectSigns[card->effect - EFFECTIVENESS_NO_EFFECT];
        DrawBits(MOVE_WIN, sign, 10, right - 9, y + 4, C_SIGN_SHADOW);
        DrawBits(MOVE_WIN, sign, 10, right - 9, y + 3, C_SIGN);
    }
    Print(MOVE_WIN, GetFontIdToFit(card->name, FONT_NARROW, 0, w - 38), x + 21, y, C_TEXT, card->name);
    Print(MOVE_WIN, FONT_SMALL, x + 21, y + 10, C_DETAIL, gTypesInfo[card->type].name);
    if (!card->hidePp)
    {
        u8 *end = ConvertIntToDecimalStringN(text, card->pp, STR_CONV_MODE_LEFT_ALIGN, 2);

        *end++ = CHAR_SLASH;
        ConvertIntToDecimalStringN(end, card->maxPp, STR_CONV_MODE_LEFT_ALIGN, 2);
        Print(MOVE_WIN, FONT_SMALL, right - GetStringWidth(FONT_SMALL, text, 0), y + 10, C_PP, text);
    }
}

void Tourmaline_DrawMoveCard(u32 slot, const struct TmMoveCard *card)
{
    u32 x = (slot & 1) * CARD_WIDTH, y = (slot >> 1) * 24;

    if (card != NULL)
    {
        SetLook(slot, card);
        DrawCard(x, y, CARD_WIDTH, card);
    }
    else
    {
        // an empty place: only the outline
        memset(&sMoveLooks[slot], 0, sizeof(sMoveLooks[slot]));
        sMoveLooks[slot].off = TRUE;
        FillWindowPixelRect(MOVE_WIN, PIXEL_FILL(C_PANEL), x, y, CARD_WIDTH, 24);
        FillWindowPixelRect(MOVE_WIN, PIXEL_FILL(C_TAB), x + 2, y + 2, CARD_WIDTH - 4, 20);
        FillWindowPixelRect(MOVE_WIN, PIXEL_FILL(C_PANEL), x + 3, y + 3, CARD_WIDTH - 6, 18);
        FillWindowPixelRect(MOVE_WIN, PIXEL_FILL(C_TAB), x + CARD_WIDTH / 2 - 4, y + 11, 8, 2);
    }
    Tourmaline_SetMoveCursor(slot, FALSE);
    ShowCard(slot, CARD_TILES);
}

// one big button for a Z-Move, what it does stands below
void Tourmaline_DrawWideMoveCard(const struct TmMoveCard *card, const u8 *info)
{
    struct ButtonLook below = {.color = RGB(7, 9, 15)};

    SetLook(0, card);
    DrawCard(0, 0, CARD_WIDTH * 2, card);
    LoadButtonPalette(MOVE_PALETTE(0), &sMoveLooks[0], TRUE);
    ShowCard(0, CARD_TILES * 2);

    sMoveLooks[2] = below;
    LoadButtonPalette(MOVE_PALETTE(2), &below, FALSE);
    FillWindowPixelRect(MOVE_WIN, PIXEL_FILL(C_PANEL), 0, 24, CARD_WIDTH * 2, 24);
    Print(MOVE_WIN, GetFontIdToFit(info, FONT_NORMAL, 0, 216), 12, 28, C_TEXT, info);
    ShowCard(2, CARD_TILES * 2);
    Tourmaline_ShowMoveCards();
}

void Tourmaline_ShowMoveCards(void)
{
    CopyWindowToVram(MOVE_WIN, COPYWIN_GFX);
    CopyBgTilemapBufferToVram(0);
}

void Tourmaline_SetMoveCursor(u32 slot, bool32 chosen)
{
    LoadButtonPalette(MOVE_PALETTE(slot), &sMoveLooks[slot], chosen);
}

// The edge of the chosen button swings between white and the colour of the button.
void Tourmaline_GlowBattleMenu(bool32 moves, u32 slot)
{
    u32 color = moves ? sMoveLooks[slot].color : sActionButtons[sActionSet][slot].color;
    u32 palette = moves ? MOVE_PALETTE(slot) : sActionPalettes[slot];
    u16 edge;

    if (gPaletteFade.active)
        return;
    sGlow += 5;
    edge = Mix(RGB_WHITE, color, (gSineTable[sGlow] + 256) / 48);
    LoadPalette(&edge, BG_PLTT_ID(palette) + C_EDGE, PLTT_SIZEOF(1));
}
