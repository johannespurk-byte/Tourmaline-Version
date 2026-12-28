#include "boss_internal.h"
#include "battle_controllers.h"
#include "battle_message.h"
#include "battle_scripts.h"
#include "battle_util.h"
#include "data.h"
#include "difficulty.h"
#include "event_data.h"
#include "malloc.h"
#include "move.h"
#include "random.h"
#include "item.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "tourmaline_difficulty.h"
#include "tourmaline_trainer.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/characters.h"
#include "constants/difficulty.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/songs.h"
#include "constants/trainers.h"

// Tourmaline: what the party files can say about a trainer and their Pokémon besides the usual:
//   Pokémon  "Pre Status:", "Pre HP:", "Stat Boosts:", "Boost ...:", "Types:", "Max HP:",
//            "Entry ...:", "Phase ...:", "Last Stand:", "Every ...:", "Legacy ...:", "Damage Cap:",
//            "Immune:", "Random Item:", "More Moves:", "Evolve:"
//   trainer  "Environment:", "Start ...:", "Reward:", "Exp:", "Match Level:", "Heal Before/After:",
//            "Every ...:", "Final ...:", "Lead:", "Badge Level:", "Team Boosts:", "Victory Music:", "Win Flag:"
// "Text ...:" is in src/trainer_slide.c, "Money:" in Cmd_getmoneyreward, "Level Scaling:" in
// src/tourmaline_difficulty.c. How to write them: TOURMALINE_GUIDE.md.

#define NUM_REWARD_STEPS (6 + 1) // the most rewards a trainer can have, then "Heal After:"

struct TrainerMonState
{
    u32 personality; // so that nothing is left over from another battle
    const struct TrainerMonBoosts *boosts;
    const struct TrainerMonExtra *extra;
    u8 preHp;
    bool8 boosted;
    bool8 entered;
    bool8 typesShown;
    bool8 stood;     // "Last Stand:" has been used
    u8 phasesDone;   // one bit for each phase
    bool8 legacyDone;
    u16 everyTurn;   // the turn in which "Every ...:" has happened last
};

static EWRAM_DATA struct TrainerMonState sMons[MAX_BATTLE_TRAINERS][PARTY_SIZE] = {0};

// the event that is running
static EWRAM_DATA struct
{
    const struct TrainerEvent *event;
    const u8 *text;
    u16 anim;       // before the text; 0 = none
    u16 move;       // for BS_TourmalineTrainerMoveAnim
    u8 battler;
    u8 step;
    u8 effect;
    u8 savedBattler, savedAttacker, savedTarget;
} sRun = {0};

static EWRAM_DATA u8 sStart = 0;       // the opponents whose "Start ...:" has been looked at
static EWRAM_DATA u8 sEntryStep = 0;   // for the battler whose turn it is in Tourmaline_TryTrainerMonEntry
static EWRAM_DATA u8 sStanding = 0;    // battlers whose Last Stand has not been shown yet, one bit each
static EWRAM_DATA u8 sReward = 0;
static EWRAM_DATA u8 sFinal = 0;       // the opponents whose "Final ...:" has happened, one bit each
static EWRAM_DATA u16 sEveryTurn[2] = {0};
static EWRAM_DATA u8 sText[160] = {0};

#if TESTING
static EWRAM_DATA const struct TrainerExtra *sTestTrainer = NULL;
static EWRAM_DATA u8 sTest = 0;        // 1 = for the next battle, 2 = in the battle
#else
#define sTest 0
#endif

static const u32 sPreStatus[] =
{
    [PRE_STATUS_NONE]      = STATUS1_NONE,
    [PRE_STATUS_POISON]    = STATUS1_POISON,
    [PRE_STATUS_TOXIC]     = STATUS1_TOXIC_POISON,
    [PRE_STATUS_BURN]      = STATUS1_BURN,
    [PRE_STATUS_PARALYSIS] = STATUS1_PARALYSIS,
    [PRE_STATUS_SLEEP]     = STATUS1_SLEEP_TURN(3),
    [PRE_STATUS_FREEZE]    = STATUS1_FREEZE,
    [PRE_STATUS_FROSTBITE] = STATUS1_FROSTBITE,
    [PRE_STATUS_DAZE]      = STATUS1_DAZE,
};

// "More Moves:": the first move stays, the other places are drawn from its own moves and the list
static void DrawMoves(struct Pokemon *mon, const struct TrainerMonExtra *extra)
{
    u16 pool[MAX_MON_MOVES + 8];
    u32 count = 0, i;

    for (i = 1; i < MAX_MON_MOVES; i++)
    {
        pool[count] = GetMonData(mon, MON_DATA_MOVE1 + i);
        if (pool[count] != MOVE_NONE)
            count++;
    }
    for (i = 0; i < extra->moveCount; i++)
        pool[count++] = extra->moves[i];
    for (i = 1; i < MAX_MON_MOVES && count != 0; i++)
    {
        u32 n = Random() % count;
        u8 pp = GetMovePP(pool[n]);

        SetMonData(mon, MON_DATA_MOVE1 + i, &pool[n]);
        SetMonData(mon, MON_DATA_PP1 + i, &pp);
        pool[n] = pool[--count];
    }
}

// CreateNPCTrainerPartyFromTrainer: party[slot] has just been made from trainerMon
void Tourmaline_SetUpTrainerMon(struct Pokemon *party, u32 slot, const struct TrainerMon *trainerMon)
{
    struct Pokemon *mon = &party[slot];

    if (trainerMon->extra != NULL)
    {
        const struct TrainerMonExtra *extra = trainerMon->extra;

        if (extra->itemCount != 0)
        {
            u16 item = extra->items[Random() % extra->itemCount];

            SetMonData(mon, MON_DATA_HELD_ITEM, &item);
        }
        if (extra->moveCount != 0)
            DrawMoves(mon, extra);
    }
    if (trainerMon->preStatus != PRE_STATUS_NONE && trainerMon->preStatus < ARRAY_COUNT(sPreStatus))
        SetMonData(mon, MON_DATA_STATUS, &sPreStatus[trainerMon->preStatus]);
    if (trainerMon->preHp != 0 && trainerMon->preHp < 100)
    {
        u32 hp = max(1, GetMonData(mon, MON_DATA_MAX_HP) * trainerMon->preHp / 100);

        SetMonData(mon, MON_DATA_HP, &hp);
    }
    for (u32 trainer = 0; trainer < MAX_BATTLE_TRAINERS; trainer++)
    {
        if (party == gParties[trainer])
        {
            struct TrainerMonState *state = &sMons[trainer][slot];

            memset(state, 0, sizeof(*state));
            state->personality = GetMonData(mon, MON_DATA_PERSONALITY);
            state->boosts = trainerMon->boosts;
            state->extra = trainerMon->extra;
            state->preHp = trainerMon->preHp;
        }
    }
}

