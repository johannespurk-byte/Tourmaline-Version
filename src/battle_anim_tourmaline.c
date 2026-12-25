#include "global.h"
#include "battle_anim.h"
#include "battle_anim_internal.h"
#include "gpu_regs.h"
#include "main.h"
#include "palette.h"
#include "random.h"
#include "sprite.h"
#include "task.h"
#include "tourmaline_boss.h"
#include "trig.h"
#include "util.h"
#include "constants/rgb.h"

// Tourmaline: the building blocks of the Phoenix Ash, raid and totem animations. The scripts are at the
// end of data/battle_anim_scripts.s, the sprites come from dev_scripts/tourmaline/fx.
// The phoenix sprites share one fire palette; the raid and totem sprites share one grey ramp that
// is recoloured with the aura colour of the boss (.auraColor in src/data/tourmaline/).

#define PAL_FIRE   ANIM_TAG_TM_PHOENIX_EMBER
#define PAL_TOTEM  ANIM_TAG_TM_TOTEM_FACE

static const union AnimCmd sAnim_Ember[] =
{
    ANIMCMD_FRAME(0, 8), ANIMCMD_FRAME(1, 8), ANIMCMD_FRAME(2, 8), ANIMCMD_FRAME(3, 6),
    ANIMCMD_FRAME(2, 6), ANIMCMD_JUMP(0),
};
static const union AnimCmd sAnim_Feather[] =
{
    ANIMCMD_FRAME(0, 7), ANIMCMD_FRAME(4, 7), ANIMCMD_FRAME(8, 7), ANIMCMD_FRAME(12, 7),
    ANIMCMD_FRAME(8, 7), ANIMCMD_FRAME(4, 7), ANIMCMD_JUMP(0),
};
static const union AnimCmd sAnim_Still0[] = { ANIMCMD_FRAME(0, 1), ANIMCMD_END };
static const union AnimCmd sAnim_Still1[] = { ANIMCMD_FRAME(4, 1), ANIMCMD_END };
static const union AnimCmd sAnim_Still2[] = { ANIMCMD_FRAME(8, 1), ANIMCMD_END };
static const union AnimCmd sAnim_Still3[] = { ANIMCMD_FRAME(12, 1), ANIMCMD_END };
static const union AnimCmd sAnim_FaceClosed[] = { ANIMCMD_FRAME(0, 1), ANIMCMD_END };
static const union AnimCmd sAnim_FaceOpen[] = { ANIMCMD_FRAME(64, 1), ANIMCMD_END };

static const union AnimCmd *const sAnims_Ember[] = { sAnim_Ember };
static const union AnimCmd *const sAnims_Feather[] = { sAnim_Feather };
static const union AnimCmd *const sAnims_Glyph[] = { sAnim_Still0, sAnim_Still1, sAnim_Still2, sAnim_Still3 };
static const union AnimCmd *const sAnims_Face[] = { sAnim_FaceClosed, sAnim_FaceOpen };

static void SpriteCB_Particle(struct Sprite *sprite);
static void SpriteCB_Ring(struct Sprite *sprite);
static void SpriteCB_Wing(struct Sprite *sprite);
static void SpriteCB_Pillar(struct Sprite *sprite);
static void SpriteCB_Face(struct Sprite *sprite);
static void SpriteCB_Orb(struct Sprite *sprite);

#define TEMPLATE(_name, _tag, _pal, _oam, _anims, _cb) \
    const struct SpriteTemplate _name = \
    { .tileTag = _tag, .paletteTag = _pal, .oam = &_oam, .anims = _anims, .callback = _cb }

