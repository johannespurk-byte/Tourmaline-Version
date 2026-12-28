#include "boss_internal.h"
#include "battle_main.h"
#include "bg.h"
#include "decompress.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "item.h"
#include "item_icon.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_summary_screen.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "trig.h"
#include "window.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Tourmaline: the screen before a raid. It shows the boss (only its shape until it has been
// beaten), its stars, types and level, what is allowed, what it may drop, and the player picks the
// tier, a helper and the Pokémon that fights first.

#define TAG_ICON      0x6A00
#define TAG_STAR      0x6A20
#define PIC_PALETTE   12
#define TYPE_PALETTE  13    // and the two after it
#define MAX_TYPE_ICONS 6
#define LOOT_ROWS     4

enum { WIN_TITLE, WIN_BOSS, WIN_RIGHT };
enum { ROW_START, ROW_TIER, ROW_HELPER, ROW_FIRST, ROW_INFO, ROW_BACK, ROW_COUNT };
enum { PAGE_MENU, PAGE_INFO, PAGE_LOOT };   // more pages of loot follow
enum { STATE_FADE_IN, STATE_INPUT, STATE_FADE_OUT };

struct Lobby
{
    MainCallback back;
    u8 state;
    u8 raid;
    u8 row;
    u8 page;
    u8 tier;
    u8 helper;
    u8 first;                           // place in the party
    bool8 start;
    bool8 known;                        // it has been beaten: it shows itself
    u16 scroll;
    u16 picSprite;
    u8 stars[5 + RAID_TIER_COUNT - 1];
    u8 party[PARTY_SIZE];
    u8 bossTypes[2];
    u8 weak[MAX_TYPE_ICONS];
    u8 loot[LOOT_ROWS];
};

static EWRAM_DATA struct Lobby *sLobby = NULL;

TEXT2(sText_Start,   "Start the raid!", "Raid starten!");
TEXT2(sText_Tier,    "Tier", "Stufe");
TEXT2(sText_Helper,  "Helper", "Helfer");
TEXT2(sText_First,   "First", "Zuerst");
TEXT2(sText_Info,    "Rules and loot", "Regeln und Beute");
TEXT2(sText_Back,    "Back", "Zurück");
TEXT2(sText_StartInfo, "Are you ready?", "Bist du bereit?");
TEXT2(sText_FirstInfo, "It begins the battle.", "Es beginnt den Kampf.");
TEXT2(sText_InfoInfo, "What awaits you?", "Was erwartet dich?");
TEXT2(sText_BackInfo, "Not now.", "Lieber noch nicht.");
TEXT2(sText_TierLocked, "Beat it to open the next tier!", "Ein Sieg öffnet die nächste Stufe!");
TEXT2(sText_NoTiers, "There is only this tier.", "Es gibt nur diese Stufe.");
TEXT2(sText_NoHelpers, "Nobody can help you here.", "Hier kann dir niemand helfen.");
TEXT2(sText_Weak,    "Weak to", "Schwach gegen");
TEXT2(sText_Faints,  "K.O. limit: ", "K.O.-Limit: ");
TEXT2(sText_Turns,   "Turns: ", "Züge: ");
TEXT2(sText_None,    "any", "egal");
TEXT2(sText_Bag,     "Bag: ", "Beutel: ");
TEXT2(sText_Yes,     "yes", "ja");
TEXT2(sText_No,      "no", "nein");
TEXT2(sText_Allowed, "Allowed: ", "Erlaubt: ");
TEXT2(sText_Nothing, "nothing", "nichts");
TEXT2(sText_Catch,   "Catch it: ", "Fangen: ");
TEXT2(sText_CatchSure, "for sure", "sicher");
TEXT2(sText_CatchMaybe, "one ball", "ein Ball");
TEXT2(sText_Wins,    "Wins: ", "Siege: ");
TEXT2(sText_Best,    "  Best: turn ", "  Rekord: Zug ");
TEXT2(sText_Loot,    "Loot", "Beute");
TEXT2(sText_LootFrom, "from ", "ab ");
static const u8 sText_Level[] = _("{LV}");
static const u8 sText_Percent[] = _(" %");
static const u8 sText_Times[] = _("×");
static const u8 sText_Comma[] = _(", ");
static const u8 sText_Space[] = _(" ");
static const u8 sText_Cursor[] = _("▶");
static const u8 sText_Arrows[] = _("{LEFT_ARROW} ");
static const u8 sText_ArrowR[] = _(" {RIGHT_ARROW}");
static const u8 sText_L[] = _("{L_BUTTON}");
static const u8 sText_R[] = _("{R_BUTTON}");

