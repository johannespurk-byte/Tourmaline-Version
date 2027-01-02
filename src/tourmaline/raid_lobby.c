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

// Tourmaline: the screen before a raid, everything at one glance. On the left the boss (only its shape
// until it has been beaten), its stars, types and level; on the right the tiers, the loot, the helper
// and the start; below the team. The player goes through these rows, and the card on the right
// tells what belongs to the chosen one: weaknesses, rules, the chance of an item, what a helper does,
// how a Pokémon is. It is painted with the UI kit (ui_kit.h); the stage with the portal: raid_screen.c

#define TAG_ICON      0x6A00
#define TAG_STAR      0x6A20    // loaded by RaidScreen_Open
#define MAX_TYPE_ICONS 6
#define LOOT_SHOWN    4
#define RIGHT_X       114
#define TIER_Y        2
#define CARD_Y        18        // what belongs to the chosen row
#define CARD_HEIGHT   39
#define LOOT_Y        59
#define HELPER_Y      85
#define START_Y       101
#define HINT_Y        118
#define TEAM_Y        131       // the strip with the teams
#define HELPER_X      150
#define HELPER_TEAM   3
#define LAUNCH_TIME   56

enum { ROW_TIER, ROW_LOOT, ROW_HELPER, ROW_START, ROW_TEAM, ROW_COUNT };
enum { STATE_FADE_IN, STATE_INPUT, STATE_LAUNCH, STATE_FADE_OUT };

struct Lobby
{
    MainCallback back;
    u8 state;
    u8 raid;
    u8 row;
    u8 drop;                            // the chosen item of the loot
    u8 firstDrop;                       // the one on the left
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
    u8 types[MAX_TYPE_ICONS];           // on the card
    u8 loot[LOOT_SHOWN];
    u8 lootOf;                          // firstDrop + 1 for the icons that are there
};

static EWRAM_DATA struct Lobby *sLobby = NULL;

TEXT2(sText_Start,   "Start the raid!", "Raid starten!");
TEXT2(sText_Nest,    "Raid nest: ???", "Raid-Nest: ???");
TEXT2(sText_NoTeam,  "You fight alone.", "Du kämpfst allein.");
TEXT2(sText_Helper,  "Helper", "Helfer");
TEXT2(sText_TierLocked, "A win opens the next tier!", "Sieg öffnet nächste Stufe!");
TEXT2(sText_NoTiers, "There is only this tier.", "Es gibt nur diese Stufe.");
TEXT2(sText_NoHelpers, "Nobody can help you here.", "Hier kann dir niemand helfen.");
TEXT2(sText_Weak,    "Weak to", "Schwach gegen");
TEXT2(sText_Rules,   "Rules", "Regeln");
TEXT2(sText_Loot,    "Possible loot", "Mögliche Beute");
TEXT2(sText_Team,    "Goes first", "Kämpft zuerst");
TEXT2(sText_Faints,  "K.O. limit ", "K.O.-Limit ");
TEXT2(sText_Turns,   "Turns ", "Züge ");
TEXT2(sText_Bag,     "Bag ", "Beutel ");
TEXT2(sText_Catch,   "Catch ", "Fangen ");
TEXT2(sText_Yes,     "yes", "ja");
TEXT2(sText_No,      "no", "nein");
TEXT2(sText_CatchSure, "sure", "sicher");
TEXT2(sText_CatchMaybe, "1 ball", "1 Ball");
TEXT2(sText_LootFrom, "from ", "ab ");
TEXT2(sText_Chance,  "Chance ", "Chance ");
TEXT2(sText_Wins,    "Wins ", "Siege ");
TEXT2(sText_Best,    "  Best: turn ", "  Rekord: Zug ");
TEXT2(sText_HintStart, "{A_BUTTON} Start   {B_BUTTON} Back", "{A_BUTTON} Starten   {B_BUTTON} Zurück");
TEXT2(sText_HintPick, "{LEFT_ARROW}{RIGHT_ARROW} Choose   {B_BUTTON} Back", "{LEFT_ARROW}{RIGHT_ARROW} Wählen   {B_BUTTON} Zurück");
static const u8 sText_Level[] = _("  {LV}");
static const u8 sText_Lv[] = _("{LV}");
static const u8 sText_Percent[] = _(" %");
static const u8 sText_Times[] = _("×");
static const u8 sText_Any[] = _("-");
static const u8 sText_Slash[] = _("/");
static const u8 sText_ArrowL[] = _("{LEFT_ARROW}");
static const u8 sText_ArrowR[] = _("{RIGHT_ARROW}");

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

