#include "global.h"
#include "tourmaline_lang.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "intro.h"
#include "m4a.h"
#include "main.h"
#include "palette.h"
#include "pokemon.h"
#include "random.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "international_string_util.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "title_screen.h"
#include "trig.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

/*
    Tourmaline intro: the legend of the Darkest Day.

    Everything is timed to the intro theme (MUS_INTRO, 120 BPM: one bar = 120 frames, one beat = 30 frames);
    the bar numbers below are the same as in dev_scripts/tourmaline/make_music.py.
      bars 1-4    night sky, a star falls
      bars 5-8    it becomes the TOURMALINE (crystal theme)
      bars 9-12   the golden age: the sky glows, motes of light rise from the land
      bars 13-22  a shadow wakes: the sky turns red, Eternatus rises, the Darkest Day
      bars 23-24  Eternatus' wrath rains down on the land
      bars 25-26  Zacian and Zamazenta arrive
      bars 27-35  the battle
      bars 36-40  the heroes falter, the crystal answers, they take their Crowned forms
      bars 41-42  the final strike
      bars 43-46  epilogue: Eternatus sleeps, the crystal breaks
      bars 47-50  the heroes leave at dawn
      bars 51-56  ages pass, the shadow stirs
    Any button skips to the title screen (handled by MainCB2_Intro in intro.c).
*/

#define BAR(b)          (((b) - 1) * 120)
#define BEAT(b, beat)   (BAR(b) + (beat) * 30)

// scene timeline
#define T_STAR_FALLS    BAR(3)
#define T_GEM_APPEARS   BAR(5)
#define T_GOLDEN        BAR(9)
#define T_GOLDEN_END    BAR(13)
#define T_GEM_FADES     BAR(13)
#define T_SKY_RED       BAR(14)
#define T_SKY_RED_END   BAR(16)
#define T_RISE_START    BAR(15)
#define T_RISE_END      BAR(18)
#define T_ROAR          BEAT(18, 2)
#define T_HITS          BAR(19)
#define T_WRATH         BAR(23)
#define T_WRATH_END     BAR(25)
#define T_ZACIAN        BAR(25)
#define T_ZAMAZENTA     BAR(26)
#define T_BEAM_1        BEAT(27, 1)
#define T_SHIELD        BEAT(27, 2)
#define T_SHIELD_END    BEAT(28, 3)
#define T_BEAM_2        BEAT(31, 1)
#define T_COUNTER       BAR(35)
#define T_CRYSTAL       BAR(37)
#define T_SHATTER       BEAT(39, 2)
#define T_CROWNED_CRY   BAR(40)
#define T_FINAL_STRIKE  BEAT(41, 1)
#define T_DAWN          BAR(43)
#define T_LEAVE         BAR(47)
#define T_LEAVE_WALK    BAR(49)
#define T_LEAVE_END     BAR(51)
#define T_NIGHT         BAR(51)
#define T_NIGHT_END     BAR(52)
#define T_EYES          BAR(53)
#define T_FADE          BEAT(55, 2)

// BG1 (Eternatus) uses a 256x512 map: the picture is at the top, the rest is empty.
#define RISE_Y_START    342
#define RISE_Y_END      518
#define CORE_X          88  // Eternatus' core on screen once it has risen
#define CORE_Y          96

#define BG_PAL_SKY       0
#define BG_PAL_CLOUDS    1
#define BG_PAL_ETERNATUS 14
#define BG_PAL_TEXT      15

#define TAG_GEM          0x7A00
#define TAG_SPARKLE      0x7A01
#define TAG_INTRO_SPRITES 0x7A02
#define TAG_ORB          0x7A03
#define TAG_SHIELD       0x7A04
#define TAG_IMPACT       0x7A05
#define TAG_GEM_HALVES   0x7A06
#define TAG_HERO         0x7A10 // + enum Hero

enum Hero
{
    HERO_ZACIAN,
    HERO_ZAMAZENTA,
    HERO_ZACIAN_CROWNED,
    HERO_ZAMAZENTA_CROWNED,
    HERO_COUNT,
};

static const u16 sHeroSpecies[HERO_COUNT] =
{
    [HERO_ZACIAN] = SPECIES_ZACIAN,
    [HERO_ZAMAZENTA] = SPECIES_ZAMAZENTA,
    [HERO_ZACIAN_CROWNED] = SPECIES_ZACIAN_CROWNED,
    [HERO_ZAMAZENTA_CROWNED] = SPECIES_ZAMAZENTA_CROWNED,
};

static const u32 sSky_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/sky.png", ".4bpp.smol");
static const u32 sSky_Tilemap[] = INCGFX_U32("graphics/tourmaline_intro/sky.bin", ".smolTM");
static const u16 sSkyNight_Pal[] = INCBIN_U16("graphics/tourmaline_intro/sky_night.gbapal");
static const u16 sSkyRed_Pal[] = INCBIN_U16("graphics/tourmaline_intro/sky_red.gbapal");
static const u16 sSkyDawn_Pal[] = INCBIN_U16("graphics/tourmaline_intro/sky_dawn.gbapal");
static const u32 sClouds_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/clouds.png", ".4bpp.smol");
static const u32 sClouds_Tilemap[] = INCGFX_U32("graphics/tourmaline_intro/clouds.bin", ".smolTM");
static const u16 sClouds_Pal[] = INCBIN_U16("graphics/tourmaline_intro/clouds.gbapal");
static const u32 sEternatus_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/eternatus.png", ".4bpp.smol");
static const u32 sEternatus_Tilemap[] = INCGFX_U32("graphics/tourmaline_intro/eternatus.bin", ".smolTM");
static const u16 sEternatus_Pal[] = INCBIN_U16("graphics/tourmaline_intro/eternatus.gbapal");
static const u32 sGem_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/gem.png", ".4bpp");
static const u32 sSparkle_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/sparkle.png", ".4bpp");
static const u32 sOrb_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/orb.png", ".4bpp");
static const u32 sShield_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/shield.png", ".4bpp");
static const u32 sImpact_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/impact.png", ".4bpp");
static const u32 sGemHalves_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/gem_halves.png", ".4bpp");
static const u16 sSprites_Pal[] = INCBIN_U16("graphics/tourmaline_intro/sprites.gbapal");

