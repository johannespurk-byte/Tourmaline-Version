#ifndef GUARD_TOURMALINE_RAID_H
#define GUARD_TOURMALINE_RAID_H

#include "tourmaline_secret_codes.h"
#include "constants/tourmaline_raids.h"

// Tourmaline: raid boss battles. A raid is a wild battle against one strong boss.
// The boss cannot be caught and the player cannot run. When its HP runs out (or drops
// below a set mark), it does not faint but enters its next phase: it heals, can
// Mega Evolve, raises its stats, learns new moves, changes the weather, hits the
// player's Pokémon with a status and more. Only in its last phase can it be beaten.
// The raids themselves are listed in src/data/tourmaline_raids.h.

#define MAX_RAID_PHASES 8
#define RAID_SHIELD_OFF 0xFF   // for .shield: takes the barrier away again

// what the player's Pokémon gets when a phase starts
enum RaidPlayerStatus
{
    RAID_STATUS_NONE,
    RAID_STATUS_POISON,
    RAID_STATUS_TOXIC,      // badly poisoned
    RAID_STATUS_BURN,
    RAID_STATUS_PARALYSIS,
    RAID_STATUS_SLEEP,
    RAID_STATUS_FREEZE,
    RAID_STATUS_FROSTBITE,
};

// what kind of raid it is: decides which gimmicks the boss and the player get
enum RaidType
{
    RAID_TYPE_NORMAL,       // no Tera, no Dynamax; the boss may Mega Evolve in a phase
    RAID_TYPE_MEGA,         // the boss Mega Evolves in a phase; the player may use Mega and Z
    RAID_TYPE_TERA,         // the boss is Terastallized; the player may Terastallize
    RAID_TYPE_DYNAMAX,      // the boss is Dynamaxed for the whole battle; the player may Dynamax
    RAID_TYPE_COUNT,
};

// for .blockPlayerGimmicks: what the player may NOT use, even if the raid type would allow it
#define RAID_GIMMICK_MEGA         (1 << 0)
#define RAID_GIMMICK_Z            (1 << 1)
#define RAID_GIMMICK_ULTRA_BURST  (1 << 2)
#define RAID_GIMMICK_DYNAMAX      (1 << 3)
#define RAID_GIMMICK_TERA         (1 << 4)
#define RAID_GIMMICK_ALL          0x1F

// what happens when the boss is beaten in its last phase
enum RaidCatch
{
    RAID_CATCH_NONE,        // it faints, as before
    RAID_CATCH_GUARANTEED,  // the player may throw one ball, which always catches it
    RAID_CATCH_RANDOM,      // the player may throw one ball, with the normal catch rate
};

enum RaidWeather
{
    RAID_WEATHER_KEEP,      // leave the weather as it is
    RAID_WEATHER_RAIN,
    RAID_WEATHER_SUN,
    RAID_WEATHER_SANDSTORM,
    RAID_WEATHER_HAIL,
    RAID_WEATHER_SNOW,
    RAID_WEATHER_FOG,
    RAID_WEATHER_THUNDERSTORM, // Tourmaline weathers
    RAID_WEATHER_AURORA,
    RAID_WEATHER_ECLIPSE,
};

enum RaidTerrain
{
    RAID_TERRAIN_KEEP,      // leave the terrain as it is
    RAID_TERRAIN_GRASSY,
    RAID_TERRAIN_MISTY,
    RAID_TERRAIN_ELECTRIC,
    RAID_TERRAIN_PSYCHIC,
    RAID_TERRAIN_TOXIC,     // Tourmaline terrains
    RAID_TERRAIN_MAGMA,
};

enum RaidRoom
{
    RAID_ROOM_KEEP,         // leave the rooms as they are
    RAID_ROOM_TRICK,        // Trick Room, lasts until the raid ends
    RAID_ROOM_WONDER,       // Wonder Room
    RAID_ROOM_MAGIC,        // Magic Room
};

struct RaidPhase
{
    u8 hpThreshold;             // % of HP at which the phase starts; 0 = when the boss would faint
    u8 healPercent;             // % of its max HP it gets back (100 = full)
    bool8 megaEvolve;           // TRUE: Mega Evolves (the boss must hold its Mega Stone)
    bool8 cureStatus;           // TRUE: sleep, poison, burn etc. are gone
    bool8 clearDrops;           // TRUE: its lowered stats go back to normal
    s8 boosts[NUM_BATTLE_STATS];// stat stages to add, by STAT_ATK, STAT_DEF, STAT_SPEED, ...
    u16 moves[MAX_MON_MOVES];   // new moves; MOVE_NONE keeps the move in that slot
    u16 ability;                // new ability; ABILITY_NONE keeps the old one
    u8 shield;                  // % less damage the boss takes from now on (at most 90);
                                // 0 = no change, RAID_SHIELD_OFF = the barrier is gone
    u8 weather;                 // RAID_WEATHER_*: lasts until something else changes it
    u8 terrain;                 // RAID_TERRAIN_*: lasts until something else changes it
    u8 room;                    // RAID_ROOM_*: Trick, Wonder or Magic Room for the rest of the raid
    u8 playerStatus;            // RAID_STATUS_*: given to the player's Pokémon
    s8 playerStats[NUM_BATTLE_STATS]; // stat stages to add to the player's Pokémon (e.g. -1)
    bool8 clearPlayerBoosts;    // TRUE: the raised stats of the player's Pokémon go back to normal
    const u8 *message;          // shown when the phase starts (English); NULL = default text
    const u8 *messageDE;        // the same in German
    u16 species;                // the boss turns into this species; SPECIES_NONE = no change
    u8 teraType;                // Tera raid: its new Tera type (TYPE_FIRE, ...); TYPE_NONE = no change
    u16 heldItem;               // the boss now holds this item; ITEM_NONE = no change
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
    u16 hpPercent;              // its HP in % of normal (300 = three times); 0 = normal
    u16 music;                  // MUS_...; 0 = the raid theme
    bool8 allowBag;             // TRUE: the player may use items (no Poké Balls)
    bool8 hasOpening;           // TRUE: .opening happens right at the start of the battle
    struct RaidPhase opening;   // like a phase, but at the start (hpThreshold/healPercent unused)
    u8 numPhases;               // how many of the phases below are used
    struct RaidPhase phases[MAX_RAID_PHASES];
    struct SecretCodeReward rewards[MAX_SECRET_CODE_REWARDS]; // for the first win
    bool8 repeatable;           // TRUE: can be fought again after the first win (no rewards then)
    u8 catchMode;               // RAID_CATCH_*: may it be caught when it is beaten in its last phase?
    u8 raidType;                // RAID_TYPE_*
    u8 teraType;                // Tera raid: its Tera type at the start; TYPE_NONE = its own type
    bool8 gigantamax;           // Dynamax raid: TRUE = it Gigantamaxes (if it has such a form)
    u8 blockPlayerGimmicks;     // RAID_GIMMICK_* the player may not use in this raid
};

