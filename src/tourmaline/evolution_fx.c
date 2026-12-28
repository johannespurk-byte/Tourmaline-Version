// Tourmaline: the light of an evolution. Everything takes the colours of the types of the new Pokémon, gold for a shiny one.
// Pictures: dev_scripts/tourmaline/make_evolution_fx.py. The scene itself: src/evolution_scene.c.
#include "global.h"
#include "battle.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "menu.h"
#include "gpu_regs.h"
#include "palette.h"
#include "pokemon.h"
#include "random.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "tourmaline_evolution.h"
#include "trig.h"
#include "constants/rgb.h"
#include "constants/songs.h"

#define TAG_SPARKLE 1001 // evolution_graphics.c
#define TAG_STAR    1002

#define CENTER_X 120
#define CENTER_Y 64
#define RING_BOTTOM 112 // the text box begins here

struct EvoFx
{
    u16 color1, color2;
    u16 phase;      // of the whirl, 256 = one colour further
    u16 speed;
    s16 glow, glowGoal;
    s16 ring;       // radius, 0 = none
    s16 ringWidth;
    u8 shake;
    bool8 trade;
    bool8 burst;
    bool8 isRunning;
};

static EWRAM_DATA struct EvoFx sFx = {0};

static const u32 sVortexGfx[] = INCGFX_U32("graphics/evolution_scene/vortex.png", ".4bpp.smol");
static const u32 sVortexTilemap[] = INCGFX_U32("graphics/evolution_scene/vortex.bin", ".smolTM");
static const u32 sStarGfx[] = INCGFX_U32("graphics/evolution_scene/star.png", ".4bpp.smol");

static const struct CompressedSpriteSheet sStarSheet = {sStarGfx, 4 * 0x80, TAG_STAR};

static const struct OamData sStarOam =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1,
};