static const struct SpriteSheet sSpriteSheets[] =
{
    {sGem_Gfx, 32 * 32 / 2, TAG_GEM},
    {sSparkle_Gfx, 8 * 32 / 2, TAG_SPARKLE},
    {sOrb_Gfx, 16 * 32 / 2, TAG_ORB},
    {sShield_Gfx, 64 * 64 / 2, TAG_SHIELD},
    {sImpact_Gfx, 32 * 64 / 2, TAG_IMPACT},
    {sGemHalves_Gfx, 32 * 64 / 2, TAG_GEM_HALVES},
    {},
};

static const struct SpritePalette sSpritePalette = {sSprites_Pal, TAG_INTRO_SPRITES};

// ---------------------------------------------------------------- story text

enum { WIN_TOP, WIN_BOTTOM, WIN_COUNT };

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 3, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
    {.bg = 1, .charBaseIndex = 2, .mapBaseIndex = 4, .screenSize = 2, .paletteMode = 0, .priority = 1, .baseTile = 0},
    {.bg = 2, .charBaseIndex = 1, .mapBaseIndex = 29, .screenSize = 0, .paletteMode = 0, .priority = 2, .baseTile = 0},
    {.bg = 3, .charBaseIndex = 0, .mapBaseIndex = 30, .screenSize = 0, .paletteMode = 0, .priority = 3, .baseTile = 0},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TOP]    = {.bg = 0, .tilemapLeft = 1, .tilemapTop = 1, .width = 28, .height = 4, .paletteNum = BG_PAL_TEXT, .baseBlock = 1},
    [WIN_BOTTOM] = {.bg = 0, .tilemapLeft = 1, .tilemapTop = 15, .width = 28, .height = 4, .paletteNum = BG_PAL_TEXT, .baseBlock = 1 + 28 * 4},
    DUMMY_WIN_TEMPLATE,
};

struct StoryText
{
    u16 start;
    u16 end;
    u8 window;
    const u8 *line1;
    const u8 *line2;
    const u8 *line1De; // German
    const u8 *line2De;
};

static const struct StoryText sStory[] =
{
    {BEAT(2, 1), BEAT(4, 3), WIN_BOTTOM, COMPOUND_STRING("Long ago, on a silent night,"), COMPOUND_STRING("a star fell from the heavens."),
     COMPOUND_STRING("Vor langer Zeit, in stiller Nacht,"), COMPOUND_STRING("fiel ein Stern vom Himmel.")},
    {BEAT(5, 1), BEAT(7, 0), WIN_BOTTOM, COMPOUND_STRING("It came to rest as a crystal"), COMPOUND_STRING("that shone in two colors…"),
     COMPOUND_STRING("Er wurde zu einem Kristall,"), COMPOUND_STRING("der in zwei Farben strahlte…")},
    {BEAT(7, 1), BEAT(9, 0), WIN_BOTTOM, COMPOUND_STRING("…the TOURMALINE,"), COMPOUND_STRING("the beating heart of our land."),
     COMPOUND_STRING("…dem TURMALIN,"), COMPOUND_STRING("dem schlagenden Herzen des Landes.")},
    {BEAT(9, 1), BEAT(11, 0), WIN_TOP, COMPOUND_STRING("Its light gave life to the land."), COMPOUND_STRING("Forests grew and rivers sang."),
     COMPOUND_STRING("Sein Licht schenkte dem Land Leben."), COMPOUND_STRING("Wälder wuchsen, Flüsse sangen.")},
    {BEAT(11, 1), BEAT(13, 0), WIN_TOP, COMPOUND_STRING("People and POKéMON lived"), COMPOUND_STRING("side by side in peace."),
     COMPOUND_STRING("Menschen und POKéMON lebten"), COMPOUND_STRING("Seite an Seite in Frieden.")},
    {BEAT(13, 1), BEAT(15, 0), WIN_BOTTOM, COMPOUND_STRING("But deep beneath the earth,"), COMPOUND_STRING("a shadow had awoken."),
     COMPOUND_STRING("Doch tief unter der Erde"), COMPOUND_STRING("war ein Schatten erwacht.")},
    {BEAT(16, 2), BEAT(18, 1), WIN_TOP, COMPOUND_STRING("ETERNATUS, born of darkness,"), COMPOUND_STRING("hungered for the crystal's light."),
     COMPOUND_STRING("ENDYNALOS, Kind der Finsternis,"), COMPOUND_STRING("gierte nach dem Licht des Kristalls.")},
    {BEAT(20, 0), BEAT(21, 3), WIN_TOP, COMPOUND_STRING("The sky burned red."), COMPOUND_STRING("The Darkest Day had begun."),
     COMPOUND_STRING("Der Himmel brannte rot."), COMPOUND_STRING("Der Dunkelste Tag begann.")},
    {BEAT(22, 1), BEAT(24, 0), WIN_TOP, COMPOUND_STRING("Its wrath fell upon the land,"), COMPOUND_STRING("and all hope seemed lost…"),
     COMPOUND_STRING("Sein Zorn traf das ganze Land,"), COMPOUND_STRING("und alle Hoffnung schien verloren…")},
    {BEAT(24, 1), BEAT(25, 0), WIN_TOP, COMPOUND_STRING("Then two heroes rose"), COMPOUND_STRING("against the darkness!"),
     COMPOUND_STRING("Da erhoben sich zwei Helden"), COMPOUND_STRING("gegen die Finsternis!")},
    {BEAT(25, 1), BEAT(26, 0), WIN_TOP, COMPOUND_STRING("ZACIAN,"), COMPOUND_STRING("the hero of the sword…"),
     COMPOUND_STRING("ZACIAN,"), COMPOUND_STRING("der Held des Schwertes…")},
    {BEAT(26, 1), BEAT(27, 0), WIN_TOP, COMPOUND_STRING("…and ZAMAZENTA,"), COMPOUND_STRING("the hero of the shield!"),
     COMPOUND_STRING("…und ZAMAZENTA,"), COMPOUND_STRING("der Held des Schildes!")},
    {BEAT(30, 2), BEAT(32, 1), WIN_TOP, COMPOUND_STRING("Sword and shield struck as one,"), COMPOUND_STRING("but the darkness would not yield."),
     COMPOUND_STRING("Schwert und Schild schlugen zu,"), COMPOUND_STRING("doch die Finsternis wich nicht.")},
    {BEAT(36, 0), BEAT(37, 1), WIN_TOP, COMPOUND_STRING("ETERNATUS struck back."), COMPOUND_STRING("The heroes began to falter…"),
     COMPOUND_STRING("ENDYNALOS schlug zurück."), COMPOUND_STRING("Die Helden begannen zu wanken…")},
    {BEAT(37, 2), BEAT(39, 1), WIN_TOP, COMPOUND_STRING("…until the TOURMALINE"), COMPOUND_STRING("answered their courage!"),
     COMPOUND_STRING("…bis der TURMALIN"), COMPOUND_STRING("ihrem Mut antwortete!")},
    {BEAT(43, 2), BEAT(45, 1), WIN_TOP, COMPOUND_STRING("ETERNATUS fell into"), COMPOUND_STRING("a deep, deep sleep."),
     COMPOUND_STRING("ENDYNALOS fiel in einen"), COMPOUND_STRING("tiefen, tiefen Schlaf.")},
    {BEAT(45, 2), BEAT(47, 0), WIN_TOP, COMPOUND_STRING("But the TOURMALINE broke in two,"), COMPOUND_STRING("and its halves were lost."),
     COMPOUND_STRING("Doch der TURMALIN zerbrach,"), COMPOUND_STRING("seine Hälften gingen verloren.")},
    {BEAT(47, 1), BEAT(49, 0), WIN_TOP, COMPOUND_STRING("The heroes left without a word"), COMPOUND_STRING("to watch over the land from afar."),
     COMPOUND_STRING("Die Helden zogen still davon,"), COMPOUND_STRING("um von fern über das Land zu wachen.")},
    {BEAT(49, 1), BEAT(51, 0), WIN_TOP, COMPOUND_STRING("Where the halves had fallen,"), COMPOUND_STRING("people built a new home."),
     COMPOUND_STRING("Wo die Hälften gefallen waren,"), COMPOUND_STRING("bauten Menschen eine neue Heimat.")},
    {BEAT(51, 1), BEAT(53, 0), WIN_TOP, COMPOUND_STRING("Ages have passed since then."), COMPOUND_STRING("Now the shadow stirs again…"),
     COMPOUND_STRING("Seither sind Zeitalter vergangen."), COMPOUND_STRING("Nun regt sich der Schatten erneut…")},
    {BEAT(53, 2), BEAT(55, 2), WIN_BOTTOM, COMPOUND_STRING("…and a new legend is waiting"), COMPOUND_STRING("for its hero: you."),
     COMPOUND_STRING("…und eine neue Legende"), COMPOUND_STRING("wartet auf ihren Helden: dich.")},
};

