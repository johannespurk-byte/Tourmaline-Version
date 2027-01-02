#include "boss_internal.h"
#include "battle_scripts.h"
#include "battle_setup.h"
#include "event_data.h"
#include "pokemon.h"
#include "tourmaline_difficulty.h"
#include "constants/battle_partner.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/species.h"

// Tourmaline: the helpers of a raid. The player picks one on the screen before the raid
// (raid_lobby.c); the helper then fights at the player's side with a team of three Pokémon of
// their own, picked by the computer. The raid becomes a double battle for it.
// A new helper: enum RaidHelper in include/tourmaline_raid.h, a partner without Pokémon in
// src/data/battle_partners.party (name, back picture, AI) and an entry here.

#define ALLY_TEAM   3   // Pokémon of a helper
#define ALLY_FORMS  3   // one for each part of the game

struct AllyMon
{
    u16 species;
    u16 item;
    u16 moves[MAX_MON_MOVES];
};

struct RaidHelperData
{
    const u8 *name, *info[2];
    const u8 *hello[2];         // after the first turn
    const u8 *finale[2];        // once the boss is weak
    u16 trainer;                // known once this trainer was fought; 0 = no matter
    u16 flag;                   // known once this flag is set; 0 = no matter
    u8 partner;                 // PARTNER_TM_*
    u8 nature;
    struct AllyMon team[ALLY_TEAM][ALLY_FORMS];
};

// from which level on the second and the third form of a helper's Pokémon are used
static const u8 sFormLevels[ALLY_FORMS] = { 0, 20, 36 };

#define TX(_en, _de) { COMPOUND_STRING(_en), COMPOUND_STRING(_de) }
#define MON(_species, _item, ...) { SPECIES_##_species, ITEM_##_item, { __VA_ARGS__ } }