static const union AnimCmd sStarAnim[] =
{
    ANIMCMD_FRAME(0, 3), ANIMCMD_FRAME(4, 3), ANIMCMD_FRAME(8, 4), ANIMCMD_FRAME(12, 3), ANIMCMD_FRAME(4, 3), ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sStarAnims[] = {sStarAnim};

static const struct SpriteTemplate sStarTemplate =
{
    .tileTag = TAG_STAR,
    .paletteTag = TAG_STAR,
    .oam = &sStarOam,
    .anims = sStarAnims,
    .callback = SpriteCallbackDummy,
};

// t: 0 = a, 256 = b
static u16 Mix(u16 a, u16 b, s32 t)
{
    s32 r = GET_R(a) * (256 - t) + GET_R(b) * t;
    s32 g = GET_G(a) * (256 - t) + GET_G(b) * t;
    s32 bl = GET_B(a) * (256 - t) + GET_B(b) * t;

    return RGB(r >> 8, g >> 8, bl >> 8);
}

void TmEvoFx_LoadColors(u16 species, bool32 isShiny)
{
    u16 pal[16];
    u32 i;
    struct SpritePalette star = {pal, TAG_STAR};

    memset(&sFx, 0, sizeof(sFx));
    sFx.color1 = gTypesInfo[GetSpeciesType(species, 0)].teraTypeRGBValue;
    sFx.color2 = gTypesInfo[GetSpeciesType(species, 1)].teraTypeRGBValue;
    if (GetSpeciesType(species, 0) == TYPE_NORMAL)
        sFx.color1 = sFx.color2 != sFx.color1 ? sFx.color2 : RGB(12, 20, 31);
    if (sFx.color1 == sFx.color2 || GetSpeciesType(species, 1) == TYPE_NORMAL)
        sFx.color2 = Mix(sFx.color1, RGB(6, 4, 16), 90);
    if (isShiny)
        sFx.color1 = RGB(31, 25, 8), sFx.color2 = RGB(24, 10, 4);

    pal[0] = RGB_BLACK;
    for (i = 1; i < 16; i++)
        pal[i] = Mix(sFx.color1, RGB_WHITE, i * 17);
    LoadCompressedSpriteSheetUsingHeap(&sStarSheet);
    LoadSpritePalette(&star);
    i = IndexOfSpritePaletteTag(TAG_SPARKLE);
    if (i != 0xFF)
    {
        // the old sparkle glows in the second colour
        for (u32 k = 1; k < 16; k++)
            pal[k] = Mix(gPlttBufferUnfaded[OBJ_PLTT_ID(i) + k], Mix(sFx.color2, RGB_WHITE, 128), 110);
        LoadPalette(pal, OBJ_PLTT_ID(i), PLTT_SIZE_4BPP);
    }
}

// ------------------------------------------------------------------ the whirl
static void UpdateVortexPalette(void)
{
    u16 *dst = gPaletteFade.active ? gPlttBufferUnfaded : gPlttBufferFaded;

    for (u32 i = 1; i < 16; i++)
    {
        // a wave of light that runs outwards
        s32 t = (i * 256 + 15 * 256 - sFx.phase) % (15 * 256);
        u16 color;

        t = t < 1920 ? t : 3840 - t;    // 0-1920
        t = t * 256 / 1920;
        if (t < 160)
            color = Mix(RGB_BLACK, sFx.color1, t * 256 / 160);
        else
            color = Mix(sFx.color1, Mix(sFx.color2, RGB_WHITE, 200), (t - 160) * 256 / 97);
        color = Mix(RGB_BLACK, color, sFx.glow);
        gPlttBufferUnfaded[BG_PLTT_ID(10) + i] = color;
        dst[BG_PLTT_ID(10) + i] = color;
    }
}

static void Task_Vortex(u8 taskId)
{
    s16 *t = &gTasks[taskId].data[0];
    s32 sx = 0, sy = 0;
    u16 *outerX = sFx.trade ? &gBattle_BG3_X : &gBattle_BG2_X;
    u16 *outerY = sFx.trade ? &gBattle_BG3_Y : &gBattle_BG2_Y;

    (*t)++;
    if (sFx.glow < sFx.glowGoal)
        sFx.glow = min(sFx.glow + 3, sFx.glowGoal);
    else if (sFx.glow > sFx.glowGoal)
        sFx.glow = max(sFx.glow - 8, sFx.glowGoal);
    sFx.phase = (sFx.phase + sFx.speed) % (15 * 256);
    if (sFx.shake)
        sx = (s32)(Random() % (sFx.shake * 2 + 1)) - sFx.shake, sy = (s32)(Random() % (sFx.shake * 2 + 1)) - sFx.shake;
    gBattle_BG1_X = 8 + Cos((*t * 2) & 0xFF, 5) + sx;
    gBattle_BG1_Y = 8 + Sin((*t * 2) & 0xFF, 5) + sy;
    *outerX = 8 + Cos((*t * 2 + 128) & 0xFF, 5) + sx;
    *outerY = 8 + Sin((*t * 2 + 128) & 0xFF, 5) + sy;
    UpdateVortexPalette();
}

void TmEvoFx_SetGlow(u32 glow)
{
    sFx.glowGoal = glow;
}

void TmEvoFx_StartVortex(bool32 isTrade)
{
    u32 outer = isTrade ? 3 : 2;
    u16 *map = GetBgTilemapBuffer(outer);

    sFx.trade = isTrade;
    sFx.isRunning = TRUE;
    sFx.speed = 40;
    sFx.glow = 0;
    sFx.glowGoal = 130;
    FillPalette(RGB_BLACK, BG_PLTT_ID(10), PLTT_SIZE_4BPP);
    DecompressAndLoadBgGfxUsingHeap(1, sVortexGfx, FALSE, 0, 0);
    CopyToBgTilemapBuffer(1, sVortexTilemap, 0, 0);
    CopyToBgTilemapBuffer(outer, sVortexTilemap, 0, 0);
    // the second layer is the first one in a mirror: the arms run against each other
    for (u32 y = 0; y < 32; y++)
    {
        for (u32 x = 0; x < 16; x++)
        {
            u16 a = map[y * 32 + x], b = map[y * 32 + 31 - x];

            map[y * 32 + x] = b ^ 0x400;
            map[y * 32 + 31 - x] = a ^ 0x400;
        }
    }
    CopyBgTilemapBufferToVram(1);
    CopyBgTilemapBufferToVram(outer);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG1 | BLDCNT_EFFECT_BLEND | (isTrade ? BLDCNT_TGT2_BG3 : BLDCNT_TGT2_BG2));
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(8, 10));
    CreateTask(Task_Vortex, 7);
}

