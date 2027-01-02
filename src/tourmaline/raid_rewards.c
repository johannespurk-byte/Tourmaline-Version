#include "boss_internal.h"
#include "ui_kit.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "item.h"
#include "item_icon.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Tourmaline: the screen with the rewards after a raid. raid_loot.c hands them out and writes them
// down in gTmRaidLoot, this screen only shows them: the boss on its stage, a card that turns over
// for each reward (the frame shows how rare it is), what the chosen one is, and a rank for the
// battle. It is painted with the UI kit (ui_kit.h).

EWRAM_DATA struct RaidLoot gTmRaidLoot = {0};

#define COLUMNS         4
#define PAGE            (2 * COLUMNS)
#define CARD_X(i)       (115 + (i) % COLUMNS * 31)
#define CARD_Y(i)       (5 + (i) / COLUMNS * 43)
#define CARD_WIDTH      29
#define CARD_HEIGHT     41
#define FACTS_Y         93
#define INFO_Y          112
#define FRAMES_PER_CARD 13
#define FLIP_FRAMES     8
#define STAMP_FRAMES    8
#define TAG_ICON        0x6A00

enum { RARE_NORMAL, RARE_GOOD, RARE_VERY, RARE_FIRST };
enum { RANK_C, RANK_B, RANK_A, RANK_S };
enum { STATE_FADE_IN, STATE_REVEAL, STATE_RANK, STATE_WAIT, STATE_FADE_OUT };

struct RewardScreen
{
    u8 state;
    u8 timer;
    u8 shown;               // rewards that have already appeared
    u8 page;
    u8 cursor;              // the chosen reward
    u8 flip;                // frames until the newest card has turned over
    u8 stamp;               // frames until the seal has landed
    bool8 ranked;           // the rank has been shown
    u8 icons[PAGE];         // sprite ids
};

static EWRAM_DATA struct RewardScreen *sScreen = NULL;

TEXT2(sText_Title,   "RAID CONQUERED!", "RAID GEMEISTERT!");
TEXT2(sText_Turns,   "Turns", "Züge");
TEXT2(sText_Faints,  "K. O.", "K. O.");
TEXT2(sText_Money,   "Money", "Geld");
TEXT2(sText_MoneyInfo, "Prize money. It goes straight into your purse.", "Preisgeld. Es landet direkt in deinem Geldbeutel.");
TEXT2(sText_MonParty, "It travels with you from now on.", "Es reist ab jetzt mit dir.");
TEXT2(sText_MonPC,   "It is waiting in the PC.", "Es wartet im PC auf dich.");
TEXT2(sText_Next,    "{DPAD_NONE} Look   {A_BUTTON} More", "{DPAD_NONE} Ansehen   {A_BUTTON} Mehr");
TEXT2(sText_Close,   "{DPAD_NONE} Look   {A_BUTTON} Continue", "{DPAD_NONE} Ansehen   {A_BUTTON} Weiter");
static const u8 sText_Level[] = _("{LV}");
static const u8 sText_Times[] = _("×");
static const u8 sText_Yen[] = _("¥");
static const u8 sText_Space[] = _(" ");

static const u8 *const sRareNames[][2] =
{
    [RARE_NORMAL] = { COMPOUND_STRING("Loot"), COMPOUND_STRING("Beute") },
    [RARE_GOOD]   = { COMPOUND_STRING("Rare!"), COMPOUND_STRING("Selten!") },
    [RARE_VERY]   = { COMPOUND_STRING("Very rare!"), COMPOUND_STRING("Sehr selten!") },
    [RARE_FIRST]  = { COMPOUND_STRING("First win"), COMPOUND_STRING("Erster Sieg") },
};
static const u8 sRareColors[] = { UC_GREEN, UC_BLUE, UC_GOLD, UC_PINK };

// ---------------------------------------------------------------- how rare, how good

