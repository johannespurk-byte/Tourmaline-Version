#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_anim_internal.h"
#include "move.h"
#include "random.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "util.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Tourmaline: the engine behind the animations of the new moves.
// dev_scripts/tourmaline/moves_fx/choreo.py describes every move; make_moves_fx.py turns that into the scripts
// (data/battle_anim_tourmaline_moves.inc) and the table of effects (src/data/tourmaline_move_fx.h).
// "createvisualtask AnimTask_TmFx, 5, N" plays effect N: one picture or a stream of them on a path.
// "createvisualtask AnimTask_TmMon, 5, who, motion, strength, frames" moves a Pokémon.

enum { PATH_MOVE, PATH_POLAR };
enum { EASE_LINEAR, EASE_IN, EASE_OUT, EASE_HIT };  // HIT: gets there after half of the time and stays
enum { AT_ATTACKER, AT_TARGET, AT_MIDDLE, AT_SCREEN };

#define FX_AIM        (1 << 0) // points in the direction of flight (POLAR: away from the middle)
#define FX_BLEND      (1 << 1) // see-through
#define FX_SOLID      (1 << 2) // doesn't flicker at the end
#define FX_BEHIND     (1 << 3) // behind the Pokémon
#define FX_FLAT       (1 << 4) // POLAR: a circle that lies on the ground, around the Pokémon
#define FX_CYCLE      (1 << 5) // small pictures: runs through its four frames
#define FX_VAR_START  (1 << 6) // the random offset only counts at the start...
#define FX_VAR_END    (1 << 7) // ... or only at the end
#define FX_FLIP       (1 << 8) // the picture looks the other way

struct TmFx
{
    u16 template;
    u8 path, ease, from, to;
    s8 x0, y0, x1, y1;      // offsets, x forwards. POLAR: x = radius, y = height of the middle
    s8 middleX;             // POLAR: moves the middle
    u8 varX, varY;
    u8 count, interval, life;
    s8 arc, wave;           // MOVE: height of the arc, height of the wave. POLAR: how far it falls, turn of the picture
    u8 w0, w1, h0, h1;      // size in percent at the start and at the end (big pictures)
    s8 rot, spin;           // 256 = full circle; spin in 1/8 per step (POLAR: turns the circle)
    u8 layer;               // smaller = further in front
    u16 flags;
};

struct TmHit
{
    u16 fx[2];
    u16 sound;
    u16 cast;
};

static void SpriteCB_TmFx(struct Sprite *sprite);

#define BIG(_pic, _pal) { .tileTag = _pic, .paletteTag = _pal, .oam = &gOamData_AffineDouble_ObjNormal_64x64, .anims = gDummySpriteAnimTable, .callback = SpriteCB_TmFx }
#define SMALL(_pic, _pal) { .tileTag = _pic, .paletteTag = _pal, .oam = &gOamData_AffineOff_ObjNormal_16x16, .anims = gDummySpriteAnimTable, .callback = SpriteCB_TmFx }
#define TINY(_pic, _pal) { .tileTag = _pic, .paletteTag = _pal, .oam = &gOamData_AffineOff_ObjNormal_8x8, .anims = gDummySpriteAnimTable, .callback = SpriteCB_TmFx }

#include "data/tourmaline_move_fx.h"

#define sTime    data[0]
#define sFx      data[1]
#define sIndex   data[2]
#define sStartX  data[3]
#define sStartY  data[4]
#define sEndX    data[5]
#define sEndY    data[6]
#define sAngle   data[7]

static s32 Forwards(void)
{
    return IsOnPlayerSide(gBattleAnimAttacker) ? 1 : -1;
}

static bool32 HitsBothFoes(void)
{
    enum MoveTarget target = GetBattlerMoveTargetType(gBattleAnimAttacker, gAnimMoveIndex);

    return IsDoubleBattle() && (target == TARGET_BOTH || target == TARGET_FOES_AND_ALLY) && !IsBattlerAlly(gBattleAnimAttacker, gBattleAnimTarget)
        && IsBattlerSpriteVisible(GetPartnerBattler(gBattleAnimTarget));
}

static void GetBattlerMiddle(u32 battler, s32 *x, s32 *y)
{
    *x = GetBattlerSpriteCoord(battler, BATTLER_COORD_X_2);
    *y = GetBattlerSpriteCoord(battler, BATTLER_COORD_Y_PIC_OFFSET);
}

