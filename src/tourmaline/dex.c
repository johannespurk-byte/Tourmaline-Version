#include "ui_kit.h"
#include "battle_main.h"
#include "battle_util.h"
#include "event_data.h"
#include "item.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "move.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "region_map.h"
#include "rtc.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "tourmaline_names.h"
#include "tourmaline_raid.h"
#include "type_icons.h"
#include "wild_encounter.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/tourmaline_raids.h"
#include "boss_internal.h"

// Tourmaline: the Pokédex. A list with filters (all, seen, caught, each type) and five pages for
// each Pokémon: data, stats, evolutions, moves and places. The page after a catch is still in
// src/pokedex.c.

#define GRID_COLUMNS 5
#define GRID_ROWS    4
#define GRID_CELLS   (GRID_COLUMNS * GRID_ROWS)
#define MAX_EVOS     24
#define EVO_ROWS     4
#define MAX_MOVES    200
#define MOVE_ROWS    6
#define MAX_SPOTS    24
#define SPOT_ROWS    6
#define PIC_DELAY    6      // frames until the picture follows the cursor

enum { FILTER_SEEN, FILTER_CAUGHT, FILTER_ALL, FILTER_TYPES };
enum { PAGE_INFO, PAGE_STATS, PAGE_EVOS, PAGE_MOVES, PAGE_SPOTS, PAGE_COUNT };
enum { MOVES_LEVEL, MOVES_TM, MOVES_EGG, MOVE_KINDS };
enum { STATE_FADE_IN, STATE_LIST, STATE_ENTRY, STATE_LEAVE };

struct DexEvo
{
    u16 species;
    u8 depth;
    bool8 isForm;                   // a Mega Evolution or the like: param is the item
    u16 formMethod;
    u16 item;
    const struct Evolution *evo;    // how it comes to be; NULL = the first one
};

struct DexMove
{
    u16 move;
    u16 level;
};

#define SPOT_DAY   (1 << 0)
#define SPOT_NIGHT (1 << 1)

struct DexSpot
{
    u16 mapsec;
    u8 way;
    u8 chance;
    u8 when; // SPOT_DAY, SPOT_NIGHT (the level is not shown: it follows the party of the player)
};

struct Dex
{
    u8 state;
    u8 filter;
    u8 page;
    u8 picWait;
    u8 moveKind;
    bool8 shiny;
    u8 icons[GRID_CELLS];           // sprite + 1 of number n of the list: always icons[n % GRID_CELLS]
    u16 iconPlace[GRID_CELLS];      // its place in the list + 1
    u8 types[3];                    // sprite + 1
    u16 count;
    u16 cursor;
    u16 top;
    u16 species;
    u16 scroll;                     // on a page
    u16 evoCount;
    u16 moveCount;
    u16 spotCount;
    u16 seen;
    u16 caught;
    struct DexEvo evos[MAX_EVOS];
    struct DexMove moves[MAX_MOVES];
    struct DexSpot spots[MAX_SPOTS];
    u16 list[NATIONAL_DEX_COUNT];   // national numbers
};

static EWRAM_DATA struct Dex *sDex = NULL;
static EWRAM_DATA u16 sLastNumber = 0;  // where the player was

TEXT2(sText_Title, "POKéDEX", "POKéDEX");
TEXT2(sText_Seen, "Seen ", "Gesehen ");
TEXT2(sText_Caught, "  Caught ", "  Gefangen ");
TEXT2(sText_FilterAll, "All", "Alle");
TEXT2(sText_FilterSeen, "Seen", "Gesehen");
TEXT2(sText_FilterCaught, "Caught", "Gefangen");
TEXT2(sText_FilterType, "By type", "Nach Typ");
TEXT2(sText_NoneHere, "Nothing here yet.", "Hier ist noch nichts.");
TEXT2(sText_ListHelp, "{A_BUTTON} Open  {L_BUTTON}{R_BUTTON} Filter  {B_BUTTON} Back", "{A_BUTTON} Öffnen  {L_BUTTON}{R_BUTTON} Filter  {B_BUTTON} Zurück");
TEXT2(sText_InfoHelp, "{A_BUTTON} Cry  {SELECT_BUTTON} Shiny  {L_BUTTON}{R_BUTTON} Next Pokémon  {B_BUTTON} Back", "{A_BUTTON} Ruf  {SELECT_BUTTON} Schillernd  {L_BUTTON}{R_BUTTON} Blättern  {B_BUTTON} Zurück");
TEXT2(sText_EvoHelp, "{UP_ARROW}{DOWN_ARROW} Choose  {A_BUTTON} Go there  {B_BUTTON} Back", "{UP_ARROW}{DOWN_ARROW} Wählen  {A_BUTTON} Dorthin  {B_BUTTON} Zurück");
TEXT2(sText_MoveHelp, "{UP_ARROW}{DOWN_ARROW} Scroll  {A_BUTTON} Level / TM / Eggs  {B_BUTTON} Back", "{UP_ARROW}{DOWN_ARROW} Blättern  {A_BUTTON} Level / TM / Eier  {B_BUTTON} Zurück");
TEXT2(sText_PageHelp, "{L_BUTTON}{R_BUTTON} Next Pokémon  {LEFT_ARROW}{RIGHT_ARROW} Page  {B_BUTTON} Back", "{L_BUTTON}{R_BUTTON} Blättern  {LEFT_ARROW}{RIGHT_ARROW} Seite  {B_BUTTON} Zurück");
TEXT2(sText_TabInfo, "Info", "Info");
TEXT2(sText_TabStats, "Stats", "Werte");
TEXT2(sText_TabEvos, "Evolution", "Entwicklung");
TEXT2(sText_TabMoves, "Moves", "Attacken");
TEXT2(sText_TabSpots, "Places", "Fundorte");
TEXT2(sText_No, "No. ", "Nr. ");
TEXT2(sText_Height, "Height", "Größe");
TEXT2(sText_Weight, "Weight", "Gewicht");
TEXT2(sText_Gender, "Gender", "Geschlecht");
TEXT2(sText_NoGender, "none", "keins");
TEXT2(sText_NotCaught, "Catch it to learn\nmore about it!", "Fange es, um mehr\nzu erfahren!");
TEXT2(sText_Total, "Total", "Summe");
TEXT2(sText_Abilities, "Abilities", "Fähigkeiten");
TEXT2(sText_CatchRate, "Catch rate", "Fangrate");
TEXT2(sText_Exp, "Exp.", "EP");
TEXT2(sText_Evs, "EVs", "FP");
TEXT2(sText_WeakTo, "Weak to", "Schwach");
TEXT2(sText_First, "First form", "Erste Form");
TEXT2(sText_Level, "Lv. ", "Lv. ");
TEXT2(sText_LevelUp, "Level up", "Level-Up");
TEXT2(sText_Trade, "Trade", "Tausch");
TEXT2(sText_SpecialWay, "In a special way", "Auf besondere Art");
TEXT2(sText_Spin, "Spin around with it", "Im Kreis drehen");
TEXT2(sText_AfterBattle, "After a battle", "Nach einem Kampf");
TEXT2(sText_Split, "Free party slot and a ball", "Freier Platz und Ball");
TEXT2(sText_Friendship, "friendship", "Freundschaft");
TEXT2(sText_Male, "male", "männlich");
TEXT2(sText_Female, "female", "weiblich");
TEXT2(sText_Night, "at night", "nachts");
TEXT2(sText_Day, "by day", "tagsüber");
TEXT2(sText_Dusk, "in the evening", "abends");
TEXT2(sText_Morning, "in the morning", "morgens");
TEXT2(sText_Holds, "holds ", "trägt ");
TEXT2(sText_Knows, "knows ", "kann ");
TEXT2(sText_KnowsType, "knows a move of a type", "kann eine Typ-Attacke");
TEXT2(sText_With, "with ", "mit ");
TEXT2(sText_At, "at ", "Ort: ");
TEXT2(sText_AtkGtDef, "Attack > Defense", "Angriff > Verteidigung");
TEXT2(sText_AtkEqDef, "Attack = Defense", "Angriff = Verteidigung");
TEXT2(sText_AtkLtDef, "Attack < Defense", "Angriff < Verteidigung");
TEXT2(sText_Weather, "in the right weather", "beim passenden Wetter");
TEXT2(sText_Beauty, "beauty", "Schönheit");
TEXT2(sText_Crits, "critical hits: ", "Volltreffer: ");
TEXT2(sText_Uses, "use ", "Einsatz: ");
TEXT2(sText_Steps, "steps: ", "Schritte: ");
TEXT2(sText_Nature, "depends on its nature", "je nach Wesen");
TEXT2(sText_Chance, "by chance", "per Zufall");
TEXT2(sText_Mega, "Mega Evolution: ", "Mega-Entwicklung: ");
TEXT2(sText_MegaMove, "Mega Evolution", "Mega-Entwicklung");
TEXT2(sText_Primal, "Primal Reversion: ", "Protomorphose: ");
TEXT2(sText_Giga, "Gigantamax", "Gigadynamax");
TEXT2(sText_KindLevel, "By level", "Durch Level");
TEXT2(sText_KindTm, "TMs and HMs", "TMs und VMs");
TEXT2(sText_KindEgg, "Eggs and tutors", "Eier und Lehrer");
TEXT2(sText_Evo, "Evo", "Evo");
TEXT2(sText_Power, "Pow.", "St.");
TEXT2(sText_Accuracy, "Acc.", "Gen.");
TEXT2(sText_NoSpots, "Nobody knows where it lives.", "Niemand weiß, wo es lebt.");
TEXT2(sText_EvolveIt, "Maybe another one evolves into it?", "Entwickelt es sich vielleicht aus einem anderen?");
TEXT2(sText_Grass, "Grass", "Gras");
TEXT2(sText_Water, "Water", "Wasser");
TEXT2(sText_Rocks, "Rocks", "Felsen");
TEXT2(sText_Fishing, "Rod", "Angel");
TEXT2(sText_Hidden, "Hidden", "Versteckt");
TEXT2(sText_Raid, "Raid", "Raid");
static const u8 sText_Unknown[] = _("-----");
static const u8 sText_Comma[] = _(", ");
static const u8 sText_Dash[] = _("-");
static const u8 sText_Percent[] = _(" %");
static const u8 sText_Metres[] = _(" m");
static const u8 sText_Kilos[] = _(" kg");
static const u8 sText_MaleSign[] = _("♂ ");
static const u8 sText_FemaleSign[] = _("  ♀ ");
static const u8 sText_Plus[] = _("+");
static const u8 sText_LevelSign[] = _("{LV}");

