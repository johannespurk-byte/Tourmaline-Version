#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_gimmick.h"
#include "battle_interface.h"
#include "battle_message.h"
#include "battle_scripts.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "palette.h"
#include "util.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "tourmaline_difficulty.h"
#include "tourmaline_lang.h"
#include "tourmaline_totem.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

// Tourmaline: the engine of the totem battles (see include/tourmaline_totem.h). It does not use
// anything of the raids. What a totem does stands in src/data/tourmaline_totems.h.

#include "data/tourmaline_totems.h"

struct TotemState
{
    const struct TotemBattle *data;
    const struct TotemAction *action;   // the action that is happening right now
    const u8 *actionText;               // its default message
    u16 music;                          // MUS_... an action has changed to; 0 = none
    u16 lastCallTurn;
    u16 pulseTurn;                      // the turn of the last pulse
    s32 countedDamage;                  // the hit whose damage was already reduced (see AdjustDamage)
    bool8 active;
    bool8 finished;
    bool8 won;
    u8 id;
    u8 actionAnim;                      // its default animation
    bool8 opening;                      // the opening has not been shown yet
    u8 stagesDone;                      // one bit for each turning point
    u8 stagesPending;
    u8 shield;                          // % less damage
    u8 shieldHits;                      // hits it still takes; 0 = it holds
    bool8 shieldBroken;                 // its last hit: shatters after the move
    bool8 counted;
    bool8 victoryShown;
    bool8 catching;
    u8 target;                          // the next battler for the player steps of an action
    u8 calls;                           // how often the totem has called
    u8 nextPartner;                     // TOTEM_CALL_IN_ORDER / _CYCLE: the next partner in the list
    u8 orderedPartner;                  // an action calls this one (number in the list + 1)
    u8 partner;                         // the partner being called right now
    u8 slot;                            // its place in the enemy party
    bool8 called;                       // it has called at least once
    bool8 arriving;                     // the partner is being sent out: its Poké Ball stays invisible
    bool8 partnerOut;                   // a partner is on the field
    u8 partnersDown;                    // partners that were beaten
    u8 ragePending;
    u8 savedBattler;
    u8 savedAttacker;
    u8 savedTarget;
};

static EWRAM_DATA struct TotemState sTotem = {0};
static EWRAM_DATA const u8 *sTotemMessage = NULL;
static EWRAM_DATA u8 sTotemIntro[160] = {0};

#define DEFAULT_AURA_COLOR RGB(31, 22, 6)

// ---------------------------------------------------------------- texts

#define TEXT2(_name, _en, _de) \
    static const u8 _name##_EN[] = _(_en); \
    static const u8 _name##_DE[] = _(_de)
#define T2(_name) TM_TEXT(_name##_EN, _name##_DE)

TEXT2(sText_Intro,     "The totem Pokémon {B_OPPONENT_MON1_NAME}\nblocks your way!\p", "Das Totem-Pokémon {B_OPPONENT_MON1_NAME}\nversperrt dir den Weg!\p");
TEXT2(sText_Aura,      "The totem's aura flares up\naround {B_OPPONENT_MON1_NAME}!", "Die Totem-Aura lodert um\n{B_OPPONENT_MON1_NAME} auf!");
TEXT2(sText_Opening,   "The arena bends to the will\nof {B_OPPONENT_MON1_NAME}!", "Die Arena beugt sich dem\nWillen von {B_OPPONENT_MON1_NAME}!");
TEXT2(sText_Stage,     "The aura of {B_OPPONENT_MON1_NAME}\nis changing!", "Die Aura von {B_OPPONENT_MON1_NAME}\nwandelt sich!");
TEXT2(sText_Pulse,     "The totem's aura is pulsing!", "Die Totem-Aura pulsiert!");
TEXT2(sText_Rage,      "{B_OPPONENT_MON1_NAME} is enraged by\nthe fall of its ally!", "Der Fall seines Helfers macht\n{B_OPPONENT_MON1_NAME} rasend!");
TEXT2(sText_Protect,   "The totem's aura protects\n{B_OPPONENT_MON1_NAME}!", "Die Totem-Aura schützt\n{B_OPPONENT_MON1_NAME}!");
TEXT2(sText_Species,   "{B_BUFF1} took on the form\nof {B_BUFF2}!", "{B_BUFF1} nimmt die Gestalt\nvon {B_BUFF2} an!");
TEXT2(sText_Item,      "{B_OPPONENT_MON1_NAME} now holds\n{B_LAST_ITEM}!", "{B_OPPONENT_MON1_NAME} trägt jetzt\n{B_LAST_ITEM}!");
TEXT2(sText_Mega,      "The {B_LAST_ITEM} answers\nthe totem's aura!", "{B_LAST_ITEM} antwortet\nder Totem-Aura!");
TEXT2(sText_MegaDone,  "{B_OPPONENT_MON1_NAME} has Mega Evolved!", "{B_OPPONENT_MON1_NAME} hat sich\nmega-entwickelt!");
TEXT2(sText_Ability,   "The aura awakened the\nability {B_BUFF1}!", "Die Aura erweckt die\nFähigkeit {B_BUFF1}!");
TEXT2(sText_Stats,     "The aura strengthens\n{B_OPPONENT_MON1_NAME}!", "Die Aura stärkt\n{B_OPPONENT_MON1_NAME}!");
TEXT2(sText_StatsDown, "{B_OPPONENT_MON1_NAME} gives up\npart of its strength!", "{B_OPPONENT_MON1_NAME} gibt einen\nTeil seiner Kraft auf!");
TEXT2(sText_Recover,   "{B_OPPONENT_MON1_NAME} shook off\nits lowered stats!", "{B_OPPONENT_MON1_NAME} schüttelt seine\ngesenkten Werte ab!");
TEXT2(sText_Moves,     "{B_OPPONENT_MON1_NAME} recalls\nancient moves!", "{B_OPPONENT_MON1_NAME} erinnert sich\nan uralte Attacken!");
TEXT2(sText_Shield,    "A seal of light closes\naround {B_OPPONENT_MON1_NAME}!", "Ein Siegel aus Licht schließt\nsich um {B_OPPONENT_MON1_NAME}!");
TEXT2(sText_Shatter,   "The seal around {B_OPPONENT_MON1_NAME}\nshattered!", "Das Siegel um {B_OPPONENT_MON1_NAME}\nzerspringt!");
TEXT2(sText_Damage,    "The aura wears down\n{B_BUFF1}!", "Die Aura zehrt an\n{B_BUFF1}!");
TEXT2(sText_PlayerDown, "The aura weakens {B_BUFF1}!", "Die Aura schwächt {B_BUFF1}!");
TEXT2(sText_PlayerUp,  "The aura strengthens {B_BUFF1}!", "Die Aura stärkt {B_BUFF1}!");
TEXT2(sText_PlayerClear, "The aura takes the stat boosts\nof {B_BUFF1}!", "Die Aura nimmt {B_BUFF1}\nseine Statuswert-Boni!");
TEXT2(sText_Call,      "{B_OPPONENT_MON1_NAME} called\nfor help!", "{B_OPPONENT_MON1_NAME} ruft\num Hilfe!");
TEXT2(sText_Arrive,    "{B_BUFF1} came to\nthe totem's aid!", "{B_BUFF1} eilt dem\nTotem zu Hilfe!");
TEXT2(sText_PartnerAura, "{B_BUFF1} is surrounded\nby the totem's aura!", "Die Aura des Totems\numhüllt {B_BUFF1}!");
TEXT2(sText_Victory,   "The aura of {B_OPPONENT_MON1_NAME}\nfades away!", "Die Aura von {B_OPPONENT_MON1_NAME}\nerlischt!");
TEXT2(sText_TimeUp,    "The time of the trial is over!\n{B_OPPONENT_MON1_NAME} leaves.", "Die Zeit der Prüfung ist um!\n{B_OPPONENT_MON1_NAME} zieht sich zurück.");

TEXT2(sText_Offer1,    "A mighty totem Pokémon lives here:\n", "Hier lebt ein mächtiges Totem-Pokémon:\n");
TEXT2(sText_Offer2,    "!\pDo you want to face its trial?", "!\pWillst du dich seiner Prüfung stellen?");
TEXT2(sText_Decline,   "Come back when you are ready.", "Komm wieder, wenn du bereit bist.");
TEXT2(sText_Go,        "The totem awaits you.\nShow it what you've got!", "Das Totem erwartet dich.\nZeig ihm, was du kannst!");
TEXT2(sText_Cleared,   "You have passed the trial of\n", "Du hast die Prüfung von\n");
TEXT2(sText_Cleared2,  ".\nWell done!", "\nbestanden. Großartig!");
TEXT2(sText_Won,       "The totem recognises your strength!\nYou have passed its trial!", "Das Totem erkennt deine Stärke an!\nDu hast seine Prüfung bestanden!");
TEXT2(sText_Challenge, "\pAnd you mastered the special\nchallenge!", "\pUnd du hast die besondere\nHerausforderung gemeistert!");
TEXT2(sText_NoRoom,    "\pThere is no room for your rewards.\nMake room and try again!", "\pFür deine Belohnung ist kein Platz.\nMach Platz und versuch es noch mal!");