TEMPLATE(gTmFireRingSpriteTemplate, ANIM_TAG_TM_PHOENIX_RING, PAL_FIRE, gOamData_AffineDouble_ObjBlend_64x64, gDummySpriteAnimTable, SpriteCB_Ring);
TEMPLATE(gTmPhoenixWingSpriteTemplate, ANIM_TAG_TM_PHOENIX_WING, PAL_FIRE, gOamData_AffineDouble_ObjBlend_64x64, gDummySpriteAnimTable, SpriteCB_Wing);
TEMPLATE(gTmFirePillarSpriteTemplate, ANIM_TAG_TM_PHOENIX_PILLAR, PAL_FIRE, gOamData_AffineDouble_ObjBlend_64x64, gDummySpriteAnimTable, SpriteCB_Pillar);
TEMPLATE(gTmTotemRingSpriteTemplate, ANIM_TAG_TM_TOTEM_RING, PAL_TOTEM, gOamData_AffineDouble_ObjBlend_64x64, gDummySpriteAnimTable, SpriteCB_Ring);
TEMPLATE(gTmTotemPillarSpriteTemplate, ANIM_TAG_TM_TOTEM_PILLAR, PAL_TOTEM, gOamData_AffineDouble_ObjBlend_64x64, gDummySpriteAnimTable, SpriteCB_Pillar);
TEMPLATE(gTmTotemFaceSpriteTemplate, ANIM_TAG_TM_TOTEM_FACE, PAL_TOTEM, gOamData_AffineDouble_ObjBlend_64x64, sAnims_Face, SpriteCB_Face);
TEMPLATE(gTmRaidHexSpriteTemplate, ANIM_TAG_TM_RAID_HEX, PAL_TOTEM, gOamData_AffineDouble_ObjBlend_64x64, gDummySpriteAnimTable, SpriteCB_Ring);
TEMPLATE(gTmRaidOrbSpriteTemplate, ANIM_TAG_TM_RAID_ORB, PAL_TOTEM, gOamData_AffineDouble_ObjBlend_64x64, gDummySpriteAnimTable, SpriteCB_Orb);

static TEMPLATE(sGemTemplate, ANIM_TAG_TM_RAID_GEM, PAL_TOTEM, gOamData_AffineOff_ObjNormal_16x16, sAnims_Glyph, SpriteCB_Particle);
static TEMPLATE(sStarTemplate, ANIM_TAG_TM_RAID_STAR, PAL_TOTEM, gOamData_AffineOff_ObjNormal_16x16, sAnims_Glyph, SpriteCB_Particle);
static TEMPLATE(sEmberTemplate, ANIM_TAG_TM_PHOENIX_EMBER, PAL_FIRE, gOamData_AffineOff_ObjNormal_8x8, sAnims_Ember, SpriteCB_Particle);
static TEMPLATE(sAshTemplate, ANIM_TAG_TM_PHOENIX_EMBER, ANIM_TAG_TM_TOTEM_SHARD, gOamData_AffineOff_ObjNormal_8x8, sAnims_Ember, SpriteCB_Particle);
static TEMPLATE(sFeatherTemplate, ANIM_TAG_TM_PHOENIX_FEATHER, PAL_FIRE, gOamData_AffineOff_ObjNormal_16x16, sAnims_Feather, SpriteCB_Particle);
static TEMPLATE(sRuneTemplate, ANIM_TAG_TM_TOTEM_RUNE, PAL_TOTEM, gOamData_AffineOff_ObjNormal_16x16, sAnims_Glyph, SpriteCB_Particle);
static TEMPLATE(sShardTemplate, ANIM_TAG_TM_TOTEM_SHARD, PAL_TOTEM, gOamData_AffineOff_ObjNormal_16x16, sAnims_Glyph, SpriteCB_Particle);

static void PaintTotemPalette(struct Sprite *sprite)
{
    u32 i, k, offset = OBJ_PLTT_ID(sprite->oam.paletteNum);
    u16 aura = Tourmaline_GetBossAuraColor();
    s32 rgb[3] = { GET_R(aura), GET_G(aura), GET_B(aura) };

    if (sprite->template->paletteTag != PAL_TOTEM)
        return;
    for (i = 1; i < 16; i++)
    {
        s32 c[3];
        for (k = 0; k < 3; k++)
        {
            if (i <= 10)
                c[k] = (rgb[k] * i + i / 2) / 10;               // black -> aura colour
            else
                c[k] = rgb[k] + (31 - rgb[k]) * (s32)(i - 10) / 5; // aura colour -> white
        }
        gPlttBufferUnfaded[offset + i] = gPlttBufferFaded[offset + i] = RGB(c[0], c[1], c[2]);
    }
}