static const u8 *const sStatNames[NUM_STATS][2] =
{
    [STAT_HP]    = { COMPOUND_STRING("HP"), COMPOUND_STRING("KP") },
    [STAT_ATK]   = { COMPOUND_STRING("Attack"), COMPOUND_STRING("Angriff") },
    [STAT_DEF]   = { COMPOUND_STRING("Defense"), COMPOUND_STRING("Vert.") },
    [STAT_SPEED] = { COMPOUND_STRING("Speed"), COMPOUND_STRING("Initiat.") },
    [STAT_SPATK] = { COMPOUND_STRING("Sp. Atk"), COMPOUND_STRING("Sp.-Ang.") },
    [STAT_SPDEF] = { COMPOUND_STRING("Sp. Def"), COMPOUND_STRING("Sp.-Ver.") },
};

static u8 *Number(u8 *end, u32 number)
{
    return ConvertIntToDecimalStringN(end, number, STR_CONV_MODE_LEFT_ALIGN, 6);
}

static u8 *Tenths(u8 *end, u32 number)
{
    end = Number(end, number / 10);
    *end++ = Tourmaline_IsGerman() ? CHAR_COMMA : CHAR_PERIOD;
    return Number(end, number % 10);
}

static bool32 HasFlag(u32 number, u32 what)
{
    return GetSetPokedexFlag(number, what);
}

// ---------------------------------------------------------------- the list

static void KeepInSight(void)
{
    u32 row = sDex->cursor / GRID_COLUMNS, top = sDex->top / GRID_COLUMNS;

    if (row < top)
        top = row;
    else if (row >= top + GRID_ROWS)
        top = row - GRID_ROWS + 1;
    sDex->top = top * GRID_COLUMNS;
}

static void MakeList(u32 number)
{
    u32 i;

    sDex->count = 0;
    sDex->cursor = 0;
    for (i = 1; i <= NATIONAL_DEX_COUNT; i++)
    {
        enum Species species = NationalPokedexNumToSpecies(i);
        bool32 show;

        if (species == SPECIES_NONE)
            continue;
        switch (sDex->filter)
        {
        case FILTER_ALL:
            show = TRUE;
            break;
        case FILTER_SEEN:
            show = HasFlag(i, FLAG_GET_SEEN);
            break;
        case FILTER_CAUGHT:
            show = HasFlag(i, FLAG_GET_CAUGHT);
            break;
        default:
            {
                u32 type = sDex->filter - FILTER_TYPES + TYPE_NORMAL;

                show = HasFlag(i, FLAG_GET_SEEN) && (GetSpeciesType(species, 0) == type || GetSpeciesType(species, 1) == type);
            }
            break;
        }
        if (!show)
            continue;
        if (i <= number)
            sDex->cursor = sDex->count;
        sDex->list[sDex->count++] = i;
    }
    KeepInSight();
}

// ---------------------------------------------------------------- the list: boxes with icons

static void FreeTypes(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sDex->types); i++)
    {
        if (sDex->types[i] != 0)
            DestroySprite(&gSprites[sDex->types[i] - 1]);
        sDex->types[i] = 0;
    }
}