static const u8 *const sText_Weather[][2] =
{
    [TOTEM_WEATHER_RAIN]         = { COMPOUND_STRING("The aura calls down\na heavy rain!"),       COMPOUND_STRING("Die Aura ruft einen\nstarken Regen herbei!") },
    [TOTEM_WEATHER_SUN]          = { COMPOUND_STRING("The aura makes the\nsun blaze!"),           COMPOUND_STRING("Die Aura lässt die\nSonne lodern!") },
    [TOTEM_WEATHER_SANDSTORM]    = { COMPOUND_STRING("The aura whips up\na sandstorm!"),          COMPOUND_STRING("Die Aura entfacht\neinen Sandsturm!") },
    [TOTEM_WEATHER_HAIL]         = { COMPOUND_STRING("The aura brings\nhail!"),                   COMPOUND_STRING("Die Aura lässt es\nhageln!") },
    [TOTEM_WEATHER_SNOW]         = { COMPOUND_STRING("The aura makes\nit snow!"),                 COMPOUND_STRING("Die Aura lässt es\nschneien!") },
    [TOTEM_WEATHER_FOG]          = { COMPOUND_STRING("The aura shrouds the\narena in fog!"),      COMPOUND_STRING("Die Aura hüllt die\nArena in Nebel!") },
    [TOTEM_WEATHER_THUNDERSTORM] = { COMPOUND_STRING("The aura brews up\na thunderstorm!"),       COMPOUND_STRING("Die Aura braut ein\nGewitter zusammen!") },
    [TOTEM_WEATHER_AURORA]       = { COMPOUND_STRING("The aura dances across\nthe sky as an aurora!"), COMPOUND_STRING("Die Aura tanzt als\nPolarlicht am Himmel!") },
    [TOTEM_WEATHER_ECLIPSE]      = { COMPOUND_STRING("The aura darkens\nthe sun!"),               COMPOUND_STRING("Die Aura verfinstert\ndie Sonne!") },
};

static const u8 sWeatherIds[] =
{
    [TOTEM_WEATHER_RAIN]         = BATTLE_WEATHER_RAIN,
    [TOTEM_WEATHER_SUN]          = BATTLE_WEATHER_SUN,
    [TOTEM_WEATHER_SANDSTORM]    = BATTLE_WEATHER_SANDSTORM,
    [TOTEM_WEATHER_HAIL]         = BATTLE_WEATHER_HAIL,
    [TOTEM_WEATHER_SNOW]         = BATTLE_WEATHER_SNOW,
    [TOTEM_WEATHER_FOG]          = BATTLE_WEATHER_FOG,
    [TOTEM_WEATHER_THUNDERSTORM] = BATTLE_WEATHER_TM_THUNDERSTORM,
    [TOTEM_WEATHER_AURORA]       = BATTLE_WEATHER_TM_AURORA,
    [TOTEM_WEATHER_ECLIPSE]      = BATTLE_WEATHER_TM_ECLIPSE,
};

static const u8 *const sText_Terrain[][2] =
{
    [TOTEM_TERRAIN_GRASSY]   = { COMPOUND_STRING("Grass grows all over\nthe arena!"),          COMPOUND_STRING("In der ganzen Arena\nsprießt Gras!") },
    [TOTEM_TERRAIN_MISTY]    = { COMPOUND_STRING("Mist rises from the\nground of the arena!"), COMPOUND_STRING("Aus dem Boden der Arena\nsteigt Nebel auf!") },
    [TOTEM_TERRAIN_ELECTRIC] = { COMPOUND_STRING("The ground of the arena\nis crackling!"),    COMPOUND_STRING("Der Boden der Arena\nknistert vor Strom!") },
    [TOTEM_TERRAIN_PSYCHIC]  = { COMPOUND_STRING("The arena is filled\nwith psychic power!"),  COMPOUND_STRING("Psycho-Kraft erfüllt\ndie Arena!") },
    [TOTEM_TERRAIN_TOXIC]    = { COMPOUND_STRING("Acid floods the arena!"),                     COMPOUND_STRING("Säure flutet die Arena!") },
    [TOTEM_TERRAIN_MAGMA]    = { COMPOUND_STRING("Magma wells up in\nthe arena!"),             COMPOUND_STRING("Magma quillt in\nder Arena empor!") },
};

static const u8 sTerrainIds[] =
{
    [TOTEM_TERRAIN_GRASSY]   = B_TERRAIN_GRASSY,
    [TOTEM_TERRAIN_MISTY]    = B_TERRAIN_MISTY,
    [TOTEM_TERRAIN_ELECTRIC] = B_TERRAIN_ELECTRIC,
    [TOTEM_TERRAIN_PSYCHIC]  = B_TERRAIN_PSYCHIC,
    [TOTEM_TERRAIN_TOXIC]    = B_TERRAIN_TOXIC,
    [TOTEM_TERRAIN_MAGMA]    = B_TERRAIN_MAGMA,
};

static const u8 *const sText_Room[][2] =
{
    [TOTEM_ROOM_TRICK]  = { COMPOUND_STRING("The aura twists\nthe dimensions!"), COMPOUND_STRING("Die Aura verzerrt\ndie Dimensionen!") },
    [TOTEM_ROOM_WONDER] = { COMPOUND_STRING("The aura creates\na Wonder Room!"), COMPOUND_STRING("Die Aura erschafft\neinen Wunderraum!") },
    [TOTEM_ROOM_MAGIC]  = { COMPOUND_STRING("The aura creates\na Magic Room!"),  COMPOUND_STRING("Die Aura erschafft\neinen Magieraum!") },
};

static const u8 *const sText_PlayerStatus[][2] =
{
    [TOTEM_STATUS_POISON]    = { COMPOUND_STRING("{B_BUFF1} was poisoned!"),       COMPOUND_STRING("{B_BUFF1} wurde\nvergiftet!") },
    [TOTEM_STATUS_TOXIC]     = { COMPOUND_STRING("{B_BUFF1} was badly\npoisoned!"), COMPOUND_STRING("{B_BUFF1} wurde\nschwer vergiftet!") },
    [TOTEM_STATUS_BURN]      = { COMPOUND_STRING("{B_BUFF1} was burned!"),         COMPOUND_STRING("{B_BUFF1} wurde\nverbrannt!") },
    [TOTEM_STATUS_PARALYSIS] = { COMPOUND_STRING("{B_BUFF1} was paralyzed!"),      COMPOUND_STRING("{B_BUFF1} wurde\nparalysiert!") },
    [TOTEM_STATUS_SLEEP]     = { COMPOUND_STRING("{B_BUFF1} fell asleep!"),        COMPOUND_STRING("{B_BUFF1} ist\neingeschlafen!") },
    [TOTEM_STATUS_FREEZE]    = { COMPOUND_STRING("{B_BUFF1} was frozen\nsolid!"),  COMPOUND_STRING("{B_BUFF1} wurde\neingefroren!") },
    [TOTEM_STATUS_FROSTBITE] = { COMPOUND_STRING("{B_BUFF1} got frostbite!"),      COMPOUND_STRING("{B_BUFF1} hat\nErfrierungen!") },
};

// ---------------------------------------------------------------- helpers

static const struct TotemBattle *GetTotem(void)
{
    return sTotem.data;
}

static u32 TotemBattler(void)
{
    return GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
}

static u32 PartnerBattler(void)
{
    return GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
}

static bool32 IsPartnerAlive(void)
{
    return IsDoubleBattle() && IsBattlerAlive(PartnerBattler());
}

static struct Pokemon *TotemMon(void)
{
    return &gParties[B_TRAINER_OPPONENT_A][gBattlerPartyIndexes[TotemBattler()]];
}

static const u8 *PickText(const u8 *en, const u8 *de, const u8 *fallback)
{
    if (de != NULL && Tourmaline_IsGerman())
        return de;
    return en != NULL ? en : fallback;
}

static const u8 *PickPair(const u8 *const text[2])
{
    return TM_TEXT(text[0], text[1]);
}

static const u8 *GetTotemName(u32 id)
{
    return PickText(sTotems[id].name, sTotems[id].nameDE, sTotems[id].name);
}

static void SaveBattlers(void)
{
    sTotem.savedBattler = gBattleScripting.battler;
    sTotem.savedAttacker = gBattlerAttacker;
    sTotem.savedTarget = gBattlerTarget;
}