static const u8 *const sTierNames[RAID_TIER_COUNT][2] =
{
    [RAID_TIER_NORMAL]  = { COMPOUND_STRING("Normal"), COMPOUND_STRING("Normal") },
    [RAID_TIER_HARD]    = { COMPOUND_STRING("Hard"), COMPOUND_STRING("Schwer") },
    [RAID_TIER_EXTREME] = { COMPOUND_STRING("Extreme"), COMPOUND_STRING("Extrem") },
};
static const u8 *const sTierInfos[RAID_TIER_COUNT][2] =
{
    [RAID_TIER_NORMAL]  = { COMPOUND_STRING("The boss as you know it."), COMPOUND_STRING("Der Boss, wie du ihn kennst.") },
    [RAID_TIER_HARD]    = { COMPOUND_STRING("Stronger, but more loot."), COMPOUND_STRING("Stärker, aber mehr Beute.") },
    [RAID_TIER_EXTREME] = { COMPOUND_STRING("Very strong, rare loot!"), COMPOUND_STRING("Sehr stark, seltene Beute!") },
};

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .priority = 0},
    {.bg = 1, .charBaseIndex = 2, .mapBaseIndex = 30, .priority = 1},
    {.bg = 2, .charBaseIndex = 2, .mapBaseIndex = 29, .priority = 2},
    {.bg = 3, .charBaseIndex = 2, .mapBaseIndex = 28, .priority = 3},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TITLE] = {.bg = 0, .tilemapLeft = 0,  .tilemapTop = 0,  .width = 30, .height = 3,  .paletteNum = 15, .baseBlock = 1},
    [WIN_BOSS]  = {.bg = 0, .tilemapLeft = 1,  .tilemapTop = 13, .width = 11, .height = 2,  .paletteNum = 15, .baseBlock = 91},
    [WIN_RIGHT] = {.bg = 0, .tilemapLeft = 14, .tilemapTop = 4,  .width = 14, .height = 13, .paletteNum = 15, .baseBlock = 113},
    DUMMY_WIN_TEMPLATE,
};

static const u32 sStarGfx[] = INCGFX_U32("graphics/tourmaline_raid/star.png", ".4bpp.smol");
static const u16 sStarPal[] = INCGFX_U16("graphics/tourmaline_raid/star.png", ".gbapal");
static const struct CompressedSpriteSheet sStarSheet = {sStarGfx, 2 * 0x80, TAG_STAR};
static const struct SpritePalette sStarPalette = {sStarPal, TAG_STAR};
static const struct OamData sStarOam = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 0};
static const union AnimCmd sStarLit[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sStarEmpty[] = {ANIMCMD_FRAME(4, 1), ANIMCMD_END};
static const union AnimCmd *const sStarAnims[] = {sStarLit, sStarEmpty};
static const struct SpriteTemplate sStarTemplate =
{
    .tileTag = TAG_STAR,
    .paletteTag = TAG_STAR,
    .oam = &sStarOam,
    .anims = sStarAnims,
    .callback = SpriteCallbackDummy,
};

// ---------------------------------------------------------------- what can be picked

static u32 GetBestTier(void) // the hardest one that can be picked
{
    if (gTmBoss.raid->noTiers || !Tourmaline_IsRaidWon(sLobby->raid))
        return RAID_TIER_NORMAL;
    return min(RAID_TIER_COUNT - 1, gSaveBlock3Ptr->tourmalineRaidRecords[sLobby->raid].tier + 1);
}

static bool32 CanFight(u32 slot)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];

    return slot < PARTY_SIZE && GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != SPECIES_NONE
        && GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != SPECIES_EGG && GetMonData(mon, MON_DATA_HP) != 0;
}

