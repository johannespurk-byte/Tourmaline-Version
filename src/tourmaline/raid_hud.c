#include "boss_internal.h"
#include "battle_interface.h"
#include "decompress.h"
#include "malloc.h"
#include "menu.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Tourmaline: the display of a raid in battle. It takes the place of the HP box of the boss (which
// stays outside the screen, see GetBattlerHealthboxCoords) and stretches over the top of the screen:
// - its name, level and status, and the turn (with the limit, if there is one)
// - a long HP bar: what a hit has taken stays white for a moment, a line marks each coming phase
// - below it a gem for every phase, and next to them what matters right now:
//   the crystals of its barrier / the energy it gathers / stars while it is dazed / the K.O. limit
// The colours are those of the health boxes (make_battle_ui.py, BOX) and bars (BAR).

#define PANEL_SPRITES 3
#define PANEL_WIDTH   (PANEL_SPRITES * 64)
#define PANEL_HEIGHT  32
#define PANEL_TILES   (PANEL_WIDTH * PANEL_HEIGHT / 64)
#define PANEL_BOTTOM  21                // below it is the tab
#define TAB_BOTTOM    31
#define BAR_TILES     22
#define BAR_WIDTH     170               // of the HP
#define BAR_X         5
#define BAR_Y         13
#define TAG_RAID_HUD  0xD7F0
#define TAG_RAID_BAR  0xD7F1
#define MODE_WIDTH    78
#define ENTER_FRAMES  20
#define SHAKE_FRAMES  10
#define GHOST_WAIT    22

enum { C_NONE, C_WHITE, C_SLAB, C_BLACK, C_TRACK, C_CYAN, C_CYAN_D, C_DARK, C_LIGHT, C_CORAL, C_ROSE, C_BLUE, C_STATUS };
enum { B_NONE, B_SHINE_GREEN, B_WHITE, B_LIGHT, B_GREY, B_TRACK, B_DARK, B_SHINE_RED, B_GREEN = 10, B_YELLOW = 12, B_RED = 14 };
enum { MODE_NONE, MODE_SHIELD, MODE_WALL, MODE_CHARGE, MODE_STUN };

struct RaidHud
{
    u8 box;             // the sprite of its HP box
    u8 window;          // the panel is painted here and then copied into the sprites
    u8 enter;           // frames since it has come
    u8 shake;
    u8 flash;           // a crystal has just been broken
    u8 hits;            // crystals that were there before
    u8 ghostWait;
    u8 shownBar;        // what the bar shows now, in pixels; 0xFF = it has to be drawn
    u8 shownGhost;
    u8 bar;
    u8 ghost;
    u8 level;           // HP_BAR_...
    u32 state;
};

static EWRAM_DATA struct RaidHud sHud = {0};

TEXT2(sText_Turn, "Turn ", "Zug ");
TEXT2(sText_Faints, "K.O. ", "K.O. ");
TEXT2(sText_Phase, "Phase ", "Phase ");
TEXT2(sText_Stun, "Dazed!", "Benommen!");
static const u8 sText_Level[] = _("{LV}");
static const u8 sText_Of[] = _("/");

static const struct OamData sPanelOam = {.shape = SPRITE_SHAPE(64x32), .size = SPRITE_SIZE(64x32), .priority = 1};
static const struct OamData sBarOam = {.shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .priority = 1};

static const struct Subsprite sBarParts[] =
{
    {.x = -16, .y = -4, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 0,  .priority = 1},
    {.x =  16, .y = -4, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 4,  .priority = 1},
    {.x =  48, .y = -4, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 8,  .priority = 1},
    {.x =  80, .y = -4, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 12, .priority = 1},
    {.x = 112, .y = -4, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 16, .priority = 1},
    {.x = 144, .y = -4, .shape = SPRITE_SHAPE(16x8), .size = SPRITE_SIZE(16x8), .tileOffset = 20, .priority = 1},
};
static const struct SubspriteTable sBarTable[] = {{ARRAY_COUNT(sBarParts), sBarParts}};

static void SpriteCB_Panel(struct Sprite *sprite);
static void SpriteCB_Bar(struct Sprite *sprite);