// ---------------------------------------------------------------- the state of the battle

// "Boost ...:", "Entry ...:" etc. only count in normal battles against trainers
static bool32 IsTrainerFight(void)
{
    return sTest || (HasAnyBattleFlags(BATTLE_TYPE_TRAINER)
        && !HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER));
}

// NULL if this is no Pokémon with additional settings
static struct TrainerMonState *GetState(u32 battler)
{
    struct TrainerMonState *state;

    if (!IsTrainerFight() || BattlerIsPlayer(battler) || gBattlerPartyIndexes[battler] >= PARTY_SIZE)
        return NULL;
    state = &sMons[GetBattlerTrainer(battler)][gBattlerPartyIndexes[battler]];
    if (state->boosts == NULL && state->extra == NULL)
        return NULL;
    if (!sTest && state->personality != GetMonData(GetBattlerMon(battler), MON_DATA_PERSONALITY))
        return NULL;
    return state;
}

static const struct TrainerMonExtra *GetExtra(u32 battler)
{
    const struct TrainerMonState *state = GetState(battler);

    return state != NULL ? state->extra : NULL;
}

// opponent: 0 or 1. NULL if there is none or if it has no additional settings
static const struct TrainerExtra *GetTrainerExtra(u32 opponent)
{
    u32 trainerId = opponent == 0 ? TRAINER_BATTLE_PARAM.opponentA : TRAINER_BATTLE_PARAM.opponentB;

#if TESTING
    if (sTest)
        return opponent == 0 ? sTestTrainer : NULL;
#endif
    if (!HasAnyBattleFlags(BATTLE_TYPE_TRAINER)
     || HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_EREADER_TRAINER)
     || (opponent == 1 && !HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS))
     || IsSpecialTrainer(trainerId))
        return NULL;
    return GetTrainerStructFromId(trainerId)->extra;
}

// 0 or 1: which of the opponents it belongs to
static u32 GetOpponent(u32 battler)
{
    return GetBattlerTrainer(battler) == B_TRAINER_OPPONENT_B ? 1 : 0;
}

void Tourmaline_TrainerExtrasReset(void)
{
    sStart = 0;
    sEntryStep = 0;
    sStanding = 0;
    sReward = 0;
    sFinal = 0;
    memset(sEveryTurn, 0, sizeof(sEveryTurn));
#if TESTING
    if (sTest == 1)
    {
        sTest = 2;
    }
    else if (sTest == 2)
    {
        sTest = 0;
        sTestTrainer = NULL;
        memset(sMons, 0, sizeof(sMons));
    }
#endif
}

// ---------------------------------------------------------------- before the battle

// "Evolve: No"
bool32 Tourmaline_TrainerMonNeverEvolves(struct Pokemon *mon)
{
    for (u32 trainer = 0; trainer < MAX_BATTLE_TRAINERS; trainer++)
    {
        for (u32 slot = 0; trainer != B_TRAINER_PLAYER && slot < PARTY_SIZE; slot++)
        {
            if (mon == &gParties[trainer][slot])
                return sMons[trainer][slot].extra != NULL && sMons[trainer][slot].extra->noEvolve
                    && sMons[trainer][slot].personality == GetMonData(mon, MON_DATA_PERSONALITY);
        }
    }
    return FALSE;
}

static u32 GetPlayerLead(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != SPECIES_NONE && GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != SPECIES_EGG
         && GetMonData(mon, MON_DATA_HP) != 0)
            return i;
    }
    return 0;
}

static uq4_12_t GetEffect(enum Type type, u32 species)
{
    uq4_12_t effect = GetTypeModifier(type, GetSpeciesType(species, 0));

    if (GetSpeciesType(species, 0) != GetSpeciesType(species, 1))
        effect = uq4_12_multiply(effect, GetTypeModifier(type, GetSpeciesType(species, 1)));
    return effect;
}

// how well it fits against that species: its best move minus the best type of the other one
static s32 RateAgainst(struct Pokemon *mon, u32 foe)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES), i;
    s32 best = 0, danger = 0;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 move = GetMonData(mon, MON_DATA_MOVE1 + i);

        if (move != MOVE_NONE && !IsBattleMoveStatus(move))
            best = max(best, (s32)GetEffect(GetMoveType(move), foe));
    }
    for (i = 0; i < 2; i++)
        danger = max(danger, (s32)GetEffect(GetSpeciesType(foe, i), species));
    return best - danger;
}

// "Lead:": another Pokémon than the first one begins, but never the last one (the ace)
static void PickLead(struct Pokemon *party, struct TrainerMonState *states, u32 lead)
{
    u32 i, pick = 0, count = 0;

    while (count < PARTY_SIZE && GetMonData(&party[count], MON_DATA_SPECIES) != SPECIES_NONE)
        count++;
    if (count < 3 || lead == TRAINER_LEAD_FIRST)
        return;
    if (lead == TRAINER_LEAD_RANDOM)
    {
        pick = Random() % (count - 1);
    }
    else
    {
        u32 foe = GetMonData(&gParties[B_TRAINER_PLAYER][GetPlayerLead()], MON_DATA_SPECIES);

        if (foe == SPECIES_NONE)
            return;
        for (i = 1; i < count - 1; i++)
        {
            if (RateAgainst(&party[i], foe) > RateAgainst(&party[pick], foe))
                pick = i;
        }
    }
    if (pick != 0)
    {
        struct Pokemon *mon = Alloc(sizeof(*mon));
        struct TrainerMonState state;

        *mon = party[0], party[0] = party[pick], party[pick] = *mon;
        Free(mon);
        if (states != NULL)
            state = states[0], states[0] = states[pick], states[pick] = state;
    }
}

