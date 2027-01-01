#include "ui_kit.h"
#include "battle.h"
#include "battle_main.h"
#include "event_data.h"
#include "item.h"
#include "m4a.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "move.h"
#include "naming_screen.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "region_map.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "tourmaline_names.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/party_menu.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Tourmaline: the summary of a Pokémon ("Bericht"). Three pages: profile, stats and moves, in the
// colour of its type. Outside of battles its nickname, nature, ability and moves can be changed
// right here. src/pokemon_summary_screen.c calls it (everything but the BXPY mode).

#define MAX_PICKS   200
#define PICK_ROWS   5
#define MOVE_NEW    MAX_MON_MOVES   // the fifth row, when a move has to go

enum { PAGE_PROFILE, PAGE_STATS, PAGE_MOVES, PAGE_COUNT };
enum { ROW_NAME, ROW_NATURE, ROW_ABILITY, ROW_COUNT };
enum { STATE_FADE_IN, STATE_LOOK, STATE_EDIT, STATE_MOVE, STATE_SWAP, STATE_PICK, STATE_REPLACE, STATE_LEAVE, STATE_NAMING };

struct Report
{
    MainCallback back;
    void *mons;
    u8 mode;
    bool8 inBox;
    bool8 locked;                   // nothing can be changed
    bool8 keepTasks;
    u8 state;
    u8 next;                        // state after the fade-in
    u8 page;
    u8 index;
    u8 last;
    u8 row;                         // what is being changed on the profile
    u8 slot;                        // the chosen move
    u8 from;                        // the move that is being swapped
    u16 newMove;
    u16 pick;
    u16 pickTop;
    u16 pickCount;
    u16 picks[MAX_PICKS];
    u8 pickLevels[MAX_PICKS];       // 0 = egg move, 255 = TM
    u8 name[POKEMON_NAME_LENGTH + 1];
    struct UiTheme theme;
    struct Pokemon mon;             // a copy of the one that is shown
};

static EWRAM_DATA struct Report *sReport = NULL;

TEXT2(sText_Profile, "PROFILE", "PROFIL");
TEXT2(sText_Stats, "STATS", "WERTE");
TEXT2(sText_Moves, "MOVES", "ATTACKEN");
TEXT2(sText_HelpLook, "{A_BUTTON} Change  {LEFT_ARROW}{RIGHT_ARROW} Page  {UP_ARROW}{DOWN_ARROW} Pokémon  {B_BUTTON} Back", "{A_BUTTON} Ändern  {LEFT_ARROW}{RIGHT_ARROW} Seite  {UP_ARROW}{DOWN_ARROW} Pokémon  {B_BUTTON} Zurück");
TEXT2(sText_HelpLocked, "{LEFT_ARROW}{RIGHT_ARROW} Page  {UP_ARROW}{DOWN_ARROW} Pokémon  {B_BUTTON} Back", "{LEFT_ARROW}{RIGHT_ARROW} Seite  {UP_ARROW}{DOWN_ARROW} Pokémon  {B_BUTTON} Zurück");
TEXT2(sText_HelpDetails, "{A_BUTTON} Details  {LEFT_ARROW}{RIGHT_ARROW} Page  {UP_ARROW}{DOWN_ARROW} Pokémon  {B_BUTTON} Back", "{A_BUTTON} Details  {LEFT_ARROW}{RIGHT_ARROW} Seite  {UP_ARROW}{DOWN_ARROW} Pokémon  {B_BUTTON} Zurück");
TEXT2(sText_HelpName, "{A_BUTTON} New nickname  {UP_ARROW}{DOWN_ARROW} Choose  {B_BUTTON} Done", "{A_BUTTON} Neuer Spitzname  {UP_ARROW}{DOWN_ARROW} Wählen  {B_BUTTON} Fertig");
TEXT2(sText_HelpChange, "{LEFT_ARROW}{RIGHT_ARROW} Change  {UP_ARROW}{DOWN_ARROW} Choose  {B_BUTTON} Done", "{LEFT_ARROW}{RIGHT_ARROW} Ändern  {UP_ARROW}{DOWN_ARROW} Wählen  {B_BUTTON} Fertig");
TEXT2(sText_HelpMove, "{A_BUTTON} New move  {SELECT_BUTTON} Swap places  {B_BUTTON} Done", "{A_BUTTON} Neue Attacke  {SELECT_BUTTON} Platz tauschen  {B_BUTTON} Fertig");
TEXT2(sText_HelpMoveLocked, "{UP_ARROW}{DOWN_ARROW} Choose  {B_BUTTON} Done", "{UP_ARROW}{DOWN_ARROW} Wählen  {B_BUTTON} Fertig");
TEXT2(sText_HelpSwap, "{UP_ARROW}{DOWN_ARROW} Swap with?  {A_BUTTON} Swap  {B_BUTTON} Never mind", "{UP_ARROW}{DOWN_ARROW} Womit tauschen?  {A_BUTTON} Tauschen  {B_BUTTON} Doch nicht");
TEXT2(sText_HelpPick, "{UP_ARROW}{DOWN_ARROW}{LEFT_ARROW}{RIGHT_ARROW} Choose  {A_BUTTON} Learn  {B_BUTTON} Never mind", "{UP_ARROW}{DOWN_ARROW}{LEFT_ARROW}{RIGHT_ARROW} Wählen  {A_BUTTON} Lernen  {B_BUTTON} Doch nicht");
TEXT2(sText_HelpReplace, "{A_BUTTON} Forget this one  {B_BUTTON} Keep all", "{A_BUTTON} Diese vergessen  {B_BUTTON} Alle behalten");
TEXT2(sText_Name, "Name", "Name");
TEXT2(sText_Item, "Item", "Item");
TEXT2(sText_NoItem, "none", "keins");
TEXT2(sText_Nature, "Nature", "Wesen");
TEXT2(sText_Ability, "Ability", "Fähigkeit");
TEXT2(sText_Level, "Lv. ", "Lv. ");
TEXT2(sText_Exp, "Exp.", "EP");
TEXT2(sText_ToNext, "Next level: ", "Bis Lv.-Up: ");
TEXT2(sText_Iv, "IV", "DV");
TEXT2(sText_Ev, "EV", "FP");
TEXT2(sText_Value, "Stat", "Wert");
TEXT2(sText_EvTotal, "EVs: ", "FP gesamt: ");
TEXT2(sText_Friend, "Friendship: ", "Freundschaft: ");
TEXT2(sText_Neutral, "no change", "neutral");
TEXT2(sText_Power, "Power", "Stärke");
TEXT2(sText_Accuracy, "Accuracy", "Genau.");
TEXT2(sText_Pp, "PP", "AP");
TEXT2(sText_PickFor, "Instead of ", "Statt ");
TEXT2(sText_PickNew, "New move", "Neue Attacke");
TEXT2(sText_NoPicks, "There is nothing it could learn.", "Es gibt nichts, was es lernen könnte.");
TEXT2(sText_Egg, "Egg", "Ei");
TEXT2(sText_EggSoon, "It moves around inside.\nIt will hatch soon!", "Es bewegt sich schon.\nBald schlüpft es!");
TEXT2(sText_EggLater, "It will take some time\nuntil it hatches.", "Bis es schlüpft, dauert\nes noch eine Weile.");
TEXT2(sText_EggLong, "What is inside?\nIt will take a long time.", "Was da wohl drin ist?\nEs dauert noch lange.");
TEXT2(sText_Met, "Met at Lv. ", "Getroffen auf Lv. ");
TEXT2(sText_Hatched, "Hatched: ", "Geschlüpft: ");
TEXT2(sText_Colon, ": ", ": ");
TEXT2(sText_Trainer, "Trainer: ", "Trainer: ");
TEXT2(sText_New, "NEW", "NEU");
static const u8 sText_Dash[] = _("-");
static const u8 sText_Slash[] = _("/");
static const u8 sText_Up[] = _("+");
static const u8 sText_Down[] = _("  -");
static const u8 sText_ArrowL[] = _("{LEFT_ARROW}");
static const u8 sText_ArrowR[] = _("{RIGHT_ARROW}");
static const u8 sText_Male[] = _("♂");
static const u8 sText_Female[] = _("♀");