static const struct SpriteTemplate sPanelTemplate = {.tileTag = TAG_RAID_HUD, .paletteTag = TAG_HEALTHBOX_PAL, .oam = &sPanelOam, .callback = SpriteCB_Panel};
static const struct SpriteTemplate sBarTemplate = {.tileTag = TAG_RAID_BAR, .paletteTag = TAG_HEALTHBAR_PAL, .oam = &sBarOam, .callback = SpriteCB_Bar};

#define sPart data[1]

// ---------------------------------------------------------------- what there is to see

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

static u32 GetChargeWidth(u32 full)
{
    u32 maxHp = gBattleMons[BossBattler()].maxHP;
    u32 goal = max(1, maxHp * gTmBoss.raid->charge.breakPercent / 100);

    if (gTmBoss.raid->charge.breakPercent == 0)
        return full;
    return full - min(full, gTmBoss.chargeDamage * full / goal);
}

static u32 GetFaints(void)
{
    return min(99, gBattleResults.playerFaintCounter);
}

// everything that changes the panel, as one number
static u32 GetState(u32 mode)
{
    u32 done, phases = CountPhases(&done), value = 0;

    if (mode == MODE_SHIELD)
        value = gTmBoss.shieldHits;
    else if (mode == MODE_CHARGE)
        value = GetChargeWidth(MODE_WIDTH - 12);
    else if (mode == MODE_NONE)
        value = GetFaints();
    return 1 + (done | (phases << 3) | (mode << 6) | (value << 9) | ((gBattleTurnCounter & 0x3F) << 17)
         | ((gBattleMons[BossBattler()].status1 != 0 ? __builtin_ctz(gBattleMons[BossBattler()].status1) + 1 : 0) << 23));
}

// ---------------------------------------------------------------- the panel

static void Rect(s32 x, s32 y, s32 width, s32 height, u32 color)
{
    if (width > 0 && height > 0)
        FillWindowPixelRect(sHud.window, PIXEL_FILL(color), x, y, width, height);
}

static void Text(s32 x, s32 y, u32 font, u32 color, const u8 *str)
{
    u8 colors[3] = {C_NONE, color, C_BLACK};

    AddTextPrinterParameterized4(sHud.window, font, x, y, 0, 0, colors, TEXT_SKIP_DRAW, str);
}

// a small picture: one character for each pixel, '.' = nothing, 'a' the first and 'b' the second colour
static void Stamp(s32 x, s32 y, const char *const *rows, u32 height, u32 a, u32 b)
{
    u32 i, j;

    for (j = 0; j < height; j++)
    {
        for (i = 0; rows[j][i] != 0; i++)
        {
            if (rows[j][i] != '.')
                Rect(x + i, y + j, 1, 1, rows[j][i] == 'a' ? a : b);
        }
    }
}

static const char *const sGem[] = { "..a..", ".aab.", "aabbb", ".abb.", "..b.." };
static const char *const sGemEmpty[] = { "..a..", ".a.a.", "a...a", ".a.a.", "..a.." };
static const char *const sStar[] = { "...a...", "...a...", "aaaaaaa", ".aabaa.", "..a.a..", ".a...a." };
static const char *const sBolt[] = { "...aa", "..aa.", ".aaaa", "..aa.", ".aa..", ".a..." };

// leaning, with a shining right edge, as the HP boxes
static void Plate(s32 top, s32 bottom, s32 right, u32 edge, u32 edge2)
{
    s32 y;

    for (y = top; y <= bottom; y++)
    {
        s32 end = right - (y - top) * 9 / 23;

        Rect(0, y, end, 1, y == top || y == bottom ? C_BLACK : y == top + 1 ? C_TRACK : C_DARK);
        Rect(end, y, 3, 1, y < (top + bottom) / 2 ? edge : edge2);
        Rect(end + 3, y, 1, 1, C_BLACK);
    }
}

static void DrawCrystals(s32 left, s32 y, bool32 flash)
{
    u32 i, j, n = max(1, gTmBoss.shieldMaxHits);
    s32 width = min(16, MODE_WIDTH / n);

    for (i = 0; i < n; i++)
    {
        bool32 whole = i < gTmBoss.shieldHits;
        bool32 lit = flash && !whole && i < sHud.hits;
        s32 x = left + i * width;

        for (j = 0; j < 7; j++)
        {
            s32 lean = x + (6 - j) / 2;

            if (whole)
            {
                Rect(lean, y + j, width - 2, 1, j < 2 ? C_WHITE : j < 4 ? C_LIGHT : C_CYAN);
                Rect(lean + width - 3, y + j, 1, 1, C_CYAN_D);
            }
            else if (lit || j == 0 || j == 6)
            {
                Rect(lean, y + j, width - 2, 1, lit ? C_WHITE : C_TRACK);
            }
            else
            {
                Rect(lean, y + j, 1, 1, C_TRACK);
                Rect(lean + width - 3, y + j, 1, 1, C_TRACK);
            }
        }
    }
}

