#include "boss_internal.h"
#include "ui_kit.h"
#include "data.h"
#include "decompress.h"
#include "palette.h"
#include "random.h"
#include "sprite.h"
#include "trig.h"
#include "constants/rgb.h"

// Tourmaline: what the screens before (raid_lobby.c) and after a raid (raid_rewards.c) have in
// common: behind the boss turns a picture that belongs to its arena, in the colours of its aura.
// The pictures: dev_scripts/tourmaline/make_raid_screens.py. Colours 1-12 are a circle that is
// turned by one in RaidScreen_Spin, so a picture moves without being drawn again.

#define PAL_PICTURE   1     // BG palette
#define PAL_PIC       12    // OBJ palette of the boss, as in ui_kit.c
#define CIRCLE        12
#define TAG_STAR      0x6A20

static const u32 sPic_Den[] = INCGFX_U32("graphics/tourmaline_raid/den.png", ".4bpp.smol");
static const u32 sPic_Mega[] = INCGFX_U32("graphics/tourmaline_raid/mega.png", ".4bpp.smol");
static const u32 sPic_Tera[] = INCGFX_U32("graphics/tourmaline_raid/tera.png", ".4bpp.smol");
static const u32 sPic_Dynamax[] = INCGFX_U32("graphics/tourmaline_raid/dynamax.png", ".4bpp.smol");
static const u32 sPic_Primal[] = INCGFX_U32("graphics/tourmaline_raid/primal.png", ".4bpp.smol");

// the picture of each arena and the two colours that join the one of the aura
static const struct { const u32 *gfx; u16 second, third; } sPictures[RAID_ARENA_COUNT] =
{
    [RAID_ARENA_DEN]     = { sPic_Den,     RGB(31, 25, 6),  RGB(27, 6, 14) },
    [RAID_ARENA_MEGA]    = { sPic_Mega,    RGB(31, 10, 22), RGB(6, 26, 29) },
    [RAID_ARENA_TERA]    = { sPic_Tera,    RGB(8, 28, 30),  RGB(31, 27, 12) },
    [RAID_ARENA_DYNAMAX] = { sPic_Dynamax, RGB(29, 4, 14),  RGB(19, 7, 30) },
    [RAID_ARENA_PRIMAL]  = { sPic_Primal,  RGB(31, 14, 3),  RGB(3, 12, 29) },
    [RAID_ARENA_MAP]     = { sPic_Den,     RGB(31, 25, 6),  RGB(27, 6, 14) },
};

