#include "boss_internal.h"
#include "bg.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "item.h"
#include "item_icon.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Tourmaline: the screen with the rewards after a raid. raid_loot.c hands them out and writes them
// down in gTmRaidLoot, this screen only shows them. The background is made here, in the aura
// colour of the boss (.auraColor), so it needs no graphics.

EWRAM_DATA struct RaidLoot gTmRaidLoot = {0};

#define ROWS_PER_PAGE   4
#define ROW_HEIGHT      24
#define FRAMES_PER_ROW  14
#define TAG_ICON        0x6A00
#define PIC_PALETTE     15

enum { WIN_TITLE, WIN_BOSS, WIN_LIST, WIN_FOOT };

struct RewardScreen
{
    u8 state;
    u8 timer;
    u8 shown;                       // rewards that have already appeared
    u8 page;
    u16 scroll;
    u16 picSprite;
    u8 icons[ROWS_PER_PAGE];        // sprite ids
};

enum { STATE_FADE_IN, STATE_REVEAL, STATE_WAIT, STATE_FADE_OUT };

static EWRAM_DATA struct RewardScreen *sScreen = NULL;

TEXT2(sText_Title,   "RAID CONQUERED!", "RAID GEMEISTERT!");
TEXT2(sText_First,   "First win!", "Erster Sieg!");
TEXT2(sText_Fast,    "Quick win!", "Schneller Sieg!");
TEXT2(sText_NoFaint, "No faints!", "Ohne K. O.!");
TEXT2(sText_Money,   "Money", "Geld");
TEXT2(sText_ToPC,    " (in the PC)", " (im PC)");
TEXT2(sText_Next,    "{A_BUTTON} More", "{A_BUTTON} Mehr");
TEXT2(sText_Close,   "{A_BUTTON} Continue", "{A_BUTTON} Weiter");
static const u8 sText_Level[] = _("Lv. ");
static const u8 sText_Times[] = _("×");
static const u8 sText_Yen[] = _("¥");
static const u8 sText_Gap[] = _("  ");

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .priority = 0}, // text
    {.bg = 1, .charBaseIndex = 2, .mapBaseIndex = 30, .priority = 1}, // the panels
    {.bg = 2, .charBaseIndex = 2, .mapBaseIndex = 29, .priority = 2}, // crystals that drift by
    {.bg = 3, .charBaseIndex = 2, .mapBaseIndex = 28, .priority = 3}, // the colour behind them
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TITLE] = {.bg = 0, .tilemapLeft = 0,  .tilemapTop = 0,  .width = 30, .height = 3,  .paletteNum = 15, .baseBlock = 1},
    [WIN_BOSS]  = {.bg = 0, .tilemapLeft = 2,  .tilemapTop = 13, .width = 9,  .height = 5,  .paletteNum = 15, .baseBlock = 91},
    [WIN_LIST]  = {.bg = 0, .tilemapLeft = 17, .tilemapTop = 4,  .width = 12, .height = 13, .paletteNum = 15, .baseBlock = 136},
    [WIN_FOOT]  = {.bg = 0, .tilemapLeft = 12, .tilemapTop = 17, .width = 17, .height = 2,  .paletteNum = 15, .baseBlock = 305},
    DUMMY_WIN_TEMPLATE,
};

static const u16 sText_Pal[] =
{
    RGB_BLACK, RGB_WHITE, RGB(7, 7, 11), RGB(31, 26, 9), RGB(13, 8, 3), RGB(21, 24, 28), RGB(5, 6, 10),
};
static const u8 sWhite[] = {0, 1, 2};
static const u8 sGold[] = {0, 3, 4};
static const u8 sGrey[] = {0, 5, 6};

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

static u16 Mix(u16 color, s32 strength, s32 add) // strength in 1/32
{
    return RGB(min(31, GET_R(color) * strength / 32 + add), min(31, GET_G(color) * strength / 32 + add),
               min(31, GET_B(color) * strength / 32 + add + 1));
}