// one step to the left or right; FALSE = it stays
static bool32 Change(s32 step)
{
    s32 next;

    switch (sLobby->row)
    {
    case ROW_TIER:
        next = sLobby->tier + step;
        if (next < 0 || next > (s32)GetBestTier())
            return FALSE;
        sLobby->tier = gTmBoss.tier = next;
        return TRUE;
    case ROW_HELPER:
        if (gTmBoss.raid->noHelpers)
            return FALSE;
        for (next = sLobby->helper + step; next >= 0 && next < RAID_HELPER_COUNT; next += step)
        {
            if (IsRaidHelperKnown(next))
            {
                sLobby->helper = next;
                return TRUE;
            }
        }
        return FALSE;
    case ROW_FIRST:
        for (next = sLobby->first + step; next >= 0 && next < PARTY_SIZE; next += step)
        {
            if (CanFight(next))
            {
                sLobby->first = next;
                return TRUE;
            }
        }
        return FALSE;
    }
    return FALSE;
}

static void PutFirstToFront(void)
{
    struct Pokemon *temp;

    if (sLobby->first == 0)
        return;
    temp = Alloc(sizeof(*temp));
    *temp = gParties[B_TRAINER_PLAYER][0];
    gParties[B_TRAINER_PLAYER][0] = gParties[B_TRAINER_PLAYER][sLobby->first];
    gParties[B_TRAINER_PLAYER][sLobby->first] = *temp;
    Free(temp);
}

// ---------------------------------------------------------------- sprites

static u32 CreateTypeIcon(u32 type, s32 x, s32 y)
{
    u32 id = CreateSprite(&gSpriteTemplate_MoveTypes, x, y, 2);

    if (id == MAX_SPRITES)
        return id;
    StartSpriteAnim(&gSprites[id], type);
    gSprites[id].oam.paletteNum = gTypesInfo[type].palette;
    gSprites[id].oam.priority = 0;
    return id;
}

static void SpriteCB_Star(struct Sprite *sprite) // the stars appear one after the other
{
    if (sprite->data[0] != 0 && --sprite->data[0] == 0)
    {
        sprite->invisible = FALSE;
        sprite->data[1] = 6;
    }
    sprite->y2 = -sprite->data[1];
    if (sprite->data[1] != 0)
        sprite->data[1]--;
}

static void ShowStars(void)
{
    u32 i, best = gTmBoss.raid->stars + (gTmBoss.raid->noTiers ? 0 : RAID_TIER_COUNT - 1);

    for (i = 0; i < best; i++)
    {
        struct Sprite *star;

        if (sLobby->stars[i] == MAX_SPRITES)
        {
            sLobby->stars[i] = CreateSprite(&sStarTemplate, 52 - (best - 1) * 11 / 2 + i * 11, 44, 1);
            if (sLobby->stars[i] == MAX_SPRITES)
                return;
            star = &gSprites[sLobby->stars[i]];
            star->callback = SpriteCB_Star;
            star->invisible = TRUE;
            star->data[0] = 16 + i * 6;
        }
        star = &gSprites[sLobby->stars[i]];
        StartSpriteAnim(star, i < gTmBoss.raid->stars + sLobby->tier ? 0 : 1);
    }
}

static void SpriteCB_PartyMon(struct Sprite *sprite)
{
    if (sprite->data[1] == sLobby->first)
    {
        UpdateMonIconFrame(sprite);
        sprite->y2 = -4 - (abs(Sin((sprite->data[2] += 6) & 0xFF, 4)));
    }
    else
    {
        sprite->y2 = 0;
        sprite->data[2] = 0;
    }
}

static void ShowParty(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 id, species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_NONE)
            continue;
        LoadMonIconPalette(species);
        id = CreateMonIcon(species, SpriteCB_PartyMon, 30 + i * 36, 148, 1, GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_PERSONALITY));
        sLobby->party[i] = id;
        if (id == MAX_SPRITES)
            continue;
        gSprites[id].data[1] = i;
        gSprites[id].oam.priority = 0;
        if (!CanFight(i)) // it can only watch
            gSprites[id].oam.objMode = ST_OAM_OBJ_BLEND;
    }
}

