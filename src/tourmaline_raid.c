#include "global.h"
#include "tourmaline_difficulty.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_gimmick.h"
#include "battle_message.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "event_data.h"
#include "move.h"
#include "palette.h"
#include "pokemon.h"
#include "egg_hatch.h"
#include "script.h"
#include "util.h"
#include "constants/rgb.h"
#include "random.h"
#include "string_util.h"
#include "tourmaline_lang.h"
#include "tourmaline_raid.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/songs.h"
#include "constants/species.h"

// Tourmaline: raid boss battles (see include/tourmaline_raid.h).

#include "data/tourmaline_raids.h"

STATIC_ASSERT(RAID_COUNT <= TOURMALINE_MAX_RAIDS, TooManyRaids_RaiseTourmalineMaxRaids);

#define PHASE_OPENING 0xFF

struct RaidState
{
    bool8 active;       // a raid battle is running
    bool8 pending;      // the boss reached the mark of its next phase
    bool8 openingPending; // the opening of the raid is still to come
    bool8 finished;     // the last raid battle is over ...
    bool8 won;          // ... and the player won it
    u16 id;
    u8 phase;           // the next phase to come
    u8 curPhase;        // the phase being started right now (PHASE_OPENING for the opening)
    u8 shield;          // % less damage the boss takes
    bool8 shieldApplied; // the barrier already took its share off shieldDamage
    s32 shieldDamage;    // the damage after the barrier (the HP bar and the real HP get the same)
    bool8 catching;     // the boss is beaten and the player may throw a ball
    u8 savedBattler;    // gBattleScripting.battler before the phase script
    u8 savedTarget;     // gBattlerTarget before the phase script
    u8 savedAttacker;   // gBattlerAttacker before the phase script
};

static EWRAM_DATA u8 sRaidIntro[200] = {0};

static EWRAM_DATA struct RaidState sRaid = {0};
static EWRAM_DATA const u8 *sRaidMessage = NULL;

static const u8 sText_Intro_EN[]     = _("The raid boss {B_OPPONENT_MON1_NAME}\nchallenges you!\p");
static const u8 sText_Intro_DE[]     = _("Der Raid-Boss {B_OPPONENT_MON1_NAME}\nstellt sich dir entgegen!\p");
static const u8 *const sText_IntroType[RAID_TYPE_COUNT][2] =
{
    [RAID_TYPE_MEGA]    = { COMPOUND_STRING("A Mega Raid begins!\p"),    COMPOUND_STRING("Ein Mega-Raid beginnt!\p") },
    [RAID_TYPE_TERA]    = { COMPOUND_STRING("A Tera Raid begins!\p"),    COMPOUND_STRING("Ein Tera-Raid beginnt!\p") },
    [RAID_TYPE_DYNAMAX] = { COMPOUND_STRING("A Dynamax Raid begins!\p"), COMPOUND_STRING("Ein Dynamax-Raid beginnt!\p") },
};
static const u8 sText_Species_EN[]   = _("{B_BUFF1} transforms\ninto {B_BUFF2}!");
static const u8 sText_Species_DE[]   = _("{B_BUFF1} verwandelt sich\nin {B_BUFF2}!");
static const u8 sText_Dynamax_EN[]   = _("Dynamax energy surges\naround {B_OPPONENT_MON1_NAME}!");
static const u8 sText_Dynamax_DE[]   = _("Dynamax-Energie strömt\num {B_OPPONENT_MON1_NAME}!");
static const u8 sText_TeraStart_EN[] = _("{B_OPPONENT_MON1_NAME} shines with\nthe {B_BUFF1} Tera type!");
static const u8 sText_TeraStart_DE[] = _("{B_OPPONENT_MON1_NAME} erstrahlt im\nTera-Typ {B_BUFF1}!");
static const u8 sText_TeraType_EN[]  = _("{B_OPPONENT_MON1_NAME} changed its\nTera type to {B_BUFF1}!");
static const u8 sText_TeraType_DE[]  = _("{B_OPPONENT_MON1_NAME} wechselt seinen\nTera-Typ zu {B_BUFF1}!");
static const u8 sText_HeldItem_EN[]  = _("{B_OPPONENT_MON1_NAME} now holds\n{B_LAST_ITEM}!");
static const u8 sText_HeldItem_DE[]  = _("{B_OPPONENT_MON1_NAME} trägt jetzt\n{B_LAST_ITEM}!");
static const u8 sText_Phase_EN[]     = _("{B_OPPONENT_MON1_NAME} refuses to fall!\nIts power is rising!");
static const u8 sText_Phase_DE[]     = _("{B_OPPONENT_MON1_NAME} will nicht fallen!\nSeine Kraft steigt!");
static const u8 sText_Opening_EN[]   = _("{B_OPPONENT_MON1_NAME} gives off\na menacing aura!");
static const u8 sText_Opening_DE[]   = _("Von {B_OPPONENT_MON1_NAME} geht eine\nbedrohliche Aura aus!");
static const u8 sText_MegaReact_EN[] = _("{B_OPPONENT_MON1_NAME} is wrapped\nin a blinding light!");
static const u8 sText_MegaReact_DE[] = _("{B_OPPONENT_MON1_NAME} wird von einem\ngrellen Licht umhüllt!");
static const u8 sText_MegaDone_EN[]  = _("{B_OPPONENT_MON1_NAME} has Mega Evolved!\nIts true power is unleashed!");
static const u8 sText_MegaDone_DE[]  = _("{B_OPPONENT_MON1_NAME} hat sich mega-\nentwickelt! Seine wahre Kraft erwacht!");
static const u8 sText_Boosts_EN[]    = _("The aura around {B_OPPONENT_MON1_NAME}\nraises its stats!");
static const u8 sText_Boosts_DE[]    = _("Die Aura von {B_OPPONENT_MON1_NAME}\nsteigert seine Werte!");
static const u8 sText_Recover_EN[]   = _("{B_OPPONENT_MON1_NAME} shook off\nits lowered stats!");
static const u8 sText_Recover_DE[]   = _("{B_OPPONENT_MON1_NAME} schüttelt seine\ngesenkten Werte ab!");
static const u8 sText_Moves_EN[]     = _("{B_OPPONENT_MON1_NAME} has learned\nnew moves!");
static const u8 sText_Moves_DE[]     = _("{B_OPPONENT_MON1_NAME} beherrscht jetzt\nneue Attacken!");
static const u8 sText_Ability_EN[]   = _("{B_OPPONENT_MON1_NAME} awakened the\nability {B_BUFF1}!");
static const u8 sText_Ability_DE[]   = _("{B_OPPONENT_MON1_NAME} erweckt die\nFähigkeit {B_BUFF1}!");
static const u8 sText_Shield_EN[]    = _("A mighty barrier now protects\n{B_OPPONENT_MON1_NAME}!");
static const u8 sText_Shield_DE[]    = _("Eine mächtige Barriere schützt\njetzt {B_OPPONENT_MON1_NAME}!");
static const u8 sText_ShieldOff_EN[] = _("The barrier around\n{B_OPPONENT_MON1_NAME} shattered!");
static const u8 sText_ShieldOff_DE[] = _("Die Barriere um {B_OPPONENT_MON1_NAME}\nist zerbrochen!");

