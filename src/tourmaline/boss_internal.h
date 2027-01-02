#ifndef GUARD_TOURMALINE_BOSS_INTERNAL_H
#define GUARD_TOURMALINE_BOSS_INTERNAL_H

// Tourmaline: shared by the files in src/tourmaline/. The battle engine only sees
// include/tourmaline_boss.h.

#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "tourmaline_boss.h"
#include "tourmaline_lang.h"
#include "tourmaline_raid.h"
#include "tourmaline_totem.h"

enum BossKind { KIND_RAID, KIND_TOTEM, KIND_COUNT };

enum RaidChargeState { CHARGE_NONE, CHARGE_GATHERING, CHARGE_BROKEN, CHARGE_BLASTING };

struct BossState
{
    const struct BossCommon *data;      // the same as raid or totem below
    const struct RaidBoss *raid;        // NULL in a totem battle
    const struct TotemBattle *totem;    // NULL in a raid
    u16 id;
    bool8 active;
    bool8 finished;                     // the last battle is over ...
    bool8 won;                          // ... and the player won it
    bool8 opening;                      // the opening has not been shown yet
    bool8 victoryShown;
    u16 beatenSpecies;                  // its form at the end (Mega, Gigantamax ...)
    bool8 catching;                     // it is beaten and the player may throw a ball
    u8 stagesDone;                      // one bit for each turning point
    u8 stagesPending;
    u16 music;                          // MUS_... an action has changed to; 0 = none
    u16 hpPercent;                      // its HP in % of normal
    u16 pulseTurn;                      // the turn of the last pulse

    // the action that is happening right now
    const struct BossAction *action;
    const u8 *actionText;               // its default message
    u8 actionAnim;                      // its default animation
    bool8 inOpening;
    u8 target;                          // the next battler for the player steps
    u8 savedBattler;
    u8 savedAttacker;
    u8 savedTarget;

    // its shield
    u8 shield;                          // % less damage
    u8 shieldHits;                      // hits it still takes; 0 = it holds
    u8 shieldMaxHits;
    bool8 shieldBroken;                 // it has taken its last hit: shatters after the move

    // the hit that was already reduced (each hit comes twice, see Tourmaline_BossAdjustDamage)
    bool8 counted;
    s32 countedDamage;
    s32 countedHp;

    // ---- raids
    u8 tier;                            // RAID_TIER_*
    u8 helper;                          // RAID_HELPER_*
    bool8 alone;                        // the player has picked nobody: one more roll
    bool8 ally;                         // the helper fights along: a double battle
    bool8 saidHello;                    // the helper has spoken
    bool8 saidFinale;
    u8 chargeState;
    u16 chargeTurn;                     // the turn in which it has started to charge
    s32 chargeDamage;                   // the damage since then
    u8 guarded;                         // battlers that have protected themselves this turn (bits)
    u8 stunMoves;                       // moves it still loses; it takes more damage meanwhile
    bool8 stunSkipped;                  // it has lost a move because of that
    u16 stunTurn;                       // the first turn that counts for it
    bool8 charged;                      // it has charged an attack at least once
    bool8 interrupted;
    bool8 inEndTurn;
    bool8 leaveByFaints;

    // ---- totems
    u16 lastCallTurn;
    u8 calls;                           // how often the totem has called
    u8 nextPartner;                     // in order / cycle: the next partner in the list
    u8 orderedPartner;                  // an action calls this one (number in the list + 1)
    u8 partner;                         // the partner being called right now
    u8 slot;                            // its place in the enemy party
    bool8 called;                       // it has called at least once
    bool8 arriving;                     // the partner is being sent out: its ball stays invisible
    bool8 partnerOut;                   // a partner is on the field
    bool8 aside;                        // the totem stands further to the right, next to its partner
    u8 partnersDown;                    // partners that were beaten
    bool8 ragePending;
    u16 partnerHealTurn;
    u8 lastHitType;                     // type of the last move that hit it (+ 1)
    u16 lastHitTurn;
    bool8 adapting;                     // it knows the type of the move of this turn
    bool8 adaptShown;
    bool8 adaptPending;
    bool8 cracked;                      // its weakness was already hit since the last turning point
    bool8 crackPending;
    bool8 skipPulse;
};

extern struct BossState gTmBoss;

// what the player got for the last raid (raid_loot.c), for the screen in raid_rewards.c
struct RaidLoot
{
    struct SecretCodeReward rewards[2 * MAX_SECRET_CODE_REWARDS]; // first those for the first win
    u8 count;
    u8 firstCount;
    u32 toPC;                           // one bit for each: a Pokémon that had no room in the party
    u16 species;
    bool8 shiny;
    bool8 fast;
    bool8 noFaint;
    bool8 noRoom;                       // something is still waiting: the bag is full
    bool8 alone;                        // without a helper
    u8 tier;
    u8 turns;
    u8 faints;
    const u8 *name;
};
extern struct RaidLoot gTmRaidLoot;