static const u32 sStarGfx[] = INCGFX_U32("graphics/tourmaline_raid/star.png", ".4bpp.smol");
static const u16 sStarPal[] = INCGFX_U16("graphics/tourmaline_raid/star.png", ".gbapal");
static const struct CompressedSpriteSheet sStarSheet = {sStarGfx, 2 * 0x80, TAG_STAR};
static const struct SpritePalette sStarPalette = {sStarPal, TAG_STAR};
static const struct OamData sStarOam = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 0};
static const union AnimCmd sStarLit[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd *const sStarAnims[] = {sStarLit};
static const struct SpriteTemplate sFlyingStar =
{
    .tileTag = TAG_STAR,
    .paletteTag = TAG_STAR,
    .oam = &sStarOam,
    .anims = sStarAnims,
    .callback = SpriteCallbackDummy,
};

static const u8 *const sTypeNames[RAID_TYPE_COUNT][2] =
{
    [RAID_TYPE_NORMAL]  = { COMPOUND_STRING("RAID"), COMPOUND_STRING("RAID") },
    [RAID_TYPE_MEGA]    = { COMPOUND_STRING("MEGA RAID"), COMPOUND_STRING("MEGA-RAID") },
    [RAID_TYPE_TERA]    = { COMPOUND_STRING("TERA RAID"), COMPOUND_STRING("TERA-RAID") },
    [RAID_TYPE_DYNAMAX] = { COMPOUND_STRING("DYNAMAX RAID"), COMPOUND_STRING("DYNAMAX-RAID") },
};
static const u8 *const sTierNames[RAID_TIER_COUNT][2] =
{
    [RAID_TIER_NORMAL]  = { COMPOUND_STRING("Normal"), COMPOUND_STRING("Normal") },
    [RAID_TIER_HARD]    = { COMPOUND_STRING("Hard"), COMPOUND_STRING("Schwer") },
    [RAID_TIER_EXTREME] = { COMPOUND_STRING("Extreme"), COMPOUND_STRING("Extrem") },
};

static EWRAM_DATA u16 sCircle[CIRCLE] = {0};
static EWRAM_DATA u16 sTurn = 0;            // in 1/8 of a colour
static EWRAM_DATA bool8 sIsShape = FALSE;

const u8 *RaidScreen_TypeName(void)
{
    return TM_TEXT(sTypeNames[gTmBoss.raid->raidType][0], sTypeNames[gTmBoss.raid->raidType][1]);
}

const u8 *RaidScreen_TierName(u32 tier)
{
    return TM_TEXT(sTierNames[tier][0], sTierNames[tier][1]);
}

// the colour circle, turned by sTurn; between two steps the colours are mixed, so it flows
static void PutCircle(u16 *dest)
{
    u32 i;

    for (i = 0; i < CIRCLE; i++)
    {
        u32 place = i + CIRCLE - sTurn / 8;

        dest[1 + i] = UiKit_Mix(sCircle[place % CIRCLE], sCircle[(place + CIRCLE - 1) % CIRCLE], sTurn % 8 * 4);
    }
}

void RaidScreen_Open(void)
{
    u32 i, arena = min(gTmBoss.data->arena, RAID_ARENA_COUNT - 1);
    u16 aura = Tourmaline_GetBossAuraColor(), pal[16] = {0};
    u16 stops[4];
    struct UiTheme theme;

    // the words and cards have the colour of the aura; too dark ones are made lighter
    theme.accent = UiKit_Mix(aura, RGB_WHITE, 9);
    theme.accent2 = UiKit_Mix(aura, RGB(4, 3, 12), 15);
    UiKit_Open(&theme);
    UiKit_Backdrop(sPictures[arena].gfx, PAL_PICTURE);
    stops[0] = UiKit_Mix(aura, RGB(3, 1, 10), 14);
    stops[1] = aura;
    stops[2] = sPictures[arena].second;
    stops[3] = UiKit_Mix(sPictures[arena].third, RGB(3, 1, 10), 6);
    for (i = 0; i < CIRCLE; i++)
        sCircle[i] = UiKit_Mix(stops[i / 3], stops[(i / 3 + 1) % 4], i % 3 * 32 / 3);
    sTurn = 0;
    PutCircle(pal);
    pal[13] = RGB(2, 2, 6);
    pal[14] = aura;
    pal[15] = UiKit_Mix(aura, RGB_WHITE, 22);
    LoadPalette(pal, BG_PLTT_ID(PAL_PICTURE), PLTT_SIZE_4BPP);
    LoadCompressedSpriteSheetUsingHeap(&sStarSheet);
    LoadSpritePalette(&sStarPalette);
    sIsShape = FALSE;
}

void RaidScreen_Spin(u32 speed)
{
    if (gPaletteFade.active)
        return;
    sTurn = (sTurn + speed) % (CIRCLE * 8);
    PutCircle(&gPlttBufferFaded[BG_PLTT_ID(PAL_PICTURE)]);
    PutCircle(&gPlttBufferUnfaded[BG_PLTT_ID(PAL_PICTURE)]); // a fade begins with the same colours
    if (sIsShape) // it glows
        CpuFill16(UiKit_Mix(RGB(1, 1, 4), gPlttBufferFaded[BG_PLTT_ID(PAL_PICTURE) + 14], 3 + abs(Sin(sTurn * 256 / (CIRCLE * 8), 6))),
                  &gPlttBufferFaded[OBJ_PLTT_ID(PAL_PIC) + 1], 30);
}

void RaidScreen_ShowPic(u16 species, bool32 shiny, bool32 known)
{
    UiKit_MonPic(species, shiny, 0, RAID_PIC_X, RAID_PIC_Y);
    sIsShape = !known;
    if (!known)
        FillPalette(RGB(1, 1, 4), OBJ_PLTT_ID(PAL_PIC), PLTT_SIZE_4BPP);
}

static void SpriteCB_FlyingStar(struct Sprite *sprite)
{
    u32 way = ++sprite->data[1] * 5 / 2;

    sprite->x2 = Cos(sprite->data[0], way);
    sprite->y2 = Sin(sprite->data[0], way) + way * way / 220;
    sprite->invisible = way > 50 && (sprite->data[1] & 1);
    if (sprite->data[1] >= sprite->data[2])
        DestroySprite(sprite);
}

void RaidScreen_ShowStars(u32 count)
{
    u32 i, first = Random();

    for (i = 0; i < count; i++)
    {
        u32 id = CreateSprite(&sFlyingStar, RAID_PIC_X, RAID_PIC_Y, 20);

        if (id == MAX_SPRITES)
            return;
        gSprites[id].callback = SpriteCB_FlyingStar;
        gSprites[id].oam.priority = 0;
        gSprites[id].data[0] = (first + i * 256 / count) & 0xFF;
        gSprites[id].data[2] = 22 + Random() % 12;
    }
}