static s16 ClampS16(s32 v)
{
    return v > 32767 ? 32767 : (v < -32768 ? -32768 : v);
}

// size in percent; negative width = mirrored; squash > 1 lays the picture flat on the ground
static void SetMatrix(struct Sprite *sprite, s32 width, s32 height, u32 rot, s32 squash)
{
    struct OamMatrix *m = &gOamMatrices[sprite->oam.matrixNum];
    s32 sx = 25600 / (width == 0 ? 1 : width);
    s32 sy = 25600 / (height == 0 ? 1 : height);
    s32 cos = gSineTable[(rot & 0xFF) + 64], sin = gSineTable[rot & 0xFF];

    sprite->affineAnimPaused = TRUE;
    m->a = ClampS16(cos * sx / 256);
    m->b = ClampS16(-sin * sy * squash / 256);
    m->c = ClampS16(sin * sx / 256);
    m->d = ClampS16(cos * sy * squash / 256);
}

// The large sprites are see-through and fade in and out together: the one that is the most visible
// decides. strength: 0 (invisible) to 16 (as set with setalpha)
static void Fade(struct Sprite *sprite, s32 strength)
{
    static EWRAM_DATA u32 sFrame = 0;
    static EWRAM_DATA u8 sStrongest = 0;
    s32 a = sprite->template->paletteTag == PAL_FIRE ? 13 : 11; // the values of the scripts: 13, 7 and 11, 9
    s32 b = 20 - a;

    if (sFrame != gMain.vblankCounter2)
        sStrongest = 0;
    sFrame = gMain.vblankCounter2;
    sStrongest = max(sStrongest, min(16, max(0, strength)));
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(a * sStrongest / 16, 16 - (16 - b) * sStrongest / 16));
}

static void PlaceAtAttacker(struct Sprite *sprite, s32 x, s32 y)
{
    sprite->x = GetBattlerSpriteCoord(gBattleAnimAttacker, BATTLER_COORD_X_2) + x;
    sprite->y = GetBattlerSpriteCoord(gBattleAnimAttacker, BATTLER_COORD_Y_PIC_OFFSET) + y;
}

// ---------------------------------------------------------------- rings and circles
// args: x, y, size at the start, size at the end (percent), frames, spin per frame, squash
static void SpriteCB_Ring_Step(struct Sprite *sprite)
{
    s32 t = ++sprite->data[0], n = sprite->data[1];
    s32 ease = 256 - (n - t) * (n - t) * 256 / (n * n);         // fast at first, then slower
    s32 size = sprite->data[2] + (sprite->data[3] - sprite->data[2]) * ease / 256;

    if (t >= n)
    {
        DestroyAnimSprite(sprite);
        return;
    }
    sprite->data[5] += sprite->data[4];
    SetMatrix(sprite, size, size, sprite->data[5] >> 2, sprite->data[6]);
    sprite->invisible = size < 36; // smaller, the pattern is only noise
    Fade(sprite, sprite->invisible ? 0 : min(t * 3, (n - t) * 2));
}

static void SpriteCB_Ring(struct Sprite *sprite)
{
    PlaceAtAttacker(sprite, gBattleAnimArgs[0], gBattleAnimArgs[1]);
    PaintTotemPalette(sprite);
    sprite->data[0] = 0;
    sprite->data[2] = gBattleAnimArgs[2];
    sprite->data[3] = gBattleAnimArgs[3];
    sprite->data[1] = gBattleAnimArgs[4];
    sprite->data[4] = gBattleAnimArgs[5];
    sprite->data[5] = 0;
    sprite->data[6] = max(1, gBattleAnimArgs[6]);
    SetMatrix(sprite, sprite->data[2], sprite->data[2], 0, sprite->data[6]);
    sprite->callback = SpriteCB_Ring_Step;
}