// what the player has picked on the screen before the raid
struct RaidChoice
{
    u8 tier;
    u8 helper;
    bool8 used;
};
extern struct RaidChoice gTmRaidChoice;
extern const u8 *gTmBossMessage;

// ---- texts
const u8 *BossText(u32 text);
const u8 *PickText(const u8 *en, const u8 *de, const u8 *fallback);

// two texts, English and German; T2 picks one
#define TEXT2(_name, _en, _de) \
    static const u8 _name##_EN[] = _(_en); \
    static const u8 _name##_DE[] = _(_de)
#define T2(_name) TM_TEXT(_name##_EN, _name##_DE)

// ---- boss_core.c
struct BossMonData
{
    u16 species, heldItem;
    u8 nature, abilityNum, gender;
    bool8 shiny;
    const u8 *ivs, *evs;
    const u16 *moves;
    u16 hpPercent;
};
u32 BossBattler(void);
struct Pokemon *BossMon(void);
bool32 HasAction(const struct BossAction *action);
bool32 IsRaid(void);
bool32 IsTotem(void);
void SetBossState(const struct RaidBoss *raid, const struct TotemBattle *totem, u32 id);
void CreateBossMon(void);
s32 GetBossLevel(void);
void ContinueScriptLater(void);
void CreateMonFromData(struct Pokemon *mon, const struct BossMonData *data, s32 level);
void SaveBattlers(void);
void StartAction(const struct BossAction *action, u32 text, u32 ownAnim, u32 anim);
bool32 IsBossBelowHp(u32 percent);
void RedrawBossHpBar(void);

// ---- boss_action.c
u32 GetStatus1(u32 status);
bool32 AddStages(u32 battler, const s8 *stages);
void SetStatAnim(s32 sum);
bool32 PickAnim(u32 own, u32 normal);
void SetStatus(u32 battler, u32 status1);
bool32 SetBossWeather(u32 battler, u32 weather, u32 turns);
bool32 SetBossTerrain(u32 battler, u32 terrain, u32 turns);
bool32 SetBossRoom(u32 room, u32 turns);

// ---- raid_battle.c
bool32 RaidEndTurn(void);
bool32 RaidStartsCharge(void);
bool32 RaidEventPending(void);
void RaidStageStarts(void);
bool32 RunRaidStep(u32 step);

// ---- raid_helpers.c
const u8 *RaidHelperName(u32 helper);
const u8 *RaidHelperInfo(u32 helper);
bool32 IsRaidHelperKnown(u32 helper);
u32 RaidHelperSpecies(u32 helper, u32 slot);
u32 RaidHelperPartner(u32 helper);
void CreateRaidHelperParty(u32 helper);
bool32 RaidHasAlly(void);              // the helper fights along
bool32 RaidHelperSpeaks(void);

// ---- raid_screen.c: the look of the screens before and after a raid
#define RAID_PIC_X 56   // the boss stands in front of the portal (make_raid_screens.py: CX, CY)
#define RAID_PIC_Y 78
void RaidScreen_Open(void);             // UiKit_Open in the colours of the boss, with the picture of its arena
void RaidScreen_Spin(u32 speed);        // every frame: turns the colours; 0 = not, 1 = calm ... 6 = wild
void RaidScreen_ShowPic(u16 species, bool32 shiny, bool32 known, bool32 giant); // the boss; unknown = only its shape
void RaidScreen_ShowStars(u32 count);   // little stars that fly out from behind the boss
const u8 *RaidScreen_TypeName(void);    // "Tera raid"
const u8 *RaidScreen_TierName(u32 tier);

// ---- boss_place.c
// raid_nests.c
bool32 IsRaidNest(u32 id);
bool32 IsNestEmpty(u32 id);
void PrepareNest(u32 id);                       // rolls what waits in it
const struct RaidBoss *GetRaidForBattle(u32 id); // a nest: what waits in it; otherwise the boss from its file
u16 GetNestGraphics(u32 id);
void EmptyRaidDays(u32 id);                     // raid_loot.c
void FillNest(u32 id);                          // a Wishing Piece: a new Pokémon comes at once

u32 GetHereRaid(void);      // the raid whose place was touched, or RAID_COUNT

// ---- raid_loot.c, totem_trial.c: the data of all bosses
const struct RaidBoss *GetRaidData(u32 id);
const struct TotemBattle *GetTotemData(u32 id);

// ---- totem_battle.c
u32 CountPartners(void);
bool32 TotemEndTurnBegin(void);
bool32 TotemCalls(void);
s32 TotemAdjustDamage(s32 damage, bool32 isMove);
bool32 TotemEventPending(void);
bool32 IsPartnerAlive(void);
u32 PartnerBattler(void);
u32 PickPartner(void);
void CreatePartner(const struct TotemPartner *p, u32 slot);
bool32 RunTotemStep(u32 step);

#endif // GUARD_TOURMALINE_BOSS_INTERNAL_H