static const struct RaidHelperData sHelpers[RAID_HELPER_COUNT] =
{
    [RAID_HELPER_PROF] =
    {
        .name = COMPOUND_STRING("PROF. ZEDER"),
        .info = TX("Fights with tough Pokémon", "Kämpft mit zähen Pokémon"),
        .hello = TX("PROF. ZEDER: Fascinating readings!\nLet us take a closer look!", "PROF. ZEDER: Faszinierende Werte!\nSehen wir uns das näher an!"),
        .finale = TX("PROF. ZEDER: Its energy drops!\nNow we finish it together!", "PROF. ZEDER: Die Energie sinkt!\nJetzt beenden wir es gemeinsam!"),
        .partner = PARTNER_TM_PROF,
        .nature = NATURE_CAREFUL,
        .team =
        {
            { MON(SEEDOT, ORAN_BERRY, MOVE_ABSORB, MOVE_TACKLE, MOVE_LEECH_SEED),
              MON(NUZLEAF, SITRUS_BERRY, MOVE_RAZOR_LEAF, MOVE_FEINT_ATTACK, MOVE_FAKE_OUT, MOVE_LEECH_SEED),
              MON(SHIFTRY, LIFE_ORB, MOVE_LEAF_BLADE, MOVE_KNOCK_OFF, MOVE_FAKE_OUT, MOVE_ROCK_SLIDE) },
            { MON(MUNCHLAX, ORAN_BERRY, MOVE_TACKLE, MOVE_LICK, MOVE_DEFENSE_CURL),
              MON(MUNCHLAX, EVIOLITE, MOVE_BODY_SLAM, MOVE_BITE, MOVE_PROTECT, MOVE_ROCK_TOMB),
              MON(SNORLAX, LEFTOVERS, MOVE_BODY_SLAM, MOVE_CRUNCH, MOVE_PROTECT, MOVE_EARTHQUAKE) },
            { MON(HOOTHOOT, ORAN_BERRY, MOVE_PECK, MOVE_TACKLE, MOVE_HYPNOSIS),
              MON(NOCTOWL, SITRUS_BERRY, MOVE_AIR_CUTTER, MOVE_CONFUSION, MOVE_HYPNOSIS, MOVE_REFLECT),
              MON(NOCTOWL, LEFTOVERS, MOVE_AIR_SLASH, MOVE_PSYCHIC, MOVE_REFLECT, MOVE_HYPER_VOICE) },
        },
    },
    [RAID_HELPER_CORVIN] =
    {
        .name = COMPOUND_STRING("CORVIN"),
        .info = TX("Attacks hard and fast", "Greift hart und schnell an"),
        .hello = TX("CORVIN: Stop dreaming!\nWe hit it from two sides!", "CORVIN: Nicht träumen!\nWir nehmen es in die Zange!"),
        .finale = TX("CORVIN: It is swaying!\nDon't you dare let up now!", "CORVIN: Es wankt schon!\nWehe, du lässt jetzt nach!"),
        .trainer = TRAINER_ISLE_CORVIN_1,
        .partner = PARTNER_TM_CORVIN,
        .nature = NATURE_ADAMANT,
        .team =
        {
            { MON(RIOLU, ORAN_BERRY, MOVE_QUICK_ATTACK, MOVE_FORCE_PALM, MOVE_BITE),
              MON(LUCARIO, SITRUS_BERRY, MOVE_FORCE_PALM, MOVE_METAL_CLAW, MOVE_QUICK_ATTACK, MOVE_BITE),
              MON(LUCARIO, LIFE_ORB, MOVE_CLOSE_COMBAT, MOVE_METEOR_MASH, MOVE_EXTREME_SPEED, MOVE_ICE_PUNCH) },
            { MON(ROOKIDEE, ORAN_BERRY, MOVE_PECK, MOVE_QUICK_ATTACK, MOVE_HONE_CLAWS),
              MON(CORVISQUIRE, SITRUS_BERRY, MOVE_PLUCK, MOVE_THIEF, MOVE_HONE_CLAWS, MOVE_PROTECT),
              MON(CORVIKNIGHT, LEFTOVERS, MOVE_BRAVE_BIRD, MOVE_IRON_HEAD, MOVE_BODY_PRESS, MOVE_PROTECT) },
            { MON(SNEASEL, ORAN_BERRY, MOVE_SCRATCH, MOVE_ICE_SHARD, MOVE_BITE),
              MON(SNEASEL, EVIOLITE, MOVE_ICE_PUNCH, MOVE_FEINT_ATTACK, MOVE_ICE_SHARD, MOVE_BRICK_BREAK),
              MON(WEAVILE, FOCUS_SASH, MOVE_ICICLE_CRASH, MOVE_KNOCK_OFF, MOVE_ICE_SHARD, MOVE_BRICK_BREAK) },
        },
    },
    [RAID_HELPER_SERICA] =
    {
        .name = COMPOUND_STRING("SERICA"),
        .info = TX("Slows and weakens the boss", "Bremst und schwächt den Boss"),
        .hello = TX("SERICA: Silk holds everyone!\nWrap it up, my dear ones!", "SERICA: Seide hält jeden!\nWickelt es ein, meine Lieben!"),
        .finale = TX("SERICA: The thread is tearing!\nPull once more, with feeling!", "SERICA: Der Faden reißt gleich!\nNoch einmal ziehen, mit Gefühl!"),
        .flag = FLAG_BADGE01_GET,
        .partner = PARTNER_TM_SERICA,
        .nature = NATURE_MODEST,
        .team =
        {
            { MON(SPINARAK, ORAN_BERRY, MOVE_LEECH_LIFE, MOVE_STRING_SHOT, MOVE_POISON_STING),
              MON(ARIADOS, SITRUS_BERRY, MOVE_LEECH_LIFE, MOVE_STRING_SHOT, MOVE_POISON_JAB, MOVE_SHADOW_SNEAK),
              MON(ARIADOS, BLACK_SLUDGE, MOVE_LEECH_LIFE, MOVE_STICKY_WEB, MOVE_POISON_JAB, MOVE_SUCKER_PUNCH) },
            { MON(VIVILLON, ORAN_BERRY, MOVE_STRUGGLE_BUG, MOVE_GUST, MOVE_STUN_SPORE),
              MON(VIVILLON, SITRUS_BERRY, MOVE_SIGNAL_BEAM, MOVE_AIR_CUTTER, MOVE_SLEEP_POWDER, MOVE_STRUGGLE_BUG),
              MON(VIVILLON, FOCUS_SASH, MOVE_BUG_BUZZ, MOVE_HURRICANE, MOVE_SLEEP_POWDER, MOVE_QUIVER_DANCE) },
            { MON(DEWPIDER, ORAN_BERRY, MOVE_BUBBLE, MOVE_STRUGGLE_BUG, MOVE_BUG_BITE),
              MON(ARAQUANID, SITRUS_BERRY, MOVE_BUBBLE_BEAM, MOVE_BUG_BITE, MOVE_AQUA_RING, MOVE_BITE),
              MON(ARAQUANID, LEFTOVERS, MOVE_LIQUIDATION, MOVE_LEECH_LIFE, MOVE_CRUNCH, MOVE_PROTECT) },
        },
    },
    [RAID_HELPER_LINNEA] =
    {
        .name = COMPOUND_STRING("LINNEA"),
        .info = TX("Attacks and supports you", "Greift an und unterstützt dich"),
        .hello = TX("LINNEA: You are not alone!\nI'll jump in whenever you need me!", "LINNEA: Du bist nicht allein!\nIch springe ein, wo du mich brauchst!"),
        .finale = TX("LINNEA: Just a little more!\nCome on, all together now!", "LINNEA: Nur noch ein kleines Stück!\nUnd jetzt alle zusammen!"),
        .trainer = TRAINER_ISLE_LINNEA,
        .partner = PARTNER_TM_LINNEA,
        .nature = NATURE_JOLLY,
        .team =
        {
            { MON(BUNEARY, ORAN_BERRY, MOVE_QUICK_ATTACK, MOVE_POUND, MOVE_BABY_DOLL_EYES),
              MON(LOPUNNY, SITRUS_BERRY, MOVE_HEADBUTT, MOVE_DOUBLE_KICK, MOVE_FAKE_OUT, MOVE_CHARM),
              MON(LOPUNNY, LIFE_ORB, MOVE_RETURN, MOVE_HIGH_JUMP_KICK, MOVE_FAKE_OUT, MOVE_ICE_PUNCH) },
            { MON(EEVEE, ORAN_BERRY, MOVE_SWIFT, MOVE_HELPING_HAND, MOVE_BABY_DOLL_EYES),
              MON(SYLVEON, SITRUS_BERRY, MOVE_DRAINING_KISS, MOVE_SWIFT, MOVE_HELPING_HAND, MOVE_LIGHT_SCREEN),
              MON(SYLVEON, LEFTOVERS, MOVE_MOONBLAST, MOVE_PSYSHOCK, MOVE_HELPING_HAND, MOVE_LIGHT_SCREEN) },
            { MON(MAREEP, ORAN_BERRY, MOVE_THUNDER_SHOCK, MOVE_TACKLE, MOVE_THUNDER_WAVE),
              MON(FLAAFFY, EVIOLITE, MOVE_SHOCK_WAVE, MOVE_POWER_GEM, MOVE_THUNDER_WAVE, MOVE_TAKE_DOWN),
              MON(AMPHAROS, LEFTOVERS, MOVE_THUNDERBOLT, MOVE_DRAGON_PULSE, MOVE_POWER_GEM, MOVE_THUNDER_WAVE) },
        },
    },
};

