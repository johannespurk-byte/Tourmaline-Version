#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_message.h"
#include "battle_scripts.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "tourmaline_difficulty.h"
#include "tourmaline_lang.h"
#include "tourmaline_raid.h"
#include "tourmaline_totem.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/songs.h"
#include "constants/species.h"

// Tourmaline: totem battles (see include/tourmaline_totem.h).

#include "data/tourmaline_totems.h"

struct TotemState
{
    bool8 active;
    bool8 finished;
    u8 id;
    u8 calls;           // how often the totem has called
    u8 nextPartner;     // TOTEM_CALL_IN_ORDER / _CYCLE: the next partner in the list
    u8 partner;         // the partner being called right now
    u8 slot;            // its place in the enemy party
    u16 lastCallTurn;
    bool8 called;       // it has called at least once
    bool8 arriving;     // the partner is being sent out: its Poké Ball stays invisible
    bool8 partnerOut;   // a partner is on the field
    u8 angerPending;    // partners that fainted since the last end of turn
    u8 savedBattler;
    u8 savedAttacker;
    u8 savedTarget;
};

static EWRAM_DATA struct TotemState sTotem = {0};
static EWRAM_DATA const u8 *sTotemMessage = NULL;
static EWRAM_DATA u8 sTotemIntro[160] = {0};

static const u8 sText_Empty[]      = _("");
static const u8 sText_Intro_EN[]   = _("The totem Pokémon {B_OPPONENT_MON1_NAME}\nblocks your way!\p");
static const u8 sText_Intro_DE[]   = _("Das Totem-Pokémon {B_OPPONENT_MON1_NAME}\nversperrt dir den Weg!\p");
static const u8 sText_Call_EN[]    = _("{B_OPPONENT_MON1_NAME} called\nfor help!");
static const u8 sText_Call_DE[]    = _("{B_OPPONENT_MON1_NAME} ruft\num Hilfe!");
static const u8 sText_Arrive_EN[]  = _("{B_BUFF1} came to\nthe totem's aid!");
static const u8 sText_Arrive_DE[]  = _("{B_BUFF1} eilt dem\nTotem zu Hilfe!");
static const u8 sText_PAura_EN[]   = _("{B_BUFF1} is surrounded\nby the totem's aura!");
static const u8 sText_PAura_DE[]   = _("Die Aura des Totems\numhüllt {B_BUFF1}!");
static const u8 sText_Anger_EN[]   = _("{B_OPPONENT_MON1_NAME} is enraged by\nthe fall of its ally!");
static const u8 sText_Anger_DE[]   = _("Der Fall seines Helfers macht\n{B_OPPONENT_MON1_NAME} rasend!");
static const u8 sText_Offer1_EN[]  = _("A mighty totem Pokémon lives here:\n");
static const u8 sText_Offer1_DE[]  = _("Hier lebt ein mächtiges Totem-Pokémon:\n");
static const u8 sText_Offer2_EN[]  = _("!\pDo you want to face its trial?");
static const u8 sText_Offer2_DE[]  = _("!\pWillst du dich seiner Prüfung stellen?");
static const u8 sText_Decline_EN[] = _("Come back when you are ready.");
static const u8 sText_Decline_DE[] = _("Komm wieder, wenn du bereit bist.");
static const u8 sText_Go_EN[]      = _("The totem awaits you.\nShow it what you've got!");
static const u8 sText_Go_DE[]      = _("Das Totem erwartet dich.\nZeig ihm, was du kannst!");
static const u8 sText_Cleared_EN[] = _("You have passed the trial of\n");
static const u8 sText_Cleared_DE[] = _("Du hast die Prüfung von\n");
static const u8 sText_Cleared2_EN[] = _(".\nWell done!");
static const u8 sText_Cleared2_DE[] = _("\nbestanden. Großartig!");

static const struct TotemBattle *GetTotem(void)
{
    return &sTotems[sTotem.id];
}

static u32 GetTotemLeftBattler(void)
{
    return GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
}

static u32 GetTotemPartnerBattler(void)
{
    return GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
}