static u32 GetRarity(u32 index)
{
    const struct SecretCodeReward *reward = &gTmRaidLoot.rewards[index];
    const struct RaidDrop *drops = gTmBoss.raid->drops;
    u32 i, rarity = RARE_NORMAL;

    if (index < gTmRaidLoot.firstCount)
        return RARE_FIRST;
    if (reward->type != CODE_REWARD_ITEM)
        return RARE_NORMAL;
    for (i = 0; i < MAX_RAID_DROPS && drops[i].item != ITEM_NONE; i++)
    {
        if (drops[i].item != reward->id)
            continue;
        if (drops[i].chance <= 15 || drops[i].minTier == RAID_TIER_EXTREME)
            return RARE_VERY;
        if (drops[i].chance <= 40 || drops[i].minTier != RAID_TIER_NORMAL)
            rarity = RARE_GOOD;
    }
    return rarity;
}

// quick, without faints, alone and on a hard tier
static u32 GetRank(void)
{
    u32 points = 2 * gTmRaidLoot.fast + 2 * (gTmRaidLoot.faints == 0) + gTmRaidLoot.alone + gTmRaidLoot.tier;

    return points >= 4 ? RANK_S : points >= 2 ? RANK_A : points == 1 ? RANK_B : RANK_C;
}

// ---------------------------------------------------------------- painting

static u8 *AppendNumber(u8 *end, u32 number)
{
    return ConvertIntToDecimalStringN(end, number, STR_CONV_MODE_LEFT_ALIGN, 7);
}

static void DrawRank(void) // a seal on the stage
{
    // 5x7, twice as big; bit 4 is on the left
    static const u8 sLetters[][7] =
    {
        [RANK_C] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E},
        [RANK_B] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E},
        [RANK_A] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11},
        [RANK_S] = {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E},
    };
    static const u8 sColors[] = { [RANK_C] = UC_GREY, [RANK_B] = UC_GREEN, [RANK_A] = UC_BLUE, [RANK_S] = UC_GOLD };
    u32 rank = GetRank(), x, y;

    if (sScreen->stamp != 0) // it comes down onto the stage
    {
        s32 size = 40 + sScreen->stamp * 7;

        UiKit_Gem(20 - size / 2, 90 - size / 2, size, UC_CLEAR, sColors[rank]);
        UiKit_Gem(22 - size / 2, 92 - size / 2, size - 4, UC_CLEAR, UC_WHITE);
        return;
    }
    UiKit_Gem(0, 70, 40, UC_DEEP, UC_DEEP);
    UiKit_Gem(2, 72, 36, sColors[rank], UC_WHITE);
    UiKit_Gem(6, 76, 28, UC_DEEP, sColors[rank]);
    for (y = 0; y < 7; y++)
    {
        for (x = 0; x < 5; x++)
        {
            if (sLetters[rank][y] & (0x10 >> x))
                UiKit_Rect(15 + x * 2, 83 + y * 2, 2, 2, rank == RANK_S ? UC_GOLD : UC_WHITE);
        }
    }
}

static void DrawFact(s32 x, s32 width, const u8 *label, const u8 *value, bool32 good)
{
    u8 str[24];

    UiKit_Slant(x, FACTS_Y, width, 15, UC_DEEP, good ? UC_GOLD : UC_BORDER);
    if (label == NULL)
    {
        UiKit_TextCenter(x + width / 2 + 3, FACTS_Y + 1, FONT_SMALL, good ? gUiGold : gUiWhite, value, width - 8);
        return;
    }
    StringCopy(StringCopy(StringCopy(str, label), sText_Space), value);
    UiKit_TextCenter(x + width / 2 + 3, FACTS_Y + 1, FONT_SMALL, good ? gUiGold : gUiWhite, str, width - 8);
}

static void DrawBattle(void)
{
    u8 number[8];

    AppendNumber(number, gTmRaidLoot.turns);
    DrawFact(112, 41, T2(sText_Turns), number, gTmRaidLoot.fast);
    AppendNumber(number, gTmRaidLoot.faints);
    DrawFact(155, 36, T2(sText_Faints), number, gTmRaidLoot.faints == 0);
    DrawFact(193, 42, NULL, RaidScreen_TierName(gTmRaidLoot.tier), gTmRaidLoot.tier != 0);
    if (sScreen->ranked)
        DrawRank();
}

