#include "ui_kit.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "line_break.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "pokemon_summary_screen.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "tourmaline_names.h"
#include "trainer.h"
#include "trainer_pokemon_sprites.h"
#include "type_icons.h"
#include "window.h"
#include "battle_main.h"
#include "constants/rgb.h"

// Tourmaline: see ui_kit.h. BG0 is the canvas, BG2 the gems that drift by, BG3 the
// background: a picture from make_ui_art.py, or the crystals in the colour of the theme.

#define PIC_PALETTE   12
#define TYPE_PALETTE  13    // and the two after it

#define TILE_GEMS     640   // 8x8 tiles, behind the picture

static EWRAM_DATA const struct UiArt *sArt = NULL; // for the next screen
static EWRAM_DATA u16 sAccent = 0;
static EWRAM_DATA u16 sScroll = 0;
static EWRAM_DATA bool8 sTypesLoaded = FALSE;
static EWRAM_DATA bool8 sKeepTasks = FALSE;
static EWRAM_DATA bool8 sHoldSprites = FALSE; // the old picture stays until the new one is complete
static EWRAM_DATA bool8 sPicIsPlayer = FALSE;
static EWRAM_DATA u8 sFly = 0;      // the canvas flies in, its lines one after the other; 0 = it is there
static EWRAM_DATA u8 sShake = 0;
static EWRAM_DATA u16 sPic = 0; // its sprite + 1; 0 = none

const struct UiTheme gUiTheme_Mint = {RGB(6, 30, 20), RGB(0, 17, 17)};
const struct UiTheme gUiTheme_Plum = {RGB(31, 14, 24), RGB(17, 5, 18)};
const struct UiTheme gUiTheme_Gold = {RGB(31, 24, 8), RGB(18, 9, 6)};

const u8 gUiWhite[3] = {0, UC_WHITE, UC_SHADOW};
const u8 gUiGrey[3] = {0, UC_GREY, UC_SHADOW};
const u8 gUiAccent[3] = {0, UC_ACCENT, UC_SHADOW};
const u8 gUiGold[3] = {0, UC_GOLD, UC_SHADOW};
const u8 gUiRed[3] = {0, UC_RED, UC_SHADOW};
const u8 gUiGreen[3] = {0, UC_GREEN, UC_SHADOW};
const u8 gUiPink[3] = {0, UC_PINK, UC_SHADOW};
const u8 gUiBlue[3] = {0, UC_BLUE, UC_SHADOW};
const u8 gUiDark[3] = {0, UC_DEEP, UC_ACCENT2};
const u8 gUiChip[3] = {0, UC_DEEP, UC_CLEAR};

static const u32 sTypesDe_Gfx[] = INCGFX_U32("graphics/tourmaline_ui/types_de.png", ".4bpp.smol");
static const struct CompressedSpriteSheet sTypesDe_Sheet = {sTypesDe_Gfx, NUMBER_OF_MON_TYPES * 0x100, 30002} /* TAG_MOVE_TYPES in pokemon_summary_screen.c */;

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .priority = 1},
    {.bg = 1, .charBaseIndex = 2, .mapBaseIndex = 28, .priority = 0},
    {.bg = 2, .charBaseIndex = 2, .mapBaseIndex = 30, .priority = 2},
    {.bg = 3, .charBaseIndex = 2, .mapBaseIndex = 29, .priority = 3},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [UI_WIN] = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 30, .height = 20, .paletteNum = 15, .baseBlock = 1},
    DUMMY_WIN_TEMPLATE,
};

// ---------------------------------------------------------------- the background

static const u32 sCrystal_Gfx[] = INCGFX_U32("graphics/tourmaline_ui/crystal.png", ".4bpp.smol");
static const u32 sGems_Gfx[] = INCGFX_U32("graphics/tourmaline_ui/gems.png", ".4bpp.smol");

