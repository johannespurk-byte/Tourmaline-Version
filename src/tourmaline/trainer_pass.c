#include "ui_kit.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "money.h"
#include "overworld.h"
#include "palette.h"
#include "player_custom.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "tourmaline_raid.h"
#include "tourmaline_totem.h"
#include "trainer_card.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/tourmaline_raids.h"
#include "constants/tourmaline_totems.h"

// Tourmaline: the player's own trainer card. Two pages: who they are with the badges, and what
// they have done with the party. src/trainer_card.c still shows the cards of other players.

#define TAG_BADGE   0x6B00
#define GYM_COUNT   18      // on Eternia; the game has flags for the first NUM_BADGES
#define PAGE_COUNT  2

enum { STATE_FADE_IN, STATE_INPUT, STATE_TURN, STATE_TURN_BACK, STATE_LEAVE };

struct Pass
{
    MainCallback back;
    u8 state;
    u8 page;
    u8 seconds;
    s16 width;      // half of it, while the card turns
};

static EWRAM_DATA struct Pass *sPass = NULL;

TEXT2(sText_Title, "TRAINER CARD", "TRAINERPASS");
TEXT2(sText_Deeds, "ADVENTURE", "ABENTEUER");
TEXT2(sText_Id, "ID No. ", "ID-Nr. ");
TEXT2(sText_Money, "Money", "Geld");
TEXT2(sText_Dex, "Pokédex", "Pokédex");
TEXT2(sText_Time, "Playtime", "Spielzeit");
TEXT2(sText_Mode, "Mode", "Modus");
TEXT2(sText_Badges, "Badges", "Orden");
TEXT2(sText_Normal, "Normal", "Normal");
TEXT2(sText_Hard, "Hard", "Schwer");
TEXT2(sText_Extreme, "Extreme", "Extrem");
TEXT2(sText_Help, "{A_BUTTON}{LEFT_ARROW}{RIGHT_ARROW} Turn over   {B_BUTTON} Back", "{A_BUTTON}{LEFT_ARROW}{RIGHT_ARROW} Umdrehen   {B_BUTTON} Zurück");
TEXT2(sText_Team, "Team", "Team");
TEXT2(sText_Battles, "Trainers fought", "Trainerkämpfe");
TEXT2(sText_Wild, "Wild battles", "Wilde Kämpfe");
TEXT2(sText_Caught, "Pokémon caught", "Pokémon gefangen");
TEXT2(sText_Evolved, "Evolutions", "Entwicklungen");
TEXT2(sText_Hatched, "Eggs hatched", "Eier ausgebrütet");
TEXT2(sText_Steps, "Steps", "Schritte");
TEXT2(sText_Raids, "Raids won", "Raids besiegt");
TEXT2(sText_Totems, "Totems beaten", "Totems besiegt");
static const u8 sText_Dollar[] = _("¥{STR_VAR_1}");
static const u8 sText_TimeForm[] = _("{STR_VAR_1}:{STR_VAR_2}");
static const u8 sText_Of[] = _("{STR_VAR_1}/{STR_VAR_2}");

static const u32 sBadge_Gfx[] = INCGFX_U32("graphics/tourmaline_ui/badges.png", ".4bpp.smol");
static const u16 sBadge_Pal[] = INCGFX_U16("graphics/tourmaline_ui/badges.png", ".gbapal");
static const struct CompressedSpriteSheet sBadgeSheet = {sBadge_Gfx, NUM_BADGES * 0x80, TAG_BADGE};
static const struct SpritePalette sBadgePalette = {sBadge_Pal, TAG_BADGE};
static const struct OamData sBadgeOam = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 0};

static void SpriteCB_Badge(struct Sprite *sprite) // one after the other hops
{
    s32 t = (s32)(++sprite->data[0] % 240) - sprite->data[1] * 8;

    sprite->y2 = (t >= 0 && t < 16) ? -(t < 8 ? t : 16 - t) / 2 : 0;
}