static void DrawListPic(void)
{
    u32 number = sDex->list[sDex->cursor];
    enum Species species = NationalPokedexNumToSpecies(number);
    enum Type type1 = GetSpeciesType(species, 0), type2 = GetSpeciesType(species, 1);

    FreeTypes();
    if (sDex->filter >= FILTER_TYPES)
        sDex->types[2] = UiKit_TypeIcon(sDex->filter - FILTER_TYPES + TYPE_NORMAL, 218, 9) + 1;
    if (sDex->count == 0 || !HasFlag(number, FLAG_GET_SEEN))
        return;
    UiKit_MonPic(species, FALSE, 0xFF, 52, 74);
    sDex->types[0] = UiKit_TypeIcon(type1, type1 == type2 ? 52 : 34, 119) + 1;
    if (type1 != type2)
        sDex->types[1] = UiKit_TypeIcon(type2, 70, 119) + 1;
}

// makes the icons of the boxes that have come into sight and moves the others
static void PlaceIcons(void)
{
    u32 i, k;

    for (i = 0; i < GRID_CELLS; i++)
    {
        u32 place = sDex->iconPlace[i];

        if (place != 0 && (place - 1 < sDex->top || place - 1 >= sDex->top + GRID_CELLS))
        {
            if (sDex->icons[i] != 0)
                FreeAndDestroyMonIconSprite(&gSprites[sDex->icons[i] - 1]);
            sDex->icons[i] = sDex->iconPlace[i] = 0;
        }
    }
    for (i = 0; i < GRID_CELLS && sDex->top + i < sDex->count; i++)
    {
        u32 place = sDex->top + i, number = sDex->list[place];
        s32 x = 107 + i % GRID_COLUMNS * 25 + 12, y = 22 + i / GRID_COLUMNS * 31 + 10;

        k = place % GRID_CELLS;
        if (sDex->iconPlace[k] == 0)
        {
            sDex->iconPlace[k] = place + 1;
            if (HasFlag(number, FLAG_GET_SEEN))
            {
                u32 id = CreateMonIcon(NationalPokedexNumToSpecies(number), SpriteCallbackDummy, x, y, 3, 0xFF);

                if (id < MAX_SPRITES)
                {
                    gSprites[id].oam.priority = 1;
                    sDex->icons[k] = id + 1;
                }
            }
        }
        if (sDex->icons[k] != 0)
        {
            struct Sprite *sprite = &gSprites[sDex->icons[k] - 1];

            sprite->x = x;
            sprite->y = y;
            sprite->callback = place == sDex->cursor ? SpriteCB_MonIcon : SpriteCallbackDummy;
            sprite->subpriority = place == sDex->cursor ? 2 : 3;
        }
    }
}

static void DrawList(void)
{
    u32 i, number;
    u8 str[48], *end;

    UiKit_Clear();
    StringCopy(str, sDex->filter == FILTER_ALL ? T2(sText_FilterAll) : sDex->filter == FILTER_SEEN ? T2(sText_FilterSeen)
                        : sDex->filter == FILTER_CAUGHT ? T2(sText_FilterCaught) : T2(sText_FilterType));
    UiKit_Header(T2(sText_Title), NULL);
    UiKit_TextRight(sDex->filter >= FILTER_TYPES ? 196 : 232, 1, FONT_NORMAL, gUiWhite, str);
    UiKit_Footer(T2(sText_ListHelp));

    // how complete it is
    UiKit_Card(4, 128, 98, 18, UC_DEEP, UC_BORDER);
    end = Number(StringCopy(str, T2(sText_Caught) + 2), sDex->caught);
    *end++ = CHAR_SLASH;
    Number(end, sDex->seen);
    UiKit_TextCenter(53, 128, FONT_SMALL, gUiWhite, str, 90);
    UiKit_Bar(9, 140, 88, 4, sDex->caught, max(1, sDex->seen), UC_GREEN);
    if (sDex->count == 0)
    {
        UiKit_TextCenter(168, 74, FONT_NORMAL, gUiGrey, T2(sText_NoneHere), 124);
        return;
    }
    number = sDex->list[sDex->cursor];
    UiKit_Card(4, 21, 98, 17, UC_DEEP, UC_ACCENT);
    ConvertIntToDecimalStringN(str, number, STR_CONV_MODE_LEADING_ZEROS, 4);
    UiKit_Text(9, 23, FONT_SMALL, gUiGrey, str);
    UiKit_TextFit(34, 22, FONT_NORMAL, gUiWhite, HasFlag(number, FLAG_GET_SEEN) ? GetSpeciesName(NationalPokedexNumToSpecies(number)) : sText_Unknown, 64);

    for (i = 0; i < GRID_CELLS; i++)
    {
        u32 place = sDex->top + i;
        bool32 chosen = place == sDex->cursor;
        s32 x = 107 + i % GRID_COLUMNS * 25, y = 21 + i / GRID_COLUMNS * 31;

        if (place >= sDex->count)
        {
            UiKit_Card(x, y, 24, 30, UC_CLEAR, UC_CARD);
            continue;
        }
        number = sDex->list[place];
        UiKit_Card(x, y, 24, 30, chosen ? UC_ACCENT2 : UC_CARD, chosen ? UC_WHITE : UC_BORDER);
        if (!HasFlag(number, FLAG_GET_SEEN))
        {
            ConvertIntToDecimalStringN(str, number, STR_CONV_MODE_LEADING_ZEROS, 4);
            UiKit_TextCenter(x + 12, y + 9, FONT_SMALL_NARROWER, chosen ? gUiWhite : gUiGrey, str, 22);
        }
        else if (HasFlag(number, FLAG_GET_CAUGHT))
        {
            UiKit_Rect(x + 17, y + 23, 5, 2, UC_RED);
            UiKit_Rect(x + 17, y + 25, 5, 1, UC_DEEP);
            UiKit_Rect(x + 17, y + 26, 5, 2, UC_WHITE);
            UiKit_Rect(x + 19, y + 25, 1, 1, UC_WHITE);
        }
    }
    UiKit_ScrollBar(22, 122, sDex->cursor, max(1, sDex->count - 1));
    PlaceIcons();
}

// after another screen or another filter: everything anew
static void ResetList(void)
{
    UiKit_ResetSprites();
    LoadMonIconPalettes();
    memset(sDex->icons, 0, sizeof(sDex->icons));
    memset(sDex->iconPlace, 0, sizeof(sDex->iconPlace));
    memset(sDex->types, 0, sizeof(sDex->types));
}

// ---------------------------------------------------------------- what an entry needs to know