static const u8 *GetStatusName(u32 status)
{
    static const struct { u32 status; const u8 *en, *de; } sNames[] =
    {
        {STATUS1_SLEEP, COMPOUND_STRING("SLP"), COMPOUND_STRING("SLF")},
        {STATUS1_PSN_ANY, COMPOUND_STRING("PSN"), COMPOUND_STRING("GIF")},
        {STATUS1_BURN, COMPOUND_STRING("BRN"), COMPOUND_STRING("BRT")},
        {STATUS1_FREEZE, COMPOUND_STRING("FRZ"), COMPOUND_STRING("GFR")},
        {STATUS1_PARALYSIS, COMPOUND_STRING("PAR"), COMPOUND_STRING("PAR")},
        {STATUS1_FROSTBITE, COMPOUND_STRING("FRB"), COMPOUND_STRING("FRB")},
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sNames); i++)
    {
        if (status & sNames[i].status)
            return TM_TEXT(sNames[i].en, sNames[i].de);
    }
    return NULL;
}

static u8 *AppendNumber(u8 *end, u32 number)
{
    return ConvertIntToDecimalStringN(end, number, STR_CONV_MODE_LEFT_ALIGN, 3);
}

static void DrawTop(void)
{
    u8 str[24];
    u8 *end;
    const u8 *name = PickText(gTmBoss.data->name, gTmBoss.data->nameDE, NULL), *status;
    u32 battler = BossBattler(), limit = gTmBoss.data->turnLimit, turn = gBattleTurnCounter + 1, font;
    bool32 hurry = limit != 0 && turn + 2 > limit;
    s32 x;

    if (name == NULL)
        name = GetSpeciesName(gBattleMons[battler].species);
    Plate(0, PANEL_BOTTOM, 187, C_ROSE, C_CORAL);
    Stamp(4, 5, sGem, ARRAY_COUNT(sGem), C_ROSE, C_CORAL);
    font = GetFontIdToFit(name, FONT_SMALL, 0, 82);
    Text(12, 0, font, C_WHITE, name);
    x = 12 + GetStringWidth(font, name, 0) + 5;
    AppendNumber(StringCopy(str, sText_Level), gBattleMons[battler].level);
    Text(x, 0, FONT_SMALL, C_LIGHT, str);
    x += GetStringWidth(FONT_SMALL, str, 0) + 5;
    status = GetStatusName(gBattleMons[battler].status1);
    if (status != NULL)
    {
        Rect(x + 1, 3, 20, 9, C_STATUS + battler);
        Rect(x, 4, 22, 7, C_STATUS + battler);
        Text(x + 11 - GetStringWidth(FONT_SMALL_NARROWER, status, 0) / 2, 1, FONT_SMALL_NARROWER, C_WHITE, status);
    }
    end = AppendNumber(StringCopy(str, T2(sText_Turn)), turn);
    if (limit != 0)
        AppendNumber(StringCopy(end, sText_Of), limit);
    Text(179 - GetStringWidth(FONT_SMALL_NARROW, str, 0), 0, FONT_SMALL_NARROW, hurry ? C_ROSE : C_LIGHT, str);
}

