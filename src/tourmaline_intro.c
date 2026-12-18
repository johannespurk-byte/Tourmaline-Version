#include "global.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "intro.h"
#include "m4a.h"
#include "main.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "title_screen.h"
#include "trig.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

/*
    Tourmaline intro, replaces the Flygon / bike / Groudon-Kyogre-Rayquaza intro.

    Everything is timed to the intro theme (MUS_INTRO, 120 BPM: one bar = 120 frames).
      bars 1-2   night sky, twinkling stars, bells toll
      bars 3-4   a tourmaline falls across the sky (glockenspiel run)
      bars 5-6   the sky turns red and storm clouds roll in (Darkest Day)
      bars 6-9   Eternatus rises, the screen shakes
      bar 10     Eternatus roars, its markings glow
      bar 11     three flashes on the orchestra hits
      bar 12     fade to white, then the title screen
    Any button skips to the title screen (handled by MainCB2_Intro).
*/

#define T_GEM           240
#define T_SKY_START     480
#define T_SKY_END       720
#define T_RISE_START    600
#define T_RISE_END      1020
#define T_SHAKE_START   840
#define T_SHAKE_END     1110
#define T_CRY           1080
#define T_FLASH_1       1200
#define T_FLASH_2       1230
#define T_FLASH_3       1260
#define T_FADE          1350

#define FLASH_STRENGTH  12

// BG1 (Eternatus) uses a 256x512 map: the picture is at the top, the rest is empty.
// Scrolling from RISE_Y_START to RISE_Y_END lets it rise from below the screen.
#define RISE_Y_START    342
#define RISE_Y_END      518

#define BG_PAL_SKY      0
#define BG_PAL_CLOUDS   1
#define BG_PAL_ETERNATUS 14

#define TAG_GEM         0x7A00
#define TAG_SPARKLE     0x7A01
#define TAG_INTRO_SPRITES 0x7A02

static const u32 sSky_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/sky.png", ".4bpp.smol");
static const u32 sSky_Tilemap[] = INCGFX_U32("graphics/tourmaline_intro/sky.bin", ".smolTM");
static const u16 sSkyNight_Pal[] = INCBIN_U16("graphics/tourmaline_intro/sky_night.gbapal");
static const u16 sSkyRed_Pal[] = INCBIN_U16("graphics/tourmaline_intro/sky_red.gbapal");
static const u32 sClouds_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/clouds.png", ".4bpp.smol");
static const u32 sClouds_Tilemap[] = INCGFX_U32("graphics/tourmaline_intro/clouds.bin", ".smolTM");
static const u16 sClouds_Pal[] = INCBIN_U16("graphics/tourmaline_intro/clouds.gbapal");
static const u32 sEternatus_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/eternatus.png", ".4bpp.smol");
static const u32 sEternatus_Tilemap[] = INCGFX_U32("graphics/tourmaline_intro/eternatus.bin", ".smolTM");
static const u16 sEternatus_Pal[] = INCBIN_U16("graphics/tourmaline_intro/eternatus.gbapal");
static const u32 sGem_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/gem.png", ".4bpp");
static const u32 sSparkle_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/sparkle.png", ".4bpp");
static const u16 sSprites_Pal[] = INCBIN_U16("graphics/tourmaline_intro/sprites.gbapal");

static const struct SpriteSheet sSpriteSheets[] =
{
    {sGem_Gfx, 32 * 32 / 2, TAG_GEM},
    {sSparkle_Gfx, 8 * 32 / 2, TAG_SPARKLE},
    {},
};

static const struct SpritePalette sSpritePalette = {sSprites_Pal, TAG_INTRO_SPRITES};

static const struct OamData sOam_Gem =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 0,
};

static const struct OamData sOam_Sparkle =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 0,
};

static const union AnimCmd sAnim_Sparkle[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_Sparkle[] =
{
    sAnim_Sparkle,
};

static void SpriteCB_Gem(struct Sprite *sprite);
static void SpriteCB_Sparkle(struct Sprite *sprite);

static const struct SpriteTemplate sSpriteTemplate_Gem =
{
    .tileTag = TAG_GEM,
    .paletteTag = TAG_INTRO_SPRITES,
    .oam = &sOam_Gem,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Gem,
};

static const struct SpriteTemplate sSpriteTemplate_Sparkle =
{
    .tileTag = TAG_SPARKLE,
    .paletteTag = TAG_INTRO_SPRITES,
    .oam = &sOam_Sparkle,
    .anims = sAnims_Sparkle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Sparkle,
};

static EWRAM_DATA struct
{
    u16 timer;
    u16 cloudX;
    u8 flash;
} sIntro = {0};

// ---------------------------------------------------------------- sprites

#define sTimer  data[0]
#define sDriftY data[1]

static void CreateSparkle(s16 x, s16 y)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_Sparkle, x, y, 1);
    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].sDriftY = (Random() % 2);
}