#define TEXT_FADE_FRAMES 16

// ---------------------------------------------------------------- hero movement: keyframes

struct Key
{
    u16 t;
    s16 x;
    s16 y;
};

#define KEY_END {0xFFFF, 0, 0}

#define ZACIAN_X     52
#define ZAMAZENTA_X  188
#define HERO_Y       116

static const struct Key sZacianKeys[] =
{
    {0, -48, HERO_Y},
    {T_ZACIAN, -48, HERO_Y},
    {T_ZACIAN + 24, ZACIAN_X, HERO_Y},
    // two slashes in bar 23
    {BAR(29) - 12, ZACIAN_X, HERO_Y},
    {BAR(29), CORE_X + 8, CORE_Y - 10},
    {BAR(29) + 26, ZACIAN_X, HERO_Y},
    {BEAT(29, 2) - 12, ZACIAN_X, HERO_Y},
    {BEAT(29, 2), CORE_X + 20, CORE_Y - 20},
    {BEAT(29, 2) + 26, ZACIAN_X, HERO_Y},
    // dodges the second beam
    {BEAT(31, 2), ZACIAN_X, HERO_Y},
    {BEAT(31, 2) + 14, ZACIAN_X - 6, HERO_Y - 44},
    {BEAT(31, 2) + 30, ZACIAN_X, HERO_Y},
    // joins Zamazenta's attack
    {BAR(34) - 12, ZACIAN_X, HERO_Y},
    {BAR(34), CORE_X + 6, CORE_Y - 6},
    {BAR(34) + 26, ZACIAN_X, HERO_Y},
    // thrown back by the counter
    {T_COUNTER + 6, ZACIAN_X, HERO_Y},
    {T_COUNTER + 22, 22, HERO_Y + 8},
    {T_SHATTER, 22, HERO_Y + 8},
    {BAR(40), ZACIAN_X, HERO_Y},
    // the final strike
    {T_FINAL_STRIKE - 14, ZACIAN_X, HERO_Y},
    {T_FINAL_STRIKE, CORE_X - 4, CORE_Y},
    KEY_END,
};

static const struct Key sZamazentaKeys[] =
{
    {0, 290, HERO_Y},
    {T_ZAMAZENTA, 290, HERO_Y},
    {T_ZAMAZENTA + 24, ZAMAZENTA_X, HERO_Y},
    // charges in bar 27
    {BAR(33) - 14, ZAMAZENTA_X, HERO_Y},
    {BAR(33), CORE_X + 30, CORE_Y},
    {BAR(33) + 30, ZAMAZENTA_X, HERO_Y},
    {T_COUNTER + 6, ZAMAZENTA_X, HERO_Y},
    {T_COUNTER + 22, 220, HERO_Y + 8},
    {T_SHATTER, 220, HERO_Y + 8},
    {BAR(40), ZAMAZENTA_X, HERO_Y},
    {T_FINAL_STRIKE - 14, ZAMAZENTA_X, HERO_Y},
    {T_FINAL_STRIKE, CORE_X + 12, CORE_Y + 4},
    KEY_END,
};

// at dawn the heroes look out over the land, then turn and walk away
static const struct Key sZacianLeaveKeys[] =
{
    {T_LEAVE, ZACIAN_X + 24, HERO_Y},
    {T_LEAVE_WALK, ZACIAN_X + 24, HERO_Y},
    {T_LEAVE_END, -64, HERO_Y + 6},
    KEY_END,
};

static const struct Key sZamazentaLeaveKeys[] =
{
    {T_LEAVE, ZAMAZENTA_X - 24, HERO_Y},
    {T_LEAVE_WALK, ZAMAZENTA_X - 24, HERO_Y},
    {T_LEAVE_END, 304, HERO_Y + 6},
    KEY_END,
};

