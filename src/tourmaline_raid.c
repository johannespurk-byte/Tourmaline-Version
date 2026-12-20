#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_gimmick.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "event_data.h"
#include "move.h"
#include "pokemon.h"
#include "string_util.h"
#include "tourmaline_lang.h"
#include "tourmaline_raid.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"

// Tourmaline: raid boss battles (see include/tourmaline_raid.h).

#include "data/tourmaline_raids.h"

STATIC_ASSERT(RAID_COUNT <= RAID_CLEARED_FLAGS_MAX, TooManyRaids);

struct RaidState
{
    bool8 active;       // a raid battle is running
    bool8 pending;      // the boss reached the mark of its next phase
    bool8 finished;     // the last raid battle is over ...
    bool8 won;          // ... and the player won it
    u8 id;
    u8 phase;           // the next phase to come
    u8 curPhase;        // the phase being started right now
    u8 savedBattler;    // gBattleScripting.battler before the phase script
};

static EWRAM_DATA struct RaidState sRaid = {0};
static EWRAM_DATA const u8 *sRaidMessage = NULL;

static const u8 sText_Intro_EN[]     = _("The raid boss {B_OPPONENT_MON1_NAME}\nchallenges you!\p");
static const u8 sText_Intro_DE[]     = _("Der Raid-Boss {B_OPPONENT_MON1_NAME}\nstellt sich dir entgegen!\p");
static const u8 sText_Phase_EN[]     = _("{B_OPPONENT_MON1_NAME} refuses to fall!\nIts power is rising!");
static const u8 sText_Phase_DE[]     = _("{B_OPPONENT_MON1_NAME} will nicht fallen!\nSeine Kraft steigt!");
static const u8 sText_MegaReact_EN[] = _("{B_OPPONENT_MON1_NAME} is wrapped\nin a blinding light!");
static const u8 sText_MegaReact_DE[] = _("{B_OPPONENT_MON1_NAME} wird von einem\ngrellen Licht umhüllt!");
static const u8 sText_MegaDone_EN[]  = _("{B_OPPONENT_MON1_NAME} has Mega Evolved!\nIts true power is unleashed!");
static const u8 sText_MegaDone_DE[]  = _("{B_OPPONENT_MON1_NAME} hat sich mega-\nentwickelt! Seine wahre Kraft erwacht!");
static const u8 sText_Boosts_EN[]    = _("The aura around {B_OPPONENT_MON1_NAME}\nraises its stats!");
static const u8 sText_Boosts_DE[]    = _("Die Aura von {B_OPPONENT_MON1_NAME}\nsteigert seine Werte!");
static const u8 sText_Moves_EN[]     = _("{B_OPPONENT_MON1_NAME} has learned\nnew moves!");
static const u8 sText_Moves_DE[]     = _("{B_OPPONENT_MON1_NAME} beherrscht jetzt\nneue Attacken!");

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

static const struct RaidBoss *GetRaid(void)
{
    return &sRaids[sRaid.id];
}

static u32 GetRaidBoss(void)
{
    return GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
}

static const struct RaidPhase *GetCurrentPhase(void)
{
    return &GetRaid()->phases[sRaid.curPhase];
}

// ---------------------------------------------------------------- overworld

static void CreateRaidBoss(const struct RaidBoss *raid)
{
    struct PokemonTemplate template = {0};
    u32 i;

    template.species = raid->species;
    template.level = raid->level;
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
    CreateMonFromTemplate(&gParties[B_TRAINER_OPPONENT_A][0], &template);
}

// special, VAR_0x8004 = raid id; use with waitstate
void Tourmaline_StartRaidBattle(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= RAID_COUNT)
        return;

    CreateRaidBoss(&sRaids[id]);
    memset(&sRaid, 0, sizeof(sRaid));
    sRaid.id = id;
    sRaid.active = TRUE;
    BattleSetup_StartScriptedWildBattle();
}