static const u32 sDex_Gfx[] = INCGFX_U32("graphics/tourmaline_ui/dex.png", ".4bpp.smol");
static const u16 sDex_Pal[] = INCBIN_U16("graphics/tourmaline_ui/dex_pal.bin");
static const u8 sDex_Map[] = INCBIN_U8("graphics/tourmaline_ui/dex_map.bin");
const struct UiArt gUiArt_Dex = {sDex_Gfx, sDex_Pal, sDex_Map, 4, FALSE};
static const u32 sPass_Gfx[] = INCGFX_U32("graphics/tourmaline_ui/pass.png", ".4bpp.smol");
static const u16 sPass_Pal[] = INCBIN_U16("graphics/tourmaline_ui/pass_pal.bin");
static const u8 sPass_Map[] = INCBIN_U8("graphics/tourmaline_ui/pass_map.bin");
const struct UiArt gUiArt_Pass = {sPass_Gfx, sPass_Pal, sPass_Map, 5, TRUE};
static const u32 sJournal_Gfx[] = INCGFX_U32("graphics/tourmaline_ui/journal.png", ".4bpp.smol");
static const u16 sJournal_Pal[] = INCBIN_U16("graphics/tourmaline_ui/journal_pal.bin");
static const u8 sJournal_Map[] = INCBIN_U8("graphics/tourmaline_ui/journal_map.bin");
const struct UiArt gUiArt_Journal = {sJournal_Gfx, sJournal_Pal, sJournal_Map, 4, FALSE};
static const u32 sOptions_Gfx[] = INCGFX_U32("graphics/tourmaline_ui/options.png", ".4bpp.smol");
static const u16 sOptions_Pal[] = INCBIN_U16("graphics/tourmaline_ui/options_pal.bin");
static const u8 sOptions_Map[] = INCBIN_U8("graphics/tourmaline_ui/options_map.bin");
const struct UiArt gUiArt_Options = {sOptions_Gfx, sOptions_Pal, sOptions_Map, 3, TRUE};
static const u32 sHarbour_Gfx[] = INCGFX_U32("graphics/tourmaline_ui/harbour.png", ".4bpp.smol");
static const u16 sHarbour_Pal[] = INCBIN_U16("graphics/tourmaline_ui/harbour_pal.bin");
static const u8 sHarbour_Map[] = INCBIN_U8("graphics/tourmaline_ui/harbour_map.bin");
const struct UiArt gUiArt_Harbour = {sHarbour_Gfx, sHarbour_Pal, sHarbour_Map, 7, FALSE};

u16 UiKit_Mix(u16 color, u16 with, u32 strength)
{
    u32 rest = 32 - strength;

    return RGB((GET_R(color) * rest + GET_R(with) * strength) / 32,
               (GET_G(color) * rest + GET_G(with) * strength) / 32,
               (GET_B(color) * rest + GET_B(with) * strength) / 32);
}

