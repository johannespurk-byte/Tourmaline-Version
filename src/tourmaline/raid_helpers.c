#include "boss_internal.h"
#include "battle_scripts.h"
#include "battle_setup.h"
#include "event_data.h"
#include "constants/battle_anim.h"
#include "constants/flags.h"
#include "constants/opponents.h"

// Tourmaline: the helpers of a raid. The player picks one on the screen before the raid
// (raid_lobby.c); the helper then does something every few turns. A new helper: enum RaidHelper in
// include/tourmaline_raid.h and an entry here. Only what helps the player belongs into .action:
// .playerHeal, .playerCure, .playerStats, .clearDrops = no, .stats with numbers below 0 for the boss.

struct RaidHelperData
{
    const u8 *name, *info[2];
    u16 trainer;        // known once this trainer was fought; 0 = no matter
    u16 flag;           // known once this flag is set; 0 = no matter
    u8 firstTurn, everyTurns;
    struct BossAction action;
};

#define TX(_en, _de) { COMPOUND_STRING(_en), COMPOUND_STRING(_de) }

static const struct RaidHelperData sHelpers[RAID_HELPER_COUNT] =
{
    [RAID_HELPER_PROF] =
    {
        .name = COMPOUND_STRING("PROF. ZEDER"),
        .info = TX("Every 3 turns: HP and status", "Alle 3 Züge: KP und Status"),
        .firstTurn = 2, .everyTurns = 3,
        .action =
        {
            .message = COMPOUND_STRING("PROF. ZEDER: Hold still!\nThis will do you good!"),
            .messageDE = COMPOUND_STRING("PROF. ZEDER: Kurz stillhalten!\nDas wird dir guttun!"),
            .playerHeal = 20,
            .playerCure = TRUE,
        },
    },
    [RAID_HELPER_CORVIN] =
    {
        .name = COMPOUND_STRING("CORVIN"),
        .info = TX("Every 4 turns: attacks rise", "Alle 4 Züge: Angriffe steigen"),
        .trainer = TRAINER_ISLE_CORVIN_1,
        .firstTurn = 1, .everyTurns = 4,
        .action =
        {
            .message = COMPOUND_STRING("CORVIN: Stop dreaming!\nHit it where it hurts!"),
            .messageDE = COMPOUND_STRING("CORVIN: Nicht träumen!\nTriff es da, wo es wehtut!"),
            .playerStats = { [STAT_ATK] = 1, [STAT_SPATK] = 1 },
        },
    },
    [RAID_HELPER_SERICA] =
    {
        .name = COMPOUND_STRING("SERICA"),
        .info = TX("Every 4 turns: the boss weakens", "Alle 4 Züge: Boss wird schwächer"),
        .flag = FLAG_BADGE01_GET,
        .firstTurn = 2, .everyTurns = 4,
        .action =
        {
            .message = COMPOUND_STRING("SERICA: Silk holds everyone!\nWrap it up, my dear ones!"),
            .messageDE = COMPOUND_STRING("SERICA: Seide hält jeden!\nWickelt es ein, meine Lieben!"),
            .stats = { [STAT_ATK] = -1, [STAT_SPATK] = -1, [STAT_SPEED] = -1 },
        },
    },
    [RAID_HELPER_LINNEA] =
    {
        .name = COMPOUND_STRING("LINNEA"),
        .info = TX("Every 3 turns: HP and defences", "Alle 3 Züge: KP und Abwehr"),
        .trainer = TRAINER_ISLE_LINNEA,
        .firstTurn = 1, .everyTurns = 3,
        .action =
        {
            .message = COMPOUND_STRING("LINNEA: You are not alone!\nHold on, I believe in you!"),
            .messageDE = COMPOUND_STRING("LINNEA: Du bist nicht allein!\nHaltet durch, ich glaub an euch!"),
            .playerHeal = 12,
            .playerStats = { [STAT_DEF] = 1, [STAT_SPDEF] = 1 },
        },
    },
};

static const u8 *const sText_Alone[2] = TX("Alone", "Niemand");
static const u8 *const sText_AloneInfo[2] = TX("Alone: more loot", "Allein: mehr Beute");
static const u8 *const sText_Heal[2] = TX("{B_BUFF1} feels better!", "{B_BUFF1} geht es besser!");
static const u8 *const sText_Cure[2] = TX("{B_BUFF1} is healthy again!", "{B_BUFF1} ist wieder gesund!");
static const u8 *const sText_Up[2] = TX("{B_BUFF1} gathers new courage!", "{B_BUFF1} fasst neuen Mut!");
static const u8 *const sText_Weak[2] = TX("{B_OPPONENT_MON1_NAME} is weakened!", "{B_OPPONENT_MON1_NAME} wird geschwächt!");

#define PICK(_pair) TM_TEXT((_pair)[0], (_pair)[1])

const u8 *RaidHelperName(u32 helper)
{
    return helper == RAID_HELPER_NONE ? PICK(sText_Alone) : sHelpers[helper].name;
}

const u8 *RaidHelperInfo(u32 helper)
{
    return helper == RAID_HELPER_NONE ? PICK(sText_AloneInfo) : PICK(sHelpers[helper].info);
}

bool32 IsRaidHelperKnown(u32 helper)
{
    const struct RaidHelperData *data = &sHelpers[helper];

    if (helper >= RAID_HELPER_COUNT)
        return FALSE;
    return (data->trainer == 0 || HasTrainerBeenFought(data->trainer)) && (data->flag == 0 || FlagGet(data->flag));
}

// the words for what an action does, while it is one of the helper; NULL = the normal ones
const u8 *RaidHelperText(u32 text)
{
    switch (text)
    {
    case BT_PLAYER_HEAL: return PICK(sText_Heal);
    case BT_PLAYER_CURE: return PICK(sText_Cure);
    case BT_PLAYER_UP:   return PICK(sText_Up);
    case BT_STATS_DOWN:  return PICK(sText_Weak);
    }
    return NULL;
}

// at the end of a turn. TRUE = a battle script was started
bool32 RaidHelperActs(void)
{
    const struct RaidHelperData *data = &sHelpers[gTmBoss.helper];

    if (gTmBoss.helper == RAID_HELPER_NONE || gTmBoss.helper >= RAID_HELPER_COUNT || gTmBoss.helpTurn == gBattleTurnCounter)
        return FALSE;
    if (gBattleTurnCounter < data->firstTurn || (gBattleTurnCounter - data->firstTurn) % data->everyTurns != 0)
        return FALSE;
    if (!IsBattlerAlive(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)))
        return FALSE;
    gTmBoss.helpTurn = gBattleTurnCounter;
    StartAction(&data->action, BT_PULSE, BOSS_ANIM_NONE, BOSS_ANIM_NONE);
    gTmBoss.helping = TRUE;
    BattleScriptCall(BattleScript_TourmalineBossAction);
    return TRUE;
}
