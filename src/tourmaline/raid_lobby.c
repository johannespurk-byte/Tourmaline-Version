#include "boss_internal.h"
#include "ui_kit.h"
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
// tier, a helper and the Pokémon that fights first; both teams are shown below. It is painted with
// the UI kit (ui_kit.h); the stage with the portal behind the boss: raid_screen.c

#define TAG_ICON      0x6A00
#define TAG_STAR      0x6A20    // loaded by RaidScreen_Open
#define MAX_TYPE_ICONS 6
#define LOOT_ROWS     4
#define PAGE_X        118       // the pages on the right side
#define PAGE_Y        6
#define PAGE_WIDTH    114
#define TEAM_Y        131       // the strip with the teams
#define HELPER_X      150
#define HELPER_TEAM   3
#define LAUNCH_TIME   56

enum { ROW_START, ROW_TIER, ROW_HELPER, ROW_FIRST, ROW_INFO, ROW_BACK, ROW_COUNT };
enum { PAGE_MENU, PAGE_INFO, PAGE_LOOT };   // more pages of loot follow
enum { STATE_FADE_IN, STATE_INPUT, STATE_LAUNCH, STATE_FADE_OUT };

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
    u8 timer;
    u16 music;                          // what was playing before
    u8 stars[5 + RAID_TIER_COUNT - 1];
    u8 party[PARTY_SIZE];
    u8 helperMons[HELPER_TEAM];
    u8 shownHelper;                     // whose Pokémon helperMons are
    u8 weak[MAX_TYPE_ICONS];
    u8 loot[LOOT_ROWS];
};

static EWRAM_DATA struct Lobby *sLobby = NULL;

TEXT2(sText_Start,   "Start the raid!", "Raid starten!");
TEXT2(sText_Tier,    "Tier", "Stufe");
TEXT2(sText_Helper,  "Helper", "Helfer");
TEXT2(sText_First,   "First", "Zuerst");
TEXT2(sText_Info,    "Rules and loot", "Regeln und Beute");
TEXT2(sText_Nest,    "Raid nest: ???", "Raid-Nest: ???");
TEXT2(sText_NoTeam,  "You fight alone.", "Du kämpfst allein.");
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
TEXT2(sText_PageHelp, "{L_BUTTON}{R_BUTTON} Page   {B_BUTTON} Back", "{L_BUTTON}{R_BUTTON} Seite   {B_BUTTON} Zurück");
static const u8 sText_Level[] = _("  {LV}");
static const u8 sText_Percent[] = _(" %");
static const u8 sText_Times[] = _("×");
static const u8 sText_Space[] = _(" ");
static const u8 sText_ArrowL[] = _("{LEFT_ARROW}");
static const u8 sText_ArrowR[] = _("{RIGHT_ARROW}");
static const u8 sText_L[] = _("{L_BUTTON}");
static const u8 sText_R[] = _("{R_BUTTON}");

static const u8 *const sTierInfos[RAID_TIER_COUNT][2] =
{
    [RAID_TIER_NORMAL]  = { COMPOUND_STRING("The boss as you know it."), COMPOUND_STRING("Der Boss, wie du ihn kennst.") },
    [RAID_TIER_HARD]    = { COMPOUND_STRING("Stronger, but more loot."), COMPOUND_STRING("Stärker, aber mehr Beute.") },
    [RAID_TIER_EXTREME] = { COMPOUND_STRING("Very strong, rare loot!"), COMPOUND_STRING("Sehr stark, seltene Beute!") },
};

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
            sLobby->stars[i] = CreateSprite(&sStarTemplate, RAID_PIC_X - (best - 1) * 13 / 2 + i * 13, 36 + abs((s32)(2 * i) - (s32)best + 1) * 3 / 2, 1);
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
        id = CreateMonIcon(species, SpriteCB_PartyMon, 16 + i * 23, TEAM_Y + 12, 1, GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_PERSONALITY));
        sLobby->party[i] = id;
        if (id == MAX_SPRITES)
            continue;
        gSprites[id].data[1] = i;
        gSprites[id].oam.priority = 0;
        if (!CanFight(i)) // it can only watch
            gSprites[id].oam.objMode = ST_OAM_OBJ_BLEND;
    }
}

