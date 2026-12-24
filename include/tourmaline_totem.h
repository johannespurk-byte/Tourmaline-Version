#ifndef GUARD_TOURMALINE_TOTEM_H
#define GUARD_TOURMALINE_TOTEM_H

#include "tourmaline_boss.h"
#include "constants/tourmaline_totems.h"

// Tourmaline: totem battles, the great trials. A wild double battle: the player fights alone with
// one Pokémon (or with two, see .playerDouble); the totem has an aura and calls partners.
// The rules are the same for every totem: no items at all (only a ball once it is beaten, if it can
// be caught), no rewards, and a beaten totem is never fought again.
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
    s8 levelOffset;             // 0 = 2 levels below the totem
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
    u8 status;                  // BOSS_STATUS_* it has when it arrives
    const u8 *callText, *callTextDE;     // shown when the totem calls it; NULL = default
    const u8 *arriveText, *arriveTextDE; // shown when it arrives; NULL = default
};

struct TotemBattle
{
    BOSS_COMMON_FIELDS

    // ---- the aura
    u8 partnerGuard;            // % less damage while a partner is at its side; 0 = none
    u8 partnerHeal;             // % of its HP a partner gives back at the end of a turn; 0 = none
    u8 adapt;                   // % less damage from a move of the same type as the last one; 0 = none
    u8 weakness;                // TYPE_...: the first hit of this type cracks the aura (once per
                                // turning point): its raised stats fall, the next pulse fails

    // ---- partners and calls
    bool8 hasRage;              // TRUE: .rage happens each time one of its partners is beaten
    struct BossAction rage;
    u8 callOrder;               // TOTEM_CALL_*
    u8 maxCalls;                // how often it may call; 0 = once for every partner in the list
    u8 firstCallTurn;           // the first turn at whose end it may call (0 or 1 = after turn 1)
    u8 turnsBetweenCalls;       // turns it waits after a call; 0 = 1
    u8 callChance;              // % chance to call at the end of a turn; 0 = always
    u8 callBelowHp;             // calls only when its HP are at or below this %; 0 = at any HP
    bool8 callAtStart;          // TRUE: the first partner is already there when the battle begins
    bool8 partnersStay;         // TRUE: the partners keep fighting when the totem is beaten
    u8 numPartners;
    struct TotemPartner partners[MAX_TOTEM_PARTNERS];

    // ---- rules for the player
    bool8 playerDouble;         // TRUE: the player fights with two Pokémon instead of one
    bool8 allowRun;             // TRUE: the player may run
};

// overworld (specials, VAR_0x8004 = totem id); see data/tourmaline/totem_people.inc
void Tourmaline_StartTotemBattle(void);
bool8 Tourmaline_FinishTotem(void);
bool8 Tourmaline_IsTotemCleared(void);
void Tourmaline_BufferTotemText(void);
void Tourmaline_PushTotemList(void);
void Tourmaline_MoveOldTotemWin(void);

// battle
bool32 Tourmaline_TotemPlayerSolo(void);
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
