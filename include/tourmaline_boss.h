#ifndef GUARD_TOURMALINE_BOSS_H
#define GUARD_TOURMALINE_BOSS_H

#include "tourmaline_secret_codes.h"
#include "constants/pokemon.h"
#include "constants/tourmaline_boss.h"

// Tourmaline: what raid bosses and totems have in common. docs: src/data/tourmaline/LIESMICH.txt
//
//   src/tourmaline/boss_core.c     rules, damage, turning points, what happens at the end of a turn
//   src/tourmaline/boss_action.c   carries out an action (struct BossAction), step by step
//   src/tourmaline/boss_texts.h    all messages of the battles
//   src/tourmaline/raid_battle.c   only raids: raid types, charged attack, stun, cheers
//   src/tourmaline/raid_den.c      only raids: board, offer, unlocking, raid of the day, rank, rewards
//   src/tourmaline/totem_battle.c  only totems: partners, adaptation, crack in the aura
//   src/tourmaline/totem_trial.c   only totems: list of the trials, offer, saving the win
//   data/tourmaline/               scripts of the battles and of the people
//   src/data/tourmaline/           one file for each raid boss and each totem

#define MAX_BOSS_STAGES    8

#define BOSS_ANIM_NONE     0xFF // for every animation: play none
#define BOSS_SHIELD_OFF    0xFF // for .shield: takes the shield away
#define BOSS_NEXT_PARTNER  0xFF // for .callPartner: the next one in the list

// how the level is set
enum BossLevelMode
{
    BOSS_LEVEL_PARTY,       // like the strongest Pokémon of the player, plus .levelOffset
    BOSS_LEVEL_FIXED,       // always .level
    BOSS_LEVEL_AT_LEAST,    // like the strongest Pokémon of the player, but at least .level
};

enum BossStatus
{
    BOSS_STATUS_NONE,
    BOSS_STATUS_POISON,
    BOSS_STATUS_TOXIC,      // badly poisoned
    BOSS_STATUS_BURN,
    BOSS_STATUS_PARALYSIS,
    BOSS_STATUS_SLEEP,
    BOSS_STATUS_FREEZE,
    BOSS_STATUS_FROSTBITE,
};

enum BossWeather
{
    BOSS_WEATHER_KEEP,      // leave the weather as it is
    BOSS_WEATHER_RAIN,
    BOSS_WEATHER_SUN,
    BOSS_WEATHER_SANDSTORM,
    BOSS_WEATHER_HAIL,
    BOSS_WEATHER_SNOW,
    BOSS_WEATHER_FOG,
    BOSS_WEATHER_THUNDERSTORM,
    BOSS_WEATHER_AURORA,
    BOSS_WEATHER_ECLIPSE,
};

enum BossTerrain
{
    BOSS_TERRAIN_KEEP,      // leave the terrain as it is
    BOSS_TERRAIN_GRASSY,
    BOSS_TERRAIN_MISTY,
    BOSS_TERRAIN_ELECTRIC,
    BOSS_TERRAIN_PSYCHIC,
    BOSS_TERRAIN_TOXIC,
    BOSS_TERRAIN_MAGMA,
};

enum BossRoom
{
    BOSS_ROOM_KEEP,         // leave the rooms as they are
    BOSS_ROOM_TRICK,
    BOSS_ROOM_WONDER,
    BOSS_ROOM_MAGIC,
};

enum BossCatch
{
    BOSS_CATCH_NONE,        // it faints and is gone
    BOSS_CATCH_GUARANTEED,  // the player may throw one ball, which always catches it
    BOSS_CATCH_RANDOM,      // the player may throw one ball, with the normal catch rate
};

// for .immune: what cannot be done to the boss
#define BOSS_IMMUNE_STATUS      (1 << 0) // sleep, poison, burn, ...
#define BOSS_IMMUNE_STAT_DROPS  (1 << 1) // moves and abilities that lower its stats

// for .playerGimmicks: what the player may use
#define BOSS_GIMMICK_MEGA        (1 << 0)
#define BOSS_GIMMICK_Z           (1 << 1)
#define BOSS_GIMMICK_ULTRA_BURST (1 << 2)
#define BOSS_GIMMICK_DYNAMAX     (1 << 3)
#define BOSS_GIMMICK_TERA        (1 << 4)
#define BOSS_GIMMICK_ALL         0x1F
#define BOSS_GIMMICK_NONE        0x80

