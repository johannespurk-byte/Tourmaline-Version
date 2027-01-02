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
enum { STATE_FADE_IN, STATE_LOOK, STATE_EDIT, STATE_TRAIN, STATE_MOVE, STATE_SWAP, STATE_PICK, STATE_REPLACE, STATE_LEAVE, STATE_NAMING };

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
    u8 stat;                        // place in sStatOrder of the one that is being trained
    bool8 ivs;                      // the IVs are being changed, not the EVs
    u8 held;                        // for how many steps the button has been held
    u8 order;                       // of the moves to choose from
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
TEXT2(sText_HelpPick, "{UP_ARROW}{DOWN_ARROW} Choose  {A_BUTTON} Learn  {SELECT_BUTTON} Order  {B_BUTTON} Never mind", "{UP_ARROW}{DOWN_ARROW} Wählen  {A_BUTTON} Lernen  {SELECT_BUTTON} Ordnen  {B_BUTTON} Nein");
TEXT2(sText_HelpReplace, "{A_BUTTON} Forget this one  {B_BUTTON} Keep all", "{A_BUTTON} Diese vergessen  {B_BUTTON} Alle behalten");
TEXT2(sText_HelpTrain, "{LEFT_ARROW}{RIGHT_ARROW} Value  {L_BUTTON}{R_BUTTON} None/all  {SELECT_BUTTON} EV/IV  {B_BUTTON} Done", "{LEFT_ARROW}{RIGHT_ARROW} Wert  {L_BUTTON}{R_BUTTON} Null/Voll  {SELECT_BUTTON} FP/DV  {B_BUTTON} Fertig");
TEXT2(sText_Left, "EVs left: ", "FP übrig: ");
TEXT2(sText_OrderLearn, "by level", "nach Level");
TEXT2(sText_OrderPower, "by power", "nach Stärke");
TEXT2(sText_OrderType, "by type", "nach Typ");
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

static void SortPicks(void);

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
    SortPicks();
}

static u32 PickKey(u32 place)
{
    u32 move = sReport->picks[place], power = GetMovePower(move), level = sReport->pickLevels[place];

    if (sReport->order == 1)
        return 999 - power;
    if (sReport->order == 2)
        return GetMoveType(move) * 1000 + 999 - power;
    return level == 0 ? 256 : level; // egg moves come last
}

static void SortPicks(void)
{
    u32 i, k;

    for (i = 1; i < sReport->pickCount; i++)
    {
        for (k = i; k > 0 && PickKey(k - 1) > PickKey(k); k--)
        {
            u32 temp;

            SWAP(sReport->picks[k], sReport->picks[k - 1], temp);
            SWAP(sReport->pickLevels[k], sReport->pickLevels[k - 1], temp);
        }
    }
    sReport->pick = sReport->pickTop = 0;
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
    bool32 low = sReport->page == PAGE_MOVES; // the details of the move need the place below
    enum Species species = Get(MON_DATA_SPECIES);
    u32 status = Get(MON_DATA_STATUS), gender = GetMonGender(&sReport->mon), i;
    u32 hp = Get(MON_DATA_HP), maxHp = Get(MON_DATA_MAX_HP);
    u8 str[24], *end;

    // a stage in the colour of its type; the Pokémon stands on a disc of light
    UiKit_Card(4, 21, 88, low ? 83 : 101, UC_DEEP, UC_ACCENT);
    for (i = 0; i < 5; i++)
        UiKit_Line(20 + i * 14, 24, 8 + i * 20, 84, UC_CARD2);
    for (i = 0; i < 11; i++)
    {
        static const u8 sHalf[11] = {14, 22, 27, 31, 33, 34, 33, 31, 27, 22, 14};

        UiKit_Rect(48 - sHalf[i], 82 + i, 2 * sHalf[i], 1, i < 6 ? UC_ACCENT2 : UC_CARD2);
    }
    UiKit_MonPic(species, Get(MON_DATA_IS_SHINY), Get(MON_DATA_PERSONALITY), 48, 58);
    if (low)
        return;
    Number(StringCopy(str, T2(sText_Level)), Get(MON_DATA_LEVEL));
    UiKit_Text(10, 94, FONT_NORMAL, gUiWhite, str);
    if (gender != MON_GENDERLESS)
        UiKit_TextRight(86, 94, FONT_NORMAL, gender == MON_MALE ? gUiBlue : gUiPink, gender == MON_MALE ? sText_Male : sText_Female);
    if (Get(MON_DATA_IS_SHINY))
        UiKit_Gem(78, 25, 10, UC_GOLD, UC_WHITE);
    if (!sReport->inBox)
    {
        UiKit_Bar(10, 111, 34, 6, hp, maxHp, hp * 5 <= maxHp ? UC_RED : hp * 2 <= maxHp ? UC_GOLD : UC_GREEN);
        end = StringCopy(Number(str, hp), sText_Slash);
        Number(end, maxHp);
        UiKit_TextRight(87, 106, FONT_SMALL_NARROW, gUiWhite, str);
        for (i = 0; i < ARRAY_COUNT(sStatus); i++)
        {
            if (status & sStatus[i].status)
            {
                UiKit_Chip(8, 25, 24, 11, sStatus[i].color);
                UiKit_TextCenter(20, 24, FONT_SMALL, gUiWhite, TM_TEXT(sStatus[i].en, sStatus[i].de), 22);
                break;
            }
        }
    }
}