void UiKit_SetTheme(const struct UiTheme *theme)
{
    u16 pal[16] = {0};
    u32 i;

    sAccent = theme->accent;
    if (sArt == NULL)
    {
        for (i = 1; i < 16; i++) // from the night to the colour of the screen and on to white
            pal[i] = i < 10 ? UiKit_Mix(RGB(1, 1, 4), theme->accent2, (i - 1) * 30 / 9) : UiKit_Mix(theme->accent2, UiKit_Mix(theme->accent, RGB_WHITE, 12), (i - 9) * 5);
        LoadPalette(pal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    }
    for (i = 0; i < 16; i++)
        pal[i] = theme->accent;
    LoadPalette(pal, BG_PLTT_ID(14), PLTT_SIZE_4BPP); // the gems

    pal[UC_CLEAR] = RGB_BLACK;
    pal[UC_WHITE] = RGB_WHITE;
    pal[UC_SHADOW] = RGB(3, 3, 6);
    pal[UC_GREY] = RGB(20, 21, 26);
    pal[UC_DEEP] = RGB(2, 2, 5);
    pal[UC_CARD] = UiKit_Mix(RGB(4, 4, 8), theme->accent2, 5);
    pal[UC_CARD2] = UiKit_Mix(RGB(7, 7, 12), theme->accent2, 9);
    pal[UC_BORDER] = UiKit_Mix(RGB(11, 11, 17), theme->accent, 8);
    pal[UC_ACCENT] = theme->accent;
    pal[UC_ACCENT2] = UiKit_Mix(theme->accent, RGB(3, 3, 7), 17);
    pal[UC_GOLD] = RGB(31, 25, 9);
    pal[UC_RED] = RGB(31, 11, 12);
    pal[UC_GREEN] = RGB(10, 29, 13);
    pal[UC_BLUE] = RGB(12, 21, 31);
    pal[UC_PINK] = RGB(31, 14, 23);
    pal[UC_FREE] = RGB(16, 12, 28);
    LoadPalette(pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
}

static void DrawBackground(void)
{
    u16 *sky = (u16 *)BG_SCREEN_ADDR(29), *gems = (u16 *)BG_SCREEN_ADDR(30);
    u32 x, y;

    DecompressDataWithHeaderVram(sArt ? sArt->gfx : sCrystal_Gfx, (void *)BG_CHAR_ADDR(2));
    for (y = 0; y < 20; y++)
    {
        for (x = 0; x < 30; x++)
            sky[y * 32 + x] = (y * 30 + x) | (sArt ? sArt->map[y * 30 + x] << 12 : 0);
        sky[y * 32 + 30] = sky[y * 32 + 29]; // for pictures that sway
        sky[y * 32 + 31] = sky[y * 32];
    }
    if (sArt)
        LoadPalette(sArt->pal, BG_PLTT_ID(0), sArt->palettes * PLTT_SIZE_4BPP);
    if (sArt && !sArt->gems)
        return;
    DecompressDataWithHeaderVram(sGems_Gfx, (void *)(BG_CHAR_ADDR(2) + TILE_GEMS * TILE_SIZE_4BPP));
    for (x = 0; x < 32 * 32; x++)
        gems[x] = (TILE_GEMS + (x / 32 % 8) * 8 + x % 8) | (14 << 12);
}

void UiKit_SetArt(const struct UiArt *art)
{
    sArt = art;
}

void UiKit_SetColor(u32 color, u16 value)
{
    LoadPalette(&value, BG_PLTT_ID(15) + color, sizeof(value));
}

// ---------------------------------------------------------------- the canvas flies in

#define FLY_FRAMES 22
#define FLY_WAY    72

// every line has its own place, written by a DMA in each HBlank. The upper lines arrive first.
static s32 GetFlyPlace(s32 y)
{
    s32 rest = sFly - 1 - 7 + max(0, min(y, DISPLAY_HEIGHT - 1)) / 8 * 8 * 7 / DISPLAY_HEIGHT;

    rest = max(0, min(14, rest));
    return rest * rest * FLY_WAY / (14 * 14);
}

static void PrepareFly(void)
{
    u32 y;
    u16 *lines = gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer];

    for (y = 0; y < DISPLAY_HEIGHT; y++)
        lines[y] = -GetFlyPlace(y);
}

// the sprites come along with the lines they stand on
static void MoveSprites(s32 way)
{
    u32 i;

    for (i = 0; sFly != 0 && i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse)
            gSprites[i].x2 += way * GetFlyPlace(gSprites[i].y);
    }
}

static void StartFly(void)
{
    static const struct ScanlineEffectParams sParams = {&REG_BG0HOFS, SCANLINE_EFFECT_DMACNT_16BIT, 1, 0};

    if (gSaveBlock2Ptr->optionsNoMenuMotion)
        return;
    sFly = FLY_FRAMES;
    ScanlineEffect_Clear();
    PrepareFly();
    gScanlineEffect.srcBuffer = 1;
    PrepareFly();
    gScanlineEffect.srcBuffer = 0;
    ScanlineEffect_SetParams(sParams);
}

void UiKit_Shake(u32 frames)
{
    sShake = frames;
}

// ---------------------------------------------------------------- opening and closing