// what the boss does. Everything that is left out (0) does not happen.
struct BossAction
{
    const u8 *message;          // shown first (English); NULL = default text
    const u8 *messageDE;        // the same in German
    u8 anim;                    // B_ANIM_...; 0 = the one of the boss (.anims), BOSS_ANIM_NONE = none
    u16 music;                  // MUS_...: the battle music changes
    // the boss
    u16 species;                // it turns into this species
    u8 teraType;                // Tera raid: its new Tera type
    u8 healPercent;             // it gets back % of its max HP (100 = full)
    u16 heldItem;               // it now holds this item
    bool8 megaEvolve;           // it Mega Evolves (it must hold its Mega Stone)
    u16 ability;                // its new ability
    s8 stats[NUM_BATTLE_STATS]; // stat stages, by STAT_ATK, STAT_DEF, STAT_SPEED, STAT_SPATK, ...
    bool8 clearDrops;           // its lowered stats go back to normal
    bool8 cureStatus;           // sleep, poison, burn etc. are gone
    u16 moves[MAX_MON_MOVES];   // new moves; MOVE_NONE keeps the move in that slot
    u8 shield;                  // % less damage (1-90); BOSS_SHIELD_OFF = the shield is gone
    u8 shieldHits;              // the shield shatters after that many hits; 0 = it holds
    // the field
    u8 weather;                 // BOSS_WEATHER_*, lasts until something else changes it
    u8 terrain;                 // BOSS_TERRAIN_*, the same
    u8 room;                    // BOSS_ROOM_*, for the rest of the battle
    // the player's Pokémon (all that are on the field)
    u8 playerDamage;            // % of their max HP
    bool8 playerDeadly;         // TRUE: that can make them faint; otherwise 1 HP stays
    u8 playerHeal;              // % of their max HP they get back
    bool8 playerCure;           // their status is healed
    u8 playerStatus;            // BOSS_STATUS_*
    u8 playerStatusChance;      // % chance of it; 0 = always
    s8 playerStats[NUM_BATTLE_STATS]; // stat stages (e.g. -1)
    bool8 clearPlayerBoosts;    // their raised stats go back to normal
    // only totems
    u8 callPartner;             // calls this partner (1 = the first in the list, BOSS_NEXT_PARTNER)
                                // as soon as the place is free, whatever the rules for calls say
};

// a turning point (raids: a phase): happens once, as soon as one of its triggers is met.
// Those with .belowHp or .lastStand happen in the order of the list.
struct BossStage
{
    u8 belowHp;                 // its HP fall to this % or below
    bool8 lastStand;            // it would be beaten: it stays at 1 HP and the battle goes on
    u8 atTurn;                  // at the end of this turn
    u8 partnersDown;            // totems: when that many of its partners have been beaten
    bool8 holdAtHp;             // with .belowHp: no hit takes it below that mark before this
                                // happened (raids: always)
    struct BossAction action;
};

// the same action again and again, at the end of a turn
struct BossPulse
{
    u8 everyTurns;              // every how many turns; 0 = no pulse
    u8 firstTurn;               // the first turn; 0 = after .everyTurns turns
    u8 onlyBelowHp;             // only while its HP are at or below this %; 0 = always
    bool8 onlyWithPartner;      // totems: only while a partner is at its side
    struct BossAction action;
};

// B_ANIM_... for each moment; 0 = the normal one, BOSS_ANIM_NONE = none
struct BossAnims
{
    u8 awaken;                  // the start of the battle
    u8 stage;                   // a turning point
    u8 pulse;                   // the pulse
    u8 playerHit;               // it hits the player's Pokémon
    u8 shield;                  // its shield rises
    u8 shatter;                 // its shield shatters
    u8 victory;                 // it is beaten
    u8 charge;                  // raids: it starts to charge its attack
    u8 blast;                   // raids: the charged attack
    u8 call;                    // totems: it calls a partner
    u8 arrive;                  // totems: the partner gets its aura
    u8 rage;                    // totems: a partner was beaten
};