static void AddEvo(u32 species, u32 depth, const struct Evolution *evo)
{
    u32 i;
    const struct Evolution *evolutions;
    const struct FormChange *forms;

    for (i = 0; i < sDex->evoCount; i++)
    {
        if (sDex->evos[i].species == species && sDex->evos[i].evo != NULL && !sDex->evos[i].isForm)
            return; // two ways to the same one: the first is enough
    }
    if (sDex->evoCount >= MAX_EVOS)
        return;
    sDex->evos[sDex->evoCount++] = (struct DexEvo){.species = species, .depth = depth, .evo = evo};

    forms = GetSpeciesFormChanges(species);
    for (i = 0; forms != NULL && forms[i].method != FORM_CHANGE_TERMINATOR && sDex->evoCount < MAX_EVOS; i++)
    {
        switch (forms[i].method)
        {
        case FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM:
        case FORM_CHANGE_BATTLE_MEGA_EVOLUTION_MOVE:
        case FORM_CHANGE_BATTLE_PRIMAL_REVERSION:
        case FORM_CHANGE_BATTLE_GIGANTAMAX:
            if (forms[i].targetSpecies != species)
                sDex->evos[sDex->evoCount++] = (struct DexEvo){.species = forms[i].targetSpecies, .depth = depth + 1, .isForm = TRUE, .formMethod = forms[i].method, .item = forms[i].param1};
            break;
        default:
            break;
        }
    }
    evolutions = GetSpeciesEvolutions(species);
    for (i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
    {
        if (evolutions[i].method != EVO_NONE && evolutions[i].targetSpecies != SPECIES_NONE && evolutions[i].targetSpecies < NUM_SPECIES && depth < 4)
            AddEvo(evolutions[i].targetSpecies, depth + 1, &evolutions[i]);
    }
}

static void FindEvos(void)
{
    u32 i, species = sDex->species, before;

    for (i = 0; i < 4 && (before = GetSpeciesPreEvolution(species)) != SPECIES_NONE; i++)
        species = before;
    sDex->evoCount = 0;
    AddEvo(species, 0, NULL);
}

static void AddMove(u32 move, u32 level)
{
    if (sDex->moveCount < MAX_MOVES)
        sDex->moves[sDex->moveCount++] = (struct DexMove){move, level};
}

static void FindMoves(void)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(sDex->species);
    const u16 *moves = GetSpeciesTeachableLearnset(sDex->species);
    u32 i;

    sDex->moveCount = 0;
    switch (sDex->moveKind)
    {
    case MOVES_LEVEL:
        for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
            AddMove(learnset[i].move, learnset[i].level);
        break;
    case MOVES_TM:
        for (i = 0; moves[i] != MOVE_UNAVAILABLE; i++)
        {
            if (GetTMHMItemIdFromMoveId(moves[i]) != ITEM_NONE)
                AddMove(moves[i], 0);
        }
        break;
    case MOVES_EGG:
        for (i = 0; moves[i] != MOVE_UNAVAILABLE; i++)
        {
            if (GetTMHMItemIdFromMoveId(moves[i]) == ITEM_NONE)
                AddMove(moves[i], 1);
        }
        moves = GetSpeciesEggMoves(sDex->species);
        for (i = 0; moves[i] != MOVE_UNAVAILABLE; i++)
            AddMove(moves[i], 0);
        break;
    }
}

static const u8 sLandChances[] = {20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1};
static const u8 sWaterChances[] = {60, 30, 5, 4, 1};
static const u8 sFishingChances[] = {70, 30, 60, 20, 20, 40, 40, 15, 4, 1}; // old, good and super rod

static void LookAt(const struct WildPokemonInfo *info, u32 mapsec, u32 way, u32 when, const u8 *chances, u32 count)
{
    struct DexSpot spot = {.mapsec = mapsec, .way = way};
    u32 i;

    if (info == NULL)
        return;
    for (i = 0; i < count; i++)
    {
        // any form counts: here on the isle most live in the form of ETERNIA
        if (SpeciesToNationalPokedexNum(info->wildPokemon[i].species) != SpeciesToNationalPokedexNum(sDex->species))
            continue;
        spot.when = when;
        spot.chance = min(100, spot.chance + chances[i]);
    }
    if (spot.when == 0)
        return;
    for (i = 0; i < sDex->spotCount; i++) // the same place at another time of the day or on another floor
    {
        struct DexSpot *old = &sDex->spots[i];

        if (old->mapsec == mapsec && old->way == way)
        {
            old->when |= spot.when;
            old->chance = max(old->chance, spot.chance);
            return;
        }
    }
    if (sDex->spotCount < MAX_SPOTS)
        sDex->spots[sDex->spotCount++] = spot;
}

static void FindSpots(void)
{
    u32 i, time;

    sDex->spotCount = 0;
    for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        u32 mapsec = Overworld_GetMapHeaderByGroupAndId(gWildMonHeaders[i].mapGroup, gWildMonHeaders[i].mapNum)->regionMapSectionId;

        for (time = 0; time < TIMES_OF_DAY_COUNT; time++)
        {
            const struct WildEncounterTypes *types = &gWildMonHeaders[i].encounterTypes[time];
            u32 when = (time == TIME_EVENING || time == TIME_NIGHT) ? SPOT_NIGHT : SPOT_DAY;

            LookAt(types->landMonsInfo, mapsec, WILD_AREA_LAND, when, sLandChances, ARRAY_COUNT(sLandChances));
            LookAt(types->waterMonsInfo, mapsec, WILD_AREA_WATER, when, sWaterChances, ARRAY_COUNT(sWaterChances));
            LookAt(types->rockSmashMonsInfo, mapsec, WILD_AREA_ROCKS, when, sWaterChances, ARRAY_COUNT(sWaterChances));
            LookAt(types->fishingMonsInfo, mapsec, WILD_AREA_FISHING, when, sFishingChances, ARRAY_COUNT(sFishingChances));
        }
    }
    for (i = 0; i < RAID_COUNT; i++)
    {
        const struct RaidBoss *raid = GetRaidData(i);

        if (raid == NULL || IS_RAID_NEST(i) || SpeciesToNationalPokedexNum(raid->species) != SpeciesToNationalPokedexNum(sDex->species) || raid->places[0].map == 0 || sDex->spotCount >= MAX_SPOTS)
            continue;
        sDex->spots[sDex->spotCount++] = (struct DexSpot){.mapsec = Overworld_GetMapHeaderByGroupAndId(raid->places[0].map >> 8, raid->places[0].map & 0xFF)->regionMapSectionId, .way = WILD_AREA_HIDDEN + 1};
    }
}

static void SetSpecies(u32 species)
{
    sDex->species = species;
    sDex->scroll = 0;
    sDex->evoCount = 0;
}

// ---------------------------------------------------------------- the pages