static const u8 *const sStatNames[NUM_STATS][2] =
{
    [STAT_HP]    = { COMPOUND_STRING("HP"), COMPOUND_STRING("KP") },
    [STAT_ATK]   = { COMPOUND_STRING("Attack"), COMPOUND_STRING("Angriff") },
    [STAT_DEF]   = { COMPOUND_STRING("Defense"), COMPOUND_STRING("Verteid.") },
    [STAT_SPEED] = { COMPOUND_STRING("Speed"), COMPOUND_STRING("Initiative") },
    [STAT_SPATK] = { COMPOUND_STRING("Sp. Atk"), COMPOUND_STRING("Sp.-Ang.") },
    [STAT_SPDEF] = { COMPOUND_STRING("Sp. Def"), COMPOUND_STRING("Sp.-Vert.") },
};
static const u8 sStatOrder[NUM_STATS] = {STAT_HP, STAT_ATK, STAT_DEF, STAT_SPATK, STAT_SPDEF, STAT_SPEED};

static const struct { u32 status; const u8 *en, *de; u8 color; } sStatus[] =
{
    {STATUS1_SLEEP,     COMPOUND_STRING("SLP"), COMPOUND_STRING("SLF"), UC_GREY},
    {STATUS1_PSN_ANY,   COMPOUND_STRING("PSN"), COMPOUND_STRING("GIF"), UC_PINK},
    {STATUS1_BURN,      COMPOUND_STRING("BRN"), COMPOUND_STRING("BRT"), UC_RED},
    {STATUS1_FREEZE,    COMPOUND_STRING("FRZ"), COMPOUND_STRING("GFR"), UC_BLUE},
    {STATUS1_FROSTBITE, COMPOUND_STRING("FRB"), COMPOUND_STRING("FRB"), UC_BLUE},
    {STATUS1_PARALYSIS, COMPOUND_STRING("PAR"), COMPOUND_STRING("PAR"), UC_GOLD},
};

// ---------------------------------------------------------------- the Pokémon

static struct BoxPokemon *Box(u32 index)
{
    if (sReport->inBox)
        return &((struct BoxPokemon *)sReport->mons)[index];
    return &((struct Pokemon *)sReport->mons)[index].box;
}

static void ReadMon(void)
{
    if (sReport->inBox)
        BoxMonToMon(Box(sReport->index), &sReport->mon);
    else
        sReport->mon = ((struct Pokemon *)sReport->mons)[sReport->index];
    UiKit_TypeTheme(&sReport->theme, GetSpeciesType(GetMonData(&sReport->mon, MON_DATA_SPECIES), 0));
}

static u32 Get(u32 field)
{
    return GetMonData(&sReport->mon, field);
}

static bool32 IsEgg(void)
{
    return Get(MON_DATA_IS_EGG);
}