// CreateNPCTrainerParty: the party is complete and has the levels of the difficulty
void Tourmaline_FinishTrainerParty(struct Pokemon *party, const struct Trainer *trainer)
{
    const struct TrainerExtra *extra = trainer->extra;
    struct TrainerMonState *states = NULL;
    u32 i, level;

    // with the levels of the difficulty it has grown with the player already
    if (extra != NULL && extra->badgeLevels != 0 && (GetCurrentDifficultyLevel() < DIFFICULTY_HARD || trainer->noLevelScaling))
    {
        s32 badges = 0;

        for (i = 0; i < NUM_BADGES; i++)
            badges += FlagGet(gBadgeFlags[i]) != FALSE;
        for (i = 0; badges != 0 && i < PARTY_SIZE; i++)
        {
            s32 newLevel;

            if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE)
                continue;
            newLevel = (s32)GetMonData(&party[i], MON_DATA_LEVEL) + badges * extra->badgeLevels;
            Tourmaline_SetTrainerMonLevel(&party[i], min(MAX_LEVEL, max(1, newLevel)));
        }
    }
    if (extra != NULL && extra->matchLevel)
    {
        s32 best = 0, playerLevel = Tourmaline_GetPlayerMaxLevel(), up;

        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE)
                best = max(best, (s32)GetMonData(&party[i], MON_DATA_LEVEL));
        }
        up = playerLevel == 0 || best == 0 ? 0 : playerLevel + extra->levelOffset - best;
        for (i = 0; up > 0 && i < PARTY_SIZE; i++) // never weaker than in the party file
        {
            if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE)
                continue;
            level = GetMonData(&party[i], MON_DATA_LEVEL) + up;
            Tourmaline_SetTrainerMonLevel(&party[i], min(level, MAX_LEVEL));
        }
    }

    for (i = 0; i < MAX_BATTLE_TRAINERS; i++)
    {
        if (party == gParties[i])
            states = sMons[i];
    }
    for (i = 0; states != NULL && i < PARTY_SIZE; i++)
    {
        u32 maxHp, hp;
        u32 percent = states[i].extra != NULL ? states[i].extra->maxHp : 0;

        if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE
         || states[i].personality != GetMonData(&party[i], MON_DATA_PERSONALITY)
         || (percent == 0 && states[i].preHp == 0))
            continue;
        maxHp = GetMonData(&party[i], MON_DATA_MAX_HP);
        if (percent != 0)
            maxHp = min(9999, max(1, maxHp * percent / 100));
        hp = states[i].preHp != 0 ? max(1, maxHp * states[i].preHp / 100) : maxHp;
        SetMonData(&party[i], MON_DATA_MAX_HP, &maxHp);
        SetMonData(&party[i], MON_DATA_HP, &hp);
    }
    if (extra != NULL)
        PickLead(party, states, extra->lead);
}

// "Victory Music:", 0 = none
u16 Tourmaline_GetOwnVictoryMusic(u16 trainerId)
{
    const struct TrainerExtra *extra = GetTrainerExtra(0);

    return extra != NULL && trainerId == TRAINER_BATTLE_PARAM.opponentA ? extra->victoryMusic : 0;
}

void Tourmaline_HealBeforeTrainer(void)
{
    for (u32 i = 0; i < 2; i++)
    {
        const struct TrainerExtra *extra = GetTrainerExtra(i);

        if (extra != NULL && extra->healBefore)
            HealPlayerParty();
    }
}

// after the battle is won; the player has read about it in BS_TourmalineTrainerReward
void Tourmaline_HealAfterTrainer(void)
{
    for (u32 i = 0; i < 2; i++)
    {
        const struct TrainerExtra *extra = GetTrainerExtra(i);

        if (extra != NULL && extra->winFlag != 0)
            FlagSet(extra->winFlag);
        if (extra != NULL && extra->healAfter)
            HealPlayerParty();
    }
}

// ---------------------------------------------------------------- types and HP

void Tourmaline_ApplyTrainerMonTypes(u32 battler)
{
    const struct TrainerMonExtra *extra = GetExtra(battler);

    if (extra == NULL || extra->types[0] == TYPE_NONE)
        return;
    gBattleMons[battler].types[0] = extra->types[0];
    gBattleMons[battler].types[1] = extra->types[1];
}

// RecalcBattlerStats: a Mega Evolution etc. has just calculated the HP anew. hp: what it had before
void Tourmaline_KeepTrainerMonHp(u32 battler, struct Pokemon *mon, u32 hp)
{
    const struct TrainerMonExtra *extra = GetExtra(battler);
    u32 maxHp;

    if (extra == NULL || extra->maxHp == 0)
        return;
    maxHp = min(9999, max(1, GetMonData(mon, MON_DATA_MAX_HP) * extra->maxHp / 100));
    hp = min(hp, maxHp);
    SetMonData(mon, MON_DATA_MAX_HP, &maxHp);
    SetMonData(mon, MON_DATA_HP, &hp);
}

// ---------------------------------------------------------------- the texts

