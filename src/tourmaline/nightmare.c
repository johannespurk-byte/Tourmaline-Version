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
#include "random.h"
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

// Tourmaline: the bad dream after the professor scene. The player falls into the darkness, ETERNATUS
// catches them, CALYREX brings them back, then the game begins in the bed on CORALIA ISLE.
// The whirl is one picture with 14 shades that turns because its colours move on. All pictures:
// dev_scripts/tourmaline/island/make_nightmare_gfx.py. START skips the scene.

#define SHADES       14
#define WHIRL_BANKS  8      // the whirl gets darker to the outside: BG palettes 0-7
#define STAR_PALETTE 8
#define PLAYER_PAL   13
#define ETERNATUS_PAL 14
#define CALYREX_PAL  15
#define LIGHT_MAX    32
#define BOX_TOP      112
#define CENTER_X     120
#define CENTER_Y     60
#define NO_SPRITE    0xFFFF

#define TAG_DARK     0x7D00
#define TAG_LIGHT    0x7D01
#define TAG_FX(kind) (0x7D10 + (kind))

enum { ACT_NONE, ACT_FALL, ACT_LAND, ACT_EYES, ACT_LIGHTNING, ACT_APPEAR, ACT_ORBS, ACT_HANDS, ACT_DEVOUR, ACT_PETAL, ACT_RESCUE, ACT_DUEL, ACT_BANISH, ACT_BLOOM, ACT_RISE };
enum { FX_EYES, FX_HAND, FX_ORB, FX_BOLT, FX_PETAL, FX_SPARK, FX_RING, FX_FLOWER, FX_COUNT };
enum { NAME_NONE, NAME_UNKNOWN, NAME_ETERNATUS, NAME_CALYREX };

struct Line
{
    const u8 *text[2];
    u8 act;                         // happens before the words
    u8 name;
};

struct Actor                        // the player, ETERNATUS or CALYREX
{
    u16 sprite;
    u16 scale;                      // 256: normal
    u16 toScale;
    s16 toX, toY;                   // glides there
    u8 angle;
    u8 spin;
    u8 matrix;
    u8 hover;                       // height
};

struct Nightmare
{
    u8 state;
    u8 line;
    u8 light;                       // 0: nightmare, LIGHT_MAX: the light of CALYREX
    u8 toLight;
    u8 dark;                        // 0 to LIGHT_MAX: black
    u8 toDark;
    u8 red;                         // 0 to LIGHT_MAX: the anger of ETERNATUS
    u8 toRed;
    u8 flash;
    u8 shake;                       // frames
    u16 turn;                       // of the whirl, 16: one shade
    u8 speed;
    u16 timer;
    u16 frame;
    struct Actor player;
    struct Actor eternatus;
    struct Actor calyrex;
    u8 orbs;                        // in the air
    bool8 orbsFly;
    bool8 handsGo;
    bool8 eyesGo;
    bool8 petals;                   // rain
    bool8 falling;
};

enum { STATE_FADE_IN, STATE_ACT, STATE_TEXT, STATE_WAIT, STATE_FADE_OUT };

static EWRAM_DATA struct Nightmare *sDream = NULL;

static const u32 sWhirl_Gfx[] = INCGFX_U32("graphics/tourmaline_nightmare/whirl.png", ".4bpp.smol");
static const u32 sWhirl_Tilemap[] = INCGFX_U32("graphics/tourmaline_nightmare/whirl.bin", ".smolTM");
static const u32 sEyes_Gfx[] = INCGFX_U32("graphics/tourmaline_nightmare/eyes.png", ".4bpp.smol");
static const u32 sHand_Gfx[] = INCGFX_U32("graphics/tourmaline_nightmare/hand.png", ".4bpp.smol");
static const u32 sOrb_Gfx[] = INCGFX_U32("graphics/tourmaline_nightmare/orb.png", ".4bpp.smol");
static const u32 sBolt_Gfx[] = INCGFX_U32("graphics/tourmaline_nightmare/bolt.png", ".4bpp.smol");
static const u32 sPetal_Gfx[] = INCGFX_U32("graphics/tourmaline_nightmare/petal.png", ".4bpp.smol");
static const u32 sSpark_Gfx[] = INCGFX_U32("graphics/tourmaline_nightmare/spark.png", ".4bpp.smol");
static const u32 sRing_Gfx[] = INCGFX_U32("graphics/tourmaline_nightmare/ring.png", ".4bpp.smol");
static const u32 sFlower_Gfx[] = INCGFX_U32("graphics/tourmaline_nightmare/flower.png", ".4bpp.smol");
static const u16 sDark_Pal[] = INCGFX_U16("graphics/tourmaline_nightmare/eyes.png", ".gbapal");
static const u16 sLight_Pal[] = INCGFX_U16("graphics/tourmaline_nightmare/petal.png", ".gbapal");