static u32 CountDrops(void)
{
    u32 count = 0;

    while (count < MAX_RAID_DROPS && gTmBoss.raid->drops[count].item != ITEM_NONE)
        count++;
    return count;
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
    case ROW_LOOT:
        next = sLobby->drop + step;
        if (next < 0 || next >= (s32)CountDrops())
            return FALSE;
        sLobby->drop = next;
        sLobby->firstDrop = max(next - LOOT_SHOWN + 1, min(sLobby->firstDrop, next));
        return TRUE;
    case ROW_TEAM:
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

static void ClearTypes(void)
{
    u32 i;

    for (i = 0; i < MAX_TYPE_ICONS; i++)
    {
        if (sLobby->types[i] != MAX_SPRITES)
            DestroySprite(&gSprites[sLobby->types[i]]);
        sLobby->types[i] = MAX_SPRITES;
    }
}

static void SpriteCB_Loot(struct Sprite *sprite) // the chosen item hops
{
    if (sLobby->row == ROW_LOOT && sprite->data[1] == sLobby->drop)
        sprite->y2 = -abs(Sin((sprite->data[2] += 5) & 0xFF, 3));
    else
        sprite->y2 = sprite->data[2] = 0;
}

static void ShowLoot(void)
{
    u32 i, count = CountDrops();

    if (sLobby->lootOf == sLobby->firstDrop + 1)
        return;
    sLobby->lootOf = sLobby->firstDrop + 1;
    for (i = 0; i < LOOT_SHOWN; i++)
    {
        u32 drop = sLobby->firstDrop + i, icon;

        if (sLobby->loot[i] != MAX_SPRITES)
        {
            FreeSpriteTilesByTag(TAG_ICON + i);
            FreeSpritePaletteByTag(TAG_ICON + i);
            DestroySprite(&gSprites[sLobby->loot[i]]);
            sLobby->loot[i] = MAX_SPRITES;
        }
        if (drop >= count)
            continue;
        icon = AddItemIconSprite(TAG_ICON + i, TAG_ICON + i, gTmBoss.raid->drops[drop].item);
        sLobby->loot[i] = icon;
        if (icon == MAX_SPRITES)
            continue;
        gSprites[icon].x = RIGHT_X + 22 + i * 30;
        gSprites[icon].y = LOOT_Y + 16;
        gSprites[icon].data[1] = drop;
        gSprites[icon].oam.priority = 0;
        gSprites[icon].callback = SpriteCB_Loot;
    }
}

// ---------------------------------------------------------------- the words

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

static u32 GetShownType(u32 slot)
{
    const struct RaidBoss *raid = gTmBoss.raid;

    if (raid->raidType == RAID_TYPE_TERA && raid->teraType != TYPE_NONE)
        return raid->teraType;
    return GetSpeciesType(raid->species, slot);
}

// the card: what belongs to the chosen row

static void PrintFact(s32 x, s32 y, const u8 *label, const u8 *value)
{
    UiKit_Text(x, y, FONT_SMALL_NARROW, gUiGrey, label);
    UiKit_Text(x + GetStringWidth(FONT_SMALL_NARROW, label, 0), y, FONT_SMALL_NARROW, gUiWhite, value);
}

static void PrintWeaknesses(void)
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
        sLobby->types[count] = UiKit_TypeIcon(type, RIGHT_X + 24 + count % 3 * 38, CARD_Y + 17 + count / 3 * 14);
        count++;
    }
    for (type = 0; count <= 3 && type < count; type++) // a single row stands in the middle
        gSprites[sLobby->types[type]].y += 6;
}