// the fields that raid bosses and totems share; always first in struct RaidBoss and struct TotemBattle
#define BOSS_COMMON_FIELDS \
    /* ---- the Pokémon */ \
    const u8 *name;             /* e.g. "Totem Gengar" (English) */ \
    const u8 *nameDE;           /* the same in German */ \
    u16 species; \
    u8 levelMode;               /* BOSS_LEVEL_* */ \
    u8 level;                   /* for BOSS_LEVEL_FIXED and _AT_LEAST */ \
    s8 levelOffset;             /* added to the level (e.g. 2 = two levels stronger) */ \
    u8 nature;                  /* NATURE_... */ \
    u16 heldItem; \
    u8 abilityNum;              /* 0, 1 or 2 (2 = hidden ability) */ \
    u16 ability;                /* a set ability; ABILITY_NONE = the one of .abilityNum */ \
    bool8 shiny; \
    u8 ivs[NUM_STATS];          /* HP, Atk, Def, Speed, SpAtk, SpDef */ \
    u8 evs[NUM_STATS];          /* the same order; up to 252 each, no total limit */ \
    u16 moves[MAX_MON_MOVES];   /* all MOVE_NONE: the moves it would know at its level */ \
    u16 hpPercent;              /* its HP in % of normal; 0 = normal (raids: by .stars) */ \
    /* ---- its aura and what protects it */ \
    s8 aura[NUM_BATTLE_STATS];  /* stat stages at the start */ \
    const u8 *auraText, *auraTextDE; \
    u16 auraColor;              /* RGB(red, green, blue), 0-31 each: animations, text box, menus */ \
    u8 damageCap;               /* no hit takes more than % of its max HP; 0 = no limit */ \
    u8 immune;                  /* BOSS_IMMUNE_* */ \
    /* ---- arena, music, texts, animations */ \
    u8 arena;                   /* RAID_ARENA_* / TOTEM_ARENA_* */ \
    u16 music;                  /* MUS_...; 0 = the normal theme */ \
    const u8 *intro, *introDE;  /* the first message of the battle; NULL = default */ \
    const u8 *victoryText, *victoryTextDE; /* when it is beaten; NULL = default */ \
    struct BossAnims anims; \
    /* ---- the course of the battle */ \
    bool8 hasOpening;           /* TRUE: .opening happens right after it appeared */ \
    struct BossAction opening; \
    struct BossPulse pulse; \
    u8 numStages;               /* how many of the turning points are used */ \
    struct BossStage stages[MAX_BOSS_STAGES]; \
    /* ---- rules */ \
    u8 playerGimmicks;          /* BOSS_GIMMICK_*; 0 = the default (see LIESMICH.txt) */ \
    bool8 simpleAi;             /* TRUE: it picks its moves like a normal wild Pokémon */ \
    u8 turnLimit;               /* the boss leaves at the end of this turn, not beaten; 0 = none */ \
    const u8 *turnLimitText, *turnLimitTextDE; \
    u8 catchMode;               /* BOSS_CATCH_* */ \
    /* ---- what the person says who offers the battle; NULL = default */ \
    const u8 *offerText, *offerTextDE;       /* ends with a yes/no question */ \
    const u8 *goText, *goTextDE; \
    const u8 *declineText, *declineTextDE; \
    const u8 *wonText, *wonTextDE; \
    const u8 *clearedText, *clearedTextDE;   /* when it cannot be fought again */

struct BossCommon { BOSS_COMMON_FIELDS };

// ---------------------------------------------------------------- called from the battle engine

bool32 Tourmaline_IsBossActive(void);        // a raid or a totem battle is running
bool32 Tourmaline_IsRaidActive(void);
bool32 Tourmaline_IsTotemActive(void);

// rules and looks
bool32 Tourmaline_BossAllowsBag(void);
bool32 Tourmaline_BossAllowsRun(void);
bool32 Tourmaline_BossIsSmart(void);
bool32 Tourmaline_BossAllowsTeraAndDynamax(void);
bool32 Tourmaline_BossBlocksGimmick(u32 battler, u32 gimmick);
bool32 Tourmaline_BossGrantsGimmick(u32 battler, u32 gimmick);
u32 Tourmaline_GetBossEnvironment(void);
u16 Tourmaline_GetBossMusic(void);
u16 Tourmaline_GetBossAuraColor(void);
void Tourmaline_BossTintArena(u32 firstPalette, u32 numPalettes, u32 terrain);
void Tourmaline_BossTintPalettes(u32 firstPalette, u32 numPalettes);
void Tourmaline_BossMarkHpBar(u32 battler, u32 tileId, u8 *tile);
const u8 *Tourmaline_GetBossIntroMessage(void);
const u8 *Tourmaline_GetBossBattleMessage(void);

// what happens
void Tourmaline_BossOnBattleStart(void);
bool32 Tourmaline_BossOpeningPending(void);
bool32 Tourmaline_BossStagePending(void);
void Tourmaline_BossBeforeEndTurn(void);
bool32 Tourmaline_BossEndTurn(void);
bool32 Tourmaline_BossSkipsMove(u32 battler);
bool32 Tourmaline_BossVictoryPending(u32 battler);
s32 Tourmaline_BossAdjustDamage(u32 battler, s32 damage, bool32 isMove);
bool32 Tourmaline_BossIsImmune(u32 battler, u32 immunity);
void Tourmaline_BossKeepHp(u32 battler, struct Pokemon *mon, u32 hp, u32 maxHp);
void Tourmaline_OnBossBattleEnd(void);

// catching it after the win
bool32 Tourmaline_BossVictoryCatch(void);
bool32 Tourmaline_BossVictoryCatchGuaranteed(void);
void Tourmaline_BossPrepareCatch(u32 battler);
bool32 Tourmaline_BossCatching(void);

// bossstep in data/tourmaline/boss_battle_scripts.inc
void BS_TourmalineBossStep(void);

#if TESTING
void Tourmaline_TestEndBoss(void);
u32 Tourmaline_TestGetStagesDone(void);
u32 Tourmaline_TestGetShield(void);
u32 Tourmaline_TestGetShieldHits(void);
#endif

#endif // GUARD_TOURMALINE_BOSS_H