static void GetAnchor(u32 where, s32 *x, s32 *y)
{
    s32 x2, y2;

    switch (where)
    {
    case AT_ATTACKER:
        GetBattlerMiddle(gBattleAnimAttacker, x, y);
        break;
    case AT_TARGET:
        GetBattlerMiddle(gBattleAnimTarget, x, y);
        if (HitsBothFoes())
        {
            GetBattlerMiddle(GetPartnerBattler(gBattleAnimTarget), &x2, &y2);
            *x = (*x + x2) / 2;
            *y = (*y + y2) / 2;
        }
        break;
    case AT_MIDDLE:
        GetAnchor(AT_ATTACKER, &x2, &y2);
        GetAnchor(AT_TARGET, x, y);
        *x = (*x + x2) / 2;
        *y = (*y + y2) / 2;
        break;
    default:
        *x = 120;
        *y = 56;
        break;
    }
}

static s32 ClampS16(s32 v)
{
    return v > 32767 ? 32767 : (v < -32768 ? -32768 : v);
}

// size in percent, negative = mirrored; angle clockwise
static void SetMatrix(struct Sprite *sprite, s32 width, s32 height, u32 angle)
{
    struct OamMatrix *m = &gOamMatrices[sprite->oam.matrixNum];
    s32 sx = 25600 / (width == 0 ? 1 : width);
    s32 sy = 25600 / (height == 0 ? 1 : height);
    s32 cos = gSineTable[(angle & 0xFF) + 64], sin = gSineTable[angle & 0xFF];

    m->a = ClampS16(cos * sx / 256);
    m->b = ClampS16(sin * sx / 256);
    m->c = ClampS16(-sin * sy / 256);
    m->d = ClampS16(cos * sy / 256);
}

static s32 Ease(u32 ease, s32 t, s32 n)
{
    s32 p = t * 256 / n;

    switch (ease)
    {
    case EASE_IN:
        return p * p / 256;
    case EASE_OUT:
        return 256 - (256 - p) * (256 - p) / 256;
    case EASE_HIT:
        p = min(256, p * 2);
        return p * p / 256;
    default:
        return p;
    }
}

static void SpriteCB_TmFx(struct Sprite *sprite)
{
    const struct TmFx *fx = &sTmFx[sprite->sFx];
    s32 t = sprite->sTime++, n = fx->life;
    s32 p, x, y, angle = fx->rot, forwards = Forwards(), side = (fx->flags & FX_FLIP) ? -forwards : forwards;
    bool32 small = sprite->oam.affineMode == ST_OAM_AFFINE_OFF;

    if (t >= n)
    {
        DestroyAnimSprite(sprite);
        return;
    }
    p = Ease(fx->ease, t, n);
    if (fx->path == PATH_POLAR)
    {
        s32 radius = fx->x0 + (fx->x1 - fx->x0) * p / 256;
        u32 around = (sprite->sAngle + fx->spin * t / 8) & 0xFF;

        x = Cos(around, radius);
        y = Sin(around, radius);
        if (fx->flags & FX_FLAT)
        {
            y /= 3;
            sprite->subpriority = y < 0 ? 60 : fx->layer;
        }
        x += sprite->sStartX + (sprite->sEndX - sprite->sStartX) * p / 256;
        y += sprite->sStartY + (sprite->sEndY - sprite->sStartY) * p / 256 + fx->arc * p * p / 65536;
        angle += (fx->flags & FX_AIM) ? (s32)around : fx->wave * t / 8;
    }
    else
    {
        x = sprite->sStartX + (sprite->sEndX - sprite->sStartX) * p / 256;
        y = sprite->sStartY + (sprite->sEndY - sprite->sStartY) * p / 256 - Sin(p / 2, fx->arc);
        if (fx->wave)
            y += Sin((t * 3 + sprite->sIndex * 64) & 0xFF, fx->wave);
        angle += fx->spin * t / 8 + ((fx->flags & FX_AIM) ? sprite->sAngle : 0);
    }
    sprite->x = x;
    sprite->y = y;
    // everything runs at four steps per frame, so it has to flicker slower than that
    sprite->invisible = (!(fx->flags & FX_SOLID) && n - t < min(24, n / 3) && (t & 4))
                     || x < -64 || x > 304 || y < -64 || y > 176;
    if (small)
    {
        u32 frame = (fx->flags & FX_CYCLE) ? sprite->sIndex + t / 12 : sprite->sIndex;
        sprite->oam.tileNum = sprite->sheetTileStart + (frame & 3) * (sprite->oam.size == SPRITE_SIZE(8x8) ? 1 : 4);
    }
    else
    {
        s32 w = fx->w0 + (fx->w1 - fx->w0) * p / 256, h = fx->h0 + (fx->h1 - fx->h0) * p / 256;

        if (fx->flags & FX_AIM)
            SetMatrix(sprite, w, (fx->path == PATH_MOVE && forwards < 0) ? -h : h, angle);
        else
            SetMatrix(sprite, w * side, h, angle * side);
    }
}