static const u8 *PickTextPair(const u8 *en, const u8 *de, const u8 *defEN, const u8 *defDE)
{
    if (Tourmaline_IsGerman())
        return de != NULL ? de : (en != NULL ? en : defDE);
    return en != NULL ? en : defEN;
}

static const u8 *GetTotemName(u32 id)
{
    if (sTotems[id].nameDE != NULL && Tourmaline_IsGerman())
        return sTotems[id].nameDE;
    return sTotems[id].name;
}

// ---------------------------------------------------------------- overworld

static u32 PickPartner(void);
static void CreatePartner(const struct TotemPartner *p, u32 slot);

static void SetQueuedAura(u32 battler, const s8 *aura)
{
    u32 stat;

    gQueuedStatBoosts[battler].stats = 0;
    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        if (aura[stat] != 0)
        {
            gQueuedStatBoosts[battler].stats |= 1 << stat;
            gQueuedStatBoosts[battler].statChanges[stat] = aura[stat];
        }
    }
}

// special, VAR_0x8004 = totem id; use with waitstate
void Tourmaline_StartTotemBattle(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= TOTEM_COUNT || CountPartyAliveNonEggMons() == 0)
    {
        ScriptContext_Enable();
        return;
    }

    memset(&sTotem, 0, sizeof(sTotem));
    sTotem.id = id;
    sTotem.active = TRUE;
    sTotemMessage = NULL;
    Tourmaline_RaidPrepare(sTotems[id].raid); // creates the totem in the first enemy slot
    memset(gQueuedStatBoosts, 0, sizeof(gQueuedStatBoosts));
    SetQueuedAura(B_POSITION_OPPONENT_LEFT, sTotems[id].aura);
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
        SetQueuedAura(B_POSITION_OPPONENT_RIGHT, sTotems[id].partners[sTotem.partner].aura);
    }
    BattleSetup_StartScriptedDoubleWildBattle();
}

#if TESTING
void Tourmaline_TestStartTotem(u32 id)
{
    memset(&sTotem, 0, sizeof(sTotem));
    sTotemMessage = NULL;
    sTotem.id = id;
    sTotem.active = TRUE;
}

void Tourmaline_TestEndTotem(void)
{
    memset(&sTotem, 0, sizeof(sTotem));
    sTotemMessage = NULL;
}
#endif

// battle_setup.c, when a scripted wild battle ends
void Tourmaline_OnTotemBattleEnd(void)
{
    if (!sTotem.active)
        return;
    sTotem.active = FALSE;
    sTotem.arriving = FALSE;
    sTotem.finished = TRUE;
}

// specialvar, VAR_0x8004 = totem id: TRUE if it was beaten and cannot be fought again
bool8 Tourmaline_IsTotemCleared(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= TOTEM_COUNT)
        return TRUE;
    gSpecialVar_0x8004 = sTotems[id].raid;
    return Tourmaline_IsRaidCleared();
}

// special, VAR_0x8004 = totem id, VAR_0x8005 = TOTEM_TEXT_*: puts the text into gStringVar4
void Tourmaline_BufferTotemText(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= TOTEM_COUNT)
        id = 0;

    switch (gSpecialVar_0x8005)
    {
    case TOTEM_TEXT_OFFER:
        StringCopy(gStringVar4, TM_TEXT(sText_Offer1_EN, sText_Offer1_DE));
        StringAppend(gStringVar4, GetTotemName(id));
        StringAppend(gStringVar4, TM_TEXT(sText_Offer2_EN, sText_Offer2_DE));
        break;
    case TOTEM_TEXT_DECLINE:
        StringCopy(gStringVar4, TM_TEXT(sText_Decline_EN, sText_Decline_DE));
        break;
    case TOTEM_TEXT_GO:
        StringCopy(gStringVar4, TM_TEXT(sText_Go_EN, sText_Go_DE));
        break;
    case TOTEM_TEXT_CLEARED:
    default:
        StringCopy(gStringVar4, TM_TEXT(sText_Cleared_EN, sText_Cleared_DE));
        StringAppend(gStringVar4, GetTotemName(id));
        StringAppend(gStringVar4, TM_TEXT(sText_Cleared2_EN, sText_Cleared2_DE));
        break;
    }
}

