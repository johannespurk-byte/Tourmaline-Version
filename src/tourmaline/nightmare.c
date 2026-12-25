#include "global.h"
#include "field_name_box.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "tourmaline_nightmare.h"
#include "tourmaline_lang.h"
#include "trainer_pokemon_sprites.h"
#include "trig.h"
#include "util.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

// Tourmaline: the bad dream after the professor scene. DARKRAI catches the player, CRESSELIA
// brings the player back, then the game begins in the bed on CORALIA ISLE. The whirl is one
// picture with 14 shades (dev_scripts/tourmaline/island/make_nightmare_gfx.py) that turns because
// its colours move on. START skips the scene.

#define SHADES       14
#define WHIRL_BANKS  8      // the whirl gets darker to the outside: BG palettes 0-7
#define STAR_PALETTE 8
#define DARKRAI_PAL  14
#define CRESSELIA_PAL 15
#define LIGHT_MAX    32
#define BOX_TOP      112
#define CENTER_X     120
#define CENTER_Y     60

enum { ACT_NONE, ACT_APPEAR, ACT_GROW, ACT_LIGHT, ACT_RESCUE, ACT_BANISH, ACT_WAKE };

struct Line
{
    const u8 *text[2];
    u8 act;                         // happens before the words
};

struct Nightmare
{
    u8 state;
    u8 line;
    u8 light;                       // 0: nightmare, LIGHT_MAX: CRESSELIA's light
    bool8 lightComes;
    u16 timer;
    u16 frame;
    u16 scale;                      // of DARKRAI, 256: normal
    u16 darkrai;
    u16 cresselia;
    u8 matrix;
};

enum { STATE_FADE_IN, STATE_ACT, STATE_TEXT, STATE_WAIT, STATE_FADE_OUT };

static EWRAM_DATA struct Nightmare *sDream = NULL;

static const u32 sWhirl_Gfx[] = INCGFX_U32("graphics/tourmaline_nightmare/whirl.png", ".4bpp.smol");
static const u32 sWhirl_Tilemap[] = INCGFX_U32("graphics/tourmaline_nightmare/whirl.bin", ".smolTM");

static const struct Line sLines[] =
{
    {{COMPOUND_STRING("…\nWhere are you? It is so dark here…"), COMPOUND_STRING("…\nWo bist du? Es ist so dunkel hier…")}, ACT_NONE},
    {{COMPOUND_STRING("Something is watching you…"), COMPOUND_STRING("Etwas beobachtet dich…")}, ACT_NONE},
    {{COMPOUND_STRING("You belong to the darkness.\nYou will never wake up again…"), COMPOUND_STRING("Du gehörst der Dunkelheit.\nDu wirst nie wieder aufwachen…")}, ACT_APPEAR},
    {{COMPOUND_STRING("The shadows are reaching for you!\nYou can't move!"), COMPOUND_STRING("Die Schatten greifen nach dir!\nDu kannst dich nicht bewegen!")}, ACT_GROW},
    {{COMPOUND_STRING("…A warm light…?"), COMPOUND_STRING("…Ein warmes Licht…?")}, ACT_LIGHT},
    {{COMPOUND_STRING("CRESSELIA has come to help you!"), COMPOUND_STRING("CRESSELIA kommt dir zu Hilfe!")}, ACT_RESCUE},
    {{COMPOUND_STRING("Its light drives the nightmare away!"), COMPOUND_STRING("Ihr Licht vertreibt den Albtraum!")}, ACT_BANISH},
    {{COMPOUND_STRING("“Don't be afraid, {PLAYER}.\nIt is time to wake up…”"), COMPOUND_STRING("“Hab keine Angst, {PLAYER}.\nEs ist Zeit aufzuwachen…”")}, ACT_NONE},
};

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .priority = 0}, // text
    {.bg = 1, .charBaseIndex = 3, .mapBaseIndex = 30, .priority = 2}, // stars of the light
    {.bg = 3, .charBaseIndex = 2, .mapBaseIndex = 28, .priority = 3}, // the whirl
};

static const struct WindowTemplate sWindowTemplates[] =
{
    {.bg = 0, .tilemapLeft = 1, .tilemapTop = 15, .width = 28, .height = 4, .paletteNum = 15, .baseBlock = 1},
    {.bg = 0, .tilemapLeft = 1, .tilemapTop = 13, .width = 6, .height = 2, .paletteNum = 15, .baseBlock = 1 + 28 * 4}, // the name of the speaker
    DUMMY_WIN_TEMPLATE,
};

static const u16 sText_Pal[] = {RGB_BLACK, RGB_WHITE, RGB(9, 6, 14), RGB(24, 20, 30), RGB(7, 3, 12), RGB(17, 9, 25), RGB(11, 5, 18)};
static const u8 sTextColor[] = {0, 1, 2};
static const u8 sText_Arrow[] = _("{DOWN_ARROW}");

