#ifndef GUARD_TOURMALINE_TOTEM_H
#define GUARD_TOURMALINE_TOTEM_H

#include "constants/pokemon.h"
#include "constants/tourmaline_totems.h"

// Tourmaline: totem battles. The totem is a raid boss (it has everything a raid boss has:
// item, ability, moves, IVs/EVs, HP bars, phases, barrier, field effects at the start ...)
// with a totem aura, and it calls partner Pokémon for help. The battle is a wild double
// battle: the player fights alone with one Pokémon (or with two, see .playerDouble), and the
// totem fills the free place next to it with its partners.
// The totems themselves are listed in src/data/tourmaline_totems.h.

#define MAX_TOTEM_PARTNERS 8

// in which order the totem calls its partners
enum TotemCallOrder
{
    TOTEM_CALL_IN_ORDER,    // the list from top to bottom
    TOTEM_CALL_RANDOM,      // a random partner from the list each time
    TOTEM_CALL_CYCLE,       // the list from top to bottom, and then from the top again
};

struct TotemPartner
{
    u16 species;
    u8 level;                   // 0 = the level of the totem minus 2
    u8 nature;                  // NATURE_ADAMANT, ...
    u16 heldItem;
    u8 abilityNum;              // 0, 1 or 2 (2 = hidden ability)
    u16 ability;                // a set ability (ABILITY_...); ABILITY_NONE = the one of .abilityNum
    bool8 shiny;
    u8 ivs[NUM_STATS];          // HP, Atk, Def, Speed, SpAtk, SpDef
    u8 evs[NUM_STATS];          // the same order; up to 252 each, no total limit
    u16 moves[MAX_MON_MOVES];   // all MOVE_NONE: the moves it would know at its level
    u16 hpPercent;              // its HP in % of normal; 0 = normal
    s8 aura[NUM_BATTLE_STATS];  // stat stages it gets when it arrives (its own totem aura)
    u8 status;                  // RAID_STATUS_* it has when it arrives (e.g. a Flame Orb user)
    const u8 *callText;         // shown when the totem calls it (English); NULL = default
    const u8 *callTextDE;       // the same in German
    const u8 *arriveText;       // shown when it arrives; NULL = default
    const u8 *arriveTextDE;
};

struct TotemBattle
{
    const u8 *name;             // e.g. "Totem Gengar" (English)
    const u8 *nameDE;           // the same in German
    u16 raid;                   // RAID_*: the totem Pokémon itself (src/data/tourmaline_raids.h)
    s8 aura[NUM_BATTLE_STATS];  // the totem aura: stat stages at the start
    u16 music;                  // MUS_...; 0 = the totem theme
    const u8 *intro;            // the first message of the battle (English); NULL = default
    const u8 *introDE;
    bool8 playerDouble;         // TRUE: the player fights with two Pokémon instead of one
    bool8 partnersStay;         // TRUE: the partners keep fighting when the totem is beaten
                                // (default: they flee and the player has won)
    u8 callOrder;               // TOTEM_CALL_*
    u8 maxCalls;                // how often it may call; 0 = once for every partner in the list
    u8 firstCallTurn;           // the first turn at whose end it may call (0 or 1 = after turn 1)
    u8 turnsBetweenCalls;       // turns it waits after a call before it calls again
    u8 callChance;              // % chance to call at the end of a turn; 0 = always
    u8 callBelowHp;             // calls only when its HP is at or below this %; 0 = at any HP
    bool8 callAtStart;          // TRUE: the first partner is already at its side when the battle begins
    s8 partnerFaintBoost[NUM_BATTLE_STATS]; // stat stages the totem gets when a partner faints
    u8 numPartners;
    struct TotemPartner partners[MAX_TOTEM_PARTNERS];
};

// overworld (specials, VAR_0x8004 = totem id)
void Tourmaline_StartTotemBattle(void);
bool8 Tourmaline_IsTotemCleared(void);
void Tourmaline_BufferTotemText(void);
void Tourmaline_OnTotemBattleEnd(void);

// battle
bool32 Tourmaline_IsTotemActive(void);
bool32 Tourmaline_TotemPlayerSolo(void);
void Tourmaline_TotemOnBattleStart(void);
bool32 Tourmaline_TotemHidesBall(u32 battler);
bool32 Tourmaline_TotemOpponentLost(void);
u16 Tourmaline_GetTotemMusic(void);
const u8 *Tourmaline_GetTotemIntroMessage(void);
const u8 *Tourmaline_GetTotemBattleMessage(void);
bool32 Tourmaline_TotemTryCall(void);
bool32 Tourmaline_TotemAngerPending(void);

// steps of BattleScript_TourmalineTotemCall / _TotemAnger (BS_TourmalineTotem* natives)
void Tourmaline_TotemCallBegin(void);
void Tourmaline_TotemCallPartner(void);
void Tourmaline_TotemArrived(void);
bool32 Tourmaline_TotemPartnerAura(void);
void Tourmaline_TotemCallEnd(void);
bool32 Tourmaline_TotemAnger(void);

void BS_TourmalineTotemCallBegin(void);
void BS_TourmalineTotemCallPartner(void);
void BS_TourmalineTotemArrived(void);
void BS_TourmalineTotemPartnerAura(void);
void BS_TourmalineTotemCallEnd(void);
void BS_TourmalineTotemAnger(void);

#if TESTING
void Tourmaline_TestStartTotem(u32 id);
void Tourmaline_TestEndTotem(void);
#endif

#endif // GUARD_TOURMALINE_TOTEM_H