void UiKit_VBlank(void)
{
    if (!sHoldSprites)
    {
        LoadOam();
        ProcessSpriteCopyRequests();
        TransferPlttBuffer();
    }
    if (sFly != 0)
        ScanlineEffect_InitHBlankDmaTransfer();
    else
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, sShake == 0 ? 0 : (sShake & 2 ? sShake / 3 + 1 : 512 - sShake / 3 - 1) % 512);
    SetGpuReg(REG_OFFSET_BG2HOFS, sScroll / 4);
    SetGpuReg(REG_OFFSET_BG2VOFS, (512 - sScroll / 6 % 512) % 512);
}

static void OpenScreen(const struct UiTheme *theme)
{
    u32 i;

    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    CpuFill16(0, gPlttBufferUnfaded, PLTT_SIZE);
    CpuFill16(0, gPlttBufferFaded, PLTT_SIZE);
    ScanlineEffect_Stop();
    if (!sKeepTasks)
        ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetPaletteFade();
    gReservedSpritePaletteCount = 0;
    sTypesLoaded = FALSE;
    sPic = 0;
    sScroll = 0;
    sFly = sShake = 0;

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    for (i = 0; i < 4; i++)
    {
        ChangeBgX(i, 0, BG_COORD_SET);
        ChangeBgY(i, 0, BG_COORD_SET);
    }
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    DrawBackground();
    UiKit_SetTheme(theme);
    FillWindowPixelBuffer(UI_WIN, PIXEL_FILL(0));
    PutWindowTilemap(UI_WIN);
}

void UiKit_Open(const struct UiTheme *theme)
{
    sKeepTasks = FALSE;
    OpenScreen(theme);
}

void UiKit_OpenKeepTasks(const struct UiTheme *theme)
{
    sKeepTasks = TRUE;
    OpenScreen(theme);
}

void UiKit_TypeTheme(struct UiTheme *theme, u32 type)
{
    u16 color = gTypesInfo[type].teraTypeRGBValue;

    if (type == TYPE_NONE || type == TYPE_MYSTERY)
        color = RGB(20, 20, 24);
    theme->accent = UiKit_Mix(color, RGB_WHITE, 8);
    theme->accent2 = UiKit_Mix(color, RGB(5, 3, 12), 14);
}

void UiKit_Show(void)
{
    CopyBgTilemapBufferToVram(0);
    UiKit_Copy();
    ShowBg(0);
    if (sArt == NULL || sArt->gems)
        ShowBg(2);
    ShowBg(3);
    SetGpuReg(REG_OFFSET_DISPCNT, GetGpuReg(REG_OFFSET_DISPCNT) | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG0 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(3, 14));
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    StartFly();
    SetVBlankCallback(UiKit_VBlank);
}

