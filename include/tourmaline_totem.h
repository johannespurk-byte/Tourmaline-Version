#ifndef GUARD_TOURMALINE_TOTEM_H
#define GUARD_TOURMALINE_TOTEM_H

#include "tourmaline_secret_codes.h"
#include "constants/pokemon.h"
#include "constants/tourmaline_totems.h"

// Tourmaline: totem battles. They have nothing to do with the raids (tourmaline_raid.h): own
// engine (src/tourmaline_totem.c), own arenas, animations, sounds, music and save bits.
//
// A totem battle is a wild double battle. The player fights alone with one Pokémon (or with two,
// see .playerDouble); the totem has an aura and calls partners that fill the place next to it.
// What it can do is described with "actions" (struct TotemAction). The same kind of action is used
// at the start of the battle, at its turning points, as a pulse of its aura every few turns and
// when one of its partners falls.
//
// Everything about a totem is set in one place: src/data/tourmaline_totems.h.

#define MAX_TOTEM_PARTNERS 8
#define MAX_TOTEM_STAGES   8

#define TOTEM_ANIM_NONE    0xFF // for every animation: play none
#define TOTEM_SHIELD_OFF   0xFF // for .shield: takes the shield away
#define TOTEM_NEXT_PARTNER 0xFF // for .callPartner: the next one in the list

// how the level of the totem is set
enum TotemLevelMode
{
    TOTEM_LEVEL_PARTY,      // like the strongest Pokémon of the player, plus .levelOffset
    TOTEM_LEVEL_FIXED,      // always .level
    TOTEM_LEVEL_AT_LEAST,   // like the strongest Pokémon of the player, but at least .level
};

// where the battle takes place
enum TotemArena
{
    TOTEM_ARENA_NIGHT,      // a shrine of black stone under a violet moon
    TOTEM_ARENA_JUNGLE,     // overgrown altar with totem poles
    TOTEM_ARENA_FIRE,       // altar in a sea of flames
    TOTEM_ARENA_SEA,        // sunken temple
    TOTEM_ARENA_MAP,        // the normal background of the map
    TOTEM_ARENA_COUNT,
};

// in which order the totem calls its partners
enum TotemCallOrder
{
    TOTEM_CALL_IN_ORDER,    // the list from top to bottom
    TOTEM_CALL_RANDOM,      // a random partner from the list each time
    TOTEM_CALL_CYCLE,       // the list from top to bottom, and then from the top again
};

enum TotemStatus
{
    TOTEM_STATUS_NONE,
    TOTEM_STATUS_POISON,
    TOTEM_STATUS_TOXIC,     // badly poisoned
    TOTEM_STATUS_BURN,
    TOTEM_STATUS_PARALYSIS,
    TOTEM_STATUS_SLEEP,
    TOTEM_STATUS_FREEZE,
    TOTEM_STATUS_FROSTBITE,
};

enum TotemWeather
{
    TOTEM_WEATHER_KEEP,     // leave the weather as it is
    TOTEM_WEATHER_RAIN,
    TOTEM_WEATHER_SUN,
    TOTEM_WEATHER_SANDSTORM,
    TOTEM_WEATHER_HAIL,
    TOTEM_WEATHER_SNOW,
    TOTEM_WEATHER_FOG,
    TOTEM_WEATHER_THUNDERSTORM,
    TOTEM_WEATHER_AURORA,
    TOTEM_WEATHER_ECLIPSE,
};

enum TotemTerrain
{
    TOTEM_TERRAIN_KEEP,     // leave the terrain as it is
    TOTEM_TERRAIN_GRASSY,
    TOTEM_TERRAIN_MISTY,
    TOTEM_TERRAIN_ELECTRIC,
    TOTEM_TERRAIN_PSYCHIC,
    TOTEM_TERRAIN_TOXIC,
    TOTEM_TERRAIN_MAGMA,
};

enum TotemRoom
{
    TOTEM_ROOM_KEEP,        // leave the rooms as they are
    TOTEM_ROOM_TRICK,
    TOTEM_ROOM_WONDER,
    TOTEM_ROOM_MAGIC,
};