static void DrawTitle(void)
{
    s32 i;

    for (i = 0; i < 28; i++) // a flag in the corner, as in the lobby
    {
        UiKit_Rect(0, i, 112 - i / 3, 1, UC_DEEP);
        UiKit_Rect(112 - i / 3, i, 2, 1, UC_GOLD);
    }
    UiKit_Rect(0, 28, 103, 1, UC_GOLD);
    UiKit_TextFit(6, 0, FONT_NORMAL, gUiGold, T2(sText_Title), 100);
    UiKit_TextFit(6, 14, FONT_SMALL, gUiWhite, gTmRaidLoot.name, 94);
}

static void DrawCard(u32 index)
{
    const struct SecretCodeReward *reward = &gTmRaidLoot.rewards[index];
    u32 place = index % PAGE;
    s32 x = CARD_X(place), y = CARD_Y(place);
    u8 str[16];

    if (index + 1 == sScreen->shown && sScreen->flip != 0) // it turns over: first the back becomes narrow, then the front wide
    {
        s32 half = FLIP_FRAMES / 2, width = max(5, abs(sScreen->flip - half) * CARD_WIDTH / half);
        bool32 back = sScreen->flip > half;

        UiKit_Card(x + (CARD_WIDTH - width) / 2, y - 1, width, CARD_HEIGHT + 2, back ? UC_ACCENT2 : UC_CARD2, back ? UC_BORDER : UC_WHITE);
        return;
    }
    if (index >= sScreen->shown) // its back
    {
        UiKit_Card(x, y, CARD_WIDTH, CARD_HEIGHT, UC_ACCENT2, UC_BORDER);
        UiKit_Gem(x + 6, y + 12, 17, UC_CARD, UC_ACCENT);
        return;
    }
    if (index == sScreen->cursor)
        UiKit_Card(x - 2, y - 2, CARD_WIDTH + 4, CARD_HEIGHT + 4, UC_WHITE, UC_WHITE);
    UiKit_Card(x, y, CARD_WIDTH, CARD_HEIGHT, index == sScreen->cursor ? UC_CARD2 : UC_CARD, sRareColors[GetRarity(index)]);
    UiKit_Rect(x + 1, y + CARD_HEIGHT - 12, CARD_WIDTH - 2, 11, UC_DEEP);
    UiKit_Rect(x + 1, y + CARD_HEIGHT - 13, CARD_WIDTH - 2, 1, sRareColors[GetRarity(index)]);
    AppendNumber(StringCopy(str, reward->type == CODE_REWARD_MON ? sText_Level : reward->type == CODE_REWARD_MONEY ? sText_Yen : sText_Times), reward->amount);
    UiKit_TextCenter(x + CARD_WIDTH / 2, y + CARD_HEIGHT - 13, FONT_SMALL, gUiWhite, str, 25);
}

static void DrawInfo(void)
{
    u32 index = sScreen->cursor, rarity = GetRarity(index);
    const struct SecretCodeReward *reward = &gTmRaidLoot.rewards[index];
    const u8 *name, *info, *rare = TM_TEXT(sRareNames[rarity][0], sRareNames[rarity][1]);
    s32 width = GetStringWidth(FONT_SMALL_NARROW, rare, 0) + 8;

    UiKit_Rect(0, INFO_Y, DISPLAY_WIDTH, DISPLAY_HEIGHT - INFO_Y, UC_DEEP);
    UiKit_Rect(0, INFO_Y, DISPLAY_WIDTH, 1, index < sScreen->shown ? sRareColors[rarity] : UC_BORDER);
    if (index >= sScreen->shown)
        return;
    switch (reward->type)
    {
    case CODE_REWARD_MONEY:
        name = T2(sText_Money);
        info = T2(sText_MoneyInfo);
        break;
    case CODE_REWARD_MON:
        name = GetSpeciesName(reward->id);
        info = gTmRaidLoot.toPC & (1u << index) ? T2(sText_MonPC) : T2(sText_MonParty);
        break;
    default:
        name = GetItemName(reward->id);
        info = GetItemDescription(reward->id);
        break;
    }
    UiKit_Gem(6, INFO_Y + 4, 11, sRareColors[rarity], UC_WHITE);
    UiKit_TextFit(22, INFO_Y + 2, FONT_NORMAL, gUiWhite, name, 206 - width);
    UiKit_Chip(234 - width, INFO_Y + 5, width, 10, sRareColors[rarity]);
    UiKit_Text(238 - width, INFO_Y + 2, FONT_SMALL_NARROW, gUiChip, rare);
    UiKit_TextBlock(8, INFO_Y + 16, FONT_SMALL, gUiGrey, info, 226, 2, 10);
}