static const u8 sText_Boost[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} is brimming\nwith power!${B_SCR_NAME_WITH_PREFIX} strotzt\nvor Kraft!");
static const u8 sText_Immune[] = _("{TM_DE}It is not impressed\nby that at all!$Davon lässt es sich\nnicht beeindrucken!");
static const u8 sText_Type[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} is\nof the {B_BUFF1} type!${B_SCR_NAME_WITH_PREFIX} hat\nden Typ {B_BUFF1}!");
static const u8 sText_Types[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} is of the\n{B_BUFF1} and {B_BUFF2} types!${B_SCR_NAME_WITH_PREFIX} hat die\nTypen {B_BUFF1} und {B_BUFF2}!");
static const u8 sText_Phase[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} is getting\nserious now!${B_SCR_NAME_WITH_PREFIX} macht\njetzt Ernst!");
static const u8 sText_LastStand[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} refuses\nto give up!${B_SCR_NAME_WITH_PREFIX} gibt\nsich nicht geschlagen!");
static const u8 sText_Reflect[] = _("{TM_DE}Reflect protects the\nopposing team!$Reflektor schützt\ndas gegnerische Team!");
static const u8 sText_LightScreen[] = _("{TM_DE}Light Screen protects the\nopposing team!$Lichtschild schützt\ndas gegnerische Team!");
static const u8 sText_AuroraVeil[] = _("{TM_DE}Aurora Veil protects the\nopposing team!$Auroraschleier schützt\ndas gegnerische Team!");
static const u8 sText_Tailwind[] = _("{TM_DE}A tailwind blows from behind\nthe opposing team!$Rückenwind treibt\ndas gegnerische Team an!");
static const u8 sText_Safeguard[] = _("{TM_DE}A veil covers the\nopposing team!$Ein Schleier umhüllt\ndas gegnerische Team!");
static const u8 sText_Mist[] = _("{TM_DE}Mist shrouds the\nopposing team!$Weißnebel umhüllt\ndas gegnerische Team!");
static const u8 sText_StealthRock[] = _("{TM_DE}Pointed stones float in the air\naround your team!$Spitze Steine schweben\num dein Team!");
static const u8 sText_Spikes[] = _("{TM_DE}Spikes were scattered\naround your team!$Rund um dein Team liegen\njetzt Stachler!");
static const u8 sText_ToxicSpikes[] = _("{TM_DE}Poison spikes were scattered\naround your team!$Rund um dein Team liegen\njetzt Giftspitzen!");
static const u8 sText_StickyWeb[] = _("{TM_DE}A sticky web spreads out\nbeneath your team!$Ein klebriges Netz spannt sich\nunter dein Team!");
static const u8 sText_ClearHazards[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} cleared away\nthe traps on its side!${B_SCR_NAME_WITH_PREFIX} räumt die\nFallen auf seiner Seite weg!");
static const u8 sText_Haze[] = _("{TM_DE}All stat changes\nwere eliminated!$Alle Statuswert-Änderungen\nwurden aufgehoben!");
static const u8 sText_Heal[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX}\nregained health!${B_SCR_NAME_WITH_PREFIX}\nbekommt KP zurück!");
static const u8 sText_HealTeam[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} gives\nits team new strength!${B_SCR_NAME_WITH_PREFIX} schenkt\nseinem Team neue Kraft!");
static const u8 sText_Cure[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} shook off\nits status problem!${B_SCR_NAME_WITH_PREFIX} schüttelt\nsein Statusproblem ab!");
static const u8 sText_FocusEnergy[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX}\nis getting pumped!${B_SCR_NAME_WITH_PREFIX}\nläuft zu Hochform auf!");
static const u8 sText_AquaRing[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} surrounds\nitself with a veil of water!${B_SCR_NAME_WITH_PREFIX} umgibt\nsich mit einem Wasserring!");
static const u8 sText_Ability[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} awakens\nthe ability {B_BUFF1}!${B_SCR_NAME_WITH_PREFIX} erweckt\ndie Fähigkeit {B_BUFF1}!");
static const u8 sText_Moves[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} now uses\nother moves!${B_SCR_NAME_WITH_PREFIX} setzt\njetzt andere Attacken ein!");
static const u8 sText_Reward[] = _("{TM_DE}You received {B_LAST_ITEM}\nas a reward!$Du bekommst {B_LAST_ITEM}\nals Belohnung!");
static const u8 sText_Rewards[] = _("{TM_DE}You received {B_LAST_ITEM} x{B_BUFF1}\nas a reward!$Du bekommst {B_LAST_ITEM} x{B_BUFF1}\nals Belohnung!");
static const u8 sText_RewardPC[] = _("{TM_DE}{B_LAST_ITEM} x{B_BUFF1} was sent\nto your PC: the BAG is full!${B_LAST_ITEM} x{B_BUFF1} liegt jetzt\nim PC: Der BEUTEL ist voll!");
static const u8 sText_RewardLost[] = _("{TM_DE}You have no more room\nfor {B_LAST_ITEM}!$Für {B_LAST_ITEM} hast du\nkeinen Platz mehr!");
static const u8 sText_HealAfter[] = _("{TM_DE}Your team was fully healed!$Dein Team wurde\nvollständig geheilt!");

// The texts of the raids and totems say {B_OPPONENT_MON1_NAME}, but here anyone can be meant.
static void UseBossText(u32 battler)
{
    static const u8 sNames[] =
    {
        [B_POSITION_PLAYER_LEFT]    = B_TXT_PLAYER_MON1_NAME,
        [B_POSITION_OPPONENT_LEFT]  = B_TXT_OPPONENT_MON1_NAME,
        [B_POSITION_PLAYER_RIGHT]   = B_TXT_PLAYER_MON2_NAME,
        [B_POSITION_OPPONENT_RIGHT] = B_TXT_OPPONENT_MON2_NAME,
    };
    const u8 *text = gTmBossMessage;
    u32 i;

    for (i = 0; text[i] != EOS && i < sizeof(sText) - 2; i++)
    {
        sText[i] = text[i];
        if (text[i] == PLACEHOLDER_BEGIN)
        {
            i++;
            sText[i] = text[i] == B_TXT_OPPONENT_MON1_NAME ? sNames[GetBattlerPosition(battler)] : text[i];
        }
    }
    sText[i] = EOS;
    gTmBossMessage = sText;
}

// ---------------------------------------------------------------- an event, one thing after the other

static bool32 HasEvent(const struct TrainerEvent *event)
{
    if (event == NULL)
        return FALSE;
    for (u32 i = 0; i < ARRAY_COUNT(event->stages); i++)
    {
        if (event->stages[i] != 0)
            return TRUE;
    }
    return event->effectCount != 0 || event->text != NULL || event->moves[0] != MOVE_NONE || event->ability != ABILITY_NONE || event->music != 0;
}

static void StartEvent(u32 battler, const struct TrainerEvent *event, const u8 *text, u32 anim)
{
    sRun.event = event;
    sRun.text = text;
    sRun.anim = anim;
    sRun.battler = battler;
    sRun.step = 0;
    sRun.effect = 0;
    sRun.savedBattler = gBattleScripting.battler;
    sRun.savedAttacker = gBattlerAttacker;
    sRun.savedTarget = gBattlerTarget;
    BattleScriptCall(BattleScript_TourmalineTrainerEvent);
}

// setting: from the party file; usual: how long it normally lasts. The engine never ends a 0.
static u32 GetTurns(const struct TrainerEffectSetting *setting, u32 usual)
{
    if (setting->value == TRAINER_EFFECT_ALWAYS)
        return 0;
    return setting->value != 0 ? setting->value : usual;
}

static const u8 *ShowMove(u32 move, const u8 *text)
{
    sRun.move = move;
    gTmBossMessage = text;
    return BattleScript_TourmalineTrainerEventMove;
}

static const u8 *SetSideStatus(u32 status, u16 *timer, u16 *total, u32 turns, u32 move, const u8 *text)
{
    u32 side = GetBattlerSide(sRun.battler);

    if (gSideStatuses[side] & status)
        return NULL;
    gSideStatuses[side] |= status;
    *timer = turns;
    if (total != NULL)
        *total = turns;
    return ShowMove(move, text);
}