static s32 Vary(u32 range)
{
    return range == 0 ? 0 : (s32)(Random2() % (2 * range + 1)) - (s32)range;
}

// for the autopilot: counts pictures that found no room (1 = no tiles or palette, 0x100 = no sprite, 0x10000 = no matrix)
#ifdef TOURMALINE_AUTOPILOT
EWRAM_DATA u32 gTmFxFailed = 0;
#define FX_FAILED(n) (gTmFxFailed += (n))
#else
#define FX_FAILED(n)
#endif

#define FX_SPARE_SPRITES 6

static void CreateTmFx(u32 fxId, u32 index)
{
    const struct TmFx *fx = &sTmFx[fxId];
    const struct SpriteTemplate *template = &sTmFxTemplates[fx->template];
    s32 x0, y0, x1, y1, vx, vy, forwards = Forwards();
    struct Sprite *sprite;
    u32 id, i, freeSprites;

    if (!TryLoadSpriteAssets(template))
    {
        FX_FAILED(1);
        return;
    }
    // the battle itself needs a few free sprites: a crowded move (doubles) simply shows fewer particles
    for (i = 0, freeSprites = 0; i < MAX_SPRITES; i++)
        freeSprites += !gSprites[i].inUse;
    if (freeSprites <= FX_SPARE_SPRITES)
    {
        FX_FAILED(0x100);
        return;
    }
    id = CreateSpriteUnchecked(template, 0, 0, (fx->flags & FX_BEHIND) ? 60 : fx->layer);
    if (id == MAX_SPRITES)
    {
        FX_FAILED(0x100);
        return;
    }
    sprite = &gSprites[id];
    // a big picture that got no matrix
    if (template->oam->affineMode != ST_OAM_AFFINE_OFF && sprite->oam.affineMode == ST_OAM_AFFINE_OFF)
    {
        DestroySprite(sprite);
        FX_FAILED(0x10000);
        return;
    }
    gAnimVisualTaskCount++;
    sprite->affineAnimPaused = TRUE;
    sprite->oam.priority = GetBattlerSpriteBGPriority(gBattleAnimAttacker);
    if (fx->flags & FX_BLEND)
        sprite->oam.objMode = ST_OAM_OBJ_BLEND;

    GetAnchor(fx->from, &x0, &y0);
    GetAnchor(fx->to, &x1, &y1);
    vx = Vary(fx->varX);
    vy = Vary(fx->varY);
    if (fx->path == PATH_MOVE)
    {
        x0 += fx->x0 * forwards;
        x1 += fx->x1 * forwards;
    }
    else
    {
        x0 += fx->middleX * forwards;
        x1 += fx->middleX * forwards;
    }
    y0 += fx->y0;
    y1 += fx->y1;
    if (!(fx->flags & FX_VAR_END))
    {
        x0 += vx;
        y0 += vy;
    }
    if (!(fx->flags & FX_VAR_START))
    {
        x1 += vx;
        y1 += vy;
    }
    // the feet of the player's Pokémon are behind the text box: what lies on the ground moves up a bit
    if (fx->y0 >= 0 && fx->y0 <= 34)
        y0 = min(y0, 102);
    if (fx->y1 >= 0 && fx->y1 <= 34)
        y1 = min(y1, 102);
    sprite->sTime = 0;
    sprite->sFx = fxId;
    sprite->sIndex = index;
    sprite->sStartX = x0;
    sprite->sStartY = y0;
    sprite->sEndX = x1;
    sprite->sEndY = y1;
    if (fx->path == PATH_POLAR)
        // all at once: evenly around the circle. One after the other: far apart from each other
        sprite->sAngle = fx->interval == 0 ? index * 256 / fx->count + fx->rot : index * 95 + fx->rot;
    else
        sprite->sAngle = ArcTan2(x1 - x0, y1 - y0) >> 8;
    SpriteCB_TmFx(sprite);
}