enum TotemCatch
{
    TOTEM_CATCH_NONE,       // it faints and is gone
    TOTEM_CATCH_GUARANTEED, // the player may throw one ball, which always catches it
    TOTEM_CATCH_RANDOM,     // the player may throw one ball, with the normal catch rate
};

// for .immune: what cannot be done to the totem
#define TOTEM_IMMUNE_STATUS      (1 << 0) // sleep, poison, burn, ...
#define TOTEM_IMMUNE_STAT_DROPS  (1 << 1) // moves and abilities that lower its stats

// for .playerGimmicks: what the player may use; 0 = Mega Evolution, Z-Moves and Ultra Burst
#define TOTEM_GIMMICK_MEGA        (1 << 0)
#define TOTEM_GIMMICK_Z           (1 << 1)
#define TOTEM_GIMMICK_ULTRA_BURST (1 << 2)
#define TOTEM_GIMMICK_DYNAMAX     (1 << 3)
#define TOTEM_GIMMICK_TERA        (1 << 4)
#define TOTEM_GIMMICK_ALL         0x1F
#define TOTEM_GIMMICK_NONE        0x80

// what the totem does. Everything that is left out (0) does not happen.
struct TotemAction
{
    const u8 *message;          // shown first (English); NULL = default text
    const u8 *messageDE;        // the same in German
    u8 anim;                    // B_ANIM_...; 0 = the one of the totem (.anims), TOTEM_ANIM_NONE = none
    u16 music;                  // MUS_...: the battle music changes
    // the totem
    u16 species;                // it turns into this species
    u8 healPercent;             // it gets back % of its max HP (100 = full)
    u16 heldItem;               // it now holds this item
    bool8 megaEvolve;           // it Mega Evolves (it must hold its Mega Stone)
    u16 ability;                // its new ability
    s8 stats[NUM_BATTLE_STATS]; // stat stages, by STAT_ATK, STAT_DEF, STAT_SPEED, STAT_SPATK, ...
    bool8 clearDrops;           // its lowered stats go back to normal
    bool8 cureStatus;           // sleep, poison, burn etc. are gone
    u16 moves[MAX_MON_MOVES];   // new moves; MOVE_NONE keeps the move in that slot
    u8 shield;                  // % less damage (1-90); TOTEM_SHIELD_OFF = the shield is gone
    u8 shieldHits;              // the shield shatters after that many hits; 0 = it holds
    // the field
    u8 weather;                 // TOTEM_WEATHER_*, lasts until something else changes it
    u8 terrain;                 // TOTEM_TERRAIN_*, the same
    u8 room;                    // TOTEM_ROOM_*, for the rest of the battle
    // the player's Pokémon (all that are on the field)
    u8 playerDamage;            // % of their max HP; never makes them faint (1 HP stays)
    u8 playerStatus;            // TOTEM_STATUS_*
    u8 playerStatusChance;      // % chance of it; 0 = always
    s8 playerStats[NUM_BATTLE_STATS]; // stat stages (e.g. -1)
    bool8 clearPlayerBoosts;    // their raised stats go back to normal
    // partners
    u8 callPartner;             // calls this partner (1 = the first in the list, TOTEM_NEXT_PARTNER)
                                // as soon as the place is free, whatever the rules for calls say
};

// a turning point: happens once, as soon as one of its triggers is met
struct TotemStage
{
    u8 belowHp;                 // its HP fall to this % or below
    bool8 lastStand;            // it would be beaten: it stays at 1 HP and the battle goes on
    u8 atTurn;                  // at the end of this turn
    u8 partnersDown;            // when that many of its partners have been beaten
    bool8 holdAtHp;             // with .belowHp: no hit takes it below that mark before this happened
    struct TotemAction action;
};

// the pulse of the aura: the same action again and again, at the end of a turn
struct TotemPulse
{
    u8 everyTurns;              // every how many turns; 0 = no pulse
    u8 firstTurn;               // the first turn; 0 = after .everyTurns turns
    u8 onlyBelowHp;             // only while its HP are at or below this %; 0 = always
    bool8 onlyWithPartner;      // only while a partner is at its side
    struct TotemAction action;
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
    u8 status;                  // TOTEM_STATUS_* it has when it arrives
    const u8 *callText;         // shown when the totem calls it (English); NULL = default
    const u8 *callTextDE;       // the same in German
    const u8 *arriveText;       // shown when it arrives; NULL = default
    const u8 *arriveTextDE;
};