// the boss is only a shape until it has been beaten; the shape glows
static void UpdateShape(void)
{
    u16 color = RaidScreen_Mix(Tourmaline_GetBossAuraColor(), 4 + (Sin((sLobby->scroll * 2) & 0xFF, 4)), 0);

    if (sLobby->known || gPaletteFade.active)
        return;
    CpuFill16(color, &gPlttBufferFaded[OBJ_PLTT_ID(PIC_PALETTE) + 1], 30);
}

static void ClearRight(void)
{
    u32 i;

    for (i = 0; i < MAX_TYPE_ICONS; i++)
    {
        if (sLobby->weak[i] != MAX_SPRITES)
            DestroySprite(&gSprites[sLobby->weak[i]]);
        sLobby->weak[i] = MAX_SPRITES;
    }
    for (i = 0; i < LOOT_ROWS; i++)
    {
        if (sLobby->loot[i] == MAX_SPRITES)
            continue;
        FreeSpriteTilesByTag(TAG_ICON + i);
        FreeSpritePaletteByTag(TAG_ICON + i);
        DestroySprite(&gSprites[sLobby->loot[i]]);
        sLobby->loot[i] = MAX_SPRITES;
    }
    FillWindowPixelBuffer(WIN_RIGHT, PIXEL_FILL(0));
}

// ---------------------------------------------------------------- the words

static void Print(u32 x, u32 y, u32 font, const u8 *color, const u8 *str, u32 width)
{
    AddTextPrinterParameterized4(WIN_RIGHT, width != 0 ? GetFontIdToFit(str, font, 0, width) : font, x, y, 0, 0, color, TEXT_SKIP_DRAW, str);
}

static u8 *AppendNumber(u8 *end, u32 number)
{
    return ConvertIntToDecimalStringN(end, number, STR_CONV_MODE_LEFT_ALIGN, 3);
}

static void PrintBoss(void)
{
    u8 *end;

    FillWindowPixelBuffer(WIN_BOSS, PIXEL_FILL(0));
    end = StringCopy(gStringVar1, sText_Level);
    AppendNumber(end, GetBossLevel());
    RaidScreen_PrintCentered(WIN_BOSS, 88, 0, FONT_NORMAL, gRaidTextWhite, gStringVar1);
    CopyWindowToVram(WIN_BOSS, COPYWIN_GFX);
}

static const u8 *GetRowValue(u32 row)
{
    switch (row)
    {
    case ROW_TIER:
        return TM_TEXT(sTierNames[sLobby->tier][0], sTierNames[sLobby->tier][1]);
    case ROW_HELPER:
        return RaidHelperName(sLobby->helper);
    case ROW_FIRST:
        GetMonData(&gParties[B_TRAINER_PLAYER][sLobby->first], MON_DATA_NICKNAME, gStringVar2);
        return gStringVar2;
    }
    return NULL;
}

static const u8 *GetRowInfo(u32 row)
{
    switch (row)
    {
    case ROW_START:
        return T2(sText_StartInfo);
    case ROW_TIER:
        if (gTmBoss.raid->noTiers)
            return T2(sText_NoTiers);
        if (GetBestTier() == RAID_TIER_NORMAL)
            return T2(sText_TierLocked);
        return TM_TEXT(sTierInfos[sLobby->tier][0], sTierInfos[sLobby->tier][1]);
    case ROW_HELPER:
        return gTmBoss.raid->noHelpers ? T2(sText_NoHelpers) : RaidHelperInfo(sLobby->helper);
    case ROW_FIRST:
        return T2(sText_FirstInfo);
    case ROW_INFO:
        return T2(sText_InfoInfo);
    }
    return T2(sText_BackInfo);
}