// overworld (specials, VAR_0x8004 = raid id)
void Tourmaline_StartRaidBattle(void);
void Tourmaline_RaidPrepare(u32 id);
bool8 Tourmaline_FinishRaid(void);
bool8 Tourmaline_IsRaidCleared(void);
void Tourmaline_BufferRaidText(void);
void Tourmaline_OnRaidBattleEnd(void);
// battle: catching the boss after its last phase
bool32 Tourmaline_RaidVictoryCatch(void);
bool32 Tourmaline_RaidVictoryCatchGuaranteed(void);
void Tourmaline_RaidPrepareCatch(u32 battler);
bool32 Tourmaline_RaidCatching(void);

// battle
bool32 Tourmaline_IsRaidActive(void);
bool32 Tourmaline_RaidAllowsBag(void);
u16 Tourmaline_GetRaidMusic(void);
s32 Tourmaline_RaidAdjustDamage(u32 battler, s32 damage);
bool32 Tourmaline_RaidPhasePending(void);
bool32 Tourmaline_RaidOpeningPending(void);
void Tourmaline_RaidKeepHp(u32 battler, struct Pokemon *mon, u32 hp, u32 maxHp);
const u8 *Tourmaline_GetRaidBattleMessage(void);

const u8 *Tourmaline_GetRaidIntroMessage(void);

// steps of BattleScript_TourmalineRaidPhase (BS_TourmalineRaid* natives); FALSE = skip the step
void Tourmaline_RaidBegin(void);
bool32 Tourmaline_RaidHeal(void);
bool32 Tourmaline_RaidTryMega(void);
void Tourmaline_RaidMegaDone(void);
bool32 Tourmaline_RaidBoosts(void);
bool32 Tourmaline_RaidMoves(void);
bool32 Tourmaline_RaidAbility(void);
bool32 Tourmaline_RaidShield(void);
bool32 Tourmaline_RaidWeather(void);
bool32 Tourmaline_RaidTerrain(void);
bool32 Tourmaline_RaidRoom(void);
bool32 Tourmaline_RaidPlayerStatus(void);
bool32 Tourmaline_RaidPlayerStats(void);
void Tourmaline_RaidEnd(void);

void BS_TourmalineRaidBegin(void);
void BS_TourmalineRaidHeal(void);
void BS_TourmalineRaidTryMega(void);
void BS_TourmalineRaidMegaDone(void);
void BS_TourmalineRaidBoosts(void);
void BS_TourmalineRaidMoves(void);
void BS_TourmalineRaidAbility(void);
void BS_TourmalineRaidShield(void);
void BS_TourmalineRaidWeather(void);
void BS_TourmalineRaidTerrain(void);
void BS_TourmalineRaidPlayerStatus(void);
void BS_TourmalineRaidPlayerStats(void);
void BS_TourmalineRaidEnd(void);

// raid types
bool32 Tourmaline_RaidBlocksGimmick(u32 battler, u32 gimmick);
bool32 Tourmaline_RaidGrantsGimmick(u32 battler, u32 gimmick);
void Tourmaline_RaidTintPalettes(u32 firstPalette, u32 numPalettes);
bool32 Tourmaline_RaidSpecies(void);
bool32 Tourmaline_RaidDynamax(void);
bool32 Tourmaline_RaidTera(void);
bool32 Tourmaline_RaidHeldItem(void);
void BS_TourmalineRaidSpecies(void);
void BS_TourmalineRaidDynamax(void);
void BS_TourmalineRaidTera(void);
void BS_TourmalineRaidHeldItem(void);

void Tourmaline_RaidMarkHpBar(u32 battler, u32 tileId, u8 *tile);

#if TESTING
void Tourmaline_TestStartRaid(u32 id);
void Tourmaline_TestEndRaid(void);
u32 Tourmaline_TestGetRaidSpecies(u32 id);
u32 Tourmaline_TestGetRaidItem(u32 id);
u32 Tourmaline_TestGetRaidPhases(u32 id);
u32 Tourmaline_TestGetRaidPhase(void);
#endif

#endif // GUARD_TOURMALINE_RAID_H