// the two halves of the broken crystal drift apart in the epilogue
static const struct Key sPinkHalfKeys[] =
{
    {T_DAWN, 116, 70},
    {BAR(44), 100, 76},
    {T_LEAVE, -24, 150},
    KEY_END,
};

static const struct Key sGreenHalfKeys[] =
{
    {T_DAWN, 124, 70},
    {BAR(44), 140, 76},
    {T_LEAVE, 264, 150},
    KEY_END,
};

static s32 Ease(s32 p) // 0..256, smoothstep
{
    return p * p * (768 - 2 * p) / 65536;
}

static void GetKeyPos(const struct Key *keys, u32 t, s16 *x, s16 *y)
{
    u32 i;

    for (i = 0; keys[i + 1].t != 0xFFFF && keys[i + 1].t <= t; i++)
        ;
    if (keys[i + 1].t == 0xFFFF || t <= keys[i].t)
    {
        *x = keys[i].x;
        *y = keys[i].y;
    }
    else
    {
        s32 p = Ease((t - keys[i].t) * 256 / (keys[i + 1].t - keys[i].t));
        *x = keys[i].x + (keys[i + 1].x - keys[i].x) * p / 256;
        *y = keys[i].y + (keys[i + 1].y - keys[i].y) * p / 256;
    }
}

// ---------------------------------------------------------------- sprites

static const struct OamData sOam_32x32 = {.shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 0};
static const struct OamData sOam_32x32_Affine = {.affineMode = ST_OAM_AFFINE_DOUBLE, .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 0};
static const struct OamData sOam_8x8 = {.shape = SPRITE_SHAPE(8x8), .size = SPRITE_SIZE(8x8), .priority = 0};
static const struct OamData sOam_16x16 = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 0};
static const struct OamData sOam_64x64 = {.shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 1};
static const struct OamData sOam_Shield = {.objMode = ST_OAM_OBJ_BLEND, .shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 0};

static const union AnimCmd sAnim_Sparkle[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_Sparkle[] = {sAnim_Sparkle};

static const union AnimCmd sAnim_Orb[] = {ANIMCMD_FRAME(0, 3), ANIMCMD_FRAME(4, 3), ANIMCMD_JUMP(0)};
static const union AnimCmd *const sAnims_Orb[] = {sAnim_Orb};

static const union AnimCmd sAnim_Impact[] = {ANIMCMD_FRAME(0, 5), ANIMCMD_FRAME(16, 6), ANIMCMD_END};
static const union AnimCmd *const sAnims_Impact[] = {sAnim_Impact};

static const union AnimCmd sAnim_HalfPink[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sAnim_HalfGreen[] = {ANIMCMD_FRAME(16, 1), ANIMCMD_END};
static const union AnimCmd *const sAnims_Halves[] = {sAnim_HalfPink, sAnim_HalfGreen};

static void SpriteCB_FallingStar(struct Sprite *sprite);
static void SpriteCB_Sparkle(struct Sprite *sprite);
static void SpriteCB_Orb(struct Sprite *sprite);
static void SpriteCB_DestroyAtEnd(struct Sprite *sprite);

#define TEMPLATE(tag, oam_, anims_, cb) {.tileTag = tag, .paletteTag = TAG_INTRO_SPRITES, .oam = oam_, .anims = anims_, \
                                         .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = cb}

static const struct SpriteTemplate sSpriteTemplate_FallingStar = TEMPLATE(TAG_GEM, &sOam_32x32, gDummySpriteAnimTable, SpriteCB_FallingStar);
static const struct SpriteTemplate sSpriteTemplate_Crystal = TEMPLATE(TAG_GEM, &sOam_32x32_Affine, gDummySpriteAnimTable, SpriteCallbackDummy);
static const struct SpriteTemplate sSpriteTemplate_Sparkle = TEMPLATE(TAG_SPARKLE, &sOam_8x8, sAnims_Sparkle, SpriteCB_Sparkle);
static const struct SpriteTemplate sSpriteTemplate_Orb = TEMPLATE(TAG_ORB, &sOam_16x16, sAnims_Orb, SpriteCB_Orb);
static const struct SpriteTemplate sSpriteTemplate_Shield = TEMPLATE(TAG_SHIELD, &sOam_Shield, gDummySpriteAnimTable, SpriteCallbackDummy);
static const struct SpriteTemplate sSpriteTemplate_Impact = TEMPLATE(TAG_IMPACT, &sOam_32x32, sAnims_Impact, SpriteCB_DestroyAtEnd);
static const struct SpriteTemplate sSpriteTemplate_Half = TEMPLATE(TAG_GEM_HALVES, &sOam_32x32, sAnims_Halves, SpriteCallbackDummy);

static EWRAM_DATA struct
{
    u16 timer;
    u16 cloudX;
    u8 flash;
    u8 shake;
    u16 flashColor;
    u8 heroSprite[HERO_COUNT];
    u8 crystalSprite;
    u8 shieldSprite;
    u8 halfSprite[2];
    u8 textShown;  // index + 1 of the story text on screen, 0 = none
    bool8 windowsReady;
} sIntro = {0};

#define sTimer  data[0]
#define sDriftY data[1]

static void CreateSparkle(s16 x, s16 y)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_Sparkle, x, y, 1);
    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].sDriftY = (Random() % 2);
}

static void CreateRisingMote(void)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_Sparkle, Random() % DISPLAY_WIDTH, 96 + (Random() % 64), 1);
    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].sDriftY = -2;
}

static void SpriteCB_Sparkle(struct Sprite *sprite)
{
    if (++sprite->sTimer % 3 == 0)
        sprite->y += sprite->sDriftY;
    if (sprite->animEnded)
        DestroySprite(sprite);
}

static void SpriteCB_DestroyAtEnd(struct Sprite *sprite)
{
    if (sprite->animEnded)
        DestroySprite(sprite);
}

static void SpriteCB_FallingStar(struct Sprite *sprite)
{
    sprite->x -= 3;
    sprite->y += 2;
    if (++sprite->sTimer % 2 == 0)
        CreateSparkle(sprite->x + 6 + (Random() % 9), sprite->y - 6 + (Random() % 7));
    if (sprite->x < -32)
        DestroySprite(sprite);
}