static u32 PageEnd(void)
{
    return min(gTmRaidLoot.count, (sScreen->page + 1) * PAGE);
}

static void Draw(void)
{
    u32 i;

    UiKit_Clear();
    DrawTitle();
    for (i = sScreen->page * PAGE; i < PageEnd(); i++)
        DrawCard(i);
    DrawInfo();
    DrawBattle();
    if (sScreen->state >= STATE_WAIT)
        UiKit_TextRight(234, 148, FONT_SMALL, gUiAccent, PageEnd() < gTmRaidLoot.count ? T2(sText_Next) : T2(sText_Close));
    UiKit_Copy();
}

// ---------------------------------------------------------------- the cards open

static void SpriteCB_Pop(struct Sprite *sprite) // an icon jumps up and falls onto its card
{
    static const s8 sHeights[] = {0, 2, 4, 4, 3, 0, -4, -8, -10, -9, -6, 0};

    if (sprite->data[1] != 0) // the card is still turning
    {
        sprite->data[1]--;
        return;
    }
    sprite->invisible = FALSE;
    if (sprite->data[0] != 0)
        sprite->data[0]--;
    sprite->y2 = sHeights[sprite->data[0]];
}

static void ShowReward(void)
{
    u32 index = sScreen->shown++, place = index % PAGE, icon;
    const struct SecretCodeReward *reward = &gTmRaidLoot.rewards[index];
    s32 x = CARD_X(place) + CARD_WIDTH / 2, y = CARD_Y(place) + 14;

    if (reward->type == CODE_REWARD_MON)
    {
        LoadMonIconPalette(reward->id);
        icon = CreateMonIconNoPersonality(reward->id, SpriteCB_Pop, x, y - 4, 0);
    }
    else
    {
        icon = AddItemIconSprite(TAG_ICON + place, TAG_ICON + place, reward->type == CODE_REWARD_MONEY ? ITEM_AMULET_COIN : reward->id);
        if (icon != MAX_SPRITES)
        {
            gSprites[icon].x = x + 4; // the picture is at the top left of the sprite
            gSprites[icon].y = y + 4;
            gSprites[icon].callback = SpriteCB_Pop;
        }
    }
    if (icon != MAX_SPRITES)
    {
        gSprites[icon].data[0] = 11;
        gSprites[icon].data[1] = FLIP_FRAMES;
        gSprites[icon].invisible = TRUE;
        gSprites[icon].oam.priority = 0;
    }
    sScreen->icons[place] = icon;
    sScreen->cursor = index;
}

static void ClearPage(void)
{
    u32 i;

    for (i = 0; i < PAGE; i++)
    {
        if (sScreen->icons[i] == MAX_SPRITES)
            continue;
        // item icons have their own tiles and colours; the tiles of Pokémon icons are not tagged
        FreeSpriteTilesByTag(TAG_ICON + i);
        FreeSpritePaletteByTag(TAG_ICON + i);
        DestroySprite(&gSprites[sScreen->icons[i]]);
        sScreen->icons[i] = MAX_SPRITES;
    }
}

// ---------------------------------------------------------------- the screen