// B_ANIM_... for each moment; 0 = the normal totem animation, TOTEM_ANIM_NONE = none
struct TotemAnims
{
    u8 awaken;                  // the start of the battle
    u8 call;                    // it calls a partner
    u8 arrive;                  // the partner gets its aura
    u8 rage;                    // a partner was beaten
    u8 stage;                   // a turning point
    u8 pulse;                   // the pulse of its aura
    u8 playerHit;               // its aura hits the player's Pokémon
    u8 shield;                  // its shield rises
    u8 shatter;                 // its shield shatters
    u8 victory;                 // it is beaten
};

// extra rewards for the first win, if all the conditions that are set are met
struct TotemChallenge
{
    u8 withinTurns;             // beaten after at most that many turns
    bool8 noFaints;             // none of the player's Pokémon fainted
    struct SecretCodeReward rewards[MAX_SECRET_CODE_REWARDS];
};

struct TotemBattle
{
    // ---- the totem Pokémon
    const u8 *name;             // e.g. "Totem Gengar" (English)
    const u8 *nameDE;           // the same in German
    u16 species;
    u8 levelMode;               // TOTEM_LEVEL_*
    u8 level;                   // for TOTEM_LEVEL_FIXED and _AT_LEAST
    s8 levelOffset;             // added to the level (e.g. 2 = two levels stronger)
    u8 nature;                  // NATURE_...
    u16 heldItem;
    u8 abilityNum;              // 0, 1 or 2 (2 = hidden ability)
    u16 ability;                // a set ability; ABILITY_NONE = the one of .abilityNum
    bool8 shiny;
    u8 ivs[NUM_STATS];          // HP, Atk, Def, Speed, SpAtk, SpDef
    u8 evs[NUM_STATS];
    u16 moves[MAX_MON_MOVES];   // all MOVE_NONE: the moves it would know at its level
    u16 hpPercent;              // its HP in % of normal; 0 = normal

    // ---- its aura and what protects it
    s8 aura[NUM_BATTLE_STATS];  // stat stages at the start
    const u8 *auraText;         // NULL = default
    const u8 *auraTextDE;
    u16 auraColor;              // RGB(red, green, blue), 0-31 each: animations and text box; 0 = gold
    u8 damageCap;               // no hit takes more than % of its max HP; 0 = no limit
    u8 partnerGuard;            // % less damage while a partner is at its side; 0 = none
    u8 immune;                  // TOTEM_IMMUNE_*

    // ---- arena, music, texts, animations
    u8 arena;                   // TOTEM_ARENA_*
    u16 music;                  // MUS_...; 0 = the totem theme
    const u8 *intro;            // the first message of the battle; NULL = default
    const u8 *introDE;
    const u8 *victoryText;      // when it is beaten; NULL = default
    const u8 *victoryTextDE;
    struct TotemAnims anims;

    // ---- the course of the battle
    bool8 hasOpening;           // TRUE: .opening happens right after its aura appeared
    struct TotemAction opening;
    struct TotemPulse pulse;
    u8 numStages;               // how many of the turning points are used
    struct TotemStage stages[MAX_TOTEM_STAGES];
    struct TotemAction rage;    // each time one of its partners is beaten (needs something in it)
    bool8 hasRage;

    // ---- partners and calls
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
    bool8 noBag;                // TRUE: no items
    bool8 allowRun;             // TRUE: the player may run
    bool8 simpleAi;             // TRUE: it picks its moves like a normal wild Pokémon
    u8 playerGimmicks;          // TOTEM_GIMMICK_*; 0 = Mega, Z, Ultra Burst
    u8 turnLimit;               // the totem leaves at the end of this turn and is not beaten; 0 = none
    const u8 *turnLimitText;    // NULL = default
    const u8 *turnLimitTextDE;