#undef sDriftY

// energy balls: fly in a straight line from (x2, y2) to their target in sDuration frames, then burst
#define sStartX   data[1]
#define sStartY   data[2]
#define sTargetX  data[3]
#define sTargetY  data[4]
#define sDuration data[5]

static void CreateImpact(s16 x, s16 y)
{
    CreateSprite(&sSpriteTemplate_Impact, x, y, 0);
}

static void SpriteCB_Orb(struct Sprite *sprite)
{
    sprite->sTimer++;
    sprite->x = sprite->sStartX + (sprite->sTargetX - sprite->sStartX) * sprite->sTimer / sprite->sDuration;
    sprite->y = sprite->sStartY + (sprite->sTargetY - sprite->sStartY) * sprite->sTimer / sprite->sDuration;
    if (sprite->sTimer >= sprite->sDuration)
    {
        if (Random() % 2)
            CreateImpact(sprite->x, sprite->y);
        DestroySprite(sprite);
    }
}

static void FireOrbAt(s16 targetX, s16 targetY, u8 duration)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_Orb, CORE_X, CORE_Y, 1);
    if (spriteId != MAX_SPRITES)
    {
        struct Sprite *sprite = &gSprites[spriteId];
        sprite->sStartX = CORE_X;
        sprite->sStartY = CORE_Y;
        sprite->sTargetX = targetX;
        sprite->sTargetY = targetY;
        sprite->sDuration = duration;
    }
}

static void FireOrb(s16 targetX, s16 targetY)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_Orb, CORE_X, CORE_Y, 1);
    if (spriteId != MAX_SPRITES)
    {
        struct Sprite *sprite = &gSprites[spriteId];
        sprite->sStartX = CORE_X;
        sprite->sStartY = CORE_Y;
        sprite->sTargetX = targetX + (Random() % 9) - 4;
        sprite->sTargetY = targetY + (Random() % 9) - 4;
        sprite->sDuration = 20;
    }
}

#undef sTimer
#undef sStartX
#undef sStartY
#undef sTargetX
#undef sTargetY
#undef sDuration

static void LoadHeroes(void)
{
    u32 i;

    for (i = 0; i < HERO_COUNT; i++)
    {
        struct CompressedSpriteSheet sheet = {gSpeciesInfo[sHeroSpecies[i]].frontPic, 64 * 64 / 2, TAG_HERO + i};
        struct SpriteTemplate template = {.tileTag = TAG_HERO + i, .paletteTag = TAG_HERO + i, .oam = &sOam_64x64,
                                          .anims = gDummySpriteAnimTable, .images = NULL,
                                          .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy};
        LoadCompressedSpriteSheet(&sheet);
        LoadSpritePaletteWithTag(gSpeciesInfo[sHeroSpecies[i]].palette, TAG_HERO + i);
        sIntro.heroSprite[i] = CreateSprite(&template, -64, HERO_Y, 2);
        gSprites[sIntro.heroSprite[i]].invisible = TRUE;
        // Zacian stands on the left and looks to the right
        gSprites[sIntro.heroSprite[i]].hFlip = (i == HERO_ZACIAN || i == HERO_ZACIAN_CROWNED);
    }
}

static void UpdateHeroes(u32 t)
{
    bool32 leaving = (t >= T_LEAVE);
    bool32 crowned = (t >= T_SHATTER && !leaving);
    bool32 shown = (t >= T_ZACIAN && t < T_DAWN) || (leaving && t < T_LEAVE_END);
    s16 x, y;
    u32 i;

    for (i = 0; i < HERO_COUNT; i++)
    {
        struct Sprite *sprite = &gSprites[sIntro.heroSprite[i]];
        bool32 isCrowned = (i >= HERO_ZACIAN_CROWNED);
        bool32 isZacian = (i == HERO_ZACIAN || i == HERO_ZACIAN_CROWNED);
        if (leaving)
            GetKeyPos(isZacian ? sZacianLeaveKeys : sZamazentaLeaveKeys, t, &x, &y);
        else
            GetKeyPos(isZacian ? sZacianKeys : sZamazentaKeys, t, &x, &y);
        sprite->x = x;
        sprite->y = y;
        sprite->invisible = !shown || (isCrowned != crowned);
        // they face each other in battle and turn away from each other when they leave
        sprite->hFlip = isZacian != (leaving && t >= T_LEAVE_WALK);
        // a gentle bob while they walk
        if (leaving && t >= T_LEAVE_WALK)
            sprite->y2 = -(s16)((t / 8) % 2);
        else
            sprite->y2 = 0;
    }
}

static void UpdateCrystal(u32 t)
{
    // the crystal in the story (bars 5-9) and the one that answers the heroes (bars 31-33)
    bool32 story = (t >= T_GEM_APPEARS && t < T_GEM_FADES + 30);
    bool32 answer = (t >= T_CRYSTAL && t < T_SHATTER);
    struct Sprite *sprite = &gSprites[sIntro.crystalSprite];
    s32 scale = 0;

    if (story)
    {
        if (t < T_GEM_APPEARS + 40)
            scale = (t - T_GEM_APPEARS) * 512 / 40;
        else if (t >= T_GEM_FADES)
            scale = 512 - (t - T_GEM_FADES) * 512 / 30;
        else
            scale = 512 + Sin((t * 4) & 0xFF, 40);
        sprite->x = 120;
        sprite->y = 64;
    }
    else if (answer)
    {
        scale = (t < T_CRYSTAL + 60) ? (t - T_CRYSTAL) * 448 / 60 : 448 + Sin((t * 8) & 0xFF, 64);
        sprite->x = 120;
        sprite->y = 104;
    }
    sprite->invisible = (scale <= 8);
    if (!sprite->invisible)
    {
        // 0x100 = original size; the matrix holds the inverse
        s32 inv = 0x10000 / scale;
        SetOamMatrix(sprite->oam.matrixNum, inv, 0, 0, inv);
        if ((t % 5) == 0)
            CreateSparkle(sprite->x - 16 + (Random() % 33), sprite->y - 16 + (Random() % 33));
    }
}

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