static u16 MixColors(u16 a, u16 b, u32 t) // t: 0 (a) to LIGHT_MAX (b)
{
    return RGB((GET_R(a) * (LIGHT_MAX - t) + GET_R(b) * t) / LIGHT_MAX, (GET_G(a) * (LIGHT_MAX - t) + GET_G(b) * t) / LIGHT_MAX,
               (GET_B(a) * (LIGHT_MAX - t) + GET_B(b) * t) / LIGHT_MAX);
}

static void SetColor(u32 index, u16 color)
{
    gPlttBufferUnfaded[index] = color;
    if (!gPaletteFade.active)
        gPlttBufferFaded[index] = color;
}

static void TurnWhirl(void)
{
    static const u16 sDark[SHADES] =
    {
        RGB(1, 0, 3), RGB(2, 0, 5), RGB(3, 1, 7), RGB(5, 1, 10), RGB(7, 2, 13), RGB(10, 3, 16), RGB(13, 4, 19),
        RGB(15, 5, 20), RGB(12, 3, 17), RGB(9, 2, 13), RGB(6, 1, 10), RGB(4, 1, 7), RGB(2, 0, 5), RGB(1, 0, 3),
    };
    static const u16 sLight[SHADES] =
    {
        RGB(13, 17, 28), RGB(15, 19, 29), RGB(17, 21, 30), RGB(20, 23, 31), RGB(23, 25, 31), RGB(26, 27, 31), RGB(29, 29, 30),
        RGB(31, 31, 28), RGB(30, 28, 28), RGB(28, 25, 29), RGB(25, 23, 30), RGB(22, 21, 30), RGB(18, 19, 29), RGB(15, 18, 28),
    };
    u32 bank, i, step = sDream->frame / 4;

    for (i = 0; i < SHADES; i++)
    {
        u16 color = MixColors(sDark[(i + step) % SHADES], sLight[(i + step) % SHADES], sDream->light);

        for (bank = 0; bank < WHIRL_BANKS; bank++)
            SetColor(BG_PLTT_ID(bank) + 1 + i, MixColors(color, RGB_BLACK, bank * (LIGHT_MAX - sDream->light / 2) * 3 / LIGHT_MAX));
    }
}

static void DrawStars(void)
{
    // small and large star, 8x8
    static const u8 sShapes[2][8] = {{0, 0, 0x10, 0x38, 0x10, 0, 0, 0}, {0x10, 0x10, 0x38, 0xFE, 0x38, 0x10, 0x10, 0}};
    u16 *tiles = (u16 *)(BG_CHAR_ADDR(3) + TILE_SIZE_4BPP), *map = (u16 *)BG_SCREEN_ADDR(30);
    u32 shape, x, y;

    for (shape = 0; shape < 2; shape++)
    {
        for (y = 0; y < 8; y++)
        {
            for (x = 0; x < 8; x++)
            {
                if (sShapes[shape][y] & (0x80 >> x))
                    tiles[shape * 16 + y * 2 + x / 4] |= (x == 3 && (y == 3) ? 1 : 2) << (x % 4 * 4);
            }
        }
    }
    for (y = 0; y < 32; y++)
        map[y * 32 + (y * 13 + y * y * 5) % 32] = (1 + y % 2) | BG_PLTT_ID(STAR_PALETTE) / 16 << 12;
}

// ---------------------------------------------------------------- the dreamed-up Pokémon

static void BlendMon(u32 palette, u32 coeff, u16 color)
{
    if (!gPaletteFade.active)
        BlendPalette(OBJ_PLTT_ID(palette), 16, coeff, color);
}

static void ScaleDarkrai(void)
{
    u32 inverse = 0x10000 / max(sDream->scale, 16);

    SetOamMatrix(sDream->matrix, inverse, 0, 0, inverse);
}

static void RemoveDarkrai(void)
{
    if (sDream->darkrai == 0xFFFF)
        return;
    gSprites[sDream->darkrai].oam.affineMode = ST_OAM_AFFINE_OFF; // the matrix is freed here
    FreeOamMatrix(sDream->matrix);
    FreeAndDestroyMonPicSpriteNoPalette(sDream->darkrai);
    sDream->darkrai = 0xFFFF;
}

static void Hover(void)
{
    if (sDream->darkrai != 0xFFFF)
        gSprites[sDream->darkrai].y2 = Sin((sDream->frame * 2) & 0xFF, 4);
    if (sDream->cresselia != 0xFFFF)
        gSprites[sDream->cresselia].y2 = Sin((sDream->frame * 2 + 128) & 0xFF, 4);
}

