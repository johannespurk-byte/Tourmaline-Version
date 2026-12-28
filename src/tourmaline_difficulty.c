#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "data.h"
#include "difficulty.h"
#include "move.h"
#include "pokemon.h"
#include "string_util.h"
#include "tourmaline_difficulty.h"
#include "tourmaline_lang.h"
#include "tourmaline_raid.h"
#include "tourmaline_totem.h"
#include "tourmaline_trainer.h"
#include "constants/trainers.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_move_effects.h"
#include "constants/difficulty.h"
#include "constants/moves.h"
#include "constants/opponents.h"

// Tourmaline: the rules of the difficulty modes HARD and EXTREME (see patch_difficulty.py)

static bool32 IsHardOrHarder(void)
{
    return GetCurrentDifficultyLevel() >= DIFFICULTY_HARD;
}

static bool32 IsExtreme(void)
{
    return GetCurrentDifficultyLevel() >= DIFFICULTY_EXTREME;
}

// ---------------------------------------------------------------- trainer levels

u32 Tourmaline_GetPlayerMaxLevel(void)
{
    u32 i, level, maxLevel = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) == SPECIES_NONE
         || GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            continue;
        level = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_LEVEL);
        if (level > maxLevel)
            maxLevel = level;
    }
    return maxLevel;
}

// The species a Pokémon would be at this level: plain level evolutions only
static u32 EvolveForLevel(u32 species, u32 level)
{
    u32 depth, j, next;
    const struct Evolution *evos;

    for (depth = 0; depth < 3; depth++)
    {
        evos = GetSpeciesEvolutions(species);
        if (evos == NULL)
            break;
        next = SPECIES_NONE;
        for (j = 0; evos[j].method != EVOLUTIONS_END; j++)
        {
            if (evos[j].method == EVO_LEVEL && evos[j].params == NULL && evos[j].param <= level
             && IsSpeciesEnabled(evos[j].targetSpecies))
            {
                next = evos[j].targetSpecies;
                break;
            }
        }
        if (next == SPECIES_NONE)
            break;
        species = next;
    }
    return species;
}

// TRUE if the Pokémon knows the moves it would learn by level (no moves set in the party file)
static bool32 HasLevelUpMoves(struct Pokemon *mon)
{
    struct BoxPokemon copy = mon->box;
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
        SetBoxMonData(&copy, MON_DATA_MOVE1 + i, &(u16){MOVE_NONE});
    GiveBoxMonInitialMoveset(&copy);
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetBoxMonData(&copy, MON_DATA_MOVE1 + i) != GetMonData(mon, MON_DATA_MOVE1 + i))
            return FALSE;
    }
    return TRUE;
}

// it evolves and learns moves as it would by levelling up
void Tourmaline_SetTrainerMonLevel(struct Pokemon *mon, u32 level)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    u32 newSpecies = Tourmaline_TrainerMonNeverEvolves(mon) ? species : EvolveForLevel(species, level);
    bool32 levelUpMoves = HasLevelUpMoves(mon);

    if (newSpecies != species)
    {
        u8 name[POKEMON_NAME_BUFFER_SIZE];

        // it takes the name of its new species, unless the trainer has given it one
        GetMonData(mon, MON_DATA_NICKNAME, name);
        SetMonData(mon, MON_DATA_SPECIES, &newSpecies);
        if (!StringCompare(name, GetSpeciesName(species)))
            SetMonData(mon, MON_DATA_NICKNAME, GetSpeciesName(newSpecies));
    }
    SetMonData(mon, MON_DATA_EXP, &gExperienceTables[gSpeciesInfo[newSpecies].growthRate][level]);
    CalculateMonStats(mon);
    if (levelUpMoves)
    {
        for (u32 i = 0; i < MAX_MON_MOVES; i++)
            SetMonData(mon, MON_DATA_MOVE1 + i, &(u16){MOVE_NONE});
        GiveMonInitialMoveset(mon);
    }
}

// HARD: the trainer's Pokémon get the level of the player's strongest Pokémon.
// EXTREME: one level more (at most 100).
void Tourmaline_ScaleTrainerParty(struct Pokemon *party)
{
    u32 i, level, species;

    if (!IsHardOrHarder())
        return;
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER))
        return;

    level = Tourmaline_GetPlayerMaxLevel();
    if (level == 0)
        return;
    if (IsExtreme())
        level++;
    if (level > MAX_LEVEL)
        level = MAX_LEVEL;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        species = GetMonData(&party[i], MON_DATA_SPECIES);
        if (species == SPECIES_NONE)
            continue;
        if (GetMonData(&party[i], MON_DATA_LEVEL) == level)
            continue;

        Tourmaline_SetTrainerMonLevel(&party[i], level);
    }
}

// ---------------------------------------------------------------- the bag

static bool32 TrainerForbidsBag(u32 trainerId)
{
    if (trainerId == TRAINER_NONE || trainerId >= TRAINERS_COUNT)
        return FALSE;
    return GetTrainerStructFromId(trainerId)->noBag;
}

bool32 Tourmaline_TrainerBattleAllowsBag(void)
{
    if (IsHardOrHarder())
        return FALSE;
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER))
        return TRUE;
    if (TrainerForbidsBag(TRAINER_BATTLE_PARAM.opponentA))
        return FALSE;
    if ((gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS) && TrainerForbidsBag(TRAINER_BATTLE_PARAM.opponentB))
        return FALSE;
    return TRUE;
}

// ---------------------------------------------------------------- banned moves and abilities

static bool32 IsPlayerBattler(u32 battler)
{
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
        return FALSE;
    return GetBattlerSide(battler) == B_SIDE_PLAYER;
}

