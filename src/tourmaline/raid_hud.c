#include "boss_internal.h"
#include "battle_interface.h"
#include "decompress.h"
#include "sound.h"
#include "sprite.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Tourmaline: the display of a raid in battle, a tab under the HP box of the boss:
// - a gem for every phase: those to come are filled, those behind it are hollow
// - a row of crystals for its barrier, one for every hit it still takes
// - while it gathers energy: how much damage is missing until it is interrupted
// - while it is dazed: stars
// It follows the HP box. The colours are those of the health boxes (make_battle_ui.py, BOX).

#define HUD_SPRITES   3
#define HUD_WIDTH     (HUD_SPRITES * 32)
#define HUD_HEIGHT    16
#define TAG_RAID_HUD  0xD7F0
#define HUD_BYTES     (HUD_WIDTH * HUD_HEIGHT / 2)

#define TAB_BOTTOM    11
#define MODE_X        34    // where the barrier, the energy and the stars begin
#define MODE_WIDTH    50

enum { C_NONE, C_WHITE, C_SLAB, C_BLACK, C_TRACK, C_CYAN, C_CYAN_D, C_DARK, C_LIGHT, C_CORAL, C_ROSE, C_BLUE };
enum { MODE_NONE, MODE_SHIELD, MODE_WALL, MODE_CHARGE, MODE_STUN };

#define sBox     data[0]    // the sprite of the HP box
#define sPart    data[1]
#define sState   data[2]
#define sTimer   data[3]
#define sHits    data[4]

static const struct OamData sOam =
{
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .priority = 1,
};

static void SpriteCB_RaidHud(struct Sprite *sprite);

static const struct SpriteTemplate sTemplate =
{
    .tileTag = TAG_RAID_HUD,
    .paletteTag = TAG_HEALTHBOX_PAL,
    .oam = &sOam,
    .callback = SpriteCB_RaidHud,
};

// ---------------------------------------------------------------- drawing

static void Pixel(u8 *gfx, s32 x, s32 y, u32 color)
{
    u8 *b;

    if (x < 0 || y < 0 || x >= HUD_WIDTH || y >= HUD_HEIGHT)
        return;
    b = &gfx[(x / 32) * 256 + ((y / 8) * 4 + (x % 32) / 8) * 32 + (y % 8) * 4 + (x % 8) / 2];
    if (x & 1)
        *b = (*b & 0x0F) | (color << 4);
    else
        *b = (*b & 0xF0) | color;
}

static void Row(u8 *gfx, s32 x, s32 y, s32 width, u32 color)
{
    while (width-- > 0)
        Pixel(gfx, x++, y, color);
}

// a small picture: one character for each pixel, '.' = nothing, 'a' the first and 'b' the second colour, 'k' dark
static void Stamp(u8 *gfx, s32 x, s32 y, const char *const *rows, u32 height, u32 a, u32 b)
{
    u32 i, j;

    for (j = 0; j < height; j++)
    {
        for (i = 0; rows[j][i] != 0; i++)
        {
            switch (rows[j][i])
            {
            case 'a': Pixel(gfx, x + i, y + j, a);       break;
            case 'b': Pixel(gfx, x + i, y + j, b);       break;
            case 'k': Pixel(gfx, x + i, y + j, C_BLACK); break;
            }
        }
    }
}

static const char *const sGem[] = { "..a..", ".aab.", "aabbb", ".abb.", "..b.." };
static const char *const sGemEmpty[] = { "..a..", ".a.a.", "a...a", ".a.a.", "..a.." };
static const char *const sStar[] = { "...a...", "...a...", "aaaaaaa", ".aabaa.", "..a.a..", ".a...a." };
static const char *const sBolt[] = { "...aa", "..aa.", ".aaaa", "..aa.", ".aa..", ".a..." };

static u32 GetMode(void)
{
    if (gTmBoss.stunMoves != 0)
        return MODE_STUN;
    if (gTmBoss.chargeState == CHARGE_GATHERING)
        return MODE_CHARGE;
    if (gTmBoss.shield != 0)
        return gTmBoss.shieldMaxHits != 0 ? MODE_SHIELD : MODE_WALL;
    return MODE_NONE;
}