static const u8 *const sText_Weather[][2] =
{
    [RAID_WEATHER_RAIN]      = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} called down\na raging downpour!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} ruft einen\nheftigen Regen herbei!") },
    [RAID_WEATHER_SUN]       = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} made the\nsunlight burn harshly!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lässt die Sonne\ngnadenlos brennen!") },
    [RAID_WEATHER_SANDSTORM] = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} whipped up\na sandstorm!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} entfacht\neinen Sandsturm!") },
    [RAID_WEATHER_HAIL]      = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} summoned\na fierce hailstorm!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} beschwört\neinen Hagelsturm!") },
    [RAID_WEATHER_SNOW]      = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} made\nthe snow fall!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lässt\nSchnee fallen!") },
    [RAID_WEATHER_FOG]       = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} shrouded\nthe field in fog!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} hüllt das\nFeld in Nebel!") },
    [RAID_WEATHER_THUNDERSTORM] = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} called down\na raging thunderstorm!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} ruft ein\ntosendes Gewitter herbei!") },
    [RAID_WEATHER_AURORA]    = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lit up\nthe sky with an aurora!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lässt ein\nPolarlicht erstrahlen!") },
    [RAID_WEATHER_ECLIPSE]   = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} swallowed\nthe sun in darkness!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} verschluckt\ndie Sonne in Finsternis!") },
};

static const u8 sWeatherIds[] =
{
    [RAID_WEATHER_RAIN]      = BATTLE_WEATHER_RAIN,
    [RAID_WEATHER_SUN]       = BATTLE_WEATHER_SUN,
    [RAID_WEATHER_SANDSTORM] = BATTLE_WEATHER_SANDSTORM,
    [RAID_WEATHER_HAIL]      = BATTLE_WEATHER_HAIL,
    [RAID_WEATHER_SNOW]      = BATTLE_WEATHER_SNOW,
    [RAID_WEATHER_FOG]       = BATTLE_WEATHER_FOG,
    [RAID_WEATHER_THUNDERSTORM] = BATTLE_WEATHER_TM_THUNDERSTORM,
    [RAID_WEATHER_AURORA]    = BATTLE_WEATHER_TM_AURORA,
    [RAID_WEATHER_ECLIPSE]   = BATTLE_WEATHER_TM_ECLIPSE,
};

static const u8 *const sText_Terrain[][2] =
{
    [RAID_TERRAIN_GRASSY]   = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} made grass\ngrow all over the field!"),
                                COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lässt überall\nGras sprießen!") },
    [RAID_TERRAIN_MISTY]    = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} covered the\nfield in mist!"),
                                COMPOUND_STRING("{B_OPPONENT_MON1_NAME} bedeckt das\nFeld mit Nebel!") },
    [RAID_TERRAIN_ELECTRIC] = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} charged the\nfield with electricity!"),
                                COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lädt das Feld\nmit Elektrizität auf!") },
    [RAID_TERRAIN_PSYCHIC]  = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} made the\nfield feel strange!"),
                                COMPOUND_STRING("{B_OPPONENT_MON1_NAME} erfüllt das Feld\nmit Psycho-Kraft!") },
    [RAID_TERRAIN_TOXIC]    = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} flooded the\nfield with toxic acid!"),
                                COMPOUND_STRING("{B_OPPONENT_MON1_NAME} flutet das Feld\nmit giftiger Säure!") },
    [RAID_TERRAIN_MAGMA]    = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} covered the\nfield in molten magma!"),
                                COMPOUND_STRING("{B_OPPONENT_MON1_NAME} bedeckt das Feld\nmit glühendem Magma!") },
};

static const u8 sTerrainIds[] =
{
    [RAID_TERRAIN_GRASSY]   = B_TERRAIN_GRASSY,
    [RAID_TERRAIN_MISTY]    = B_TERRAIN_MISTY,
    [RAID_TERRAIN_ELECTRIC] = B_TERRAIN_ELECTRIC,
    [RAID_TERRAIN_PSYCHIC]  = B_TERRAIN_PSYCHIC,
    [RAID_TERRAIN_TOXIC]    = B_TERRAIN_TOXIC,
    [RAID_TERRAIN_MAGMA]    = B_TERRAIN_MAGMA,
};

static const u8 *const sText_PlayerStatus[][2] =
{
    [RAID_STATUS_POISON]    = { COMPOUND_STRING("The aura poisoned\n{B_PLAYER_MON1_NAME}!"),
                                COMPOUND_STRING("Die Aura hat {B_PLAYER_MON1_NAME}\nvergiftet!") },
    [RAID_STATUS_TOXIC]     = { COMPOUND_STRING("The aura badly poisoned\n{B_PLAYER_MON1_NAME}!"),
                                COMPOUND_STRING("Die Aura hat {B_PLAYER_MON1_NAME}\nschwer vergiftet!") },
    [RAID_STATUS_BURN]      = { COMPOUND_STRING("The aura burned\n{B_PLAYER_MON1_NAME}!"),
                                COMPOUND_STRING("Die Aura hat {B_PLAYER_MON1_NAME}\nverbrannt!") },
    [RAID_STATUS_PARALYSIS] = { COMPOUND_STRING("The aura paralyzed\n{B_PLAYER_MON1_NAME}!"),
                                COMPOUND_STRING("Die Aura hat {B_PLAYER_MON1_NAME}\nparalysiert!") },
    [RAID_STATUS_SLEEP]     = { COMPOUND_STRING("The aura made\n{B_PLAYER_MON1_NAME} fall asleep!"),
                                COMPOUND_STRING("Die Aura hat {B_PLAYER_MON1_NAME}\neinschlafen lassen!") },
    [RAID_STATUS_FREEZE]    = { COMPOUND_STRING("The aura froze\n{B_PLAYER_MON1_NAME} solid!"),
                                COMPOUND_STRING("Die Aura hat {B_PLAYER_MON1_NAME}\neingefroren!") },
    [RAID_STATUS_FROSTBITE] = { COMPOUND_STRING("The aura gave\n{B_PLAYER_MON1_NAME} frostbite!"),
                                COMPOUND_STRING("Die Aura hat {B_PLAYER_MON1_NAME}\nErfrierungen zugefügt!") },
};