static bool32 IsWeatherMove(u32 move)
{
    switch (GetMoveEffect(move))
    {
    case EFFECT_WEATHER:
    case EFFECT_WEATHER_AND_SWITCH:
        return TRUE;
    default:
        return FALSE;
    }
}

static bool32 IsStatBoostingStatusMove(u32 battler, u32 move)
{
    u32 i, target;

    if (!IsBattleMoveStatus(move))
        return FALSE;

    switch (GetMoveEffect(move))
    {
    case EFFECT_BELLY_DRUM:
    case EFFECT_ACUPRESSURE:
    case EFFECT_STOCKPILE:
    case EFFECT_GROWTH:
    case EFFECT_GEOMANCY:
    case EFFECT_NO_RETREAT:
    case EFFECT_CLANGOROUS_SOUL:
    case EFFECT_FLOWER_SHIELD:
    case EFFECT_ROTOTILLER:
    case EFFECT_MINIMIZE:
    case EFFECT_DEFENSE_CURL:
    case EFFECT_CHARGE:
    case EFFECT_AUTOTOMIZE:
    case EFFECT_PSYCH_UP:
    case EFFECT_TIDY_UP:
    case EFFECT_FOCUS_ENERGY:
    case EFFECT_DRAGON_CHEER:
    case EFFECT_STUFF_CHEEKS:
        return TRUE;
    case EFFECT_CURSE:
        return !IS_BATTLER_OF_TYPE(battler, TYPE_GHOST);
    default:
        break;
    }

    // Swords Dance, Calm Mind, Shell Smash, Coaching, ...: a stat raise for the user's side
    target = GetMoveTarget(move);
    for (i = 0; i < GetMoveAdditionalEffectCount(move); i++)
    {
        const struct AdditionalEffect *effect = GetMoveAdditionalEffectById(move, i);
        if (effect->moveEffect != STAT_CHANGE_EFFECT_PLUS)
            continue;
        if (effect->self)
            return TRUE;
        switch (target)
        {
        case TARGET_USER:
        case TARGET_ALLY:
        case TARGET_USER_AND_ALLY:
        case TARGET_USER_OR_ALLY:
        case TARGET_FIELD:
        case TARGET_ALL_BATTLERS:
            return TRUE;
        default:
            break;
        }
    }
    return FALSE;
}

bool32 Tourmaline_IsMoveBanned(u32 battler, u32 move)
{
    if (move == MOVE_NONE || !IsHardOrHarder() || !IsPlayerBattler(battler))
        return FALSE;
    if (IsWeatherMove(move))
        return TRUE;
    if (IsExtreme() && IsStatBoostingStatusMove(battler, move))
        return TRUE;
    return FALSE;
}

bool32 Tourmaline_IsAbilityBanned(u32 battler, u32 ability)
{
    if (battler >= MAX_BATTLERS_COUNT || !IsHardOrHarder() || !IsPlayerBattler(battler))
        return FALSE;
    switch (ability)
    {
    case ABILITY_DRIZZLE:
    case ABILITY_DROUGHT:
    case ABILITY_SAND_STREAM:
    case ABILITY_SNOW_WARNING:
    case ABILITY_PRIMORDIAL_SEA:
    case ABILITY_DESOLATE_LAND:
    case ABILITY_DELTA_STREAM:
    case ABILITY_ORICHALCUM_PULSE:
    case ABILITY_SAND_SPIT:
        return TRUE;
    default:
        return FALSE;
    }
}

static const u8 sText_BannedHard_EN[]    = _("{B_CURRENT_MOVE} is banned\nin HARD mode!\p");
static const u8 sText_BannedHard_DE[]    = _("{B_CURRENT_MOVE} ist im\nHARD-Modus verboten!\p");
static const u8 sText_BannedExtreme_EN[] = _("{B_CURRENT_MOVE} is banned\nin EXTREME mode!\p");
static const u8 sText_BannedExtreme_DE[] = _("{B_CURRENT_MOVE} ist im\nEXTREME-Modus verboten!\p");

const u8 *Tourmaline_GetBannedMoveMessage(void)
{
    if (IsExtreme())
        return TM_TEXT(sText_BannedExtreme_EN, sText_BannedExtreme_DE);
    return TM_TEXT(sText_BannedHard_EN, sText_BannedHard_DE);
}

// ---------------------------------------------------------------- wild levels
// Wild Pokémon are 2 levels below the player's strongest Pokémon.
u32 Tourmaline_GetWildLevel(void)
{
    u32 level = Tourmaline_GetPlayerMaxLevel();

    if (level == 0)
        return 0;
    if (level <= 2)
        return 1;
    return level - 2;
}

// ---------------------------------------------------------------- Terastallization and Dynamax
static bool32 IsBossTrainer(u16 trainerId)
{
    if (trainerId == 0 || trainerId == 0xFFFF)
        return FALSE;
    switch (GetTrainerClassFromId(trainerId))
    {
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_MAGMA_LEADER:
    case TRAINER_CLASS_AQUA_LEADER:
        return TRUE;
    default:
        return FALSE;
    }
}

// Terastallization and Dynamax are for raids and boss battles only.
bool32 Tourmaline_BattleAllowsTeraAndDynamax(void)
{
    // raids and totems are wild battles
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) && Tourmaline_BossAllowsTeraAndDynamax())
        return TRUE;
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER))
        return TRUE;
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER))
        return FALSE;
    if (IsBossTrainer(TRAINER_BATTLE_PARAM.opponentA))
        return TRUE;
    if ((gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS) && IsBossTrainer(TRAINER_BATTLE_PARAM.opponentB))
        return TRUE;
    return FALSE;
}