static void PrintRules(void)
{
    const struct RaidBoss *raid = gTmBoss.raid;
    typeof(gSaveBlock3Ptr->tourmalineRaidRecords[0]) *record = &gSaveBlock3Ptr->tourmalineRaidRecords[sLobby->raid];
    const u8 *note = NULL;
    u8 number[8];
    s32 x = RIGHT_X + 7, y = CARD_Y + 9;
    u8 *end;

    AppendNumber(number, raid->maxFaints);
    PrintFact(x, y, T2(sText_Faints), raid->maxFaints != 0 ? number : sText_Any);
    AppendNumber(number, raid->turnLimit);
    PrintFact(x + 66, y, T2(sText_Turns), raid->turnLimit != 0 ? number : sText_Any);
    PrintFact(x, y + 9, T2(sText_Bag), raid->allowBag ? T2(sText_Yes) : T2(sText_No));
    PrintFact(x + 48, y + 9, T2(sText_Catch), raid->catchMode == BOSS_CATCH_NONE ? T2(sText_No) : raid->catchMode == BOSS_CATCH_GUARANTEED ? T2(sText_CatchSure) : T2(sText_CatchMaybe));
    if (raid->noTiers)
        note = T2(sText_NoTiers);
    else if (GetBestTier() == RAID_TIER_NORMAL)
        note = T2(sText_TierLocked);
    if (note == NULL)
    {
        end = AppendNumber(StringCopy(gStringVar4, T2(sText_Wins)), record->wins);
        if (record->bestTurns != 0)
            AppendNumber(StringCopy(end, T2(sText_Best)), record->bestTurns);
        note = gStringVar4;
    }
    UiKit_TextFit(x, y + 18, FONT_SMALL_NARROW, gUiGold, note, 112);
}

static void PrintDrop(void)
{
    const struct RaidDrop *drop = &gTmBoss.raid->drops[sLobby->drop];
    bool32 locked = drop->minTier > sLobby->tier;
    u8 *end;

    if (CountDrops() == 0)
        return;
    UiKit_TextFit(RIGHT_X + 7, CARD_Y + 9, FONT_NORMAL, locked ? gUiGrey : gUiWhite, GetItemName(drop->item), 88);
    AppendNumber(StringCopy(gStringVar4, sText_Times), max(1, drop->count));
    UiKit_TextRight(DISPLAY_WIDTH - 6, CARD_Y + 9, FONT_NORMAL, gUiAccent, gStringVar4);
    end = StringCopy(AppendNumber(StringCopy(gStringVar4, T2(sText_Chance)), drop->chance), sText_Percent);
    UiKit_Text(RIGHT_X + 7, CARD_Y + 25, FONT_SMALL, gUiGrey, gStringVar4);
    if (drop->minTier != 0)
    {
        end = StringCopy(gStringVar4, T2(sText_LootFrom));
        StringCopy(end, RaidScreen_TierName(drop->minTier));
        UiKit_TextRight(DISPLAY_WIDTH - 6, CARD_Y + 25, FONT_SMALL, locked ? gUiRed : gUiGold, gStringVar4);
    }
}

static void PrintFirst(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][sLobby->first];
    u32 species = GetMonData(mon, MON_DATA_SPECIES), hp = GetMonData(mon, MON_DATA_HP), maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    u32 t1 = GetSpeciesType(species, 0), t2 = GetSpeciesType(species, 1);

    GetMonData(mon, MON_DATA_NICKNAME, gStringVar2);
    UiKit_TextFit(RIGHT_X + 7, CARD_Y + 9, FONT_NORMAL, gUiWhite, gStringVar2, 60);
    AppendNumber(StringCopy(gStringVar4, sText_Lv), GetMonData(mon, MON_DATA_LEVEL));
    UiKit_TextRight(RIGHT_X + 88, CARD_Y + 11, FONT_SMALL, gUiAccent, gStringVar4);
    UiKit_Bar(RIGHT_X + 7, CARD_Y + 29, 52, 5, hp, maxHp, hp * 2 > maxHp ? UC_GREEN : hp * 5 > maxHp ? UC_GOLD : UC_RED);
    AppendNumber(StringCopy(AppendNumber(gStringVar4, hp), sText_Slash), maxHp);
    UiKit_TextRight(RIGHT_X + 88, CARD_Y + 25, FONT_SMALL_NARROWER, gUiWhite, gStringVar4);
    sLobby->types[0] = UiKit_TypeIcon(t1, DISPLAY_WIDTH - 19, CARD_Y + (t1 == t2 ? 22 : 14));
    if (t1 != t2)
        sLobby->types[1] = UiKit_TypeIcon(t2, DISPLAY_WIDTH - 19, CARD_Y + 29);
}