static const struct Line sLines[] =
{
    {{COMPOUND_STRING("…\nYou are falling. Deeper and deeper…"), COMPOUND_STRING("…\nDu fällst. Immer tiefer…")}, ACT_FALL},
    {{COMPOUND_STRING("Where are you?\nIt is so dark here…"), COMPOUND_STRING("Wo bist du?\nEs ist so dunkel hier…")}, ACT_LAND},
    {{COMPOUND_STRING("Eyes. There are eyes everywhere…\nSomething is watching you!"), COMPOUND_STRING("Augen. Überall sind Augen…\nEtwas beobachtet dich!")}, ACT_EYES},
    {{COMPOUND_STRING("Lightning! And in its glow…\na giant shadow!"), COMPOUND_STRING("Ein Blitz! Und in seinem Schein…\nein riesiger Schatten!")}, ACT_LIGHTNING},
    {{COMPOUND_STRING("So young… and already the light\nof the TOURMALINE clings to you."), COMPOUND_STRING("So jung… und schon klebt das\nLicht des TURMALIN an dir.")}, ACT_APPEAR, NAME_UNKNOWN},
    {{COMPOUND_STRING("I am ETERNATUS. Give me your\nlight, child of the isle!"), COMPOUND_STRING("Ich bin ENDYNALOS. Gib mir\ndein Licht, Kind der Insel!")}, ACT_ORBS, NAME_ETERNATUS},
    {{COMPOUND_STRING("The shadows are reaching for you!\nYou can't move!"), COMPOUND_STRING("Die Schatten greifen nach dir!\nDu kannst dich nicht bewegen!")}, ACT_HANDS},
    {{COMPOUND_STRING("Sleep, {PLAYER}!\nYou will never wake up again!"), COMPOUND_STRING("Schlaf, {PLAYER}!\nDu wirst nie wieder aufwachen!")}, ACT_DEVOUR, NAME_ETERNATUS},
    {{COMPOUND_STRING("…A petal?\nHere, in the middle of the darkness?"), COMPOUND_STRING("…Ein Blütenblatt?\nHier, mitten in der Finsternis?")}, ACT_PETAL},
    {{COMPOUND_STRING("Begone, ETERNATUS!\nThis dream does not belong to you!"), COMPOUND_STRING("Weiche, ENDYNALOS!\nDieser Traum gehört dir nicht!")}, ACT_RESCUE, NAME_UNKNOWN},
    {{COMPOUND_STRING("CALYREX, King of Bountiful Harvest,\nstands before you and protects you!"), COMPOUND_STRING("CORONOSPA, der König der Fülle,\nstellt sich schützend vor dich!")}, ACT_DUEL},
    {{COMPOUND_STRING("His light tears the nightmare apart!"), COMPOUND_STRING("Sein Licht zerreißt den Albtraum!")}, ACT_BANISH},
    {{COMPOUND_STRING("Don't be afraid, {PLAYER}.\nHe is gone. But not forever…"), COMPOUND_STRING("Hab keine Angst, {PLAYER}.\nEr ist fort. Aber nicht für immer…")}, ACT_BLOOM, NAME_CALYREX},
    {{COMPOUND_STRING("Find the halves of the TOURMALINE\nbefore he finds them!"), COMPOUND_STRING("Finde die Hälften des TURMALIN,\nbevor er sie findet!")}, ACT_NONE, NAME_CALYREX},
    {{COMPOUND_STRING("And now… wake up!"), COMPOUND_STRING("Und jetzt… wach auf!")}, ACT_RISE, NAME_CALYREX},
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

static const u16 sText_Pal[] = {RGB_BLACK, RGB_WHITE, RGB(9, 6, 14), RGB(24, 20, 30), RGB(7, 3, 12), RGB(17, 9, 25), RGB(11, 5, 18), RGB(27, 11, 23), RGB(15, 5, 14)};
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
    u32 bank, i, step = sDream->turn / 16;
    u32 glow = max(sDream->light * 3 / 4, min(sDream->flash, LIGHT_MAX)); // no dark edges then

    for (i = 0; i < SHADES; i++)
    {
        u16 color = MixColors(sDark[(i + step) % SHADES], RGB(12, 0, 3), sDream->red * 2 / 3);

        color = MixColors(color, sLight[(i + step) % SHADES], sDream->light);
        color = MixColors(color, RGB_BLACK, sDream->dark);
        color = MixColors(color, RGB(27, 25, 31), min(sDream->flash, LIGHT_MAX));
        for (bank = 0; bank < WHIRL_BANKS; bank++)
            SetColor(BG_PLTT_ID(bank) + 1 + i, MixColors(color, RGB_BLACK, bank * (LIGHT_MAX - glow) * 3 / LIGHT_MAX));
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

// ---------------------------------------------------------------- small sprites

#define tKind   data[7]
#define tAge    data[6]

static void SpriteCB_Fx(struct Sprite *sprite);

static const struct OamData sOam_64x32 = {.shape = SPRITE_SHAPE(64x32), .size = SPRITE_SIZE(64x32), .priority = 1};
static const struct OamData sOam_32x64 = {.shape = SPRITE_SHAPE(32x64), .size = SPRITE_SIZE(32x64), .priority = 1};
static const struct OamData sOam_16x16 = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 1};
static const struct OamData sOam_64x64 = {.shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 1};

static const struct
{
    const u32 *gfx;
    const struct OamData *oam;
    u16 size;       // of all frames
    u8 tiles;       // of one frame
    u8 subpriority;
    u16 palette;
} sFx[FX_COUNT] =
{
    [FX_EYES]   = {sEyes_Gfx,   &sOam_64x32, 3 * 64 * 32 / 2, 32, 40, TAG_DARK},
    [FX_HAND]   = {sHand_Gfx,   &sOam_32x64, 32 * 64 / 2,     32, 5,  TAG_DARK},
    [FX_ORB]    = {sOrb_Gfx,    &sOam_16x16, 2 * 16 * 16 / 2, 4,  4,  TAG_DARK},
    [FX_BOLT]   = {sBolt_Gfx,   &sOam_32x64, 2 * 32 * 64 / 2, 32, 45, TAG_DARK},
    [FX_PETAL]  = {sPetal_Gfx,  &sOam_16x16, 4 * 16 * 16 / 2, 4,  3,  TAG_LIGHT},
    [FX_SPARK]  = {sSpark_Gfx,  &sOam_16x16, 2 * 16 * 16 / 2, 4,  3,  TAG_LIGHT},
    [FX_RING]   = {sRing_Gfx,   &sOam_64x64, 64 * 64 / 2,     64, 6,  TAG_LIGHT},
    [FX_FLOWER] = {sFlower_Gfx, &sOam_16x16, 4 * 16 * 16 / 2, 4,  12, TAG_LIGHT},
};

static void LoadFx(void)
{
    static const struct SpritePalette sPalettes[] = {{sDark_Pal, TAG_DARK}, {sLight_Pal, TAG_LIGHT}};
    u32 i;

    for (i = 0; i < FX_COUNT; i++)
    {
        struct CompressedSpriteSheet sheet = {sFx[i].gfx, sFx[i].size, TAG_FX(i)};

        LoadCompressedSpriteSheet(&sheet);
    }
    LoadSpritePalette(&sPalettes[0]);
    LoadSpritePalette(&sPalettes[1]);
}

static struct Sprite *CreateFx(u32 kind, s32 x, s32 y)
{
    struct SpriteTemplate template = {.tileTag = TAG_FX(kind), .paletteTag = sFx[kind].palette, .oam = sFx[kind].oam, .callback = SpriteCB_Fx};
    u32 id = CreateSprite(&template, x, y, sFx[kind].subpriority);

    if (id == MAX_SPRITES)
        return NULL;
    gSprites[id].tKind = kind;
    gSprites[id].coordOffsetEnabled = TRUE;
    return &gSprites[id];
}

static void SetFxFrame(struct Sprite *sprite, u32 frame)
{
    sprite->oam.tileNum = GetSpriteTileStartByTag(TAG_FX(sprite->tKind)) + frame * sFx[sprite->tKind].tiles;
}

static u32 CountFx(u32 kind)
{
    u32 i, n = 0;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_Fx && gSprites[i].tKind == kind)
            n++;
    }
    return n;
}

