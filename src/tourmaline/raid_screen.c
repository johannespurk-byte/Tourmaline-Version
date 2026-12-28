#include "boss_internal.h"
#include "gpu_regs.h"
#include "palette.h"
#include "menu.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "constants/rgb.h"

// Tourmaline: what the screens before (raid_lobby.c) and after a raid (raid_rewards.c) have in
// common. The background is made here, in the aura colour of the boss (.auraColor), so it needs
// no graphics. Backgrounds: 0 text, 1 panels, 2 crystals that drift by, 3 the colour behind them.

static const u16 sText_Pal[] =
{
    RGB_BLACK, RGB_WHITE, RGB(7, 7, 11), RGB(31, 26, 9), RGB(13, 8, 3), RGB(21, 24, 28), RGB(5, 6, 10),
};
const u8 gRaidTextWhite[] = {0, 1, 2};
const u8 gRaidTextGold[] = {0, 3, 4};
const u8 gRaidTextGrey[] = {0, 5, 6};

// ---------------------------------------------------------------- the background

// colours 1-8: from the light top to the dark bottom, 9: crystals, 10-12: the panels
#define COLOR_CRYSTAL 9
#define COLOR_PANEL   10
#define COLOR_BORDER  11
#define COLOR_TITLE   12

#define TILE_SKY      1             // one for each of the 20 rows
#define TILE_CRYSTAL  21            // 4x4
#define TILE_PANEL    37            // inside, top edge, left edge, corner
#define TILE_TITLE    41            // inside, lower edge

static void SetPixel(u32 tile, u32 x, u32 y, u32 color)
{
    u16 *dest = (u16 *)(BG_CHAR_ADDR(2) + tile * TILE_SIZE_4BPP + y * 4 + (x / 4) * 2);

    *dest = (*dest & ~(0xF << (x % 4 * 4))) | (color << (x % 4 * 4));
}

u16 RaidScreen_Mix(u16 color, s32 strength, s32 add) // strength in 1/32
{
    return RGB(min(31, GET_R(color) * strength / 32 + add), min(31, GET_G(color) * strength / 32 + add),
               min(31, GET_B(color) * strength / 32 + add + 1));
}

void RaidScreen_DrawBackground(void)
{
    static const u8 sDither[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
    u16 *sky = (u16 *)BG_SCREEN_ADDR(28), *crystals = (u16 *)BG_SCREEN_ADDR(29);
    u16 aura = Tourmaline_GetBossAuraColor(), pal[16] = {0};
    u32 i, x, y;

    for (i = 0; i < 8; i++)
        pal[1 + i] = RaidScreen_Mix(aura, 20 - 2 * i, 1);
    pal[COLOR_CRYSTAL] = RaidScreen_Mix(aura, 18, 3);
    pal[COLOR_PANEL] = RaidScreen_Mix(aura, 2, 2);
    pal[COLOR_BORDER] = RaidScreen_Mix(aura, 24, 7);
    pal[COLOR_TITLE] = RaidScreen_Mix(aura, 7, 1);
    LoadPalette(pal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sText_Pal, BG_PLTT_ID(15), sizeof(sText_Pal));

    for (y = 0; y < DISPLAY_HEIGHT; y++)
    {
        u32 shade = y * 7 * 16 / DISPLAY_HEIGHT;

        for (x = 0; x < 8; x++)
            SetPixel(TILE_SKY + y / 8, x, y % 8, 1 + shade / 16 + (shade % 16 > sDither[y % 4][x % 4]));
    }
    for (y = 0; y < 32; y++)
    {
        for (x = 0; x < 32; x++)
        {
            // a small and a large crystal, twice as high as wide
            s32 d1 = abs((s32)x - 8) * 2 + abs((s32)y - 11), d2 = abs((s32)x - 25) * 2 + abs((s32)y - 25);

            if (d1 == 9 || d1 == 10 || (x == 8 && d1 < 9) || d2 == 5 || d2 == 6)
                SetPixel(TILE_CRYSTAL + y / 8 * 4 + x / 8, x % 8, y % 8, COLOR_CRYSTAL);
        }
    }
    for (y = 0; y < 8; y++)
    {
        for (x = 0; x < 8; x++)
        {
            SetPixel(TILE_PANEL, x, y, COLOR_PANEL);
            SetPixel(TILE_PANEL + 1, x, y, y == 0 ? COLOR_BORDER : COLOR_PANEL);
            SetPixel(TILE_PANEL + 2, x, y, x == 0 ? COLOR_BORDER : COLOR_PANEL);
            // a corner that is cut off
            SetPixel(TILE_PANEL + 3, x, y, x + y < 4 ? 0 : (x + y == 4 || x == 0 || y == 0) ? COLOR_BORDER : COLOR_PANEL);
            SetPixel(TILE_TITLE, x, y, COLOR_TITLE);
            SetPixel(TILE_TITLE + 1, x, y, y >= 6 ? COLOR_BORDER : COLOR_TITLE);
        }
    }
    for (i = 0; i < 32 * 32; i++)
    {
        sky[i] = TILE_SKY + min(i / 32, 19);
        crystals[i] = TILE_CRYSTAL + (i / 32 % 4) * 4 + i % 4;
    }
}

void RaidScreen_DrawPanel(u32 left, u32 top, u32 width, u32 height)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(30);
    u32 x, y;

    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            bool32 sideX = (x == 0 || x == width - 1), sideY = (y == 0 || y == height - 1);
            u32 tile = TILE_PANEL + (sideX && sideY ? 3 : sideX ? 2 : sideY ? 1 : 0);

            if (x == width - 1)
                tile |= BG_TILE_H_FLIP(0);
            if (y == height - 1)
                tile |= BG_TILE_V_FLIP(0);
            map[(top + y) * 32 + left + x] = tile;
        }
    }
}

