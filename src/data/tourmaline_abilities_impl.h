// Tourmaline: the hooks behind gTmAbilityEffects. Included at the end of
// battle_util.c so they can use its helpers.
#include "tourmaline_ability_effects.h"

#define TM_FOR_EFFECTS(ability, e) \
    for (const struct TmAbilityEffect *e = gTmAbilityEffects[(ability) < ABILITIES_COUNT ? (ability) : ABILITY_NONE], \
         *e##_end = e + 2; e < e##_end; e++) \
        if (e->kind != TMA_NONE)

static inline uq4_12_t TmPercent(u32 percent)
{
    return (percent * 4096 + 50) / 100;
}

static bool32 TmCondMet(enum BattlerId battler, u32 cond)
{
    u32 weather = GetWeather();
    enum HoldEffect holdEffect = GetBattlerHoldEffect(battler);

    switch (cond)
    {
    case TMC_ALWAYS:
        return TRUE;
    case TMC_STATUSED:
        return (gBattleMons[battler].status1 & STATUS1_ANY) != 0;
    case TMC_SUN:
        return IsBattlerWeatherAffected(holdEffect, weather, B_WEATHER_SUN);
    case TMC_RAIN:
        return IsBattlerWeatherAffected(holdEffect, weather, B_WEATHER_RAIN);
    case TMC_SAND:
        return (weather & B_WEATHER_SANDSTORM) != 0;
    case TMC_SNOW:
        return (weather & B_WEATHER_ICY_ANY) != 0;
    case TMC_ANY_WEATHER:
        return (weather & B_WEATHER_ANY) != 0;
    case TMC_E_TERRAIN:
        return gFieldTimers.terrain == B_TERRAIN_ELECTRIC;
    case TMC_G_TERRAIN:
        return gFieldTimers.terrain == B_TERRAIN_GRASSY;
    case TMC_M_TERRAIN:
        return gFieldTimers.terrain == B_TERRAIN_MISTY;
    case TMC_P_TERRAIN:
        return gFieldTimers.terrain == B_TERRAIN_PSYCHIC;
    case TMC_ANY_TERRAIN:
        return gFieldTimers.terrain != B_TERRAIN_NONE;
    case TMC_LOW_HP:
        return gBattleMons[battler].hp <= gBattleMons[battler].maxHP / 2;
    case TMC_FULL_HP:
        return IsBattlerAtMaxHp(battler);
    case TMC_CONFUSED:
        return gBattleMons[battler].volatiles.confusionTimer > 0;
    }
    return FALSE;
}

static bool32 TmMoveHasFlag(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, u32 flag)
{
    switch (flag)
    {
    case TMF_ANY:
        return !IsBattleMoveStatus(move);
    case TMF_CONTACT:
        return IsMoveMakingContact(battlerAtk, battlerDef, GetBattlerAbility(battlerAtk), GetBattlerHoldEffect(battlerAtk), move);
    case TMF_NONCONTACT:
        return !IsBattleMoveStatus(move)
            && !IsMoveMakingContact(battlerAtk, battlerDef, GetBattlerAbility(battlerAtk), GetBattlerHoldEffect(battlerAtk), move);
    case TMF_PUNCH:
        return IsPunchingMove(move);
    case TMF_BITE:
        return IsBitingMove(move);
    case TMF_PULSE:
        return IsPulseMove(move);
    case TMF_SOUND:
        return IsSoundMove(move);
    case TMF_BALL:
        return IsBallisticMove(move);
    case TMF_DANCE:
        return IsDanceMove(move);
    case TMF_WIND:
        return IsWindMove(move);
    case TMF_SLICE:
        return IsSlicingMove(move);
    case TMF_STAB:
        return IsStabbingMove(move);
    case TMF_HEAL:
        return IsHealingMove(move);
    case TMF_MULTI:
        return GetMoveStrikeCount(move) > 1 || IsMultiHitMove(move);
    case TMF_PRIORITY:
        return GetMovePriority(move) > 0 && !IsBattleMoveStatus(move);
    case TMF_PHYSICAL:
        return IsBattleMovePhysical(move);
    case TMF_SPECIAL:
        return IsBattleMoveSpecial(move);
    }
    return FALSE;
}

// ---------------------------------------------------------------- damage
uq4_12_t TmAbility_PowerModifier(struct DamageContext *ctx)
{
    uq4_12_t modifier = UQ_4_12(1.0);
    enum BattlerId atk = ctx->battlerAtk;

    TM_FOR_EFFECTS(ctx->abilities[atk], e)
    {
        switch (e->kind)
        {
        case TMA_TYPE_POWER:
            if (ctx->moveType == e->a)
                modifier = uq4_12_multiply(modifier, TmPercent(e->b));
            break;
        case TMA_FLAG_POWER:
            if (TmMoveHasFlag(atk, ctx->battlerDef, ctx->move, e->a))
                modifier = uq4_12_multiply(modifier, TmPercent(e->b));
            break;
        case TMA_ATE:
            if (ctx->moveType == e->a && gBattleStruct->battlerState[atk].ateBoost)
                modifier = uq4_12_multiply(modifier, UQ_4_12(1.2));
            break;
        }
    }
    return modifier;
}

uq4_12_t TmAbility_AtkStatModifier(struct DamageContext *ctx)
{
    uq4_12_t modifier = UQ_4_12(1.0);
    enum BattlerId atk = ctx->battlerAtk;
    enum Stat stat = IsBattleMovePhysical(ctx->move) ? STAT_ATK : STAT_SPATK;

    TM_FOR_EFFECTS(ctx->abilities[atk], e)
    {
        switch (e->kind)
        {
        case TMA_PINCH:
            if (ctx->moveType == e->a)
                modifier = uq4_12_multiply(modifier, gBattleMons[atk].hp <= gBattleMons[atk].maxHP / 2 ? UQ_4_12(1.8) : UQ_4_12(1.3));
            break;
        case TMA_STAT_MULT:
            if (e->a == stat && TmCondMet(atk, e->c))
                modifier = uq4_12_multiply(modifier, TmPercent(e->b));
            break;
        }
    }
    return modifier;
}

uq4_12_t TmAbility_DefStatModifier(struct DamageContext *ctx, bool32 usesDefStat)
{
    uq4_12_t modifier = UQ_4_12(1.0);
    enum BattlerId def = ctx->battlerDef;
    enum Stat stat = usesDefStat ? STAT_DEF : STAT_SPDEF;

    TM_FOR_EFFECTS(ctx->abilities[def], e)
    {
        if (e->kind == TMA_STAT_MULT && e->a == stat && TmCondMet(def, e->c))
            modifier = uq4_12_multiply(modifier, TmPercent(e->b));
    }
    return modifier;
}

uq4_12_t TmAbility_DefenderModifier(struct DamageContext *ctx)
{
    uq4_12_t modifier = UQ_4_12(1.0);
    bool32 used = FALSE;

    TM_FOR_EFFECTS(ctx->abilities[ctx->battlerDef], e)
    {
        switch (e->kind)
        {
        case TMA_TYPE_RESIST:
            if (ctx->moveType == e->a || (e->b != TYPE_NONE && ctx->moveType == e->b))
            {
                modifier = uq4_12_multiply(modifier, TmPercent(e->c));
                used = TRUE;
            }
            break;
        case TMA_CAT_RESIST:
            if ((e->a == 0 && IsBattleMovePhysical(ctx->move)) || (e->a == 1 && IsBattleMoveSpecial(ctx->move)))
            {
                modifier = uq4_12_multiply(modifier, TmPercent(e->b));
                used = TRUE;
            }
            break;
        }
    }
    if (used && ctx->updateFlags)
        RecordAbilityBattle(ctx->battlerDef, ctx->abilities[ctx->battlerDef]);
    return modifier;
}

uq4_12_t TmAbility_AttackerModifier(enum Ability abilityAtk, uq4_12_t typeEffectivenessModifier)
{
    uq4_12_t modifier = UQ_4_12(1.0);

    TM_FOR_EFFECTS(abilityAtk, e)
    {
        if (e->kind == TMA_SE_BOOST && typeEffectivenessModifier >= UQ_4_12(2.0))
            modifier = uq4_12_multiply(modifier, TmPercent(e->a));
    }
    return modifier;
}

const u8 *TmAbility_AbsorbMove(struct DamageContext *ctx)
{
    TM_FOR_EFFECTS(ctx->abilities[ctx->battlerDef], e)
    {
        if (e->kind == TMA_ABSORB_HEAL && ctx->moveType == e->a)
            return AbsorbedByDrainHpAbility(ctx->battlerDef);
        if (e->kind == TMA_ABSORB_STAT && ctx->moveType == e->a)
            return AbsorbedByStatIncreaseAbility(ctx, e->b, e->c);
    }
    return NULL;
}

// ---------------------------------------------------------------- other battle stats
enum Type TmAbility_AteType(enum Ability ability)
{
    TM_FOR_EFFECTS(ability, e)
    {
        if (e->kind == TMA_ATE)
            return e->a;
    }
    return TYPE_NONE;
}

bool32 TmAbility_PriorityBoost(enum BattlerId battler, enum Ability ability, enum Move move)
{
    TM_FOR_EFFECTS(ability, e)
    {
        if (e->kind != TMA_PRIORITY || IsBattleMoveStatus(move) || !TmCondMet(battler, e->c))
            continue;
        if (e->a == 0 && GetMoveType(move) == e->b)
            return TRUE;
        if (e->a == 1 && TmMoveHasFlag(battler, battler, move, e->b))
            return TRUE;
    }
    return FALSE;
}

u32 TmAbility_SpeedPercent(enum BattlerId battler, enum Ability ability)
{
    u32 percent = 100;

    TM_FOR_EFFECTS(ability, e)
    {
        if (e->kind == TMA_STAT_MULT && e->a == STAT_SPEED && TmCondMet(battler, e->c))
            percent = percent * e->b / 100;
    }
    return percent;
}

bool32 TmAbility_BlocksStatus(enum Ability ability, u32 moveEffect)
{
    u32 mask = 0;

    switch (moveEffect)
    {
    case MOVE_EFFECT_BURN:      mask = TMS_BURN; break;
    case MOVE_EFFECT_PARALYSIS: mask = TMS_PARA; break;
    case MOVE_EFFECT_POISON:
    case MOVE_EFFECT_TOXIC:     mask = TMS_POISON; break;
    case MOVE_EFFECT_SLEEP:     mask = TMS_SLEEP; break;
    case MOVE_EFFECT_FREEZE:
    case MOVE_EFFECT_FROSTBITE: mask = TMS_FROST; break;
    case MOVE_EFFECT_DAZE:      mask = TMS_DAZE; break;
    default:
        return FALSE;
    }

    TM_FOR_EFFECTS(ability, e)
    {
        if (e->kind == TMA_STATUS_IMMUNE && (e->a & mask))
            return TRUE;
    }
    return FALSE;
}

// ---------------------------------------------------------------- events
u32 TmAbility_OnSwitchIn(enum BattlerId battler, enum Ability ability)
{
    TM_FOR_EFFECTS(ability, e)
    {
        switch (e->kind)
        {
        case TMA_ADD_TYPE: // Tourmaline: a third type, without a message
            if (!IS_BATTLER_OF_TYPE(battler, e->a))
                gBattleMons[battler].types[2] = e->a;
            break;
        case TMA_ENTRY_LOWER:
            if (!IsOpposingSideEmpty(battler))
            {
                gEffectBattler = gBattlerAbility = battler;
                for (enum BattlerId i = 0; i < gBattlersCount; i++)
                {
                    if (IsBattlerAlly(battler, i) || !IsBattlerAlive(i))
                        continue;
                    SetStatChange(i, e->a, -1);
                    if (e->b)
                        SetStatChange(i, e->b, -1);
                }
                BattleScriptCall(BattleScript_AbilityStatChange);
                return 1;
            }
            break;
        case TMA_ENTRY_RAISE:
            if (CompareStat(battler, e->a, MAX_STAT_STAGE, CMP_LESS_THAN, ability))
            {
                gEffectBattler = gBattlerAbility = battler;
                SetStatChange(battler, e->a, e->b ? e->b : 1);
                BattleScriptCall(BattleScript_AbilityStatChange);
                return 1;
            }
            break;
        }
    }
    return 0;
}

bool32 TmAbility_HasEndTurnEffect(enum Ability ability)
{
    TM_FOR_EFFECTS(ability, e)
    {
        if (e->kind == TMA_ENDTURN_RAISE || e->kind == TMA_ENDTURN_HEAL)
            return TRUE;
    }
    return FALSE;
}

u32 TmAbility_OnEndTurn(enum BattlerId battler, enum Ability ability)
{
    TM_FOR_EFFECTS(ability, e)
    {
        switch (e->kind)
        {
        case TMA_ENDTURN_RAISE:
            if (TmCondMet(battler, e->b)
             && !BattlerJustSwitchedIn(battler)
             && CompareStat(battler, e->a, MAX_STAT_STAGE, CMP_LESS_THAN, ability))
            {
                gEffectBattler = gBattlerAbility = battler;
                SetStatChange(battler, e->a, 1);
                BattleScriptCall(BattleScript_AbilityStatChange);
                return 1;
            }
            break;
        case TMA_ENDTURN_HEAL:
            if (TmCondMet(battler, e->a)
             && !IsBattlerAtMaxHp(battler)
             && !gBattleMons[battler].volatiles.healBlockTimer)
            {
                gBattlerAbility = battler;
                SetHealAmount(battler, GetNonDynamaxMaxHP(battler) / (e->b ? e->b : 16));
                BattleScriptCall(BattleScript_AbilityHpHeal);
                return 1;
            }
            break;
        }
    }
    return 0;
}

static bool32 TmTryStatus(enum BattlerId holder, enum BattlerId victim, enum Ability holderAbility, u32 moveEffect)
{
    enum Ability victimAbility = GetBattlerAbility(victim);

    if (moveEffect == MOVE_EFFECT_CONFUSION)
    {
        if (!CanBeConfused(holder, victim))
            return FALSE;
        gBattlerAbility = holder;
        SetMoveEffectHelper(holder, victim, MOVE_EFFECT_CONFUSION, gBattlescriptCurrInstr, NO_FLAGS);
        return TRUE;
    }
    if (moveEffect == MOVE_EFFECT_SLEEP)
    {
        if (!CanBeSlept(holder, victim, victimAbility, BLOCKED_BY_SLEEP_CLAUSE))
            return FALSE;
    }
    else if (!CanSetNonVolatileStatus(holder, victim, holderAbility, victimAbility, moveEffect, CHECK_TRIGGER))
    {
        return FALSE;
    }
    gEffectBattler = victim;
    gBattleScripting.battler = holder;
    gBattleScripting.moveEffect = moveEffect;
    PREPARE_ABILITY_BUFFER(gBattleTextBuff1, holderAbility);
    BattleScriptCall(BattleScript_AbilityStatusEffect);
    return TRUE;
}

// battler = the Pokémon that was hit (holder of the ability)
u32 TmAbility_OnTargetHit(enum BattlerId battler, enum Ability ability, enum Move move, enum Type moveType)
{
    enum BattlerId attacker = gBattlerAttacker;
    bool32 damaged = IsBattlerTurnDamaged(battler, EXCLUDING_SUBSTITUTES);

    if (!damaged || attacker == battler)
        return 0;

    TM_FOR_EFFECTS(ability, e)
    {
        switch (e->kind)
        {
        case TMA_CONTACT_STATUS:
            if (IsBattlerAlive(attacker)
             && !gSpecialStatuses[attacker].attackerInParty
             && !gBattleStruct->unableToUseMove
             && !CanBattlerAvoidContactEffects(attacker, battler, GetBattlerAbility(attacker), GetBattlerHoldEffect(attacker), move)
             && RandomPercentage(RNG_STATIC, e->b)
             && TmTryStatus(battler, attacker, ability, e->a))
                return 1;
            break;
        case TMA_CONTACT_DROP:
            if (IsBattlerAlive(attacker)
             && !gSpecialStatuses[attacker].attackerInParty
             && !gBattleStruct->unableToUseMove
             && !CanBattlerAvoidContactEffects(attacker, battler, GetBattlerAbility(attacker), GetBattlerHoldEffect(attacker), move)
             && CompareStat(attacker, e->a, MIN_STAT_STAGE, CMP_GREATER_THAN, GetBattlerAbility(attacker)))
            {
                gEffectBattler = gBattlerAbility = battler;
                SetStatChange(attacker, e->a, -1);
                BattleScriptCall(BattleScript_AbilityStatChange);
                return 1;
            }
            break;
        case TMA_HIT_RAISE:
        {
            bool32 match = FALSE;
            if (!IsBattlerAlive(battler))
                break;
            switch (e->a)
            {
            case TMH_ANY:              match = TRUE; break;
            case TMH_PHYSICAL:         match = IsBattleMovePhysical(move); break;
            case TMH_SPECIAL:          match = IsBattleMoveSpecial(move); break;
            case TMH_TYPE:             match = (moveType == e->d); break;
            case TMH_SUPER_EFFECTIVE:  match = (gBattleStruct->moveResultFlags[battler] & MOVE_RESULT_SUPER_EFFECTIVE) != 0; break;
            }
            if (match && CompareStat(battler, e->b, MAX_STAT_STAGE, CMP_LESS_THAN, ability))
            {
                gEffectBattler = gBattlerAbility = battler;
                SetStatChange(battler, e->b, e->c ? e->c : 1);
                if (e->a == TMH_SUPER_EFFECTIVE && e->d)
                    SetStatChange(battler, e->d, e->c ? e->c : 1);
                BattleScriptCall(BattleScript_AbilityStatChange);
                return 1;
            }
            break;
        }
        }
    }
    return 0;
}

// target = the Pokémon that was hit, gBattlerAttacker holds the ability
u32 TmAbility_OnAttackerHit(enum BattlerId target, enum Ability ability, enum Move move)
{
    enum BattlerId attacker = gBattlerAttacker;

    if (!IsBattlerAlive(target) || !IsBattlerTurnDamaged(target, EXCLUDING_SUBSTITUTES) || attacker == target)
        return 0;

    TM_FOR_EFFECTS(ability, e)
    {
        if (e->kind == TMA_HIT_STATUS
         && TmMoveHasFlag(attacker, target, move, e->c)
         && !IsMoveEffectBlockedByTarget(GetBattlerAbility(target))
         && RandomPercentage(RNG_POISON_TOUCH, e->b)
         && TmTryStatus(attacker, target, ability, e->a))
            return 1;
    }
    return 0;
}

u32 TmAbility_OnFoesFainted(enum BattlerId battler, enum Ability ability)
{
    TM_FOR_EFFECTS(ability, e)
    {
        if (e->kind == TMA_KO_RAISE)
        {
            u32 fainted = NumFaintedBattlersByAttacker(battler);
            if (NoAliveMonsForEitherParty() || fainted == 0)
                return 0;
            if (CompareStat(battler, e->a, MAX_STAT_STAGE, CMP_LESS_THAN, ability))
            {
                gLastUsedAbility = ability;
                gEffectBattler = gBattlerAbility = battler;
                SetStatChange(battler, e->a, fainted);
                BattleScriptCall(BattleScript_AbilityStatChange);
                return 1;
            }
        }
    }
    return 0;
}