// a spark that flies away: data[0], data[1] speed in 1/16 pixels, data[2] life
static void Spark(s32 x, s32 y, s32 dx, s32 dy, u32 life)
{
    struct Sprite *sprite = CreateFx(FX_SPARK, x, y);

    if (sprite == NULL)
        return;
    sprite->data[0] = dx;
    sprite->data[1] = dy;
    sprite->data[2] = life;
}

static void Burst(s32 x, s32 y, u32 count, u32 speed)
{
    u32 i;

    for (i = 0; i < count; i++)
        Spark(x, y, Cos(i * 256 / count, speed), Sin(i * 256 / count, speed), 24 + i % 3 * 4);
}

static void SpriteCB_Fx(struct Sprite *sprite)
{
    s32 t = sprite->tAge++, n;

    switch (sprite->tKind)
    {
    case FX_EYES: // data[0]: when they open
        t -= sprite->data[0];
        sprite->invisible = t < 0;
        if (t == 0)
            PlaySE(SE_M_FAINT_ATTACK);
        n = (t + sprite->data[0] * 5) % 150; // they blink
        SetFxFrame(sprite, t < 6 ? 0 : t < 12 ? 1 : n < 4 ? 1 : n < 8 ? 0 : 2);
        sprite->x2 = Sin(t & 0xFF, 2);
        if (sDream->eyesGo)
            DestroySprite(sprite);
        break;
    case FX_HAND: // data[0]: height, data[1]: when it comes
        t -= sprite->data[1];
        if (sDream->handsGo)
        {
            sprite->y += 3;
            if (sprite->y > DISPLAY_HEIGHT + 32)
                DestroySprite(sprite);
            break;
        }
        if (t >= 0 && sprite->y > sprite->data[0])
            sprite->y -= 2;
        sprite->x2 = Sin((t * 3 + sprite->data[1] * 9) & 0xFF, 4);
        sprite->y2 = Sin((t * 4) & 0xFF, 2);
        break;
    case FX_ORB: // data[0]: angle, data[1]: distance; flying: from data[2], data[3] to data[4], data[5]
        SetFxFrame(sprite, t / 4 % 2);
        if (!sDream->orbsFly && sprite->data[2] == 0)
        {
            sprite->data[0] += 4;
            if (sprite->data[1] < 52)
                sprite->data[1]++;
            sprite->x = gSprites[sDream->eternatus.sprite].x + Cos(sprite->data[0] & 0xFF, sprite->data[1]);
            sprite->y = gSprites[sDream->eternatus.sprite].y + Sin(sprite->data[0] & 0xFF, sprite->data[1] / 2);
            break;
        }
        if (sprite->data[2] == 0) // from now on towards the player, one after the other
        {
            sprite->data[2] = sprite->x;
            sprite->data[3] = sprite->y;
            sprite->tAge = -(sprite->data[0] & 0x1F);
            break;
        }
        if (t < 0)
            break;
        sprite->x = sprite->data[2] + (sprite->data[4] - sprite->data[2]) * t / 24;
        sprite->y = sprite->data[3] + (sprite->data[5] - sprite->data[3]) * t / 24;
        if (t >= 24)
        {
            sDream->shake = 8;
            if (sDream->calyrex.sprite != NO_SPRITE) // off the shield
            {
                PlaySE(SE_M_REFLECT);
                Burst(sprite->x, sprite->y, 5, 28);
            }
            else
            {
                PlaySE(SE_EFFECTIVE);
                sDream->flash = 10;
            }
            DestroySprite(sprite);
        }
        break;
    case FX_BOLT:
        SetFxFrame(sprite, sprite->data[0]);
        sprite->invisible = t % 4 == 3;
        if (t > 14)
            DestroySprite(sprite);
        break;
    case FX_PETAL: // data[0]: x speed, data[1]: y speed, data[2], data[3]: place in 1/16 pixels, data[4]: phase
        if (t == 0)
        {
            sprite->data[2] = sprite->x * 16;
            sprite->data[3] = sprite->y * 16;
        }
        sprite->data[2] += sprite->data[0];
        sprite->data[3] += sprite->data[1];
        sprite->x = sprite->data[2] / 16;
        sprite->y = sprite->data[3] / 16;
        sprite->x2 = Sin((t * 3 + sprite->data[4]) & 0xFF, 9);
        SetFxFrame(sprite, (t / 10 + sprite->data[4]) % 4);
        if (sprite->y > DISPLAY_HEIGHT + 8 || sprite->y < -16 || sprite->x < -16)
            DestroySprite(sprite);
        break;
    case FX_SPARK:
        n = t * sprite->data[0] / 16;
        sprite->x2 = n;
        sprite->y2 = t * sprite->data[1] / 16;
        SetFxFrame(sprite, t > sprite->data[2] / 2 || t % 6 > 3);
        if (t >= sprite->data[2])
            DestroySprite(sprite);
        break;
    case FX_RING: // around CALYREX, flickers when it comes and goes; data[0]: life
        sprite->x = gSprites[sDream->calyrex.sprite].x;
        sprite->y = gSprites[sDream->calyrex.sprite].y;
        sprite->invisible = (t < 20 || t > sprite->data[0] - 20) ? t % 4 < 2 : t % 8 == 7;
        if (t >= sprite->data[0])
            DestroySprite(sprite);
        break;
    case FX_FLOWER: // data[0]: when it grows
        t -= sprite->data[0];
        sprite->invisible = t < 0;
        SetFxFrame(sprite, t < 10 ? 0 : t < 20 ? 1 : t < 30 ? 2 : 3);
        if (t > 30)
            sprite->x2 = Sin((t * 2) & 0xFF, 1);
        break;
    }
}