static const u8 sText_PlayerDown_EN[]  = _("The aura weakens\n{B_PLAYER_MON1_NAME}!");
static const u8 sText_PlayerDown_DE[]  = _("Die Aura schwächt\n{B_PLAYER_MON1_NAME}!");
static const u8 sText_PlayerUp_EN[]    = _("The aura strengthens\n{B_PLAYER_MON1_NAME}!");
static const u8 sText_PlayerUp_DE[]    = _("Die Aura stärkt\n{B_PLAYER_MON1_NAME}!");
static const u8 sText_PlayerClear_EN[] = _("The aura wiped out the stat boosts\nof {B_PLAYER_MON1_NAME}!");
static const u8 sText_PlayerClear_DE[] = _("Die Aura löscht die Statuswert-\nBoni von {B_PLAYER_MON1_NAME}!");

static const u8 sText_Offer1_EN[]    = _("I'm a raid guide! A mighty boss\nwaits for challengers here:\p");
static const u8 sText_Offer1_DE[]    = _("Ich bin Raid-Führerin! Hier wartet\nein mächtiger Boss auf dich:\p");
static const u8 sText_Offer2_EN[]    = _("!\pIt changes its phase when it is\nbeaten, and gets even stronger.\pDo you want to take it on?");
static const u8 sText_Offer2_DE[]    = _("!\pWird er besiegt, wechselt er die\nPhase und wird noch stärker.\pWillst du es mit ihm aufnehmen?");
static const u8 sText_Decline_EN[]   = _("Come back when you are ready!");
static const u8 sText_Decline_DE[]   = _("Komm wieder, wenn du bereit bist!");
static const u8 sText_Go_EN[]        = _("Good luck! There is no running\nfrom a raid boss!");
static const u8 sText_Go_DE[]        = _("Viel Glück! Vor einem Raid-Boss\ngibt es kein Entkommen!");
static const u8 sText_Cleared_EN[]   = _("You have already conquered the\n");
static const u8 sText_Cleared_DE[]   = _("Du hast den ");
static const u8 sText_Cleared2_EN[]  = _(".\nWell done!");
static const u8 sText_Cleared2_DE[]  = _("\nschon gemeistert. Respekt!");
static const u8 sText_Won_EN[]       = _("Amazing! You conquered the raid!");
static const u8 sText_Won_DE[]       = _("Wahnsinn! Du hast den Raid\ngemeistert!");
static const u8 sText_NoRoom_EN[]    = _("\pThere is no room for your rewards.\nMake room and try again!");
static const u8 sText_NoRoom_DE[]    = _("\pFür deine Belohnung ist kein Platz.\nMach Platz und versuch es noch mal!");

// ---------------------------------------------------------------- save data

static bool32 IsRaidWon(u32 id)
{
    if (id >= TOURMALINE_FIRST_RAIDS)
    {
        id -= TOURMALINE_FIRST_RAIDS;
        return (gSaveBlock1Ptr->tourmalineRaidBits2[id / 8] >> (id % 8)) & 1;
    }
    return (gSaveBlock1Ptr->tourmalineRaidBits[id / 8] >> (id % 8)) & 1;
}

static void SetRaidWon(u32 id)
{
    if (id >= TOURMALINE_FIRST_RAIDS)
    {
        id -= TOURMALINE_FIRST_RAIDS;
        gSaveBlock1Ptr->tourmalineRaidBits2[id / 8] |= 1 << (id % 8);
        return;
    }
    gSaveBlock1Ptr->tourmalineRaidBits[id / 8] |= 1 << (id % 8);
}

// ---------------------------------------------------------------- helpers

static const struct RaidBoss *GetRaid(void)
{
    return &sRaids[sRaid.id];
}

static u32 GetRaidBoss(void)
{
    return GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
}

static u32 GetRaidPlayerMon(void)
{
    return GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
}

static const struct RaidPhase *GetCurrentPhase(void)
{
    if (sRaid.curPhase == PHASE_OPENING)
        return &GetRaid()->opening;
    return &GetRaid()->phases[sRaid.curPhase];
}

static const u8 *PickText(const u8 *const text[2])
{
    if (text[1] != NULL && Tourmaline_IsGerman())
        return text[1];
    return text[0];
}

// ---------------------------------------------------------------- overworld

static void CreateRaidBoss(const struct RaidBoss *raid)
{
    struct PokemonTemplate template = {0};
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 i;

    template.species = raid->species;
    template.level = Tourmaline_GetPlayerMaxLevel() ? Tourmaline_GetPlayerMaxLevel() : raid->level; // Tourmaline: like the strongest party Pokémon
    template.heldItem = raid->heldItem;
    template.nature = raid->nature;
    template.gender = MON_GENDER_RANDOM;
    template.origin = STATIC_WILDMON_ORIGIN;
    template.abilityNum = raid->abilityNum;
    template.doNotUseDefaultAbility = TRUE;
    template.ignoreTotalEvCheck = TRUE;
    template.isShiny = raid->shiny;
    template.doNotUseDefaultShinyness = TRUE;
    for (i = 0; i < NUM_STATS; i++)
    {
        template.ivs[i] = raid->ivs[i];
        template.evs[i] = raid->evs[i];
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (raid->moves[0] == MOVE_NONE)
            template.moves[i] = MOVE_DEFAULT;
        else
            template.moves[i] = raid->moves[i];
    }

    ZeroEnemyPartyMons();
    CreateMonFromTemplate(mon, &template);

    if (raid->hpPercent != 0 && raid->hpPercent != 100)
    {
        u32 hp = GetMonData(mon, MON_DATA_MAX_HP) * raid->hpPercent / 100;

        if (hp > 0xFFFF)
            hp = 0xFFFF;
        if (hp == 0)
            hp = 1;
        SetMonData(mon, MON_DATA_MAX_HP, &hp);
        SetMonData(mon, MON_DATA_HP, &hp);
    }
}

// tourmaline_totem.c: the totem battle starts the raid of its totem
void Tourmaline_RaidPrepare(u32 id)
{
    if (id >= RAID_COUNT)
        return;
    CreateRaidBoss(&sRaids[id]);
    memset(&sRaid, 0, sizeof(sRaid));
    sRaidMessage = NULL;
    sRaid.id = id;
    sRaid.active = TRUE;
    sRaid.openingPending = sRaids[id].hasOpening
                        || sRaids[id].raidType == RAID_TYPE_TERA
                        || sRaids[id].raidType == RAID_TYPE_DYNAMAX;
}