static void DrawInfo(void)
{
    u32 species = sDex->species, ratio = gSpeciesInfo[species].genderRatio;
    enum Type type1 = GetSpeciesType(species, 0), type2 = GetSpeciesType(species, 1);
    bool32 caught = HasFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
    u8 str[40], *end;

    UiKit_Card(6, 34, 76, 66, UC_CARD, UC_ACCENT);
    UiKit_Gem(12, 35, 64, UC_CARD2, UC_ACCENT2);
    UiKit_MonPic(species, sDex->shiny, 0xFF, 44, 67);

    UiKit_Card(86, 34, 148, 66, UC_CARD, UC_BORDER);
    UiKit_Text(94, 37, FONT_SMALL, gUiGrey, T2(sText_Height));
    StringCopy(Tenths(str, GetSpeciesHeight(species)), sText_Metres);
    UiKit_TextRight(228, 35, FONT_NORMAL, gUiWhite, str);
    UiKit_Text(94, 52, FONT_SMALL, gUiGrey, T2(sText_Weight));
    StringCopy(Tenths(str, GetSpeciesWeight(species)), sText_Kilos);
    UiKit_TextRight(228, 50, FONT_NORMAL, gUiWhite, str);
    UiKit_Text(94, 67, FONT_SMALL, gUiGrey, T2(sText_Gender));
    if (ratio == MON_GENDERLESS)
    {
        UiKit_TextRight(228, 65, FONT_NORMAL, gUiWhite, T2(sText_NoGender));
    }
    else
    {
        u32 female = ratio == MON_FEMALE ? 100 : (ratio * 100 + 127) / 254;

        end = StringCopy(Number(StringCopy(str, sText_MaleSign), 100 - female), sText_FemaleSign);
        Number(end, female);
        UiKit_TextRight(228, 67, FONT_SMALL, gUiWhite, str);
    }
    UiKit_TypeIcon(type1, 108, 90);
    if (type1 != type2)
        UiKit_TypeIcon(type2, 144, 90);
    if (caught)
        UiKit_Ball(216, 85);

    UiKit_Card(6, 102, 228, 43, UC_CARD, UC_BORDER);
    if (caught)
    {
        UiKit_TextBlock(13, 102, FONT_SMALL_NARROW, gUiWhite, GetSpeciesPokedexDescription(species), 214, 4, 10);
    }
    else
    {
        UiKit_Text(13, 106, FONT_NORMAL, gUiGrey, T2(sText_NotCaught));
    }
}

static u32 BaseStat(u32 species, u32 stat)
{
    switch (stat)
    {
    case STAT_HP:    return gSpeciesInfo[species].baseHP;
    case STAT_ATK:   return gSpeciesInfo[species].baseAttack;
    case STAT_DEF:   return gSpeciesInfo[species].baseDefense;
    case STAT_SPEED: return gSpeciesInfo[species].baseSpeed;
    case STAT_SPATK: return gSpeciesInfo[species].baseSpAttack;
    default:         return gSpeciesInfo[species].baseSpDefense;
    }
}

static u32 EvYield(u32 species, u32 stat)
{
    switch (stat)
    {
    case STAT_HP:    return gSpeciesInfo[species].evYield_HP;
    case STAT_ATK:   return gSpeciesInfo[species].evYield_Attack;
    case STAT_DEF:   return gSpeciesInfo[species].evYield_Defense;
    case STAT_SPEED: return gSpeciesInfo[species].evYield_Speed;
    case STAT_SPATK: return gSpeciesInfo[species].evYield_SpAttack;
    default:         return gSpeciesInfo[species].evYield_SpDefense;
    }
}

static void DrawStats(void)
{
    static const u8 sOrder[NUM_STATS] = {STAT_HP, STAT_ATK, STAT_DEF, STAT_SPATK, STAT_SPDEF, STAT_SPEED};
    u32 i, total = 0, weak = 0, species = sDex->species;
    enum Type type1 = GetSpeciesType(species, 0), type2 = GetSpeciesType(species, 1), type;
    u8 str[24], *end;

    UiKit_Card(6, 34, 132, 87, UC_CARD, UC_ACCENT);
    for (i = 0; i < NUM_STATS; i++)
    {
        u32 stat = sOrder[i], value = BaseStat(species, stat);
        s32 y = 35 + i * 12;

        total += value;
        UiKit_TextFit(13, y, FONT_SMALL, gUiGrey, TM_TEXT(sStatNames[stat][0], sStatNames[stat][1]), 38);
        UiKit_Number(72, y, FONT_SMALL, gUiWhite, value);
        UiKit_Bar(76, y + 4, 56, 6, value, 160, value < 50 ? UC_RED : value < 80 ? UC_GOLD : value < 110 ? UC_GREEN : UC_BLUE);
    }
    UiKit_Text(13, 106, FONT_SMALL, gUiAccent, T2(sText_Total));
    UiKit_Number(72, 106, FONT_SMALL, gUiAccent, total);
    end = StringCopy(str, T2(sText_Evs));
    for (i = 0; i < NUM_STATS; i++)
    {
        if (EvYield(species, sOrder[i]) == 0)
            continue;
        *end++ = CHAR_SPACE;
        end = Number(StringCopy(end, sText_Plus), EvYield(species, sOrder[i]));
        *end++ = CHAR_SPACE;
        StringCopy(end, TM_TEXT(sStatNames[sOrder[i]][0], sStatNames[sOrder[i]][1]));
        break;
    }
    UiKit_TextRight(132, 106, GetFontIdToFit(str, FONT_SMALL, 0, 56), gUiGrey, str);

    UiKit_Card(142, 34, 92, 87, UC_CARD, UC_BORDER);
    UiKit_Text(149, 35, FONT_SMALL, gUiAccent, T2(sText_Abilities));
    for (i = 0; i < NUM_ABILITY_SLOTS; i++)
    {
        enum Ability ability = GetSpeciesAbility(species, i);

        if (ability != ABILITY_NONE && (i == 0 || ability != GetSpeciesAbility(species, 0)))
            UiKit_TextFit(149, 47 + i * 12, FONT_SMALL, i == 2 ? gUiGold : gUiWhite, GetAbilityName(ability), 80);
    }
    UiKit_Text(149, 89, FONT_SMALL, gUiGrey, T2(sText_CatchRate));
    UiKit_Number(228, 89, FONT_SMALL, gUiWhite, gSpeciesInfo[species].catchRate);
    UiKit_Text(149, 103, FONT_SMALL, gUiGrey, T2(sText_Exp));
    UiKit_Number(228, 103, FONT_SMALL, gUiWhite, gSpeciesInfo[species].expYield);

    UiKit_Card(6, 123, 228, 22, UC_CARD, UC_BORDER);
    UiKit_Text(13, 127, FONT_SMALL, gUiGrey, T2(sText_WeakTo));
    for (type = TYPE_NORMAL; type < NUMBER_OF_MON_TYPES && weak < 5; type++)
    {
        uq4_12_t factor;

        if (type == TYPE_MYSTERY || type == TYPE_STELLAR)
            continue;
        factor = GetTypeModifier(type, type1);
        if (type1 != type2)
            factor = uq4_12_multiply(factor, GetTypeModifier(type, type2));
        if (factor > UQ_4_12(1.0))
            UiKit_TypeIcon(type, 76 + weak++ * 34, 134);
    }
}