// ---------------------------------------------------------------- a ball of energy
// args: x, y, size at the start, size at the end (percent), frames, 0 = it stays, 1 = it flies to the other side
static void SpriteCB_Orb_Step(struct Sprite *sprite)
{
    s32 t = ++sprite->data[0], n = sprite->data[1];
    s32 size = sprite->data[2] + (sprite->data[3] - sprite->data[2]) * t / n;

    if (t >= n)
    {
        DestroyAnimSprite(sprite);
        return;
    }
    if (sprite->data[6])                                        // faster and faster, in a flat arc
    {
        s32 ease = t * t * 256 / (n * n);
        sprite->x2 = sprite->data[4] * ease / 256;
        sprite->y2 = sprite->data[5] * ease / 256 - Sin(t * 128 / n, 14);
    }
    else
    {
        size += (t & 4) ? 5 : -5;                               // it throbs
    }
    Fade(sprite, min(t * 2, (n - t) * 3));
    SetMatrix(sprite, size, size, t * 5, 1);
}

static void SpriteCB_Orb(struct Sprite *sprite)
{
    enum BattlerId target = GetOppositeBattler(gBattleAnimAttacker);

    PlaceAtAttacker(sprite, gBattleAnimArgs[0], gBattleAnimArgs[1]);
    PaintTotemPalette(sprite);
    sprite->data[0] = 0;
    sprite->data[2] = gBattleAnimArgs[2];
    sprite->data[3] = gBattleAnimArgs[3];
    sprite->data[1] = gBattleAnimArgs[4];
    sprite->data[6] = gBattleAnimArgs[5];
    // the other side may be empty, so the places are fixed
    sprite->data[4] = (IsOnPlayerSide(target) ? 72 : 176) - sprite->x;
    sprite->data[5] = (IsOnPlayerSide(target) ? 84 : 40) - sprite->y;
    SetMatrix(sprite, sprite->data[2], sprite->data[2], 0, 1);
    sprite->callback = SpriteCB_Orb_Step;
}

// ---------------------------------------------------------------- the wings of the phoenix
// args: side (0 = left, 1 = right), frames
static void SpriteCB_Wing_Step(struct Sprite *sprite)
{
    s32 t = ++sprite->data[0], n = sprite->data[1];
    s32 side = sprite->data[2] ? -1 : 1;
    s32 size, angle, cx, cy, cos, sin;

    if (t >= n)
    {
        DestroyAnimSprite(sprite);
        return;
    }
    if (t < 18)                                                 // they unfold
    {
        size = 25 + 115 * t / 18;
        angle = -56 + 62 * t / 18;
    }
    else if (t < n - 16)                                        // two slow beats
    {
        size = 140;
        angle = 6 + Sin(((t - 18) * 5) & 0xFF, 12);
    }
    else                                                        // and turn into light
    {
        size = 140 + (t - (n - 16)) * 3;
        angle = 6;
    }
    Fade(sprite, min(t * 2, n - t));
    // the root of the wing (29, 18 from the middle of the picture) stays at the body
    cos = gSineTable[(angle & 0xFF) + 64];
    sin = gSineTable[angle & 0xFF];
    cx = 29 * size / 100;
    cy = 18 * size / 100;
    sprite->x2 = side * (-(cx * cos - cy * sin) / 256 - 2);
    sprite->y2 = -(cx * sin + cy * cos) / 256 + 4;
    SetMatrix(sprite, size * side, size, -angle * side, 1);
}

static void SpriteCB_Wing(struct Sprite *sprite)
{
    PlaceAtAttacker(sprite, 0, 0);
    sprite->data[0] = 0;
    sprite->data[2] = gBattleAnimArgs[0];
    sprite->data[1] = gBattleAnimArgs[1];
    sprite->callback = SpriteCB_Wing_Step;
    SpriteCB_Wing_Step(sprite);
}

