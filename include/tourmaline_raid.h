#ifndef GUARD_TOURMALINE_RAID_H
#define GUARD_TOURMALINE_RAID_H

#include "tourmaline_boss.h"
#include "constants/tourmaline_raids.h"

// Tourmaline: raid battles. One boss against one Pokémon of the player. The boss passes through
// phases, hides behind a barrier, charges devastating attacks and drops rewards on every win.
// How to make a raid: src/data/tourmaline/LIESMICH.txt

#define MAX_RAID_STARS  7
#define MAX_RAID_DROPS  8
#define RAID_NONE_AT_ALL 0xFF   // for .maxFaints and .cheers: none, whatever the stars say

// what kind of raid it is: decides which powers the boss and the player get
enum RaidType
{
    RAID_TYPE_NORMAL,       // no Tera, no Dynamax; the boss may Mega Evolve in a phase
    RAID_TYPE_MEGA,         // the boss Mega Evolves in a phase; the player may use Mega and Z
    RAID_TYPE_TERA,         // the boss is Terastallized; the player may Terastallize
    RAID_TYPE_DYNAMAX,      // the boss is Dynamaxed for the whole battle; the player may Dynamax
    RAID_TYPE_COUNT,
};

enum RaidArena
{
    RAID_ARENA_TYPE,        // the one that belongs to the raid type
    RAID_ARENA_DEN,         // the raid den with its pillar of light
    RAID_ARENA_MEGA,        // a temple of violet crystal
    RAID_ARENA_TERA,        // a cave of shining Tera crystals
    RAID_ARENA_DYNAMAX,     // a stadium under a red storm
    RAID_ARENA_PRIMAL,      // the primal rift: sea of magma and stormy sea
    RAID_ARENA_MAP,         // the normal background of the map
    RAID_ARENA_COUNT,
};

// The boss gathers energy for a turn and does not attack. Then .action happens, unless the player
// interrupts it with enough damage or protects the Pokémon in that turn.
struct RaidCharge
{
    u8 everyTurns;              // every how many turns it starts to charge; 0 = never
    u8 firstTurn;               // at the end of this turn for the first time; 0 = after .everyTurns
    u8 onlyBelowHp;             // only while its HP are at or below this %; 0 = always
    u8 breakPercent;            // damage in % of its max HP that interrupts it; 0 = 10
    const u8 *message, *messageDE; // when it starts to charge; NULL = default
    struct BossAction action;   // the attack itself, usually with .playerDamage and .playerDeadly
};

// something the boss may drop, on every win
struct RaidDrop
{
    u16 item;
    u8 count;                   // 0 = 1
    u8 chance;                  // % for each roll (rank S: three rolls, A: two, B and C: one)
};

struct RaidBoss
{
    BOSS_COMMON_FIELDS

    // ---- the raid
    u8 stars;                   // 1-7: how hard it is. Sets HP, level, IVs, damage cap, faints,
                                // cheers, turns for the rank, drops and the badges it needs,
                                // as far as nothing else is set here
    u8 raidType;                // RAID_TYPE_*
    u8 teraType;                // Tera raid: its Tera type at the start; TYPE_NONE = its own type
    bool8 gigantamax;           // Dynamax raid: TRUE = it Gigantamaxes (if it has such a form)
    struct RaidCharge charge;

    // ---- rules for the player
    bool8 allowBag;             // TRUE: items may be used (no Poké Balls)
    u8 maxFaints;               // the raid is lost after that many faints of the player; 0 = by stars
    u8 cheers;                  // how often the spectators help after a faint; 0 = by stars
    u8 minBadges;               // badges it needs; 0 = by stars

    // ---- after the battle
    struct SecretCodeReward rewards[MAX_SECRET_CODE_REWARDS]; // for the first win
    struct RaidDrop drops[MAX_RAID_DROPS];                    // on every win; none = by stars
    u8 parTurns;                // for rank S and A: beaten in at most that many turns; 0 = by stars
    bool8 oneTime;              // TRUE: cannot be fought again after the first win
};

enum RaidRank { RAID_RANK_C, RAID_RANK_B, RAID_RANK_A, RAID_RANK_S };

// overworld (specials, VAR_0x8004 = raid id); see data/tourmaline/raid_people.inc
void Tourmaline_StartRaidBattle(void);
bool8 Tourmaline_FinishRaid(void);
u16 Tourmaline_GetRaidState(void);
void Tourmaline_BufferRaidText(void);
void Tourmaline_PushRaidList(void);

u32 Tourmaline_GetDailyRaid(u32 day);

#if TESTING
void Tourmaline_TestStartRaid(u32 id);
void Tourmaline_TestStartRaidData(const struct RaidBoss *raid);
void Tourmaline_TestCreateRaid(u32 id);
const struct RaidBoss *Tourmaline_TestGetRaid(u32 id);
void Tourmaline_TestFinishRaid(u32 id, bool32 won, u32 turns, u32 faints);
u32 Tourmaline_TestGetRaidRank(void);
bool32 Tourmaline_TestIsRaidStunned(void);
#endif

#endif // GUARD_TOURMALINE_RAID_H