static u8 *AddCondition(u8 *end, const struct EvolutionParam *param)
{
    switch (param->condition)
    {
    case IF_GENDER:
        return StringCopy(end, param->arg1 == MON_FEMALE ? T2(sText_Female) : T2(sText_Male));
    case IF_TIME:
        return StringCopy(end, param->arg1 == TIME_NIGHT ? T2(sText_Night) : param->arg1 == TIME_EVENING ? T2(sText_Dusk) : param->arg1 == TIME_MORNING ? T2(sText_Morning) : T2(sText_Day));
    case IF_NOT_TIME:
        return StringCopy(end, param->arg1 == TIME_NIGHT ? T2(sText_Day) : T2(sText_Night));
    case IF_MIN_FRIENDSHIP:
        return StringCopy(end, T2(sText_Friendship));
    case IF_ATK_GT_DEF:
        return StringCopy(end, T2(sText_AtkGtDef));
    case IF_ATK_EQ_DEF:
        return StringCopy(end, T2(sText_AtkEqDef));
    case IF_ATK_LT_DEF:
        return StringCopy(end, T2(sText_AtkLtDef));
    case IF_HOLD_ITEM:
        return StringCopy(StringCopy(end, T2(sText_Holds)), GetItemName(param->arg1));
    case IF_KNOWS_MOVE:
        return StringCopy(StringCopy(end, T2(sText_Knows)), GetMoveName(param->arg1));
    case IF_KNOWS_MOVE_TYPE:
        return StringCopy(end, T2(sText_KnowsType));
    case IF_SPECIES_IN_PARTY:
    case IF_TRADE_PARTNER_SPECIES:
        return StringCopy(StringCopy(end, T2(sText_With)), GetSpeciesName(param->arg1));
    case IF_IN_MAPSEC:
        return GetMapNameGeneric(StringCopy(end, T2(sText_At)), param->arg1);
    case IF_IN_MAP:
        return GetMapNameGeneric(StringCopy(end, T2(sText_At)), Overworld_GetMapHeaderByGroupAndId(param->arg1 >> 8, param->arg1 & 0xFF)->regionMapSectionId);
    case IF_WEATHER:
        return StringCopy(end, T2(sText_Weather));
    case IF_MIN_BEAUTY:
        return StringCopy(end, T2(sText_Beauty));
    case IF_CRITICAL_HITS_GE:
        return Number(StringCopy(end, T2(sText_Crits)), param->arg1);
    case IF_USED_MOVE_X_TIMES:
        return StringCopy(StringCopy(end, T2(sText_Uses)), GetMoveName(param->arg1));
    case IF_MIN_OVERWORLD_STEPS:
        return Number(StringCopy(end, T2(sText_Steps)), param->arg1);
    case IF_NATURE:
    case IF_AMPED_NATURE:
    case IF_LOW_KEY_NATURE:
        return StringCopy(end, T2(sText_Nature));
    case IF_BAG_ITEM_COUNT:
        return StringCopy(StringCopy(end, T2(sText_With)), GetItemName(param->arg1));
    case IF_PID_UPPER_MODULO_10_GT:
    case IF_PID_UPPER_MODULO_10_EQ:
    case IF_PID_UPPER_MODULO_10_LT:
    case IF_PID_MODULO_100_GT:
    case IF_PID_MODULO_100_EQ:
    case IF_PID_MODULO_100_LT:
        return StringCopy(end, T2(sText_Chance));
    default:
        return end;
    }
}

static void WriteEvo(u8 *str, const struct DexEvo *entry)
{
    const struct Evolution *evo = entry->evo;
    u8 *end = str;
    u32 i;

    *str = EOS;
    if (entry->isForm)
    {
        switch (entry->formMethod)
        {
        case FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM:
            StringCopy(StringCopy(str, T2(sText_Mega)), GetItemName(entry->item));
            return;
        case FORM_CHANGE_BATTLE_PRIMAL_REVERSION:
            StringCopy(StringCopy(str, T2(sText_Primal)), GetItemName(entry->item));
            return;
        case FORM_CHANGE_BATTLE_GIGANTAMAX:
            StringCopy(str, T2(sText_Giga));
            return;
        default:
            StringCopy(str, T2(sText_MegaMove));
            return;
        }
    }
    if (evo == NULL)
    {
        StringCopy(str, T2(sText_First));
        return;
    }
    switch (evo->method)
    {
    case EVO_LEVEL:
    case EVO_LEVEL_BATTLE_ONLY:
        if (evo->param > 1)
            end = Number(StringCopy(end, T2(sText_Level)), evo->param);
        else
            end = StringCopy(end, T2(sText_LevelUp));
        break;
    case EVO_TRADE:
        end = StringCopy(end, T2(sText_Trade));
        break;
    case EVO_ITEM:
        end = StringCopy(end, GetItemName(evo->param));
        break;
    case EVO_BATTLE_END:
        end = StringCopy(end, T2(sText_AfterBattle));
        break;
    case EVO_SPIN:
        end = StringCopy(end, T2(sText_Spin));
        break;
    case EVO_SPLIT_FROM_EVO:
        end = StringCopy(end, T2(sText_Split));
        break;
    default:
        end = StringCopy(end, T2(sText_SpecialWay));
        break;
    }
    for (i = 0; evo->params != NULL && evo->params[i].condition != CONDITIONS_END && i < 3; i++)
    {
        u8 *next = StringCopy(end, sText_Comma), *after = AddCondition(next, &evo->params[i]);

        if (after == next)
            *end = EOS;
        else
            end = after;
    }
}

static void DrawEvos(void)
{
    u32 i, top;
    u8 str[100];

    if (sDex->evoCount == 0)
    {
        FindEvos();
        for (i = 0; i < sDex->evoCount; i++)
        {
            if (sDex->evos[i].species == sDex->species)
                sDex->scroll = i;
        }
    }
    top = sDex->scroll < EVO_ROWS / 2 ? 0 : sDex->scroll - EVO_ROWS / 2;
    if (top + EVO_ROWS > sDex->evoCount)
        top = sDex->evoCount > EVO_ROWS ? sDex->evoCount - EVO_ROWS : 0;
    LoadMonIconPalettes();
    for (i = 0; i < EVO_ROWS && top + i < sDex->evoCount; i++)
    {
        const struct DexEvo *entry = &sDex->evos[top + i];
        bool32 chosen = top + i == sDex->scroll;
        s32 x = 6 + min(entry->depth, 3) * 12, y = 34 + i * 28;

        if (entry->depth != 0) // the branch it hangs on
        {
            UiKit_Line(x - 7, y - (i == 0 ? 0 : 2), x - 7, y + 13, UC_ACCENT);
            UiKit_Line(x - 7, y + 13, x, y + 13, UC_ACCENT);
        }
        UiKit_Card(x, y, 230 - x, 27, chosen ? UC_ACCENT2 : UC_CARD, chosen ? UC_ACCENT : UC_CARD2);
        CreateMonIcon(entry->species, chosen ? SpriteCB_MonIcon : SpriteCallbackDummy, x + 18, y + 10, 1, 0xFF);
        UiKit_TextFit(x + 38, y, FONT_NORMAL, entry->species == sDex->species ? gUiGold : gUiWhite, GetSpeciesName(entry->species), 180 - x);
        WriteEvo(str, entry);
        UiKit_TextFit(x + 38, y + 13, FONT_SMALL, chosen ? gUiWhite : gUiGrey, str, 186 - x);
    }
    UiKit_ScrollBar(34, 111, sDex->scroll, max(1, sDex->evoCount - 1));
}