static bool32 DoAct(u32 act) // returns TRUE when it is over
{
    struct Sprite *sprite;
    u32 t = sDream->timer++;

    switch (act)
    {
    case ACT_APPEAR: // a black shape first, then its colours
        if (t == 0)
        {
            sDream->darkrai = CreateMonPicSprite(SPECIES_DARKRAI, FALSE, 0, TRUE, CENTER_X, CENTER_Y, DARKRAI_PAL, TAG_NONE);
            if (sDream->darkrai == 0xFFFF)
                return TRUE;
            sprite = &gSprites[sDream->darkrai];
            sDream->matrix = AllocOamMatrix();
            sprite->oam.priority = 1;
            sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
            sprite->oam.matrixNum = sDream->matrix;
            CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
            sDream->scale = 64;
        }
        if (t <= 48)
            sDream->scale = 64 + t * 4;
        ScaleDarkrai();
        BlendMon(DARKRAI_PAL, t < 60 ? 16 : t < 92 ? 16 - (t - 60) / 2 : 0, RGB(1, 0, 2));
        if (t == 60)
            PlayCry_Normal(SPECIES_DARKRAI, 0);
        return t >= 100;
    case ACT_GROW: // it comes closer, the screen trembles
        if (t == 0)
            PlaySE(SE_THUNDERSTORM_STOP);
        if (sDream->scale < 420)
            sDream->scale += 4;
        ScaleDarkrai();
        ChangeBgX(3, (8 + (t % 4 < 2 ? 2 : -2)) << 8, BG_COORD_SET);
        if (t < 50)
            return FALSE;
        ChangeBgX(3, 8 << 8, BG_COORD_SET);
        return TRUE;
    case ACT_LIGHT:
        if (t == 0)
        {
            FadeOutBGM(2);
            sDream->lightComes = TRUE;
            ShowBg(1);
        }
        if (t == 40)
            PlaySE(SE_SHINY);
        if (sDream->scale > 256)
            sDream->scale -= 2;
        ScaleDarkrai();
        return t >= 100;
    case ACT_RESCUE: // CRESSELIA glides in, DARKRAI gives way
        if (t == 0)
        {
            PlayBGM(MUS_TM_CORALIA_HOME);
            sDream->cresselia = CreateMonPicSprite(SPECIES_CRESSELIA, FALSE, 0, TRUE, 272, 20, CRESSELIA_PAL, TAG_NONE);
            if (sDream->cresselia == 0xFFFF)
                return TRUE;
            gSprites[sDream->cresselia].oam.priority = 1;
        }
        if (sDream->cresselia != 0xFFFF && t <= 64)
        {
            sprite = &gSprites[sDream->cresselia];
            sprite->x = 272 - Sin(t, 98);
            sprite->y = 20 + Sin(t, 40);
        }
        if (sDream->darkrai != 0xFFFF && t <= 64)
            gSprites[sDream->darkrai].x = CENTER_X - Sin(t, 56);
        if (t == 64)
            PlayCry_Normal(SPECIES_CRESSELIA, 0);
        return t >= 100;
    case ACT_BANISH: // DARKRAI turns into light
        if (t == 0)
            PlaySE(SE_M_MOONLIGHT);
        if (sDream->darkrai == 0xFFFF)
            return TRUE;
        BlendMon(DARKRAI_PAL, min(16, t / 3), RGB_WHITE);
        gSprites[sDream->darkrai].x2 = t % 4 < 2 ? 2 : -2;
        if (t > 48 && sDream->scale > 20)
            sDream->scale -= 6;
        ScaleDarkrai();
        if (sDream->scale > 20)
            return FALSE;
        RemoveDarkrai();
        return TRUE;
    }
    return TRUE;
}

// ---------------------------------------------------------------- the scene

static void VBlankCB_Nightmare(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    if (sDream != NULL)
        SetGpuReg(REG_OFFSET_BG1VOFS, sDream->frame / 2);
}

static void WakeUp(void)
{
    SetVBlankCallback(NULL);
    RemoveDarkrai();
    if (sDream->cresselia != 0xFFFF)
        FreeAndDestroyMonPicSpriteNoPalette(sDream->cresselia);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    gTextFlags.canABSpeedUpPrint = FALSE;
    FreeAllWindowBuffers();
    ResetAllPicSprites();
    TRY_FREE_AND_SET_NULL(sDream);
    SetMainCallback2(CB2_NewGame);
}

static void Print(const u8 *str)
{
    StringExpandPlaceholders(gStringVar4, str);
    FillWindowPixelBuffer(0, PIXEL_FILL(0));
    AddTextPrinterParameterized4(0, FONT_NORMAL, 4, 1, 0, 0, sTextColor, GetPlayerTextSpeedDelay(), gStringVar4);
    CopyWindowToVram(0, COPYWIN_GFX);
    if (sLines[sDream->line].act == ACT_APPEAR)
    {
        static const u8 sColorMap[16] = {[13] = 5, [14] = 6, [15] = 4};
        Tourmaline_DrawNameWindow(1, COMPOUND_STRING("???"), sColorMap, sTextColor);
    }
    else
    {
        ClearWindowTilemap(1);
        CopyWindowToVram(1, COPYWIN_MAP);
    }
}