// ---------------------------------------------------------------- the hexagon of the stats

static const s16 sCorners[NUM_STATS][2] = {{0, -32}, {28, -16}, {28, 16}, {0, 32}, {-28, 16}, {-28, -16}}; // HP, attack, defence, speed, sp. def, sp. atk
static const u8 sCornerStats[NUM_STATS] = {STAT_HP, STAT_ATK, STAT_DEF, STAT_SPEED, STAT_SPDEF, STAT_SPATK};
#define HEX_X 48
#define HEX_Y 71

static void EdgeAt(const s16 *a, const s16 *b, s32 y, s32 *left, s32 *right)
{
    s32 x;

    if ((y < a[1] && y < b[1]) || (y > a[1] && y > b[1]))
        return;
    if (a[1] == b[1])
    {
        *left = min(*left, min(a[0], b[0]));
        *right = max(*right, max(a[0], b[0]));
        return;
    }
    x = a[0] + (b[0] - a[0]) * (y - a[1]) / (b[1] - a[1]);
    *left = min(*left, x);
    *right = max(*right, x);
}

static void FillTriangle(const s16 *a, const s16 *b, const s16 *c, u32 color)
{
    s32 y, top = min(a[1], min(b[1], c[1])), bottom = max(a[1], max(b[1], c[1]));

    for (y = top; y <= bottom; y++)
    {
        s32 left = DISPLAY_WIDTH, right = -1;

        EdgeAt(a, b, y, &left, &right);
        EdgeAt(b, c, y, &left, &right);
        EdgeAt(c, a, y, &left, &right);
        if (right >= left)
            UiKit_Rect(left, y, right - left + 1, 1, color);
    }
}