void RaidScreen_DrawTitleBar(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(30);
    u32 x;

    for (x = 0; x < 32; x++)
    {
        map[x] = map[32 + x] = TILE_TITLE;
        map[64 + x] = TILE_TITLE + 1;
    }
}

void RaidScreen_DrawFootBar(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(30);
    u32 x;

    for (x = 0; x < 32; x++)
    {
        map[17 * 32 + x] = (TILE_TITLE + 1) | BG_TILE_V_FLIP(0);
        map[18 * 32 + x] = map[19 * 32 + x] = TILE_TITLE;
    }
}

// a disc of light, 9x8 tiles, inside of a panel
void RaidScreen_DrawGlow(u32 left, u32 top)
{
    static const u8 sDither[2][2] = {{0, 2}, {3, 1}};
    u16 *map = (u16 *)BG_SCREEN_ADDR(30);
    s32 x, y;

    for (y = 0; y < 64; y++)
    {
        for (x = 0; x < 72; x++)
        {
            // 0 in the middle, 32 at the edge
            u32 d = ((x - 36) * (x - 36) * 4 / 5 + (y - 32) * (y - 32)) / 32;
            u32 shade = (d * 5 / 4 + sDither[y & 1][x & 1]) / 4;

            SetPixel(RAID_TILE_GLOW + y / 8 * 9 + x / 8, x % 8, y % 8, shade < 8 ? 1 + shade : COLOR_PANEL);
        }
    }
    for (y = 0; y < 8; y++)
    {
        for (x = 0; x < 9; x++)
            map[(top + y) * 32 + left + x] = RAID_TILE_GLOW + y * 9 + x;
    }
}

void RaidScreen_PrintCentered(u32 window, u32 width, u32 y, u32 font, const u8 *color, const u8 *str)
{
    font = GetFontIdToFit(str, font, 0, width);
    AddTextPrinterParameterized4(window, font, (width - min(width, GetStringWidth(font, str, 0))) / 2, y, 0, 0, color, TEXT_SKIP_DRAW, str);
}

void RaidScreen_Reset(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    CpuFill16(0, gPlttBufferUnfaded, PLTT_SIZE);
    CpuFill16(0, gPlttBufferFaded, PLTT_SIZE);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetPaletteFade();
    gReservedSpritePaletteCount = 0;
}