static void SetState(const struct TotemBattle *data, u32 id)
{
    memset(&sTotem, 0, sizeof(sTotem));
    sTotemMessage = NULL;
    sTotem.data = data;
    sTotem.id = id;
    sTotem.active = TRUE;
    sTotem.opening = TRUE;
}

// ---------------------------------------------------------------- save data

#define TOTEM_BIT_MIGRATED (TOURMALINE_MAX_TOTEMS - 1)
#define OLD_RAID_TOTEM_GENGAR 5

static bool32 GetTotemBit(u32 id)
{
    return (gSaveBlock1Ptr->tourmalineTotemBits[id / 8] >> (id % 8)) & 1;
}

static void SetTotemBit(u32 id)
{
    gSaveBlock1Ptr->tourmalineTotemBits[id / 8] |= 1 << (id % 8);
}

// The first totem used to be raid number 5. An older save has its win there: it moves over once,
// so that the number is free for a new raid.
void Tourmaline_MoveOldTotemWin(void)
{
    u8 *raids = gSaveBlock1Ptr->tourmalineRaidBits;

    if (GetTotemBit(TOTEM_BIT_MIGRATED))
        return;
    SetTotemBit(TOTEM_BIT_MIGRATED);
    if (raids[OLD_RAID_TOTEM_GENGAR / 8] & (1 << (OLD_RAID_TOTEM_GENGAR % 8)))
    {
        raids[OLD_RAID_TOTEM_GENGAR / 8] &= ~(1 << (OLD_RAID_TOTEM_GENGAR % 8));
        SetTotemBit(TOTEM_GENGAR);
    }
}

// ---------------------------------------------------------------- the Pokémon

static u32 GetStatus1(u32 status)
{
    switch (status)
    {
    case TOTEM_STATUS_POISON:    return STATUS1_POISON;
    case TOTEM_STATUS_TOXIC:     return STATUS1_TOXIC_POISON;
    case TOTEM_STATUS_BURN:      return STATUS1_BURN;
    case TOTEM_STATUS_PARALYSIS: return STATUS1_PARALYSIS;
    case TOTEM_STATUS_SLEEP:     return STATUS1_SLEEP_TURN(2 + Random() % 3);
    case TOTEM_STATUS_FREEZE:    return STATUS1_FREEZE;
    case TOTEM_STATUS_FROSTBITE: return STATUS1_FROSTBITE;
    default:                     return 0;
    }
}

static u32 ClampLevel(s32 level)
{
    return level < 1 ? 1 : (level > MAX_LEVEL ? MAX_LEVEL : level);
}

static void CreateTotemMon(struct Pokemon *mon, struct PokemonTemplate *template, const u8 *ivs, const u8 *evs, const u16 *moves, u32 hpPercent)
{
    u32 i;

    template->gender = MON_GENDER_RANDOM;
    template->origin = STATIC_WILDMON_ORIGIN;
    template->doNotUseDefaultAbility = TRUE;
    template->ignoreTotalEvCheck = TRUE;
    template->doNotUseDefaultShinyness = TRUE;
    for (i = 0; i < NUM_STATS; i++)
    {
        template->ivs[i] = ivs[i];
        template->evs[i] = evs[i];
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
        template->moves[i] = (moves[0] == MOVE_NONE) ? MOVE_DEFAULT : moves[i];

    ZeroMonData(mon);
    CreateMonFromTemplate(mon, template);

    if (hpPercent != 0 && hpPercent != 100)
    {
        u32 hp = GetMonData(mon, MON_DATA_MAX_HP) * hpPercent / 100;
        if (hp > 0xFFFF)
            hp = 0xFFFF;
        if (hp == 0)
            hp = 1;
        SetMonData(mon, MON_DATA_MAX_HP, &hp);
        SetMonData(mon, MON_DATA_HP, &hp);
    }
}

static void CreateTotem(const struct TotemBattle *totem)
{
    struct PokemonTemplate template = {0};
    s32 level = totem->level;
    s32 party = Tourmaline_GetPlayerMaxLevel();

    if (totem->levelMode == TOTEM_LEVEL_PARTY || (totem->levelMode == TOTEM_LEVEL_AT_LEAST && party > level))
        level = party;

    template.species = totem->species;
    template.level = ClampLevel(level + totem->levelOffset);
    template.heldItem = totem->heldItem;
    template.nature = totem->nature;
    template.abilityNum = totem->abilityNum;
    template.isShiny = totem->shiny;
    ZeroEnemyPartyMons();
    CreateTotemMon(&gParties[B_TRAINER_OPPONENT_A][0], &template, totem->ivs, totem->evs, totem->moves, totem->hpPercent);
}

static void CreatePartner(const struct TotemPartner *p, u32 slot)
{
    struct PokemonTemplate template = {0};
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][slot];
    s32 level = p->level;
    u32 status;

    if (level == 0)
        level = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_LEVEL) + (p->levelOffset != 0 ? p->levelOffset : -2);
    template.species = p->species;
    template.level = ClampLevel(level);
    template.heldItem = p->heldItem;
    template.nature = p->nature;
    template.abilityNum = p->abilityNum;
    template.isShiny = p->shiny;
    CreateTotemMon(mon, &template, p->ivs, p->evs, p->moves, p->hpPercent);
    status = GetStatus1(p->status);
    if (status != 0)
        SetMonData(mon, MON_DATA_STATUS, &status);
}

// the next partner to call, or 0xFF if none
static u32 PickPartner(void)
{
    const struct TotemBattle *totem = GetTotem();

    if (totem->numPartners == 0)
        return 0xFF;
    switch (totem->callOrder)
    {
    case TOTEM_CALL_RANDOM:
        return Random() % totem->numPartners;
    case TOTEM_CALL_CYCLE:
        return sTotem.nextPartner % totem->numPartners;
    case TOTEM_CALL_IN_ORDER:
    default:
        return sTotem.nextPartner < totem->numPartners ? sTotem.nextPartner : 0xFF;
    }
}

// ---------------------------------------------------------------- overworld

// special, VAR_0x8004 = totem id; use with waitstate
void Tourmaline_StartTotemBattle(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= TOTEM_COUNT || CountPartyAliveNonEggMons() == 0)
    {
        ScriptContext_Enable();
        return;
    }

    SetState(&sTotems[id], id);
    CreateTotem(&sTotems[id]);
    // .callAtStart: the first partner is already at its side when the battle begins
    if (sTotems[id].callAtStart && sTotems[id].numPartners > 0)
    {
        sTotem.partner = PickPartner();
        sTotem.slot = 1;
        sTotem.calls = 1;
        sTotem.nextPartner = 1;
        sTotem.called = TRUE;
        sTotem.partnerOut = TRUE;
        CreatePartner(&sTotems[id].partners[sTotem.partner], 1);
    }
    BattleSetup_StartScriptedDoubleWildBattle();
}

// battle_setup.c, when a scripted wild battle ends
void Tourmaline_OnTotemBattleEnd(void)
{
    if (!sTotem.active)
        return;
    sTotem.active = FALSE;
    sTotem.arriving = FALSE;
    sTotem.catching = FALSE;
    sTotem.finished = TRUE;
    sTotem.won = (gBattleOutcome == B_OUTCOME_WON || gBattleOutcome == B_OUTCOME_CAUGHT);
}

static bool32 HasMetChallenge(const struct TotemChallenge *challenge)
{
    if (challenge->withinTurns == 0 && !challenge->noFaints)
        return FALSE;
    if (challenge->withinTurns != 0 && gBattleResults.battleTurnCounter + 1 > challenge->withinTurns)
        return FALSE;
    if (challenge->noFaints && gBattleResults.playerFaintCounter != 0)
        return FALSE;
    return TRUE;
}

// specialvar: TRUE if the totem just fought was beaten. gStringVar4 then tells what the player got.
bool8 Tourmaline_FinishTotem(void)
{
    const struct TotemBattle *totem = GetTotem();
    const struct SecretCodeReward *rewards;
    bool32 won = sTotem.finished && sTotem.won;

    sTotem.finished = FALSE;
    sTotem.won = FALSE;
    if (!won)
        return FALSE;

    Tourmaline_MoveOldTotemWin();
    StringCopy(gStringVar4, PickText(totem->wonText, totem->wonTextDE, T2(sText_Won)));
    rewards = GetTotemBit(sTotem.id) ? totem->repeatRewards : totem->rewards;
    if (rewards[0].type != CODE_REWARD_NONE
     && (!Tourmaline_HasRoomForRewards(rewards) || !Tourmaline_GiveRewards(rewards, gStringVar4)))
    {
        StringAppend(gStringVar4, T2(sText_NoRoom));
        return TRUE;
    }
    if (!GetTotemBit(sTotem.id) && HasMetChallenge(&totem->challenge))
    {
        StringAppend(gStringVar4, T2(sText_Challenge));
        if (totem->challenge.rewards[0].type != CODE_REWARD_NONE && Tourmaline_HasRoomForRewards(totem->challenge.rewards))
            Tourmaline_GiveRewards(totem->challenge.rewards, gStringVar4);
    }
    SetTotemBit(sTotem.id);
    return TRUE;
}