    // ---- after the battle
    struct SecretCodeReward rewards[MAX_SECRET_CODE_REWARDS];       // for the first win
    struct SecretCodeReward repeatRewards[MAX_SECRET_CODE_REWARDS]; // for every later win
    struct TotemChallenge challenge;
    bool8 repeatable;           // TRUE: can be fought again after the first win
    u8 catchMode;               // TOTEM_CATCH_*

    // ---- what the person says who offers the battle; NULL = default
    const u8 *offerText, *offerTextDE;       // ends with a yes/no question
    const u8 *goText, *goTextDE;
    const u8 *declineText, *declineTextDE;
    const u8 *wonText, *wonTextDE;           // after the win; the rewards are added
    const u8 *clearedText, *clearedTextDE;   // when it cannot be fought again
};

// overworld (specials, VAR_0x8004 = totem id)
void Tourmaline_StartTotemBattle(void);
bool8 Tourmaline_FinishTotem(void);
bool8 Tourmaline_IsTotemCleared(void);
void Tourmaline_BufferTotemText(void);
void Tourmaline_OnTotemBattleEnd(void);
void Tourmaline_MoveOldTotemWin(void);

// battle: rules and looks
bool32 Tourmaline_IsTotemActive(void);
bool32 Tourmaline_TotemPlayerSolo(void);
bool32 Tourmaline_TotemAllowsBag(void);
bool32 Tourmaline_TotemAllowsRun(void);
bool32 Tourmaline_TotemIsSmart(void);
bool32 Tourmaline_TotemAllowsTeraAndDynamax(void);
bool32 Tourmaline_TotemBlocksGimmick(u32 battler, u32 gimmick);
bool32 Tourmaline_TotemGrantsGimmick(u32 battler, u32 gimmick);
bool32 Tourmaline_TotemHidesBall(u32 battler);
u32 Tourmaline_GetTotemEnvironment(void);
u16 Tourmaline_GetTotemMusic(void);
u16 Tourmaline_GetTotemAuraColor(void);
void Tourmaline_TotemTintPalettes(u32 firstPalette, u32 numPalettes);
void Tourmaline_TotemMarkHpBar(u32 battler, u32 tileId, u8 *tile);
const u8 *Tourmaline_GetTotemIntroMessage(void);
const u8 *Tourmaline_GetTotemBattleMessage(void);

// battle: what happens
void Tourmaline_TotemOnBattleStart(void);
void Tourmaline_TotemSyncSolo(void);
bool32 Tourmaline_TotemOpeningPending(void);
bool32 Tourmaline_TotemStagePending(void);
bool32 Tourmaline_TotemEndTurn(void);
bool32 Tourmaline_TotemOpponentLost(void);
bool32 Tourmaline_TotemVictoryPending(u32 battler);
s32 Tourmaline_TotemAdjustDamage(u32 battler, s32 damage, bool32 isMove);
bool32 Tourmaline_TotemIsImmune(u32 battler, u32 immunity);
void Tourmaline_TotemKeepHp(u32 battler, struct Pokemon *mon, u32 hp, u32 maxHp);

// battle: catching it after the win
bool32 Tourmaline_TotemVictoryCatch(void);
bool32 Tourmaline_TotemVictoryCatchGuaranteed(void);
void Tourmaline_TotemPrepareCatch(u32 battler);
bool32 Tourmaline_TotemCatching(void);

// totemstep in data/battle_scripts_1.s
void BS_TourmalineTotemStep(void);

#if TESTING
void Tourmaline_TestStartTotem(u32 id);
void Tourmaline_TestStartTotemData(const struct TotemBattle *totem);
void Tourmaline_TestEndTotem(void);
void Tourmaline_TestCreateTotem(u32 id);
const struct TotemBattle *Tourmaline_TestGetTotem(u32 id);
u32 Tourmaline_TestGetTotemStagesDone(void);
u32 Tourmaline_TestGetTotemShield(void);
void Tourmaline_TestFinishTotem(u32 id, bool32 won);
#endif

#endif // GUARD_TOURMALINE_TOTEM_H