// special, VAR_0x8004 = raid id; use with waitstate
void Tourmaline_StartRaidBattle(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= RAID_COUNT)
        return;
    if (CountPartyAliveNonEggMons() == 0) // Tourmaline: nothing to fight with
    {
        ScriptContext_Enable();
        return;
    }

    CreateRaidBoss(&sRaids[id]);
    memset(&sRaid, 0, sizeof(sRaid));
    sRaid.id = id;
    sRaid.active = TRUE;
    // a Tera or Dynamax boss changes right at the start
    sRaid.openingPending = sRaids[id].hasOpening
                        || sRaids[id].raidType == RAID_TYPE_TERA
                        || sRaids[id].raidType == RAID_TYPE_DYNAMAX;
    BattleSetup_StartScriptedWildBattle();
}

#if TESTING
// test/battle/tourmaline_raids.c: fight a raid in the battle test runner
void Tourmaline_TestStartRaid(u32 id)
{
    memset(&sRaid, 0, sizeof(sRaid));
    sRaidMessage = NULL;
    sRaid.id = id;
    sRaid.active = TRUE;
    sRaid.openingPending = sRaids[id].hasOpening
                        || sRaids[id].raidType == RAID_TYPE_TERA
                        || sRaids[id].raidType == RAID_TYPE_DYNAMAX;
}

void Tourmaline_TestEndRaid(void)
{
    memset(&sRaid, 0, sizeof(sRaid));
    sRaidMessage = NULL;
}

u32 Tourmaline_TestGetRaidSpecies(u32 id)
{
    return sRaids[id].species;
}

u32 Tourmaline_TestGetRaidItem(u32 id)
{
    return sRaids[id].heldItem;
}

u32 Tourmaline_TestGetRaidPhase(void)
{
    return sRaid.phase;
}

u32 Tourmaline_TestGetRaidPhases(u32 id)
{
    return sRaids[id].numPhases;
}
#endif

// battle_setup.c, when a scripted wild battle ends
void Tourmaline_OnRaidBattleEnd(void)
{
    if (!sRaid.active)
        return;
    sRaid.active = FALSE;
    sRaid.pending = FALSE;
    sRaid.openingPending = FALSE;
    sRaid.finished = TRUE;
    sRaid.won = (gBattleOutcome == B_OUTCOME_WON || gBattleOutcome == B_OUTCOME_CAUGHT);
    sRaid.catching = FALSE;
}

// specialvar: TRUE if the raid just fought was won. gStringVar4 then tells what the
// player got. The rewards come only with the first win.
bool8 Tourmaline_FinishRaid(void)
{
    const struct RaidBoss *raid;
    bool32 won = sRaid.finished && sRaid.won;

    sRaid.finished = FALSE;
    sRaid.won = FALSE;
    if (!won)
        return FALSE;

    raid = GetRaid();
    StringCopy(gStringVar4, TM_TEXT(sText_Won_EN, sText_Won_DE));
    if (!IsRaidWon(sRaid.id))
    {
        if (!Tourmaline_HasRoomForRewards(raid->rewards)
         || !Tourmaline_GiveRewards(raid->rewards, gStringVar4))
        {
            StringAppend(gStringVar4, TM_TEXT(sText_NoRoom_EN, sText_NoRoom_DE));
            return TRUE;
        }
        SetRaidWon(sRaid.id);
    }
    return TRUE;
}

// specialvar, VAR_0x8004 = raid id: TRUE if it was won and cannot be fought again
bool8 Tourmaline_IsRaidCleared(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= RAID_COUNT)
        return TRUE;
    return IsRaidWon(id) && !sRaids[id].repeatable;
}

static const u8 *GetRaidName(u32 id)
{
    if (sRaids[id].nameDE != NULL && Tourmaline_IsGerman())
        return sRaids[id].nameDE;
    return sRaids[id].name;
}

// special, VAR_0x8004 = raid id, VAR_0x8005 = RAID_TEXT_*: puts the text into gStringVar4
void Tourmaline_BufferRaidText(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= RAID_COUNT)
        id = 0;

    switch (gSpecialVar_0x8005)
    {
    case RAID_TEXT_OFFER:
        StringCopy(gStringVar4, TM_TEXT(sText_Offer1_EN, sText_Offer1_DE));
        StringAppend(gStringVar4, GetRaidName(id));
        StringAppend(gStringVar4, TM_TEXT(sText_Offer2_EN, sText_Offer2_DE));
        break;
    case RAID_TEXT_DECLINE:
        StringCopy(gStringVar4, TM_TEXT(sText_Decline_EN, sText_Decline_DE));
        break;
    case RAID_TEXT_GO:
        StringCopy(gStringVar4, TM_TEXT(sText_Go_EN, sText_Go_DE));
        break;
    case RAID_TEXT_CLEARED:
    default:
        StringCopy(gStringVar4, TM_TEXT(sText_Cleared_EN, sText_Cleared_DE));
        StringAppend(gStringVar4, GetRaidName(id));
        StringAppend(gStringVar4, TM_TEXT(sText_Cleared2_EN, sText_Cleared2_DE));
        break;
    }
}

// ---------------------------------------------------------------- battle

bool32 Tourmaline_IsRaidActive(void)
{
    return sRaid.active;
}

bool32 Tourmaline_RaidAllowsBag(void)
{
    return GetRaid()->allowBag;
}

u16 Tourmaline_GetRaidMusic(void)
{
    if (GetRaid()->music != 0)
        return GetRaid()->music;
    return MUS_TM_VS_RAID;
}

const u8 *Tourmaline_GetRaidIntroMessage(void)
{
    u32 type = GetRaid()->raidType;

    if (type >= RAID_TYPE_COUNT || sText_IntroType[type][0] == NULL)
        return TM_TEXT(sText_Intro_EN, sText_Intro_DE);
    StringCopy(sRaidIntro, PickText(sText_IntroType[type]));
    StringAppend(sRaidIntro, TM_TEXT(sText_Intro_EN, sText_Intro_DE));
    return sRaidIntro;
}

const u8 *Tourmaline_GetRaidBattleMessage(void)
{
    return sRaidMessage != NULL ? sRaidMessage : TM_TEXT(sText_Phase_EN, sText_Phase_DE);
}