// ---------------------------------------------------------------- a column of fire or light
// args: x, width in percent, frames
static void SpriteCB_Pillar_Step(struct Sprite *sprite)
{
    s32 t = ++sprite->data[0], n = sprite->data[1], width = sprite->data[2];

    if (t >= n)
    {
        DestroyAnimSprite(sprite);
        return;
    }
    if (t < 8)
        width = width * t / 8;
    else if (n - t < 16)
        width = width * (n - t) / 16;
    width += Sin((t * 40) & 0xFF, max(1, width / 10));
    Fade(sprite, min(t * 3, (n - t) * 2));
    SetMatrix(sprite, max(4, width), 200, 0, 1);
}

static void SpriteCB_Pillar(struct Sprite *sprite)
{
    PlaceAtAttacker(sprite, gBattleAnimArgs[0], 0);
    PaintTotemPalette(sprite);
    sprite->y += 32 - 64;                                       // it stands on the ground
    sprite->data[0] = 0;
    sprite->data[2] = gBattleAnimArgs[1];
    sprite->data[1] = gBattleAnimArgs[2];
    SetMatrix(sprite, 4, 200, 0, 1);
    sprite->callback = SpriteCB_Pillar_Step;
}

// ---------------------------------------------------------------- the totem mask
// args: x, y, frame at which its eyes open, frame at which it bursts, size in percent, shaking
static void SpriteCB_Face_Step(struct Sprite *sprite)
{
    s32 t = ++sprite->data[0], size = sprite->data[4], strength = t;

    if (t < 24)
    {
        size = size * (40 + 60 * t / 24) / 100;
        sprite->y2 = 20 - 20 * t / 24;
    }
    else if (t > sprite->data[2])
    {
        size += (t - sprite->data[2]) * 6;
        strength = (195 - size) / 4;
        if (size >= 195)
        {
            DestroyAnimSprite(sprite);
            return;
        }
    }
    if (t == sprite->data[1])
        StartSpriteAnim(sprite, 1);
    if (t >= sprite->data[1] && t < sprite->data[1] + 6)
        size += 12 - 2 * (t - sprite->data[1]);                 // a jolt when the eyes open
    if (t >= sprite->data[1])
        sprite->x2 = (t & 2) ? sprite->data[5] : -sprite->data[5];
    Fade(sprite, strength);
    SetMatrix(sprite, size, size, 0, 1);
}

static void SpriteCB_Face(struct Sprite *sprite)
{
    PlaceAtAttacker(sprite, gBattleAnimArgs[0], gBattleAnimArgs[1]);
    PaintTotemPalette(sprite);
    sprite->data[0] = 0;
    sprite->data[1] = gBattleAnimArgs[2];
    sprite->data[2] = gBattleAnimArgs[3];
    sprite->data[4] = gBattleAnimArgs[4];
    sprite->data[5] = gBattleAnimArgs[5];
    SetMatrix(sprite, 40, 40, 0, 1);
    sprite->callback = SpriteCB_Face_Step;
}

// ---------------------------------------------------------------- particles
enum { PATH_LINE, PATH_DRIFT, PATH_POLAR, PATH_ORBIT };

struct Emitter
{
    const struct SpriteTemplate *template;
    u8 path;
    u8 life, lifeVar;       // frames
    s8 x, y;                // middle of the area they start in (from the middle of the Pokémon)
    u8 areaX, areaY;        // how far around it
    s8 vx, vy;              // LINE/DRIFT: speed in 1/16 pixels. POLAR/ORBIT: turn speed / change of the radius
    u8 varX, varY;          // + or - up to that much
    s8 gravity;             // LINE: added to vy every 4 frames
    u8 radius;              // POLAR/ORBIT: radius at the start
    u8 frames;              // how many pictures to choose from
};