// specialvar, VAR_0x8004 = totem id: TRUE if it was beaten and cannot be fought again
bool8 Tourmaline_IsTotemCleared(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= TOTEM_COUNT)
        return TRUE;
    Tourmaline_MoveOldTotemWin();
    return GetTotemBit(id) && !sTotems[id].repeatable;
}

// special, VAR_0x8004 = totem id, VAR_0x8005 = TOTEM_TEXT_*: puts the text into gStringVar4
void Tourmaline_BufferTotemText(void)
{
    u32 id = gSpecialVar_0x8004;
    const struct TotemBattle *totem;
    const u8 *own;

    if (id >= TOTEM_COUNT)
        id = 0;
    totem = &sTotems[id];

    switch (gSpecialVar_0x8005)
    {
    case TOTEM_TEXT_OFFER:
        own = PickText(totem->offerText, totem->offerTextDE, NULL);
        if (own == NULL)
        {
            StringCopy(gStringVar4, T2(sText_Offer1));
            StringAppend(gStringVar4, GetTotemName(id));
            own = T2(sText_Offer2);
            StringAppend(gStringVar4, own);
            return;
        }
        break;
    case TOTEM_TEXT_DECLINE:
        own = PickText(totem->declineText, totem->declineTextDE, T2(sText_Decline));
        break;
    case TOTEM_TEXT_GO:
        own = PickText(totem->goText, totem->goTextDE, T2(sText_Go));
        break;
    case TOTEM_TEXT_CLEARED:
    default:
        own = PickText(totem->clearedText, totem->clearedTextDE, NULL);
        if (own == NULL)
        {
            StringCopy(gStringVar4, T2(sText_Cleared));
            StringAppend(gStringVar4, GetTotemName(id));
            StringAppend(gStringVar4, T2(sText_Cleared2));
            return;
        }
        break;
    }
    StringCopy(gStringVar4, own);
}

// ---------------------------------------------------------------- battle: rules and looks

bool32 Tourmaline_IsTotemActive(void)
{
    return sTotem.active;
}

bool32 Tourmaline_TotemPlayerSolo(void)
{
    return sTotem.active && !GetTotem()->playerDouble;
}

bool32 Tourmaline_TotemAllowsBag(void)
{
    return !GetTotem()->noBag;
}

bool32 Tourmaline_TotemAllowsRun(void)
{
    return GetTotem()->allowRun;
}

bool32 Tourmaline_TotemIsSmart(void)
{
    return sTotem.active && !GetTotem()->simpleAi;
}

static u32 GetPlayerGimmicks(void)
{
    u32 gimmicks = GetTotem()->playerGimmicks;

    if (gimmicks == 0)
        return TOTEM_GIMMICK_MEGA | TOTEM_GIMMICK_Z | TOTEM_GIMMICK_ULTRA_BURST;
    return gimmicks & TOTEM_GIMMICK_ALL;
}

static u32 GetGimmickBit(u32 gimmick)
{
    switch (gimmick)
    {
    case GIMMICK_MEGA:        return TOTEM_GIMMICK_MEGA;
    case GIMMICK_Z_MOVE:      return TOTEM_GIMMICK_Z;
    case GIMMICK_ULTRA_BURST: return TOTEM_GIMMICK_ULTRA_BURST;
    case GIMMICK_DYNAMAX:     return TOTEM_GIMMICK_DYNAMAX;
    case GIMMICK_TERA:        return TOTEM_GIMMICK_TERA;
    }
    return 0;
}

bool32 Tourmaline_TotemAllowsTeraAndDynamax(void)
{
    return sTotem.active && (GetPlayerGimmicks() & (TOTEM_GIMMICK_DYNAMAX | TOTEM_GIMMICK_TERA));
}

// TRUE: the battler may not use this gimmick. The totem never uses one on its own.
bool32 Tourmaline_TotemBlocksGimmick(u32 battler, u32 gimmick)
{
    if (!sTotem.active)
        return FALSE;
    return !IsOnPlayerSide(battler) || !(GetPlayerGimmicks() & GetGimmickBit(gimmick));
}

// TRUE: the totem lends the player this power (Dynamax Band and Tera Orb are not needed)
bool32 Tourmaline_TotemGrantsGimmick(u32 battler, u32 gimmick)
{
    return sTotem.active && IsOnPlayerSide(battler)
        && (gimmick == GIMMICK_DYNAMAX || gimmick == GIMMICK_TERA)
        && (GetPlayerGimmicks() & GetGimmickBit(gimmick));
}

bool32 Tourmaline_TotemHidesBall(u32 battler)
{
    return sTotem.active && sTotem.arriving && battler == PartnerBattler();
}

u32 Tourmaline_GetTotemEnvironment(void)
{
    static const u8 sEnvironments[TOTEM_ARENA_COUNT] =
    {
        [TOTEM_ARENA_NIGHT]  = BATTLE_ENVIRONMENT_TOTEM_NIGHT,
        [TOTEM_ARENA_JUNGLE] = BATTLE_ENVIRONMENT_TOTEM_JUNGLE,
        [TOTEM_ARENA_FIRE]   = BATTLE_ENVIRONMENT_TOTEM_FIRE,
        [TOTEM_ARENA_SEA]    = BATTLE_ENVIRONMENT_TOTEM_SEA,
    };
    u32 arena = GetTotem()->arena;

    if (arena >= TOTEM_ARENA_MAP)
        return gBattleEnvironment;
    return sEnvironments[arena];
}

u16 Tourmaline_GetTotemMusic(void)
{
    if (sTotem.music != 0)
        return sTotem.music;
    if (GetTotem()->music != 0)
        return GetTotem()->music;
    return MUS_TM_VS_TOTEM;
}

u16 Tourmaline_GetTotemAuraColor(void)
{
    if (sTotem.data == NULL || sTotem.data->auraColor == 0)
        return DEFAULT_AURA_COLOR;
    return sTotem.data->auraColor;
}

// battle_bg.c: the text box and the menus take on the colour of the aura
void Tourmaline_TotemTintPalettes(u32 firstPalette, u32 numPalettes)
{
    if (!sTotem.active)
        return;
    BlendPalette(BG_PLTT_ID(firstPalette), numPalettes * 16, 5, Tourmaline_GetTotemAuraColor());
    CpuCopy16(&gPlttBufferFaded[BG_PLTT_ID(firstPalette)], &gPlttBufferUnfaded[BG_PLTT_ID(firstPalette)],
              PLTT_SIZEOF(numPalettes * 16));
}

// battle_interface.c: the HP bar shows where its next turning points are. tile is one of the
// 6 tiles of the bar (48 pixels), 8x8 pixels at 4 bits each. The marks are yellow.
#define TOTEM_MARK_COLOR 12
void Tourmaline_TotemMarkHpBar(u32 battler, u32 tileId, u8 *tile)
{
    u32 i, y;

    if (!sTotem.active || sTotem.catching || battler != TotemBattler())
        return;
    for (i = 0; i < GetTotem()->numStages; i++)
    {
        u32 mark = GetTotem()->stages[i].belowHp;
        u32 px = mark * 48 / 100;

        if (mark == 0 || mark >= 100 || (sTotem.stagesDone & (1 << i)) || px / 8 != tileId)
            continue;
        for (y = 1; y <= 6; y++)
        {
            u8 *b = &tile[y * 4 + (px % 8) / 2];
            if (px & 1)
                *b = (*b & 0x0F) | (TOTEM_MARK_COLOR << 4);
            else
                *b = (*b & 0xF0) | TOTEM_MARK_COLOR;
        }
    }
}

const u8 *Tourmaline_GetTotemIntroMessage(void)
{
    StringCopy(sTotemIntro, PickText(GetTotem()->intro, GetTotem()->introDE, T2(sText_Intro)));
    return sTotemIntro;
}

const u8 *Tourmaline_GetTotemBattleMessage(void)
{
    return sTotemMessage != NULL ? sTotemMessage : T2(sText_Protect);
}

// ---------------------------------------------------------------- battle: damage