// ---------------------------------------------------------------- battle

bool32 Tourmaline_IsTotemActive(void)
{
    return sTotem.active;
}

bool32 Tourmaline_TotemPlayerSolo(void)
{
    return sTotem.active && !GetTotem()->playerDouble;
}

bool32 Tourmaline_TotemHidesBall(u32 battler)
{
    return sTotem.active && sTotem.arriving && battler == GetTotemPartnerBattler();
}

// battle_main.c, FIRST_TURN_EVENTS_START: the player fights alone, and a partner
// that is there from the start gets its set ability
void Tourmaline_TotemOnBattleStart(void)
{
    u32 battler;

    if (!sTotem.active)
        return;
    if (!GetTotem()->playerDouble)
        gAbsentBattlerFlags |= 1u << GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
    // an empty place is not on the field: nothing may hit it or make it faint
    for (battler = 0; battler < gBattlersCount; battler++)
    {
        if (gAbsentBattlerFlags & (1u << battler))
            gBattleStruct->battlerState[battler].notOnField = TRUE;
    }
    if (sTotem.partnerOut && IsBattlerAlive(GetTotemPartnerBattler())
     && GetTotem()->partners[sTotem.partner].ability != ABILITY_NONE)
        gBattleMons[GetTotemPartnerBattler()].ability = GetTotem()->partners[sTotem.partner].ability;
}

// NoAliveMonsForOpponent: once the totem is beaten, its partners flee
bool32 Tourmaline_TotemOpponentLost(void)
{
    if (!sTotem.active || GetTotem()->partnersStay)
        return FALSE;
    return GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_HP) == 0;
}

u16 Tourmaline_GetTotemMusic(void)
{
    if (GetTotem()->music != 0)
        return GetTotem()->music;
    return MUS_TM_VS_TOTEM;
}

const u8 *Tourmaline_GetTotemIntroMessage(void)
{
    const struct TotemBattle *totem = GetTotem();
    const u8 *text = PickTextPair(totem->intro, totem->introDE, sText_Intro_EN, sText_Intro_DE);

    StringCopy(sTotemIntro, text);
    return sTotemIntro;
}

const u8 *Tourmaline_GetTotemBattleMessage(void)
{
    return sTotemMessage != NULL ? sTotemMessage : sText_Empty;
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
        if (sTotem.nextPartner >= totem->numPartners)
            return 0xFF;
        return sTotem.nextPartner;
    }
}

// a free place in the enemy party: empty, or a partner that fainted
static u32 FindPartnerSlot(void)
{
    u32 i, inBattle = gBattlerPartyIndexes[GetTotemPartnerBattler()];

    for (i = 1; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
            return i;
    }
    for (i = 1; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        if (GetMonData(mon, MON_DATA_HP) == 0 && (i != inBattle || !IsBattlerAlive(GetTotemPartnerBattler())))
            return i;
    }
    return PARTY_SIZE;
}

static u32 GetPartnerStatus1(u32 status)
{
    switch (status)
    {
    case RAID_STATUS_POISON:    return STATUS1_POISON;
    case RAID_STATUS_TOXIC:     return STATUS1_TOXIC_POISON;
    case RAID_STATUS_BURN:      return STATUS1_BURN;
    case RAID_STATUS_PARALYSIS: return STATUS1_PARALYSIS;
    case RAID_STATUS_SLEEP:     return STATUS1_SLEEP_TURN(2 + Random() % 3);
    case RAID_STATUS_FREEZE:    return STATUS1_FREEZE;
    case RAID_STATUS_FROSTBITE: return STATUS1_FROSTBITE;
    default:                    return 0;
    }
}

