#ifndef GUARD_TOURMALINE_BOSS_H
#define GUARD_TOURMALINE_BOSS_H

#include "tourmaline_secret_codes.h"
#include "constants/pokemon.h"
#include "constants/tourmaline_boss.h"

// Tourmaline: what raid bosses and totems have in common.
// How to make or change one: src/data/tourmaline/LIESMICH.txt
//
//   src/data/tourmaline/           ALL settings: one file for each raid and each totem
//
//   src/tourmaline/boss_place.c    the places on the maps: who stands where and when, touching them
//   src/tourmaline/boss_core.c     rules, damage, turning points, what happens at the end of a turn
//   src/tourmaline/boss_action.c   carries out an action (struct BossAction), step by step
//   src/tourmaline/boss_texts.h    the normal texts of the battles
//   src/tourmaline/raid_battle.c   only raids: Dynamax, Tera, charged attack, stun
//   src/tourmaline/raid_loot.c     only raids: start, loot, days until it is back
//   src/tourmaline/totem_battle.c  only totems: partners, adaptation, crack in the aura
//   src/tourmaline/totem_trial.c   only totems: start, saving the win
//   data/tourmaline/               scripts of the battles and of the places
//
// The rule for all settings: what is not written in the file of a boss does not exist (0 = none).
// Only texts, music, colours and animations have a normal one that is used instead.

#define MAX_BOSS_STAGES    8
#define MAX_BOSS_PLACES    4

#define BOSS_ANIM_NONE     0xFF // for every animation: play none
#define BOSS_SHIELD_OFF    0xFF // for .shield: takes the shield away
#define BOSS_NEXT_PARTNER  0xFF // for .callPartner: the next one in the list
#define BOSS_UNLIMITED     0xFF // for .maxCalls: as often as it likes

// ---------------------------------------------------------------- the places on the maps

struct BossPlace
{
    u16 map;                    // MAP_...
    s16 x, y;                   // as in Porymap; all 0 = this place is not used
};

// what stands there
enum BossLook
{
    BOSS_LOOK_POKEMON,          // the boss itself
    BOSS_LOOK_DEN,              // a well of raid energy with a pillar of light
    BOSS_LOOK_MEGA,             // a violet crystal
    BOSS_LOOK_TERA,             // shining Tera crystals
    BOSS_LOOK_DYNAMAX,          // a red storm
    BOSS_LOOK_COUNT,
};

enum BossTime
{
    BOSS_TIME_ANY,
    BOSS_TIME_DAY,              // morning and day
    BOSS_TIME_NIGHT,            // evening and night
};

// ---------------------------------------------------------------- the Pokémon

enum BossGender
{
    BOSS_GENDER_RANDOM,
    BOSS_GENDER_MALE,
    BOSS_GENDER_FEMALE,
};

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

// ---------------------------------------------------------------- texts

// every text of the battle; .ownTexts can replace each of them for one boss
enum BossText
{
    BT_INTRO, BT_AURA, BT_OPENING, BT_STAGE, BT_PULSE, BT_PROTECT, BT_SPECIES, BT_ITEM, BT_MEGA, BT_MEGA_DONE,
    BT_ABILITY, BT_STATS, BT_STATS_DOWN, BT_RECOVER, BT_MOVES, BT_SHIELD, BT_SHATTER, BT_PLAYER_DAMAGE,
    BT_PLAYER_DOWN, BT_PLAYER_UP, BT_PLAYER_CLEAR, BT_PLAYER_HEAL, BT_PLAYER_CURE, BT_VICTORY, BT_TIME_UP,
    // raids
    BT_DYNAMAX, BT_TERA_START, BT_TERA_CHANGE, BT_CHARGE, BT_CHARGE_HINT, BT_GATHERING, BT_BLAST, BT_GUARDED,
    BT_INTERRUPT, BT_STUN, BT_STUNNED, BT_FAINTS_UP,
    // totems
    BT_RAGE, BT_CALL, BT_ARRIVE, BT_PARTNER_AURA, BT_PARTNER_HEAL, BT_ADAPT, BT_CRACK,
    BT_COUNT,
};

struct BossOwnText
{
    u8 id;                      // BT_*
    const u8 *text, *textDE;
};