// Called wherever the totem loses HP, for each hit first for the HP bar and then for the real HP.
// Its shield, a partner at its side and the damage cap take something off; turning points that
// are still open keep it alive and start after the current move.
s32 Tourmaline_TotemAdjustDamage(u32 battler, s32 damage, bool32 isMove)
{
    const struct TotemBattle *totem;
    s32 hp, maxHp, floor = 0;
    u32 i;

    if (!sTotem.active || sTotem.catching || damage <= 0 || battler != TotemBattler())
        return damage;
    totem = GetTotem();
    hp = gBattleMons[battler].hp;
    maxHp = gBattleMons[battler].maxHP;

    if (sTotem.counted && damage == sTotem.countedDamage)
    {
        sTotem.counted = FALSE; // the second time for the same hit
        return damage;
    }

    if (sTotem.shield != 0)
    {
        damage = damage * (100 - sTotem.shield) / 100;
        if (isMove && sTotem.shieldHits != 0 && --sTotem.shieldHits == 0)
        {
            sTotem.shield = 0; // this hit still meets the shield, the next one does not
            sTotem.shieldBroken = TRUE;
        }
    }
    if (totem->partnerGuard != 0 && sTotem.partnerOut && IsPartnerAlive())
        damage = damage * (100 - min(totem->partnerGuard, 100)) / 100;
    if (totem->damageCap != 0 && damage > maxHp * totem->damageCap / 100)
        damage = maxHp * totem->damageCap / 100;
    if (damage < 1)
        damage = 1;

    for (i = 0; i < totem->numStages; i++)
    {
        const struct TotemStage *stage = &totem->stages[i];
        s32 mark = 0;

        if (sTotem.stagesDone & (1 << i))
            continue;
        if (stage->belowHp != 0)
            mark = stage->holdAtHp ? max(1, maxHp * stage->belowHp / 100) : 1;
        else if (stage->lastStand)
            mark = 1;
        if (mark > floor)
            floor = mark;
    }
    if (hp - damage < floor)
    {
        bool32 beaten = (damage >= hp);

        damage = hp > floor ? hp - floor : 0;
        for (i = 0; beaten && i < totem->numStages; i++)
        {
            if (totem->stages[i].lastStand && !(sTotem.stagesDone & (1 << i)))
            {
                sTotem.stagesPending |= 1 << i;
                break; // one at a time
            }
        }
    }
    for (i = 0; i < totem->numStages; i++)
    {
        if (totem->stages[i].belowHp != 0 && !(sTotem.stagesDone & (1 << i))
         && (hp - damage) * 100 <= maxHp * totem->stages[i].belowHp)
            sTotem.stagesPending |= 1 << i;
    }
    sTotem.counted = TRUE;
    sTotem.countedDamage = damage;
    return damage;
}

bool32 Tourmaline_TotemIsImmune(u32 battler, u32 immunity)
{
    if (!sTotem.active || sTotem.catching || battler != TotemBattler() || !(GetTotem()->immune & immunity))
        return FALSE;
    return TRUE;
}

// battle_util.c, RecalcBattlerStats: a Mega Evolution or other form change must not take its
// raised HP away
void Tourmaline_TotemKeepHp(u32 battler, struct Pokemon *mon, u32 hp, u32 maxHp)
{
    if (!sTotem.active || sTotem.catching || battler != TotemBattler())
        return;
    if (GetTotem()->hpPercent == 0 || GetTotem()->hpPercent == 100)
        return;
    SetMonData(mon, MON_DATA_MAX_HP, &maxHp);
    SetMonData(mon, MON_DATA_HP, &hp);
}

// ---------------------------------------------------------------- battle: what happens when

static u32 PickAnim(u32 own, u32 normal)
{
    return own != 0 ? own : normal;
}

static void QueueAction(const struct TotemAction *action, const u8 *text, u32 anim)
{
    sTotem.action = action;
    sTotem.actionText = text;
    sTotem.actionAnim = anim;
    sTotem.target = 0;
    SaveBattlers();
}

// battle_main.c, FIRST_TURN_EVENTS_START: the player fights alone; set abilities
void Tourmaline_TotemOnBattleStart(void)
{
    u32 battler;

    if (!sTotem.active)
        return;
    if (IsDoubleBattle() && !GetTotem()->playerDouble)
    {
        battler = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
        gAbsentBattlerFlags |= 1u << battler;
        gBattleMons[battler].hp = 0;
    }
    // an empty place is not on the field: nothing may hit it or make it faint
    for (battler = 0; battler < gBattlersCount; battler++)
    {
        if (gAbsentBattlerFlags & (1u << battler))
            gBattleStruct->battlerState[battler].notOnField = TRUE;
    }
    if (GetTotem()->ability != ABILITY_NONE)
        gBattleMons[TotemBattler()].ability = GetTotem()->ability;
    if (sTotem.partnerOut && IsPartnerAlive()
     && GetTotem()->partners[sTotem.partner].ability != ABILITY_NONE)
        gBattleMons[PartnerBattler()].ability = GetTotem()->partners[sTotem.partner].ability;
}

// The player's empty place always points to the same Pokémon as the one that fights. Otherwise the
// party menu would say that a Pokémon which has been switched out is still in battle.
void Tourmaline_TotemSyncSolo(void)
{
    if (Tourmaline_TotemPlayerSolo() && IsDoubleBattle())
        gBattlerPartyIndexes[GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT)] = gBattlerPartyIndexes[GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)];
}

// battle_main.c, before the first turn: TRUE once
bool32 Tourmaline_TotemOpeningPending(void)
{
    if (!sTotem.active || !sTotem.opening || !IsBattlerAlive(TotemBattler()))
        return FALSE;
    sTotem.opening = FALSE;
    QueueAction(&GetTotem()->opening, T2(sText_Opening), TOTEM_ANIM_NONE);
    return TRUE;
}

// after a move and at the end of a turn. TRUE = a battle script was started
bool32 Tourmaline_TotemStagePending(void)
{
    u32 i;

    if (!sTotem.active || sTotem.catching || gBattleOutcome != 0 || !IsBattlerAlive(TotemBattler()))
        return FALSE;
    if (sTotem.shieldBroken)
    {
        sTotem.shieldBroken = FALSE;
        QueueAction(NULL, NULL, TOTEM_ANIM_NONE);
        gBattleScripting.battler = TotemBattler();
        sTotemMessage = T2(sText_Shatter);
        BattleScriptCall(BattleScript_TourmalineTotemShatter);
        return TRUE;
    }
    for (i = 0; i < GetTotem()->numStages; i++)
    {
        if (!(sTotem.stagesPending & (1 << i)))
            continue;
        sTotem.stagesPending &= ~(1 << i);
        if (sTotem.stagesDone & (1 << i))
            continue;
        sTotem.stagesDone |= 1 << i;
        QueueAction(&GetTotem()->stages[i].action, T2(sText_Stage), PickAnim(GetTotem()->anims.stage, B_ANIM_TM_TOTEM_STAGE));
        BattleScriptCall(BattleScript_TourmalineTotemAction);
        return TRUE;
    }
    return FALSE;
}

static bool32 IsPulseDue(void)
{
    const struct TotemPulse *pulse = &GetTotem()->pulse;
    u32 battler = TotemBattler();
    u32 first = pulse->firstTurn != 0 ? pulse->firstTurn : pulse->everyTurns;

    if (pulse->everyTurns == 0 || sTotem.pulseTurn == gBattleTurnCounter || gBattleTurnCounter < first)
        return FALSE;
    if ((gBattleTurnCounter - first) % pulse->everyTurns != 0)
        return FALSE;
    if (pulse->onlyBelowHp != 0 && gBattleMons[battler].hp * 100 > gBattleMons[battler].maxHP * pulse->onlyBelowHp)
        return FALSE;
    return !pulse->onlyWithPartner || IsPartnerAlive();
}

// a free place in the enemy party: empty, or a partner that was beaten
static u32 FindPartnerSlot(void)
{
    u32 i, inBattle = gBattlerPartyIndexes[PartnerBattler()];

    for (i = 1; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_SPECIES) == SPECIES_NONE)
            return i;
    }
    for (i = 1; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_HP) == 0
         && (i != inBattle || !IsPartnerAlive()))
            return i;
    }
    return PARTY_SIZE;
}

static bool32 MayCall(void)
{
    const struct TotemBattle *totem = GetTotem();
    u32 battler = TotemBattler();

    if (!IsDoubleBattle() || IsPartnerAlive() || FindPartnerSlot() >= PARTY_SIZE)
        return FALSE;
    if (sTotem.orderedPartner != 0)
        return TRUE;
    if (sTotem.calls >= (totem->maxCalls ? totem->maxCalls : totem->numPartners) || PickPartner() == 0xFF)
        return FALSE;
    if (gBattleTurnCounter < totem->firstCallTurn)
        return FALSE;
    if (sTotem.called && gBattleTurnCounter < sTotem.lastCallTurn + max(1, totem->turnsBetweenCalls))
        return FALSE;
    if (totem->callBelowHp != 0 && gBattleMons[battler].hp * 100 > gBattleMons[battler].maxHP * totem->callBelowHp)
        return FALSE;
    return totem->callChance == 0 || (Random() % 100) < totem->callChance;
}