static const struct SpriteTemplate sBadgeTemplate =
{
    .tileTag = TAG_BADGE,
    .paletteTag = TAG_BADGE,
    .oam = &sBadgeOam,
    .anims = gDummySpriteAnimTable,
    .callback = SpriteCB_Badge,
};

static void Row(s32 y, const u8 *name, const u8 *value, const u8 *color) // engraved into the card
{
    UiKit_Text(98, y + 1, FONT_SMALL, gUiGrey, name);
    UiKit_TextRight(228, y, FONT_NORMAL, color, value);
    UiKit_Rect(98, y + 15, 130, 1, UC_ACCENT2);
}

// what makes a master: one star for each
static u32 CountStars(void)
{
    u32 i, raids = 0, totems = 0, badges = 0;

    for (i = 0; i < RAID_COUNT; i++)
        raids += !IS_RAID_NEST(i) && Tourmaline_IsRaidWon(i);
    for (i = 0; i < TOTEM_COUNT; i++)
        totems += Tourmaline_IsTotemBeaten(i);
    for (i = 0; i < NUM_BADGES; i++)
        badges += FlagGet(FLAG_BADGE01_GET + i);
    return (raids == NUM_FIXED_RAIDS) + (totems != 0) + (badges == NUM_BADGES) + (GetNationalPokedexCount(FLAG_GET_CAUGHT) >= 150) + (gSaveBlock2Ptr->tourmalineDifficulty == 2);
}

static void DrawStar(s32 x, s32 y, u32 color)
{
    static const u8 sRows[9][2] = {{4, 1}, {4, 1}, {3, 3}, {0, 9}, {1, 7}, {2, 5}, {2, 5}, {1, 7}, {1, 7}};
    u32 i;

    for (i = 0; i < 9; i++)
        UiKit_Rect(x + sRows[i][0], y + i, sRows[i][1], 1, color);
    UiKit_Rect(x + 4, y + 7, 1, 2, UC_DEEP);
}