static void CreatePartner(const struct TotemPartner *p, u32 slot)
{
    struct PokemonTemplate template = {0};
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][slot];
    u32 i, level = p->level;

    if (level == 0)
    {
        level = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_LEVEL);
        level = level > 3 ? level - 2 : 1;
    }

    template.species = p->species;
    template.level = level;
    template.heldItem = p->heldItem;
    template.nature = p->nature;
    template.gender = MON_GENDER_RANDOM;
    template.origin = STATIC_WILDMON_ORIGIN;
    template.abilityNum = p->abilityNum;
    template.doNotUseDefaultAbility = TRUE;
    template.ignoreTotalEvCheck = TRUE;
    template.isShiny = p->shiny;
    template.doNotUseDefaultShinyness = TRUE;
    for (i = 0; i < NUM_STATS; i++)
    {
        template.ivs[i] = p->ivs[i];
        template.evs[i] = p->evs[i];
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
        template.moves[i] = (p->moves[0] == MOVE_NONE) ? MOVE_DEFAULT : p->moves[i];

    ZeroMonData(mon);
    CreateMonFromTemplate(mon, &template);

    if (p->hpPercent != 0 && p->hpPercent != 100)
    {
        u32 hp = GetMonData(mon, MON_DATA_MAX_HP) * p->hpPercent / 100;
        if (hp > 0xFFFF)
            hp = 0xFFFF;
        if (hp == 0)
            hp = 1;
        SetMonData(mon, MON_DATA_MAX_HP, &hp);
        SetMonData(mon, MON_DATA_HP, &hp);
    }
    i = GetPartnerStatus1(p->status);
    if (i != 0)
        SetMonData(mon, MON_DATA_STATUS, &i);
}

static bool32 MayCall(void)
{
    const struct TotemBattle *totem = GetTotem();
    u32 totemBattler = GetTotemLeftBattler();
    u32 maxCalls = totem->maxCalls ? totem->maxCalls : totem->numPartners;
    u32 firstTurn = totem->firstCallTurn ? totem->firstCallTurn : 1;

    if (!sTotem.active || totem->numPartners == 0 || gBattleOutcome != 0)
        return FALSE;
    if (!IsBattlerAlive(totemBattler) || IsBattlerAlive(GetTotemPartnerBattler()))
        return FALSE;
    if (sTotem.calls >= maxCalls || PickPartner() == 0xFF)
        return FALSE;
    if (gBattleTurnCounter < firstTurn)
        return FALSE;
    if (sTotem.called && gBattleTurnCounter < sTotem.lastCallTurn + (totem->turnsBetweenCalls ? totem->turnsBetweenCalls : 1))
        return FALSE;
    if (totem->callBelowHp != 0 && gBattleMons[totemBattler].hp * 100 > gBattleMons[totemBattler].maxHP * totem->callBelowHp)
        return FALSE;
    if (totem->callChance != 0 && totem->callChance < 100 && (Random() % 100) >= totem->callChance)
        return FALSE;
    return FindPartnerSlot() < PARTY_SIZE;
}

// battle_end_turn.c: at the end of every turn. TRUE = a battle script was started
bool32 Tourmaline_TotemTryCall(void)
{
    if (!sTotem.active)
        return FALSE;
    if (sTotem.partnerOut && !IsBattlerAlive(GetTotemPartnerBattler()))
    {
        sTotem.partnerOut = FALSE;
        sTotem.angerPending++;
    }
    if (Tourmaline_TotemAngerPending())
    {
        BattleScriptCall(BattleScript_TourmalineTotemAnger);
        return TRUE;
    }
    if (!MayCall())
        return FALSE;

    sTotem.partner = PickPartner();
    sTotem.slot = FindPartnerSlot();
    sTotem.calls++;
    sTotem.nextPartner++;
    sTotem.called = TRUE;
    sTotem.lastCallTurn = gBattleTurnCounter;
    CreatePartner(&GetTotem()->partners[sTotem.partner], sTotem.slot);
    BattleScriptCall(BattleScript_TourmalineTotemCall);
    return TRUE;
}

