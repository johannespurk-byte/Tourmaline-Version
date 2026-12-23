#ifndef GUARD_TOURMALINE_ABILITIES_H
#define GUARD_TOURMALINE_ABILITIES_H

// Tourmaline: data-driven ability effects. Every ability (new or reworked)
// can carry up to two effects from gTmAbilityEffects; the battle engine asks
// the hooks below at the matching places.

enum TmAbilityKind
{
    TMA_NONE,
    TMA_TYPE_POWER,     // a = type, b = power percent
    TMA_FLAG_POWER,     // a = TMF_*, b = power percent
    TMA_PINCH,          // a = type: x1.3, x1.8 at or below half HP
    TMA_ATE,            // a = type: Normal moves become this type, x1.2
    TMA_ABSORB_HEAL,    // a = type: immune, heals 1/4 HP
    TMA_ABSORB_STAT,    // a = type, b = stat, c = stages: immune, raises stat
    TMA_ENTRY_LOWER,    // a = stat, b = second stat or 0: lowers foes' stats on entry
    TMA_ENTRY_RAISE,    // a = stat, b = stages: raises own stat on entry
    TMA_CONTACT_STATUS, // a = MOVE_EFFECT_*, b = chance: contact attackers get a status
    TMA_CONTACT_DROP,   // a = stat: contact attackers lose a stage
    TMA_HIT_STATUS,     // a = MOVE_EFFECT_*, b = chance, c = TMF_*: own hits inflict a status
    TMA_HIT_RAISE,      // a = TMH_*, b = stat, c = stages, d = type or second stat
    TMA_KO_RAISE,       // a = stat
    TMA_ENDTURN_RAISE,  // a = stat, b = TMC_*
    TMA_ENDTURN_HEAL,   // a = TMC_*, b = divisor
    TMA_PRIORITY,       // a = 0 type / 1 flag, b = type or TMF_*, c = TMC_*
    TMA_STAT_MULT,      // a = stat, b = percent, c = TMC_*
    TMA_TYPE_RESIST,    // a = type, b = second type or 0, c = damage percent
    TMA_CAT_RESIST,     // a = 0 physical / 1 special, b = damage percent
    TMA_SE_BOOST,       // a = percent on super effective hits
    TMA_STATUS_IMMUNE,  // a = TMS_* mask
    TMA_ADD_TYPE,       // a = type: it gets this type as a third type when it enters
};

enum TmAbilityFlag
{
    TMF_ANY, TMF_CONTACT, TMF_NONCONTACT, TMF_PUNCH, TMF_BITE, TMF_PULSE, TMF_SOUND, TMF_BALL,
    TMF_DANCE, TMF_WIND, TMF_SLICE, TMF_STAB, TMF_HEAL, TMF_MULTI, TMF_PRIORITY, TMF_PHYSICAL,
    TMF_SPECIAL,
};

enum TmAbilityCond
{
    TMC_ALWAYS, TMC_STATUSED, TMC_SUN, TMC_RAIN, TMC_SAND, TMC_SNOW, TMC_ANY_WEATHER,
    TMC_E_TERRAIN, TMC_G_TERRAIN, TMC_M_TERRAIN, TMC_P_TERRAIN, TMC_ANY_TERRAIN,
    TMC_LOW_HP, TMC_FULL_HP, TMC_CONFUSED,
};

enum TmAbilityHit
{
    TMH_ANY, TMH_PHYSICAL, TMH_SPECIAL, TMH_TYPE, TMH_SUPER_EFFECTIVE,
};

#define TMS_BURN   (1 << 0)
#define TMS_PARA   (1 << 1)
#define TMS_POISON (1 << 2)
#define TMS_SLEEP  (1 << 3)
#define TMS_FROST  (1 << 4)
#define TMS_DAZE   (1 << 5)
#define TMS_ALL    0x3F

struct TmAbilityEffect
{
    u8 kind;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
};

extern const struct TmAbilityEffect gTmAbilityEffects[][2];

struct DamageContext;

// damage
uq4_12_t TmAbility_PowerModifier(struct DamageContext *ctx);
uq4_12_t TmAbility_AtkStatModifier(struct DamageContext *ctx);
uq4_12_t TmAbility_DefStatModifier(struct DamageContext *ctx, bool32 usesDefStat);
uq4_12_t TmAbility_DefenderModifier(struct DamageContext *ctx);
uq4_12_t TmAbility_AttackerModifier(enum Ability abilityAtk, uq4_12_t typeEffectivenessModifier);
const u8 *TmAbility_AbsorbMove(struct DamageContext *ctx);
// other battle stats
enum Type TmAbility_AteType(enum Ability ability);
bool32 TmAbility_PriorityBoost(enum BattlerId battler, enum Ability ability, enum Move move);
u32 TmAbility_SpeedPercent(enum BattlerId battler, enum Ability ability);
bool32 TmAbility_BlocksStatus(enum Ability ability, u32 moveEffect);
// events
u32 TmAbility_OnSwitchIn(enum BattlerId battler, enum Ability ability);
bool32 TmAbility_HasEndTurnEffect(enum Ability ability);
u32 TmAbility_OnEndTurn(enum BattlerId battler, enum Ability ability);
u32 TmAbility_OnTargetHit(enum BattlerId battler, enum Ability ability, enum Move move, enum Type moveType);
u32 TmAbility_OnAttackerHit(enum BattlerId target, enum Ability ability, enum Move move);
u32 TmAbility_OnFoesFainted(enum BattlerId battler, enum Ability ability);

#endif // GUARD_TOURMALINE_ABILITIES_H
