#ifndef GUARD_TOURMALINE_RAID_H
#define GUARD_TOURMALINE_RAID_H

#include "tourmaline_secret_codes.h"
#include "constants/tourmaline_raids.h"

// Tourmaline: raid boss battles. A raid is a wild battle against one strong boss.
// The boss cannot be caught and the player cannot run. When its HP runs out (or drops
// below a set mark), it does not faint but enters its next phase: it heals, can
// Mega Evolve, raises its stats and learns new moves. Only in its last phase can it
// be beaten. The raids themselves are listed in src/data/tourmaline_raids.h.

#define MAX_RAID_PHASES 4

struct RaidPhase
{
    u8 hpThreshold;             // % of HP at which the phase starts; 0 = when the boss would faint
    u8 healPercent;             // % of its max HP it gets back (100 = full)
    bool8 megaEvolve;           // TRUE: Mega Evolves (the boss must hold its Mega Stone)
    bool8 cureStatus;           // TRUE: sleep, poison, burn etc. are gone
    s8 boosts[NUM_BATTLE_STATS];// stat stages to add, by STAT_ATK, STAT_DEF, STAT_SPEED, ...
    u16 moves[MAX_MON_MOVES];   // new moves; MOVE_NONE keeps the move in that slot
    const u8 *message;          // shown when the phase starts (English); NULL = default text
    const u8 *messageDE;        // the same in German
};

struct RaidBoss
{
    const u8 *name;             // e.g. "Mega Audino Raid" (English)
    const u8 *nameDE;           // the same in German
    u16 species;
    u8 level;
    u8 nature;                  // NATURE_ADAMANT, ... (NATURE_HARDY if left out)
    u16 heldItem;               // the Mega Stone, if it should Mega Evolve
    u8 abilityNum;              // 0, 1 or 2 (2 = hidden ability)
    bool8 shiny;
    u8 ivs[NUM_STATS];          // HP, Atk, Def, Speed, SpAtk, SpDef
    u8 evs[NUM_STATS];          // the same order; up to 252 each, no total limit
    u16 moves[MAX_MON_MOVES];   // all MOVE_NONE: the moves it would know at its level
    bool8 allowBag;             // TRUE: the player may use items (no Poké Balls)
    u8 numPhases;               // how many of the phases below are used
    struct RaidPhase phases[MAX_RAID_PHASES];
    struct SecretCodeReward rewards[MAX_SECRET_CODE_REWARDS]; // for the first win
    bool8 repeatable;           // TRUE: can be fought again after the first win (no rewards then)
};

// overworld (specials, VAR_0x8004 = raid id)
void Tourmaline_StartRaidBattle(void);
bool8 Tourmaline_FinishRaid(void);
bool8 Tourmaline_IsRaidCleared(void);
void Tourmaline_BufferRaidText(void);
void Tourmaline_OnRaidBattleEnd(void);

// battle
bool32 Tourmaline_IsRaidActive(void);
bool32 Tourmaline_RaidAllowsBag(void);
s32 Tourmaline_RaidAdjustDamage(u32 battler, s32 damage);
bool32 Tourmaline_RaidPhasePending(void);
const u8 *Tourmaline_GetRaidBattleMessage(void);

const u8 *Tourmaline_GetRaidIntroMessage(void);

// steps of BattleScript_TourmalineRaidPhase (called by the BS_TourmalineRaid* natives)
void Tourmaline_RaidBegin(void);
bool32 Tourmaline_RaidHeal(void);
bool32 Tourmaline_RaidTryMega(void);
void Tourmaline_RaidMegaDone(void);
bool32 Tourmaline_RaidBoosts(void);
bool32 Tourmaline_RaidMoves(void);
void Tourmaline_RaidEnd(void);

void BS_TourmalineRaidBegin(void);
void BS_TourmalineRaidHeal(void);
void BS_TourmalineRaidTryMega(void);
void BS_TourmalineRaidMegaDone(void);
void BS_TourmalineRaidBoosts(void);
void BS_TourmalineRaidMoves(void);
void BS_TourmalineRaidEnd(void);

#endif // GUARD_TOURMALINE_RAID_H