static void PrintTime(void)
{
    u8 str[16], *end;

    UiKit_Rect(160, 61, 68, 15, UC_CLEAR);
    UiKit_Text(98, 62, FONT_SMALL, gUiGrey, T2(sText_Time));
    UiKit_Rect(98, 76, 130, 1, UC_ACCENT2);
    end = ConvertIntToDecimalStringN(str, gSaveBlock2Ptr->playTimeHours, STR_CONV_MODE_LEFT_ALIGN, 3);
    *end++ = CHAR_COLON;
    end = ConvertIntToDecimalStringN(end, gSaveBlock2Ptr->playTimeMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    *end++ = CHAR_COLON;
    ConvertIntToDecimalStringN(end, gSaveBlock2Ptr->playTimeSeconds, STR_CONV_MODE_LEADING_ZEROS, 2);
    UiKit_TextRight(228, 61, FONT_NORMAL, gUiWhite, str);
    sPass->seconds = gSaveBlock2Ptr->playTimeSeconds;
}

static void DrawPerson(void)
{
    u32 i, badges = 0, difficulty = gSaveBlock2Ptr->tourmalineDifficulty;
    u8 id[20], str[20];

    ConvertIntToDecimalStringN(StringCopy(id, T2(sText_Id)), (gSaveBlock2Ptr->playerTrainerId[1] << 8) | gSaveBlock2Ptr->playerTrainerId[0], STR_CONV_MODE_LEADING_ZEROS, 5);
    UiKit_Header(T2(sText_Title), id);

    // a photo in a silver frame
    UiKit_Card(13, 27, 76, 72, UC_CARD, UC_WHITE);
    UiKit_Rect(16, 30, 70, 52, UC_ACCENT2);
    for (i = 0; i < 7; i++) // light falls in
        UiKit_Rect(20 + i * 9, 30, 4, 52 - i * 6, UC_FREE);
    UiKit_PlayerPic(51, 54);
    UiKit_Rect(14, 82, 74, 16, UC_DEEP);
    UiKit_TextCenter(51, 82, FONT_NORMAL, gUiWhite, gSaveBlock2Ptr->playerName, 70);

    ConvertIntToDecimalStringN(gStringVar1, GetMoney(&gSaveBlock1Ptr->money), STR_CONV_MODE_LEFT_ALIGN, 7);
    StringExpandPlaceholders(str, sText_Dollar);
    Row(25, T2(sText_Money), str, gUiGold);
    ConvertIntToDecimalStringN(str, GetNationalPokedexCount(FLAG_GET_CAUGHT), STR_CONV_MODE_LEFT_ALIGN, 4);
    Row(43, T2(sText_Dex), str, gUiAccent);
    PrintTime();
    Row(79, T2(sText_Mode), difficulty == 0 ? T2(sText_Normal) : difficulty == 1 ? T2(sText_Hard) : T2(sText_Extreme),
        difficulty == 0 ? gUiGreen : difficulty == 1 ? gUiGold : gUiRed);

    // the badges: a setting for each gym of Eternia
    UiKit_Card(13, 102, 215, 38, UC_DEEP, UC_BORDER);
    for (i = 0; i < 5; i++)
        DrawStar(94 + i * 11, 11, i < CountStars() ? UC_GOLD : UC_CARD2);
    LoadCompressedSpriteSheetUsingHeap(&sBadgeSheet);
    LoadSpritePalette(&sBadgePalette);
    for (i = 0; i < GYM_COUNT; i++)
    {
        s32 x = 53 + (i % 9) * 19, y = 103 + (i / 9) * 18;

        if (i < NUM_BADGES && FlagGet(FLAG_BADGE01_GET + i))
        {
            u32 sprite = CreateSprite(&sBadgeTemplate, x + 9, y + 9, 1);

            badges++;
            UiKit_Gem(x, y, 18, UC_CARD2, UC_ACCENT);
            if (sprite != MAX_SPRITES)
            {
                gSprites[sprite].oam.tileNum += i * 4;
                gSprites[sprite].data[1] = i;
            }
        }
        else
        {
            UiKit_Gem(x + 2, y + 2, 14, UC_DEEP, UC_BORDER);
        }
    }
    UiKit_TextCenter(33, 105, FONT_SMALL, gUiGrey, T2(sText_Badges), 36);
    ConvertIntToDecimalStringN(gStringVar1, badges, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, GYM_COUNT, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(str, sText_Of);
    UiKit_TextCenter(33, 119, FONT_NORMAL, gUiGold, str, 40);
}

static void Deed(u32 place, const u8 *name, u32 value, u32 max)
{
    s32 x = 12 + place % 2 * 110, y = 26 + place / 2 * 19;
    u8 str[20];

    UiKit_Rect(x + 2, y + 16, 104, 1, UC_ACCENT2);
    ConvertIntToDecimalStringN(gStringVar1, value, STR_CONV_MODE_LEFT_ALIGN, 7);
    ConvertIntToDecimalStringN(gStringVar2, max, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(str, max != 0 ? sText_Of : gText_StrVar1);
    UiKit_TextRight(x + 105, y + 1, FONT_NORMAL, max != 0 && value == max ? gUiGold : gUiAccent, str);
    UiKit_TextFit(x + 3, y + 3, FONT_SMALL, gUiGrey, name, 98 - GetStringWidth(FONT_NORMAL, str, 0));
}

static void DrawDeeds(void)
{
    u32 i, raids = 0, totems = 0;

    for (i = 0; i < RAID_COUNT; i++)
        raids += !IS_RAID_NEST(i) && Tourmaline_IsRaidWon(i);
    for (i = 0; i < TOTEM_COUNT; i++)
        totems += Tourmaline_IsTotemBeaten(i);

    UiKit_Header(T2(sText_Deeds), gSaveBlock2Ptr->playerName);
    Deed(0, T2(sText_Raids), raids, NUM_FIXED_RAIDS);
    Deed(1, T2(sText_Totems), totems, TOTEM_COUNT);
    Deed(2, T2(sText_Battles), GetGameStat(GAME_STAT_TRAINER_BATTLES), 0);
    Deed(3, T2(sText_Wild), GetGameStat(GAME_STAT_WILD_BATTLES), 0);
    Deed(4, T2(sText_Caught), GetGameStat(GAME_STAT_POKEMON_CAPTURES), 0);
    Deed(5, T2(sText_Evolved), GetGameStat(GAME_STAT_EVOLVED_POKEMON), 0);
    Deed(6, T2(sText_Hatched), GetGameStat(GAME_STAT_HATCHED_EGGS), 0);
    Deed(7, T2(sText_Steps), GetGameStat(GAME_STAT_STEPS), 0);

    UiKit_Card(13, 104, 215, 36, UC_DEEP, UC_BORDER);
    LoadMonIconPalettes();
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

        UiKit_Gem(18 + i * 35, 107, 30, UC_CARD2, UC_ACCENT2);
        if (species == SPECIES_NONE)
            continue;
        CreateMonIcon(species, SpriteCB_MonIcon, 33 + i * 35, 117, 1, GetMonData(mon, MON_DATA_PERSONALITY));
    }
}

static void DrawPage(void)
{
    UiKit_Clear();
    UiKit_Footer(T2(sText_Help));
    if (sPass->page == 0)
        DrawPerson();
    else
        DrawDeeds();
}

static void SetCardWidth(s32 half)
{
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(120 - half, 120 + half));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(0, DISPLAY_HEIGHT));
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_ALL);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    if (half < 120)
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
    else
        ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
}