// battle_setup.c, when a scripted wild battle ends
void Tourmaline_OnRaidBattleEnd(void)
{
    if (!sRaid.active)
        return;
    sRaid.active = FALSE;
    sRaid.pending = FALSE;
    sRaid.finished = TRUE;
    sRaid.won = (gBattleOutcome == B_OUTCOME_WON);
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
    if (!FlagGet(FLAG_RAID_CLEARED_00 + sRaid.id))
    {
        if (!Tourmaline_HasRoomForRewards(raid->rewards)
         || !Tourmaline_GiveRewards(raid->rewards, gStringVar4))
        {
            StringAppend(gStringVar4, TM_TEXT(sText_NoRoom_EN, sText_NoRoom_DE));
            return TRUE;
        }
        FlagSet(FLAG_RAID_CLEARED_00 + sRaid.id);
    }
    return TRUE;
}

// specialvar, VAR_0x8004 = raid id: TRUE if it was won and cannot be fought again
bool8 Tourmaline_IsRaidCleared(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= RAID_COUNT)
        return TRUE;
    return FlagGet(FLAG_RAID_CLEARED_00 + id) && !sRaids[id].repeatable;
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

const u8 *Tourmaline_GetRaidIntroMessage(void)
{
    return TM_TEXT(sText_Intro_EN, sText_Intro_DE);
}

const u8 *Tourmaline_GetRaidBattleMessage(void)
{
    return sRaidMessage != NULL ? sRaidMessage : TM_TEXT(sText_Phase_EN, sText_Phase_DE);
}

// Called wherever the boss loses HP. While phases are left, the boss is kept alive at
// 1 HP; reaching the mark of the next phase starts it after the current move.
s32 Tourmaline_RaidAdjustDamage(u32 battler, s32 damage)
{
    const struct RaidBoss *raid;
    u32 hp, newHp;

    if (!sRaid.active || damage <= 0 || battler != GetRaidBoss())
        return damage;
    raid = GetRaid();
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

bool32 Tourmaline_RaidPhasePending(void)
{
    return sRaid.active && sRaid.pending && IsBattlerAlive(GetRaidBoss());
}

void Tourmaline_RaidBegin(void)
{
    const struct RaidPhase *phase;
    u32 boss = GetRaidBoss();

    sRaid.pending = FALSE;
    sRaid.curPhase = sRaid.phase++;
    sRaid.savedBattler = gBattleScripting.battler;
    gBattleScripting.battler = boss;

    phase = GetCurrentPhase();
    if (phase->messageDE != NULL && Tourmaline_IsGerman())
        sRaidMessage = phase->messageDE;
    else if (phase->message != NULL)
        sRaidMessage = phase->message;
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

// FALSE: nothing to heal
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

// FALSE: no Mega Evolution in this phase (or not possible)
bool32 Tourmaline_RaidTryMega(void)
{
    u32 boss = GetRaidBoss();

    if (!GetCurrentPhase()->megaEvolve || IsBattlerMegaEvolved(boss))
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

// FALSE: no stat changes in this phase
bool32 Tourmaline_RaidBoosts(void)
{
    const struct RaidPhase *phase = GetCurrentPhase();
    u32 boss = GetRaidBoss();
    bool32 changed = FALSE;
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        s32 stage;

        if (phase->boosts[stat] == 0)
            continue;
        stage = gBattleMons[boss].statStages[stat] + phase->boosts[stat];
        if (stage > MAX_STAT_STAGE)
            stage = MAX_STAT_STAGE;
        if (stage < 0)
            stage = 0;
        gBattleMons[boss].statStages[stat] = stage;
        changed = TRUE;
    }
    if (changed)
        sRaidMessage = TM_TEXT(sText_Boosts_EN, sText_Boosts_DE);
    return changed;
}

// FALSE: no new moves in this phase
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

void Tourmaline_RaidEnd(void)
{
    gBattleScripting.battler = sRaid.savedBattler;
    sRaidMessage = NULL;
}