static const u8 *const sText_Alone[2] = TX("Alone", "Niemand");
static const u8 *const sText_AloneInfo[2] = TX("Alone: more loot", "Allein: mehr Beute");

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

// ---------------------------------------------------------------- the team

static u32 GetAllyForm(u32 level)
{
    u32 form = ALLY_FORMS - 1;

    while (form != 0 && level < sFormLevels[form])
        form--;
    return form;
}

// The helper is as strong as the strongest Pokémon of the player.
static u32 GetAllyLevel(void)
{
    u32 level = Tourmaline_GetPlayerMaxLevel();

    return level != 0 ? level : 5;
}

u32 RaidHelperSpecies(u32 helper, u32 slot)
{
    if (helper == RAID_HELPER_NONE || helper >= RAID_HELPER_COUNT || slot >= ALLY_TEAM)
        return SPECIES_NONE;
    return sHelpers[helper].team[slot][GetAllyForm(GetAllyLevel())].species;
}

u32 RaidHelperPartner(u32 helper)
{
    return sHelpers[helper].partner;
}

void CreateRaidHelperParty(u32 helper)
{
    static const u8 sIvs[NUM_STATS] = { 31, 31, 31, 31, 31, 31 };
    static const u8 sEvs[NUM_STATS] = { 84, 84, 84, 84, 84, 84 };
    const struct RaidHelperData *data = &sHelpers[helper];
    u32 i, level = GetAllyLevel();

    ZeroPartyMons(gParties[B_TRAINER_PARTNER]);
    for (i = 0; i < ALLY_TEAM; i++)
    {
        const struct AllyMon *ally = &data->team[i][GetAllyForm(level)];
        struct Pokemon *mon = &gParties[B_TRAINER_PARTNER][i];
        struct BossMonData monData = {0};
        u32 gender = (helper == RAID_HELPER_SERICA || helper == RAID_HELPER_LINNEA) ? FEMALE : MALE;

        monData.species = ally->species;
        monData.heldItem = ally->item;
        monData.nature = data->nature;
        monData.ivs = sIvs;
        monData.evs = sEvs;
        monData.moves = ally->moves;
        CreateMonFromData(mon, &monData, level);
        SetMonData(mon, MON_DATA_OT_NAME, data->name);
        SetMonData(mon, MON_DATA_OT_GENDER, &gender);
    }
    gPartiesCount[B_TRAINER_PARTNER] = ALLY_TEAM;
}

// ---------------------------------------------------------------- in battle

bool32 RaidHasAlly(void)
{
    return IsRaid() && gTmBoss.ally;
}

// battle_util.c: a Pokémon of the helper that faints is none of the player's
bool32 Tourmaline_IsRaidAlly(u32 battler)
{
    return gTmBoss.active && RaidHasAlly() && GetBattlerPosition(battler) == B_POSITION_PLAYER_RIGHT;
}

// at the end of a turn: some words of the helper. TRUE = a battle script was started
bool32 RaidHelperSpeaks(void)
{
    const struct RaidHelperData *data = &sHelpers[gTmBoss.helper];

    if (!RaidHasAlly() || !IsBattlerAlive(GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT)))
        return FALSE;
    if (!gTmBoss.saidHello)
    {
        gTmBoss.saidHello = TRUE;
        gTmBossMessage = PICK(data->hello);
    }
    else if (!gTmBoss.saidFinale && IsBossBelowHp(30))
    {
        gTmBoss.saidFinale = TRUE;
        gTmBossMessage = PICK(data->finale);
    }
    else
    {
        return FALSE;
    }
    SaveBattlers();
    BattleScriptCall(BattleScript_TourmalineBossMessage);
    return TRUE;
}

#if TESTING
void Tourmaline_TestCreateHelper(u32 helper)
{
    CreateRaidHelperParty(helper);
}
#endif