static bool32 HealTeam(u32 percent)
{
    u32 trainer = GetBattlerTrainer(sRun.battler);
    bool32 healed = FALSE;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[trainer][i];
        u32 hp = GetMonData(mon, MON_DATA_HP), maxHp = GetMonData(mon, MON_DATA_MAX_HP);
        bool32 onField = FALSE;

        for (u32 battler = 0; battler < gBattlersCount; battler++)
        {
            if (GetBattlerTrainer(battler) == trainer && gBattlerPartyIndexes[battler] == i && IsBattlerAlive(battler))
                onField = TRUE;
        }
        if (onField || hp == 0 || hp >= maxHp || GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        hp = min(maxHp, hp + max(1, maxHp * percent / 100));
        SetMonData(mon, MON_DATA_HP, &hp);
        healed = TRUE;
    }
    return healed;
}

// returns the script that shows it, or NULL if there is nothing to do
static const u8 *DoEffect(const struct TrainerEffectSetting *setting)
{
    u32 battler = sRun.battler;
    u32 side = GetBattlerSide(battler), foeSide = side ^ BIT_SIDE;
    struct SideTimer *own = &gSideTimers[side], *foe = &gSideTimers[foeSide];

    switch (setting->effect)
    {
    case TRAINER_EFFECT_RAIN ... TRAINER_EFFECT_ECLIPSE:
        if (!SetBossWeather(battler, setting->effect - TRAINER_EFFECT_RAIN + BOSS_WEATHER_RAIN, GetTurns(setting, 5)))
            return NULL;
        UseBossText(battler);
        return BattleScript_TourmalineTrainerEventWeather;
    case TRAINER_EFFECT_GRASSY_TERRAIN ... TRAINER_EFFECT_MAGMA_TERRAIN:
        if (!SetBossTerrain(battler, setting->effect - TRAINER_EFFECT_GRASSY_TERRAIN + BOSS_TERRAIN_GRASSY, GetTurns(setting, 5)))
            return NULL;
        UseBossText(battler);
        return BattleScript_TourmalineTrainerEventTerrain;
    case TRAINER_EFFECT_TRICK_ROOM ... TRAINER_EFFECT_MAGIC_ROOM:
        if (!SetBossRoom(setting->effect - TRAINER_EFFECT_TRICK_ROOM + BOSS_ROOM_TRICK, GetTurns(setting, 5)))
            return NULL;
        UseBossText(battler);
        return BattleScript_TourmalineTrainerEventRoom;
    case TRAINER_EFFECT_REFLECT:
        return SetSideStatus(SIDE_STATUS_REFLECT, &own->reflectTimer, &own->reflectTimerTotal, GetTurns(setting, 5), MOVE_REFLECT, sText_Reflect);
    case TRAINER_EFFECT_LIGHT_SCREEN:
        return SetSideStatus(SIDE_STATUS_LIGHTSCREEN, &own->lightscreenTimer, &own->lightscreenTimerTotal, GetTurns(setting, 5), MOVE_LIGHT_SCREEN, sText_LightScreen);
    case TRAINER_EFFECT_AURORA_VEIL:
        return SetSideStatus(SIDE_STATUS_AURORA_VEIL, &own->auroraVeilTimer, &own->auroraVeilTimerTotal, GetTurns(setting, 5), MOVE_AURORA_VEIL, sText_AuroraVeil);
    case TRAINER_EFFECT_TAILWIND:
        return SetSideStatus(SIDE_STATUS_TAILWIND, &own->tailwindTimer, NULL, GetTurns(setting, 4), MOVE_TAILWIND, sText_Tailwind);
    case TRAINER_EFFECT_SAFEGUARD:
        return SetSideStatus(SIDE_STATUS_SAFEGUARD, &own->safeguardTimer, NULL, GetTurns(setting, 5), MOVE_SAFEGUARD, sText_Safeguard);
    case TRAINER_EFFECT_MIST:
        return SetSideStatus(SIDE_STATUS_MIST, &own->mistTimer, NULL, GetTurns(setting, 5), MOVE_MIST, sText_Mist);
    case TRAINER_EFFECT_STEALTH_ROCK:
        if (IsHazardOnSide(foeSide, HAZARDS_STEALTH_ROCK))
            return NULL;
        PushHazardTypeToQueue(foeSide, HAZARDS_STEALTH_ROCK);
        return ShowMove(MOVE_STEALTH_ROCK, sText_StealthRock);
    case TRAINER_EFFECT_SPIKES:
        if (foe->spikesAmount >= 3)
            return NULL;
        SetSpikesLayer(foeSide, min(max(1, setting->value), 3 - foe->spikesAmount));
        return ShowMove(MOVE_SPIKES, sText_Spikes);
    case TRAINER_EFFECT_TOXIC_SPIKES:
        if (foe->toxicSpikesAmount >= 2)
            return NULL;
        SetToxicSpikesLayer(foeSide, min(max(1, setting->value), 2 - foe->toxicSpikesAmount));
        return ShowMove(MOVE_TOXIC_SPIKES, sText_ToxicSpikes);
    case TRAINER_EFFECT_STICKY_WEB:
        if (IsHazardOnSide(foeSide, HAZARDS_STICKY_WEB))
            return NULL;
        PushHazardTypeToQueue(foeSide, HAZARDS_STICKY_WEB);
        foe->stickyWebBattlerId = battler;
        foe->stickyWebBattlerSide = side;
        return ShowMove(MOVE_STICKY_WEB, sText_StickyWeb);
    case TRAINER_EFFECT_CLEAR_HAZARDS:
    {
        bool32 cleared = FALSE;

        for (u32 hazard = HAZARDS_NONE + 1; hazard < HAZARDS_MAX_COUNT; hazard++)
            cleared |= IsHazardOnSideAndClear(side, hazard);
        if (!cleared)
            return NULL;
        gBattleStruct->numHazards[side] = 0;
        gTmBossMessage = sText_ClearHazards;
        return BattleScript_TourmalineTrainerEventMessage;
    }
    case TRAINER_EFFECT_HAZE:
        for (u32 i = 0; i < gBattlersCount; i++)
        {
            for (u32 stat = 0; stat < NUM_BATTLE_STATS; stat++)
                gBattleMons[i].statStages[stat] = DEFAULT_STAT_STAGE;
        }
        return ShowMove(MOVE_HAZE, sText_Haze);
    case TRAINER_EFFECT_HEAL:
    {
        u32 heal = gBattleMons[battler].maxHP * setting->value / 100;

        heal = min(heal, gBattleMons[battler].maxHP - gBattleMons[battler].hp);
        if (heal == 0)
            return NULL;
        gBattleStruct->passiveHpUpdate[battler] = -(s32)heal;
        gTmBossMessage = sText_Heal;
        return BattleScript_TourmalineTrainerEventHeal;
    }
    case TRAINER_EFFECT_HEAL_TEAM:
        if (!HealTeam(setting->value))
            return NULL;
        gTmBossMessage = sText_HealTeam;
        return BattleScript_TourmalineTrainerEventMessage;
    case TRAINER_EFFECT_CURE:
        if (!(gBattleMons[battler].status1 & STATUS1_ANY))
            return NULL;
        SetStatus(battler, 0);
        gTmBossMessage = sText_Cure;
        return BattleScript_TourmalineTrainerEventCure;
    case TRAINER_EFFECT_FOCUS_ENERGY:
        if (gBattleMons[battler].volatiles.criticalHitBoost != CRIT_BOOST_NONE)
            return NULL;
        gBattleMons[battler].volatiles.criticalHitBoost = CRIT_BOOST_TWO_STAGES;
        return ShowMove(MOVE_FOCUS_ENERGY, sText_FocusEnergy);
    case TRAINER_EFFECT_AQUA_RING:
        if (gBattleMons[battler].volatiles.aquaRing)
            return NULL;
        gBattleMons[battler].volatiles.aquaRing = TRUE;
        return ShowMove(MOVE_AQUA_RING, sText_AquaRing);
    }
    return NULL;
}