static void SpriteCB_HelperMon(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);
    if (sprite->data[1] != 0) // it comes from the right
        sprite->data[1] -= 4;
    sprite->x2 = sprite->data[1];
}

static void ShowHelperTeam(void)
{
    u32 i;

    if (sLobby->shownHelper == sLobby->helper)
        return;
    sLobby->shownHelper = sLobby->helper;
    for (i = 0; i < HELPER_TEAM; i++)
    {
        u32 species = RaidHelperSpecies(sLobby->helper, i);

        if (sLobby->helperMons[i] != MAX_SPRITES)
            FreeAndDestroyMonIconSprite(&gSprites[sLobby->helperMons[i]]);
        sLobby->helperMons[i] = MAX_SPRITES;
        if (species == SPECIES_NONE)
            continue;
        LoadMonIconPalette(species);
        sLobby->helperMons[i] = CreateMonIconNoPersonality(species, SpriteCB_HelperMon, HELPER_X + 20 + i * 26, TEAM_Y + 12, 1);
        if (sLobby->helperMons[i] == MAX_SPRITES)
            continue;
        gSprites[sLobby->helperMons[i]].oam.priority = 0;
        gSprites[sLobby->helperMons[i]].data[1] = 24 + i * 12;
    }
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
}

// ---------------------------------------------------------------- the words

static void Print(u32 x, u32 y, u32 font, const u8 *color, const u8 *str, u32 width)
{
    UiKit_TextFit(PAGE_X + x, PAGE_Y + y, font, color, str, width);
}

static u8 *AppendNumber(u8 *end, u32 number)
{
    return ConvertIntToDecimalStringN(end, number, STR_CONV_MODE_LEFT_ALIGN, 3);
}

static void PrintHeader(void)
{
    u8 str[40];
    s32 i;

    for (i = 0; i < 28; i++) // a flag in the corner
        UiKit_Rect(0, i, 112 - i / 3, 1, UC_DEEP);
    for (i = 0; i < 28; i++)
        UiKit_Rect(112 - i / 3, i, 2, 1, UC_ACCENT);
    UiKit_Rect(0, 28, 103, 1, UC_ACCENT);
    UiKit_TextFit(6, 0, FONT_NORMAL, gUiWhite, IsRaidNest(sLobby->raid) ? T2(sText_Nest) : PickText(gTmBoss.data->name, gTmBoss.data->nameDE, gTmBoss.data->name), 98);
    AppendNumber(StringCopy(StringCopy(str, RaidScreen_TypeName()), sText_Level), GetBossLevel());
    UiKit_TextFit(6, 14, FONT_SMALL, gUiAccent, str, 94);
}

static const u8 *GetRowValue(u32 row)
{
    switch (row)
    {
    case ROW_TIER:
        return RaidScreen_TierName(sLobby->tier);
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
    static const u8 sGems[ROW_COUNT] = {UC_GOLD, UC_RED, UC_GREEN, UC_BLUE, UC_PINK, UC_GREY};
    u32 i;

    for (i = 0; i < ROW_COUNT; i++)
    {
        bool32 chosen = i == sLobby->row, big = i == ROW_START;
        const u8 *color = chosen ? gUiDark : big ? gUiGold : gUiWhite, *value = GetRowValue(i);
        s32 y = big ? 4 : 13 + i * 17, height = big ? 22 : 16, x = chosen ? 110 : 116;
        u32 font;

        UiKit_Slant(x, y, DISPLAY_WIDTH - x, height, chosen ? UC_ACCENT : big ? UC_CARD2 : UC_CARD, chosen ? UC_WHITE : sGems[i]);
        if (big)
        {
            UiKit_Gem(x + 14, y + 6, 11, UC_GOLD, chosen ? UC_DEEP : UC_WHITE);
            UiKit_TextCenter(186, y + 3, FONT_NORMAL, color, names[i], 92);
            continue;
        }
        UiKit_TextFit(x + 12, y, FONT_NORMAL, color, names[i], value != NULL ? 38 : 100);
        if (value == NULL)
            continue;
        if (!chosen) // what has been picked lies in a darker field
            UiKit_Rect(169, y + 2, 66, height - 4, UC_DEEP);
        font = GetFontIdToFit(value, FONT_NORMAL, 0, 50);
        UiKit_TextCenter(202, y, font, chosen ? gUiDark : i == ROW_TIER && sLobby->tier != 0 ? gUiRed : gUiAccent, value, 50);
        if (chosen)
        {
            UiKit_Text(168, y, FONT_NORMAL, color, sText_ArrowL);
            UiKit_Text(229, y, FONT_NORMAL, color, sText_ArrowR);
        }
    }
}

static void PrintPageHead(const u8 *title)
{
    UiKit_Card(114, 5, 123, 110, UC_CARD, UC_ACCENT);
    UiKit_Rect(120, 6, 116, 12, UC_ACCENT2);
    Print(5, 0, FONT_SMALL, gUiWhite, sText_L, 20);
    UiKit_TextCenter(176, 5, FONT_SMALL, gUiGold, title, 80);
    UiKit_TextRight(233, 6, FONT_SMALL, gUiWhite, sText_R);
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
        sLobby->weak[count] = UiKit_TypeIcon(type, PAGE_X + 18 + count % 3 * 37, PAGE_Y + 22 + count / 3 * 15);
        count++;
    }
}