static void SpriteCB_Sparkle(struct Sprite *sprite)
{
    if (++sprite->sTimer % 3 == 0)
        sprite->y += sprite->sDriftY;
    if (sprite->animEnded)
        DestroySprite(sprite);
}

static void SpriteCB_Gem(struct Sprite *sprite)
{
    sprite->x -= 3;
    sprite->y += 2;
    if (++sprite->sTimer % 2 == 0)
        CreateSparkle(sprite->x + 6 + (Random() % 9), sprite->y - 6 + (Random() % 7));
    if (sprite->x < -32)
        DestroySprite(sprite);
}

#undef sTimer
#undef sDriftY

// ---------------------------------------------------------------- palettes

static u16 LerpColor(u16 from, u16 to, s32 t)
{
    s32 r = GET_R(from) + (((s32)GET_R(to) - (s32)GET_R(from)) * t) / 256;
    s32 g = GET_G(from) + (((s32)GET_G(to) - (s32)GET_G(from)) * t) / 256;
    s32 b = GET_B(from) + (((s32)GET_B(to) - (s32)GET_B(from)) * t) / 256;
    return RGB(r, g, b);
}

static u16 ScaleColor(u16 color, s32 scale)
{
    return RGB(GET_R(color) * scale / 256, GET_G(color) * scale / 256, GET_B(color) * scale / 256);
}

static s32 Progress(u32 timer, u32 start, u32 end)
{
    if (timer <= start)
        return 0;
    if (timer >= end)
        return 256;
    return (timer - start) * 256 / (end - start);
}

static void SetBgColor(u32 palNum, u32 index, u16 color)
{
    gPlttBufferUnfaded[BG_PLTT_ID(palNum) + index] = color;
}

static void UpdatePalettes(u32 timer)
{
    u32 i;
    s32 sky = Progress(timer, T_SKY_START, T_SKY_END);

    // sky gradient (colors 1-8)
    for (i = 1; i <= 8; i++)
        SetBgColor(BG_PAL_SKY, i, LerpColor(sSkyNight_Pal[i], sSkyRed_Pal[i], sky));

    // twinkling stars (colors 9-12), they fade out when the sky turns red
    for (i = 9; i <= 12; i++)
    {
        s32 bright = 176 + Sin((timer * 3 + i * 64) & 0xFF, 80);
        SetBgColor(BG_PAL_SKY, i, LerpColor(ScaleColor(sSkyNight_Pal[i], bright), sSkyRed_Pal[i], sky));
    }

    // Eternatus' markings glow like on the title screen
    if (timer >= T_RISE_START)
    {
        s32 intensity = Cos(timer & 0xFF, Q_8_8(0.5)) + Q_8_8(0.5);
        u32 r = 31 - Q_8_8_TO_INT(intensity * 14);
        u32 g = 14 - Q_8_8_TO_INT(intensity * 12);
        u32 b = 18 - Q_8_8_TO_INT(intensity * 10);
        SetBgColor(BG_PAL_ETERNATUS, 15, RGB(r, g, b));
    }

    if (!gPaletteFade.active)
    {
        u32 mask = (1 << BG_PAL_SKY) | (1 << BG_PAL_CLOUDS) | (1 << BG_PAL_ETERNATUS)
                 | (1 << (16 + IndexOfSpritePaletteTag(TAG_INTRO_SPRITES)));
        BlendPalettes(mask, sIntro.flash, RGB_WHITE);
    }
}

// ---------------------------------------------------------------- scene