static void PrintMenu(void)
{
    const u8 *names[ROW_COUNT] = {T2(sText_Start), T2(sText_Tier), T2(sText_Helper), T2(sText_First), T2(sText_Info), T2(sText_Back)};
    u32 i;

    for (i = 0; i < ROW_COUNT; i++)
    {
        const u8 *color = i == sLobby->row ? gRaidTextGold : gRaidTextWhite, *value = GetRowValue(i);
        u32 y = 3 + i * 14;

        if (i == sLobby->row)
            Print(0, y, FONT_NORMAL, color, sText_Cursor, 0);
        Print(9, y, FONT_NORMAL, color, names[i], value != NULL ? 38 : 100);
        if (value != NULL)
        {
            u8 *end = gStringVar1;
            u32 font;

            if (i == sLobby->row)
                end = StringCopy(end, sText_Arrows);
            end = StringCopy(end, value);
            if (i == sLobby->row)
                StringCopy(end, sText_ArrowR);
            font = GetFontIdToFit(gStringVar1, FONT_NORMAL, 0, 62);
            Print(112 - min(62, GetStringWidth(font, gStringVar1, 0)), y, font, color, gStringVar1, 0);
        }
    }
    Print(0, 90, FONT_SMALL, gRaidTextGrey, GetRowInfo(sLobby->row), 112);
}

static void PrintPageHead(const u8 *title)
{
    Print(0, 1, FONT_SMALL, gRaidTextGrey, sText_L, 0);
    RaidScreen_PrintCentered(WIN_RIGHT, 112, 2, FONT_SMALL, gRaidTextGold, title);
    Print(112 - GetStringWidth(FONT_SMALL, sText_R, 0), 1, FONT_SMALL, gRaidTextGrey, sText_R, 0);
}

static u32 GetShownType(u32 slot)
{
    const struct RaidBoss *raid = gTmBoss.raid;

    if (raid->raidType == RAID_TYPE_TERA && raid->teraType != TYPE_NONE)
        return raid->teraType;
    return GetSpeciesType(raid->species, slot);
}

static void ShowWeaknesses(void)
{
    u32 type, count = 0, t1 = GetShownType(0), t2 = GetShownType(1);

    for (type = TYPE_NORMAL; type < NUMBER_OF_MON_TYPES && count < MAX_TYPE_ICONS; type++)
    {
        uq4_12_t effect;

        if (type == TYPE_MYSTERY || type == TYPE_STELLAR)
            continue;
        effect = GetTypeModifier(type, t1);
        if (t1 != t2)
            effect = uq4_12_multiply(effect, GetTypeModifier(type, t2));
        if (effect <= UQ_4_12(1.0))
            continue;
        sLobby->weak[count] = CreateTypeIcon(type, 128 + 1 + count % 3 * 37, 32 + 24 + count / 3 * 15);
        count++;
    }
}

static void PrintInfo(void)
{
    static const struct { u8 bit; const u8 *name; } sGimmicks[] =
    {
        {BOSS_GIMMICK_MEGA, COMPOUND_STRING("Mega")}, {BOSS_GIMMICK_Z, COMPOUND_STRING("Z")}, {BOSS_GIMMICK_DYNAMAX, COMPOUND_STRING("Dynamax")}, {BOSS_GIMMICK_TERA, COMPOUND_STRING("Tera")},
    };
    const struct RaidBoss *raid = gTmBoss.raid;
    typeof(gSaveBlock3Ptr->tourmalineRaidRecords[0]) *record = &gSaveBlock3Ptr->tourmalineRaidRecords[sLobby->raid];
    u32 i, y = 46;
    u8 *end;
    bool32 any = FALSE;

    PrintPageHead(T2(sText_Weak));
    ShowWeaknesses();

    end = StringCopy(gStringVar4, T2(sText_Faints));
    if (raid->maxFaints != 0)
        AppendNumber(end, raid->maxFaints);
    else
        StringCopy(end, T2(sText_None));
    Print(0, y, FONT_SMALL, gRaidTextWhite, gStringVar4, 56);
    end = StringCopy(gStringVar4, T2(sText_Turns));
    if (raid->turnLimit != 0)
        AppendNumber(end, raid->turnLimit);
    else
        StringCopy(end, T2(sText_None));
    Print(58, y, FONT_SMALL, gRaidTextWhite, gStringVar4, 54);

    end = StringCopy(gStringVar4, T2(sText_Bag));
    StringCopy(end, raid->allowBag ? T2(sText_Yes) : T2(sText_No));
    Print(0, y += 11, FONT_SMALL, gRaidTextWhite, gStringVar4, 50);
    end = StringCopy(gStringVar4, T2(sText_Catch));
    StringCopy(end, raid->catchMode == BOSS_CATCH_NONE ? T2(sText_No) : raid->catchMode == BOSS_CATCH_GUARANTEED ? T2(sText_CatchSure) : T2(sText_CatchMaybe));
    Print(48, y, FONT_SMALL, gRaidTextWhite, gStringVar4, 64);

    end = StringCopy(gStringVar4, T2(sText_Allowed));
    for (i = 0; i < ARRAY_COUNT(sGimmicks); i++)
    {
        if (!(raid->playerGimmicks & sGimmicks[i].bit))
            continue;
        if (any)
            end = StringCopy(end, sText_Comma);
        end = StringCopy(end, sGimmicks[i].name);
        any = TRUE;
    }
    if (!any)
        StringCopy(end, T2(sText_Nothing));
    Print(0, y += 11, FONT_SMALL, gRaidTextWhite, gStringVar4, 112);

    end = StringCopy(gStringVar4, T2(sText_Wins));
    end = AppendNumber(end, record->wins);
    if (record->bestTurns != 0)
    {
        end = StringCopy(end, T2(sText_Best));
        AppendNumber(end, record->bestTurns);
    }
    Print(0, y + 13, FONT_SMALL, gRaidTextGold, gStringVar4, 112);
}