static u16 SkyColor(u32 timer, u32 i)
{
    if (timer >= T_DAWN)
        return LerpColor(sSkyDawn_Pal[i], sSkyNight_Pal[i], Progress(timer, T_NIGHT, T_NIGHT_END));
    if (timer < T_SKY_RED)
    {
        // the golden age: the night sky warms up to dawn and darkens again when the shadow wakes
        s32 warm = min(Progress(timer, T_GOLDEN, T_GOLDEN + 90), 256 - Progress(timer, T_GOLDEN_END - 60, T_GOLDEN_END));
        return LerpColor(sSkyNight_Pal[i], sSkyDawn_Pal[i], warm);
    }
    return LerpColor(sSkyNight_Pal[i], sSkyRed_Pal[i], Progress(timer, T_SKY_RED, T_SKY_RED_END));
}

static bool32 IsCharging(u32 t)
{
    return (t >= T_WRATH && t < T_WRATH_END) || (t >= BEAT(27, 0) && t < BEAT(28, 2)) || (t >= BEAT(31, 0) && t < BEAT(32, 0)) || (t >= T_COUNTER - 30 && t < T_COUNTER + 30);
}

static void UpdatePalettes(u32 t)
{
    u32 i;

    for (i = 1; i <= 8; i++)
        SetBgColor(BG_PAL_SKY, i, SkyColor(t, i));
    // twinkling stars, gone while the sky is red
    for (i = 9; i <= 12; i++)
    {
        s32 bright = 176 + Sin((t * 3 + i * 64) & 0xFF, 80);
        SetBgColor(BG_PAL_SKY, i, ScaleColor(SkyColor(t, i), bright));
    }

    if (t < T_DAWN)
    {
        // Eternatus' markings glow, brightly while it charges an attack
        s32 intensity = IsCharging(t) ? Q_8_8(0.1) : Cos(t & 0xFF, Q_8_8(0.5)) + Q_8_8(0.5);
        SetBgColor(BG_PAL_ETERNATUS, 15, RGB(31 - Q_8_8_TO_INT(intensity * 14), 14 - Q_8_8_TO_INT(intensity * 12), 18 - Q_8_8_TO_INT(intensity * 10)));
    }
    else
    {
        // ages later: only the glowing markings show in the dark
        s32 in = Progress(t, T_EYES, T_EYES + 90);
        s32 pulse = Sin((t * 2) & 0xFF, 64) + 192;
        for (i = 1; i < 16; i++)
            SetBgColor(BG_PAL_ETERNATUS, i, RGB(1, 0, 3));
        SetBgColor(BG_PAL_ETERNATUS, 15, LerpColor(RGB(1, 0, 3), RGB(31, 6, 12), in * pulse / 256));
        SetBgColor(BG_PAL_ETERNATUS, 14, LerpColor(RGB(1, 0, 3), RGB(20, 2, 8), in * pulse / 512));
    }

    // story text fades in and out
    if (sIntro.textShown)
    {
        const struct StoryText *text = &sStory[sIntro.textShown - 1];
        s32 a = min(Progress(t, text->start, text->start + TEXT_FADE_FRAMES), 256 - Progress(t, text->end - TEXT_FADE_FRAMES, text->end));
        SetBgColor(BG_PAL_TEXT, 1, LerpColor(RGB(1, 0, 3), RGB(31, 31, 30), a));
        SetBgColor(BG_PAL_TEXT, 2, LerpColor(RGB(1, 0, 3), RGB(4, 2, 8), a));
    }
    // the text palette takes no part in the flashes: copy it straight to the screen
    if (!gPaletteFade.active)
        CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(BG_PAL_TEXT)], &gPlttBufferFaded[BG_PLTT_ID(BG_PAL_TEXT)], PLTT_SIZE_4BPP);

    if (!gPaletteFade.active)
    {
        u32 mask = (1 << BG_PAL_SKY) | (1 << BG_PAL_CLOUDS) | (1 << BG_PAL_ETERNATUS) | (0xFFFF << 16);
        BlendPalettes(mask, sIntro.flash, sIntro.flashColor);
        // the heroes weaken after Eternatus' counter
        if (t >= T_COUNTER + 10 && t < T_SHATTER)
        {
            BlendPalettes(1 << (16 + IndexOfSpritePaletteTag(TAG_HERO + HERO_ZACIAN)), 7, RGB(4, 0, 6));
            BlendPalettes(1 << (16 + IndexOfSpritePaletteTag(TAG_HERO + HERO_ZAMAZENTA)), 7, RGB(4, 0, 6));
        }
    }
}

// ---------------------------------------------------------------- text

static void ShowStoryText(u32 index)
{
    static const u8 sColors[3] = {0, 1, 2};
    const struct StoryText *text = &sStory[index];
    u32 width = sWindowTemplates[text->window].width * 8;
    const u8 *line1 = TM_TEXT(text->line1, text->line1De);
    const u8 *line2 = TM_TEXT(text->line2, text->line2De);
    u32 w;

    for (w = 0; w < WIN_COUNT; w++)
        FillWindowPixelBuffer(w, PIXEL_FILL(0));
    AddTextPrinterParameterized3(text->window, FONT_NORMAL, GetStringCenterAlignXOffset(FONT_NORMAL, line1, width), 1, sColors, TEXT_SKIP_DRAW, line1);
    AddTextPrinterParameterized3(text->window, FONT_NORMAL, GetStringCenterAlignXOffset(FONT_NORMAL, line2, width), 16, sColors, TEXT_SKIP_DRAW, line2);
    for (w = 0; w < WIN_COUNT; w++)
        CopyWindowToVram(w, COPYWIN_GFX);
    sIntro.textShown = index + 1;
}

static void UpdateStoryText(u32 t)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sStory); i++)
    {
        if (t == sStory[i].start)
            ShowStoryText(i);
    }
    if (sIntro.textShown && t == sStory[sIntro.textShown - 1].end)
    {
        u32 w;
        for (w = 0; w < WIN_COUNT; w++)
        {
            FillWindowPixelBuffer(w, PIXEL_FILL(0));
            CopyWindowToVram(w, COPYWIN_GFX);
        }
        sIntro.textShown = 0;
    }
}

// ---------------------------------------------------------------- scene