// args: number of the effect
void AnimTask_TmFx(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    const struct TmFx *fx;

    if (task->data[0] == 0)
    {
        task->data[0] = 1;
        task->data[1] = gBattleAnimArgs[0];
    }
    fx = &sTmFx[task->data[1]];
    if (task->data[2] != 0)
    {
        task->data[2]--;
        return;
    }
    do
    {
        CreateTmFx(task->data[1], task->data[3]);
        task->data[3]++;
    } while (fx->interval == 0 && task->data[3] < fx->count);
    task->data[2] = fx->interval - 1;
    if (task->data[3] >= fx->count)
        DestroyAnimVisualTask(taskId);
}

// ---------------------------------------------------------------- the hit of the animations that kept their old script
// (Z-moves, G-Max moves, attacks that change their look): when the target shakes for the first time, it gets the
// burst and the sound of the attack's type
static EWRAM_DATA bool8 sHitShown = FALSE;

void TmHit_Reset(void)
{
    sHitShown = FALSE;
}

static enum Type GetAnimType(enum Move move)
{
    enum Type type = GetMoveType(move);

    if (gBattleStruct != NULL && gBattleStruct->dynamicMoveType != 0)
        type = gBattleStruct->dynamicMoveType & 0x3F;
    if (type >= NUMBER_OF_MON_TYPES || sTmHits[type].sound == 0)
        type = TYPE_NORMAL;
    return type;
}

// Every attack that does damage begins with the call of its type
void TmCast_Play(enum Move move)
{
    if (move == MOVE_NONE || move >= MOVES_COUNT_ALL || GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS || IsContest())
        return;
    PlaySE1WithPanning(sTmHits[GetAnimType(move)].cast, BattleAnimAdjustPanning(SOUND_PAN_ATTACKER));
}

void TmHit_OnShake(u32 spriteId)
{
    enum Type type;

    if (sHitShown || !gAnimScriptActive || gAnimMoveIndex == MOVE_NONE || gAnimMoveIndex >= MOVES_COUNT_ALL
     || GetMoveCategory(gAnimMoveIndex) == DAMAGE_CATEGORY_STATUS
     || gBattleAnimTarget == gBattleAnimAttacker || spriteId != gBattlerSpriteIds[gBattleAnimTarget])
        return;
    sHitShown = TRUE;
    type = GetAnimType(gAnimMoveIndex);
    for (u32 i = 0; i < 2 && HasFreeAnimTags(4); i++) // the script may still need two itself
    {
        u32 taskId = CreateTask(AnimTask_TmFx, 5);

        gTasks[taskId].data[0] = 1;
        gTasks[taskId].data[1] = sTmHits[type].fx[i];
        gAnimVisualTaskCount++;
    }
    PlaySE12WithPanning(sTmHits[type].sound, BattleAnimAdjustPanning(SOUND_PAN_TARGET));
}