// Called wherever the boss loses HP. Its barrier takes off a part of the damage. While
// phases are left, the boss is kept alive at 1 HP; reaching the mark of the next phase
// starts it after the current move.
s32 Tourmaline_RaidAdjustDamage(u32 battler, s32 damage)
{
    const struct RaidBoss *raid;
    u32 hp, newHp;

    if (!sRaid.active || damage <= 0 || battler != GetRaidBoss())
        return damage;
    raid = GetRaid();

    // The same hit comes here twice (for the HP bar, then for the real HP): the barrier
    // takes its share off only once.
    if (sRaid.shieldApplied && damage == sRaid.shieldDamage)
    {
        sRaid.shieldApplied = FALSE;
    }
    else if (sRaid.shield != 0)
    {
        damage = damage * (100 - sRaid.shield) / 100;
        if (damage < 1)
            damage = 1;
        sRaid.shieldApplied = TRUE;
        sRaid.shieldDamage = damage;
    }

    if (sRaid.phase >= raid->numPhases)
        return damage;

    hp = gBattleMons[battler].hp;
    if (damage >= (s32)hp)
    {
        damage = hp - 1;
        sRaid.pending = TRUE;
    }
    newHp = hp - damage;
    if (newHp * 100 <= gBattleMons[battler].maxHP * raid->phases[sRaid.phase].hpThreshold)
        sRaid.pending = TRUE;
    return damage;
}

// battle_interface.c: the HP bar of the boss shows where its next phases start. tile is one
// of the 6 tiles of the bar (48 pixels), 8x8 pixels at 4 bits each. The marks are yellow.
#define RAID_MARK_COLOR 12
void Tourmaline_RaidMarkHpBar(u32 battler, u32 tileId, u8 *tile)
{
    const struct RaidBoss *raid;
    u32 p, y;

    if (!sRaid.active || sRaid.catching || battler != GetRaidBoss())
        return;
    raid = GetRaid();
    for (p = sRaid.phase; p < raid->numPhases; p++)
    {
        u32 threshold = raid->phases[p].hpThreshold;
        u32 px, x;

        if (threshold == 0 || threshold >= 100)
            break; // the next phase starts a new bar
        px = threshold * 48 / 100;
        if (px / 8 != tileId)
            continue;
        x = px % 8;
        for (y = 1; y <= 6; y++)
        {
            u8 *b = &tile[y * 4 + x / 2];
            if (x & 1)
                *b = (*b & 0x0F) | (RAID_MARK_COLOR << 4);
            else
                *b = (*b & 0xF0) | RAID_MARK_COLOR;
        }
    }
}

// The boss can be caught once it is beaten in its last phase (if the raid allows it).
bool32 Tourmaline_RaidVictoryCatch(void)
{
    return sRaid.active && GetRaid()->catchMode != RAID_CATCH_NONE && sRaid.phase >= GetRaid()->numPhases;
}

bool32 Tourmaline_RaidVictoryCatchGuaranteed(void)
{
    return Tourmaline_RaidVictoryCatch() && GetRaid()->catchMode == RAID_CATCH_GUARANTEED;
}

// The boss has been beaten: from now on its stats are its normal ones again (the caught
// Pokémon does not keep the raised HP), and a ball may be thrown at it.
void Tourmaline_RaidPrepareCatch(u32 battler)
{
    if (sRaid.active && battler == GetRaidBoss())
        sRaid.catching = TRUE;
}

bool32 Tourmaline_RaidCatching(void)
{
    return sRaid.active && sRaid.catching;
}

bool32 Tourmaline_RaidPhasePending(void)
{
    return sRaid.active && sRaid.pending && IsBattlerAlive(GetRaidBoss());
}

bool32 Tourmaline_RaidOpeningPending(void)
{
    return sRaid.active && sRaid.openingPending && IsBattlerAlive(GetRaidBoss());
}

// battle_util.c, RecalcBattlerStats: a Mega Evolution or other form change must not take
// the raised HP of the boss away
void Tourmaline_RaidKeepHp(u32 battler, struct Pokemon *mon, u32 hp, u32 maxHp)
{
    if (!sRaid.active || sRaid.catching || battler != GetRaidBoss())
        return;
    if (GetRaid()->hpPercent == 0 || GetRaid()->hpPercent == 100)
        return;
    SetMonData(mon, MON_DATA_MAX_HP, &maxHp);
    SetMonData(mon, MON_DATA_HP, &hp);
}

void Tourmaline_RaidBegin(void)
{
    const struct RaidPhase *phase;
    u32 boss = GetRaidBoss();

    if (sRaid.openingPending)
    {
        sRaid.openingPending = FALSE;
        sRaid.curPhase = PHASE_OPENING;
    }
    else
    {
        sRaid.pending = FALSE;
        sRaid.curPhase = sRaid.phase++;
    }
    sRaid.savedBattler = gBattleScripting.battler;
    sRaid.savedTarget = gBattlerTarget;
    sRaid.savedAttacker = gBattlerAttacker;
    gBattleScripting.battler = boss;

    phase = GetCurrentPhase();
    if (phase->messageDE != NULL && Tourmaline_IsGerman())
        sRaidMessage = phase->messageDE;
    else if (phase->message != NULL)
        sRaidMessage = phase->message;
    else if (sRaid.curPhase == PHASE_OPENING)
        sRaidMessage = TM_TEXT(sText_Opening_EN, sText_Opening_DE);
    else
        sRaidMessage = TM_TEXT(sText_Phase_EN, sText_Phase_DE);

    if (phase->cureStatus && gBattleMons[boss].status1 != 0)
    {
        gBattleMons[boss].status1 = 0;
        BtlController_EmitSetMonData(boss, B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0,
                                     sizeof(gBattleMons[boss].status1), &gBattleMons[boss].status1);
        MarkBattlerForControllerExec(boss);
    }
}

bool32 Tourmaline_RaidHeal(void)
{
    u32 boss = GetRaidBoss();
    u32 heal = gBattleMons[boss].maxHP * GetCurrentPhase()->healPercent / 100;
    u32 missing = gBattleMons[boss].maxHP - gBattleMons[boss].hp;

    if (heal > missing)
        heal = missing;
    if (heal == 0)
        return FALSE;
    gBattleStruct->passiveHpUpdate[boss] = -(s32)heal;
    return TRUE;
}