static void PrintCard(void)
{
    static const u8 *const sTitles[ROW_COUNT][2] =
    {
        [ROW_TIER] = {sText_Rules_EN, sText_Rules_DE}, [ROW_LOOT] = {sText_Loot_EN, sText_Loot_DE}, [ROW_HELPER] = {sText_Helper_EN, sText_Helper_DE},
        [ROW_START] = {sText_Weak_EN, sText_Weak_DE}, [ROW_TEAM] = {sText_Team_EN, sText_Team_DE},
    };
    const u8 *title = TM_TEXT(sTitles[sLobby->row][0], sTitles[sLobby->row][1]);
    s32 width = GetStringWidth(FONT_SMALL_NARROW, title, 0) + 10;

    UiKit_Card(RIGHT_X, CARD_Y, DISPLAY_WIDTH - RIGHT_X - 2, CARD_HEIGHT, UC_CARD, UC_BORDER);
    UiKit_Slant(RIGHT_X + 2, CARD_Y - 1, width, 10, UC_ACCENT2, UC_ACCENT);
    UiKit_Text(RIGHT_X + 9, CARD_Y - 3, FONT_SMALL_NARROW, gUiWhite, title);
    switch (sLobby->row)
    {
    case ROW_TIER:
        PrintRules();
        break;
    case ROW_LOOT:
        PrintDrop();
        break;
    case ROW_HELPER:
        UiKit_TextBlock(RIGHT_X + 7, CARD_Y + 9, FONT_SMALL_NARROW, gUiWhite, gTmBoss.raid->noHelpers ? T2(sText_NoHelpers) : RaidHelperInfo(sLobby->helper), 110, 3, 9);
        break;
    case ROW_START:
        PrintWeaknesses();
        break;
    case ROW_TEAM:
        PrintFirst();
        break;
    }
}

static void PrintTiers(void)
{
    u32 i, count = gTmBoss.raid->noTiers ? 1 : RAID_TIER_COUNT;
    s32 width = (DISPLAY_WIDTH - RIGHT_X) / count;
    static const u8 sColors[RAID_TIER_COUNT] = {UC_GREEN, UC_GOLD, UC_RED};

    for (i = 0; i < count; i++)
    {
        bool32 picked = i == sLobby->tier, here = picked && sLobby->row == ROW_TIER;

        UiKit_Slant(RIGHT_X - 2 + i * width, TIER_Y, width - 2, 14, here ? UC_ACCENT : picked ? UC_CARD2 : UC_DEEP, here ? UC_WHITE : i > GetBestTier() ? UC_BORDER : sColors[i]);
        UiKit_TextCenter(RIGHT_X + 3 + i * width + width / 2, TIER_Y, FONT_SMALL, here ? gUiDark : picked ? gUiWhite : gUiGrey, RaidScreen_TierName(i), width - 9);
    }
}

static void PrintLoot(void)
{
    u32 i, count = CountDrops();

    for (i = 0; i < LOOT_SHOWN; i++)
    {
        u32 number = sLobby->firstDrop + i, rare;
        const struct RaidDrop *drop = &gTmBoss.raid->drops[number];
        bool32 here = sLobby->row == ROW_LOOT && number == sLobby->drop;
        s32 x = RIGHT_X + 4 + i * 30;

        if (number >= count)
            break;
        // the rarer, the more splendid
        rare = drop->minTier > sLobby->tier ? UC_BORDER : drop->minTier != 0 || drop->chance <= 15 ? UC_GOLD : drop->chance <= 40 ? UC_BLUE : UC_GREEN;
        UiKit_Card(x, LOOT_Y, 28, 24, here ? UC_ACCENT2 : UC_CARD, here ? UC_WHITE : rare);
        UiKit_Rect(x + 4, LOOT_Y + 21, 20, 2, rare);
    }
    if (sLobby->firstDrop != 0)
        UiKit_Text(RIGHT_X - 5, LOOT_Y + 4, FONT_SMALL, gUiAccent, sText_ArrowL);
    if (sLobby->firstDrop + LOOT_SHOWN < count)
        UiKit_Text(DISPLAY_WIDTH - 8, LOOT_Y + 4, FONT_SMALL, gUiAccent, sText_ArrowR);
}