#undef tKind
#undef tAge

// ---------------------------------------------------------------- the player, ETERNATUS and CALYREX

static void BlendActor(u32 palette, u32 coeff, u16 color)
{
    if (!gPaletteFade.active)
        BlendPalette(OBJ_PLTT_ID(palette), 16, coeff, color);
}

static void ShowActor(struct Actor *actor, u16 spriteId, s32 scale, u32 subpriority)
{
    struct Sprite *sprite;

    actor->sprite = spriteId;
    if (spriteId == NO_SPRITE)
        return;
    sprite = &gSprites[spriteId];
    actor->matrix = AllocOamMatrix();
    actor->scale = actor->toScale = scale;
    actor->toX = sprite->x;
    actor->toY = sprite->y;
    actor->angle = actor->spin = 0;
    actor->hover = 4;
    sprite->oam.priority = 1;
    sprite->subpriority = subpriority;
    sprite->coordOffsetEnabled = TRUE;
    sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    sprite->oam.matrixNum = actor->matrix;
    CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
}

static void HideActor(struct Actor *actor)
{
    if (actor->sprite == NO_SPRITE)
        return;
    gSprites[actor->sprite].oam.affineMode = ST_OAM_AFFINE_OFF; // the matrix is freed here
    FreeOamMatrix(actor->matrix);
    FreeAndDestroyMonPicSpriteNoPalette(actor->sprite);
    actor->sprite = NO_SPRITE;
}