static void DrawMoves(void)
{
    u32 i;
    u8 str[24];

    FindMoves();
    UiKit_Text(10, 33, FONT_SMALL, gUiAccent, sDex->moveKind == MOVES_LEVEL ? T2(sText_KindLevel) : sDex->moveKind == MOVES_TM ? T2(sText_KindTm) : T2(sText_KindEgg));
    UiKit_TextRight(200, 33, FONT_SMALL, gUiGrey, T2(sText_Power));
    UiKit_TextRight(228, 33, FONT_SMALL, gUiGrey, T2(sText_Accuracy));
    if (sDex->moveCount == 0)
        UiKit_TextCenter(120, 86, FONT_NORMAL, gUiGrey, T2(sText_NoneHere), 220);
    for (i = 0; i < MOVE_ROWS && sDex->scroll + i < sDex->moveCount; i++)
    {
        const struct DexMove *entry = &sDex->moves[sDex->scroll + i];
        enum Item item = GetTMHMItemIdFromMoveId(entry->move);
        u32 category = GetMoveCategory(entry->move);
        s32 y = 46 + i * 17;

        UiKit_Card(6, y, 224, 16, UC_CARD, UC_CARD2);
        if (sDex->moveKind == MOVES_LEVEL)
        {
            if (entry->level == 0)
                StringCopy(str, T2(sText_Evo));
            else
                Number(StringCopy(str, sText_LevelSign), entry->level);
        }
        else if (sDex->moveKind == MOVES_TM)
        {
            StringCopyN(str, GetItemName(item), 4)[0] = EOS;
        }
        else
        {
            StringCopy(str, entry->level ? COMPOUND_STRING("Tut.") : TM_TEXT(COMPOUND_STRING("Egg"), COMPOUND_STRING("Ei")));
        }
        UiKit_TextFit(12, y + 1, FONT_SMALL, gUiGrey, str, 26);
        UiKit_TypeIcon(GetMoveType(entry->move), 56, y + 8);
        // red = physical, blue = special, grey = status
        UiKit_Gem(76, y + 4, 8, category == DAMAGE_CATEGORY_PHYSICAL ? UC_RED : category == DAMAGE_CATEGORY_SPECIAL ? UC_BLUE : UC_GREY, UC_DEEP);
        UiKit_TextFit(88, y, FONT_NORMAL, gUiWhite, GetMoveName(entry->move), 88);
        if (GetMovePower(entry->move) > 1)
            UiKit_Number(200, y + 1, FONT_SMALL, gUiWhite, GetMovePower(entry->move));
        else
            UiKit_TextRight(200, y + 1, FONT_SMALL, gUiGrey, sText_Dash);
        if (GetMoveAccuracy(entry->move) != 0)
            UiKit_Number(226, y + 1, FONT_SMALL, gUiWhite, GetMoveAccuracy(entry->move));
        else
            UiKit_TextRight(226, y + 1, FONT_SMALL, gUiGrey, sText_Dash);
    }
    if (sDex->moveCount > MOVE_ROWS)
    {
        UiKit_ScrollBar(46, 100, sDex->scroll, (sDex->moveCount - MOVE_ROWS));
    }
}

static void DrawSpots(void)
{
    u32 i;
    u8 str[40];

    FindSpots();
    if (sDex->spotCount == 0)
    {
        UiKit_Card(6, 66, 228, 44, UC_CARD, UC_BORDER);
        UiKit_TextCenter(120, 72, FONT_NORMAL, gUiWhite, T2(sText_NoSpots), 214);
        UiKit_TextCenter(120, 90, FONT_SMALL, gUiGrey, T2(sText_EvolveIt), 214);
    }
    for (i = 0; i < SPOT_ROWS && sDex->scroll + i < sDex->spotCount; i++)
    {
        const struct DexSpot *spot = &sDex->spots[sDex->scroll + i];
        s32 y = 34 + i * 19;

        UiKit_Card(6, y, 224, 18, UC_CARD, UC_CARD2);
        GetMapNameGeneric(str, spot->mapsec);
        UiKit_TextFit(13, y + 1, FONT_NORMAL, gUiWhite, str, 96);
        switch (spot->way)
        {
        case WILD_AREA_LAND:    StringCopy(str, T2(sText_Grass)); break;
        case WILD_AREA_WATER:   StringCopy(str, T2(sText_Water)); break;
        case WILD_AREA_ROCKS:   StringCopy(str, T2(sText_Rocks)); break;
        case WILD_AREA_FISHING: StringCopy(str, T2(sText_Fishing)); break;
        case WILD_AREA_HIDDEN:  StringCopy(str, T2(sText_Hidden)); break;
        default:                StringCopy(str, T2(sText_Raid)); break;
        }
        UiKit_Text(113, y + 3, FONT_SMALL, spot->way > WILD_AREA_HIDDEN ? gUiPink : gUiAccent, str);
        if (spot->way > WILD_AREA_HIDDEN)
            continue;
        if (spot->way == WILD_AREA_LAND && spot->when != (SPOT_DAY | SPOT_NIGHT))
            UiKit_TextRight(196, y + 3, FONT_SMALL, spot->when == SPOT_NIGHT ? gUiAccent : gUiWhite, spot->when == SPOT_NIGHT ? T2(sText_Night) : T2(sText_Day));
        StringCopy(Number(str, spot->chance), sText_Percent);
        UiKit_TextRight(226, y + 3, FONT_SMALL, gUiGrey, str);
    }
    if (sDex->spotCount > SPOT_ROWS)
    {
        UiKit_ScrollBar(34, 112, sDex->scroll, (sDex->spotCount - SPOT_ROWS));
    }
}

static void DrawEntry(void)
{
    const u8 *tabs[PAGE_COUNT] = {T2(sText_TabInfo), T2(sText_TabStats), T2(sText_TabEvos), T2(sText_TabMoves), T2(sText_TabSpots)};
    u32 i;
    u8 str[16];

    UiKit_ResetSprites();
    UiKit_Clear();
    ConvertIntToDecimalStringN(StringCopy(str, T2(sText_No)), SpeciesToNationalPokedexNum(sDex->species), STR_CONV_MODE_LEADING_ZEROS, 4);
    UiKit_Header(GetSpeciesName(sDex->species), str);
    for (i = 0; i < PAGE_COUNT; i++)
    {
        UiKit_Chip(3 + i * 47, 20, 46, 12, i == sDex->page ? UC_ACCENT : UC_CARD);
        UiKit_TextCenter(26 + i * 47, 19, FONT_SMALL, i == sDex->page ? gUiDark : gUiGrey, tabs[i], 40);
    }
    switch (sDex->page)
    {
    case PAGE_INFO:
        UiKit_Footer(T2(sText_InfoHelp));
        DrawInfo();
        break;
    case PAGE_STATS:
        UiKit_Footer(T2(sText_PageHelp));
        DrawStats();
        break;
    case PAGE_EVOS:
        UiKit_Footer(T2(sText_EvoHelp));
        DrawEvos();
        break;
    case PAGE_MOVES:
        UiKit_Footer(T2(sText_MoveHelp));
        DrawMoves();
        break;
    case PAGE_SPOTS:
        UiKit_Footer(T2(sText_PageHelp));
        DrawSpots();
        break;
    }
    UiKit_Copy();
}

// ---------------------------------------------------------------- the buttons