static void PrintHelper(void)
{
    bool32 here = sLobby->row == ROW_HELPER;
    const u8 *color = here ? gUiDark : sLobby->helper == RAID_HELPER_NONE ? gUiGrey : gUiGreen;

    UiKit_Slant(RIGHT_X - (here ? 4 : 0), HELPER_Y, DISPLAY_WIDTH, 15, here ? UC_ACCENT : UC_CARD, here ? UC_WHITE : UC_GREEN);
    UiKit_Text(RIGHT_X + 10, HELPER_Y, FONT_SMALL, here ? gUiDark : gUiWhite, T2(sText_Helper));
    UiKit_TextCenter(200, HELPER_Y, FONT_SMALL, color, RaidHelperName(sLobby->helper), 58);
    if (here)
    {
        UiKit_Text(163, HELPER_Y, FONT_SMALL, color, sText_ArrowL);
        UiKit_Text(231, HELPER_Y, FONT_SMALL, color, sText_ArrowR);
    }
}

static void PrintStart(void)
{
    bool32 here = sLobby->row == ROW_START;

    UiKit_Slant(RIGHT_X - (here ? 6 : 0), START_Y, DISPLAY_WIDTH, 16, here ? UC_GOLD : UC_CARD2, here ? UC_WHITE : UC_GOLD);
    UiKit_Gem(RIGHT_X + 10, START_Y + 3, 9, here ? UC_DEEP : UC_GOLD, UC_WHITE);
    UiKit_TextCenter(184, START_Y, FONT_NORMAL, here ? gUiChip : gUiGold, T2(sText_Start), 96);
}

static void Draw(void)
{
    bool32 team = sLobby->row == ROW_TEAM;

    ClearTypes();
    UiKit_Clear();
    PrintHeader();
    PrintTiers();
    PrintCard();
    PrintLoot();
    PrintHelper();
    PrintStart();
    UiKit_TextCenter(178, HINT_Y - 1, FONT_SMALL, gUiWhite, sLobby->row == ROW_START ? T2(sText_HintStart) : T2(sText_HintPick), 118);
    // the two teams
    UiKit_Rect(0, TEAM_Y, DISPLAY_WIDTH, DISPLAY_HEIGHT - TEAM_Y, UC_DEEP);
    UiKit_Rect(0, TEAM_Y, HELPER_X - 4, team ? 2 : 1, team ? UC_WHITE : UC_ACCENT);
    UiKit_Slant(4 + sLobby->first * 23, TEAM_Y + 3, 20, 25, team ? UC_ACCENT : UC_CARD2, team ? UC_WHITE : UC_ACCENT);
    UiKit_Slant(HELPER_X - 6, TEAM_Y, DISPLAY_WIDTH, DISPLAY_HEIGHT - TEAM_Y, sLobby->helper != RAID_HELPER_NONE ? UC_CARD2 : UC_CARD, sLobby->helper != RAID_HELPER_NONE ? UC_GREEN : UC_BORDER);
    if (sLobby->helper == RAID_HELPER_NONE)
        UiKit_TextCenter(198, TEAM_Y + 8, FONT_SMALL, gUiGrey, T2(sText_NoTeam), 78);
    ShowLoot();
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

static void HandleInput(void)
{
    s32 step = JOY_NEW(DPAD_LEFT) ? -1 : JOY_NEW(DPAD_RIGHT) ? 1 : 0;

    if (JOY_NEW(START_BUTTON) || (JOY_NEW(A_BUTTON) && sLobby->row == ROW_START))
    {
        Leave(TRUE);
        return;
    }
    if (JOY_NEW(B_BUTTON))
    {
        Leave(FALSE);
        return;
    }
    if (JOY_NEW(A_BUTTON)) // all set here: on to the start
        sLobby->row = ROW_START, step = 0;
    else if (JOY_NEW(DPAD_UP))
        sLobby->row = (sLobby->row + ROW_COUNT - 1) % ROW_COUNT, step = 0;
    else if (JOY_NEW(DPAD_DOWN))
        sLobby->row = (sLobby->row + 1) % ROW_COUNT, step = 0;
    else if (step == 0 || sLobby->row == ROW_START)
        return;
    else if (!Change(step))
    {
        PlaySE(SE_FAILURE);
        return;
    }
    PlaySE(step != 0 ? SE_TM_RAID_SET : SE_TM_RAID_MOVE);
    if (sLobby->row == ROW_TIER && step != 0)
    {
        ShowStars();
        RaidScreen_ShowStars(5);
    }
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
        HandleInput();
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
    memset(sLobby->types, MAX_SPRITES, sizeof(sLobby->types));
    memset(sLobby->loot, MAX_SPRITES, sizeof(sLobby->loot));
    sLobby->raid = gTmBoss.id;
    sLobby->row = ROW_START;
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
