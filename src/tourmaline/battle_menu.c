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
    C_NONE,         // free: the battle shows through
    C_LINE,         // the dark line around it
    C_EDGE,         // glows while the button is chosen
    C_LIGHT,
    C_BODY,
    C_LOW,
    C_TAB,          // behind the icon
    C_TAB_LOW,
    C_TEXT,
    C_SHADOW,
    C_PP,
    C_SIGN,         // how well it works
    C_ICON,
    C_DETAIL,
};

#define PANEL_COLOR RGB(3, 4, 8)
#define BODY_COLOR  RGB(4, 5, 10)

#define MOVE_WIN        B_WIN_MOVE_NAME_1
#define CARD_TILES      14
#define CARD_WIDTH      (CARD_TILES * 8)
#define CARD_HEIGHT     24
#define SLANT           6
#define MENU_RIGHT      29  // the first free column behind the buttons. The chosen one stands one further to the left.
#define MOVE_MAP_TOP    48
#define ACTION_TILES    11
#define ACTION_WIDTH    (ACTION_TILES * 8)
#define ACTION_MAP_TOP  28

// the palettes of the action menu. They are only used for other things when it is off the screen.
static const u8 sActionPalettes[] = {6, 7, 14, 15};
#define MOVE_PALETTE(slot) (10 + (slot))

// Fight, Pokémon, Bag, Run from top to bottom. The cursor counts Fight, Bag, Pokémon, Run.
static const u8 sActionRows[] = {0, 2, 1, 3};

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
    u32 body;

    if (look->off)
        color = RGB(10, 11, 15);
    // dark buttons with a coloured tab. The chosen one takes the colour altogether.
    body = chosen ? color : Mix(BODY_COLOR, color, 2);

    pal[C_LINE] = PANEL_COLOR;
    pal[C_EDGE] = chosen ? RGB_WHITE : Mix(color, PANEL_COLOR, 8);
    pal[C_LIGHT] = Mix(body, RGB_WHITE, chosen ? 5 : 2);
    pal[C_BODY] = body;
    pal[C_LOW] = Mix(body, RGB_BLACK, chosen ? 3 : 6);
    pal[C_TAB] = chosen ? Mix(color, RGB_BLACK, 8) : color;
    pal[C_TAB_LOW] = Mix(pal[C_TAB], RGB_BLACK, 4);
    pal[C_SHADOW] = Mix(body, RGB_BLACK, 11);
    pal[C_TEXT] = look->off ? RGB(19, 20, 23) : chosen ? RGB_WHITE : RGB(28, 29, 31);
    pal[C_ICON] = RGB_WHITE;
    pal[C_DETAIL] = chosen ? Mix(RGB_WHITE, color, 3) : RGB(19, 21, 26);
    pal[C_PP] = sPpColors[look->ppState];
    pal[C_SIGN] = chosen ? Mix(look->sign, RGB_WHITE, 6) : look->sign;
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

static void Row(u32 window, u32 x, u32 end, u32 y, u32 color)
{
    if (end > x)
        FillWindowPixelRect(window, PIXEL_FILL(color), x, y, end - x, 1);
}

// A leaning button: its left and right ends go from top right to bottom left.
static void DrawButton(u32 window, u32 y, u32 w, u32 icon)
{
    const u32 h = CARD_HEIGHT - 1, tab = 20;

    FillWindowPixelRect(window, PIXEL_FILL(C_NONE), 0, y, w, CARD_HEIGHT);
    for (u32 v = 0; v < h; v++)
    {
        u32 left = (h - 1 - v) * SLANT / (h - 1);
        u32 right = left + w - SLANT;
        bool32 rim = (v == 1 || v == h - 2);

        if (v == 0 || v == h - 1)
        {
            Row(window, left + 1, right - 1, y + v, C_LINE);
            continue;
        }
        Row(window, left, right, y + v, C_LINE);
        Row(window, left + 1, right - 1, y + v, C_EDGE);
        if (rim)
            continue;
        Row(window, left + 2, left + tab, y + v, v < h / 2 ? C_TAB : C_TAB_LOW);
        Row(window, left + tab, left + tab + 1, y + v, C_EDGE);
        Row(window, left + tab + 1, right - 2, y + v, v == 2 ? C_LIGHT : v < h / 2 + 1 ? C_BODY : C_LOW);
    }
    DrawBits(window, sBattleIcons[icon], 12, 8, y + 7, C_SHADOW);
    DrawBits(window, sBattleIcons[icon], 12, 8, y + 6, C_ICON);
}