// writes one value into the real Pokémon; what it has lost of its HP stays lost
static void Set(u32 field, const void *value)
{
    SetBoxMonData(Box(sReport->index), field, value);
    if (!sReport->inBox)
    {
        struct Pokemon *mon = &((struct Pokemon *)sReport->mons)[sReport->index];
        u32 hp = GetMonData(mon, MON_DATA_HP), lost = GetMonData(mon, MON_DATA_MAX_HP) - hp;

        CalculateMonStats(mon);
        if (hp != 0)
        {
            hp = GetMonData(mon, MON_DATA_MAX_HP);
            hp = hp > lost ? hp - lost : 1;
        }
        SetMonData(mon, MON_DATA_HP, &hp);
    }
    ReadMon();
}

static u32 CountMoves(void)
{
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (Get(MON_DATA_MOVE1 + i) == MOVE_NONE)
            break;
    }
    return i;
}

static void SetMove(u32 slot, u32 move)
{
    RemoveBoxMonPPBonus(Box(sReport->index), slot);
    SetBoxMonMoveSlot(Box(sReport->index), move, slot);
    ReadMon();
}

static void SwapMoves(u32 a, u32 b)
{
    u32 moveA = Get(MON_DATA_MOVE1 + a), moveB = Get(MON_DATA_MOVE1 + b), ppA = Get(MON_DATA_PP1 + a), ppB = Get(MON_DATA_PP1 + b);
    u32 bonuses = Get(MON_DATA_PP_BONUSES);
    u32 bonusA = (bonuses >> (a * 2)) & 3, bonusB = (bonuses >> (b * 2)) & 3;
    u8 all;
    struct BoxPokemon *box = Box(sReport->index);

    bonuses &= ~((3 << (a * 2)) | (3 << (b * 2)));
    all = bonuses | (bonusB << (a * 2)) | (bonusA << (b * 2));
    SetBoxMonData(box, MON_DATA_MOVE1 + a, &moveB);
    SetBoxMonData(box, MON_DATA_MOVE1 + b, &moveA);
    SetBoxMonData(box, MON_DATA_PP1 + a, &ppB);
    SetBoxMonData(box, MON_DATA_PP1 + b, &ppA);
    SetBoxMonData(box, MON_DATA_PP_BONUSES, &all);
    ReadMon();
}

// ---------------------------------------------------------------- what it could learn

static void AddPick(u32 move, u32 level)
{
    u32 i;

    if (move == MOVE_NONE || sReport->pickCount >= MAX_PICKS)
        return;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (Get(MON_DATA_MOVE1 + i) == move)
            return;
    }
    for (i = 0; i < sReport->pickCount; i++)
    {
        if (sReport->picks[i] == move)
            return;
    }
    sReport->picks[sReport->pickCount] = move;
    sReport->pickLevels[sReport->pickCount++] = level;
}

// moves of its level (also from the forms before), TMs in the bag and egg moves
static void FindPicks(void)
{
    enum Species species = Get(MON_DATA_SPECIES), first = species;
    u32 i, level = Get(MON_DATA_LEVEL);
    const u16 *eggMoves;

    sReport->pickCount = sReport->pick = sReport->pickTop = 0;
    for (; first != SPECIES_NONE; first = GetSpeciesPreEvolution(first))
    {
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(first);

        for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        {
            if (learnset[i].level <= level)
                AddPick(learnset[i].move, max(1, learnset[i].level));
        }
    }
    for (i = 1; i <= NUM_ALL_MACHINES; i++)
    {
        if (CheckBagHasItem(GetTMHMItemId(i), 1) && CanLearnTeachableMove(species, GetTMHMMoveId(i)))
            AddPick(GetTMHMMoveId(i), 255);
    }
    for (first = species; GetSpeciesPreEvolution(first) != SPECIES_NONE; )
        first = GetSpeciesPreEvolution(first);
    eggMoves = GetSpeciesEggMoves(first);
    for (i = 0; eggMoves[i] != MOVE_UNAVAILABLE; i++)
        AddPick(eggMoves[i], 0);
}

// ---------------------------------------------------------------- the pages

static u8 *Number(u8 *end, u32 number)
{
    return ConvertIntToDecimalStringN(end, number, STR_CONV_MODE_LEFT_ALIGN, 7);
}

static void DrawFrame(void)
{
    const u8 *tabs[PAGE_COUNT] = {T2(sText_Profile), T2(sText_Stats), T2(sText_Moves)};
    u8 str[24];
    u32 i;

    UiKit_ResetSprites();
    UiKit_Clear();
    if (IsEgg())
    {
        UiKit_Header(T2(sText_Egg), NULL);
        return;
    }
    GetMonData(&sReport->mon, MON_DATA_NICKNAME, str);
    StringGet_Nickname(str);
    UiKit_Header(str, NULL);
    for (i = 0; i < PAGE_COUNT; i++)
    {
        UiKit_Chip(94 + i * 48, 3, 46, 12, i == sReport->page ? UC_ACCENT : UC_CARD);
        UiKit_TextCenter(117 + i * 48, 2, FONT_SMALL, i == sReport->page ? gUiDark : gUiGrey, tabs[i], 42);
    }
}