static void DrawHexagon(const u16 *values, u32 most)
{
    static const u8 *const sShort[NUM_STATS][2] =
    {
        {COMPOUND_STRING("HP"), COMPOUND_STRING("KP")}, {COMPOUND_STRING("Atk"), COMPOUND_STRING("Ang")}, {COMPOUND_STRING("Def"), COMPOUND_STRING("Ver")},
        {COMPOUND_STRING("Spe"), COMPOUND_STRING("Ini")}, {COMPOUND_STRING("SpD"), COMPOUND_STRING("SpV")}, {COMPOUND_STRING("SpA"), COMPOUND_STRING("SpA")},
    };
    static const s16 sMiddle[2] = {HEX_X, HEX_Y};
    s16 outer[NUM_STATS][2], inner[NUM_STATS][2];
    u32 i;

    UiKit_Card(4, 21, 88, 101, UC_DEEP, UC_ACCENT);
    for (i = 0; i < NUM_STATS; i++)
    {
        s32 part = values[sCornerStats[i]] * 256 / most;

        outer[i][0] = HEX_X + sCorners[i][0];
        outer[i][1] = HEX_Y + sCorners[i][1];
        inner[i][0] = HEX_X + sCorners[i][0] * part / 256;
        inner[i][1] = HEX_Y + sCorners[i][1] * part / 256;
    }
    for (i = 0; i < NUM_STATS; i++)
        FillTriangle(sMiddle, outer[i], outer[(i + 1) % NUM_STATS], UC_CARD);
    for (i = 0; i < NUM_STATS; i++)
        FillTriangle(sMiddle, inner[i], inner[(i + 1) % NUM_STATS], UC_ACCENT2);
    for (i = 0; i < NUM_STATS; i++)
    {
        u32 next = (i + 1) % NUM_STATS, stat = sCornerStats[i];
        bool32 chosen = sReport->state == STATE_TRAIN && sStatOrder[sReport->stat] == stat;

        UiKit_Line(HEX_X, HEX_Y, outer[i][0], outer[i][1], UC_CARD2);
        UiKit_Line(outer[i][0], outer[i][1], outer[next][0], outer[next][1], UC_BORDER);
        UiKit_Line(inner[i][0], inner[i][1], inner[next][0], inner[next][1], UC_ACCENT);
        UiKit_TextCenter(HEX_X + sCorners[i][0] * 5 / 4, i == 0 ? 24 : i == 3 ? 105 : HEX_Y + (sCorners[i][1] < 0 ? -32 : 16), FONT_SMALL,
                         chosen ? gUiGold : gUiGrey, TM_TEXT(sShort[i][0], sShort[i][1]), 22);
    }
    for (i = 0; i < NUM_STATS; i++)
        UiKit_Rect(inner[i][0] - 1, inner[i][1] - 1, 3, 3, sReport->state == STATE_TRAIN && sStatOrder[sReport->stat] == sCornerStats[i] ? UC_GOLD : UC_WHITE);
}