static u32 CountPhases(u32 *done)
{
    u32 i, n = 0;

    *done = 0;
    for (i = 0; i < MAX_BOSS_STAGES; i++)
    {
        const struct BossStage *stage = &gTmBoss.data->stages[i];

        if (stage->belowHp == 0 && !stage->lastStand)
            continue;
        n++;
        if (gTmBoss.stagesDone & (1 << i))
            (*done)++;
    }
    return n;
}

static u32 GetChargeWidth(void)
{
    u32 maxHp = gBattleMons[BossBattler()].maxHP;
    u32 goal = max(1, maxHp * gTmBoss.raid->charge.breakPercent / 100);

    if (gTmBoss.raid->charge.breakPercent == 0)
        return MODE_WIDTH - 10;
    return (MODE_WIDTH - 10) - min(MODE_WIDTH - 10, gTmBoss.chargeDamage * (MODE_WIDTH - 10) / goal);
}

// everything that changes the picture, as one number
static u32 GetState(u32 mode)
{
    u32 done, phases = CountPhases(&done), value = 0;

    if (mode == MODE_SHIELD)
        value = gTmBoss.shieldHits | (gTmBoss.shieldMaxHits << 4);
    else if (mode == MODE_CHARGE)
        value = GetChargeWidth();
    else if (mode == MODE_STUN)
        value = gTmBoss.stunMoves;
    return 1 + ((done | (phases << 2) | (mode << 4)) ^ (value << 7));
}

// flash: this crystal has just been broken and lights up once more (or -1)
static void DrawCrystals(u8 *gfx, s32 flash)
{
    u32 i, y, n = max(1, gTmBoss.shieldMaxHits);
    u32 width = min(11, MODE_WIDTH / n);

    for (i = 0; i < n; i++)
    {
        bool32 whole = i < gTmBoss.shieldHits;
        bool32 lit = (flash >= 0 && !whole && i < (u32)flash);
        s32 x = MODE_X + i * width;

        for (y = 0; y < 7; y++) // a slanted crystal
        {
            s32 left = x + (6 - y) / 2;
            u32 color = whole ? (y < 2 ? C_WHITE : y < 4 ? C_LIGHT : C_CYAN) : lit ? C_WHITE : C_TRACK;

            if (whole || lit || y == 0 || y == 6)
                Row(gfx, left, 2 + y, width - 2, color);
            else
            {
                Pixel(gfx, left, 2 + y, color);
                Pixel(gfx, left + width - 3, 2 + y, color);
            }
            if (whole)
                Pixel(gfx, left + width - 3, 2 + y, C_CYAN_D);
        }
    }
}

static void Draw(u8 *gfx, u32 mode, s32 flash, u32 blink)
{
    u32 i, y, done, phases = CountPhases(&done);
    s32 right = mode == MODE_NONE ? 8 + phases * 6 : MODE_X + MODE_WIDTH + 5;

    memset(gfx, 0, HUD_BYTES);
    if (mode == MODE_NONE && phases == 0)
        return;
    for (y = 0; y <= TAB_BOTTOM; y++)
    {
        s32 end = right - y * 9 / 23;

        Row(gfx, 0, y, end, y == TAB_BOTTOM ? C_DARK : y == 0 ? C_TRACK : y == TAB_BOTTOM - 1 ? C_TRACK : C_DARK);
        if (y != TAB_BOTTOM)
        {
            Pixel(gfx, end, y, C_CORAL);
            Pixel(gfx, end + 1, y, C_CORAL);
        }
        Pixel(gfx, end + 2, y, C_DARK);
    }
    for (i = 0; i < phases; i++)
    {
        if (i < done)
            Stamp(gfx, 3 + i * 6, 3, sGemEmpty, ARRAY_COUNT(sGemEmpty), C_TRACK, C_TRACK);
        else
            Stamp(gfx, 3 + i * 6, 3, sGem, ARRAY_COUNT(sGem), C_ROSE, C_CORAL);
    }
    switch (mode)
    {
    case MODE_SHIELD:
        DrawCrystals(gfx, flash);
        break;
    case MODE_WALL:
        for (y = 0; y < 7; y++)
            Row(gfx, MODE_X + (6 - y) / 2, 2 + y, MODE_WIDTH - 3, y < 2 ? C_WHITE : y < 4 ? C_LIGHT : y == 6 ? C_CYAN_D : C_CYAN);
        break;
    case MODE_CHARGE:
        Stamp(gfx, MODE_X + 1, 2, sBolt, ARRAY_COUNT(sBolt), blink ? C_WHITE : C_ROSE, C_ROSE);
        for (y = 0; y < 5; y++)
        {
            Row(gfx, MODE_X + 8, 3 + y, MODE_WIDTH - 8, y == 0 || y == 4 ? C_BLACK : C_TRACK);
            if (y != 0 && y != 4)
                Row(gfx, MODE_X + 9, 3 + y, GetChargeWidth(), blink ? C_ROSE : y == 1 ? C_ROSE : C_CORAL);
        }
        break;
    case MODE_STUN:
        for (i = 0; i < 4; i++)
            Stamp(gfx, MODE_X + 4 + i * 12, 2 + ((i ^ blink) & 1), sStar, ARRAY_COUNT(sStar), (i ^ blink) & 1 ? C_WHITE : C_LIGHT, C_CYAN);
        break;
    }
}