static const struct Emitter sEmitters[] =
{
    [TM_EMIT_ASH]           = { &sAshTemplate,     PATH_LINE,  34, 16,  0,  -6, 24, 24,   6,  -6,  8,  6,  3,  0, 1 },
    [TM_EMIT_SPARKS]        = { &sEmberTemplate,   PATH_LINE,  30, 12,  0,  14, 26, 12,   0, -26,  6, 10,  0,  0, 1 },
    [TM_EMIT_GATHER]        = { &sEmberTemplate,   PATH_POLAR, 32,  0,  0,  14,  0,  0,   5, -36,  0,  0,  0, 72, 1 },
    [TM_EMIT_FEATHER_BURST] = { &sFeatherTemplate, PATH_POLAR, 34, 10,  0,   0,  0,  0,   2,  38,  2, 12,  0,  4, 1 },
    [TM_EMIT_FEATHER_FALL]  = { &sFeatherTemplate, PATH_DRIFT, 70, 20,  0, -40, 52, 12,   0,  13,  0,  4,  0,  0, 1 },
    [TM_EMIT_RUNE_RISE]     = { &sRuneTemplate,    PATH_LINE,  36, 12,  0,  22, 34,  6,   0, -22,  0,  8,  0,  0, 4 },
    [TM_EMIT_RUNE_GATHER]   = { &sRuneTemplate,    PATH_POLAR, 34,  0,  0,   0,  0,  0,   4, -36,  0,  0,  0, 78, 4 },
    [TM_EMIT_RUNE_ORBIT]    = { &sRuneTemplate,    PATH_ORBIT, 90,  0,  0,   8,  0,  0,   4,   0,  0,  0,  0, 38, 4 },
    [TM_EMIT_RUNE_BURST]    = { &sRuneTemplate,    PATH_POLAR, 30,  8,  0,   0,  0,  0,   2,  44,  2, 12,  0,  4, 4 },
    [TM_EMIT_SHARDS]        = { &sShardTemplate,   PATH_LINE,  34, 10,  0,  -4, 18, 18,   0, -26, 44, 20,  8,  0, 4 },
    [TM_EMIT_RUBBLE]        = { &sShardTemplate,   PATH_LINE,  28, 10,  0,  26, 34,  2,   0, -34, 10, 12,  7,  0, 4 },
    [TM_EMIT_GEM_GATHER]    = { &sGemTemplate,     PATH_POLAR, 36,  0,  0,   0,  0,  0,  -4, -36,  0,  0,  0, 82, 4 },
    [TM_EMIT_GEM_BURST]     = { &sGemTemplate,     PATH_POLAR, 28,  8,  0,   0,  0,  0,  -1,  54,  1, 14,  0,  4, 4 },
    [TM_EMIT_GEM_RISE]      = { &sGemTemplate,     PATH_LINE,  34, 12,  0,  26, 40,  4,   0, -28,  0, 10,  0,  0, 4 },
    [TM_EMIT_GEM_SHARDS]    = { &sGemTemplate,     PATH_LINE,  38, 10,  0,  -4, 22, 22,   0, -30, 50, 22,  8,  0, 4 },
    [TM_EMIT_STARS]         = { &sStarTemplate,    PATH_ORBIT, 88,  0,  0, -26,  0,  0,   5,   0,  0,  0,  0, 26, 4 },
    [TM_EMIT_CONFETTI]      = { &sStarTemplate,    PATH_DRIFT, 52, 16,  0, -50, 48,  8,   0,  24,  0,  8,  0,  0, 4 },
    [TM_EMIT_STAR_BURST]    = { &sStarTemplate,    PATH_POLAR, 26,  8,  0,  -4,  0,  0,   2,  42,  2, 12,  0,  4, 4 },
};

static s32 Vary(u32 range)
{
    return range == 0 ? 0 : (s32)(Random2() % (2 * range + 1)) - (s32)range;
}