static void LoadIntroGraphics(void)
{
    DecompressDataWithHeaderVram(sSky_Gfx, (void *)BG_CHAR_ADDR(0));
    DecompressDataWithHeaderVram(sSky_Tilemap, (void *)BG_SCREEN_ADDR(30));
    DecompressDataWithHeaderVram(sClouds_Gfx, (void *)BG_CHAR_ADDR(1));
    DecompressDataWithHeaderVram(sClouds_Tilemap, (void *)BG_SCREEN_ADDR(29));
    DecompressDataWithHeaderVram(sEternatus_Gfx, (void *)BG_CHAR_ADDR(2));
    DecompressDataWithHeaderVram(sEternatus_Tilemap, (void *)BG_SCREEN_ADDR(26));

    LoadPalette(sSkyNight_Pal, BG_PLTT_ID(BG_PAL_SKY), PLTT_SIZE_4BPP);
    LoadPalette(sClouds_Pal, BG_PLTT_ID(BG_PAL_CLOUDS), PLTT_SIZE_4BPP);
    LoadPalette(sEternatus_Pal, BG_PLTT_ID(BG_PAL_ETERNATUS), PLTT_SIZE_4BPP);

    LoadSpriteSheets(sSpriteSheets);
    LoadSpritePalette(&sSpritePalette);
}

static void VBlankCB_TourmalineIntro(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void SetUpScene(void)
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
    ResetSpriteData();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = 0;

    LoadIntroGraphics();

    SetGpuReg(REG_OFFSET_BG3CNT, BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(30) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(29) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(26) | BGCNT_16COLOR | BGCNT_TXT256x512);
    SetGpuReg(REG_OFFSET_BG3HOFS, 0);
    SetGpuReg(REG_OFFSET_BG3VOFS, 0);
    SetGpuReg(REG_OFFSET_BG2HOFS, 0);
    SetGpuReg(REG_OFFSET_BG2VOFS, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, RISE_Y_START);
    // storm clouds are drawn see-through over the sky
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG3);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0, 16));

    sIntro.timer = 0;
    sIntro.cloudX = 0;
    sIntro.flash = 0;

    UpdatePalettes(0);
    BeginNormalPaletteFade(PALETTES_ALL, 2, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_TourmalineIntro);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    m4aSongNumStart(MUS_INTRO);
}

static void UpdateScene(void)
{
    u32 t = sIntro.timer;
    s32 shake = 0;

    if (t == T_GEM)
        CreateSprite(&sSpriteTemplate_Gem, DISPLAY_WIDTH + 24, -16, 0);

    // storm clouds roll in with the red sky
    if (t == T_SKY_START)
        SetGpuReg(REG_OFFSET_DISPCNT, GetGpuReg(REG_OFFSET_DISPCNT) | DISPCNT_BG2_ON);
    if (t >= T_SKY_START)
    {
        s32 alpha = Progress(t, T_SKY_START, T_SKY_END) * 14 / 256;
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(alpha, 16 - alpha / 2));
        sIntro.cloudX += (t >= T_RISE_START) ? 2 : 1;
    }

    // Eternatus rises from below
    if (t == T_RISE_START)
        SetGpuReg(REG_OFFSET_DISPCNT, GetGpuReg(REG_OFFSET_DISPCNT) | DISPCNT_BG1_ON);
    if (t >= T_RISE_START)
    {
        s32 p = Progress(t, T_RISE_START, T_RISE_END);
        s32 eased = 256 - (256 - p) * (256 - p) / 256;
        SetGpuReg(REG_OFFSET_BG1VOFS, (RISE_Y_START + (RISE_Y_END - RISE_Y_START) * eased / 256) & 0x1FF);
    }

    if ((t >= T_SHAKE_START && t < T_SHAKE_END) || (t >= T_FLASH_1 && t < T_FLASH_3 + 20))
        shake = (s32)(Random() % 3) - 1;
    SetGpuReg(REG_OFFSET_BG1HOFS, shake);
    SetGpuReg(REG_OFFSET_BG2HOFS, sIntro.cloudX / 2 + shake);
    SetGpuReg(REG_OFFSET_BG3HOFS, 0);

    if (t == T_CRY)
        PlayCry_Normal(SPECIES_ETERNATUS, 0);

    // flashes on the three orchestra hits
    if (t == T_FLASH_1 || t == T_FLASH_2 || t == T_FLASH_3)
        sIntro.flash = FLASH_STRENGTH;
    else if (sIntro.flash != 0)
        sIntro.flash--;

    UpdatePalettes(t);

    if (t == T_FADE)
        BeginNormalPaletteFade(PALETTES_ALL, 4, 0, 16, RGB_WHITEALPHA);
}

void Task_TourmalineIntro(u8 taskId)
{
    if (gTasks[taskId].data[0] == 0)
    {
        SetUpScene();
        gTasks[taskId].data[0] = 1;
        return;
    }

    UpdateScene();
    if (sIntro.timer > T_FADE && !gPaletteFade.active)
    {
        DestroyTask(taskId);
        SetMainCallback2(CB2_InitTitleScreen);
        return;
    }
    sIntro.timer++;
}