static void MoveCursor(s32 step)
{
    s32 next = sDex->cursor + step;

    if (sDex->count == 0)
        return;
    if (next < 0)
        next = JOY_NEW(DPAD_ANY) ? sDex->count - 1 : sDex->cursor;
    else if (next >= sDex->count)
        next = sDex->cursor / GRID_COLUMNS != (sDex->count - 1) / GRID_COLUMNS ? sDex->count - 1 : JOY_NEW(DPAD_ANY) ? 0 : sDex->cursor;
    if (next == sDex->cursor)
        return;
    PlaySE(SE_DEX_SCROLL);
    sDex->cursor = next;
    KeepInSight();
    DrawList();
    UiKit_Copy();
    sDex->picWait = PIC_DELAY;
}

static void ShowList(void)
{
    sDex->state = STATE_LIST;
    ResetList();
    DrawList();
    DrawListPic();
    UiKit_Copy();
}

static void ChangeFilter(s32 step)
{
    u32 filters = FILTER_TYPES + NUMBER_OF_MON_TYPES - TYPE_NORMAL, number = sDex->count != 0 ? sDex->list[sDex->cursor] : 1;

    do
    {
        sDex->filter = (sDex->filter + step + filters) % filters;
    } while (sDex->filter == FILTER_TYPES + TYPE_MYSTERY - TYPE_NORMAL || sDex->filter == FILTER_TYPES + TYPE_STELLAR - TYPE_NORMAL);
    PlaySE(SE_DEX_PAGE);
    MakeList(number);
    ShowList();
}

static void HandleList(void)
{
    if (sDex->picWait != 0 && --sDex->picWait == 0)
        DrawListPic();
    if (JOY_REPEAT(DPAD_UP))
        MoveCursor(-GRID_COLUMNS);
    else if (JOY_REPEAT(DPAD_DOWN))
        MoveCursor(GRID_COLUMNS);
    else if (JOY_REPEAT(DPAD_LEFT))
        MoveCursor(-1);
    else if (JOY_REPEAT(DPAD_RIGHT))
        MoveCursor(1);
    else if (JOY_NEW(L_BUTTON))
        ChangeFilter(-1);
    else if (JOY_NEW(R_BUTTON))
        ChangeFilter(1);
    else if (JOY_NEW(A_BUTTON))
    {
        if (sDex->count == 0 || !HasFlag(sDex->list[sDex->cursor], FLAG_GET_SEEN))
        {
            PlaySE(SE_FAILURE);
            return;
        }
        PlaySE(SE_PIN);
        sDex->state = STATE_ENTRY;
        sDex->picWait = 0;
        SetSpecies(NationalPokedexNumToSpecies(sDex->list[sDex->cursor]));
        DrawEntry();
        PlayCry_Normal(sDex->species, 0);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_PC_OFF);
        UiKit_FadeOut();
        sDex->state = STATE_LEAVE;
    }
}

// the next one in the list that has been seen
static void NextPokemon(s32 step)
{
    s32 next = sDex->cursor;

    do
    {
        next += step;
        if (next < 0 || next >= sDex->count)
            return;
    } while (!HasFlag(sDex->list[next], FLAG_GET_SEEN));
    PlaySE(SE_DEX_SCROLL);
    sDex->cursor = next;
    KeepInSight();
    SetSpecies(NationalPokedexNumToSpecies(sDex->list[next]));
    DrawEntry();
}

static void Scroll(s32 step)
{
    s32 last = 0, next = sDex->scroll + step;

    if (sDex->page == PAGE_EVOS)
        last = sDex->evoCount - 1;
    else if (sDex->page == PAGE_MOVES)
        last = sDex->moveCount - MOVE_ROWS;
    else if (sDex->page == PAGE_SPOTS)
        last = sDex->spotCount - SPOT_ROWS;
    if (next < 0 || next > last)
        return;
    PlaySE(SE_DEX_SCROLL);
    sDex->scroll = next;
    DrawEntry();
}

static void GoToEvo(void)
{
    u32 species = sDex->evos[sDex->scroll].species, number = SpeciesToNationalPokedexNum(species), i;

    if (!HasFlag(number, FLAG_GET_SEEN))
    {
        PlaySE(SE_FAILURE);
        return;
    }
    PlaySE(SE_PIN);
    for (i = 0; i < sDex->count; i++)
    {
        if (sDex->list[i] == number)
        {
            sDex->cursor = i;
            KeepInSight();
        }
    }
    SetSpecies(species);
    sDex->page = PAGE_INFO;
    DrawEntry();
    PlayCry_Normal(species, 0);
}

static void HandleEntry(void)
{
    if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT))
    {
        PlaySE(SE_DEX_PAGE);
        sDex->page = (sDex->page + (JOY_REPEAT(DPAD_RIGHT) ? 1 : PAGE_COUNT - 1)) % PAGE_COUNT;
        sDex->scroll = 0;
        sDex->evoCount = 0;
        DrawEntry();
    }
    else if (JOY_REPEAT(L_BUTTON))
        NextPokemon(-1);
    else if (JOY_REPEAT(R_BUTTON))
        NextPokemon(1);
    else if (JOY_REPEAT(DPAD_UP))
        Scroll(-1);
    else if (JOY_REPEAT(DPAD_DOWN))
        Scroll(1);
    else if (JOY_NEW(SELECT_BUTTON) && sDex->page == PAGE_INFO)
    {
        PlaySE(SE_SELECT);
        sDex->shiny ^= TRUE;
        DrawEntry();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (sDex->page == PAGE_INFO)
        {
            PlayCry_Normal(sDex->species, 0);
        }
        else if (sDex->page == PAGE_EVOS)
        {
            GoToEvo();
        }
        else if (sDex->page == PAGE_MOVES)
        {
            PlaySE(SE_SELECT);
            sDex->moveKind = (sDex->moveKind + 1) % MOVE_KINDS;
            sDex->scroll = 0;
            DrawEntry();
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        ShowList();
    }
}

static void CB2_Dex(void)
{
    UiKit_Frame();
    if (gPaletteFade.active)
        return;
    switch (sDex->state)
    {
    case STATE_FADE_IN:
        sDex->state = STATE_LIST;
        break;
    case STATE_LIST:
        HandleList();
        break;
    case STATE_ENTRY:
        HandleEntry();
        break;
    case STATE_LEAVE:
        if (sDex->count != 0)
            sLastNumber = sDex->list[sDex->cursor];
        UiKit_Close();
        TRY_FREE_AND_SET_NULL(sDex);
        SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
        break;
    }
}

void CB2_Tourmaline_OpenDex(void)
{
    UiKit_SetArt(&gUiArt_Dex);
    UiKit_Open(&gUiTheme_Mint);
    sDex = AllocZeroed(sizeof(*sDex));
    sDex->seen = GetNationalPokedexCount(FLAG_GET_SEEN);
    sDex->caught = GetNationalPokedexCount(FLAG_GET_CAUGHT);
    MakeList(sLastNumber);
    ResetList();
    DrawList();
    DrawListPic();
    UiKit_Show();
    PlaySE(SE_PC_ON);
    SetMainCallback2(CB2_Dex);
}