void UiKit_Frame(void)
{
    sScroll++;
    if (sShake != 0)
        sShake--;
    if (sFly != 0)
    {
        if (--sFly == 0)
            ScanlineEffect_Stop();
        else
            PrepareFly();
    }
    RunTasks();
    RunTextPrinters();
    AnimateSprites();
    MoveSprites(1);
    BuildOamBuffer();
    MoveSprites(-1);
    sHoldSprites = FALSE;
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

void UiKit_FadeOut(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

void UiKit_Close(void)
{
    SetVBlankCallback(NULL);
    ScanlineEffect_Stop();
    sFly = 0;
    if (!sKeepTasks)
        ResetTasks();
    UiKit_ResetSprites();
    sArt = NULL;
    FreeAllWindowBuffers();
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
}

// ---------------------------------------------------------------- painting

void UiKit_Clear(void)
{
    FillWindowPixelBuffer(UI_WIN, PIXEL_FILL(0));
}

void UiKit_Copy(void)
{
    CopyWindowToVram(UI_WIN, COPYWIN_GFX);
}

void UiKit_Rect(s32 x, s32 y, s32 width, s32 height, u32 color)
{
    if (x < 0)
        width += x, x = 0;
    if (y < 0)
        height += y, y = 0;
    if (x + width > DISPLAY_WIDTH)
        width = DISPLAY_WIDTH - x;
    if (y + height > DISPLAY_HEIGHT)
        height = DISPLAY_HEIGHT - y;
    if (width > 0 && height > 0)
        FillWindowPixelRect(UI_WIN, PIXEL_FILL(color), x, y, width, height);
}

static void RoundShape(s32 x, s32 y, s32 width, s32 height, s32 cut, u32 color)
{
    static const u8 sInset[4][4] = {{0}, {1}, {2, 1}, {3, 1, 1}};
    s32 i;

    for (i = 0; i < cut; i++)
    {
        UiKit_Rect(x + sInset[cut][i], y + i, width - 2 * sInset[cut][i], 1, color);
        UiKit_Rect(x + sInset[cut][i], y + height - 1 - i, width - 2 * sInset[cut][i], 1, color);
    }
    UiKit_Rect(x, y + cut, width, height - 2 * cut, color);
}

// a plate of glass: round corners, a light edge at the top, a shadow below
void UiKit_Card(s32 x, s32 y, s32 width, s32 height, u32 fill, u32 border)
{
    s32 cut = height < 14 ? 2 : 3;

    RoundShape(x, y, width, height, cut, border);
    RoundShape(x + 1, y + 1, width - 2, height - 2, cut - 1, fill);
    if (height >= 14 && border != UC_CARD2)
    {
        UiKit_Rect(x + 4, y + 1, width - 8, 1, fill == UC_ACCENT2 ? UC_ACCENT : UC_CARD2);
        UiKit_Rect(x + 3, y + height - 1, width - 6, 1, fill == UC_ACCENT2 ? UC_WHITE : UC_SHADOW);
    }
}

void UiKit_Chip(s32 x, s32 y, s32 width, s32 height, u32 fill)
{
    RoundShape(x, y, width, height, 3, fill);
}

void UiKit_Slant(s32 x, s32 y, s32 width, s32 height, u32 fill, u32 edge)
{
    s32 i;

    for (i = 0; i < height; i++)
    {
        s32 left = x + (height - 1 - i) / 3;

        UiKit_Rect(left, y + i, width, 1, i == 0 || i == height - 1 ? UC_DEEP : fill);
        UiKit_Rect(left, y + i, 3, 1, edge);
    }
    UiKit_Rect(x + (height - 2) / 3 + 3, y + 1, width - 3, 1, edge == UC_WHITE ? UC_WHITE : UC_BORDER);
}

void UiKit_Gem(s32 x, s32 y, s32 size, u32 fill, u32 border)
{
    s32 i;

    for (i = 0; i < size; i++)
    {
        s32 half = (i < size / 2 ? i : size - 1 - i) + 1;

        UiKit_Rect(x + size / 2 - half, y + i, half * 2, 1, border);
        if (half > 1)
            UiKit_Rect(x + size / 2 - half + 1, y + i, half * 2 - 2, 1, fill);
    }
}

void UiKit_Bar(s32 x, s32 y, s32 width, s32 height, u32 value, u32 max, u32 color)
{
    s32 filled = max == 0 ? 0 : min(value, max) * (width - 2) / max;

    if (filled == 0 && value != 0)
        filled = 1;
    UiKit_Rect(x + 1, y, width - 2, height, UC_DEEP);
    UiKit_Rect(x, y + 1, width, height - 2, UC_DEEP);
    UiKit_Rect(x + 1, y + 1, filled, height - 2, color);
}

void UiKit_Ball(s32 x, s32 y)
{
    static const u8 sInset[9] = {3, 1, 1, 0, 0, 0, 1, 1, 3};
    s32 i;

    for (i = 0; i < 9; i++)
        UiKit_Rect(x + sInset[i], y + i, 9 - 2 * sInset[i], 1, i < 4 ? UC_RED : i == 4 ? UC_DEEP : UC_WHITE);
    UiKit_Rect(x + 3, y + 3, 3, 3, UC_DEEP);
    UiKit_Rect(x + 4, y + 4, 1, 1, UC_WHITE);
}

void UiKit_Line(s32 x0, s32 y0, s32 x1, s32 y1, u32 color)
{
    s32 dx = abs(x1 - x0), dy = -abs(y1 - y0), sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1, error = dx + dy, twice;

    if (dx == 0 || dy == 0)
    {
        UiKit_Rect(min(x0, x1), min(y0, y1), dx + 1, 1 - dy, color);
        return;
    }
    while (TRUE)
    {
        UiKit_Rect(x0, y0, 1, 1, color);
        if (x0 == x1 && y0 == y1)
            return;
        twice = 2 * error;
        if (twice >= dy)
        {
            error += dy;
            x0 += sx;
        }
        if (twice <= dx)
        {
            error += dx;
            y0 += sy;
        }
    }
}

void UiKit_Header(const u8 *title, const u8 *right)
{
    s32 width = min(150, GetStringWidth(FONT_NORMAL, title, 0) + 20);

    if (sArt == NULL)
    {
        UiKit_Rect(0, 0, DISPLAY_WIDTH, 17, UC_DEEP);
        UiKit_Rect(0, 17, DISPLAY_WIDTH, 1, UC_CARD2);
        UiKit_Rect(0, 16, width, 2, UC_ACCENT); // the title is underlined
        UiKit_Gem(4, 4, 9, UC_ACCENT, UC_WHITE);
        UiKit_TextFit(16, 1, FONT_NORMAL, gUiWhite, title, 140);
    }
    else
    {
        UiKit_TextFit(sArt == &gUiArt_Dex ? 47 : 14, sArt == &gUiArt_Dex ? 1 : 8, FONT_NORMAL, gUiWhite, title, 140);
    }
    if (right != NULL)
        UiKit_TextRight(sArt == &gUiArt_Pass ? 228 : 234, sArt == NULL || sArt == &gUiArt_Dex ? 2 : 9, FONT_SMALL, sArt == NULL ? gUiGrey : gUiWhite, right);
}

void UiKit_Footer(const u8 *help)
{
    if (sArt == NULL)
    {
        UiKit_Rect(0, 147, DISPLAY_WIDTH, 1, UC_BORDER);
        UiKit_Rect(0, 148, DISPLAY_WIDTH, 12, UC_DEEP);
    }
    UiKit_TextFit(5, 147, FONT_SMALL, sArt == NULL ? gUiGrey : gUiWhite, help, 230);
}

// ---------------------------------------------------------------- words

void UiKit_Text(s32 x, s32 y, u32 font, const u8 *color, const u8 *str)
{
    AddTextPrinterParameterized4(UI_WIN, font, x, y, 0, 0, color, TEXT_SKIP_DRAW, str);
}

void UiKit_TextFit(s32 x, s32 y, u32 font, const u8 *color, const u8 *str, s32 width)
{
    font = GetFontIdToFit(str, font, 0, width);
    if (GetStringWidth(font, str, 0) > width) // even the narrowest one is too wide: the small family
        font = GetFontIdToFit(str, FONT_SMALL, 0, width);
    UiKit_Text(x, y, font, color, str);
}

// The German descriptions were broken by hand ("pu-\nrem Gold"): takes such a hyphen out again.
// "zwei-\nbis fünfmal" and "Feuer-\nund ..." keep theirs.
void Tourmaline_JoinBrokenWords(u8 *str)
{
    static const u8 sText_Bis[] = _("bis ");
    static const u8 sText_Und[] = _("und ");
    static const u8 sText_Oder[] = _("oder ");
    u8 *dest = str;

    for (; *str != EOS; str++)
    {
        if (str[0] == CHAR_HYPHEN && str[1] == CHAR_NEWLINE
         && ((str[2] >= CHAR_a && str[2] <= CHAR_z) || (str[2] >= CHAR_a_DIAERESIS && str[2] <= CHAR_u_DIAERESIS))
         && StringCompareN(&str[2], sText_Bis, 4) && StringCompareN(&str[2], sText_Und, 4) && StringCompareN(&str[2], sText_Oder, 5))
            str++;
        else
            *dest++ = *str;
    }
    *dest = EOS;
}

void UiKit_TextBlock(s32 x, s32 y, u32 font, const u8 *color, const u8 *str, s32 width, u32 lines, s32 lineHeight)
{
    str = Tourmaline_SkipFontCode(str);
    StringCopy(gStringVar4, str);
    if (Tourmaline_IsGerman())
        Tourmaline_JoinBrokenWords(gStringVar4);
    StripLineBreaks(gStringVar4);
    BreakStringNaive(gStringVar4, width, lines, font, HIDE_SCROLL_PROMPT);
    AddTextPrinterParameterized4(UI_WIN, font, x, y, 0, lineHeight - GetFontAttribute(font, FONTATTR_MAX_LETTER_HEIGHT), color, TEXT_SKIP_DRAW, gStringVar4);
}

void UiKit_TextRight(s32 right, s32 y, u32 font, const u8 *color, const u8 *str)
{
    UiKit_Text(right - GetStringWidth(font, str, 0), y, font, color, str);
}

void UiKit_TextCenter(s32 middle, s32 y, u32 font, const u8 *color, const u8 *str, s32 width)
{
    font = GetFontIdToFit(str, font, 0, width);
    UiKit_Text(middle - GetStringWidth(font, str, 0) / 2, y, font, color, str);
}

void UiKit_ScrollBar(s32 y, s32 height, s32 place, s32 last)
{
    UiKit_Rect(234, y, 3, height, UC_DEEP);
    UiKit_Rect(234, y + (height - 14) * place / max(1, last), 3, 14, UC_ACCENT);
}

void UiKit_Number(s32 right, s32 y, u32 font, const u8 *color, u32 number)
{
    u8 str[12];

    ConvertIntToDecimalStringN(str, number, STR_CONV_MODE_LEFT_ALIGN, 8);
    UiKit_TextRight(right, y, font, color, str);
}

// ---------------------------------------------------------------- sprites

static void FreePic(void)
{
    if (sPic == 0)
        return;
    if (sPicIsPlayer)
        FreeAndDestroyTrainerPicSprite(sPic - 1);
    else
        FreeAndDestroyMonPicSprite(sPic - 1);
    sPic = 0;
}

void UiKit_ResetSprites(void)
{
    sHoldSprites = TRUE;
    FreePic();
    ResetSpriteData();
    FreeAllSpritePalettes();
    sTypesLoaded = FALSE;
}

u32 UiKit_MonPic(enum Species species, bool32 shiny, u32 personality, s32 x, s32 y)
{
    FreePic();
    sPicIsPlayer = FALSE;
    sPic = CreateMonPicSprite(species, shiny, personality, TRUE, x, y, PIC_PALETTE, TAG_NONE) + 1;
    if (sPic != 0)
        gSprites[sPic - 1].oam.priority = 0;
    return sPic == 0 ? 0xFFFF : sPic - 1;
}

void UiKit_PlayerPic(s32 x, s32 y)
{
    FreePic();
    sPicIsPlayer = TRUE;
    sPic = CreateTrainerPicSprite(GetPlayerTrainerPic(gSaveBlock2Ptr->playerGender, GAME_VERSION), TRUE, x, y, PIC_PALETTE, TAG_NONE) + 1;
}

// only the pictures; the palettes are gMoveTypes_Pal
void UiKit_LoadTypeIcons(void)
{
    LoadCompressedSpriteSheet(Tourmaline_IsGerman() ? &sTypesDe_Sheet : &gSpriteSheet_MoveTypes);
}

u32 UiKit_TypeIcon(u32 type, s32 x, s32 y)
{
    u32 id;

    if (!sTypesLoaded)
    {
        UiKit_LoadTypeIcons();
        LoadPalette(gMoveTypes_Pal, OBJ_PLTT_ID(TYPE_PALETTE), 3 * PLTT_SIZE_4BPP);
        sTypesLoaded = TRUE;
    }
    id = CreateSprite(&gSpriteTemplate_MoveTypes, x, y, 2);
    if (id == MAX_SPRITES)
        return id;
    StartSpriteAnim(&gSprites[id], type);
    gSprites[id].oam.paletteNum = gTypesInfo[type].palette;
    gSprites[id].oam.priority = 0;
    return id;
}