static void DrawTab(u32 mode, bool32 flash, u32 blink)
{
    u32 i, y, done, phases = CountPhases(&done);
    s32 x = 4 + phases * 7, top = PANEL_BOTTOM;
    u8 str[24];
    u8 *end;

    if (mode != MODE_NONE)
    {
        Plate(top, TAB_BOTTOM, x + MODE_WIDTH + 6, mode == MODE_CHARGE ? (blink ? C_WHITE : C_ROSE) : C_LIGHT, mode == MODE_CHARGE ? C_CORAL : C_CYAN);
    }
    else
    {
        str[0] = EOS;
        if (gTmBoss.raid->maxFaints != 0)
        {
            end = AppendNumber(StringCopy(str, T2(sText_Faints)), GetFaints());
            AppendNumber(StringCopy(end, sText_Of), gTmBoss.raid->maxFaints);
        }
        else if (phases != 0)
        {
            end = AppendNumber(StringCopy(str, T2(sText_Phase)), min(phases, done) + 1);
            AppendNumber(StringCopy(end, sText_Of), phases + 1);
        }
        if (str[0] == EOS)
            return;
        Plate(top, TAB_BOTTOM, x + GetStringWidth(FONT_SMALL_NARROW, str, 0) + 8, C_ROSE, C_CORAL);
        Text(x + 2, top - 1, FONT_SMALL_NARROW, gTmBoss.raid->maxFaints != 0 && GetFaints() + 1 >= gTmBoss.raid->maxFaints ? C_ROSE : C_WHITE, str);
    }
    for (i = 0; i < phases; i++)
    {
        if (i < done)
            Stamp(3 + i * 7, top + 3, sGemEmpty, ARRAY_COUNT(sGemEmpty), C_TRACK, C_TRACK);
        else
            Stamp(3 + i * 7, top + 3, sGem, ARRAY_COUNT(sGem), C_ROSE, C_CORAL);
    }
    switch (mode)
    {
    case MODE_SHIELD:
        DrawCrystals(x + 2, top + 2, flash);
        break;
    case MODE_WALL:
        for (y = 0; y < 7; y++)
            Rect(x + 2 + (6 - y) / 2, top + 2 + y, MODE_WIDTH - 3, 1, y < 2 ? C_WHITE : y < 4 ? C_LIGHT : y == 6 ? C_CYAN_D : C_CYAN);
        break;
    case MODE_CHARGE:
        Stamp(x + 2, top + 2, sBolt, ARRAY_COUNT(sBolt), blink ? C_WHITE : C_ROSE, C_ROSE);
        for (y = 0; y < 6; y++)
        {
            Rect(x + 9 + (5 - y) / 2, top + 2 + y, MODE_WIDTH - 10, 1, y == 0 || y == 5 ? C_BLACK : C_TRACK);
            if (y != 0 && y != 5)
                Rect(x + 10 + (5 - y) / 2, top + 2 + y, GetChargeWidth(MODE_WIDTH - 12), 1, y == 1 ? C_WHITE : blink || y == 2 ? C_ROSE : C_CORAL);
        }
        break;
    case MODE_STUN:
        for (i = 0; i < 2; i++)
            Stamp(x + 3 + i * 9, top + 2 + ((i ^ blink) & 1), sStar, ARRAY_COUNT(sStar), (i ^ blink) & 1 ? C_WHITE : C_LIGHT, C_CYAN);
        Text(x + 24, top - 1, FONT_SMALL_NARROW, C_LIGHT, T2(sText_Stun));
        break;
    }
}

static bool32 HasWindow(void)
{
    return sHud.window < WINDOWS_MAX && gWindows[sHud.window].tileData != NULL && gWindows[sHud.window].window.width == PANEL_WIDTH / 8;
}

static void DrawPanel(const struct Sprite *sprite, u32 mode, bool32 flash, u32 blink)
{
    u32 part, row;
    const u8 *from;

    if (!HasWindow())
        return;
    FillWindowPixelBuffer(sHud.window, PIXEL_FILL(C_NONE));
    DrawTop();
    DrawTab(mode, flash, blink);
    from = gWindows[sHud.window].tileData;
    for (part = 0; part < PANEL_SPRITES; part++)
    {
        for (row = 0; row < PANEL_HEIGHT / 8; row++)
            CpuFastCopy(&from[(row * (PANEL_WIDTH / 8) + part * 8) * TILE_SIZE_4BPP],
                        (void *)(OBJ_VRAM0 + (sprite->oam.tileNum + part * 32 + row * 8) * TILE_SIZE_4BPP), 8 * TILE_SIZE_4BPP);
    }
}

// ---------------------------------------------------------------- the HP bar