bool32 Tourmaline_RaidTryMega(void)
{
    u32 boss = GetRaidBoss();

    if (!GetCurrentPhase()->megaEvolve || IsBattlerMegaEvolved(boss))
        return FALSE;
    // no Mega Evolution in a Tera or Dynamax raid
    if (GetRaid()->raidType == RAID_TYPE_TERA || GetRaid()->raidType == RAID_TYPE_DYNAMAX)
        return FALSE;

    gLastUsedItem = gBattleMons[boss].item;
    SetActiveGimmick(boss, GIMMICK_MEGA);
    if (!TryBattleFormChange(boss, FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, GetBattlerAbility(boss)))
    {
        SetActiveGimmick(boss, GIMMICK_NONE);
        return FALSE;
    }
    SetGimmickAsActivated(boss, GIMMICK_MEGA);
    sRaidMessage = TM_TEXT(sText_MegaReact_EN, sText_MegaReact_DE);
    return TRUE;
}

void Tourmaline_RaidMegaDone(void)
{
    sRaidMessage = TM_TEXT(sText_MegaDone_EN, sText_MegaDone_DE);
}

bool32 Tourmaline_RaidAbility(void)
{
    u32 ability = GetCurrentPhase()->ability;
    u32 boss = GetRaidBoss();

    if (ability == ABILITY_NONE || gBattleMons[boss].ability == ability)
        return FALSE;
    gBattleMons[boss].ability = ability;
    PREPARE_ABILITY_BUFFER(gBattleTextBuff1, ability);
    sRaidMessage = TM_TEXT(sText_Ability_EN, sText_Ability_DE);
    return TRUE;
}

// raises the stats of the boss (and lifts its lowered stats, if the phase says so)
bool32 Tourmaline_RaidBoosts(void)
{
    const struct RaidPhase *phase = GetCurrentPhase();
    u32 boss = GetRaidBoss();
    bool32 raised = FALSE, recovered = FALSE;
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        s32 stage = gBattleMons[boss].statStages[stat];

        if (phase->clearDrops && stage < DEFAULT_STAT_STAGE)
        {
            stage = DEFAULT_STAT_STAGE;
            recovered = TRUE;
        }
        if (phase->boosts[stat] != 0)
        {
            stage += phase->boosts[stat];
            raised = TRUE;
        }
        if (stage > MAX_STAT_STAGE)
            stage = MAX_STAT_STAGE;
        if (stage < 0)
            stage = 0;
        gBattleMons[boss].statStages[stat] = stage;
    }
    if (raised)
    {
        sRaidMessage = TM_TEXT(sText_Boosts_EN, sText_Boosts_DE);
        gBattleScripting.animArg1 = STAT_ANIM_MULTIPLE_PLUS1;
        gBattleScripting.animArg2 = 0;
    }
    else if (recovered)
    {
        sRaidMessage = TM_TEXT(sText_Recover_EN, sText_Recover_DE);
        gBattleScripting.animArg1 = STAT_ANIM_MULTIPLE_PLUS1;
        gBattleScripting.animArg2 = 0;
    }
    return raised || recovered;
}

bool32 Tourmaline_RaidMoves(void)
{
    const struct RaidPhase *phase = GetCurrentPhase();
    u32 boss = GetRaidBoss();
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][gBattlerPartyIndexes[boss]];
    bool32 changed = FALSE;
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = phase->moves[i];
        u8 pp;

        if (move == MOVE_NONE)
            continue;
        pp = GetMovePP(move);
        gBattleMons[boss].moves[i] = move;
        gBattleMons[boss].pp[i] = pp;
        SetMonData(mon, MON_DATA_MOVE1 + i, &move);
        SetMonData(mon, MON_DATA_PP1 + i, &pp);
        changed = TRUE;
    }
    if (changed)
        sRaidMessage = TM_TEXT(sText_Moves_EN, sText_Moves_DE);
    return changed;
}

bool32 Tourmaline_RaidShield(void)
{
    u32 shield = GetCurrentPhase()->shield;

    if (shield == 0)
        return FALSE;
    if (shield == RAID_SHIELD_OFF)
    {
        gBattleScripting.animArg1 = 1;
        if (sRaid.shield == 0)
            return FALSE;
        sRaid.shield = 0;
        sRaidMessage = TM_TEXT(sText_ShieldOff_EN, sText_ShieldOff_DE);
        return TRUE;
    }
    if (shield > 90)
        shield = 90;
    sRaid.shield = shield;
    gBattleScripting.animArg1 = 0;
    sRaidMessage = TM_TEXT(sText_Shield_EN, sText_Shield_DE);
    return TRUE;
}

bool32 Tourmaline_RaidWeather(void)
{
    u32 weather = GetCurrentPhase()->weather;
    u32 boss = GetRaidBoss();

    if (weather == RAID_WEATHER_KEEP || weather >= ARRAY_COUNT(sWeatherIds))
        return FALSE;
    // the ability only decides which animation and text the engine picks
    if (TryChangeBattleWeather(boss, sWeatherIds[weather], ABILITY_DRIZZLE) != WEATHER_FAILURE_SUCCESS)
        return FALSE;
    gBattleStruct->weatherDuration = 0; // lasts until something else changes it
    gBattleStruct->weatherDurationTotal = 0;
    sRaidMessage = PickText(sText_Weather[weather]);
    return TRUE;
}

bool32 Tourmaline_RaidTerrain(void)
{
    u32 terrain = GetCurrentPhase()->terrain;
    u32 boss = GetRaidBoss();

    if (terrain == RAID_TERRAIN_KEEP || terrain >= ARRAY_COUNT(sTerrainIds))
        return FALSE;
    if (!TryChangeBattleTerrain(boss, sTerrainIds[terrain]))
        return FALSE;
    gFieldTimers.terrainTimer = 0; // lasts until something else changes it
    gFieldTimers.terrainTimerTotal = 0;
    sRaidMessage = PickText(sText_Terrain[terrain]);
    return TRUE;
}

static const u8 *const sText_Room[][2] =
{
    [RAID_ROOM_TRICK]  = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} twisted\nthe dimensions!"),
                           COMPOUND_STRING("{B_OPPONENT_MON1_NAME} verzerrt\ndie Dimensionen!") },
    [RAID_ROOM_WONDER] = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} created\na Wonder Room!"),
                           COMPOUND_STRING("{B_OPPONENT_MON1_NAME} erschafft\neinen Wunderraum!") },
    [RAID_ROOM_MAGIC]  = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} created\na Magic Room!"),
                           COMPOUND_STRING("{B_OPPONENT_MON1_NAME} erschafft\neinen Magieraum!") },
};