bool32 Tourmaline_TotemAngerPending(void)
{
    const struct TotemBattle *totem = GetTotem();
    u32 stat;

    if (!sTotem.active || sTotem.angerPending == 0)
        return FALSE;
    if (!IsBattlerAlive(GetTotemLeftBattler()))
    {
        sTotem.angerPending = 0;
        return FALSE;
    }
    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        if (totem->partnerFaintBoost[stat] != 0)
            return TRUE;
    }
    sTotem.angerPending = 0;
    return FALSE;
}

static void SaveBattlers(void)
{
    sTotem.savedBattler = gBattleScripting.battler;
    sTotem.savedAttacker = gBattlerAttacker;
    sTotem.savedTarget = gBattlerTarget;
}

static void RestoreBattlers(void)
{
    gBattleScripting.battler = sTotem.savedBattler;
    gBattlerAttacker = sTotem.savedAttacker;
    gBattlerTarget = sTotem.savedTarget;
}

static bool32 AddStages(u32 battler, const s8 *stages)
{
    bool32 changed = FALSE;
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        s32 stage = gBattleMons[battler].statStages[stat] + stages[stat];

        if (stages[stat] == 0)
            continue;
        if (stage > MAX_STAT_STAGE)
            stage = MAX_STAT_STAGE;
        if (stage < MIN_STAT_STAGE)
            stage = MIN_STAT_STAGE;
        if (stage != gBattleMons[battler].statStages[stat])
            changed = TRUE;
        gBattleMons[battler].statStages[stat] = stage;
    }
    return changed;
}

// ---------------------------------------------------------------- battle script steps

void Tourmaline_TotemCallBegin(void)
{
    const struct TotemPartner *p = &GetTotem()->partners[sTotem.partner];

    SaveBattlers();
    gBattleScripting.battler = gBattlerAttacker = GetTotemLeftBattler();
    sTotemMessage = PickTextPair(p->callText, p->callTextDE, sText_Call_EN, sText_Call_DE);
}

void Tourmaline_TotemCallPartner(void)
{
    const struct TotemPartner *p = &GetTotem()->partners[sTotem.partner];
    u32 partner = GetTotemPartnerBattler();

    gAbsentBattlerFlags &= ~(1u << partner);
    gBattleStruct->battlerState[partner].notOnField = FALSE;
    gBattleStruct->monToSwitchIntoId[partner] = sTotem.slot;
    gBattleScripting.battler = partner;
    sTotem.arriving = TRUE;
    PREPARE_SPECIES_BUFFER(gBattleTextBuff1, p->species);
    sTotemMessage = PickTextPair(p->arriveText, p->arriveTextDE, sText_Arrive_EN, sText_Arrive_DE);
}

void Tourmaline_TotemArrived(void)
{
    const struct TotemPartner *p = &GetTotem()->partners[sTotem.partner];
    u32 partner = GetTotemPartnerBattler();

    sTotem.arriving = FALSE;
    sTotem.partnerOut = TRUE;
    gBattleScripting.battler = partner;
    if (p->ability != ABILITY_NONE)
        gBattleMons[partner].ability = p->ability;
    PREPARE_SPECIES_BUFFER(gBattleTextBuff1, p->species);
}

bool32 Tourmaline_TotemPartnerAura(void)
{
    u32 partner = GetTotemPartnerBattler();

    gBattleScripting.battler = gBattlerAttacker = partner;
    if (!AddStages(partner, GetTotem()->partners[sTotem.partner].aura))
        return FALSE;
    sTotemMessage = TM_TEXT(sText_PAura_EN, sText_PAura_DE);
    return TRUE;
}

void Tourmaline_TotemCallEnd(void)
{
    RestoreBattlers();
    sTotemMessage = NULL;
}

bool32 Tourmaline_TotemAnger(void)
{
    u32 totem = GetTotemLeftBattler();
    bool32 changed = FALSE;

    SaveBattlers();
    while (sTotem.angerPending > 0)
    {
        sTotem.angerPending--;
        changed |= AddStages(totem, GetTotem()->partnerFaintBoost);
    }
    gBattleScripting.battler = gBattlerAttacker = totem;
    sTotemMessage = TM_TEXT(sText_Anger_EN, sText_Anger_DE);
    return changed;
}