static void DrawBar(const struct Sprite *sprite, u32 bar, u32 ghost)
{
    static const u8 sColors[][2] = { [HP_BAR_EMPTY] = {B_SHINE_RED, B_RED}, [HP_BAR_RED] = {B_SHINE_RED, B_RED}, [HP_BAR_YELLOW] = {B_WHITE, B_YELLOW},
                                     [HP_BAR_GREEN] = {B_SHINE_GREEN, B_GREEN}, [HP_BAR_FULL] = {B_SHINE_GREEN, B_GREEN} };
    u32 gfx[BAR_TILES * TILE_SIZE_4BPP / 4];
    u8 row[BAR_WIDTH + 2];
    u32 i, y;

    CpuFastFill(0, gfx, sizeof(gfx));
    for (y = 1; y <= 6; y++)
    {
        s32 lean = (6 - y) / 2;
        bool32 border = y == 1 || y == 6;

        memset(row, border ? B_DARK : B_TRACK, sizeof(row));
        if (!border)
        {
            row[0] = row[BAR_WIDTH + 1] = B_DARK;
            memset(row + 1, y == 2 ? sColors[sHud.level][0] : sColors[sHud.level][1] + (y == 5), bar);
            if (ghost > bar)
                memset(row + 1 + bar, B_WHITE, ghost - bar);
            for (i = 0; i < MAX_BOSS_STAGES; i++)
            {
                const struct BossStage *stage = &gTmBoss.data->stages[i];
                u32 x = 1 + stage->belowHp * BAR_WIDTH / 100;

                if (gTmBoss.stagesDone & (1 << i))
                    continue;
                if (stage->lastStand)
                    break; // what comes after it belongs to the next bar
                if (stage->belowHp == 0 || stage->belowHp >= 100)
                    continue;
                row[x] = B_DARK;
                row[x + 1] = B_WHITE;
            }
        }
        for (i = 0; i < sizeof(row); i++)
        {
            u32 x = i + lean;

            ((u8 *)gfx)[x / 8 * TILE_SIZE_4BPP + y * 4 + x % 8 / 2] |= row[i] << (x & 1 ? 4 : 0);
        }
    }
    CpuFastCopy(gfx, (void *)(OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP), sizeof(gfx));
}

// battle_interface.c: the HP bar of a battler moves (also outside the screen)
void Tourmaline_MoveRaidHpBar(u32 battler, s32 hp, s32 maxHp)
{
    u32 bar;

    if (!Tourmaline_IsRaidActive() || battler != BossBattler() || maxHp <= 0)
        return;
    hp = max(0, min(hp, maxHp));
    bar = hp * BAR_WIDTH / maxHp;
    if (bar == 0 && hp != 0)
        bar = 1;
    if (bar < sHud.bar)
    {
        sHud.ghostWait = GHOST_WAIT;
        if (sHud.shake == 0 && sHud.ghost == sHud.bar)
            sHud.shake = SHAKE_FRAMES;
    }
    sHud.bar = bar;
    sHud.level = GetHPBarLevel(hp, maxHp);
}

static bool32 IsVisible(void)
{
    const struct Sprite *box = &gSprites[sHud.box];

    return !box->invisible && gTmBoss.active && !gTmBoss.opening && !gTmBoss.victoryShown;
}

static void Follow(struct Sprite *sprite, s32 x)
{
    s32 rest = ENTER_FRAMES - sHud.enter;

    sprite->x = x - rest * rest * 200 / (ENTER_FRAMES * ENTER_FRAMES); // it flies in and slows down
    sprite->x2 = sHud.shake == 0 ? 0 : sHud.shake & 2 ? sHud.shake / 3 + 1 : -(sHud.shake / 3) - 1;
    sprite->oam.priority = gSprites[sHud.box].oam.priority;
    sprite->invisible = !IsVisible();
}

static void SpriteCB_Bar(struct Sprite *sprite)
{
    u32 bar = sHud.bar, ghost;

    Follow(sprite, BAR_X + 16);
    sprite->subspriteMode = SUBSPRITES_IGNORE_PRIORITY;
    if (sprite->invisible)
        return;
    if (sHud.enter < ENTER_FRAMES)
        bar = 0;
    else if (sHud.ghost < sHud.bar) // it fills: at the beginning and after healing
        sHud.ghost = min(sHud.bar, sHud.ghost + 5), bar = sHud.ghost;
    else if (sHud.ghostWait != 0)
        sHud.ghostWait--;
    else if (sHud.ghost > sHud.bar)
        sHud.ghost--;
    ghost = sHud.ghost;
    if (bar == sHud.shownBar && ghost == sHud.shownGhost)
        return;
    sHud.shownBar = bar;
    sHud.shownGhost = ghost;
    DrawBar(sprite, bar, ghost);
}