static bool32 AddEventStages(u32 battler, const s8 *eventStages)
{
    s8 stages[NUM_BATTLE_STATS] = {0};
    s32 sum = 0;

    for (u32 i = 0; i < ARRAY_COUNT(((struct TrainerEvent *)0)->stages); i++)
    {
        stages[STAT_ATK + i] = eventStages[i];
        sum += eventStages[i];
    }
    if (!AddStages(battler, stages))
        return FALSE;
    SetStatAnim(sum);
    return TRUE;
}

// the new moves take the first slots, the others stay; a move it already knows only changes its slot
static bool32 ChangeMoves(u32 battler, const enum Move *moves)
{
    struct Pokemon *mon = GetBattlerMon(battler);
    struct BattlePokemon *battleMon = &gBattleMons[battler];

    if (moves[0] == MOVE_NONE)
        return FALSE;
    for (u32 i = 0; i < MAX_MON_MOVES && moves[i] != MOVE_NONE; i++)
    {
        u32 old;

        for (old = 0; old < MAX_MON_MOVES && battleMon->moves[old] != moves[i]; old++)
            ;
        if (old < MAX_MON_MOVES)
        {
            enum Move move = battleMon->moves[i];
            u8 pp = battleMon->pp[i];

            battleMon->moves[i] = battleMon->moves[old];
            battleMon->pp[i] = battleMon->pp[old];
            battleMon->moves[old] = move;
            battleMon->pp[old] = pp;
        }
        else
        {
            battleMon->moves[i] = moves[i];
            battleMon->pp[i] = GetMovePP(moves[i]);
        }
    }
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = battleMon->moves[i];
        u8 pp = battleMon->pp[i];

        SetMonData(mon, MON_DATA_MOVE1 + i, &move);
        SetMonData(mon, MON_DATA_PP1 + i, &pp);
    }
    gBattleStruct->choicedMove[battler] = MOVE_NONE;
    return TRUE;
}

enum { STEP_TEXT, STEP_EFFECTS, STEP_STATS, STEP_ABILITY, STEP_MOVES, STEP_END };

static const u8 *NextOfEvent(void)
{
    const struct TrainerEvent *event = sRun.event;
    u32 battler = sRun.battler;

    if (sRun.step == STEP_TEXT)
    {
        sRun.step++;
        if (event != NULL && event->music != 0)
            PlayBGM(event->music);
        if (sRun.text != NULL)
        {
            gTmBossMessage = sRun.text;
            if (sRun.anim == 0)
                return BattleScript_TourmalineTrainerEventMessage;
            PickAnim(sRun.anim, 0);
            return BattleScript_TourmalineTrainerEventAnim;
        }
    }
    if (event == NULL)
        return NULL;
    if (sRun.step == STEP_EFFECTS)
    {
        while (sRun.effect < event->effectCount)
        {
            const u8 *script = DoEffect(&event->effects[sRun.effect++]);

            if (script != NULL)
                return script;
        }
        sRun.step++;
    }
    if (sRun.step == STEP_STATS)
    {
        sRun.step++;
        if (AddEventStages(battler, event->stages))
            return BattleScript_TourmalineTrainerEventStats;
    }
    if (sRun.step == STEP_ABILITY)
    {
        sRun.step++;
        if (event->ability != ABILITY_NONE && event->ability != gBattleMons[battler].ability)
        {
            gBattleMons[battler].ability = event->ability;
            PREPARE_ABILITY_BUFFER(gBattleTextBuff1, event->ability);
            gTmBossMessage = sText_Ability;
            return BattleScript_TourmalineTrainerEventAbility;
        }
    }
    if (sRun.step == STEP_MOVES)
    {
        sRun.step++;
        if (ChangeMoves(battler, event->moves))
        {
            gTmBossMessage = sText_Moves;
            return BattleScript_TourmalineTrainerEventMessage;
        }
    }
    return NULL;
}

// data/tourmaline/boss_battle_scripts.inc: again and again until everything has been done
void BS_TourmalineTrainerEvent(void)
{
    const u8 *script = NULL;

    gBattleScripting.battler = sRun.battler;
    gBattlerAttacker = sRun.battler;
    gBattlerTarget = GetBattlerAtPosition(GetBattlerPosition(sRun.battler) ^ BIT_SIDE);
    if (!IsBattlerAlive(gBattlerTarget) && IsDoubleBattle() && IsBattlerAlive(GetPartnerBattler(gBattlerTarget)))
        gBattlerTarget = GetPartnerBattler(gBattlerTarget);
    if (IsBattlerAlive(sRun.battler))
        script = NextOfEvent();
    if (script == NULL)
    {
        gBattleScripting.battler = sRun.savedBattler;
        gBattlerAttacker = sRun.savedAttacker;
        gBattlerTarget = sRun.savedTarget;
        script = BattleScript_TourmalineBossReturn;
    }
    gBattlescriptCurrInstr = script;
}