static void StartCall(void)
{
    if (sTotem.orderedPartner != 0)
    {
        sTotem.partner = sTotem.orderedPartner - 1;
        sTotem.orderedPartner = 0;
        if (sTotem.partner == sTotem.nextPartner)
            sTotem.nextPartner++;
    }
    else
    {
        sTotem.partner = PickPartner();
        sTotem.calls++;
        sTotem.nextPartner++;
    }
    sTotem.slot = FindPartnerSlot();
    sTotem.called = TRUE;
    sTotem.lastCallTurn = gBattleTurnCounter;
    CreatePartner(&GetTotem()->partners[sTotem.partner], sTotem.slot);
    SaveBattlers();
    BattleScriptCall(BattleScript_TourmalineTotemCall);
}

// battle_end_turn.c: at the end of every turn, again and again until it returns FALSE.
// TRUE = a battle script was started
bool32 Tourmaline_TotemEndTurn(void)
{
    const struct TotemBattle *totem = GetTotem();
    u32 i, battler = TotemBattler();

    if (!sTotem.active || gBattleOutcome != 0)
        return FALSE;
    if (sTotem.partnerOut && !IsPartnerAlive())
    {
        sTotem.partnerOut = FALSE;
        sTotem.partnersDown++;
        sTotem.ragePending = totem->hasRage;
    }
    if (!IsBattlerAlive(battler))
        return FALSE;

    if (sTotem.ragePending)
    {
        sTotem.ragePending = FALSE;
        QueueAction(&totem->rage, T2(sText_Rage), PickAnim(totem->anims.rage, B_ANIM_TM_TOTEM_RAGE));
        BattleScriptCall(BattleScript_TourmalineTotemAction);
        return TRUE;
    }

    for (i = 0; i < totem->numStages; i++)
    {
        const struct TotemStage *stage = &totem->stages[i];

        if ((stage->atTurn != 0 && gBattleTurnCounter >= stage->atTurn)
         || (stage->partnersDown != 0 && sTotem.partnersDown >= stage->partnersDown)
         || (stage->belowHp != 0 && gBattleMons[battler].hp * 100 <= gBattleMons[battler].maxHP * stage->belowHp))
            sTotem.stagesPending |= (1 << i) & ~sTotem.stagesDone;
    }
    if (Tourmaline_TotemStagePending())
        return TRUE;

    if (totem->turnLimit != 0 && gBattleTurnCounter >= totem->turnLimit)
    {
        BattleScriptCall(BattleScript_TourmalineTotemTimeUp);
        return TRUE;
    }
    if (IsPulseDue())
    {
        sTotem.pulseTurn = gBattleTurnCounter;
        QueueAction(&totem->pulse.action, T2(sText_Pulse), PickAnim(totem->anims.pulse, B_ANIM_TM_TOTEM_ARRIVE));
        BattleScriptCall(BattleScript_TourmalineTotemAction);
        return TRUE;
    }
    if (MayCall())
    {
        StartCall();
        return TRUE;
    }
    return FALSE;
}

// NoAliveMonsForOpponent: once the totem is beaten, its partners flee
bool32 Tourmaline_TotemOpponentLost(void)
{
    if (!sTotem.active || GetTotem()->partnersStay)
        return FALSE;
    return GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_HP) == 0;
}

// battle_script_commands.c, when a Pokémon faints: TRUE once, for the totem
bool32 Tourmaline_TotemVictoryPending(u32 battler)
{
    if (!sTotem.active || sTotem.victoryShown || battler != TotemBattler())
        return FALSE;
    sTotem.victoryShown = TRUE;
    QueueAction(NULL, NULL, TOTEM_ANIM_NONE);
    return TRUE;
}

// ---------------------------------------------------------------- battle: catching it

bool32 Tourmaline_TotemVictoryCatch(void)
{
    return sTotem.active && GetTotem()->catchMode != TOTEM_CATCH_NONE
        && (sTotem.catching || gBattleMons[TotemBattler()].hp == 0);
}

bool32 Tourmaline_TotemVictoryCatchGuaranteed(void)
{
    return Tourmaline_TotemVictoryCatch() && GetTotem()->catchMode == TOTEM_CATCH_GUARANTEED;
}

// The totem has been beaten and may be caught: its partner flees, and from now on it has its
// normal HP again.
void Tourmaline_TotemPrepareCatch(u32 battler)
{
    u32 partner = PartnerBattler();

    if (!sTotem.active || battler != TotemBattler())
        return;
    sTotem.catching = TRUE;
    if (!IsPartnerAlive())
        return;
    gAbsentBattlerFlags |= 1u << partner;
    gBattleStruct->battlerState[partner].notOnField = TRUE;
    gBattleMons[partner].hp = 0;
    SetMonData(GetBattlerMon(partner), MON_DATA_HP, &gBattleMons[partner].hp);
    SetHealthboxSpriteInvisible(gHealthboxSpriteIds[partner]);
    gSprites[gBattlerSpriteIds[partner]].invisible = TRUE;
}

bool32 Tourmaline_TotemCatching(void)
{
    return sTotem.active && sTotem.catching;
}

// ---------------------------------------------------------------- battle: the steps of the scripts
// Each step returns FALSE if there is nothing to do; the script then jumps on.

static bool32 Step_Anim(u32 own, u32 normal)
{
    u32 anim = PickAnim(own, normal);

    gBattleScripting.animArg1 = anim;
    gBattleScripting.animArg2 = 0;
    return anim != TOTEM_ANIM_NONE;
}

static bool32 AddStages(u32 battler, const s8 *stages)
{
    bool32 changed = FALSE;
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        s32 stage = gBattleMons[battler].statStages[stat] + stages[stat];

        stage = min(MAX_STAT_STAGE, max(MIN_STAT_STAGE, stage));
        if (stage != gBattleMons[battler].statStages[stat])
            changed = TRUE;
        gBattleMons[battler].statStages[stat] = stage;
    }
    return changed;
}

static s32 SumStages(const s8 *stages)
{
    s32 sum = 0;
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
        sum += stages[stat];
    return sum;
}

static void SetStatAnim(s32 sum)
{
    gBattleScripting.animArg1 = sum < 0 ? STAT_ANIM_MULTIPLE_MINUS1 : STAT_ANIM_MULTIPLE_PLUS1;
    gBattleScripting.animArg2 = 0;
}

static bool32 Step_Aura(void)
{
    const struct TotemBattle *totem = GetTotem();
    bool32 changed;

    if (sTotem.partnerOut && IsPartnerAlive())
        AddStages(PartnerBattler(), totem->partners[sTotem.partner].aura);
    changed = AddStages(TotemBattler(), totem->aura);
    SetStatAnim(SumStages(totem->aura));
    sTotemMessage = PickText(totem->auraText, totem->auraTextDE, T2(sText_Aura));
    return changed || totem->auraText != NULL;
}

static bool32 Step_Begin(void)
{
    const struct TotemAction *action = sTotem.action;
    u32 battler = TotemBattler();

    sTotemMessage = PickText(action->message, action->messageDE, sTotem.actionText);
    if (action->music != 0)
    {
        sTotem.music = action->music;
        PlayBGM(action->music);
    }
    if (action->callPartner == TOTEM_NEXT_PARTNER)
    {
        u32 partner = PickPartner();
        if (partner != 0xFF)
            sTotem.orderedPartner = partner + 1;
    }
    else if (action->callPartner != 0 && action->callPartner <= GetTotem()->numPartners)
    {
        sTotem.orderedPartner = action->callPartner;
    }
    if (action->cureStatus && gBattleMons[battler].status1 != 0)
    {
        gBattleMons[battler].status1 = 0;
        BtlController_EmitSetMonData(battler, B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0,
                                     sizeof(gBattleMons[battler].status1), &gBattleMons[battler].status1);
        MarkBattlerForControllerExec(battler);
    }
    return Step_Anim(action->anim, sTotem.actionAnim);
}

static bool32 Step_Species(void)
{
    u16 species = sTotem.action->species;
    u32 battler = TotemBattler();
    struct Pokemon *mon = TotemMon();

    if (species == SPECIES_NONE || species >= NUM_SPECIES || species == gBattleMons[battler].species)
        return FALSE;
    PREPARE_SPECIES_BUFFER(gBattleTextBuff1, gBattleMons[battler].species);
    PREPARE_SPECIES_BUFFER(gBattleTextBuff2, species);
    if (GetBattlerPartyState(battler)->changedSpecies == SPECIES_NONE)
        GetBattlerPartyState(battler)->changedSpecies = gBattleMons[battler].species;
    SetMonData(mon, MON_DATA_SPECIES, &species);
    SetMonData(mon, MON_DATA_NICKNAME, GetSpeciesName(species));
    gBattleMons[battler].species = species;
    RecalcBattlerStats(battler, mon, FALSE);
    sTotemMessage = T2(sText_Species);
    return TRUE;
}

static bool32 Step_Heal(void)
{
    u32 battler = TotemBattler();
    u32 heal = gBattleMons[battler].maxHP * sTotem.action->healPercent / 100;

    heal = min(heal, gBattleMons[battler].maxHP - gBattleMons[battler].hp);
    if (heal == 0)
        return FALSE;
    gBattleStruct->passiveHpUpdate[battler] = -(s32)heal;
    return TRUE;
}