static u32 CountDrops(void)
{
    u32 count = 0;

    while (count < MAX_RAID_DROPS && gTmBoss.raid->drops[count].item != ITEM_NONE)
        count++;
    return count;
}

static u32 CountPages(void)
{
    return PAGE_LOOT + (CountDrops() + LOOT_ROWS - 1) / LOOT_ROWS;
}

static void PrintLoot(void)
{
    u32 row, first = (sLobby->page - PAGE_LOOT) * LOOT_ROWS, count = CountDrops();

    PrintPageHead(T2(sText_Loot));
    for (row = 0; row < LOOT_ROWS && first + row < count; row++)
    {
        const struct RaidDrop *drop = &gTmBoss.raid->drops[first + row];
        bool32 locked = drop->minTier > sLobby->tier;
        u32 y = 13 + row * 22, icon = AddItemIconSprite(TAG_ICON + row, TAG_ICON + row, drop->item);
        u8 *end;

        sLobby->loot[row] = icon;
        if (icon != MAX_SPRITES)
        {
            gSprites[icon].x = 112 + 14;
            gSprites[icon].y = 32 + y + 16;
            gSprites[icon].oam.priority = 0;
        }
        Print(24, y, FONT_NORMAL, locked ? gRaidTextGrey : gRaidTextWhite, GetItemName(drop->item), 88);
        end = StringCopy(gStringVar4, sText_Times);
        end = AppendNumber(end, max(1, drop->count));
        end = StringCopy(end, sText_Comma);
        end = AppendNumber(end, drop->chance);
        end = StringCopy(end, sText_Percent);
        if (drop->minTier != 0)
        {
            end = StringCopy(end, sText_Space);
            end = StringCopy(end, T2(sText_LootFrom));
            StringCopy(end, TM_TEXT(sTierNames[drop->minTier][0], sTierNames[drop->minTier][1]));
        }
        Print(24, y + 11, FONT_SMALL, drop->minTier != 0 && !locked ? gRaidTextGold : gRaidTextGrey, gStringVar4, 88);
    }
}

static void DrawRight(void)
{
    ClearRight();
    if (sLobby->page == PAGE_MENU)
        PrintMenu();
    else if (sLobby->page == PAGE_INFO)
        PrintInfo();
    else
        PrintLoot();
    CopyWindowToVram(WIN_RIGHT, COPYWIN_GFX);
}

// ---------------------------------------------------------------- the screen

static void VBlankCB_Lobby(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    if (sLobby != NULL)
    {
        SetGpuReg(REG_OFFSET_BG2HOFS, sLobby->scroll / 2);
        SetGpuReg(REG_OFFSET_BG2VOFS, sLobby->scroll);
    }
}