// ---------------------------------------------------------------- the sprites

static void Redraw(struct Sprite *sprite, u32 mode, s32 flash, u32 blink)
{
    u32 gfx[HUD_BYTES / 4];

    Draw((u8 *)gfx, mode, flash, blink);
    CpuFastCopy(gfx, (void *)(OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP), HUD_BYTES);
}

static void SpriteCB_RaidHud(struct Sprite *sprite)
{
    struct Sprite *box = &gSprites[sprite->sBox];

    sprite->x = box->x - 16 + sprite->sPart * 32;
    sprite->y = box->y + 18;
    sprite->x2 = box->x2;
    sprite->y2 = box->y2;
    sprite->oam.priority = box->oam.priority;
    sprite->invisible = box->invisible || !gTmBoss.active || gTmBoss.catching || gTmBoss.opening || gTmBoss.victoryShown;
    if (sprite->sPart != 0 || sprite->invisible)
        return;

    {
        u32 mode = GetMode();
        u32 state = GetState(mode) & 0x7FFF;
        bool32 moving = (mode == MODE_CHARGE || mode == MODE_STUN);

        if (state != (u32)sprite->sState)
        {
            if (mode == MODE_SHIELD && gTmBoss.shieldHits < sprite->sHits)
            {
                PlaySE(SE_TM_RAID_CRYSTAL);
                sprite->sTimer = 24;
            }
            else
            {
                sprite->sHits = gTmBoss.shieldHits;
            }
            sprite->sState = state;
            Redraw(sprite, mode, sprite->sHits, 0);
        }
        else if (sprite->sTimer != 0)
        {
            sprite->sTimer--;
            if (sprite->sTimer % 6 == 0) // the broken crystal flickers and goes out
                Redraw(sprite, mode, (sprite->sTimer / 6) & 1 ? sprite->sHits : -1, 0);
            if (sprite->sTimer == 0)
                sprite->sHits = gTmBoss.shieldHits;
        }
        else if (moving && gMain.vblankCounter1 % 16 == 0)
        {
            Redraw(sprite, mode, -1, (gMain.vblankCounter1 / 16) & 1);
        }
    }
}

// battle_interface.c: the HP box of a battler has been made
void Tourmaline_CreateRaidHud(u32 battler, u32 healthboxSpriteId)
{
    struct SpriteSheet sheet = { NULL, HUD_BYTES, TAG_RAID_HUD };
    u32 gfx[HUD_BYTES / 4];
    u32 i;

    if (!Tourmaline_IsRaidActive() || battler != BossBattler())
        return;
    if (GetSpriteTileStartByTag(TAG_RAID_HUD) == TAG_NONE)
    {
        CpuFastFill(0, gfx, sizeof(gfx));
        sheet.data = gfx;
        LoadSpriteSheet(&sheet);
    }
    if (GetSpriteTileStartByTag(TAG_RAID_HUD) == TAG_NONE)
        return;
    for (i = 0; i < HUD_SPRITES; i++)
    {
        u32 spriteId = CreateSprite(&sTemplate, -32, -32, 1);

        if (spriteId == MAX_SPRITES)
            return;
        gSprites[spriteId].oam.tileNum += i * 8;
        gSprites[spriteId].sBox = healthboxSpriteId;
        gSprites[spriteId].sPart = i;
        gSprites[spriteId].invisible = TRUE;
    }
}