static void DrawPicCard(void)
{
    enum Species species = Get(MON_DATA_SPECIES);
    u32 status = Get(MON_DATA_STATUS), gender = GetMonGender(&sReport->mon), i;
    u32 hp = Get(MON_DATA_HP), maxHp = Get(MON_DATA_MAX_HP);
    u8 str[24], *end;

    UiKit_Card(5, 22, 86, 100, UC_CARD, UC_ACCENT);
    UiKit_Gem(11, 25, 74, UC_CARD2, UC_ACCENT2);
    UiKit_MonPic(species, Get(MON_DATA_IS_SHINY), Get(MON_DATA_PERSONALITY), 48, 62);
    Number(StringCopy(str, T2(sText_Level)), Get(MON_DATA_LEVEL));
    UiKit_Text(12, 95, FONT_NORMAL, gUiWhite, str);
    if (gender != MON_GENDERLESS)
        UiKit_TextRight(84, 95, FONT_NORMAL, gender == MON_MALE ? gUiBlue : gUiPink, gender == MON_MALE ? sText_Male : sText_Female);
    if (Get(MON_DATA_IS_SHINY))
    {
        UiKit_Gem(77, 26, 10, UC_GOLD, UC_WHITE);
    }
    if (!sReport->inBox)
    {
        UiKit_Bar(12, 112, 72, 6, hp, maxHp, hp * 5 <= maxHp ? UC_RED : hp * 2 <= maxHp ? UC_GOLD : UC_GREEN);
        end = StringCopy(Number(str, hp), sText_Slash);
        Number(end, maxHp);
        for (i = 0; i < ARRAY_COUNT(sStatus); i++)
        {
            if (status & sStatus[i].status)
            {
                UiKit_Chip(9, 26, 24, 11, sStatus[i].color);
                UiKit_TextCenter(21, 25, FONT_SMALL, gUiWhite, TM_TEXT(sStatus[i].en, sStatus[i].de), 22);
                break;
            }
        }
    }
}

static void ProfileRow(u32 place, bool32 chosen, bool32 arrows, const u8 *name, const u8 *value, const u8 *color)
{
    s32 y = 22 + place * 20;

    UiKit_Card(95, y, 140, 19, chosen ? UC_ACCENT2 : UC_CARD, chosen ? UC_ACCENT : UC_CARD2);
    UiKit_TextFit(101, y + 3, FONT_SMALL, chosen ? gUiWhite : gUiGrey, name, 40);
    if (chosen && arrows)
    {
        UiKit_Text(143, y + 3, FONT_SMALL, gUiGold, sText_ArrowL);
        UiKit_Text(223, y + 3, FONT_SMALL, gUiGold, sText_ArrowR);
        UiKit_TextCenter(188, y + 2, FONT_NORMAL, color, value, 66);
    }
    else
    {
        u32 font = GetFontIdToFit(value, FONT_NORMAL, 0, 84);

        UiKit_TextRight(229, y + 2, font, color, value);
    }
}

static void DrawProfile(void)
{
    enum Species species = Get(MON_DATA_SPECIES);
    enum Type type1 = GetSpeciesType(species, 0), type2 = GetSpeciesType(species, 1);
    enum Ability ability = GetMonAbility(&sReport->mon);
    enum Item item = Get(MON_DATA_HELD_ITEM);
    const struct NatureInfo *nature = &gNaturesInfo[Get(MON_DATA_HIDDEN_NATURE)];
    bool32 edit = sReport->state == STATE_EDIT;
    u32 place = Get(MON_DATA_MET_LOCATION), level = Get(MON_DATA_MET_LEVEL);
    u8 str[80], *end;

    DrawPicCard();
    // the name of its kind; the header shows the nickname
    ProfileRow(0, edit && sReport->row == ROW_NAME, FALSE, T2(sText_Name), GetSpeciesName(species), gUiWhite);
    UiKit_Card(95, 42, 140, 19, UC_CARD, UC_CARD2);
    UiKit_TypeIcon(type1, 118, 51);
    if (type1 != type2)
        UiKit_TypeIcon(type2, 153, 51);
    if (Get(MON_DATA_POKEBALL) != 0)
        UiKit_Ball(219, 47);
    ProfileRow(2, FALSE, FALSE, T2(sText_Item), item == ITEM_NONE ? T2(sText_NoItem) : GetItemName(item), item == ITEM_NONE ? gUiGrey : gUiGold);
    ProfileRow(3, edit && sReport->row == ROW_NATURE, TRUE, T2(sText_Nature), nature->name, gUiWhite);
    ProfileRow(4, edit && sReport->row == ROW_ABILITY, TRUE, T2(sText_Ability), GetAbilityName(ability), gUiWhite);

    UiKit_Card(5, 124, 230, 22, UC_CARD, UC_BORDER);
    if (edit && sReport->row == ROW_NATURE)
    {
        if (nature->statUp == nature->statDown)
        {
            UiKit_Text(12, 128, FONT_SMALL, gUiGrey, T2(sText_Neutral));
        }
        else
        {
            StringCopy(StringCopy(str, sText_Up), TM_TEXT(sStatNames[nature->statUp][0], sStatNames[nature->statUp][1]));
            UiKit_Text(12, 128, FONT_SMALL, gUiGreen, str);
            StringCopy(StringCopy(str, sText_Down), TM_TEXT(sStatNames[nature->statDown][0], sStatNames[nature->statDown][1]));
            UiKit_Text(90, 128, FONT_SMALL, gUiRed, str);
        }
    }
    else if (!edit || sReport->row == ROW_ABILITY)
    {
        UiKit_TextBlock(12, 123, FONT_SMALL_NARROW, gUiWhite, GetAbilityDescription(ability), 216, 2, 10);
    }
    else
    {
        if (level == 0)
            end = StringCopy(str, T2(sText_Hatched));
        else
            end = StringCopy(Number(StringCopy(str, T2(sText_Met)), level), T2(sText_Colon));
        if (place < MAPSEC_NONE)
            GetMapNameGeneric(end, place);
        else
            StringCopy(end, sText_Dash);
        UiKit_TextFit(12, 123, FONT_SMALL, gUiWhite, str, 216);
        GetMonData(&sReport->mon, MON_DATA_OT_NAME, StringCopy(str, T2(sText_Trainer)));
        UiKit_TextFit(12, 133, FONT_SMALL, gUiGrey, str, 216);
    }
}