static void PrintFact(u32 x, u32 y, const u8 *label, const u8 *value, u32 width)
{
    u8 str[40];
    u32 font;

    StringCopy(StringCopy(str, label), value);
    font = GetFontIdToFit(str, FONT_SMALL, 0, width);
    UiKit_Text(PAGE_X + x, PAGE_Y + y, font, gUiGrey, label);
    UiKit_Text(PAGE_X + x + GetStringWidth(font, label, 0), PAGE_Y + y, font, gUiWhite, value);
}

static void PrintInfo(void)
{
    static const struct { u8 bit, color; const u8 *name; } sGimmicks[] =
    {
        {BOSS_GIMMICK_MEGA, UC_PINK, COMPOUND_STRING("Mega")}, {BOSS_GIMMICK_Z, UC_GOLD, COMPOUND_STRING("Z")},
        {BOSS_GIMMICK_DYNAMAX, UC_RED, COMPOUND_STRING("Dynamax")}, {BOSS_GIMMICK_TERA, UC_BLUE, COMPOUND_STRING("Tera")},
    };
    const struct RaidBoss *raid = gTmBoss.raid;
    typeof(gSaveBlock3Ptr->tourmalineRaidRecords[0]) *record = &gSaveBlock3Ptr->tourmalineRaidRecords[sLobby->raid];
    u32 i, x, y = 45;
    u8 number[8];
    u8 *end;

    PrintPageHead(T2(sText_Weak));
    ShowWeaknesses();

    AppendNumber(number, raid->maxFaints);
    PrintFact(0, y, T2(sText_Faints), raid->maxFaints != 0 ? number : T2(sText_None), 62);
    AppendNumber(number, raid->turnLimit);
    PrintFact(66, y, T2(sText_Turns), raid->turnLimit != 0 ? number : T2(sText_None), 48);
    y += 12;
    PrintFact(0, y, T2(sText_Bag), raid->allowBag ? T2(sText_Yes) : T2(sText_No), 48);
    PrintFact(52, y, T2(sText_Catch), raid->catchMode == BOSS_CATCH_NONE ? T2(sText_No) : raid->catchMode == BOSS_CATCH_GUARANTEED ? T2(sText_CatchSure) : T2(sText_CatchMaybe), 62);
    y += 13;
    Print(0, y, FONT_SMALL, gUiGrey, T2(sText_Allowed), 50);
    x = GetStringWidth(FONT_SMALL, T2(sText_Allowed), 0);
    end = NULL;
    for (i = 0; i < ARRAY_COUNT(sGimmicks); i++)
    {
        u32 width = GetStringWidth(FONT_SMALL_NARROW, sGimmicks[i].name, 0) + 8;

        if (!(raid->playerGimmicks & sGimmicks[i].bit) || x + width > PAGE_WIDTH)
            continue;
        UiKit_Chip(PAGE_X + x, PAGE_Y + y + 1, width, 11, sGimmicks[i].color);
        UiKit_Text(PAGE_X + x + 4, PAGE_Y + y - 1, FONT_SMALL_NARROW, gUiChip, sGimmicks[i].name);
        x += width + 2;
        end = number;
    }
    if (end == NULL)
        Print(x, y, FONT_SMALL, gUiWhite, T2(sText_Nothing), 40);

    end = StringCopy(gStringVar4, T2(sText_Wins));
    end = AppendNumber(end, record->wins);
    if (record->bestTurns != 0)
    {
        end = StringCopy(end, T2(sText_Best));
        AppendNumber(end, record->bestTurns);
    }
    UiKit_Rect(PAGE_X, PAGE_Y + y + 15, PAGE_WIDTH, 1, UC_BORDER);
    Print(0, y + 16, FONT_SMALL, gUiGold, gStringVar4, PAGE_WIDTH);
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
        // the rarer, the more splendid
        u32 rare = locked ? UC_BORDER : drop->minTier != 0 || drop->chance <= 15 ? UC_GOLD : drop->chance <= 40 ? UC_BLUE : UC_GREEN;
        u8 *end;

        UiKit_Rect(PAGE_X - 1, PAGE_Y + y + 1, 25, 21, UC_CARD2);
        UiKit_Rect(PAGE_X - 3, PAGE_Y + y + 1, 2, 21, rare);

        sLobby->loot[row] = icon;
        if (icon != MAX_SPRITES)
        {
            gSprites[icon].x = PAGE_X + 15;
            gSprites[icon].y = PAGE_Y + y + 15;
            gSprites[icon].oam.priority = 0;
        }
        Print(28, y, FONT_NORMAL, locked ? gUiGrey : gUiWhite, GetItemName(drop->item), 86);
        end = StringCopy(gStringVar4, sText_Times);
        end = AppendNumber(end, max(1, drop->count));
        end = StringCopy(end, sText_Space);
        end = StringCopy(end, sText_Space);
        end = AppendNumber(end, drop->chance);
        end = StringCopy(end, sText_Percent);
        if (drop->minTier != 0)
        {
            end = StringCopy(end, sText_Space);
            end = StringCopy(end, T2(sText_LootFrom));
            StringCopy(end, RaidScreen_TierName(drop->minTier));
        }
        Print(28, y + 10, FONT_SMALL, drop->minTier != 0 && !locked ? gUiGold : gUiGrey, gStringVar4, 86);
    }
}