static void StopRing(void)
{
    if (sFx.ring || sFx.burst)
    {
        gScanlineEffect.state = 3;
        ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_WIN1_ON);
        gPlttBufferUnfaded[0] = gPlttBufferFaded[0] = RGB_BLACK;
    }
    sFx.ring = 0;
    sFx.burst = FALSE;
}

void TmEvoFx_StopVortex(void)
{
    u32 id;

    if (!sFx.isRunning)
        return;
    sFx.isRunning = FALSE;
    StopRing();
    if ((id = FindTaskIdByFunc(Task_Vortex)) != TASK_NONE)
        DestroyTask(id);
    FillPalette(RGB_BLACK, BG_PLTT_ID(10), PLTT_SIZE_4BPP);
    gBattle_BG1_X = gBattle_BG1_Y = 0;
    if (sFx.trade)
        gBattle_BG3_X = 256, gBattle_BG3_Y = 0;
    else
        gBattle_BG2_X = gBattle_BG2_Y = 0;
}

// ------------------------------------------------------------------ rings of light
// Window 0 is the hole, window 1 the disc around it. Inside the ring no background is shown, only the colour behind them.
static void DrawRing(s32 outer, s32 inner)
{
    u32 *buf = (u32 *)gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer];
    s32 xo = outer, xi = inner;

    for (s32 y = CENTER_Y; y < DISPLAY_HEIGHT; y++)
        buf[y] = 0;
    for (s32 dy = 0; dy < DISPLAY_HEIGHT; dy++)
    {
        u32 value = 0;

        while (xo >= 0 && xo * xo + dy * dy > outer * outer)
            xo--;
        while (xi >= 0 && xi * xi + dy * dy > inner * inner)
            xi--;
        if (xi > 0)
            value = WIN_RANGE(max(0, CENTER_X - xi), min(DISPLAY_WIDTH, CENTER_X + xi));
        if (xo > 0)
            value |= WIN_RANGE(max(0, CENTER_X - xo), min(DISPLAY_WIDTH, CENTER_X + xo)) << 16;
        if (CENTER_Y - dy >= 0)
            buf[CENTER_Y - dy] = value;
        if (CENTER_Y + dy < DISPLAY_HEIGHT)
            buf[CENTER_Y + dy] = value;
    }
}

static void Task_Ring(u8 taskId)
{
    if (sFx.ring == 0)
    {
        DestroyTask(taskId);
        return;
    }
    if (sFx.burst)
    {
        sFx.ring = min(sFx.ring + 4 + sFx.ring / 5, 150);
        DrawRing(sFx.ring, 0);
        gPlttBufferUnfaded[0] = gPlttBufferFaded[0] = Mix(sFx.color1, RGB_WHITE, min(256, 100 + sFx.ring * 2));
        return;
    }
    sFx.ring += 5;
    if (sFx.ring > 150)
    {
        StopRing();
        DestroyTask(taskId);
        return;
    }
    DrawRing(sFx.ring, max(0, sFx.ring - 3 - (150 - sFx.ring) / 12));
    gPlttBufferUnfaded[0] = gPlttBufferFaded[0] = sFx.ring < 60 ? Mix(RGB_WHITE, sFx.color1, sFx.ring * 4) : Mix(sFx.color1, sFx.color2, (sFx.ring - 60) * 256 / 90);
}

static void StartRing(bool32 burst)
{
    struct ScanlineEffectParams params =
    {
        .dmaDest = (vu32 *)REG_ADDR_WIN0H,
        .dmaControl = SCANLINE_EFFECT_DMACNT_32BIT,
        .initState = 1,
    };

    if (!sFx.isRunning)
        return;
    sFx.burst = burst;
    if (sFx.ring == 0)
    {
        CpuFill16(0, gScanlineEffectRegBuffers, sizeof(gScanlineEffectRegBuffers));
        SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(0, RING_BOTTOM));
        SetGpuReg(REG_OFFSET_WIN1V, WIN_RANGE(0, RING_BOTTOM));
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_ALL | WININ_WIN1_OBJ | WININ_WIN1_BG0);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_ALL);
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_WIN1_ON);
        ScanlineEffect_SetParams(params);
    }
    sFx.ring = 6;
    if (!FuncIsActiveTask(Task_Ring))
        CreateTask(Task_Ring, 8);
}