void BS_TourmalineTrainerMoveAnim(void)
{
    if (!(gHitMarker & (HITMARKER_NO_ANIMATIONS | HITMARKER_DISABLE_ANIMATION)))
    {
        BtlController_EmitMoveAnimation(sRun.battler, B_COMM_TO_CONTROLLER, sRun.move, 0, 0, 0, gBattleMons[sRun.battler].friendship, 0);
        MarkBattlerForControllerExec(sRun.battler);
    }
    gBattlescriptCurrInstr += 5;
}

// ---------------------------------------------------------------- what happens when. TRUE = a battle script was started

// DoSwitchInEvents: a Pokémon has entered the battle
bool32 Tourmaline_TryTrainerMonBoosts(u32 battler)
{
    struct TrainerMonState *state = GetState(battler);
    const struct TrainerMonBoosts *boosts = state != NULL ? state->boosts : NULL;
    const struct TrainerExtra *extra;
    s8 stages[7] = {0};

    if (!IsTrainerFight() || BattlerIsPlayer(battler) || IsOnPlayerSide(battler) || !IsBattlerAlive(battler))
        return FALSE;
    if (boosts != NULL && state->boosted && boosts->once)
        boosts = NULL;
    extra = GetTrainerExtra(GetOpponent(battler));
    for (u32 i = 0; i < ARRAY_COUNT(stages); i++)
        stages[i] = (boosts != NULL ? boosts->stages[i] : 0) + (extra != NULL ? extra->teamBoosts[i] : 0);
    if (boosts != NULL)
        state->boosted = TRUE;
    if (!AddEventStages(battler, stages))
        return FALSE;
    gBattleScripting.battler = battler;
    gTmBossMessage = boosts != NULL && boosts->text != NULL ? boosts->text : sText_Boost;
    BattleScriptCall(BattleScript_TourmalineTrainerBoost);
    return TRUE;
}

// DoSwitchInEvents, until it returns FALSE: only does something at the start of the battle
bool32 Tourmaline_TryTrainerStart(void)
{
    while (sStart < 2)
    {
        u32 opponent = sStart++;
        u32 battler = GetBattlerAtPosition(opponent == 0 ? B_POSITION_OPPONENT_LEFT : B_POSITION_OPPONENT_RIGHT);
        const struct TrainerExtra *extra = GetTrainerExtra(opponent);

        if (extra != NULL && HasEvent(extra->start) && IsBattlerAlive(battler))
        {
            StartEvent(battler, extra->start, extra->start->text, 0);
            return TRUE;
        }
    }
    return FALSE;
}

// what a beaten Pokémon has left behind for the one that comes after it
static bool32 StartLegacy(u32 battler)
{
    u32 trainer = GetBattlerTrainer(battler);

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct TrainerMonState *state = &sMons[trainer][slot];
        struct Pokemon *mon = &gParties[trainer][slot];

        if (state->extra == NULL || state->legacyDone || !HasEvent(state->extra->legacy) || slot == gBattlerPartyIndexes[battler]
         || GetMonData(mon, MON_DATA_HP) != 0 || (!sTest && state->personality != GetMonData(mon, MON_DATA_PERSONALITY)))
            continue;
        state->legacyDone = TRUE;
        StartEvent(battler, state->extra->legacy, state->extra->legacy->text, 0);
        return TRUE;
    }
    return FALSE;
}

// all others have been beaten (a team of one has no last Pokémon)
static bool32 IsLastOfTeam(u32 battler)
{
    u32 trainer = GetBattlerTrainer(battler), beaten = 0;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &gParties[trainer][slot];

        if (slot == gBattlerPartyIndexes[battler] || GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (GetMonData(mon, MON_DATA_HP) != 0)
            return FALSE;
        beaten++;
    }
    return beaten != 0;
}

// DoSwitchInEvents, for the same battler until it returns FALSE
bool32 Tourmaline_TryTrainerMonEntry(u32 battler)
{
    struct TrainerMonState *state = GetState(battler);
    const struct TrainerMonExtra *extra = state != NULL ? state->extra : NULL;

    if (extra != NULL && IsBattlerAlive(battler))
    {
        if (sEntryStep == 0)
        {
            sEntryStep++;
            if (extra->types[0] != TYPE_NONE && !state->typesShown)
            {
                state->typesShown = TRUE;
                PREPARE_TYPE_BUFFER(gBattleTextBuff1, extra->types[0]);
                PREPARE_TYPE_BUFFER(gBattleTextBuff2, extra->types[1]);
                StartEvent(battler, NULL, extra->types[0] == extra->types[1] ? sText_Type : sText_Types, 0);
                return TRUE;
            }
        }
        if (sEntryStep == 1)
        {
            sEntryStep++;
            if (HasEvent(extra->entry) && !(state->entered && extra->entryOnce))
            {
                state->entered = TRUE;
                StartEvent(battler, extra->entry, extra->entry->text, 0);
                return TRUE;
            }
        }
    }
    if (IsTrainerFight() && IsBattlerAlive(battler) && !IsOnPlayerSide(battler))
    {
        const struct TrainerExtra *trainer = GetTrainerExtra(GetOpponent(battler));
        u32 opponent = GetOpponent(battler);

        if (sEntryStep < 2)
            sEntryStep = 2;
        if (sEntryStep == 2)
        {
            sEntryStep++;
            if (StartLegacy(battler))
            {
                sEntryStep--; // there may be another one
                return TRUE;
            }
        }
        if (sEntryStep == 3)
        {
            sEntryStep++;
            if (trainer != NULL && HasEvent(trainer->final) && !(sFinal & (1u << opponent)) && IsLastOfTeam(battler))
            {
                sFinal |= 1u << opponent;
                StartEvent(battler, trainer->final, trainer->final->text, 0);
                return TRUE;
            }
        }
    }
    sEntryStep = 0;
    return FALSE;
}

// Wherever a Pokémon loses HP, for each hit first for the HP bar and then for the real HP (like
// Phoenix Ash). Until the text has been shown it cannot be beaten, not even by a second hit.
s32 Tourmaline_LastStandAdjustDamage(u32 battler, s32 damage)
{
    struct TrainerMonState *state;
    s32 hp = gBattleMons[battler].hp;

    if (damage <= 0 || hp == 0)
        return damage;
    state = GetState(battler);
    if (state != NULL && state->extra != NULL && state->extra->damageCap != 0)
        damage = min(damage, max(1, gBattleMons[battler].maxHP * state->extra->damageCap / 100));
    if (damage < hp)
        return damage;
    if (state == NULL || state->extra == NULL || !state->extra->lastStand)
        return damage;
    if (!state->stood)
    {
        state->stood = TRUE;
        sStanding |= 1u << battler;
    }
    return (sStanding & (1u << battler)) ? hp - 1 : damage;
}