static void VBlankCB_TourmalineIntro(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void SetUpScene(void)
{
    u32 w;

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

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    sIntro.windowsReady = TRUE;
    for (w = 0; w < WIN_COUNT; w++)
    {
        FillWindowPixelBuffer(w, PIXEL_FILL(0));
        PutWindowTilemap(w);
        CopyWindowToVram(w, COPYWIN_FULL);
    }

    DecompressDataWithHeaderVram(sSky_Gfx, (void *)BG_CHAR_ADDR(0));
    DecompressDataWithHeaderVram(sSky_Tilemap, (void *)BG_SCREEN_ADDR(30));
    DecompressDataWithHeaderVram(sClouds_Gfx, (void *)BG_CHAR_ADDR(1));
    DecompressDataWithHeaderVram(sClouds_Tilemap, (void *)BG_SCREEN_ADDR(29));
    DecompressDataWithHeaderVram(sEternatus_Gfx, (void *)BG_CHAR_ADDR(2));
    DecompressDataWithHeaderVram(sEternatus_Tilemap, (void *)BG_SCREEN_ADDR(4)); // screen blocks 4-5: the text tiles fill char base 3
    LoadPalette(sSkyNight_Pal, BG_PLTT_ID(BG_PAL_SKY), PLTT_SIZE_4BPP);
    LoadPalette(sClouds_Pal, BG_PLTT_ID(BG_PAL_CLOUDS), PLTT_SIZE_4BPP);
    LoadPalette(sEternatus_Pal, BG_PLTT_ID(BG_PAL_ETERNATUS), PLTT_SIZE_4BPP);

    LoadSpriteSheets(sSpriteSheets);
    LoadSpritePalette(&sSpritePalette);
    LoadHeroes();
    sIntro.crystalSprite = CreateSprite(&sSpriteTemplate_Crystal, 120, 64, 0);
    gSprites[sIntro.crystalSprite].invisible = TRUE;
    sIntro.shieldSprite = CreateSprite(&sSpriteTemplate_Shield, ZAMAZENTA_X - 26, HERO_Y - 6, 0);
    gSprites[sIntro.shieldSprite].invisible = TRUE;
    sIntro.halfSprite[0] = MAX_SPRITES;
    sIntro.halfSprite[1] = MAX_SPRITES;

    // the bg library only writes the control registers in ShowBg, and the layers are switched on by hand here
    SetGpuReg(REG_OFFSET_BG0CNT, BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(4) | BGCNT_16COLOR | BGCNT_TXT256x512);
    SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(29) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG3CNT, BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(30) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG3HOFS, 0);
    SetGpuReg(REG_OFFSET_BG3VOFS, 0);
    SetGpuReg(REG_OFFSET_BG2HOFS, 0);
    SetGpuReg(REG_OFFSET_BG2VOFS, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, RISE_Y_START);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    // storm clouds are drawn see-through over the sky; the shield blends with the same strength
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(10, 10));

    sIntro.timer = 0;
    sIntro.cloudX = 0;
    sIntro.flash = 0;
    sIntro.shake = 0;
    sIntro.flashColor = RGB_WHITE;
    sIntro.textShown = 0;

    UpdatePalettes(0);
    BeginNormalPaletteFade(PALETTES_ALL, 2, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_TourmalineIntro);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    m4aSongNumStart(MUS_INTRO);
}

static void Flash(u8 strength, u16 color, u8 shake)
{
    sIntro.flash = strength;
    sIntro.flashColor = color;
    if (shake > sIntro.shake)
        sIntro.shake = shake;
}

static void ShowHalves(void)
{
    u32 i;

    for (i = 0; i < 2; i++)
    {
        sIntro.halfSprite[i] = CreateSprite(&sSpriteTemplate_Half, 120, 70, 0);
        if (sIntro.halfSprite[i] != MAX_SPRITES)
            StartSpriteAnim(&gSprites[sIntro.halfSprite[i]], i);
    }
}

static void UpdateHalves(u32 t)
{
    u32 i;
    s16 x, y;

    for (i = 0; i < 2; i++)
    {
        if (sIntro.halfSprite[i] == MAX_SPRITES)
            continue;
        GetKeyPos(i == 0 ? sPinkHalfKeys : sGreenHalfKeys, t, &x, &y);
        gSprites[sIntro.halfSprite[i]].x = x;
        gSprites[sIntro.halfSprite[i]].y = y;
        if (t % 6 == i * 3)
            CreateSparkle(x - 4 + (Random() % 9), y - 4 + (Random() % 9));
    }
}