static void DrawEgg(void)
{
    u32 cycles = Get(MON_DATA_FRIENDSHIP);

    UiKit_Footer(T2(sText_HelpLocked));
    UiKit_Card(70, 24, 100, 80, UC_CARD, UC_ACCENT);
    UiKit_Gem(82, 25, 76, UC_CARD2, UC_ACCENT2);
    UiKit_MonPic(SPECIES_EGG, FALSE, 0, 120, 64);
    UiKit_Card(30, 108, 180, 36, UC_CARD, UC_BORDER);
    UiKit_Text(42, 111, FONT_NORMAL, gUiWhite, cycles <= 5 ? T2(sText_EggSoon) : cycles <= 20 ? T2(sText_EggLater) : T2(sText_EggLong));
}

static void DrawStats(void)
{
    static const u8 sFields[NUM_STATS] = {MON_DATA_MAX_HP, MON_DATA_ATK, MON_DATA_DEF, MON_DATA_SPATK, MON_DATA_SPDEF, MON_DATA_SPEED};
    enum Species species = Get(MON_DATA_SPECIES);
    const struct NatureInfo *nature = &gNaturesInfo[Get(MON_DATA_HIDDEN_NATURE)];
    u32 i, level = Get(MON_DATA_LEVEL), exp = Get(MON_DATA_EXP), total = 0, most = 1;
    const u32 *table = gExperienceTables[gSpeciesInfo[species].growthRate];
    u8 str[32];

    for (i = 0; i < NUM_STATS; i++)
        most = max(most, Get(sFields[i]));
    UiKit_Card(5, 22, 230, 97, UC_CARD, UC_ACCENT);
    UiKit_TextRight(104, 22, FONT_SMALL, gUiGrey, T2(sText_Value));
    UiKit_TextRight(202, 22, FONT_SMALL, gUiGrey, T2(sText_Iv));
    UiKit_TextRight(228, 22, FONT_SMALL, gUiGrey, T2(sText_Ev));
    for (i = 0; i < NUM_STATS; i++)
    {
        u32 stat = sStatOrder[i], value = Get(sFields[i]), iv = Get(MON_DATA_HP_IV + stat), ev = Get(MON_DATA_HP_EV + stat);
        s32 y = 33 + i * 14;
        bool32 up = nature->statUp != nature->statDown && nature->statUp == stat, down = nature->statUp != nature->statDown && nature->statDown == stat;

        total += ev;
        if (i % 2 == 0)
            UiKit_Rect(7, y + 1, 226, 14, UC_CARD2);
        UiKit_TextFit(13, y + 1, FONT_SMALL, up ? gUiGreen : down ? gUiRed : gUiGrey, TM_TEXT(sStatNames[stat][0], sStatNames[stat][1]), 58);
        UiKit_Number(104, y, FONT_NORMAL, gUiWhite, value);
        UiKit_Bar(110, y + 5, 70, 6, value, most, up ? UC_GREEN : down ? UC_RED : UC_ACCENT);
        UiKit_Number(202, y + 1, FONT_SMALL, iv == MAX_PER_STAT_IVS ? gUiGold : gUiWhite, iv);
        UiKit_Number(228, y + 1, FONT_SMALL, ev >= MAX_PER_STAT_EVS ? gUiGold : gUiWhite, ev);
    }

    UiKit_Card(5, 121, 230, 25, UC_CARD, UC_BORDER);
    UiKit_Text(12, 121, FONT_SMALL, gUiGrey, T2(sText_Exp));
    if (level < MAX_LEVEL)
    {
        UiKit_Bar(30, 126, 88, 6, exp - table[level], table[level + 1] - table[level], UC_BLUE);
        Number(StringCopy(str, T2(sText_ToNext)), table[level + 1] - exp);
        UiKit_TextRight(228, 121, FONT_SMALL, gUiWhite, str);
    }
    StringCopy(Number(StringCopy(str, T2(sText_EvTotal)), total), sText_Slash);
    Number(str + StringLength(str), MAX_TOTAL_EVS);
    UiKit_Text(12, 133, FONT_SMALL, gUiGrey, str);
    Number(StringCopy(str, T2(sText_Friend)), Get(MON_DATA_FRIENDSHIP));
    UiKit_TextRight(228, 133, FONT_SMALL, gUiPink, str);
}

static void MoveRow(s32 y, u32 move, bool32 chosen, bool32 marked, const u8 *right, const u8 *rightColor)
{
    u32 category = GetMoveCategory(move);

    UiKit_Card(5, y, 226, 17, chosen ? UC_ACCENT2 : UC_CARD, marked ? UC_GOLD : chosen ? UC_ACCENT : UC_CARD2);
    if (move == MOVE_NONE)
    {
        UiKit_TextCenter(118, y + 1, FONT_NORMAL, gUiGrey, sText_Dash, 80);
        return;
    }
    UiKit_TypeIcon(GetMoveType(move), 28, y + 8);
    UiKit_Gem(48, y + 4, 9, category == DAMAGE_CATEGORY_PHYSICAL ? UC_RED : category == DAMAGE_CATEGORY_SPECIAL ? UC_BLUE : UC_GREY, UC_DEEP);
    UiKit_TextFit(62, y + 1, FONT_NORMAL, gUiWhite, GetMoveName(move), 112);
    UiKit_TextRight(225, y + 2, FONT_SMALL, rightColor, right);
}