// after a move and at the end of a turn, until it returns FALSE
bool32 Tourmaline_TrainerMonEventPending(void)
{
    if (gBattleOutcome != 0 || !IsTrainerFight())
        return FALSE;
    for (u32 battler = 0; battler < gBattlersCount; battler++)
    {
        struct TrainerMonState *state = GetState(battler);
        const struct TrainerMonExtra *extra = state != NULL ? state->extra : NULL;

        if (sStanding & (1u << battler))
        {
            sStanding &= ~(1u << battler);
            if (extra != NULL && IsBattlerAlive(battler))
            {
                StartEvent(battler, NULL, extra->lastStandText != NULL ? extra->lastStandText : sText_LastStand, B_ANIM_TM_RAID_PHASE);
                return TRUE;
            }
        }
        if (extra == NULL || !IsBattlerAlive(battler))
            continue;
        for (u32 i = 0; i < extra->phaseCount; i++)
        {
            const struct TrainerEvent *phase = &extra->phases[i];

            if ((state->phasesDone & (1u << i)) || gBattleMons[battler].hp * 100 > gBattleMons[battler].maxHP * phase->belowHp)
                continue;
            state->phasesDone |= 1u << i;
            StartEvent(battler, phase, phase->text != NULL ? phase->text : sText_Phase, B_ANIM_TM_RAID_PHASE);
            return TRUE;
        }
    }
    return FALSE;
}

static bool32 IsDue(u32 everyTurns, u16 *lastTurn)
{
    if (everyTurns == 0 || *lastTurn == gBattleTurnCounter || gBattleTurnCounter == 0 || gBattleTurnCounter % everyTurns != 0)
        return FALSE;
    *lastTurn = gBattleTurnCounter;
    return TRUE;
}

// at the end of a turn, until it returns FALSE: "Every ...:" of the trainer and of the Pokémon
bool32 Tourmaline_TrainerTurnEventPending(void)
{
    if (gBattleOutcome != 0 || !IsTrainerFight())
        return FALSE;
    for (u32 battler = 0; battler < gBattlersCount; battler++)
    {
        struct TrainerMonState *state = GetState(battler);
        const struct TrainerExtra *trainer;

        if (IsOnPlayerSide(battler) || !IsBattlerAlive(battler))
            continue;
        trainer = GetTrainerExtra(GetOpponent(battler));
        if (trainer != NULL && HasEvent(trainer->every) && IsDue(trainer->everyTurns, &sEveryTurn[GetOpponent(battler)]))
        {
            StartEvent(battler, trainer->every, trainer->every->text, 0);
            return TRUE;
        }
        if (state != NULL && state->extra != NULL && HasEvent(state->extra->every) && IsDue(state->extra->everyTurns, &state->everyTurn))
        {
            StartEvent(battler, state->extra->every, state->extra->every->text, 0);
            return TRUE;
        }
    }
    return FALSE;
}

// "Immune:"
bool32 Tourmaline_TrainerMonIsImmune(u32 battler, u32 immunity)
{
    const struct TrainerMonExtra *extra = GetExtra(battler);

    if (extra == NULL || !(extra->immune & immunity))
        return FALSE;
    gTmBossMessage = sText_Immune;
    return TRUE;
}

// ---------------------------------------------------------------- after the battle

// "Exp:" of the trainer of the Pokémon that has just been beaten
u32 Tourmaline_AdjustTrainerExp(u32 fainted, u32 exp)
{
    const struct TrainerExtra *extra;

    if (IsOnPlayerSide(fainted))
        return exp;
    extra = GetTrainerExtra(GetOpponent(fainted));
    if (extra != NULL && extra->exp != 0)
        exp = max(1, exp * extra->exp / 100);
    return exp;
}

// the next reward, or the healing. NULL = there is nothing more
static const u8 *NextReward(void)
{
    while (sReward < 2 * NUM_REWARD_STEPS)
    {
        const struct TrainerExtra *extra = GetTrainerExtra(sReward / NUM_REWARD_STEPS);
        u32 step = sReward++ % NUM_REWARD_STEPS;

        if (extra == NULL)
            continue;
        if (step == NUM_REWARD_STEPS - 1)
        {
            if (extra->healAfter)
                return sText_HealAfter;
        }
        else if (step < extra->rewardCount)
        {
            const struct TrainerReward *reward = &extra->rewards[step];

            gLastUsedItem = reward->item;
            PREPARE_BYTE_NUMBER_BUFFER(gBattleTextBuff1, 2, reward->count);
            if (AddBagItem(reward->item, reward->count))
            {
                PlayFanfare(MUS_OBTAIN_ITEM);
                return reward->count == 1 ? sText_Reward : sText_Rewards;
            }
            return AddPCItem(reward->item, reward->count) ? sText_RewardPC : sText_RewardLost;
        }
    }
    return NULL;
}

void BS_TourmalineTrainerReward(void)
{
    gTmBossMessage = NextReward();
    gBattlescriptCurrInstr = gTmBossMessage != NULL ? gBattlescriptCurrInstr + 5 : BattleScript_TourmalineBossReturn;
}

// ---------------------------------------------------------------- the background

// "Environment:" of the trainer, BATTLE_ENVIRONMENT_COUNT if there is none
u32 Tourmaline_GetTrainerEnvironment(void)
{
    if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER)
     && !HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_EREADER_TRAINER)
     && !IsSpecialTrainer(TRAINER_BATTLE_PARAM.opponentA))
    {
        u32 environment = GetTrainerStructFromId(TRAINER_BATTLE_PARAM.opponentA)->environment;

        if (environment != 0)
            return environment - 1;
    }
    return BATTLE_ENVIRONMENT_COUNT;
}

#if TESTING
void Tourmaline_TestSetTrainerMonExtra(u32 slot, const struct TrainerMonExtra *extra)
{
    if (sTest != 1) // nothing stays from the test before
    {
        memset(sMons, 0, sizeof(sMons));
        sTestTrainer = NULL;
    }
    sTest = 1;
    sMons[B_TRAINER_OPPONENT_A][slot].extra = extra;
}

void Tourmaline_TestSetTrainerExtra(const struct TrainerExtra *extra)
{
    if (sTest != 1) // nothing stays from the test before
    {
        memset(sMons, 0, sizeof(sMons));
        sTestTrainer = NULL;
    }
    sTest = 1;
    sTestTrainer = extra;
}
#endif