static void CB2_Pass(void)
{
    UiKit_Frame();
    switch (sPass->state)
    {
    case STATE_FADE_IN:
        if (!gPaletteFade.active)
            sPass->state = STATE_INPUT;
        break;
    case STATE_INPUT:
        if (sPass->page == 0 && sPass->seconds != gSaveBlock2Ptr->playTimeSeconds)
        {
            PrintTime();
            UiKit_Copy();
        }
        if (JOY_NEW(A_BUTTON | DPAD_LEFT | DPAD_RIGHT | L_BUTTON | R_BUTTON))
        {
            PlaySE(SE_RG_CARD_FLIP);
            sPass->width = 120;
            sPass->state = STATE_TURN;
        }
        else if (JOY_NEW(B_BUTTON | START_BUTTON))
        {
            PlaySE(SE_SELECT);
            UiKit_FadeOut();
            sPass->state = STATE_LEAVE;
        }
        break;
    case STATE_TURN:
        sPass->width -= 20;
        SetCardWidth(sPass->width);
        if (sPass->width > 0)
            break;
        sPass->page = (sPass->page + 1) % PAGE_COUNT;
        UiKit_ResetSprites();
        DrawPage();
        UiKit_Copy();
        sPass->state = STATE_TURN_BACK;
        break;
    case STATE_TURN_BACK:
        sPass->width += 20;
        SetCardWidth(sPass->width);
        if (sPass->width >= 120)
            sPass->state = STATE_INPUT;
        break;
    case STATE_LEAVE:
        if (!gPaletteFade.active)
        {
            MainCallback back = sPass->back;

            UiKit_Close();
            Free(sPass);
            sPass = NULL;
            SetMainCallback2(back);
        }
        break;
    }
}

static void CB2_OpenPass(void)
{
    UiKit_SetArt(&gUiArt_Pass);
    UiKit_Open(&gUiTheme_Plum);
    UiKit_SetColor(UC_FREE, RGB(28, 16, 24));
    DrawPage();
    UiKit_Show();
    SetMainCallback2(CB2_Pass);
}

void Tourmaline_ShowTrainerPass(MainCallback back)
{
    sPass = AllocZeroed(sizeof(*sPass));
    sPass->back = back;
    SetMainCallback2(CB2_OpenPass);
}