// ---------------------------------------------------------------- the course of the battle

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
    u8 weather;                 // BOSS_WEATHER_*
    u8 weatherTurns;            // how many turns it lasts; 0 = until something else changes it
    u8 terrain;                 // BOSS_TERRAIN_*
    u8 terrainTurns;            // the same
    u8 room;                    // BOSS_ROOM_*
    u8 roomTurns;               // the same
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
                                // has happened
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
    /* ==== 1. where it is found */ \
    const u8 *name;             /* e.g. "Totem Gengar" (English) */ \
    const u8 *nameDE;           /* the same in German */ \
    struct BossPlace places[MAX_BOSS_PLACES]; \
    bool8 onePlacePerDay;       /* TRUE: only at one of its places, another one every day */ \
    u8 look;                    /* BOSS_LOOK_* */ \
    u8 movement;                /* MOVEMENT_TYPE_...; 0 = it moves on the spot */ \
    u8 time;                    /* BOSS_TIME_*: when it is there */ \
    u8 dayChance;               /* % chance that it is there on a day; 0 = every day */ \
    u8 minBadges;               /* badges the player needs */ \
    u16 neededFlag;             /* FLAG_... that must be set; 0 = none */ \
    bool8 showLocked;           /* TRUE: it is already there without the badges, but refuses */ \
    const u8 *offerText, *offerTextDE;       /* when it is touched; ends with a yes/no question */ \
    const u8 *lockedText, *lockedTextDE;     /* .showLocked: not enough badges yet */ \
    const u8 *goText, *goTextDE;             /* after "yes"; NULL = none */ \
    const u8 *declineText, *declineTextDE;   /* after "no"; NULL = none */ \
    const u8 *wonText, *wonTextDE;           /* after the win */ \
    const u8 *lostText, *lostTextDE;         /* after a battle that ended without a win */ \
    /* ==== 2. the Pokémon */ \
    u16 species; \
    u8 levelMode;               /* BOSS_LEVEL_* */ \
    u8 level;                   /* for BOSS_LEVEL_FIXED and _AT_LEAST */ \
    s8 levelOffset;             /* added to the level (e.g. 2 = two levels stronger) */ \
    u8 nature;                  /* NATURE_... */ \
    u8 gender;                  /* BOSS_GENDER_* */ \
    bool8 shiny; \
    u16 heldItem; \
    u8 abilityNum;              /* 0, 1 or 2 (2 = hidden ability) */ \
    u16 ability;                /* a set ability; ABILITY_NONE = the one of .abilityNum */ \
    u16 moves[MAX_MON_MOVES];   /* all MOVE_NONE: the moves it would know at its level */ \
    u8 ivs[NUM_STATS];          /* HP, Atk, Def, Speed, SpAtk, SpDef; 0-31 */ \
    u8 evs[NUM_STATS];          /* the same order; up to 252 each, no total limit */ \
    /* ==== 3. its strength and what protects it */ \
    u16 hpPercent;              /* its HP in % of normal; 0 = normal */ \
    s8 aura[NUM_BATTLE_STATS];  /* stat stages at the start */ \
    u8 damageCap;               /* no hit takes more than % of its max HP; 0 = no limit */ \
    u8 immune;                  /* BOSS_IMMUNE_* */ \
    u8 superEffectiveHits;      /* a very effective hit counts that many times for the shield; 0 = 1 */ \
    /* ==== 4. looks, music and texts of the battle */ \
    u8 arena;                   /* RAID_ARENA_* / TOTEM_ARENA_* */ \
    u16 music;                  /* MUS_...; 0 = the normal theme */ \
    u16 auraColor;              /* RGB(red, green, blue), 0-31 each: animations, text box, menus */ \
    const u8 *title, *titleDE;  /* the line before the intro ("A Mega Raid begins!") */ \
    const u8 *intro, *introDE;  /* the first message of the battle */ \
    const u8 *auraText, *auraTextDE;       /* when its aura appears */ \
    const u8 *victoryText, *victoryTextDE; /* when it is beaten */ \
    const struct BossOwnText *ownTexts;    /* any other text of the battle, see OWN_TEXTS */ \
    struct BossAnims anims; \
    /* ==== 5. the course of the battle */ \
    struct BossAction opening;  /* right after it has appeared */ \
    struct BossPulse pulse;     /* again and again */ \
    struct BossStage stages[MAX_BOSS_STAGES]; /* the turning points */ \
    /* ==== 6. rules */ \
    u8 playerGimmicks;          /* BOSS_GIMMICK_*: what the player may use; 0 = nothing */ \
    bool8 allowRun;             /* TRUE: the player may run */ \
    bool8 simpleAi;             /* TRUE: it picks its moves like a normal wild Pokémon */ \
    u8 turnLimit;               /* the boss leaves at the end of this turn, not beaten; 0 = none */ \
    const u8 *turnLimitText, *turnLimitTextDE; \
    u8 catchMode;               /* BOSS_CATCH_* */

struct BossCommon { BOSS_COMMON_FIELDS };

// ---------------------------------------------------------------- called from the battle engine

bool32 Tourmaline_IsBossActive(void);        // a raid or a totem battle is running
bool32 Tourmaline_IsRaidActive(void);
void Tourmaline_CreateRaidHud(u32 battler, u32 healthboxSpriteId); // raid_hud.c: in place of its HP box
void Tourmaline_MoveRaidHpBar(u32 battler, s32 hp, s32 maxHp);
bool32 Tourmaline_IsRaidAlly(u32 battler);   // the Pokémon of a raid helper, next to the player's
bool32 Tourmaline_IsTotemActive(void);
bool32 Tourmaline_CanTryAgain(void); // a totem of the story: no white-out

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

// ---------------------------------------------------------------- the places (boss_place.c)

struct ObjectEventTemplate;

void Tourmaline_AddPlaces(void);                      // overworld.c, when the objects of a map are loaded
u32 Tourmaline_CountPlacesHere(void);                 // event_object_movement.c
bool32 Tourmaline_IsPlaceHidden(const struct ObjectEventTemplate *template);
const struct ObjectEventTemplate *Tourmaline_GetPlaceTemplate(u32 localId, u32 mapNum, u32 mapGroup);

// specials for data/tourmaline/boss_places.inc
void Tourmaline_TouchPlace(void);
void Tourmaline_ChooseRaid(void);
void Tourmaline_ChooseTotem(void);
u16 Tourmaline_GetPlaceState(void);
bool8 Tourmaline_BufferPlaceText(void);
void Tourmaline_StartPlaceBattle(void);
bool8 Tourmaline_FinishPlaceBattle(void);
void Tourmaline_RefreshPlace(void);
void Tourmaline_FillNest(void);
bool8 Tourmaline_IsHereNest(void);

// for the autopilot and the tests
bool32 Tourmaline_GetPlaceNumber(u32 number, struct BossPlace *place);
#if TESTING
bool32 Tourmaline_TestIsThere(u32 boss, u32 placeId);
#endif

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