static void UpdateScene(void)
{
    u32 t = sIntro.timer;
    s32 shakeX = 0, shakeY = 0;
    u32 dispcnt = GetGpuReg(REG_OFFSET_DISPCNT);

    // --- prologue: the falling star and the crystal
    if (t == T_STAR_FALLS)
        CreateSprite(&sSpriteTemplate_FallingStar, DISPLAY_WIDTH + 24, -16, 0);
    if (t == T_GEM_APPEARS)
    {
        u32 i;
        for (i = 0; i < 12; i++)
            CreateSparkle(120 - 24 + (Random() % 49), 64 - 24 + (Random() % 49));
    }
    UpdateCrystal(t);

    // --- the golden age: motes of light rise from the land
    if (t >= T_GOLDEN && t < T_GOLDEN_END - 30 && (t % 3) == 0)
        CreateRisingMote();

    // --- the Darkest Day: red sky, storm clouds, Eternatus rises
    if (t == T_SKY_RED)
        dispcnt |= DISPCNT_BG2_ON;
    if (t >= T_SKY_RED && t < T_DAWN)
    {
        s32 alpha = Progress(t, T_SKY_RED, T_SKY_RED_END) * 12 / 256;
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(alpha, 16 - alpha / 2));
        sIntro.cloudX += (t >= T_RISE_START) ? 2 : 1;
    }
    if (t == T_RISE_START)
        dispcnt |= DISPCNT_BG1_ON;
    if (t >= T_RISE_START && t < T_DAWN)
    {
        s32 p = Progress(t, T_RISE_START, T_RISE_END);
        s32 eased = 256 - (256 - p) * (256 - p) / 256;
        SetGpuReg(REG_OFFSET_BG1VOFS, (RISE_Y_START + (RISE_Y_END - RISE_Y_START) * eased / 256) & 0x1FF);
    }
    if (t >= BAR(16) && t < T_RISE_END + 60 && (t % 8) == 0)
        sIntro.shake = max(sIntro.shake, 8);
    if (t == T_ROAR)
        PlayCry_NormalNoDucking(SPECIES_ETERNATUS, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);
    if (t == T_HITS || t == T_HITS + 30 || t == T_HITS + 60)
        Flash(12, RGB_WHITE, 16);

    // --- Eternatus' wrath: energy rains down on the land
    if (t == T_WRATH)
        PlayCry_NormalNoDucking(SPECIES_ETERNATUS, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);
    if (t >= T_WRATH && t < T_WRATH_END - 24 && (t % 4) == 0)
        FireOrbAt(Random() % DISPLAY_WIDTH, 128 + (Random() % 28), 16 + (Random() % 10));
    if (t >= T_WRATH && t < T_WRATH_END && (t % 30) == 0)
        Flash(9, RGB(31, 6, 10), 16);
    if (t >= T_WRATH && t < T_WRATH_END && (t % 7) == 0)
        CreateImpact(Random() % DISPLAY_WIDTH, 132 + (Random() % 24));

    // --- the heroes
    if (t == T_ZACIAN + 20)
        PlayCry_NormalNoDucking(SPECIES_ZACIAN, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);
    if (t == T_ZAMAZENTA + 20)
        PlayCry_NormalNoDucking(SPECIES_ZAMAZENTA, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);
    UpdateHeroes(t);

    // --- the battle
    if (t >= T_BEAM_1 && t < BEAT(28, 2) && (t % 5) == 0)
        FireOrb(ZAMAZENTA_X - 30, HERO_Y - 6);
    gSprites[sIntro.shieldSprite].invisible = !(t >= T_SHIELD && t < T_SHIELD_END && (t < T_SHIELD_END - 20 || (t & 2)));
    if (t >= T_SHIELD && t < T_SHIELD_END && (t % 7) == 0)
        CreateSparkle(ZAMAZENTA_X - 44 + (Random() % 33), HERO_Y - 30 + (Random() % 49));
    if (t >= T_BEAM_2 && t < BEAT(31, 3) && (t % 5) == 0)
        FireOrb(ZACIAN_X + (Random() % 24), HERO_Y + 12);
    if (t == BAR(29) || t == BEAT(29, 2) || t == BAR(33) || t == BAR(34))
    {
        CreateImpact(CORE_X + 10 + (Random() % 16), CORE_Y - 10 + (Random() % 16));
        CreateImpact(CORE_X - 10 + (Random() % 16), CORE_Y + (Random() % 16));
        Flash(10, RGB_WHITE, 18);
    }
    if (t == T_COUNTER)
    {
        Flash(14, RGB(31, 4, 8), 40);
        PlayCry_NormalNoDucking(SPECIES_ETERNATUS, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);
    }

    // --- the crystal answers: Crowned forms
    if (t == T_SHATTER)
    {
        u32 i;
        for (i = 0; i < 20; i++)
            CreateSparkle(120 - 40 + (Random() % 81), 104 - 40 + (Random() % 81));
        Flash(16, RGB_WHITE, 0);
    }
    if (t == T_CROWNED_CRY)
        PlayCry_NormalNoDucking(SPECIES_ZACIAN_CROWNED, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);
    if (t == T_CROWNED_CRY + 30)
        PlayCry_NormalNoDucking(SPECIES_ZAMAZENTA_CROWNED, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);

    // --- the final strike: everything turns white
    if (t == T_FINAL_STRIKE)
    {
        CreateImpact(CORE_X, CORE_Y);
        PlayCry_NormalNoDucking(SPECIES_ETERNATUS, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);
        sIntro.shake = 60;
        sIntro.flashColor = RGB_WHITE;
    }
    if (t >= T_FINAL_STRIKE && t < T_DAWN)
        sIntro.flash = min(16, (t - T_FINAL_STRIKE) / 3 + 6);

    // --- epilogue
    if (t == T_DAWN)
    {
        dispcnt &= ~(DISPCNT_BG1_ON | DISPCNT_BG2_ON);
        SetGpuReg(REG_OFFSET_BG1VOFS, RISE_Y_END & 0x1FF);
        ShowHalves();
    }
    if (t >= T_DAWN && t < T_DAWN + 64)
        sIntro.flash = 16 - (t - T_DAWN) / 4;
    UpdateHalves(t);
    if (t == T_LEAVE)
    {
        u32 i;
        for (i = 0; i < 16; i++)
            CreateSparkle(ZACIAN_X + 24 - 24 + (Random() % 49), HERO_Y - 24 + (Random() % 49));
        for (i = 0; i < 16; i++)
            CreateSparkle(ZAMAZENTA_X - 24 - 24 + (Random() % 49), HERO_Y - 24 + (Random() % 49));
    }
    if (t == T_EYES)
        dispcnt |= DISPCNT_BG1_ON;

    // flashes fade, the screen shakes after hits
    if (!(t >= T_FINAL_STRIKE && t < T_DAWN + 64) && sIntro.flash != 0 && (t % 2) == 0)
        sIntro.flash--;
    if (sIntro.shake)
    {
        s32 amp = sIntro.shake >= 20 ? 3 : 2;
        shakeX = (s32)(Random() % (amp * 2 + 1)) - amp;
        shakeY = (s32)(Random() % 3) - 1;
        sIntro.shake--;
    }
    SetGpuReg(REG_OFFSET_BG1HOFS, shakeX);
    if (t >= T_RISE_END)
        SetGpuReg(REG_OFFSET_BG1VOFS, (RISE_Y_END + shakeY) & 0x1FF);
    SetGpuReg(REG_OFFSET_BG2HOFS, sIntro.cloudX / 2 + shakeX);
    SetGpuReg(REG_OFFSET_DISPCNT, dispcnt);

    UpdateStoryText(t);
    UpdatePalettes(t);

    if (t == T_FADE)
        BeginNormalPaletteFade(PALETTES_ALL, 4, 0, 16, RGB_WHITEALPHA);
}

void TourmalineIntro_Free(void)
{
    if (sIntro.windowsReady)
    {
        FreeAllWindowBuffers();
        sIntro.windowsReady = FALSE;
    }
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
        TourmalineIntro_Free();
        SetMainCallback2(CB2_InitTitleScreen);
        return;
    }
    sIntro.timer++;
}