static void DrawBackground(void)
{
    static const u8 sDither[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
    u16 *sky = (u16 *)BG_SCREEN_ADDR(28), *crystals = (u16 *)BG_SCREEN_ADDR(29);
    u16 aura = Tourmaline_GetBossAuraColor(), pal[16] = {0};
    u32 i, x, y;

    for (i = 0; i < 8; i++)
        pal[1 + i] = Mix(aura, 20 - 2 * i, 1);
    pal[COLOR_CRYSTAL] = Mix(aura, 18, 3);
    pal[COLOR_PANEL] = Mix(aura, 2, 2);
    pal[COLOR_BORDER] = Mix(aura, 24, 7);
    pal[COLOR_TITLE] = Mix(aura, 7, 1);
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

static void DrawPanel(u32 left, u32 top, u32 width, u32 height)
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

static void DrawPanels(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(30);
    u32 x;

    for (x = 0; x < 32; x++)
    {
        map[x] = map[32 + x] = TILE_TITLE;
        map[64 + x] = TILE_TITLE + 1;
    }
    DrawPanel(1, 4, 11, 15);
    DrawPanel(13, 4, 16, 13);
}

// ---------------------------------------------------------------- the words

static void PrintCentered(u32 window, u32 width, u32 y, u32 font, const u8 *color, const u8 *str)
{
    font = GetFontIdToFit(str, font, 0, width);
    AddTextPrinterParameterized4(window, font, (width - min(width, GetStringWidth(font, str, 0))) / 2, y, 0, 0, color, TEXT_SKIP_DRAW, str);
}

static void AppendNumber(u8 *str, u32 number)
{
    ConvertIntToDecimalStringN(str + StringLength(str), number, STR_CONV_MODE_LEFT_ALIGN, 7);
}

static void PrintBoss(void)
{
    u32 y = 14;

    PrintCentered(WIN_TITLE, 240, 3, FONT_NORMAL, sWhite, T2(sText_Title));
    PrintCentered(WIN_BOSS, 72, 0, FONT_NORMAL, sWhite, gTmRaidLoot.name);
    if (gTmRaidLoot.fast)
    {
        PrintCentered(WIN_BOSS, 72, y, FONT_SMALL, sGold, T2(sText_Fast));
        y += 12;
    }
    if (gTmRaidLoot.noFaint)
        PrintCentered(WIN_BOSS, 72, y, FONT_SMALL, sGold, T2(sText_NoFaint));
}

static void SpriteCB_Pop(struct Sprite *sprite) // an icon drops into its row
{
    if (sprite->data[0] != 0)
        sprite->data[0]--;
    sprite->y2 = -sprite->data[0];
}

static void ShowReward(u32 index)
{
    const struct SecretCodeReward *reward = &gTmRaidLoot.rewards[index];
    u32 row = index % ROWS_PER_PAGE, y = 4 + row * ROW_HEIGHT, icon = MAX_SPRITES;
    s32 iconX = 120, iconY = 32 + y + ROW_HEIGHT / 2;
    const u8 *name = gText_EmptyString3;
    u8 str[48];

    str[0] = EOS;
    switch (reward->type)
    {
    case CODE_REWARD_ITEM:
        name = GetItemName(reward->id);
        StringCopy(str, sText_Times);
        AppendNumber(str, reward->amount);
        break;
    case CODE_REWARD_MONEY:
        name = T2(sText_Money);
        StringCopy(str, sText_Yen);
        AppendNumber(str, reward->amount);
        break;
    case CODE_REWARD_MON:
        name = GetSpeciesName(reward->id);
        StringCopy(str, sText_Level);
        AppendNumber(str, reward->amount);
        if (gTmRaidLoot.toPC & (1u << index))
            StringAppend(str, T2(sText_ToPC));
        break;
    }
    if (reward->type == CODE_REWARD_MON)
    {
        LoadMonIconPalette(reward->id);
        icon = CreateMonIconNoPersonality(reward->id, SpriteCB_Pop, iconX, iconY - 2, 0);
    }
    else
    {
        icon = AddItemIconSprite(TAG_ICON + row, TAG_ICON + row, reward->type == CODE_REWARD_MONEY ? ITEM_AMULET_COIN : reward->id);
        if (icon != MAX_SPRITES)
        {
            gSprites[icon].x = iconX + 4; // the picture is at the top left of the sprite
            gSprites[icon].y = iconY + 4;
            gSprites[icon].callback = SpriteCB_Pop;
        }
    }
    if (icon != MAX_SPRITES)
    {
        gSprites[icon].data[0] = 6;
        gSprites[icon].oam.priority = 0;
    }
    sScreen->icons[row] = icon;

    AddTextPrinterParameterized4(WIN_LIST, GetFontIdToFit(name, FONT_NORMAL, 0, 92), 0, y - 2, 0, 0, sWhite, TEXT_SKIP_DRAW, name);
    AddTextPrinterParameterized4(WIN_LIST, FONT_SMALL, 0, y + 10, 0, 0, sGrey, TEXT_SKIP_DRAW, str);
    if (index < gTmRaidLoot.firstCount)
    {
        const u8 *first = T2(sText_First);

        StringAppend(str, sText_Gap);
        u32 x = GetStringWidth(FONT_SMALL, str, 0);

        AddTextPrinterParameterized4(WIN_LIST, GetFontIdToFit(first, FONT_SMALL, 0, 90 - x), x, y + 10, 0, 0, sGold, TEXT_SKIP_DRAW, first);
    }
    CopyWindowToVram(WIN_LIST, COPYWIN_GFX);
}

static u32 PageEnd(void)
{
    return min(gTmRaidLoot.count, (sScreen->page + 1) * ROWS_PER_PAGE);
}

static void PrintFoot(void)
{
    const u8 *str = PageEnd() < gTmRaidLoot.count ? T2(sText_Next) : T2(sText_Close);

    FillWindowPixelBuffer(WIN_FOOT, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_FOOT, FONT_NORMAL, 132 - GetStringWidth(FONT_NORMAL, str, 0), 0, 0, 0, sWhite, TEXT_SKIP_DRAW, str);
    CopyWindowToVram(WIN_FOOT, COPYWIN_GFX);
}

static void ClearPage(void)
{
    u32 i;

    for (i = 0; i < ROWS_PER_PAGE; i++)
    {
        if (sScreen->icons[i] != MAX_SPRITES)
        {
            // item icons have their own tiles and colours; the tiles of Pokémon icons are not tagged
            FreeSpriteTilesByTag(TAG_ICON + i);
            FreeSpritePaletteByTag(TAG_ICON + i);
            DestroySprite(&gSprites[sScreen->icons[i]]);
            sScreen->icons[i] = MAX_SPRITES;
        }
    }
    FillWindowPixelBuffer(WIN_LIST, PIXEL_FILL(0));
    CopyWindowToVram(WIN_LIST, COPYWIN_GFX);
    FillWindowPixelBuffer(WIN_FOOT, PIXEL_FILL(0));
    CopyWindowToVram(WIN_FOOT, COPYWIN_GFX);
}

// ---------------------------------------------------------------- the screen

static void VBlankCB_Rewards(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    if (sScreen != NULL)
    {
        SetGpuReg(REG_OFFSET_BG2HOFS, sScreen->scroll / 4);
        SetGpuReg(REG_OFFSET_BG2VOFS, sScreen->scroll / 2);
    }
}

static void Close(void)
{
    SetVBlankCallback(NULL);
    if (sScreen->picSprite != 0xFFFF)
        FreeAndDestroyMonPicSpriteNoPalette(sScreen->picSprite);
    FreeMonIconPalettes();
    FreeAllWindowBuffers();
    TRY_FREE_AND_SET_NULL(sScreen);
    SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

static void CB2_Rewards(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
    sScreen->scroll++;

    switch (sScreen->state)
    {
    case STATE_FADE_IN:
        if (!gPaletteFade.active)
        {
            PlayFanfare(MUS_OBTAIN_ITEM);
            sScreen->state = STATE_REVEAL;
        }
        break;
    case STATE_REVEAL:
        // A or B: all at once
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            while (sScreen->shown < PageEnd())
                ShowReward(sScreen->shown++);
        }
        else if (sScreen->timer++ % FRAMES_PER_ROW == 0 && sScreen->shown < PageEnd())
        {
            ShowReward(sScreen->shown++);
            PlaySE(SE_PIN);
        }
        if (sScreen->shown >= PageEnd())
        {
            PrintFoot();
            sScreen->state = STATE_WAIT;
        }
        break;
    case STATE_WAIT:
        if (!JOY_NEW(A_BUTTON | B_BUTTON))
            break;
        PlaySE(SE_SELECT);
        if (sScreen->shown < gTmRaidLoot.count)
        {
            ClearPage();
            sScreen->page++;
            sScreen->timer = 0;
            sScreen->state = STATE_REVEAL;
        }
        else
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sScreen->state = STATE_FADE_OUT;
        }
        break;
    case STATE_FADE_OUT:
        if (!gPaletteFade.active)
            Close();
        break;
    }
}

static void CB2_OpenRewards(void)
{
    u32 i;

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

    sScreen = AllocZeroed(sizeof(*sScreen));
    for (i = 0; i < ROWS_PER_PAGE; i++)
        sScreen->icons[i] = MAX_SPRITES;
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    for (i = 0; i < ARRAY_COUNT(sBgTemplates); i++)
    {
        ChangeBgX(i, 0, BG_COORD_SET);
        ChangeBgY(i, 0, BG_COORD_SET);
    }
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    DrawBackground();
    DrawPanels();
    for (i = 0; sWindowTemplates[i].bg != 0xFF; i++)
    {
        FillWindowPixelBuffer(i, PIXEL_FILL(0));
        PutWindowTilemap(i);
    }
    PrintBoss();
    for (i = 0; sWindowTemplates[i].bg != 0xFF; i++)
        CopyWindowToVram(i, COPYWIN_GFX);
    CopyBgTilemapBufferToVram(0);
    sScreen->picSprite = CreateMonPicSprite(gTmRaidLoot.species, gTmRaidLoot.shiny, 0, TRUE, 52, 70, PIC_PALETTE, TAG_NONE);

    for (i = 0; i < ARRAY_COUNT(sBgTemplates); i++)
        ShowBg(i);
    SetGpuReg(REG_OFFSET_DISPCNT, GetGpuReg(REG_OFFSET_DISPCNT) | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_Rewards);
    SetMainCallback2(CB2_Rewards);
}

static void Task_OpenRewards(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(CB2_OpenRewards);
    DestroyTask(taskId);
}

// special, with waitstate: shows what Tourmaline_FinishRaid has handed out (if anything)
void Tourmaline_ShowRaidRewards(void)
{
    if (gTmBoss.raid == NULL || gTmRaidLoot.count == 0)
    {
        ScriptContext_Enable();
        return;
    }
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_OpenRewards, 0x50);
}