void TmEvoFx_Ring(void)
{
    StartRing(FALSE);
}

void TmEvoFx_Burst(void)
{
    StartRing(TRUE);
}

void TmEvoFx_EndBurst(void)
{
    StopRing();
}

// ------------------------------------------------------------------ stars
#define sAngle  data[0]
#define sRadius data[1] // 1/16 pixel
#define sSpeed  data[2]
#define sLife   data[3]

static void PlaceStar(struct Sprite *sprite)
{
    sprite->x2 = Cos(sprite->sAngle & 0xFF, sprite->sRadius) >> 4;
    sprite->y2 = Sin(sprite->sAngle & 0xFF, sprite->sRadius) >> 4;
}

static void SpriteCB_StarOut(struct Sprite *sprite)
{
    sprite->sRadius += sprite->sSpeed;
    if (sprite->sSpeed > 8)
        sprite->sSpeed -= 1 + sprite->sSpeed / 24;
    sprite->sAngle++;
    if (--sprite->sLife == 0 || sprite->sRadius > 2000)
    {
        DestroySprite(sprite);
        return;
    }
    if (sprite->sLife < 12)
        sprite->invisible = sprite->sLife & 1;
    PlaceStar(sprite);
}

static void SpriteCB_StarIn(struct Sprite *sprite)
{
    sprite->sSpeed++;
    sprite->sRadius -= sprite->sSpeed;
    sprite->sAngle += 2;
    if (sprite->sRadius < 100)
    {
        DestroySprite(sprite);
        return;
    }
    PlaceStar(sprite);
}

static void SpriteCB_StarFall(struct Sprite *sprite)
{
    sprite->sRadius += sprite->sSpeed;
    sprite->y2 = sprite->sRadius >> 4;
    sprite->x2 = Sin((sprite->sAngle += 3) & 0xFF, 6);
    if (--sprite->sLife == 0 || sprite->y + sprite->y2 > 104)
        DestroySprite(sprite);
    else if (sprite->sLife < 10)
        sprite->invisible = sprite->sLife & 1;
}

static struct Sprite *CreateStar(s32 x, s32 y, void (*callback)(struct Sprite *), s32 subpriority)
{
    u32 id = CreateSprite(&sStarTemplate, x, y, subpriority);

    if (id == MAX_SPRITES)
        return NULL;
    gSprites[id].callback = callback;
    StartSpriteAnim(&gSprites[id], 0);
    gSprites[id].animCmdIndex = Random() % 4;
    return &gSprites[id];
}

static void StarsOut(u32 count, u32 speed, u32 life)
{
    u32 offset = Random();

    for (u32 i = 0; i < count; i++)
    {
        struct Sprite *star = CreateStar(CENTER_X, CENTER_Y, SpriteCB_StarOut, i & 1 ? 1 : 40);

        if (star == NULL)
            return;
        star->sAngle = offset + i * 256 / count;
        star->sRadius = 160;
        star->sSpeed = speed + Random() % (speed / 2 + 1);
        star->sLife = life + Random() % 12;
        PlaceStar(star);
    }
}

void TmEvoFx_StarBurst(void)
{
    StarsOut(22, 70, 56);
}

static void Task_Glitter(u8 taskId)
{
    s16 *t = &gTasks[taskId].data[0];

    if ((*t)++ % 6 == 0)
    {
        struct Sprite *star = CreateStar(CENTER_X - 56 + Random() % 113, 12 + Random() % 40, SpriteCB_StarFall, Random() & 1 ? 1 : 40);

        if (star != NULL)
        {
            star->sSpeed = 8 + Random() % 10;
            star->sLife = 50 + Random() % 40;
            star->sAngle = Random();
        }
    }
    if (*t > 170)
        DestroyTask(taskId);
}

void TmEvoFx_Glitter(void)
{
    CreateTask(Task_Glitter, 9);
}

// ------------------------------------------------------------------ the Pokémon turns around itself
#define tPre        data[1]
#define tPost       data[2]
#define tAngle      data[3]
#define tOmega      data[4]
#define tTimer      data[5]
#define tHalfTurns  data[6]
#define tEvoStopped data[8] // the same slot as in evolution_scene.c