static bool32 Step_Item(void)
{
    u16 item = sTotem.action->heldItem;
    u32 battler = TotemBattler();

    if (item == ITEM_NONE || item == gBattleMons[battler].item)
        return FALSE;
    gBattleMons[battler].item = item;
    SetMonData(TotemMon(), MON_DATA_HELD_ITEM, &item);
    gLastUsedItem = item;
    sTotemMessage = T2(sText_Item);
    return TRUE;
}

static bool32 Step_Mega(void)
{
    u32 battler = TotemBattler();

    if (!sTotem.action->megaEvolve || IsBattlerMegaEvolved(battler))
        return FALSE;
    gLastUsedItem = gBattleMons[battler].item;
    SetActiveGimmick(battler, GIMMICK_MEGA);
    if (!TryBattleFormChange(battler, FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, GetBattlerAbility(battler)))
    {
        SetActiveGimmick(battler, GIMMICK_NONE);
        return FALSE;
    }
    SetGimmickAsActivated(battler, GIMMICK_MEGA);
    sTotemMessage = T2(sText_Mega);
    return TRUE;
}

static bool32 Step_Ability(void)
{
    u32 ability = sTotem.action->ability;
    u32 battler = TotemBattler();

    if (ability == ABILITY_NONE || gBattleMons[battler].ability == ability)
        return FALSE;
    gBattleMons[battler].ability = ability;
    PREPARE_ABILITY_BUFFER(gBattleTextBuff1, ability);
    sTotemMessage = T2(sText_Ability);
    return TRUE;
}

static bool32 Step_Stats(void)
{
    const struct TotemAction *action = sTotem.action;
    u32 stat, battler = TotemBattler();
    bool32 recovered = FALSE;
    s32 sum = SumStages(action->stats);

    for (stat = STAT_ATK; action->clearDrops && stat < NUM_BATTLE_STATS; stat++)
    {
        if (gBattleMons[battler].statStages[stat] < DEFAULT_STAT_STAGE)
        {
            gBattleMons[battler].statStages[stat] = DEFAULT_STAT_STAGE;
            recovered = TRUE;
        }
    }
    SetStatAnim(sum);
    if (AddStages(battler, action->stats))
        sTotemMessage = sum < 0 ? T2(sText_StatsDown) : T2(sText_Stats);
    else if (recovered)
        sTotemMessage = T2(sText_Recover);
    else
        return FALSE;
    return TRUE;
}

static bool32 Step_Moves(void)
{
    u32 i, battler = TotemBattler();
    bool32 changed = FALSE;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = sTotem.action->moves[i];
        u8 pp;

        if (move == MOVE_NONE)
            continue;
        pp = GetMovePP(move);
        gBattleMons[battler].moves[i] = move;
        gBattleMons[battler].pp[i] = pp;
        SetMonData(TotemMon(), MON_DATA_MOVE1 + i, &move);
        SetMonData(TotemMon(), MON_DATA_PP1 + i, &pp);
        changed = TRUE;
    }
    sTotemMessage = T2(sText_Moves);
    return changed;
}

static bool32 Step_Shield(void)
{
    u32 shield = sTotem.action->shield;

    if (shield == 0 || (shield == TOTEM_SHIELD_OFF && sTotem.shield == 0))
        return FALSE;
    if (shield == TOTEM_SHIELD_OFF)
    {
        sTotem.shield = 0;
        sTotem.shieldHits = 0;
        sTotemMessage = T2(sText_Shatter);
        return TRUE;
    }
    sTotem.shield = min(shield, 90);
    sTotem.shieldHits = sTotem.action->shieldHits;
    sTotem.shieldBroken = FALSE;
    sTotemMessage = T2(sText_Shield);
    return TRUE;
}

static bool32 Step_ShieldAnim(void)
{
    if (sTotem.shield != 0)
        return Step_Anim(GetTotem()->anims.shield, B_ANIM_TM_TOTEM_SHIELD);
    return Step_Anim(GetTotem()->anims.shatter, B_ANIM_TM_TOTEM_SHATTER);
}

static bool32 Step_Weather(void)
{
    u32 weather = sTotem.action->weather;

    if (weather == TOTEM_WEATHER_KEEP || weather >= ARRAY_COUNT(sWeatherIds))
        return FALSE;
    // the ability only decides which animation and text the engine picks
    if (TryChangeBattleWeather(TotemBattler(), sWeatherIds[weather], ABILITY_DRIZZLE) != WEATHER_FAILURE_SUCCESS)
        return FALSE;
    gBattleStruct->weatherDuration = 0; // lasts until something else changes it
    gBattleStruct->weatherDurationTotal = 0;
    sTotemMessage = PickPair(sText_Weather[weather]);
    return TRUE;
}

static bool32 Step_Terrain(void)
{
    u32 terrain = sTotem.action->terrain;

    if (terrain == TOTEM_TERRAIN_KEEP || terrain >= ARRAY_COUNT(sTerrainIds)
     || !TryChangeBattleTerrain(TotemBattler(), sTerrainIds[terrain]))
        return FALSE;
    gFieldTimers.terrainTimer = 0; // lasts until something else changes it
    gFieldTimers.terrainTimerTotal = 0;
    sTotemMessage = PickPair(sText_Terrain[terrain]);
    return TRUE;
}

// The room stays for the rest of the battle (a timer of 0 never runs out).
static bool32 Step_Room(void)
{
    u32 room = sTotem.action->room;
    u32 status;

    switch (room)
    {
    case TOTEM_ROOM_TRICK:
        status = STATUS_FIELD_TRICK_ROOM;
        gFieldTimers.trickRoomTimer = 0;
        gBattleScripting.animArg1 = B_ANIM_TRICK_ROOM;
        break;
    case TOTEM_ROOM_WONDER:
        status = STATUS_FIELD_WONDER_ROOM;
        gFieldTimers.wonderRoomTimer = 0;
        gBattleScripting.animArg1 = B_ANIM_WONDER_ROOM;
        break;
    case TOTEM_ROOM_MAGIC:
        status = STATUS_FIELD_MAGIC_ROOM;
        gFieldTimers.magicRoomTimer = 0;
        gBattleScripting.animArg1 = B_ANIM_MAGIC_ROOM;
        break;
    default:
        return FALSE;
    }
    if (gFieldStatuses & status)
        return FALSE;
    gFieldStatuses |= status;
    sTotemMessage = PickPair(sText_Room[room]);
    return TRUE;
}

// ---- the player's Pokémon

static u32 GetPlayerDamage(u32 target)
{
    u32 damage = gBattleMons[target].maxHP * sTotem.action->playerDamage / 100;

    if (sTotem.action->playerDamage == 0 || GetBattlerAbility(target) == ABILITY_MAGIC_GUARD)
        return 0;
    return min(max(1, damage), gBattleMons[target].hp - 1u); // the aura never makes it faint
}

static bool32 CanGetStatus(u32 target)
{
    u32 totem = TotemBattler();
    u32 abilityTotem = GetBattlerAbility(totem);
    u32 abilityTarget = GetBattlerAbility(target);

    if (gBattleMons[target].status1 & STATUS1_ANY)
        return FALSE;
    switch (sTotem.action->playerStatus)
    {
    case TOTEM_STATUS_POISON:
    case TOTEM_STATUS_TOXIC:
        return CanBePoisoned(totem, target, abilityTotem, abilityTarget);
    case TOTEM_STATUS_BURN:
        return CanBeBurned(totem, target, abilityTarget);
    case TOTEM_STATUS_PARALYSIS:
        return CanBeParalyzed(totem, target, abilityTarget);
    case TOTEM_STATUS_SLEEP:
        return CanBeSlept(totem, target, abilityTarget, NOT_BLOCKED_BY_SLEEP_CLAUSE);
    case TOTEM_STATUS_FREEZE:
    case TOTEM_STATUS_FROSTBITE:
        return CanBeFrozen(totem, target, abilityTarget);
    }
    return FALSE;
}

static bool32 HasPlayerBoosts(u32 target)
{
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        if (gBattleMons[target].statStages[stat] > DEFAULT_STAT_STAGE)
            return TRUE;
    }
    return FALSE;
}

static bool32 ChangesPlayerStats(void)
{
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        if (sTotem.action->playerStats[stat] != 0)
            return TRUE;
    }
    return FALSE;
}

// picks the next of the player's Pokémon the action does something to
static bool32 Step_PlayerHit(void)
{
    while (sTotem.target < gBattlersCount)
    {
        u32 target = sTotem.target++;

        if (!IsOnPlayerSide(target) || !IsBattlerAlive(target))
            continue;
        if (GetPlayerDamage(target) == 0 && !CanGetStatus(target) && !ChangesPlayerStats()
         && !(sTotem.action->clearPlayerBoosts && HasPlayerBoosts(target)))
            continue;
        gBattlerTarget = target;
        PREPARE_MON_NICK_BUFFER(gBattleTextBuff1, target, gBattlerPartyIndexes[target]);
        return TRUE;
    }
    return FALSE;
}

