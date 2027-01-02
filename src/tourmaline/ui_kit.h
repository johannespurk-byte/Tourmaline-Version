#ifndef GUARD_TOURMALINE_UI_KIT_H
#define GUARD_TOURMALINE_UI_KIT_H

// Tourmaline: a small kit for dark full-screen menus. The whole screen is one window that is
// painted pixel by pixel (cards, bars, words); behind it a gradient and drifting gems in the
// colour of the screen. The trainer card, the Pokédex, the summary and the raid screens use it.
//
//   UiKit_Open(&theme);            black screen, everything is reset
//   UiKit_Header(...); UiKit_Card(...); UiKit_Text(...); create sprites
//   UiKit_Show();                  copies the canvas and fades in
//   every frame: UiKit_Frame();
//   UiKit_FadeOut(); wait for !gPaletteFade.active; UiKit_Close(); SetMainCallback2(...)

#include "global.h"
#include "text.h"
#include "tourmaline_lang.h"

#ifndef TEXT2
#define TEXT2(_name, _en, _de) \
    static const u8 _name##_EN[] = _(_en); \
    static const u8 _name##_DE[] = _(_de)
#define T2(_name) TM_TEXT(_name##_EN, _name##_DE)
#endif

#define UI_WIN 0

// the colours of the canvas (BG palette 15)
enum UiColor
{
    UC_CLEAR,
    UC_WHITE,
    UC_SHADOW,
    UC_GREY,
    UC_DEEP,        // almost black, header and footer
    UC_CARD,
    UC_CARD2,       // a lighter card, or a row
    UC_BORDER,
    UC_ACCENT,      // from the theme
    UC_ACCENT2,     // from the theme, darker
    UC_GOLD,
    UC_RED,
    UC_GREEN,
    UC_BLUE,
    UC_PINK,
    UC_FREE,        // for the screen
};

struct UiTheme
{
    u16 accent;     // light: bars, chosen rows, lines
    u16 accent2;    // the colour of the background at the top left
};

// a painted background (make_ui_art.py)
struct UiArt
{
    const u32 *gfx;
    const u16 *pal;
    const u8 *map;      // the palette of each tile
    u8 palettes;
    bool8 gems;         // outlines of gems drift over it
};

extern const struct UiArt gUiArt_Dex;
extern const struct UiArt gUiArt_Pass;
extern const struct UiArt gUiArt_Journal;
extern const struct UiArt gUiArt_Options;
extern const struct UiArt gUiArt_Harbour;

extern const struct UiTheme gUiTheme_Mint;
extern const struct UiTheme gUiTheme_Plum;
extern const struct UiTheme gUiTheme_Gold;
#define TOURMALINE_MENU_COLORS 8
extern const struct UiTheme gTourmalineMenuColors[TOURMALINE_MENU_COLORS]; // for optionsMenuColor; in tourmaline_start_menu.c

// text colours
extern const u8 gUiWhite[3];
extern const u8 gUiGrey[3];
extern const u8 gUiAccent[3];
extern const u8 gUiGold[3];
extern const u8 gUiRed[3];
extern const u8 gUiGreen[3];
extern const u8 gUiPink[3];
extern const u8 gUiBlue[3];
extern const u8 gUiDark[3];     // on a light ground
extern const u8 gUiChip[3];     // the same without a shadow, for coloured chips

void UiKit_Open(const struct UiTheme *theme);
void UiKit_OpenKeepTasks(const struct UiTheme *theme); // for screens that come in the middle of something else
void UiKit_TypeTheme(struct UiTheme *theme, u32 type);  // the colours of a type
void UiKit_SetTheme(const struct UiTheme *theme);   // while it is open; not during a fade
void UiKit_SetArt(const struct UiArt *art);          // before _Open; for this one screen
void UiKit_SetColor(u32 color, u16 value);            // another colour for the canvas; after _Open
void UiKit_Show(void);
void UiKit_VBlank(void);                             // for a VBlank callback that does more
void UiKit_Frame(void);
void UiKit_FadeOut(void);
void UiKit_Shake(u32 frames);                         // the canvas trembles
void UiKit_Close(void);

void UiKit_Clear(void);
void UiKit_Copy(void);
void UiKit_Rect(s32 x, s32 y, s32 width, s32 height, u32 color);
void UiKit_Card(s32 x, s32 y, s32 width, s32 height, u32 fill, u32 border); // cut like a gem
void UiKit_Chip(s32 x, s32 y, s32 width, s32 height, u32 fill);             // a small label
void UiKit_Slant(s32 x, s32 y, s32 width, s32 height, u32 fill, u32 edge);    // a slanted button, as in battle
void UiKit_Gem(s32 x, s32 y, s32 size, u32 fill, u32 border);               // a diamond
void UiKit_Bar(s32 x, s32 y, s32 width, s32 height, u32 value, u32 max, u32 color);
void UiKit_Line(s32 x0, s32 y0, s32 x1, s32 y1, u32 color);
void UiKit_Header(const u8 *title, const u8 *right);
void UiKit_Footer(const u8 *help);

void UiKit_Text(s32 x, s32 y, u32 font, const u8 *color, const u8 *str);
void UiKit_TextFit(s32 x, s32 y, u32 font, const u8 *color, const u8 *str, s32 width);
void UiKit_TextBlock(s32 x, s32 y, u32 font, const u8 *color, const u8 *str, s32 width, u32 lines, s32 lineHeight); // breaks the lines anew
void UiKit_TextRight(s32 right, s32 y, u32 font, const u8 *color, const u8 *str);
void UiKit_TextCenter(s32 middle, s32 y, u32 font, const u8 *color, const u8 *str, s32 width);
void UiKit_Ball(s32 x, s32 y);                  // 9x9, for what has been caught
void UiKit_ScrollBar(s32 y, s32 height, s32 place, s32 last); // at the right edge
void UiKit_Number(s32 right, s32 y, u32 font, const u8 *color, u32 number);
u16 UiKit_Mix(u16 color, u16 with, u32 strength); // 0-32: how much of the second one

void UiKit_ResetSprites(void);                  // all of them, with their graphics
u32 UiKit_MonPic(enum Species species, bool32 shiny, u32 personality, s32 x, s32 y); // one at a time; middle at x/y
void UiKit_PlayerPic(s32 x, s32 y);             // the same place as the one above
u32 UiKit_TypeIcon(u32 type, s32 x, s32 y);     // a sprite, middle at x/y; the first call loads the graphics
void UiKit_LoadTypeIcons(void);                   // only the pictures, in the language of the game

#endif // GUARD_TOURMALINE_UI_KIT_H