static void DrawMoveDetails(s32 y, u32 move)
{
    u8 str[8];

    UiKit_Card(5, y, 230, 146 - y, UC_CARD, UC_BORDER);
    if (move == MOVE_NONE)
        return;
    UiKit_Text(12, y + 1, FONT_SMALL, gUiGrey, T2(sText_Power));
    UiKit_TextRight(66, y + 1, FONT_SMALL, gUiWhite, GetMovePower(move) > 1 ? (Number(str, GetMovePower(move)), str) : sText_Dash);
    UiKit_Text(12, y + 12, FONT_SMALL, gUiGrey, T2(sText_Accuracy));
    UiKit_TextRight(66, y + 12, FONT_SMALL, gUiWhite, GetMoveAccuracy(move) != 0 ? (Number(str, GetMoveAccuracy(move)), str) : sText_Dash);
    if (y < 116)
    {
        UiKit_Text(12, y + 23, FONT_SMALL, gUiGrey, T2(sText_Pp));
        UiKit_Number(66, y + 23, FONT_SMALL, gUiWhite, GetMovePP(move));
    }
    UiKit_Rect(71, y + 4, 1, 146 - y - 8, UC_BORDER);
    UiKit_TextBlock(77, y + 1, FONT_SMALL_NARROW, gUiWhite, GetMoveDescription(move), 152, y < 116 ? 4 : 2, y < 116 ? 10 : 11);
}

static void DrawPicker(void)
{
    u32 i;
    u8 str[24];
    u32 old = Get(MON_DATA_MOVE1 + sReport->slot);

    if (old != MOVE_NONE)
        StringCopy(StringCopy(str, T2(sText_PickFor)), GetMoveName(old));
    UiKit_Rect(0, 0, 240, 17, UC_DEEP);
    UiKit_Header(T2(sText_PickNew), old != MOVE_NONE ? str : NULL);
    if (sReport->pickCount == 0)
    {
        UiKit_Card(20, 62, 200, 30, UC_CARD, UC_BORDER);
        UiKit_TextCenter(120, 69, FONT_NORMAL, gUiWhite, T2(sText_NoPicks), 190);
        return;
    }
    for (i = 0; i < PICK_ROWS && sReport->pickTop + i < sReport->pickCount; i++)
    {
        u32 place = sReport->pickTop + i, level = sReport->pickLevels[place];

        if (level == 255)
            StringCopyN(str, GetItemName(GetTMHMItemIdFromMoveId(sReport->picks[place])), 4)[0] = EOS;
        else if (level == 0)
            StringCopy(str, T2(sText_Egg));
        else
            Number(StringCopy(str, T2(sText_Level)), level);
        MoveRow(21 + i * 17, sReport->picks[place], place == sReport->pick, FALSE, str, gUiGrey);
    }
    UiKit_ScrollBar(22, 84, sReport->pick, sReport->pickCount - 1);
    DrawMoveDetails(108, sReport->picks[sReport->pick]);
}

static void DrawMoves(void)
{
    bool32 five = sReport->mode == SUMMARY_MODE_SELECT_MOVE, choosing = sReport->state != STATE_LOOK;
    u32 i, count = five ? MAX_MON_MOVES + 1 : MAX_MON_MOVES;
    s32 step = five ? 17 : 20;
    u8 str[16];

    for (i = 0; i < count; i++)
    {
        u32 move = i == MOVE_NEW ? sReport->newMove : Get(MON_DATA_MOVE1 + i);

        if (i == MOVE_NEW)
        {
            StringCopy(str, T2(sText_New));
        }
        else
        {
            u8 *end = StringCopy(Number(str, Get(MON_DATA_PP1 + i)), sText_Slash);

            Number(end, CalculatePPWithBonus(move, Get(MON_DATA_PP_BONUSES), i));
        }
        MoveRow(22 + i * step, move, choosing && i == sReport->slot, sReport->state == STATE_SWAP && i == sReport->from, str, i == MOVE_NEW ? gUiGold : gUiWhite);
    }
    if (choosing)
        DrawMoveDetails(five ? 108 : 103, sReport->slot == MOVE_NEW ? sReport->newMove : Get(MON_DATA_MOVE1 + sReport->slot));
    else
        DrawMoveDetails(103, Get(MON_DATA_MOVE1));
}

static void Draw(void)
{
    DrawFrame();
    if (IsEgg())
    {
        DrawEgg();
        UiKit_Copy();
        return;
    }
    switch (sReport->state)
    {
    case STATE_EDIT:
        UiKit_Footer(sReport->row == ROW_NAME ? T2(sText_HelpName) : T2(sText_HelpChange));
        break;
    case STATE_MOVE:
        UiKit_Footer(sReport->locked ? T2(sText_HelpMoveLocked) : T2(sText_HelpMove));
        break;
    case STATE_SWAP:
        UiKit_Footer(T2(sText_HelpSwap));
        break;
    case STATE_PICK:
        UiKit_Footer(T2(sText_HelpPick));
        break;
    case STATE_REPLACE:
        UiKit_Footer(T2(sText_HelpReplace));
        break;
    default:
        if (sReport->page == PAGE_MOVES)
            UiKit_Footer(sReport->locked ? T2(sText_HelpDetails) : T2(sText_HelpLook));
        else
            UiKit_Footer(sReport->locked || sReport->page == PAGE_STATS ? T2(sText_HelpLocked) : T2(sText_HelpLook));
        break;
    }
    if (sReport->state == STATE_PICK)
        DrawPicker();
    else if (sReport->page == PAGE_PROFILE)
        DrawProfile();
    else if (sReport->page == PAGE_STATS)
        DrawStats();
    else
        DrawMoves();
    UiKit_Copy();
}