static void CB2_Nightmare(void)
{
    RunTasks();
    RunTextPrinters();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();

    sDream->frame++;
    if (sDream->lightComes && sDream->light < LIGHT_MAX && sDream->frame % 3 == 0)
        sDream->light++;
    if (sDream->frame % 4 == 0)
        TurnWhirl();
    Hover();

    if (JOY_NEW(START_BUTTON) && sDream->state != STATE_FADE_IN && sDream->state != STATE_FADE_OUT)
    {
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITE);
        sDream->state = STATE_FADE_OUT;
    }
    switch (sDream->state)
    {
    case STATE_FADE_IN:
        if (!gPaletteFade.active)
            sDream->state = STATE_ACT;
        break;
    case STATE_ACT:
        if (DoAct(sLines[sDream->line].act))
        {
            Print(sLines[sDream->line].text[Tourmaline_IsGerman()]);
            sDream->state = STATE_TEXT;
        }
        break;
    case STATE_TEXT:
        if (IsTextPrinterActiveOnWindow(0))
            break;
        AddTextPrinterParameterized4(0, FONT_NORMAL, 212, 17, 0, 0, sTextColor, TEXT_SKIP_DRAW, sText_Arrow);
        CopyWindowToVram(0, COPYWIN_GFX);
        sDream->state = STATE_WAIT;
        break;
    case STATE_WAIT:
        if (!JOY_NEW(A_BUTTON | B_BUTTON))
            break;
        PlaySE(SE_SELECT);
        FillWindowPixelBuffer(0, PIXEL_FILL(0));
        CopyWindowToVram(0, COPYWIN_GFX);
        sDream->timer = 0;
        if (++sDream->line < ARRAY_COUNT(sLines))
        {
            sDream->state = STATE_ACT;
            break;
        }
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 3, 0, 16, RGB_WHITE);
        sDream->state = STATE_FADE_OUT;
        break;
    case STATE_FADE_OUT:
        if (!gPaletteFade.active)
            WakeUp();
        break;
    }
}

void CB2_Tourmaline_Nightmare(void)
{
    u32 i;

    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    CpuFill16(0, gPlttBufferUnfaded, PLTT_SIZE);
    CpuFill16(0, gPlttBufferFaded, PLTT_SIZE);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetPaletteFade();
    ResetAllPicSprites();
    gReservedSpritePaletteCount = 0;

    sDream = AllocZeroed(sizeof(*sDream));
    sDream->darkrai = sDream->cresselia = 0xFFFF;
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    for (i = 0; i < 4; i++)
    {
        ChangeBgX(i, 0, BG_COORD_SET);
        ChangeBgY(i, 0, BG_COORD_SET);
    }
    ChangeBgX(3, (128 - CENTER_X) << 8, BG_COORD_SET); // the whirl is 256x256
    ChangeBgY(3, (128 - CENTER_Y) << 8, BG_COORD_SET);
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    DecompressDataWithHeaderVram(sWhirl_Gfx, (void *)BG_CHAR_ADDR(2));
    DecompressDataWithHeaderVram(sWhirl_Tilemap, (void *)BG_SCREEN_ADDR(28));
    DrawStars();
    SetColor(BG_PLTT_ID(STAR_PALETTE) + 1, RGB_WHITE);
    SetColor(BG_PLTT_ID(STAR_PALETTE) + 2, RGB(31, 30, 22));
    LoadPalette(sText_Pal, BG_PLTT_ID(15), sizeof(sText_Pal));
    TurnWhirl();
    FillWindowPixelBuffer(0, PIXEL_FILL(0));
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_GFX);
    CopyBgTilemapBufferToVram(0);
    gTextFlags.canABSpeedUpPrint = TRUE;

    // the lower part of the screen is darker, for the words
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, DISPLAY_WIDTH));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(BOX_TOP, DISPLAY_HEIGHT));
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG3 | BLDCNT_TGT1_OBJ | BLDCNT_EFFECT_DARKEN);
    SetGpuReg(REG_OFFSET_BLDY, 11);
    ShowBg(0);
    ShowBg(3);
    SetGpuReg(REG_OFFSET_DISPCNT, GetGpuReg(REG_OFFSET_DISPCNT) | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_WIN0_ON);
    PlayBGM(MUS_TM_NIGHTMARE);
    BeginNormalPaletteFade(PALETTES_ALL, 3, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_Nightmare);
    SetMainCallback2(CB2_Nightmare);
}