static void SpriteCB_Particle(struct Sprite *sprite)
{
    s32 t = ++sprite->data[0];

    if (t >= sprite->data[1])
    {
        DestroyAnimSprite(sprite);
        return;
    }
    sprite->invisible = (sprite->data[1] - t < 8) && (t & 1);
    switch (sprite->data[7])
    {
    case PATH_DRIFT:
        sprite->data[3] += sprite->data[5];
        sprite->x2 = Sin((sprite->data[2] + t * 4) & 0xFF, 12);
        sprite->y2 = sprite->data[3] >> 4;
        break;
    case PATH_POLAR:
    case PATH_ORBIT:
        sprite->data[2] += sprite->data[4];
        sprite->data[3] += sprite->data[5];
        if (sprite->data[3] < 0)
        {
            DestroyAnimSprite(sprite);
            return;
        }
        sprite->x2 = Cos(sprite->data[2] & 0xFF, sprite->data[3] >> 4);
        sprite->y2 = Sin(sprite->data[2] & 0xFF, sprite->data[3] >> 4);
        if (sprite->data[7] == PATH_ORBIT)
        {
            sprite->y2 /= 3;
            sprite->subpriority = sprite->data[6] + (sprite->y2 < 0 ? 4 : -4);
        }
        break;
    default:
        if ((t & 3) == 0)
            sprite->data[5] += sprite->data[6];
        sprite->data[2] += sprite->data[4];
        sprite->data[3] += sprite->data[5];
        sprite->x2 = sprite->data[2] >> 4;
        sprite->y2 = sprite->data[3] >> 4;
        break;
    }
}

static void Emit(const struct Emitter *e, u32 index, u32 total)
{
    struct Sprite *sprite;
    u32 id, subpriority = GetBattlerSpriteSubpriority(gBattleAnimAttacker);

    if (!TryLoadSpriteAssets(e->template))
        return;
    id = CreateSprite(e->template, 0, 0, e->path == PATH_ORBIT ? subpriority : max(1, subpriority) - 1);
    if (id == MAX_SPRITES)
        return;
    gAnimVisualTaskCount++;
    sprite = &gSprites[id];
    PlaceAtAttacker(sprite, e->x + Vary(e->areaX), e->y + Vary(e->areaY));
    PaintTotemPalette(sprite);
    // as far back as the Pokémon itself: behind the text box and the healthboxes
    sprite->oam.priority = gSprites[gBattlerSpriteIds[gBattleAnimAttacker]].oam.priority;
    if (e->frames > 1)
        StartSpriteAnim(sprite, index % e->frames);
    sprite->data[0] = 0;
    sprite->data[1] = e->life + (e->lifeVar ? Random2() % e->lifeVar : 0);
    sprite->data[4] = e->vx + Vary(e->varX);
    sprite->data[5] = e->vy + Vary(e->varY);
    sprite->data[6] = e->path == PATH_ORBIT ? max(4, subpriority) : e->gravity;
    sprite->data[7] = e->path;
    if (e->path == PATH_POLAR || e->path == PATH_ORBIT)
    {
        // evenly around the circle; a stream of them turns on as it goes
        sprite->data[2] = index * 256 / max(1, total) + (e->path == PATH_POLAR ? index * 96 : 0);
        sprite->data[3] = e->radius << 4;
    }
    else
    {
        sprite->data[2] = e->path == PATH_DRIFT ? Random2() & 0xFF : 0;
        sprite->data[3] = 0;
    }
    SpriteCB_Particle(sprite);
}

// args: TM_EMIT_..., how many, frames between two of them (0 = all at once)
void AnimTask_TmEmit(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    if (task->data[0] == 0)
    {
        task->data[0] = 1;
        task->data[1] = gBattleAnimArgs[0];
        task->data[2] = gBattleAnimArgs[1];
        task->data[3] = gBattleAnimArgs[2];
        task->data[4] = 0;
        task->data[5] = 0;
    }
    if (task->data[5] != 0)
    {
        task->data[5]--;
        return;
    }
    do
    {
        Emit(&sEmitters[task->data[1]], task->data[4], task->data[2]);
        task->data[4]++;
    } while (task->data[3] == 0 && task->data[4] < task->data[2]);
    task->data[5] = task->data[3] - 1;
    if (task->data[4] >= task->data[2])
        DestroyAnimVisualTask(taskId);
}