// ---------------------------------------------------------------- the buttons

static void PlayMonCry(void)
{
    u32 hp = Get(MON_DATA_HP), maxHp = Get(MON_DATA_MAX_HP);

    if (IsEgg())
        return;
    StopCryAndClearCrySongs();
    PlayCry_ByMode(Get(MON_DATA_SPECIES), 0, (sReport->inBox || hp * 4 > maxHp) && Get(MON_DATA_STATUS) == 0 ? CRY_MODE_NORMAL : CRY_MODE_WEAK);
}

static void GoTo(u32 state)
{
    sReport->state = state;
    Draw();
}

static void Leave(void)
{
    UiKit_FadeOut();
    sReport->state = STATE_LEAVE;
}

static void NextMon(s32 step)
{
    s32 next = sReport->index;

    do
    {
        next += step;
        if (next < 0 || next > sReport->last)
            return;
    } while (GetBoxMonData(Box(next), MON_DATA_SPECIES) == SPECIES_NONE);
    PlaySE(SE_SELECT);
    sReport->index = next;
    ReadMon();
    if (IsEgg())
        sReport->page = PAGE_PROFILE;
    UiKit_SetTheme(&sReport->theme);
    Draw();
    PlayMonCry();
}

static void HandleLook(void)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Leave();
    }
    else if (JOY_REPEAT(DPAD_UP))
        NextMon(-1);
    else if (JOY_REPEAT(DPAD_DOWN))
        NextMon(1);
    else if (IsEgg())
        return;
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT | L_BUTTON | R_BUTTON))
    {
        PlaySE(SE_SELECT);
        sReport->page = (sReport->page + (JOY_REPEAT(DPAD_RIGHT | R_BUTTON) ? 1 : PAGE_COUNT - 1)) % PAGE_COUNT;
        Draw();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (sReport->page == PAGE_MOVES)
        {
            PlaySE(SE_SELECT);
            sReport->slot = 0;
            GoTo(STATE_MOVE);
        }
        else if (sReport->page == PAGE_PROFILE && !sReport->locked)
        {
            PlaySE(SE_SELECT);
            GoTo(STATE_EDIT);
        }
    }
    else if (JOY_NEW(START_BUTTON))
        PlayMonCry();
}

static void ChangeNature(s32 step)
{
    u32 nature = (Get(MON_DATA_HIDDEN_NATURE) + NUM_NATURES + step) % NUM_NATURES;

    Set(MON_DATA_HIDDEN_NATURE, &nature);
}

static bool32 ChangeAbility(s32 step)
{
    enum Species species = Get(MON_DATA_SPECIES);
    u32 now = Get(MON_DATA_ABILITY_NUM), next = now;

    do
    {
        next = (next + NUM_ABILITY_SLOTS + step) % NUM_ABILITY_SLOTS;
        if (next == now)
            return FALSE;
    } while (GetSpeciesAbility(species, next) == ABILITY_NONE || GetSpeciesAbility(species, next) == GetSpeciesAbility(species, now));
    Set(MON_DATA_ABILITY_NUM, &next);
    return TRUE;
}

static void HandleEdit(void)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        GoTo(STATE_LOOK);
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sReport->row = (sReport->row + (JOY_REPEAT(DPAD_DOWN) ? 1 : ROW_COUNT - 1)) % ROW_COUNT;
        Draw();
    }
    else if (sReport->row == ROW_NAME)
    {
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            UiKit_FadeOut();
            sReport->state = STATE_NAMING;
        }
    }
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT) || JOY_NEW(A_BUTTON))
    {
        s32 step = JOY_REPEAT(DPAD_LEFT) ? -1 : 1;

        if (sReport->row == ROW_NATURE)
            ChangeNature(step);
        else if (!ChangeAbility(step))
        {
            PlaySE(SE_FAILURE);
            return;
        }
        PlaySE(SE_PIN);
        Draw();
    }
}

static void MoveSlotCursor(u32 count)
{
    PlaySE(SE_SELECT);
    sReport->slot = (sReport->slot + (JOY_REPEAT(DPAD_DOWN) ? 1 : count - 1)) % count;
    Draw();
}

static void HandleMove(void)
{
    u32 count = CountMoves();

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        GoTo(STATE_LOOK);
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
        MoveSlotCursor(sReport->locked ? count : min(count + 1, MAX_MON_MOVES)); // the first free place, too
    else if (sReport->locked)
        return;
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        FindPicks();
        GoTo(STATE_PICK);
    }
    else if (JOY_NEW(SELECT_BUTTON) && sReport->slot < count && count > 1)
    {
        PlaySE(SE_SELECT);
        sReport->from = sReport->slot;
        GoTo(STATE_SWAP);
    }
}

static void HandleSwap(void)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sReport->slot = sReport->from;
        GoTo(STATE_MOVE);
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
        MoveSlotCursor(CountMoves());
    else if (JOY_NEW(A_BUTTON | SELECT_BUTTON))
    {
        PlaySE(SE_SWITCH);
        if (sReport->slot != sReport->from)
            SwapMoves(sReport->slot, sReport->from);
        GoTo(STATE_MOVE);
    }
}