static void Print(u32 window, u32 font, u32 x, u32 y, u32 color, const u8 *text)
{
    u8 colors[3] = {TEXT_COLOR_TRANSPARENT, color, C_SHADOW};

    AddTextPrinterParameterized4(window, font, x, y, 0, 0, colors, TEXT_SKIP_DRAW, text);
}

// ---------------------------------------------------------------------------- fight, bag, ...

static void PlaceButton(u32 window, u32 row, u32 tiles, u32 top, u32 palette, bool32 chosen)
{
    u32 tile = GetWindowAttribute(window, WINDOW_BASE_BLOCK) + row * 3 * tiles;
    u32 left = MENU_RIGHT - tiles;

    FillBgTilemapBufferRect_Palette0(0, 0, left - 1, top + row * 3, tiles + 1, 3);
    for (u32 i = 0; i < 3; i++)
        WriteSequenceToBgTilemapBuffer(0, tile + i * tiles, chosen ? left - 1 : left, top + row * 3 + i, tiles, 1, palette, 1);
    CopyBgTilemapBufferToVram(0);
}

u32 Tourmaline_MoveActionCursor(u32 slot, s32 step)
{
    u32 row = (sActionRows[slot] + 4 + step) % 4;

    return sActionRows[row]; // the table is its own inverse
}

u32 Tourmaline_MoveMoveCursor(u32 slot, s32 step, u32 count)
{
    return count == 0 ? 0 : (slot + count + step) % count;
}

void Tourmaline_SetActionCursor(u32 slot, bool32 chosen)
{
    struct ButtonLook look = {.color = sActionButtons[sActionSet][slot].color};

    LoadButtonPalette(sActionPalettes[slot], &look, chosen);
    PlaceButton(B_WIN_ACTION_MENU, sActionRows[slot], ACTION_TILES, ACTION_MAP_TOP, sActionPalettes[slot], chosen);
}

void Tourmaline_DrawActionMenu(enum TmActionSet set)
{
    sActionSet = set;
    ClearWindowTilemap(B_WIN_ACTION_PROMPT);
    for (u32 i = 0; i < 4; i++)
    {
        const struct ActionButton *button = &sActionButtons[set][i];
        const u8 *name = TM_TEXT(button->en, button->de);
        u32 y = sActionRows[i] * CARD_HEIGHT;
        u32 font = GetFontIdToFit(name, FONT_NORMAL, 0, 52);

        DrawButton(B_WIN_ACTION_MENU, y, ACTION_WIDTH, button->icon);
        Print(B_WIN_ACTION_MENU, font, 29, y + 4, C_TEXT, name);
        Tourmaline_SetActionCursor(i, FALSE);
    }
    CopyWindowToVram(B_WIN_ACTION_MENU, COPYWIN_GFX);
}

// ------------------------------------------------------------------------------------- moves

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

static const u8 *const sSignTexts[][2] =
{
    [EFFECTIVENESS_CANNOT_VIEW]         = {COMPOUND_STRING("Unknown"), COMPOUND_STRING("Unbekannt")},
    [EFFECTIVENESS_NO_EFFECT]           = {COMPOUND_STRING("No effect"), COMPOUND_STRING("Wirkungslos")},
    [EFFECTIVENESS_MOSTLY_INEFFECTIVE]  = {COMPOUND_STRING("Very weak"), COMPOUND_STRING("Sehr schwach")},
    [EFFECTIVENESS_NOT_VERY_EFFECTIVE]  = {COMPOUND_STRING("Weak"), COMPOUND_STRING("Schwach")},
    [EFFECTIVENESS_NORMAL]              = {COMPOUND_STRING("Effective"), COMPOUND_STRING("Effektiv")},
    [EFFECTIVENESS_SUPER_EFFECTIVE]     = {COMPOUND_STRING("Strong"), COMPOUND_STRING("Sehr effektiv")},
    [EFFECTIVENESS_EXTREMELY_EFFECTIVE] = {COMPOUND_STRING("Very strong"), COMPOUND_STRING("Extrem effektiv")},
};

