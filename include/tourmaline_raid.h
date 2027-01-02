#ifndef GUARD_TOURMALINE_RAID_H
#define GUARD_TOURMALINE_RAID_H

#include "tourmaline_boss.h"
#include "constants/tourmaline_raids.h"

// Tourmaline: raid battles. One boss against one Pokémon of the player and, if the player wants
// it, one of a helper. The player finds the boss on a map. It passes through phases, hides behind a barrier, charges devastating attacks, drops
// loot on every win and comes back after some days.
// How to make a raid: src/data/tourmaline/LIESMICH.txt

#define MAX_RAID_DROPS   8
#define RAID_NEVER_AGAIN 0xFF   // for .respawnDays: can be won only once

// what kind of raid it is: decides the power of the boss and the first line of the battle
enum RaidType
{
    RAID_TYPE_NORMAL,
    RAID_TYPE_MEGA,         // it Mega Evolves in a phase (.megaEvolve)
    RAID_TYPE_TERA,         // it is Terastallized
    RAID_TYPE_DYNAMAX,      // it is Dynamaxed for the whole battle
    RAID_TYPE_COUNT,
};

enum RaidArena
{
    RAID_ARENA_DEN,         // the raid den with its pillar of light
    RAID_ARENA_MEGA,        // a temple of violet crystal
    RAID_ARENA_TERA,        // a cave of shining Tera crystals
    RAID_ARENA_DYNAMAX,     // a stadium under a red storm
    RAID_ARENA_PRIMAL,      // the primal rift: sea of magma and stormy sea
    RAID_ARENA_MAP,         // the normal background of the map
    RAID_ARENA_COUNT,
};

// The boss gathers energy and does not attack. Then .action happens, unless the player interrupts
// it with enough damage or protects the Pokémon in that turn.
struct RaidCharge
{
    u8 everyTurns;              // every how many turns it starts to charge; 0 = never
    u8 firstTurn;               // at the end of this turn for the first time; 0 = after .everyTurns
    u8 onlyBelowHp;             // only while its HP are at or below this %; 0 = always
    u8 gatherTurns;             // how many turns it gathers energy; 0 = 1
    u8 breakPercent;            // damage in % of its max HP that interrupts it; 0 = nothing does
    bool8 keepsAttacking;       // TRUE: it uses its moves while it gathers energy
    bool8 ignoresProtect;       // TRUE: Protect and the like do not help
    const u8 *message, *messageDE; // when it starts to charge
    struct BossAction action;   // the attack itself, usually with .playerDamage and .playerDeadly
};

// The boss loses its moves and takes more damage.
struct RaidStun
{
    u8 moves;                   // how many moves it loses; 0 = it is never stunned
    bool8 onShatter;            // TRUE: when its shield shatters
    bool8 onInterrupt;          // TRUE: when its charged attack is interrupted
    u8 extraDamage;             // it takes % more damage meanwhile
    s8 stats[NUM_BATTLE_STATS]; // stat stages it loses (e.g. -1)
};

// how hard it is; the player picks it on the screen before the raid. A tier can be picked once the
// one before it has been beaten.
enum RaidTier
{
    RAID_TIER_NORMAL,       // as written in the file of the boss
    RAID_TIER_HARD,         // 3 levels more, 30 % more HP, 1 roll more
    RAID_TIER_EXTREME,      // 6 levels more, 60 % more HP, 2 rolls more
    RAID_TIER_COUNT,
};
#define RAID_TIER_LEVELS 3
#define RAID_TIER_HP     30
#define RAID_ALLY_HP     45  // % more HP of the boss if a helper fights along

// who fights at the player's side (raid_helpers.c)
enum RaidHelper
{
    RAID_HELPER_NONE,       // alone: 1 roll more
    RAID_HELPER_PROF,
    RAID_HELPER_CORVIN,
    RAID_HELPER_SERICA,
    RAID_HELPER_LINNEA,
    RAID_HELPER_COUNT,
};

// something the boss may drop, on every win
struct RaidDrop
{
    u16 item;
    u8 count;
    u8 chance;                  // % for each roll
    u8 minTier;                 // only from this tier on (RAID_TIER_*); 0 = always
};

struct RaidBoss
{
    BOSS_COMMON_FIELDS

    // ==== only raids: power, charged attack, stun
    u8 raidType;                // RAID_TYPE_*
    u8 teraType;                // Tera raid: its Tera type at the start; TYPE_NONE = its own type
    bool8 gigantamax;           // Dynamax raid: TRUE = it Gigantamaxes (if it has such a form)
    struct RaidCharge charge;
    struct RaidStun stun;

    // ==== only raids: rules
    u8 stars;                   // 1-5, for the screen before the raid
    bool8 noHelpers;            // TRUE: nobody can fight along
    bool8 noTiers;              // TRUE: it has only the normal tier
    bool8 allowBag;             // TRUE: items may be used (no Poké Balls)
    u8 maxFaints;               // the raid is lost after that many faints of the player; 0 = no limit
    u8 respawnDays;             // after a win it is back after that many days; 0 = it stays,
                                // RAID_NEVER_AGAIN = it is gone for good

    // ==== only raids: loot
    struct SecretCodeReward rewards[MAX_SECRET_CODE_REWARDS]; // once, for the first win
    struct RaidDrop drops[MAX_RAID_DROPS];                    // on every win
    u16 money;                  // for each roll
    u8 rolls;                   // how often the list of the drops is rolled
    u8 bonusTurns;              // beaten in at most that many turns: .bonusTurnRolls more; 0 = none
    u8 bonusTurnRolls;
    u8 bonusNoFaintRolls;       // none of the player's Pokémon has fainted: that many rolls more
};

// raid_loot.c
bool32 Tourmaline_IsRaidWon(u32 id);
u32 Tourmaline_GetRaidDaysLeft(u32 id);
void Tourmaline_RaidsNewDay(u32 days);                // clock.c
void Tourmaline_StartRaidBattle(void);                // VAR_0x8004 = raid id
bool8 Tourmaline_FinishRaid(void);
bool8 Tourmaline_BufferWonText(void);

// raid_lobby.c
void Tourmaline_OpenRaidLobby(void);                  // special with waitstate: VAR_RESULT = TRUE: start

// raid_rewards.c
void Tourmaline_ShowRaidRewards(void);

#if TESTING
void Tourmaline_TestStartRaid(u32 id);
void Tourmaline_TestStartRaidData(const struct RaidBoss *raid);
void Tourmaline_TestCreateRaid(u32 id);
const struct RaidBoss *Tourmaline_TestGetRaid(u32 id);
void Tourmaline_TestFinishRaid(u32 id, bool32 won, u32 turns, u32 faints);
void Tourmaline_TestSetRaidChoice(u32 tier, u32 helper);
void Tourmaline_TestUseRaidChoice(void);
const struct RaidBoss *Tourmaline_TestMakeNest(u32 seed, u32 badges);
void Tourmaline_TestCreateHelper(u32 helper);
u32 Tourmaline_TestGetRaidRolls(void);
u32 Tourmaline_TestCountLoot(bool32 firstWin);
bool32 Tourmaline_TestIsRaidStunned(void);
#endif

#endif // GUARD_TOURMALINE_RAID_H