#define MATRIX_PRE_EVO  30
#define MATRIX_POST_EVO 31
#define SPIN_TIME 330

static void EndSpin(u8 taskId, bool32 evolved)
{
    struct Sprite *pre = &gSprites[gTasks[taskId].tPre], *post = &gSprites[gTasks[taskId].tPost];

    pre->oam.affineMode = post->oam.affineMode = ST_OAM_AFFINE_OFF;
    pre->oam.matrixNum = post->oam.matrixNum = 0;
    pre->invisible = evolved;
    post->invisible = !evolved;
    pre->y2 = post->y2 = 0;
    sFx.shake = 0;
    DestroyTask(taskId);
}

static void Task_Spin(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 width, height, light;
    u16 color;
    struct Sprite *sprites[2] = {&gSprites[tPre], &gSprites[tPost]};

    if (tEvoStopped)
    {
        EndSpin(taskId, FALSE);
        return;
    }
    tTimer++;
    if (tTimer < SPIN_TIME - 30)
        tOmega = 3 + tTimer / 24 + tTimer * tTimer / 6000;     // 256 = a whole turn
    tAngle += tOmega;
    // the edge of the picture points at you: now it is the other one
    if (tAngle >= 128)
    {
        tAngle -= 128;
        tHalfTurns++;
        PlaySE(SE_M_SWIFT);
        if (tHalfTurns % 3 == 1)
            TmEvoFx_Ring();
        if (tHalfTurns % 2 == 0)
            StarsOut(6, 48, 24);
    }
    // the angle runs from edge (0) over the full view (64) to edge (128)
    width = max(20, Sin(tAngle, 256));
    height = 236 + Sin((tTimer * 5) & 0xFF, 20);
    for (u32 i = 0; i < 2; i++)
    {
        sprites[i]->invisible = (tHalfTurns & 1) != i;
        sprites[i]->y2 = Sin((tTimer * 3) & 0xFF, 3) - 2;
        SetOamMatrix(i ? MATRIX_POST_EVO : MATRIX_PRE_EVO, 65536 / width, 0, 0, 65536 / height);
        light = 60 + Sin((tTimer * 6) & 0xFF, 60);
        color = Mix(RGB_WHITE, sFx.color1, light);
        CpuFill16(color, &gPlttBufferFaded[OBJ_PLTT_ID(sprites[i]->oam.paletteNum)], PLTT_SIZE_4BPP);
    }
    if (tTimer % 5 == 0)
    {
        // it draws in light from everywhere
        struct Sprite *star = CreateStar(CENTER_X, CENTER_Y, SpriteCB_StarIn, Random() & 1 ? 1 : 40);

        if (star != NULL)
        {
            star->sAngle = Random();
            star->sRadius = 1600 + Random() % 300;
            star->sSpeed = 8 + tTimer / 20;
            PlaceStar(star);
        }
    }
    sFx.speed = 60 + tTimer * 2;
    sFx.shake = tTimer < 180 ? 0 : 1 + (tTimer - 180) / 60;
    TmEvoFx_SetGlow(140 + tTimer * 116 / SPIN_TIME);
    if (tTimer >= SPIN_TIME && (tHalfTurns & 1) && tAngle >= 48 && tAngle <= 80)
        EndSpin(taskId, TRUE);
}

u8 TmEvoFx_Spin(u8 preEvoSpriteId, u8 postEvoSpriteId)
{
    u8 taskId = CreateTask(Task_Spin, 0);
    s16 *data = gTasks[taskId].data;

    tPre = preEvoSpriteId;
    tPost = postEvoSpriteId;
    tAngle = 64;
    tEvoStopped = FALSE;
    gSprites[preEvoSpriteId].callback = gSprites[postEvoSpriteId].callback = SpriteCallbackDummy;
    gSprites[preEvoSpriteId].oam.affineMode = gSprites[postEvoSpriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
    gSprites[preEvoSpriteId].oam.matrixNum = MATRIX_PRE_EVO;
    gSprites[postEvoSpriteId].oam.matrixNum = MATRIX_POST_EVO;
    return taskId;
}