static void Draw(void)
{
    ClearRight();
    UiKit_Clear();
    PrintHeader();
    if (sLobby->page == PAGE_MENU)
        PrintMenu();
    else if (sLobby->page == PAGE_INFO)
        PrintInfo();
    else
        PrintLoot();
    // what the chosen row means
    UiKit_Slant(112, 117, DISPLAY_WIDTH - 112, 13, UC_DEEP, UC_ACCENT);
    UiKit_TextCenter(178, 117, FONT_SMALL, gUiWhite, sLobby->page == PAGE_MENU ? GetRowInfo(sLobby->row) : T2(sText_PageHelp), 112);
    // the two teams
    UiKit_Rect(0, TEAM_Y, DISPLAY_WIDTH, DISPLAY_HEIGHT - TEAM_Y, UC_DEEP);
    UiKit_Rect(0, TEAM_Y, HELPER_X - 4, 1, UC_ACCENT);
    UiKit_Slant(4 + sLobby->first * 23, TEAM_Y + 3, 20, 25, UC_CARD2, UC_ACCENT);
    UiKit_Slant(HELPER_X - 6, TEAM_Y, DISPLAY_WIDTH, DISPLAY_HEIGHT - TEAM_Y, sLobby->helper != RAID_HELPER_NONE ? UC_CARD2 : UC_CARD, sLobby->helper != RAID_HELPER_NONE ? UC_GREEN : UC_BORDER);
    if (sLobby->helper == RAID_HELPER_NONE)
        UiKit_TextCenter(198, TEAM_Y + 8, FONT_SMALL, gUiGrey, T2(sText_NoTeam), 78);
    ShowHelperTeam();
    UiKit_Copy();
}

// ---------------------------------------------------------------- the screen