static void SpriteCB_Panel(struct Sprite *sprite)
{
    u32 mode, state;

    if (sprite->sPart == 0 && IsVisible())
    {
        if (sHud.enter < ENTER_FRAMES)
            sHud.enter++;
        if (sHud.shake != 0)
            sHud.shake--;
    }
    Follow(sprite, 32 + sprite->sPart * 64);
    if (sprite->sPart != 0 || sprite->invisible)
        return;

    mode = GetMode();
    state = GetState(mode);
    if (state != sHud.state)
    {
        if (mode == MODE_SHIELD && gTmBoss.shieldHits < sHud.hits)
        {
            PlaySE(SE_TM_RAID_CRYSTAL);
            sHud.flash = 30;
            sHud.shake = SHAKE_FRAMES;
        }
        else
        {
            sHud.hits = gTmBoss.shieldHits;
        }
        sHud.state = state;
        sHud.shownBar = 0xFF; // a phase may be over: its mark goes
        DrawPanel(sprite, mode, TRUE, 0);
    }
    else if (sHud.flash != 0)
    {
        sHud.flash--;
        if (sHud.flash % 6 == 0) // the broken crystal flickers and goes out
            DrawPanel(sprite, mode, (sHud.flash / 6) & 1, 0);
        if (sHud.flash == 0)
            sHud.hits = gTmBoss.shieldHits;
    }
    else if ((mode == MODE_CHARGE || mode == MODE_STUN) && gMain.vblankCounter1 % 16 == 0)
    {
        DrawPanel(sprite, mode, FALSE, (gMain.vblankCounter1 / 16) & 1);
    }
}

// ---------------------------------------------------------------- the sprites

static bool32 LoadTiles(u32 tag, u32 tiles)
{
    if (GetSpriteTileStartByTag(tag) == TAG_NONE)
    {
        struct SpriteSheet sheet = {AllocZeroed(tiles * TILE_SIZE_4BPP), tiles * TILE_SIZE_4BPP, tag};

        LoadSpriteSheet(&sheet);
        Free((void *)sheet.data);
    }
    return GetSpriteTileStartByTag(tag) != TAG_NONE;
}

// battle_interface.c: the HP box of a battler has been made
void Tourmaline_CreateRaidHud(u32 battler, u32 healthboxSpriteId)
{
    static const struct WindowTemplate sWindow = {.bg = 0, .width = PANEL_WIDTH / 8, .height = PANEL_HEIGHT / 8}; // never shown
    u32 i, spriteId, hp, maxHp;
    bool32 again = sHud.state != 0 && !gTmBoss.opening;

    if (!Tourmaline_IsRaidActive() || battler != BossBattler())
        return;
    if (!LoadTiles(TAG_RAID_HUD, PANEL_TILES) || !LoadTiles(TAG_RAID_BAR, BAR_TILES))
        return;
    memset(&sHud, 0, sizeof(sHud));
    sHud.box = healthboxSpriteId;
    sHud.window = AddWindow(&sWindow);
    sHud.shownBar = 0xFF;
    sHud.hits = gTmBoss.shieldHits;
    hp = GetMonData(BossMon(), MON_DATA_HP);
    maxHp = GetMonData(BossMon(), MON_DATA_MAX_HP);
    Tourmaline_MoveRaidHpBar(battler, hp, maxHp);
    if (again) // back from the bag: it is just there
    {
        sHud.enter = ENTER_FRAMES;
        sHud.ghost = sHud.bar;
    }
    for (i = 0; i < PANEL_SPRITES; i++)
    {
        spriteId = CreateSprite(&sPanelTemplate, -64, PANEL_HEIGHT / 2 + 2, 1);
        if (spriteId == MAX_SPRITES)
            return;
        gSprites[spriteId].oam.tileNum += i * 32;
        gSprites[spriteId].sPart = i;
        gSprites[spriteId].invisible = TRUE;
    }
    spriteId = CreateSprite(&sBarTemplate, -64, BAR_Y + 4 + 2, 0);
    if (spriteId == MAX_SPRITES)
        return;
    SetSubspriteTables(&gSprites[spriteId], sBarTable);
    gSprites[spriteId].subspriteMode = SUBSPRITES_IGNORE_PRIORITY;
    gSprites[spriteId].invisible = TRUE;
}