// ---------------------------------------------------------------- the Pokémon
static void MoveMon(u32 battler, u32 motion, s32 strength, s32 t, s32 n)
{
    u32 spriteId = gBattlerSpriteIds[battler];
    struct Sprite *sprite = &gSprites[spriteId];
    s32 forwards = Forwards(), p = t * 256 / n, half = Sin(p / 2, 256);  // half: 0 -> 256 -> 0
    s32 x = 0, y = 0, w = 0x100, h = 0x100, rot = 0;
    bool32 scale = FALSE, invisible = FALSE;

    switch (motion)
    {
    case TM_MON_LUNGE:
        // a short step back, then forwards
        x = p < 64 ? -strength * p / 256 : strength * Sin((p - 64) * 2 / 3, 256) / 256 - (p < 96 ? strength * (96 - p) / 128 : 0);
        x *= forwards;
        break;
    case TM_MON_HOP:
        y = -strength * half / 256;
        break;
    case TM_MON_SHAKE:
        x = (t & 4) ? strength : -strength;
        if (p > 170)
            x /= 2;
        break;
    case TM_MON_SPIN:
        scale = TRUE;
        rot = forwards * strength * p * 256;
        break;
    case TM_MON_GROW:
        scale = TRUE;
        w = h = 0x100 - strength * half / 256;
        break;
    case TM_MON_SQUASH:
        scale = TRUE;
        w = 0x100 - strength * half / 512;
        h = 0x100 + strength * half / 256;
        break;
    case TM_MON_TILT:
        scale = TRUE;
        rot = forwards * Sin((p * 2) & 0xFF, strength) * 256;
        break;
    case TM_MON_DASH:
        // out over the front edge, back in from behind
        x = p < 112 ? p * p / 40 : (p < 144 ? 400 : -(256 - p));
        x *= forwards;
        invisible = p >= 112 && p < 144;
        break;
    case TM_MON_DIVE:
        y = p < 80 ? -p * p / 40 : (p < 190 ? -160 : -(256 - p) * (256 - p) / 32);
        invisible = p >= 80 && p < 190;
        break;
    case TM_MON_VANISH:
        invisible = (p < 48 || p > 208) ? (t & 4) != 0 : TRUE;
        break;
    case TM_MON_KNOCK:
        x = forwards * strength * (p < 48 ? p * 5 : 256 - (p - 48) * 256 / 208) / 256;
        break;
    case TM_MON_SINK:
        y = strength * half / 256;
        break;
    case TM_MON_SWAY:
        x = Sin((p * 2) & 0xFF, strength);
        break;
    case TM_MON_STOMP:
        if (p < 144)
        {
            y = -Sin(p * 128 / 144, strength);
        }
        else
        {
            scale = TRUE;
            h = 0x100 + Sin((p - 144) * 128 / 112, 0x60);
        }
        break;
    }
    if (motion == TM_MON_STOMP && p < 144)
        SetSpriteRotScale(spriteId, 0x100, 0x100, 0);
    if (scale)
    {
        SetSpriteRotScale(spriteId, w, h, rot);
        if (motion != TM_MON_SPIN)
            SetBattlerSpriteYOffsetFromYScale(spriteId);
    }
    sprite->x2 = x;
    if (!scale || motion == TM_MON_SPIN)
        sprite->y2 = y;
    x += sprite->x;
    y += sprite->y;
    sprite->invisible = invisible || x < -48 || x > 288 || y < -48 || y > 176;  // coordinates wrap around further out
}

#define TM_MON_STAYS_AWAY 0x1000 // added to the frames: invisible afterwards (first turn of Fly, Dig...)

static bool32 NeedsMatrix(u32 motion)
{
    return motion == TM_MON_SPIN || motion == TM_MON_GROW || motion == TM_MON_SQUASH || motion == TM_MON_TILT || motion == TM_MON_STOMP;
}

// args: 0 = attacker, 1 = target(s); TM_MON_...; strength; frames
void AnimTask_TmMon(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    u32 i;

    if (task->data[0] == 0)
    {
        u32 battler = gBattleAnimArgs[0] ? gBattleAnimTarget : gBattleAnimAttacker;

        task->data[1] = gBattleAnimArgs[1];
        task->data[2] = gBattleAnimArgs[2];
        task->data[3] = max(1, gBattleAnimArgs[3] & ~TM_MON_STAYS_AWAY);
        task->data[4] = gBattleAnimArgs[3] & TM_MON_STAYS_AWAY;
        task->data[5] = battler;
        task->data[6] = (gBattleAnimArgs[0] && HitsBothFoes()) ? GetPartnerBattler(battler) : MAX_BATTLERS_COUNT;
        for (i = 5; i <= 6; i++)
        {
            u32 spriteId;

            if (task->data[i] == MAX_BATTLERS_COUNT)
                continue;
            spriteId = gBattlerSpriteIds[task->data[i]];
            if (!IsBattlerSpriteVisible(task->data[i]) || gSprites[spriteId].invisible)
                task->data[i] = MAX_BATTLERS_COUNT;
            else if (NeedsMatrix(task->data[1]))
                PrepareBattlerSpriteForRotScale(spriteId, ST_OAM_OBJ_NORMAL);
        }
    }
    for (i = 5; i <= 6; i++)
    {
        u32 spriteId;

        if (task->data[i] == MAX_BATTLERS_COUNT)
            continue;
        spriteId = gBattlerSpriteIds[task->data[i]];
        if (task->data[0] < task->data[3])
        {
            MoveMon(task->data[i], task->data[1], task->data[2], task->data[0], task->data[3]);
        }
        else
        {
            if (NeedsMatrix(task->data[1]))
                ResetSpriteRotScale(spriteId);
            gSprites[spriteId].x2 = 0;
            gSprites[spriteId].y2 = 0;
            gSprites[spriteId].invisible = task->data[4] != 0;
        }
    }
    if (task->data[0]++ >= task->data[3])
        DestroyAnimVisualTask(taskId);
}