static bool32 Step_PlayerDamage(void)
{
    u32 damage = GetPlayerDamage(gBattlerTarget);

    if (damage == 0)
        return FALSE;
    gBattleStruct->passiveHpUpdate[gBattlerTarget] = damage;
    sTotemMessage = T2(sText_Damage);
    return TRUE;
}

static bool32 Step_PlayerStatus(void)
{
    const struct TotemAction *action = sTotem.action;
    u32 target = gBattlerTarget;

    if (!CanGetStatus(target))
        return FALSE;
    if (action->playerStatusChance != 0 && (Random() % 100) >= action->playerStatusChance)
        return FALSE;
    gBattleMons[target].status1 = GetStatus1(action->playerStatus);
    BtlController_EmitSetMonData(target, B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0,
                                 sizeof(gBattleMons[target].status1), &gBattleMons[target].status1);
    MarkBattlerForControllerExec(target);
    sTotemMessage = PickPair(sText_PlayerStatus[action->playerStatus]);
    return TRUE;
}

static bool32 Step_PlayerStats(void)
{
    const struct TotemAction *action = sTotem.action;
    u32 stat, target = gBattlerTarget;
    bool32 cleared = action->clearPlayerBoosts && HasPlayerBoosts(target);
    s32 sum = SumStages(action->playerStats);

    for (stat = STAT_ATK; cleared && stat < NUM_BATTLE_STATS; stat++)
        gBattleMons[target].statStages[stat] = min(gBattleMons[target].statStages[stat], DEFAULT_STAT_STAGE);
    if (AddStages(target, action->playerStats))
        sTotemMessage = sum < 0 ? T2(sText_PlayerDown) : T2(sText_PlayerUp);
    else if (cleared)
        sTotemMessage = T2(sText_PlayerClear);
    else
        return FALSE;
    SetStatAnim(sum == 0 ? -1 : sum);
    return TRUE;
}

// ---- calls

static bool32 Step_SendOut(void)
{
    const struct TotemPartner *p = &GetTotem()->partners[sTotem.partner];
    u32 battler = PartnerBattler();

    gAbsentBattlerFlags &= ~(1u << battler);
    gBattleStruct->battlerState[battler].notOnField = FALSE;
    gBattleStruct->monToSwitchIntoId[battler] = sTotem.slot;
    gBattleScripting.battler = battler;
    sTotem.arriving = TRUE;
    PREPARE_SPECIES_BUFFER(gBattleTextBuff1, p->species);
    sTotemMessage = PickText(p->arriveText, p->arriveTextDE, T2(sText_Arrive));
    return TRUE;
}

static bool32 Step_Arrived(void)
{
    const struct TotemPartner *p = &GetTotem()->partners[sTotem.partner];
    u32 battler = PartnerBattler();

    sTotem.arriving = FALSE;
    sTotem.partnerOut = TRUE;
    gBattleScripting.battler = gBattlerAttacker = battler;
    if (p->ability != ABILITY_NONE)
        gBattleMons[battler].ability = p->ability;
    PREPARE_SPECIES_BUFFER(gBattleTextBuff1, p->species);
    return TRUE;
}

static bool32 RunStep(u32 step)
{
    const struct TotemBattle *totem = GetTotem();
    const struct TotemPartner *p = &totem->partners[sTotem.partner];

    switch (step)
    {
    case TOTEM_STEP_SEND_OUT:
        return Step_SendOut();
    case TOTEM_STEP_ARRIVED:
        return Step_Arrived();
    case TOTEM_STEP_ARRIVE_ANIM:
        return Step_Anim(totem->anims.arrive, B_ANIM_TM_TOTEM_ARRIVE);
    case TOTEM_STEP_PARTNER_AURA:
        sTotemMessage = T2(sText_PartnerAura);
        return AddStages(PartnerBattler(), p->aura);
    case TOTEM_STEP_END:
        gBattleScripting.battler = sTotem.savedBattler;
        gBattlerAttacker = sTotem.savedAttacker;
        gBattlerTarget = sTotem.savedTarget;
        sTotemMessage = NULL;
        return TRUE;
    }

    gBattleScripting.battler = TotemBattler();
    switch (step)
    {
    case TOTEM_STEP_OPEN:
        return Step_Anim(totem->anims.awaken, B_ANIM_TM_TOTEM_AWAKEN);
    case TOTEM_STEP_AURA:
        return Step_Aura();
    case TOTEM_STEP_HAS_OPENING:
        return totem->hasOpening;
    case TOTEM_STEP_BEGIN:
        return Step_Begin();
    case TOTEM_STEP_SPECIES:
        return Step_Species();
    case TOTEM_STEP_HEAL:
        return Step_Heal();
    case TOTEM_STEP_ITEM:
        return Step_Item();
    case TOTEM_STEP_MEGA:
        return Step_Mega();
    case TOTEM_STEP_MEGA_DONE:
        sTotemMessage = T2(sText_MegaDone);
        return TRUE;
    case TOTEM_STEP_ABILITY:
        return Step_Ability();
    case TOTEM_STEP_STATS:
        return Step_Stats();
    case TOTEM_STEP_MOVES:
        return Step_Moves();
    case TOTEM_STEP_SHIELD:
        return Step_Shield();
    case TOTEM_STEP_SHIELD_ANIM:
        return Step_ShieldAnim();
    case TOTEM_STEP_WEATHER:
        return Step_Weather();
    case TOTEM_STEP_TERRAIN:
        return Step_Terrain();
    case TOTEM_STEP_ROOM:
        return Step_Room();
    case TOTEM_STEP_PLAYER_HIT:
        return Step_PlayerHit();
    case TOTEM_STEP_PLAYER_ANIM:
        return Step_Anim(totem->anims.playerHit, B_ANIM_TM_TOTEM_PULSE);
    case TOTEM_STEP_PLAYER_DAMAGE:
        return Step_PlayerDamage();
    case TOTEM_STEP_PLAYER_STATUS:
        return Step_PlayerStatus();
    case TOTEM_STEP_PLAYER_STATS:
        return Step_PlayerStats();
    case TOTEM_STEP_CALL:
        gBattlerAttacker = TotemBattler();
        sTotemMessage = PickText(p->callText, p->callTextDE, T2(sText_Call));
        return TRUE;
    case TOTEM_STEP_CALL_ANIM:
        return Step_Anim(totem->anims.call, B_ANIM_TM_TOTEM_CALL);
    case TOTEM_STEP_VICTORY:
        sTotemMessage = PickText(totem->victoryText, totem->victoryTextDE, T2(sText_Victory));
        return TRUE;
    case TOTEM_STEP_VICTORY_ANIM:
        return Step_Anim(totem->anims.victory, B_ANIM_TM_TOTEM_VICTORY);
    case TOTEM_STEP_TIME_UP:
        sTotemMessage = PickText(totem->turnLimitText, totem->turnLimitTextDE, T2(sText_TimeUp));
        gBattleOutcome = B_OUTCOME_MON_TELEPORTED;
        return TRUE;
    }
    return FALSE;
}

// totemstep: .byte opcode, .4byte function, .byte step, .4byte where to go if there is nothing to do
void BS_TourmalineTotemStep(void)
{
    if (RunStep(gBattlescriptCurrInstr[5]))
        gBattlescriptCurrInstr += 10;
    else
        gBattlescriptCurrInstr = T2_READ_PTR(gBattlescriptCurrInstr + 6);
}

// ---------------------------------------------------------------- tests

#if TESTING
void Tourmaline_TestStartTotem(u32 id)
{
    SetState(&sTotems[id], id);
}

void Tourmaline_TestStartTotemData(const struct TotemBattle *totem)
{
    SetState(totem, TOTEM_GENGAR);
}

void Tourmaline_TestEndTotem(void)
{
    memset(&sTotem, 0, sizeof(sTotem));
    sTotemMessage = NULL;
}

void Tourmaline_TestCreateTotem(u32 id)
{
    CreateTotem(&sTotems[id]);
}

const struct TotemBattle *Tourmaline_TestGetTotem(u32 id)
{
    return &sTotems[id];
}

u32 Tourmaline_TestGetTotemStagesDone(void)
{
    return sTotem.stagesDone;
}

u32 Tourmaline_TestGetTotemShield(void)
{
    return sTotem.shield;
}

void Tourmaline_TestFinishTotem(u32 id, bool32 won)
{
    SetState(&sTotems[id], id);
    sTotem.active = FALSE;
    sTotem.finished = TRUE;
    sTotem.won = won;
}
#endif