static void ProfileRow(u32 place, bool32 chosen, bool32 arrows, const u8 *name, const u8 *value, const u8 *color)
{
    s32 y = 21 + place * 20 + (place == 4);

    UiKit_Card(95, y, 141, 19, chosen ? UC_ACCENT2 : UC_CARD, chosen ? UC_ACCENT : UC_CARD2);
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
    UiKit_Card(95, 41, 141, 19, UC_CARD, UC_CARD2);
    UiKit_TypeIcon(type1, 118, 50);
    if (type1 != type2)
        UiKit_TypeIcon(type2, 153, 50);
    if (Get(MON_DATA_POKEBALL) != 0)
        UiKit_Ball(219, 46);
    ProfileRow(2, FALSE, FALSE, T2(sText_Item), item == ITEM_NONE ? T2(sText_NoItem) : GetItemName(item), item == ITEM_NONE ? gUiGrey : gUiGold);
    ProfileRow(3, edit && sReport->row == ROW_NATURE, TRUE, T2(sText_Nature), nature->name, gUiWhite);
    ProfileRow(4, edit && sReport->row == ROW_ABILITY, TRUE, T2(sText_Ability), GetAbilityName(ability), gUiWhite);

    UiKit_Card(4, 124, 232, 22, UC_CARD, UC_BORDER);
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

static u32 TotalEvs(void)
{
    u32 i, total = 0;

    for (i = 0; i < NUM_STATS; i++)
        total += Get(MON_DATA_HP_EV + i);
    return total;
}

static void DrawStats(void)
{
    static const u8 sFields[NUM_STATS] =
    {
        [STAT_HP] = MON_DATA_MAX_HP, [STAT_ATK] = MON_DATA_ATK, [STAT_DEF] = MON_DATA_DEF,
        [STAT_SPEED] = MON_DATA_SPEED, [STAT_SPATK] = MON_DATA_SPATK, [STAT_SPDEF] = MON_DATA_SPDEF,
    };
    enum Species species = Get(MON_DATA_SPECIES);
    const struct NatureInfo *nature = &gNaturesInfo[Get(MON_DATA_HIDDEN_NATURE)];
    u32 i, level = Get(MON_DATA_LEVEL), exp = Get(MON_DATA_EXP), total = TotalEvs(), most = 1;
    const u32 *table = gExperienceTables[gSpeciesInfo[species].growthRate];
    bool32 train = sReport->state == STATE_TRAIN;
    u16 values[NUM_STATS];
    u8 str[32];

    for (i = 0; i < NUM_STATS; i++)
    {
        values[i] = Get(sFields[i]);
        most = max(most, values[i]);
    }
    DrawHexagon(values, most);

    UiKit_Card(95, 21, 141, 101, UC_CARD, UC_BORDER);
    UiKit_TextRight(163, 21, FONT_SMALL, gUiGrey, T2(sText_Value));
    UiKit_TextCenter(186, 21, FONT_SMALL, train && sReport->ivs ? gUiGold : gUiGrey, T2(sText_Iv), 24);
    UiKit_TextCenter(216, 21, FONT_SMALL, train && !sReport->ivs ? gUiGold : gUiGrey, T2(sText_Ev), 24);
    for (i = 0; i < NUM_STATS; i++)
    {
        u32 stat = sStatOrder[i], iv = Get(MON_DATA_HP_IV + stat), ev = Get(MON_DATA_HP_EV + stat);
        s32 y = 34 + i * 14;
        bool32 up = nature->statUp != nature->statDown && nature->statUp == stat, down = nature->statUp != nature->statDown && nature->statDown == stat;
        bool32 chosen = train && sReport->stat == i;

        if (chosen)
            UiKit_Rect(97, y + 1, 137, 14, UC_ACCENT2);
        else if (i % 2 == 0)
            UiKit_Rect(97, y + 1, 137, 14, UC_CARD2);
        UiKit_TextFit(100, y + 1, FONT_SMALL, up ? gUiGreen : down ? gUiRed : chosen ? gUiWhite : gUiGrey, TM_TEXT(sStatNames[stat][0], sStatNames[stat][1]), 46);
        UiKit_Number(163, y, FONT_NORMAL, gUiWhite, values[stat]);
        Number(str, iv);
        UiKit_TextCenter(186, y + 1, FONT_SMALL, iv == MAX_PER_STAT_IVS ? gUiGold : gUiWhite, str, 20);
        Number(str, ev);
        UiKit_TextCenter(216, y + 1, FONT_SMALL, ev >= MAX_PER_STAT_EVS ? gUiGold : gUiWhite, str, 20);
        if (chosen)
        {
            s32 middle = sReport->ivs ? 186 : 216;

            UiKit_TextCenter(middle - 13, y + 1, FONT_SMALL, gUiGold, sText_ArrowL, 9);
            UiKit_TextCenter(middle + 14, y + 1, FONT_SMALL, gUiGold, sText_ArrowR, 9);
        }
    }

    UiKit_Card(4, 124, 232, 22, UC_CARD, UC_BORDER);
    if (train)
    {
        Number(StringCopy(str, T2(sText_Left)), total < MAX_TOTAL_EVS ? MAX_TOTAL_EVS - total : 0);
        UiKit_Text(11, 127, FONT_NORMAL, gUiWhite, str);
        UiKit_Bar(108, 132, 120, 7, total, MAX_TOTAL_EVS, total >= MAX_TOTAL_EVS ? UC_GOLD : UC_ACCENT);
        return;
    }
    UiKit_Text(11, 123, FONT_SMALL, gUiGrey, T2(sText_Exp));
    if (level < MAX_LEVEL)
    {
        UiKit_Bar(28, 128, 84, 6, exp - table[level], table[level + 1] - table[level], UC_BLUE);
        Number(StringCopy(str, T2(sText_ToNext)), table[level + 1] - exp);
        UiKit_TextRight(229, 123, FONT_SMALL, gUiWhite, str);
    }
    StringCopy(Number(StringCopy(str, T2(sText_EvTotal)), total), sText_Slash);
    Number(str + StringLength(str), MAX_TOTAL_EVS);
    UiKit_Text(11, 133, FONT_SMALL, gUiGrey, str);
    Number(StringCopy(str, T2(sText_Friend)), Get(MON_DATA_FRIENDSHIP));
    UiKit_TextRight(229, 133, FONT_SMALL, gUiPink, str);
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

    UiKit_Card(4, y, 232, 146 - y, UC_CARD, UC_BORDER);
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
    UiKit_TextCenter(122, 2, FONT_SMALL, gUiAccent, sReport->order == 0 ? T2(sText_OrderLearn) : sReport->order == 1 ? T2(sText_OrderPower) : T2(sText_OrderType), 54);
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

// beside the picture: two lines for each move
static void SmallMoveRow(u32 place, bool32 chosen, bool32 marked)
{
    u32 move = Get(MON_DATA_MOVE1 + place), category = GetMoveCategory(move), pp = Get(MON_DATA_PP1 + place);
    u32 maxPp = CalculatePPWithBonus(move, Get(MON_DATA_PP_BONUSES), place);
    s32 y = 21 + place * 21;
    u8 str[16];

    UiKit_Card(95, y, 141, 20, chosen ? UC_ACCENT2 : UC_CARD, marked ? UC_GOLD : chosen ? UC_ACCENT : UC_CARD2);
    if (move == MOVE_NONE)
    {
        UiKit_TextCenter(165, y + 2, FONT_NORMAL, gUiGrey, sText_Dash, 80);
        return;
    }
    UiKit_TypeIcon(GetMoveType(move), 116, y + 10);
    UiKit_TextFit(137, y - 1, FONT_NORMAL, gUiWhite, GetMoveName(move), 95);
    UiKit_Gem(138, y + 11, 7, category == DAMAGE_CATEGORY_PHYSICAL ? UC_RED : category == DAMAGE_CATEGORY_SPECIAL ? UC_BLUE : UC_GREY, UC_DEEP);
    UiKit_Bar(150, y + 13, 44, 4, pp, max(1, maxPp), pp * 4 <= maxPp ? UC_RED : pp * 2 <= maxPp ? UC_GOLD : UC_ACCENT);
    Number(StringCopy(Number(str, pp), sText_Slash), maxPp);
    UiKit_TextRight(232, y + 8, FONT_SMALL_NARROW, pp == 0 ? gUiRed : gUiWhite, str);
}

static void DrawMoves(void)
{
    bool32 choosing = sReport->state != STATE_LOOK;
    u32 i, move = Get(MON_DATA_MOVE1 + (choosing ? sReport->slot : 0));
    u8 str[16];

    if (sReport->mode == SUMMARY_MODE_SELECT_MOVE) // five of them, over the whole width
    {
        for (i = 0; i <= MAX_MON_MOVES; i++)
        {
            move = i == MOVE_NEW ? sReport->newMove : Get(MON_DATA_MOVE1 + i);
            if (i == MOVE_NEW)
                StringCopy(str, T2(sText_New));
            else
                Number(StringCopy(Number(str, Get(MON_DATA_PP1 + i)), sText_Slash), CalculatePPWithBonus(move, Get(MON_DATA_PP_BONUSES), i));
            MoveRow(21 + i * 17, move, choosing && i == sReport->slot, FALSE, str, i == MOVE_NEW ? gUiGold : gUiWhite);
        }
        DrawMoveDetails(108, sReport->slot == MOVE_NEW ? sReport->newMove : Get(MON_DATA_MOVE1 + sReport->slot));
        return;
    }
    DrawPicCard();
    for (i = 0; i < MAX_MON_MOVES; i++)
        SmallMoveRow(i, choosing && i == sReport->slot, sReport->state == STATE_SWAP && i == sReport->from);
    DrawMoveDetails(106, move);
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
    case STATE_TRAIN:
        UiKit_Footer(T2(sText_HelpTrain));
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
            UiKit_Footer(sReport->locked ? T2(sText_HelpLocked) : T2(sText_HelpLook));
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
        PlaySE(SE_TM_BACK);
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
        PlaySE(SE_TM_TAB);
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
        else if (sReport->page == PAGE_STATS && !sReport->locked)
        {
            PlaySE(SE_TM_OPEN);
            GoTo(STATE_TRAIN);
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
        PlaySE(SE_TM_BACK);
        GoTo(STATE_LOOK);
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_TM_CURSOR);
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
        PlaySE(step > 0 ? SE_TM_PLUS : SE_TM_MINUS);
        Draw();
    }
}

// EVs: 4 points for each step, faster when the button is held; never more than 510 altogether
static void HandleTrain(void)
{
    u32 field = (sReport->ivs ? MON_DATA_HP_IV : MON_DATA_HP_EV) + sStatOrder[sReport->stat];
    s32 now = Get(field), most = sReport->ivs ? MAX_PER_STAT_IVS : MAX_PER_STAT_EVS, next = now;

    if (!JOY_HELD(DPAD_LEFT | DPAD_RIGHT))
        sReport->held = 0;
    if (JOY_NEW(B_BUTTON | A_BUTTON))
    {
        PlaySE(SE_TM_ACCEPT);
        GoTo(STATE_LOOK);
        return;
    }
    if (JOY_NEW(SELECT_BUTTON))
    {
        PlaySE(SE_TM_TAB);
        sReport->ivs ^= TRUE;
        Draw();
        return;
    }
    if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_TM_CURSOR);
        sReport->stat = (sReport->stat + (JOY_REPEAT(DPAD_DOWN) ? 1 : NUM_STATS - 1)) % NUM_STATS;
        Draw();
        return;
    }
    if (JOY_NEW(L_BUTTON))
        next = 0;
    else if (JOY_NEW(R_BUTTON))
        next = most;
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT))
    {
        s32 step = sReport->ivs ? 1 : 4;

        if (sReport->held < 8)
            sReport->held++;
        else if (!sReport->ivs)
            step = 16;
        next += JOY_REPEAT(DPAD_LEFT) ? -step : step;
    }
    else
        return;
    if (!sReport->ivs)
        most = min(most, now + max(0, MAX_TOTAL_EVS - (s32)TotalEvs()));
    next = max(0, min(next, most));
    if (next == now)
    {
        if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT | L_BUTTON | R_BUTTON))
            PlaySE(SE_FAILURE);
        return;
    }
    PlaySE(next > now ? SE_TM_PLUS : SE_TM_MINUS);
    {
        u8 value = next;

        Set(field, &value);
    }
    Draw();
}

static void MoveSlotCursor(u32 count)
{
    PlaySE(SE_TM_CURSOR);
    sReport->slot = (sReport->slot + (JOY_REPEAT(DPAD_DOWN) ? 1 : count - 1)) % count;
    Draw();
}

static void HandleMove(void)
{
    u32 count = CountMoves();

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_TM_BACK);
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
        PlaySE(SE_TM_BACK);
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
        PlaySE(SE_TM_ACCEPT);
        SetMove(sReport->slot, sReport->picks[sReport->pick]);
        GoTo(STATE_MOVE);
    }
    else if (JOY_NEW(SELECT_BUTTON) && sReport->pickCount != 0)
    {
        PlaySE(SE_TM_TAB);
        sReport->order = (sReport->order + 1) % 3;
        SortPicks();
        Draw();
    }
    else if (step != 0 && sReport->pickCount != 0)
    {
        s32 next = sReport->pick + step;

        next = max(0, min(next, (s32)sReport->pickCount - 1));
        if (next == sReport->pick)
            return;
        PlaySE(SE_TM_CURSOR);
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
    case STATE_TRAIN:
        HandleTrain();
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