static void DrawCard(u32 y, const struct TmMoveCard *card)
{
    u8 text[16];
    static const u8 sText_Status[] = _("Status");
    const u8 *sign = card->status ? sText_Status : TM_TEXT(sSignTexts[card->effect][0], sSignTexts[card->effect][1]);

    if (gSaveBlock2Ptr->optionsNoEffectHint && !card->status)
        sign = gText_EmptyString3;
    DrawButton(MOVE_WIN, y, CARD_WIDTH, card->type);
    Print(MOVE_WIN, GetFontIdToFit(card->name, FONT_NARROW, 0, CARD_WIDTH - 32), 29, y, C_TEXT, card->name);
    Print(MOVE_WIN, GetFontIdToFit(sign, FONT_SMALL, 0, 48), 27, y + 9, C_SIGN, sign);
    if (!card->hidePp)
    {
        u8 *end = ConvertIntToDecimalStringN(text, card->pp, STR_CONV_MODE_LEFT_ALIGN, 2);

        *end++ = CHAR_SLASH;
        ConvertIntToDecimalStringN(end, card->maxPp, STR_CONV_MODE_LEFT_ALIGN, 2);
        Print(MOVE_WIN, FONT_SMALL, CARD_WIDTH - 8 - GetStringWidth(FONT_SMALL, text, 0), y + 9, C_PP, text);
    }
}

void Tourmaline_DrawMoveCard(u32 slot, const struct TmMoveCard *card)
{
    u32 y = slot * CARD_HEIGHT;

    if (card != NULL)
    {
        SetLook(slot, card);
        DrawCard(y, card);
    }
    else
    {
        // an empty place: only a thin dark strip
        memset(&sMoveLooks[slot], 0, sizeof(sMoveLooks[slot]));
        sMoveLooks[slot].off = TRUE;
        FillWindowPixelRect(MOVE_WIN, PIXEL_FILL(C_NONE), 0, y, CARD_WIDTH, CARD_HEIGHT);
        for (u32 v = 1; v < CARD_HEIGHT - 2; v++)
        {
            u32 left = (CARD_HEIGHT - 2 - v) * SLANT / (CARD_HEIGHT - 2);
            Row(MOVE_WIN, left, left + CARD_WIDTH - SLANT, y + v, C_LINE);
        }
        FillWindowPixelRect(MOVE_WIN, PIXEL_FILL(C_TAB), CARD_WIDTH / 2 - 4, y + 11, 8, 1);
    }
    Tourmaline_SetMoveCursor(slot, FALSE);
}

// one button for a Z-Move, what it does stands below
void Tourmaline_DrawWideMoveCard(const struct TmMoveCard *card, const u8 *info)
{
    struct TmMoveCard below = {.name = info, .type = card->type, .hidePp = TRUE};

    for (u32 i = 0; i < 4; i++)
        FillBgTilemapBufferRect_Palette0(0, 0, MENU_RIGHT - CARD_TILES - 1, MOVE_MAP_TOP + i * 3, CARD_TILES + 1, 3);
    SetLook(0, card);
    DrawCard(0, card);
    Tourmaline_SetMoveCursor(0, TRUE);

    SetLook(1, &below);
    FillWindowPixelRect(MOVE_WIN, PIXEL_FILL(C_NONE), 0, CARD_HEIGHT, CARD_WIDTH, CARD_HEIGHT);
    for (u32 v = 1; v < CARD_HEIGHT - 2; v++)
    {
        u32 left = (CARD_HEIGHT - 2 - v) * SLANT / (CARD_HEIGHT - 2);
        Row(MOVE_WIN, left, left + CARD_WIDTH - SLANT, CARD_HEIGHT + v, C_LINE);
    }
    Print(MOVE_WIN, GetFontIdToFit(info, FONT_NARROW, 0, CARD_WIDTH - 20), 10, CARD_HEIGHT + 4, C_TEXT, info);
    Tourmaline_SetMoveCursor(1, FALSE);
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
    PlaceButton(MOVE_WIN, slot, CARD_TILES, MOVE_MAP_TOP, MOVE_PALETTE(slot), chosen);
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