static s32 Approach(s32 value, s32 target, s32 step)
{
    return value < target ? min(value + step, target) : max(value - step, target);
}

static s32 Glide(s32 value, s32 target) // fast at first, then slower
{
    s32 step = abs(target - value) / 12 + 1;

    return Approach(value, target, step);
}

static void UpdateActor(struct Actor *actor, u32 phase)
{
    struct Sprite *sprite;
    s32 inverse, sine, cosine;

    if (actor->sprite == NO_SPRITE)
        return;
    sprite = &gSprites[actor->sprite];
    sprite->x = Glide(sprite->x, actor->toX);
    sprite->y = Glide(sprite->y, actor->toY);
    sprite->y2 = Sin((sDream->frame * 2 + phase) & 0xFF, actor->hover);
    actor->scale = Approach(actor->scale, actor->toScale, 5);
    if (actor->spin)
        actor->angle += actor->spin;
    else if (actor->angle)
        actor->angle = actor->angle < 128 ? max(actor->angle - 6, 0) : actor->angle > 249 ? 0 : actor->angle + 6;
    inverse = 0x10000 / max(actor->scale, 16);
    sine = gSineTable[actor->angle] * inverse / 256;
    cosine = gSineTable[actor->angle + 64] * inverse / 256;
    SetOamMatrix(actor->matrix, cosine, sine, -sine, cosine);
}

static void SetPlace(struct Actor *actor, s32 x, s32 y, s32 scale)
{
    actor->toX = x;
    actor->toY = y;
    actor->toScale = scale;
}

static void Lightning(s32 x)
{
    struct Sprite *sprite = CreateFx(FX_BOLT, x, 36);

    if (sprite != NULL)
        sprite->data[0] = x / 8 % 2;
    PlaySE(SE_THUNDER);
    sDream->flash = 28;
    sDream->shake = 14;
}