static void Close(void)
{
    gSpecialVar_Result = sLobby->start;
    gTmRaidChoice.used = sLobby->start;
    gTmRaidChoice.tier = sLobby->tier;
    gTmRaidChoice.helper = sLobby->helper;
    if (sLobby->start)
        PutFirstToFront();
    else
        PlayBGM(sLobby->music); // back in the map: its music again
    UiKit_Close();
    TRY_FREE_AND_SET_NULL(sLobby);
    SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

static void Leave(bool32 start)
{
    sLobby->start = start;
    if (start)
    {
        PlaySE(SE_TM_RAID_AWAKEN);
        sLobby->state = STATE_LAUNCH;
        return;
    }
    PlaySE(SE_TM_RAID_LEAVE);
    FadeOutBGM(2);
    UiKit_FadeOut();
    sLobby->state = STATE_FADE_OUT;
}

// the picture spins, stars fly, and for a moment the shape shows who it is
static void Launch(void)
{
    u32 time = sLobby->timer++;

    if (time % 8 == 0)
        RaidScreen_ShowStars(6);
    if (time == 14)
    {
        RaidScreen_ShowPic(gTmBoss.data->species, gTmBoss.data->shiny, TRUE, gTmBoss.raid->raidType == RAID_TYPE_DYNAMAX);
        PlayCry_Normal(gTmBoss.data->species, 0);
    }
    if (time == LAUNCH_TIME)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 1, 0, 16, RGB_WHITE);
        sLobby->state = STATE_FADE_OUT;
    }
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
    PlaySE(SE_TM_RAID_CARD);
    Draw();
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
        PlaySE(SE_TM_RAID_CARD);
        sLobby->page = PAGE_INFO;
        Draw();
        return;
    }
    if (JOY_NEW(A_BUTTON))
        step = 1;
    if (JOY_NEW(DPAD_UP | DPAD_DOWN))
        step = 0;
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
    PlaySE(step != 0 ? SE_TM_RAID_SET : SE_TM_RAID_MOVE);
    if (sLobby->row == ROW_TIER && step != 0)
        ShowStars();
    Draw();
}

static void CB2_Lobby(void)
{
    UiKit_Frame();
    RaidScreen_Spin(sLobby->state == STATE_LAUNCH ? 6 : 1);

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
    case STATE_LAUNCH:
        Launch();
        break;
    case STATE_FADE_OUT:
        if (!gPaletteFade.active)
            Close();
        break;
    }
}

static void CB2_OpenLobby(void)
{
    u32 t1, t2;

    RaidScreen_Open();
    sLobby = AllocZeroed(sizeof(*sLobby));
    memset(sLobby->stars, MAX_SPRITES, sizeof(sLobby->stars));
    memset(sLobby->party, MAX_SPRITES, sizeof(sLobby->party));
    memset(sLobby->helperMons, MAX_SPRITES, sizeof(sLobby->helperMons));
    sLobby->shownHelper = RAID_HELPER_NONE;
    memset(sLobby->weak, MAX_SPRITES, sizeof(sLobby->weak));
    memset(sLobby->loot, MAX_SPRITES, sizeof(sLobby->loot));
    sLobby->raid = gTmBoss.id;
    sLobby->known = Tourmaline_IsRaidWon(sLobby->raid) && !IsRaidNest(sLobby->raid); // in a nest it is a surprise
    while (sLobby->first < PARTY_SIZE - 1 && !CanFight(sLobby->first))
        sLobby->first++;
    // what was picked the last time, if it is still possible
    if (!gTmBoss.raid->noHelpers && IsRaidHelperKnown(gTmRaidChoice.helper))
        sLobby->helper = gTmRaidChoice.helper;

    RaidScreen_ShowPic(gTmBoss.data->species, gTmBoss.data->shiny, sLobby->known, gTmBoss.raid->raidType == RAID_TYPE_DYNAMAX);
    t1 = GetShownType(0);
    t2 = GetShownType(1);
    UiKit_TypeIcon(t1, t1 == t2 ? RAID_PIC_X + 1 : RAID_PIC_X - 17, 122);
    if (t1 != t2)
        UiKit_TypeIcon(t2, RAID_PIC_X + 19, 122);
    ShowStars();
    ShowParty();
    Draw();
    sLobby->music = GetCurrentMapMusic();
    PlayBGM(MUS_TM_RAID_LOBBY);
    UiKit_Show();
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
    SetBossState(GetRaidForBattle(raid), NULL, raid);
    gTmBoss.active = FALSE; // not yet: this is only for the screen
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_OpenLobby, 0x50);
}