// The room stays for the rest of the raid (a timer of 0 never runs out).
bool32 Tourmaline_RaidRoom(void)
{
    u32 room = GetCurrentPhase()->room;
    u32 status;

    switch (room)
    {
    case RAID_ROOM_TRICK:
        status = STATUS_FIELD_TRICK_ROOM;
        gFieldTimers.trickRoomTimer = 0;
        gBattleScripting.animArg1 = B_ANIM_TRICK_ROOM;
        break;
    case RAID_ROOM_WONDER:
        status = STATUS_FIELD_WONDER_ROOM;
        gFieldTimers.wonderRoomTimer = 0;
        gBattleScripting.animArg1 = B_ANIM_WONDER_ROOM;
        break;
    case RAID_ROOM_MAGIC:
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
    sRaidMessage = PickText(sText_Room[room]);
    return TRUE;
}

static bool32 CanGetRaidStatus(u32 boss, u32 target, u32 status)
{
    u32 abilityBoss = GetBattlerAbility(boss);
    u32 abilityTarget = GetBattlerAbility(target);

    switch (status)
    {
    case RAID_STATUS_POISON:
    case RAID_STATUS_TOXIC:
        return CanBePoisoned(boss, target, abilityBoss, abilityTarget);
    case RAID_STATUS_BURN:
        return CanBeBurned(boss, target, abilityTarget);
    case RAID_STATUS_PARALYSIS:
        return CanBeParalyzed(boss, target, abilityTarget);
    case RAID_STATUS_SLEEP:
        return CanBeSlept(boss, target, abilityTarget, NOT_BLOCKED_BY_SLEEP_CLAUSE);
    case RAID_STATUS_FREEZE:
    case RAID_STATUS_FROSTBITE:
        return CanBeFrozen(boss, target, abilityTarget);
    }
    return FALSE;
}

bool32 Tourmaline_RaidPlayerStatus(void)
{
    u32 status = GetCurrentPhase()->playerStatus;
    u32 boss = GetRaidBoss();
    u32 target = GetRaidPlayerMon();
    u32 status1;

    if (status == RAID_STATUS_NONE || status >= ARRAY_COUNT(sText_PlayerStatus))
        return FALSE;
    if (!IsBattlerAlive(target) || gBattleMons[target].status1 & STATUS1_ANY)
        return FALSE;
    if (!CanGetRaidStatus(boss, target, status))
        return FALSE;

    switch (status)
    {
    case RAID_STATUS_POISON:    status1 = STATUS1_POISON;                           break;
    case RAID_STATUS_TOXIC:     status1 = STATUS1_TOXIC_POISON;                     break;
    case RAID_STATUS_BURN:      status1 = STATUS1_BURN;                             break;
    case RAID_STATUS_PARALYSIS: status1 = STATUS1_PARALYSIS;                        break;
    case RAID_STATUS_SLEEP:     status1 = STATUS1_SLEEP_TURN(2 + Random() % 3);     break;
    case RAID_STATUS_FREEZE:    status1 = STATUS1_FREEZE;                           break;
    default:                    status1 = STATUS1_FROSTBITE;                        break;
    }

    gBattleMons[target].status1 = status1;
    BtlController_EmitSetMonData(target, B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0,
                                 sizeof(gBattleMons[target].status1), &gBattleMons[target].status1);
    MarkBattlerForControllerExec(target);
    gBattlerTarget = target;
    sRaidMessage = PickText(sText_PlayerStatus[status]);
    return TRUE;
}

bool32 Tourmaline_RaidPlayerStats(void)
{
    const struct RaidPhase *phase = GetCurrentPhase();
    u32 target = GetRaidPlayerMon();
    bool32 cleared = FALSE;
    s32 total = 0;
    u32 stat;

    if (!IsBattlerAlive(target))
        return FALSE;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        s32 stage = gBattleMons[target].statStages[stat];

        if (phase->clearPlayerBoosts && stage > DEFAULT_STAT_STAGE)
        {
            stage = DEFAULT_STAT_STAGE;
            cleared = TRUE;
        }
        stage += phase->playerStats[stat];
        total += phase->playerStats[stat];
        if (stage > MAX_STAT_STAGE)
            stage = MAX_STAT_STAGE;
        if (stage < 0)
            stage = 0;
        gBattleMons[target].statStages[stat] = stage;
    }

    if (!cleared && total == 0)
        return FALSE;

    gBattlerTarget = target;
    gBattleScripting.animArg2 = 0;
    if (total < 0)
    {
        sRaidMessage = TM_TEXT(sText_PlayerDown_EN, sText_PlayerDown_DE);
        gBattleScripting.animArg1 = STAT_ANIM_MULTIPLE_MINUS1;
    }
    else if (total > 0)
    {
        sRaidMessage = TM_TEXT(sText_PlayerUp_EN, sText_PlayerUp_DE);
        gBattleScripting.animArg1 = STAT_ANIM_MULTIPLE_PLUS1;
    }
    else
    {
        sRaidMessage = TM_TEXT(sText_PlayerClear_EN, sText_PlayerClear_DE);
        gBattleScripting.animArg1 = STAT_ANIM_MULTIPLE_MINUS1;
    }
    return TRUE;
}

void Tourmaline_RaidEnd(void)
{
    gBattleScripting.battler = sRaid.savedBattler;
    gBattlerTarget = sRaid.savedTarget;
    gBattlerAttacker = sRaid.savedAttacker;
    sRaidMessage = NULL;
}

// ---------------------------------------------------------------- raid types

static u32 GetGimmickBit(u32 gimmick)
{
    switch (gimmick)
    {
    case GIMMICK_MEGA:        return RAID_GIMMICK_MEGA;
    case GIMMICK_Z_MOVE:      return RAID_GIMMICK_Z;
    case GIMMICK_ULTRA_BURST: return RAID_GIMMICK_ULTRA_BURST;
    case GIMMICK_DYNAMAX:     return RAID_GIMMICK_DYNAMAX;
    case GIMMICK_TERA:        return RAID_GIMMICK_TERA;
    }
    return 0;
}

// what the player may use in this raid
static u32 GetPlayerGimmicks(void)
{
    u32 allowed;

    switch (GetRaid()->raidType)
    {
    case RAID_TYPE_TERA:
        allowed = RAID_GIMMICK_TERA;
        break;
    case RAID_TYPE_DYNAMAX:
        allowed = RAID_GIMMICK_DYNAMAX;
        break;
    default:
        allowed = RAID_GIMMICK_MEGA | RAID_GIMMICK_Z | RAID_GIMMICK_ULTRA_BURST;
        break;
    }
    return allowed & ~GetRaid()->blockPlayerGimmicks;
}

// TRUE: the battler may not use this gimmick now. The boss never uses one on its own:
// its Mega Evolution, Tera type and Dynamax come only from the raid.
bool32 Tourmaline_RaidBlocksGimmick(u32 battler, u32 gimmick)
{
    if (!sRaid.active)
        return FALSE;
    if (!IsOnPlayerSide(battler))
        return TRUE;
    return !(GetPlayerGimmicks() & GetGimmickBit(gimmick));
}