static void Close(void)
{
    UiKit_Close();
    TRY_FREE_AND_SET_NULL(sScreen);
    SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

static void Reveal(void)
{
    bool32 all = JOY_NEW(A_BUTTON | B_BUTTON) != 0;

    if (sScreen->flip != 0)
    {
        sScreen->flip--;
        Draw();
    }

    if (sScreen->shown < PageEnd() && (all || sScreen->timer++ % FRAMES_PER_CARD == 0))
    {
        do
            ShowReward();
        while (all && sScreen->shown < PageEnd());
        sScreen->flip = all ? 0 : FLIP_FRAMES;
        switch (GetRarity(sScreen->cursor))
        {
        case RARE_VERY:
            PlaySE(SE_TM_RAID_RARE);
            RaidScreen_ShowStars(8);
            break;
        case RARE_GOOD:
            PlaySE(SE_TM_RAID_SET);
            break;
        default:
            PlaySE(SE_TM_RAID_CARD);
            break;
        }
        if (sScreen->shown >= PageEnd())
        {
            sScreen->timer = 0;
            sScreen->state = sScreen->ranked ? STATE_WAIT : STATE_RANK;
        }
        Draw(); // only once in a frame: the canvas is copied after it
    }
}

static void Choose(void)
{
    u32 first = sScreen->page * PAGE, place = sScreen->cursor - first, count = PageEnd() - first;

    if (JOY_NEW(DPAD_LEFT) && place % COLUMNS != 0)
        place--;
    else if (JOY_NEW(DPAD_RIGHT) && place % COLUMNS != COLUMNS - 1 && place + 1 < count)
        place++;
    else if (JOY_NEW(DPAD_UP) && place >= COLUMNS)
        place -= COLUMNS;
    else if (JOY_NEW(DPAD_DOWN) && place + COLUMNS < count)
        place += COLUMNS;
    else
        return;
    PlaySE(SE_TM_RAID_MOVE);
    sScreen->cursor = first + place;
    Draw();
}

static void CB2_Rewards(void)
{
    UiKit_Frame();
    RaidScreen_Spin(sScreen->state == STATE_REVEAL ? 3 : 1);

    switch (sScreen->state)
    {
    case STATE_FADE_IN:
        if (gPaletteFade.active)
            break;
        PlayFanfare(MUS_OBTAIN_ITEM);
        RaidScreen_ShowStars(10);
        sScreen->state = STATE_REVEAL;
        break;
    case STATE_REVEAL:
        Reveal();
        break;
    case STATE_RANK:
        if (sScreen->flip != 0)
        {
            sScreen->flip--;
            Draw();
        }
        if (++sScreen->timer < 20)
            break;
        if (!sScreen->ranked)
        {
            sScreen->ranked = TRUE;
            sScreen->stamp = STAMP_FRAMES;
        }
        if (--sScreen->stamp != 0)
        {
            Draw();
            break;
        }
        UiKit_Shake(12);
        sScreen->state = STATE_WAIT;
        PlaySE(SE_TM_RAID_RANK);
        RaidScreen_ShowStars(4 + 3 * GetRank());
        Draw();
        break;
    case STATE_WAIT:
        if (sScreen->flip != 0)
        {
            sScreen->flip--;
            Draw();
        }
        Choose();
        if (!JOY_NEW(A_BUTTON | B_BUTTON))
            break;
        PlaySE(SE_TM_RAID_SET);
        if (sScreen->shown < gTmRaidLoot.count)
        {
            ClearPage();
            sScreen->page++;
            sScreen->cursor = sScreen->page * PAGE;
            sScreen->timer = 0;
            sScreen->state = STATE_REVEAL;
            Draw();
        }
        else
        {
            UiKit_FadeOut();
            sScreen->state = STATE_FADE_OUT;
        }
        break;
    case STATE_FADE_OUT:
        if (!gPaletteFade.active)
            Close();
        break;
    }
}

static void CB2_OpenRewards(void)
{
    RaidScreen_Open();
    sScreen = AllocZeroed(sizeof(*sScreen));
    memset(sScreen->icons, MAX_SPRITES, sizeof(sScreen->icons));
    RaidScreen_ShowPic(gTmRaidLoot.species, gTmRaidLoot.shiny, TRUE, FALSE);
    Draw();
    UiKit_Show();
    SetMainCallback2(CB2_Rewards);
}

static void Task_OpenRewards(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(CB2_OpenRewards);
    DestroyTask(taskId);
}

// special, with waitstate: shows what Tourmaline_FinishRaid has handed out (if anything)
void Tourmaline_ShowRaidRewards(void)
{
    if (gTmBoss.raid == NULL || gTmRaidLoot.count == 0)
    {
        ContinueScriptLater();
        return;
    }
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_OpenRewards, 0x50);
}