static void HandlePick(void)
{
    s32 step = JOY_REPEAT(DPAD_UP) ? -1 : JOY_REPEAT(DPAD_DOWN) ? 1 : JOY_REPEAT(DPAD_LEFT) ? -PICK_ROWS : JOY_REPEAT(DPAD_RIGHT) ? PICK_ROWS : 0;

    if (JOY_NEW(B_BUTTON) || (JOY_NEW(A_BUTTON) && sReport->pickCount == 0))
    {
        PlaySE(SE_SELECT);
        GoTo(STATE_MOVE);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_EXP_MAX);
        SetMove(sReport->slot, sReport->picks[sReport->pick]);
        GoTo(STATE_MOVE);
    }
    else if (step != 0 && sReport->pickCount != 0)
    {
        s32 next = sReport->pick + step;

        next = max(0, min(next, (s32)sReport->pickCount - 1));
        if (next == sReport->pick)
            return;
        PlaySE(SE_SELECT);
        sReport->pick = next;
        if (sReport->pick < sReport->pickTop)
            sReport->pickTop = sReport->pick;
        if (sReport->pick >= sReport->pickTop + PICK_ROWS)
            sReport->pickTop = sReport->pick - PICK_ROWS + 1;
        Draw();
    }
}

// a new move in a battle or from a TM: which one has to go?
static void HandleReplace(void)
{
    if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        MoveSlotCursor(MAX_MON_MOVES + 1);
    }
    else if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        u32 slot = JOY_NEW(B_BUTTON) ? MOVE_NEW : sReport->slot;

        PlaySE(SE_SELECT);
        Tourmaline_SetMoveSlotToReplace(slot);
        gSpecialVar_0x8005 = slot;
        gSpecialVar_Result = slot != MOVE_NEW;
        Leave();
    }
}

// ---------------------------------------------------------------- the screen

static void CB2_Report(void);

static void CB2_OpenReport(void)
{
    ReadMon();
    if (sReport->keepTasks)
        UiKit_OpenKeepTasks(&sReport->theme);
    else
        UiKit_Open(&sReport->theme);
    sReport->state = sReport->next;
    Draw();
    UiKit_Show();
    sReport->state = STATE_FADE_IN;
    SetMainCallback2(CB2_Report);
}

static void CB2_NamingDone(void)
{
    if (sReport->name[0] != EOS)
        SetBoxMonData(Box(sReport->index), MON_DATA_NICKNAME, sReport->name);
    sReport->next = STATE_EDIT;
    SetMainCallback2(CB2_OpenReport);
}

static void CB2_Report(void)
{
    UiKit_Frame();
    if (gPaletteFade.active)
        return;
    switch (sReport->state)
    {
    case STATE_FADE_IN:
        sReport->state = sReport->next;
        if (sReport->state == STATE_LOOK)
            PlayMonCry();
        break;
    case STATE_LOOK:
        HandleLook();
        break;
    case STATE_EDIT:
        HandleEdit();
        break;
    case STATE_MOVE:
        HandleMove();
        break;
    case STATE_SWAP:
        HandleSwap();
        break;
    case STATE_PICK:
        HandlePick();
        break;
    case STATE_REPLACE:
        HandleReplace();
        break;
    case STATE_NAMING:
        UiKit_Close();
        GetMonData(&sReport->mon, MON_DATA_NICKNAME, sReport->name);
        DoNamingScreen(NAMING_SCREEN_NICKNAME, sReport->name, Get(MON_DATA_SPECIES), GetMonGender(&sReport->mon), Get(MON_DATA_PERSONALITY), CB2_NamingDone);
        break;
    case STATE_LEAVE:
        {
            MainCallback back = sReport->back;

            gLastViewedMonIndex = sReport->index;
            if (back == gInitialSummaryScreenCallback)
                gInitialSummaryScreenCallback = NULL;
            StopCryAndClearCrySongs();
            m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 0x100);
            UiKit_Close();
            TRY_FREE_AND_SET_NULL(sReport);
            SetMainCallback2(back);
        }
        break;
    }
}

void Tourmaline_ShowReport(u32 mode, void *mons, u32 index, u32 last, MainCallback back, u32 newMove)
{
    sReport = AllocZeroed(sizeof(*sReport));
    sReport->mode = mode;
    sReport->back = back;
    if (index == PC_MON_CHOSEN)
    {
        sReport->mons = GetBoxedMonPtr(gSpecialVar_MonBoxId, 0);
        sReport->index = gSpecialVar_MonBoxPos;
        sReport->last = IN_BOX_COUNT - 1;
        sReport->inBox = TRUE;
    }
    else
    {
        sReport->mons = mons;
        sReport->index = index;
        sReport->last = last;
        sReport->inBox = mode == SUMMARY_MODE_BOX;
    }
    if (gInitialSummaryScreenCallback == NULL)
        gInitialSummaryScreenCallback = back;
    sReport->locked = mode == SUMMARY_MODE_LOCK_MOVES || gMain.inBattle;
    sReport->keepTasks = TRUE;
    sReport->next = STATE_LOOK;
    if (mode == SUMMARY_MODE_SELECT_MOVE)
    {
        sReport->newMove = newMove;
        sReport->page = PAGE_MOVES;
        sReport->next = STATE_REPLACE;
    }
    else if (mode == SUMMARY_MODE_RELEARNER_BATTLE)
    {
        sReport->page = PAGE_MOVES;
    }
    SetMainCallback2(CB2_OpenReport);
}
