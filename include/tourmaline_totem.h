#ifndef GUARD_TOURMALINE_TOTEM_H
#define GUARD_TOURMALINE_TOTEM_H

#include "tourmaline_boss.h"
#include "constants/tourmaline_totems.h"

// Tourmaline: totem battles, the great trials. A wild double battle: the player fights alone with
// one Pokémon (or with two, see .playerDouble); the totem has an aura and calls partners.
// The rules are the same for every totem: no items at all (only a ball once it is beaten, if it can
// be caught), no rewards, and a beaten totem is gone for good. The player finds it on a map.
// How to make a totem: src/data/tourmaline/LIESMICH.txt

#define MAX_TOTEM_PARTNERS 8

enum TotemArena
{
    TOTEM_ARENA_NIGHT,      // a shrine of black stone under a violet moon
    TOTEM_ARENA_JUNGLE,     // overgrown altar with totem poles
    TOTEM_ARENA_FIRE,       // altar in a sea of flames
    TOTEM_ARENA_SEA,        // sunken temple
    TOTEM_ARENA_MAP,        // the normal background of the map
    TOTEM_ARENA_STORM,      // a peak above the clouds, in the middle of a thunderstorm
    TOTEM_ARENA_ICE,        // a frozen hall under the northern lights
    TOTEM_ARENA_COUNT,
};

// in which order the totem calls its partners
enum TotemCallOrder
{
    TOTEM_CALL_IN_ORDER,    // the list from top to bottom
    TOTEM_CALL_RANDOM,      // a random one each time
    TOTEM_CALL_CYCLE,       // the list from top to bottom, again and again
};

struct TotemPartner
{
    u16 species;
    u8 level;                   // 0 = the level of the totem plus .levelOffset
    s8 levelOffset;             // e.g. -2 = 2 levels below the totem
    u8 nature;                  // NATURE_ADAMANT, ...
    u8 gender;                  // BOSS_GENDER_*
    u16 heldItem;
    u8 abilityNum;              // 0, 1 or 2 (2 = hidden ability)
    u16 ability;                // a set ability (ABILITY_...); ABILITY_NONE = the one of .abilityNum
    bool8 shiny;
    u8 ivs[NUM_STATS];          // HP, Atk, Def, Speed, SpAtk, SpDef
    u8 evs[NUM_STATS];          // the same order; up to 252 each, no total limit
    u16 moves[MAX_MON_MOVES];   // all MOVE_NONE: the moves it would know at its level
    u16 hpPercent;              // its HP in % of normal; 0 = normal
    s8 aura[NUM_BATTLE_STATS];  // stat stages it gets when it arrives (its own totem aura)
    u8 status;                  // BOSS_STATUS_* it has when it arrives
    const u8 *callText, *callTextDE;     // shown when the totem calls it; NULL = default
    const u8 *arriveText, *arriveTextDE; // shown when it arrives; NULL = default
};

struct TotemBattle
{
    BOSS_COMMON_FIELDS

    // ==== only totems: the aura
    u8 partnerGuard;            // % less damage while a partner is at its side
    u8 partnerHeal;             // % of its HP a partner gives back at the end of a turn
    u8 adapt;                   // % less damage from a move of the same type as the last one
    u8 weakness;                // TYPE_...: a hit of this type cracks the aura
    u8 crackStages;             // the crack: that many stages less for everything that is raised
    bool8 crackStopsPulse;      // the crack: TRUE = the next pulse fails
    bool8 crackRepeats;         // FALSE: once per turning point; TRUE: every hit of this type

    // ==== only totems: partners
    u8 maxCalls;                // how often it calls on its own (BOSS_UNLIMITED = no limit)
    u8 callOrder;               // TOTEM_CALL_*
    bool8 callAtStart;          // TRUE: the first partner is already there when the battle begins
    u8 firstCallTurn;           // the first turn at whose end it may call
    u8 turnsBetweenCalls;       // turns it waits after a call
    u8 callChance;              // % chance to call at the end of a turn; 0 = always
    u8 callBelowHp;             // calls only when its HP are at or below this %; 0 = at any HP
    bool8 partnersStay;         // TRUE: the partners keep fighting when the totem is beaten
    struct BossAction rage;     // happens each time one of its partners is beaten
    struct TotemPartner partners[MAX_TOTEM_PARTNERS];

    // ==== only totems: rules
    bool8 tryAgain;             // TRUE: who loses stays where they are and the script goes on (it has to heal the party)
    bool8 playerDouble;         // TRUE: the player fights with two Pokémon instead of one
};

// totem_trial.c
bool32 Tourmaline_IsTotemBeaten(u32 id);
void Tourmaline_StartTotemBattle(void);               // VAR_0x8004 = totem id
bool8 Tourmaline_FinishTotem(void);
void Tourmaline_MoveOldTotemWin(void);

// battle
bool32 Tourmaline_TotemPlayerSolo(void);
bool32 Tourmaline_TotemStandsAside(u32 battler);
void Tourmaline_TotemSyncSolo(void);
bool32 Tourmaline_TotemHidesBall(u32 battler);
bool32 Tourmaline_TotemOpponentLost(void);

#if TESTING
void Tourmaline_TestStartTotem(u32 id);
void Tourmaline_TestStartTotemData(const struct TotemBattle *totem);
void Tourmaline_TestCreateTotem(u32 id);
const struct TotemBattle *Tourmaline_TestGetTotem(u32 id);
void Tourmaline_TestFinishTotem(u32 id, bool32 won);
#endif

#endif // GUARD_TOURMALINE_TOTEM_H