static bool32 DoAct(u32 act) // returns TRUE when it is over
{
    static const s16 sEyes[][2] = {{40, 28}, {200, 22}, {74, 72}, {176, 64}, {120, 16}, {24, 88}, {218, 92}};
    static const s16 sHands[][2] = {{84, 96}, {158, 98}, {56, 108}, {186, 106}, {122, 116}};
    struct Actor *player = &sDream->player, *eternatus = &sDream->eternatus, *calyrex = &sDream->calyrex;
    struct Sprite *sprite;
    u32 i, t = sDream->timer++;

    switch (act)
    {
    case ACT_FALL: // tumbling down from the top of the screen
        if (t == 0)
        {
            ShowActor(player, CreateTrainerPicSprite(PlayerGenderToFrontTrainerPicId(gSaveBlock2Ptr->playerGender), TRUE, CENTER_X, -40, PLAYER_PAL, TAG_NONE), 280, 10);
            player->spin = 3;
            SetPlace(player, CENTER_X, CENTER_Y, 200);
            sDream->falling = TRUE;
            sDream->speed = 14;
            PlaySE(SE_FALL);
        }
        return t >= 110;
    case ACT_LAND: // everything goes black
        if (t == 0)
        {
            sDream->falling = FALSE;
            sDream->toDark = 27;
            sDream->speed = 2;
            player->spin = 0;
            player->hover = 2;
            SetPlace(player, CENTER_X, 84, 136);
        }
        return t >= 90;
    case ACT_EYES:
        if (t == 0)
        {
            for (i = 0; i < ARRAY_COUNT(sEyes); i++)
            {
                sprite = CreateFx(FX_EYES, sEyes[i][0], sEyes[i][1]);
                if (sprite != NULL)
                    sprite->data[0] = i * 16;
            }
        }
        if (t == 80)
            PlaySE(SE_M_NIGHTMARE);
        return t >= 125;
    case ACT_LIGHTNING: // for a moment, its shape can be seen
        if (t == 0)
        {
            sDream->eyesGo = TRUE;
            ShowActor(eternatus, CreateMonPicSprite(SPECIES_ETERNATUS, FALSE, 0, TRUE, CENTER_X, 40, ETERNATUS_PAL, TAG_NONE), 330, 20);
            BlendActor(ETERNATUS_PAL, 16, RGB(1, 0, 2));
        }
        if (t == 20 || t == 62 || t == 78)
            Lightning(t == 20 ? 52 : t == 62 ? 196 : 32);
        if (eternatus->sprite != NO_SPRITE)
            gSprites[eternatus->sprite].invisible = sDream->flash == 0;
        return t >= 130;
    case ACT_APPEAR: // the black shape gets its colours
        if (eternatus->sprite == NO_SPRITE)
            return TRUE;
        if (t == 0)
        {
            sDream->toDark = 6;
            sDream->speed = 5;
            gSprites[eternatus->sprite].invisible = FALSE;
            eternatus->scale = 100;
            SetPlace(eternatus, CENTER_X, 38, 256);
        }
        BlendActor(ETERNATUS_PAL, t < 50 ? 16 : t < 82 ? 16 - (t - 50) / 2 : 0, RGB(1, 0, 2));
        if (t == 50)
        {
            PlayCry_Normal(SPECIES_ETERNATUS, 0);
            sDream->shake = 40;
        }
        return t >= 110;
    case ACT_ORBS: // dark energy circles around it and strikes the player
        if (eternatus->sprite == NO_SPRITE)
            return TRUE;
        if (t < 64 && t % 8 == 0)
        {
            sprite = CreateFx(FX_ORB, CENTER_X, 38);
            if (sprite != NULL)
            {
                sprite->data[0] = t / 8 * 32 - t * 4;
                sprite->data[4] = CENTER_X;
                sprite->data[5] = 84;
            }
            if (t % 16 == 0)
                PlaySE(SE_M_PSYBEAM);
        }
        if (t == 0)
            sDream->toRed = 12;
        if (t == 110)
            sDream->orbsFly = TRUE;
        return t >= 130 && CountFx(FX_ORB) == 0;
    case ACT_HANDS:
        if (t == 0)
        {
            PlaySE(SE_THUNDERSTORM_STOP);
            for (i = 0; i < ARRAY_COUNT(sHands); i++)
            {
                sprite = CreateFx(FX_HAND, sHands[i][0], DISPLAY_HEIGHT + 32);
                if (sprite == NULL)
                    continue;
                sprite->data[0] = sHands[i][1];
                sprite->data[1] = i * 10;
                sprite->oam.matrixNum = sHands[i][0] < CENTER_X ? 0 : ST_OAM_HFLIP;
            }
        }
        if (t % 24 == 0)
            PlaySE(SE_M_FAINT_ATTACK);
        if (player->sprite != NO_SPRITE)
            gSprites[player->sprite].x2 = t % 4 < 2 ? 1 : -1;
        return t >= 110;
    case ACT_DEVOUR: // it shows its true size
        if (t == 0)
        {
            PlaySE(SE_M_HYPER_BEAM);
            sDream->toRed = 30;
            sDream->toDark = 0;
            sDream->speed = 12;
        }
        if (t < 40)
            BlendActor(ETERNATUS_PAL, t * 2 / 5, RGB(31, 6, 12));
        if (t == 40)
        {
            HideActor(eternatus);
            ShowActor(eternatus, CreateMonPicSprite(SPECIES_ETERNATUS_ETERNAMAX, FALSE, 0, TRUE, CENTER_X, 38, ETERNATUS_PAL, TAG_NONE), 200, 20);
            eternatus->hover = 6;
            SetPlace(eternatus, CENTER_X, 46, 470);
            sDream->flash = 32;
            sDream->shake = 90;
            PlaySE(SE_M_EXPLOSION);
            PlayCry_Normal(SPECIES_ETERNATUS_ETERNAMAX, 0);
        }
        if (t == 60)
            SetPlace(player, CENTER_X, 88, 96);
        return t >= 140;
    case ACT_PETAL: // a single one, where it touches the player, the light begins
        if (t == 0)
        {
            FadeOutBGM(3);
            sDream->toRed = 6;
            sDream->toDark = 20;
            sDream->speed = 2;
            sprite = CreateFx(FX_PETAL, 116, -8);
            if (sprite != NULL)
                sprite->data[1] = 14;
        }
        if (t == 30)
            PlaySE(SE_GLASS_FLUTE);
        if (t == 100)
        {
            sDream->handsGo = TRUE;
            sDream->toLight = 9;
            sDream->toDark = 4;
            sDream->flash = 16;
            Burst(CENTER_X, 86, 12, 40);
            PlaySE(SE_SHINY);
            SetPlace(player, CENTER_X, 84, 136);
            SetPlace(eternatus, CENTER_X, 38, 330);
        }
        return t >= 150;
    case ACT_RESCUE: // CALYREX comes galloping, ETERNATUS gives way
        if (t == 0)
        {
            PlayBGM(MUS_TM_CORALIA_HOME);
            ShowBg(1);
            sDream->toRed = 0;
            sDream->toLight = 17;
            sDream->toDark = 0;
            sDream->speed = 5;
            sDream->petals = TRUE;
            ShowActor(calyrex, CreateMonPicSprite(SPECIES_CALYREX_ICE, FALSE, 0, TRUE, 290, 52, CALYREX_PAL, TAG_NONE), 256, 8);
            SetPlace(calyrex, 164, 52, 256);
            SetPlace(eternatus, 56, 40, 256);
            SetPlace(player, 206, 86, 136);
        }
        if (calyrex->sprite == NO_SPRITE)
            return TRUE;
        if (t < 60)
        {
            gSprites[calyrex->sprite].y2 = -abs(Sin((t * 8) & 0xFF, 14));
            if (t % 5 == 0)
                Spark(gSprites[calyrex->sprite].x + 20, 80, 16, -6 - t % 10, 24);
            if (t % 16 == 0)
                PlaySE(SE_LEDGE);
        }
        if (t == 64)
            PlayCry_Normal(SPECIES_CALYREX_ICE, 0);
        return t >= 110;
    case ACT_DUEL: // three volleys against the shield
        if (eternatus->sprite == NO_SPRITE || calyrex->sprite == NO_SPRITE)
            return TRUE;
        if (t == 0)
        {
            sprite = CreateFx(FX_RING, 164, 52);
            if (sprite != NULL)
                sprite->data[0] = 210;
            PlaySE(SE_M_BARRIER);
        }
        if (t >= 30 && t < 150 && t % 40 < 18 && t % 6 == 0)
        {
            sprite = CreateFx(FX_ORB, gSprites[eternatus->sprite].x + 16, gSprites[eternatus->sprite].y);
            if (sprite != NULL)
            {
                sprite->data[2] = sprite->x;
                sprite->data[3] = sprite->y;
                sprite->data[4] = 138;
                sprite->data[5] = 38 + t % 40 * 2;
            }
        }
        if (t < 160)
            gSprites[eternatus->sprite].x2 = t % 40 < 18 ? 6 : 0;
        return t >= 215 && CountFx(FX_ORB) == 0;
    case ACT_BANISH: // a stream of light, ETERNATUS melts away in it
        if (eternatus->sprite == NO_SPRITE || calyrex->sprite == NO_SPRITE)
            return TRUE;
        if (t == 0)
        {
            PlaySE(SE_M_MORNING_SUN);
            sDream->toLight = 26;
            sDream->speed = 10;
        }
        if (t < 130 && t % 3 == 0)
            Spark(142, 50 + Sin((t * 11) & 0xFF, 10), -58, Sin((t * 7) & 0xFF, 6), 24);
        if (t == 40)
            PlaySE(SE_M_HYPER_BEAM2);
        if (t > 20 && t < 130)
        {
            BlendActor(ETERNATUS_PAL, min(16, (t - 20) / 5), RGB_WHITE);
            gSprites[eternatus->sprite].x2 = t % 4 < 2 ? 3 : -3;
            sDream->shake = 2;
        }
        if (t == 90)
        {
            eternatus->spin = 4;
            eternatus->toScale = 24;
        }
        if (t < 144)
            return FALSE;
        Burst(gSprites[eternatus->sprite].x, gSprites[eternatus->sprite].y, 16, 52);
        HideActor(eternatus);
        sDream->flash = 32;
        PlaySE(SE_M_EXPLOSION);
        return TRUE;
    case ACT_BLOOM: // flowers everywhere
        if (t == 0)
        {
            sDream->toLight = LIGHT_MAX;
            sDream->speed = 3;
            player->hover = 3;
            SetPlace(player, 76, 62, 256);
            SetPlace(calyrex, 162, 58, 256);
            PlaySE(SE_M_PETAL_DANCE);
            for (i = 0; i < 14; i++)
            {
                sprite = CreateFx(FX_FLOWER, 10 + i * 17, 103 + i * 5 % 7);
                if (sprite != NULL)
                    sprite->data[0] = 10 + i * 6;
            }
        }
        return t >= 130;
    case ACT_RISE: // the player floats up, out of the dream
        if (t == 0)
        {
            player->toY = 46;
            PlaySE(SE_M_TELEPORT);
        }
        if (t % 6 == 0)
            Spark(player->toX - 20 + Random() % 40, 96, 0, -40, 32);
        return t >= 50;
    }
    return TRUE;
}

