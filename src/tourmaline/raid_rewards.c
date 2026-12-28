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

static void DrawPanels(void)
{
    RaidScreen_DrawTitleBar();
    RaidScreen_DrawPanel(1, 4, 11, 15);
    RaidScreen_DrawPanel(13, 4, 16, 13);
}

// ---------------------------------------------------------------- the words

static void AppendNumber(u8 *str, u32 number)
{
    ConvertIntToDecimalStringN(str + StringLength(str), number, STR_CONV_MODE_LEFT_ALIGN, 7);
}

static void PrintBoss(void)
{
    u32 y = 14;

    RaidScreen_PrintCentered(WIN_TITLE, 240, 3, FONT_NORMAL, gRaidTextWhite, T2(sText_Title));
    RaidScreen_PrintCentered(WIN_BOSS, 72, 0, FONT_NORMAL, gRaidTextWhite, gTmRaidLoot.name);
    if (gTmRaidLoot.fast)
    {
        RaidScreen_PrintCentered(WIN_BOSS, 72, y, FONT_SMALL, gRaidTextGold, T2(sText_Fast));
        y += 12;
    }
    if (gTmRaidLoot.noFaint)
        RaidScreen_PrintCentered(WIN_BOSS, 72, y, FONT_SMALL, gRaidTextGold, T2(sText_NoFaint));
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

    AddTextPrinterParameterized4(WIN_LIST, GetFontIdToFit(name, FONT_NORMAL, 0, 92), 0, y - 2, 0, 0, gRaidTextWhite, TEXT_SKIP_DRAW, name);
    AddTextPrinterParameterized4(WIN_LIST, FONT_SMALL, 0, y + 10, 0, 0, gRaidTextGrey, TEXT_SKIP_DRAW, str);
    if (index < gTmRaidLoot.firstCount)
    {
        const u8 *first = T2(sText_First);

        StringAppend(str, sText_Gap);
        u32 x = GetStringWidth(FONT_SMALL, str, 0);

        AddTextPrinterParameterized4(WIN_LIST, GetFontIdToFit(first, FONT_SMALL, 0, 90 - x), x, y + 10, 0, 0, gRaidTextGold, TEXT_SKIP_DRAW, first);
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
    AddTextPrinterParameterized4(WIN_FOOT, FONT_NORMAL, 132 - GetStringWidth(FONT_NORMAL, str, 0), 0, 0, 0, gRaidTextWhite, TEXT_SKIP_DRAW, str);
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

    RaidScreen_Reset();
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
    RaidScreen_DrawBackground();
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
        ContinueScriptLater();
        return;
    }
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_OpenRewards, 0x50);
}