static void Close(void)
{
    SetVBlankCallback(NULL);
    gSpecialVar_Result = sLobby->start;
    gTmRaidChoice.used = sLobby->start;
    gTmRaidChoice.tier = sLobby->tier;
    gTmRaidChoice.helper = sLobby->helper;
    if (sLobby->start)
        PutFirstToFront();
    if (sLobby->picSprite != 0xFFFF)
        FreeAndDestroyMonPicSpriteNoPalette(sLobby->picSprite);
    FreeMonIconPalettes();
    FreeAllWindowBuffers();
    TRY_FREE_AND_SET_NULL(sLobby);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

static void Leave(bool32 start)
{
    sLobby->start = start;
    PlaySE(start ? SE_M_MORNING_SUN : SE_SELECT);
    BeginNormalPaletteFade(PALETTES_ALL, start ? 1 : 0, 0, 16, start ? RGB_WHITE : RGB_BLACK);
    sLobby->state = STATE_FADE_OUT;
}

static void HandlePageInput(void)
{
    if (JOY_NEW(B_BUTTON | START_BUTTON))
        sLobby->page = PAGE_MENU;
    else if (JOY_NEW(L_BUTTON | DPAD_LEFT))
        sLobby->page = sLobby->page == PAGE_INFO ? PAGE_MENU : sLobby->page - 1;
    else if (JOY_NEW(A_BUTTON | R_BUTTON | DPAD_RIGHT))
        sLobby->page = sLobby->page + 1 == CountPages() ? PAGE_MENU : sLobby->page + 1;
    else
        return;
    PlaySE(SE_RG_BAG_POCKET);
    DrawRight();
}

static void HandleMenuInput(void)
{
    s32 step = JOY_NEW(DPAD_LEFT) ? -1 : JOY_NEW(DPAD_RIGHT) ? 1 : 0;

    if (JOY_NEW(START_BUTTON) || (JOY_NEW(A_BUTTON) && sLobby->row == ROW_START))
    {
        Leave(TRUE);
        return;
    }
    if (JOY_NEW(B_BUTTON) || (JOY_NEW(A_BUTTON) && sLobby->row == ROW_BACK))
    {
        Leave(FALSE);
        return;
    }
    if (JOY_NEW(R_BUTTON | L_BUTTON) || (JOY_NEW(A_BUTTON) && sLobby->row == ROW_INFO))
    {
        PlaySE(SE_RG_BAG_POCKET);
        sLobby->page = PAGE_INFO;
        DrawRight();
        return;
    }
    if (JOY_NEW(A_BUTTON))
        step = 1;
    if (JOY_NEW(DPAD_UP))
        sLobby->row = (sLobby->row + ROW_COUNT - 1) % ROW_COUNT;
    else if (JOY_NEW(DPAD_DOWN))
        sLobby->row = (sLobby->row + 1) % ROW_COUNT;
    else if (step == 0)
        return;
    else if (sLobby->row < ROW_TIER || sLobby->row > ROW_FIRST)
        return;
    else if (!Change(step))
    {
        PlaySE(SE_FAILURE);
        return;
    }
    PlaySE(SE_SELECT);
    if (sLobby->row == ROW_TIER && step != 0)
    {
        ShowStars();
        PrintBoss();
    }
    DrawRight();
}

static void CB2_Lobby(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
    sLobby->scroll++;
    UpdateShape();

    switch (sLobby->state)
    {
    case STATE_FADE_IN:
        if (!gPaletteFade.active)
            sLobby->state = STATE_INPUT;
        break;
    case STATE_INPUT:
        if (sLobby->page == PAGE_MENU)
            HandleMenuInput();
        else
            HandlePageInput();
        break;
    case STATE_FADE_OUT:
        if (!gPaletteFade.active)
            Close();
        break;
    }
}

static void CB2_OpenLobby(void)
{
    u32 i, t1, t2;

    RaidScreen_Reset();
    sLobby = AllocZeroed(sizeof(*sLobby));
    memset(sLobby->stars, MAX_SPRITES, sizeof(sLobby->stars));
    memset(sLobby->party, MAX_SPRITES, sizeof(sLobby->party));
    memset(sLobby->weak, MAX_SPRITES, sizeof(sLobby->weak));
    memset(sLobby->loot, MAX_SPRITES, sizeof(sLobby->loot));
    sLobby->raid = gTmBoss.id;
    sLobby->known = Tourmaline_IsRaidWon(sLobby->raid);
    while (sLobby->first < PARTY_SIZE - 1 && !CanFight(sLobby->first))
        sLobby->first++;
    // what was picked the last time, if it is still possible
    if (!gTmBoss.raid->noHelpers && IsRaidHelperKnown(gTmRaidChoice.helper))
        sLobby->helper = gTmRaidChoice.helper;

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    for (i = 0; i < ARRAY_COUNT(sBgTemplates); i++)
    {
        ChangeBgX(i, 0, BG_COORD_SET);
        ChangeBgY(i, 0, BG_COORD_SET);
    }
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    RaidScreen_DrawBackground();
    RaidScreen_DrawTitleBar();
    RaidScreen_DrawFootBar();
    RaidScreen_DrawPanel(1, 4, 11, 13);
    RaidScreen_DrawPanel(13, 4, 16, 13);
    RaidScreen_DrawGlow(2, 6);
    for (i = 0; sWindowTemplates[i].bg != 0xFF; i++)
    {
        FillWindowPixelBuffer(i, PIXEL_FILL(0));
        PutWindowTilemap(i);
    }
    RaidScreen_PrintCentered(WIN_TITLE, 240, 3, FONT_NORMAL, gRaidTextWhite, PickText(gTmBoss.data->name, gTmBoss.data->nameDE, gTmBoss.data->name));
    CopyWindowToVram(WIN_TITLE, COPYWIN_GFX);
    PrintBoss();

    LoadCompressedSpriteSheetUsingHeap(&sStarSheet);
    LoadSpritePalette(&sStarPalette);
    LoadCompressedSpriteSheet(&gSpriteSheet_MoveTypes);
    LoadPalette(gMoveTypes_Pal, OBJ_PLTT_ID(TYPE_PALETTE), 3 * PLTT_SIZE_4BPP);
    sLobby->picSprite = CreateMonPicSprite(gTmBoss.data->species, gTmBoss.data->shiny, 0, TRUE, 52, 78, PIC_PALETTE, TAG_NONE);
    if (sLobby->picSprite != 0xFFFF)
        gSprites[sLobby->picSprite].oam.priority = 0;
    if (!sLobby->known)
        FillPalette(RGB_BLACK, OBJ_PLTT_ID(PIC_PALETTE), PLTT_SIZE_4BPP);
    t1 = GetShownType(0);
    t2 = GetShownType(1);
    CreateTypeIcon(t1, t1 == t2 ? 53 : 35, 127);
    if (t1 != t2)
        CreateTypeIcon(t2, 71, 127);
    ShowStars();
    ShowParty();
    DrawRight();
    CopyBgTilemapBufferToVram(0);

    for (i = 0; i < ARRAY_COUNT(sBgTemplates); i++)
        ShowBg(i);
    SetGpuReg(REG_OFFSET_DISPCNT, GetGpuReg(REG_OFFSET_DISPCNT) | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG_ALL);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(7, 9));
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    PlayBGM(MUS_TM_RAID_LOBBY);
    SetVBlankCallback(VBlankCB_Lobby);
    SetMainCallback2(CB2_Lobby);
}

static void Task_OpenLobby(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(CB2_OpenLobby);
    DestroyTask(taskId);
}

// special, with waitstate, after Tourmaline_TouchPlace or _ChooseRaid. VAR_RESULT: TRUE = start
void Tourmaline_OpenRaidLobby(void)
{
    u32 raid = GetHereRaid();

    gSpecialVar_Result = TRUE;
    gTmRaidChoice.used = FALSE;
    if (raid >= RAID_COUNT || CountPartyAliveNonEggMons() == 0)
    {
        ContinueScriptLater();
        return;
    }
    SetBossState(GetRaidData(raid), NULL, raid);
    gTmBoss.active = FALSE; // not yet: this is only for the screen
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_OpenLobby, 0x50);
}