// TRUE: the raid lends the player this power, even without the Dynamax Band or a charged Tera Orb
bool32 Tourmaline_RaidGrantsGimmick(u32 battler, u32 gimmick)
{
    if (!sRaid.active || !IsOnPlayerSide(battler) || !(GetPlayerGimmicks() & GetGimmickBit(gimmick)))
        return FALSE;
    return (gimmick == GIMMICK_DYNAMAX && GetRaid()->raidType == RAID_TYPE_DYNAMAX)
        || (gimmick == GIMMICK_TERA && GetRaid()->raidType == RAID_TYPE_TERA);
}

// battle_bg.c: the text box and the menus take on the colour of the raid type
void Tourmaline_RaidTintPalettes(u32 firstPalette, u32 numPalettes)
{
    static const u16 colors[RAID_TYPE_COUNT] =
    {
        [RAID_TYPE_NORMAL]  = RGB(31, 18, 4),
        [RAID_TYPE_MEGA]    = RGB(24, 8, 31),
        [RAID_TYPE_TERA]    = RGB(6, 26, 31),
        [RAID_TYPE_DYNAMAX] = RGB(31, 4, 12),
    };
    u32 type;

    if (!sRaid.active)
        return;
    type = GetRaid()->raidType;
    if (type >= RAID_TYPE_COUNT)
        type = RAID_TYPE_NORMAL;
    BlendPalette(BG_PLTT_ID(firstPalette), numPalettes * 16, 5, colors[type]);
    CpuCopy16(&gPlttBufferFaded[BG_PLTT_ID(firstPalette)], &gPlttBufferUnfaded[BG_PLTT_ID(firstPalette)],
              PLTT_SIZEOF(numPalettes * 16));
}

static struct Pokemon *GetRaidBossMon(void)
{
    return &gParties[B_TRAINER_OPPONENT_A][gBattlerPartyIndexes[GetRaidBoss()]];
}

// the boss turns into another species (e.g. Groudon -> Primal Groudon); its HP stay as they are
bool32 Tourmaline_RaidSpecies(void)
{
    u16 species = GetCurrentPhase()->species;
    u32 boss = GetRaidBoss();
    struct Pokemon *mon = GetRaidBossMon();

    if (species == SPECIES_NONE || species >= NUM_SPECIES || species == gBattleMons[boss].species)
        return FALSE;

    PREPARE_SPECIES_BUFFER(gBattleTextBuff1, gBattleMons[boss].species);
    PREPARE_SPECIES_BUFFER(gBattleTextBuff2, species);
    if (GetBattlerPartyState(boss)->changedSpecies == SPECIES_NONE)
        GetBattlerPartyState(boss)->changedSpecies = gBattleMons[boss].species;
    SetMonData(mon, MON_DATA_SPECIES, &species);
    SetMonData(mon, MON_DATA_NICKNAME, GetSpeciesName(species));
    gBattleMons[boss].species = species;
    RecalcBattlerStats(boss, mon, FALSE);
    sRaidMessage = TM_TEXT(sText_Species_EN, sText_Species_DE);
    return TRUE;
}

// Dynamax raid: the boss Dynamaxes at the start and stays Dynamaxed
bool32 Tourmaline_RaidDynamax(void)
{
    u32 boss = GetRaidBoss();
    struct Pokemon *mon = GetRaidBossMon();

    if (sRaid.curPhase != PHASE_OPENING || GetRaid()->raidType != RAID_TYPE_DYNAMAX
     || GetActiveGimmick(boss) != GIMMICK_NONE)
        return FALSE;

    if (GetRaid()->gigantamax)
    {
        bool8 factor = TRUE;
        SetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR, &factor);
    }
    SetActiveGimmick(boss, GIMMICK_DYNAMAX);
    SetGimmickAsActivated(boss, GIMMICK_DYNAMAX);
    gBattleStruct->dynamax.dynamaxTurns[boss] = 0; // 0: the end of turn never takes it away
    gBattleStruct->choicedMove[boss] = MOVE_NONE;
    if (GetRaid()->gigantamax)
        TryBattleFormChange(boss, FORM_CHANGE_BATTLE_GIGANTAMAX, GetBattlerAbility(boss));
    sRaidMessage = TM_TEXT(sText_Dynamax_EN, sText_Dynamax_DE);
    return TRUE;
}

// Tera raid: the boss Terastallizes at the start; later phases can change its Tera type
bool32 Tourmaline_RaidTera(void)
{
    const struct RaidPhase *phase = GetCurrentPhase();
    u32 boss = GetRaidBoss();
    struct Pokemon *mon = GetRaidBossMon();
    u32 type;

    if (GetRaid()->raidType != RAID_TYPE_TERA)
        return FALSE;

    if (GetActiveGimmick(boss) != GIMMICK_TERA)
    {
        type = phase->teraType;
        if (type == TYPE_NONE)
            type = GetRaid()->teraType;
        if (type == TYPE_NONE)
            type = GetMonData(mon, MON_DATA_TERA_TYPE);
        SetMonData(mon, MON_DATA_TERA_TYPE, &type);
        SetActiveGimmick(boss, GIMMICK_TERA);
        SetGimmickAsActivated(boss, GIMMICK_TERA);
        sRaidMessage = TM_TEXT(sText_TeraStart_EN, sText_TeraStart_DE);
    }
    else
    {
        type = phase->teraType;
        if (type == TYPE_NONE || type == GetMonData(mon, MON_DATA_TERA_TYPE))
            return FALSE;
        SetMonData(mon, MON_DATA_TERA_TYPE, &type);
        sRaidMessage = TM_TEXT(sText_TeraType_EN, sText_TeraType_DE);
    }
    PREPARE_TYPE_BUFFER(gBattleTextBuff1, type);
    gBattlerAttacker = boss; // applyterastallization works on the attacker
    return TRUE;
}

bool32 Tourmaline_RaidHeldItem(void)
{
    u16 item = GetCurrentPhase()->heldItem;
    u32 boss = GetRaidBoss();

    if (item == ITEM_NONE || item == gBattleMons[boss].item)
        return FALSE;
    gBattleMons[boss].item = item;
    SetMonData(GetRaidBossMon(), MON_DATA_HELD_ITEM, &item);
    gLastUsedItem = item;
    sRaidMessage = TM_TEXT(sText_HeldItem_EN, sText_HeldItem_DE);
    return TRUE;
}