static void UpdateScene(void)
{
    struct Sprite *sprite;

    if (sDream->frame % 2 == 0)
    {
        sDream->light = Approach(sDream->light, sDream->toLight, 1);
        sDream->dark = Approach(sDream->dark, sDream->toDark, 1);
        sDream->red = Approach(sDream->red, sDream->toRed, 1);
        TurnWhirl();
    }
    if (sDream->flash)
        sDream->flash--;
    sDream->turn = (sDream->turn + sDream->speed) % (SHADES * 16);
    if (sDream->shake)
        sDream->shake--;
    gSpriteCoordOffsetX = sDream->shake ? (sDream->shake % 4 < 2 ? 2 : -2) : 0;
    ChangeBgX(3, (128 - CENTER_X + gSpriteCoordOffsetX + (sDream->falling ? Sin((sDream->frame * 3) & 0xFF, 8) : 0)) << 8, BG_COORD_SET);
    if (sDream->falling && sDream->frame % 4 == 0)
        Spark(Random() % DISPLAY_WIDTH, DISPLAY_HEIGHT, 0, -110, 26);
    if (sDream->petals && sDream->frame % 14 == 0)
    {
        sprite = CreateFx(FX_PETAL, 20 + Random() % 250, -8);
        if (sprite != NULL)
        {
            sprite->data[0] = -4 - Random() % 6;
            sprite->data[1] = 10 + Random() % 8;
            sprite->data[4] = Random() % 256;
        }
    }
    UpdateActor(&sDream->player, 0);
    UpdateActor(&sDream->eternatus, 64);
    UpdateActor(&sDream->calyrex, 128);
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
    HideActor(&sDream->player);
    HideActor(&sDream->eternatus);
    HideActor(&sDream->calyrex);
    gSpriteCoordOffsetX = 0;
    ResetSpriteData();
    FreeAllSpritePalettes();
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
    if (sLines[sDream->line].name != NAME_NONE)
    {
        static const u8 sColorMap[16] = {[2] = 1, [5] = 8, [10] = 4, [13] = 5, [14] = 6, [15] = 7};
        static const u8 *const sNames[][2] =
        {
            [NAME_UNKNOWN] = {COMPOUND_STRING("???"), COMPOUND_STRING("???")},
            [NAME_ETERNATUS] = {COMPOUND_STRING("ETERNATUS"), COMPOUND_STRING("ENDYNALOS")},
            [NAME_CALYREX] = {COMPOUND_STRING("CALYREX"), COMPOUND_STRING("CORONOSPA")},
        };
        PutWindowTilemap(1);
        Tourmaline_DrawNameWindow(1, sNames[sLines[sDream->line].name][Tourmaline_IsGerman()], sColorMap, sTextColor);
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
    UpdateScene();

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
        ClearWindowTilemap(1); // the name
        CopyWindowToVram(1, COPYWIN_MAP);
        sDream->timer = 0;
        if (++sDream->line < ARRAY_COUNT(sLines))
        {
            sDream->state = STATE_ACT;
            break;
        }
        sDream->player.toY = -60; // up and away
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 4, 0, 16, RGB_WHITE);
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
    sDream->player.sprite = sDream->eternatus.sprite = sDream->calyrex.sprite = NO_SPRITE;
    sDream->speed = 4;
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
    LoadFx();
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