// ---------------------------------------------------------------- the Pokémon itself
// Squeezes the attacker down to the ground or lets it rise again.
// args: scale at the start, scale at the end (0x100 = normal, larger = flatter), frames, TRUE = invisible afterwards
void AnimTask_TmMonScale(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    u32 spriteId = gBattlerSpriteIds[gBattleAnimAttacker];
    s32 y;

    if (task->data[0] == 0)
    {
        task->data[0] = 1;
        task->data[1] = gBattleAnimArgs[0];
        task->data[2] = gBattleAnimArgs[1];
        task->data[3] = gBattleAnimArgs[2];
        task->data[4] = gBattleAnimArgs[3];
        task->data[5] = 0;
        PrepareBattlerSpriteForRotScale(spriteId, ST_OAM_OBJ_NORMAL);
        gSprites[spriteId].invisible = FALSE;
    }
    y = task->data[1] + (task->data[2] - task->data[1]) * task->data[5] / task->data[3];
    SetSpriteRotScale(spriteId, 0x100 - (y - 0x100) / 24, y, 0);
    SetBattlerSpriteYOffsetFromYScale(spriteId);
    if (task->data[5]++ >= task->data[3])
    {
        if (task->data[4])
            gSprites[spriteId].invisible = TRUE;
        if (task->data[2] == 0x100)
        {
            ResetSpriteRotScale(spriteId);
            gSprites[spriteId].y2 = 0;
        }
        DestroyAnimVisualTask(taskId);
    }
}

// Blends the attacker with a colour (-1 = the aura colour of the totem).
// args: colour, strength at the start, at the end (0-16), frames per step
void AnimTask_TmMonGlow(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    u32 spriteId = gBattlerSpriteIds[gBattleAnimAttacker];

    if (task->data[0] == 0)
    {
        task->data[0] = 1;
        task->data[1] = gBattleAnimArgs[0];
        task->data[2] = gBattleAnimArgs[1];
        task->data[3] = gBattleAnimArgs[2];
        task->data[4] = max(1, gBattleAnimArgs[3]);
        if (task->data[1] == -1)
            task->data[1] = Tourmaline_GetBossAuraColor();
    }
    if (task->data[5]++ % task->data[4] != 0)
        return;
    BlendPalette(OBJ_PLTT_ID(gSprites[spriteId].oam.paletteNum), 16, task->data[2], (u16)task->data[1]);
    if (task->data[2] == task->data[3])
        DestroyAnimVisualTask(taskId);
    else
        task->data[2] += task->data[2] < task->data[3] ? 1 : -1;
}

// Darkens the arena in the colour of the totem's aura. args: strength at the start, at the end, frames per step
void AnimTask_TmTotemBackdrop(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    u32 i, palettes = UnpackSelectedBattlePalettes(F_PAL_BG);

    if (task->data[0] == 0)
    {
        u16 aura = Tourmaline_GetBossAuraColor();
        task->data[0] = 1;
        task->data[1] = RGB(GET_R(aura) / 6, GET_G(aura) / 6, GET_B(aura) / 6);
        task->data[2] = gBattleAnimArgs[0];
        task->data[3] = gBattleAnimArgs[1];
        task->data[4] = max(1, gBattleAnimArgs[2]);
    }
    if (task->data[5]++ % task->data[4] != 0)
        return;
    for (i = 0; i < 32; i++)
    {
        if (palettes & (1u << i))
            BlendPalette(i * 16, 16, task->data[2], (u16)task->data[1]);
    }
    if (task->data[2] == task->data[3])
        DestroyAnimVisualTask(taskId);
    else
        task->data[2] += task->data[2] < task->data[3] ? 1 : -1;
}
