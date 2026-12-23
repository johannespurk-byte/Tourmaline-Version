# Tourmaline: Toxic Terrain, Magma Terrain, Thunderstorm, Aurora, Eclipse and their setter abilities.
import sys
ROOT = '/home/wargun/Tourmaline-Version/'
def rd(p): return open(ROOT + p, encoding='utf-8').read()
def wr(p, s): open(ROOT + p, 'w', encoding='utf-8').write(s)
def rep(p, old, new, count=1):
    s = rd(p)
    n = s.count(old)
    if n != count:
        sys.exit('ANCHOR %s x%d (want %d): %r' % (p, n, count, old[:80]))
    wr(p, s.replace(old, new))
def ins_after(p, anchor, text): rep(p, anchor, anchor + text)
def ins_before(p, anchor, text): rep(p, anchor, text + anchor)

if 'B_TERRAIN_TOXIC' in rd('include/constants/battle.h'):
    sys.exit('already patched')

# ---------- constants ----------
H = 'include/constants/battle.h'
ins_after(H, '    B_TERRAIN_PSYCHIC,\n', '    B_TERRAIN_TOXIC,   // Tourmaline\n    B_TERRAIN_MAGMA,   // Tourmaline\n')
ins_before(H, '    BATTLE_WEATHER_COUNT,\n', '    BATTLE_WEATHER_TM_THUNDERSTORM, // Tourmaline\n    BATTLE_WEATHER_TM_AURORA,       // Tourmaline\n    BATTLE_WEATHER_TM_ECLIPSE,      // Tourmaline\n')
ins_after(H, '#define B_WEATHER_STRONG_WINDS  (1 << BATTLE_WEATHER_STRONG_WINDS)\n',
    '#define B_WEATHER_TM_THUNDERSTORM (1 << BATTLE_WEATHER_TM_THUNDERSTORM)\n'
    '#define B_WEATHER_TM_AURORA       (1 << BATTLE_WEATHER_TM_AURORA)\n'
    '#define B_WEATHER_TM_ECLIPSE      (1 << BATTLE_WEATHER_TM_ECLIPSE)\n'
    '#define B_WEATHER_TM_ANY          (B_WEATHER_TM_THUNDERSTORM | B_WEATHER_TM_AURORA | B_WEATHER_TM_ECLIPSE)\n')
rep(H, '#define B_WEATHER_LOW_LIGHT     (B_WEATHER_FOG | B_WEATHER_ICY_ANY | B_WEATHER_RAIN | B_WEATHER_SANDSTORM)',
       '#define B_WEATHER_LOW_LIGHT     (B_WEATHER_FOG | B_WEATHER_ICY_ANY | B_WEATHER_RAIN | B_WEATHER_SANDSTORM | B_WEATHER_TM_THUNDERSTORM | B_WEATHER_TM_ECLIPSE)')
rep(H, 'B_WEATHER_ICY_ANY | B_WEATHER_STRONG_WINDS | B_WEATHER_FOG)',
       'B_WEATHER_ICY_ANY | B_WEATHER_STRONG_WINDS | B_WEATHER_FOG | B_WEATHER_TM_ANY)')

A = 'include/constants/battle_anim.h'
rep(A, '#define BG_COUNT 84', '#define BG_TOXIC_TERRAIN 84 // Tourmaline\n#define BG_MAGMA_TERRAIN 85 // Tourmaline\n#define BG_COUNT 86')
rep(A, '#define NUM_B_ANIMS_GENERAL             68',
    '#define B_ANIM_TM_THUNDERSTORM          68 // Tourmaline weathers\n'
    '#define B_ANIM_TM_AURORA                69\n'
    '#define B_ANIM_TM_ECLIPSE               70\n'
    '#define NUM_B_ANIMS_GENERAL             71')

AB = 'include/constants/abilities.h'
ins_before(AB, '    ABILITIES_COUNT_GEN9,\n',
    '    ABILITY_TOXIC_SURGE,   // Tourmaline: field and weather setters\n'
    '    ABILITY_MAGMA_SURGE,\n    ABILITY_STORM_BRINGER,\n    ABILITY_AURORA_GLOW,\n    ABILITY_ECLIPSE_CALL,\n')

# ---------- string ids ----------
S = 'include/constants/battle_string_ids.h'
NEWSTR = [
 ('STRINGID_TM_TOXICTERRAIN_SET', 'Toxic acid seeped across the battlefield!', 'Giftige Säure breitet sich auf dem Kampffeld aus!'),
 ('STRINGID_TM_TOXICTERRAIN_END', 'The toxic acid drained away.', 'Die giftige Säure ist versickert.'),
 ('STRINGID_TM_TOXICTERRAIN_HURT', '{B_ATK_NAME_WITH_PREFIX} is burned by the acid!', '{B_ATK_NAME_WITH_PREFIX} wird von der Säure verätzt!'),
 ('STRINGID_TM_MAGMATERRAIN_SET', 'Molten magma covered the battlefield!', 'Glühendes Magma bedeckt das Kampffeld!'),
 ('STRINGID_TM_MAGMATERRAIN_END', 'The magma cooled down.', 'Das Magma ist erkaltet.'),
 ('STRINGID_TM_MAGMATERRAIN_HEAL', '{B_ATK_NAME_WITH_PREFIX} draws power from the magma!', '{B_ATK_NAME_WITH_PREFIX} tankt Kraft aus dem Magma!'),
 ('STRINGID_TM_STORM_START', 'A fierce thunderstorm rolled in!', 'Ein heftiges Gewitter zieht auf!'),
 ('STRINGID_TM_STORM_TURN', 'The thunderstorm rages.', 'Das Gewitter tobt.'),
 ('STRINGID_TM_STORM_END', 'The thunderstorm passed.', 'Das Gewitter ist abgezogen.'),
 ('STRINGID_TM_STORM_HURT', '{B_ATK_NAME_WITH_PREFIX} is struck by lightning!', '{B_ATK_NAME_WITH_PREFIX} wird von einem Blitz getroffen!'),
 ('STRINGID_TM_AURORA_START', 'An aurora lit up the sky!', 'Ein Polarlicht erstrahlt am Himmel!'),
 ('STRINGID_TM_AURORA_TURN', 'The aurora shines softly.', 'Das Polarlicht leuchtet sanft.'),
 ('STRINGID_TM_AURORA_END', 'The aurora faded.', 'Das Polarlicht ist verblasst.'),
 ('STRINGID_TM_AURORA_HEAL', 'The aurora healed {B_ATK_NAME_WITH_PREFIX2}!', 'Das Polarlicht heilt {B_ATK_NAME_WITH_PREFIX2}!'),
 ('STRINGID_TM_ECLIPSE_START', 'An eclipse swallowed the sun!', 'Eine Finsternis verschluckt die Sonne!'),
 ('STRINGID_TM_ECLIPSE_TURN', 'The eclipse goes on.', 'Die Finsternis hält an.'),
 ('STRINGID_TM_ECLIPSE_END', 'The eclipse is over.', 'Die Finsternis ist vorüber.'),
]
ins_before(S, '    STRINGID_COUNT\n', ''.join('    %s,\n' % n for n, e, d in NEWSTR))
rep(S, '    B_MSG_TERRAIN_SET_GRASSY,\n    B_MSG_TERRAIN_END_MISTY,',
       '    B_MSG_TERRAIN_SET_GRASSY,\n    B_MSG_TERRAIN_SET_TOXIC,\n    B_MSG_TERRAIN_SET_MAGMA,\n    B_MSG_TERRAIN_END_MISTY,')
rep(S, '    B_MSG_TERRAIN_END_GRASSY,\n    B_MSG_TERRAIN_COUNT',
       '    B_MSG_TERRAIN_END_GRASSY,\n    B_MSG_TERRAIN_END_TOXIC,\n    B_MSG_TERRAIN_END_MAGMA,\n    B_MSG_TERRAIN_COUNT')
rep(S, 'B_MSG_SET_TRICK_ROOM = (B_MSG_TERRAIN_SET_GRASSY + 1),', 'B_MSG_SET_TRICK_ROOM = (B_MSG_TERRAIN_SET_MAGMA + 1),')
rep(S, '    B_MSG_STARTED_FOG,\n};', '    B_MSG_STARTED_FOG,\n    B_MSG_STARTED_TM_STORM,\n    B_MSG_STARTED_TM_AURORA,\n    B_MSG_STARTED_TM_ECLIPSE,\n};')
rep(S, '    B_MSG_STARTED_STRONG_WINDS,\n};', '    B_MSG_STARTED_STRONG_WINDS,\n    B_MSG_ABILITY_TM_STORM,\n    B_MSG_ABILITY_TM_AURORA,\n    B_MSG_ABILITY_TM_ECLIPSE,\n};')
rep(S, '    B_MSG_WEATHER_END_STRONG_WINDS,\n    B_MSG_WEATHER_END_COUNT',
       '    B_MSG_WEATHER_END_STRONG_WINDS,\n    B_MSG_WEATHER_END_TM_STORM,\n    B_MSG_WEATHER_END_TM_AURORA,\n    B_MSG_WEATHER_END_TM_ECLIPSE,\n    B_MSG_WEATHER_END_COUNT')
rep(S, '    B_MSG_WEATHER_TURN_STRONG_WINDS,\n};', '    B_MSG_WEATHER_TURN_STRONG_WINDS,\n    B_MSG_WEATHER_TURN_TM_STORM,\n    B_MSG_WEATHER_TURN_TM_AURORA,\n    B_MSG_WEATHER_TURN_TM_ECLIPSE,\n};')
rep(S, '    B_MSG_SANDSTORM,\n    B_MSG_HAIL,\n};', '    B_MSG_SANDSTORM,\n    B_MSG_HAIL,\n    B_MSG_TM_STORM,\n};')

M = 'src/battle_message.c'
ins_before(M, '    [STRINGID_PKMNGOTDAZED]', ''.join('    [%s] = COMPOUND_STRING("%s"),\n' % (n, e) for n, e, d in NEWSTR))
D = 'src/tourmaline_battle_de.c'
ins_before(D, '};\n\nconst u8 *Tourmaline_BattleString', ''.join('    [%s] = COMPOUND_STRING("%s"),\n' % (n, d) for n, e, d in NEWSTR))
rep(M, '    [B_MSG_TERRAIN_SET_GRASSY]   = STRINGID_TERRAINBECOMESGRASSY,\n    [B_MSG_SET_TRICK_ROOM]',
       '    [B_MSG_TERRAIN_SET_GRASSY]   = STRINGID_TERRAINBECOMESGRASSY,\n    [B_MSG_TERRAIN_SET_TOXIC]    = STRINGID_TM_TOXICTERRAIN_SET,\n    [B_MSG_TERRAIN_SET_MAGMA]    = STRINGID_TM_MAGMATERRAIN_SET,\n    [B_MSG_SET_TRICK_ROOM]')
rep(M, '    [B_MSG_TERRAIN_SET_GRASSY] = STRINGID_TERRAINBECOMESGRASSY,\n',
       '    [B_MSG_TERRAIN_SET_GRASSY] = STRINGID_TERRAINBECOMESGRASSY,\n    [B_MSG_TERRAIN_SET_TOXIC] = STRINGID_TM_TOXICTERRAIN_SET,\n    [B_MSG_TERRAIN_SET_MAGMA] = STRINGID_TM_MAGMATERRAIN_SET,\n')
rep(M, '    [B_MSG_TERRAIN_END_GRASSY] = STRINGID_GRASSYTERRAINENDS,\n',
       '    [B_MSG_TERRAIN_END_GRASSY] = STRINGID_GRASSYTERRAINENDS,\n    [B_MSG_TERRAIN_END_TOXIC] = STRINGID_TM_TOXICTERRAIN_END,\n    [B_MSG_TERRAIN_END_MAGMA] = STRINGID_TM_MAGMATERRAIN_END,\n')
rep(M, '    [B_MSG_TERRAIN_SET_GRASSY]   = STRINGID_ISCOVEREDWITHGRASS,\n',
       '    [B_MSG_TERRAIN_SET_GRASSY]   = STRINGID_ISCOVEREDWITHGRASS,\n    [B_MSG_TERRAIN_SET_TOXIC]    = STRINGID_TM_TOXICTERRAIN_SET,\n    [B_MSG_TERRAIN_SET_MAGMA]    = STRINGID_TM_MAGMATERRAIN_SET,\n')
rep(M, '    [B_MSG_STARTED_FOG]       = STRINGID_FOGCREPTUP, // Unused, can use for custom moves that set fog\n',
       '    [B_MSG_STARTED_FOG]       = STRINGID_FOGCREPTUP, // Unused, can use for custom moves that set fog\n'
       '    [B_MSG_STARTED_TM_STORM]  = STRINGID_TM_STORM_START,\n    [B_MSG_STARTED_TM_AURORA] = STRINGID_TM_AURORA_START,\n    [B_MSG_STARTED_TM_ECLIPSE] = STRINGID_TM_ECLIPSE_START,\n')
rep(M, '    [B_MSG_STARTED_STRONG_WINDS]   = STRINGID_MYSTERIOUSAIRCURRENT,\n',
       '    [B_MSG_STARTED_STRONG_WINDS]   = STRINGID_MYSTERIOUSAIRCURRENT,\n'
       '    [B_MSG_ABILITY_TM_STORM]       = STRINGID_TM_STORM_START,\n    [B_MSG_ABILITY_TM_AURORA]      = STRINGID_TM_AURORA_START,\n    [B_MSG_ABILITY_TM_ECLIPSE]     = STRINGID_TM_ECLIPSE_START,\n')
rep(M, '    [B_MSG_WEATHER_END_STRONG_WINDS]               = STRINGID_STRONGWINDSDISSIPATED,\n',
       '    [B_MSG_WEATHER_END_STRONG_WINDS]               = STRINGID_STRONGWINDSDISSIPATED,\n'
       '    [B_MSG_WEATHER_END_TM_STORM]                   = STRINGID_TM_STORM_END,\n    [B_MSG_WEATHER_END_TM_AURORA]                  = STRINGID_TM_AURORA_END,\n    [B_MSG_WEATHER_END_TM_ECLIPSE]                 = STRINGID_TM_ECLIPSE_END,\n')
rep(M, '    [B_MSG_WEATHER_TURN_STRONG_WINDS] = STRINGID_MYSTERIOUSAIRCURRENTBLOWSON,\n',
       '    [B_MSG_WEATHER_TURN_STRONG_WINDS] = STRINGID_MYSTERIOUSAIRCURRENTBLOWSON,\n'
       '    [B_MSG_WEATHER_TURN_TM_STORM]     = STRINGID_TM_STORM_TURN,\n    [B_MSG_WEATHER_TURN_TM_AURORA]    = STRINGID_TM_AURORA_TURN,\n    [B_MSG_WEATHER_TURN_TM_ECLIPSE]   = STRINGID_TM_ECLIPSE_TURN,\n')
rep(M, '    [B_MSG_HAIL]      = STRINGID_PKMNPELTEDBYHAIL\n', '    [B_MSG_HAIL]      = STRINGID_PKMNPELTEDBYHAIL,\n    [B_MSG_TM_STORM]  = STRINGID_TM_STORM_HURT,\n')

# ---------- info tables ----------
U = 'src/battle_util.c'
rep(U, '''        .startMessage = B_MSG_TERRAIN_SET_PSYCHIC,
        .endMessage = B_MSG_TERRAIN_END_PSYCHIC,
    },
''', '''        .startMessage = B_MSG_TERRAIN_SET_PSYCHIC,
        .endMessage = B_MSG_TERRAIN_END_PSYCHIC,
    },

    [B_TERRAIN_TOXIC] = { // Tourmaline
        .type = TYPE_POISON,
        .secretPowerAnimation = gBattleAnimMove_Sludge,
        .secretPowerEffect = MOVE_EFFECT_POISON,
        .naturePowerMove = MOVE_SLUDGE_BOMB,
        .battleBackground = BG_TOXIC_TERRAIN,
        .seedStat = STAT_DEF,
        .seedHoldEffect = 15,
        .startMessage = B_MSG_TERRAIN_SET_TOXIC,
        .endMessage = B_MSG_TERRAIN_END_TOXIC,
    },

    [B_TERRAIN_MAGMA] = { // Tourmaline
        .type = TYPE_FIRE,
        .secretPowerAnimation = gBattleAnimMove_Ember,
        .secretPowerEffect = MOVE_EFFECT_BURN,
        .naturePowerMove = MOVE_FLAMETHROWER,
        .battleBackground = BG_MAGMA_TERRAIN,
        .seedStat = STAT_SPDEF,
        .seedHoldEffect = 15,
        .startMessage = B_MSG_TERRAIN_SET_MAGMA,
        .endMessage = B_MSG_TERRAIN_END_MAGMA,
    },
''')
rep(U, '''        .animation = B_ANIM_STRONG_WINDS,
        .type = BATTLE_WEATHER_STRONG_WINDS,
    },
''', '''        .animation = B_ANIM_STRONG_WINDS,
        .type = BATTLE_WEATHER_STRONG_WINDS,
    },
    [BATTLE_WEATHER_TM_THUNDERSTORM] = // Tourmaline
    {
        .flag = B_WEATHER_TM_THUNDERSTORM,
        .rock = HOLD_EFFECT_DAMP_ROCK,
        .abilityStartMessage = B_MSG_ABILITY_TM_STORM,
        .moveStartMessage = B_MSG_STARTED_TM_STORM,
        .endMessage = B_MSG_WEATHER_END_TM_STORM,
        .continuesMessage = B_MSG_WEATHER_TURN_TM_STORM,
        .animation = B_ANIM_TM_THUNDERSTORM,
        .type = BATTLE_WEATHER_TM_THUNDERSTORM,
    },
    [BATTLE_WEATHER_TM_AURORA] = // Tourmaline
    {
        .flag = B_WEATHER_TM_AURORA,
        .rock = HOLD_EFFECT_ICY_ROCK,
        .abilityStartMessage = B_MSG_ABILITY_TM_AURORA,
        .moveStartMessage = B_MSG_STARTED_TM_AURORA,
        .endMessage = B_MSG_WEATHER_END_TM_AURORA,
        .continuesMessage = B_MSG_WEATHER_TURN_TM_AURORA,
        .animation = B_ANIM_TM_AURORA,
        .type = BATTLE_WEATHER_TM_AURORA,
    },
    [BATTLE_WEATHER_TM_ECLIPSE] = // Tourmaline
    {
        .flag = B_WEATHER_TM_ECLIPSE,
        .rock = HOLD_EFFECT_SMOOTH_ROCK,
        .abilityStartMessage = B_MSG_ABILITY_TM_ECLIPSE,
        .moveStartMessage = B_MSG_STARTED_TM_ECLIPSE,
        .endMessage = B_MSG_WEATHER_END_TM_ECLIPSE,
        .continuesMessage = B_MSG_WEATHER_TURN_TM_ECLIPSE,
        .animation = B_ANIM_TM_ECLIPSE,
        .type = BATTLE_WEATHER_TM_ECLIPSE,
    },
''')

# setter abilities on switch-in
rep(U, '''            if (TryChangeBattleTerrain(battler, B_TERRAIN_PSYCHIC))
            {
                BattleScriptCall(BattleScript_PsychicSurgeActivates);
                effect++;
            }
            break;
''', '''            if (TryChangeBattleTerrain(battler, B_TERRAIN_PSYCHIC))
            {
                BattleScriptCall(BattleScript_PsychicSurgeActivates);
                effect++;
            }
            break;
        case ABILITY_TOXIC_SURGE: // Tourmaline
        case ABILITY_MAGMA_SURGE:
            if (!shouldAbilityTrigger)
                break;
            if (TryChangeBattleTerrain(battler, gLastUsedAbility == ABILITY_TOXIC_SURGE ? B_TERRAIN_TOXIC : B_TERRAIN_MAGMA))
            {
                BattleScriptCall(BattleScript_TmTerrainSurgeActivates);
                effect++;
            }
            break;
        case ABILITY_STORM_BRINGER: // Tourmaline
            if (shouldAbilityTrigger && TryChangeWeatherWithAbility(battler, BATTLE_WEATHER_TM_THUNDERSTORM, gLastUsedAbility))
                effect++;
            break;
        case ABILITY_AURORA_GLOW:
            if (shouldAbilityTrigger && TryChangeWeatherWithAbility(battler, BATTLE_WEATHER_TM_AURORA, gLastUsedAbility))
                effect++;
            break;
        case ABILITY_ECLIPSE_CALL:
            if (shouldAbilityTrigger && TryChangeWeatherWithAbility(battler, BATTLE_WEATHER_TM_ECLIPSE, gLastUsedAbility))
                effect++;
            break;
''')

# Forecast: Castform changes its type in the new weathers
rep(U, '''                gBattleMons[battler].volatiles.weatherAbilityDone = TRUE;
                BattleScriptCall(BattleScript_BattlerFormChangeWithString);
                effect++;
            }
            break;
        }
''', '''                gBattleMons[battler].volatiles.weatherAbilityDone = TRUE;
                BattleScriptCall(BattleScript_BattlerFormChangeWithString);
                effect++;
            }
            if (gLastUsedAbility == ABILITY_FORECAST && !effect) // Tourmaline
            {
                enum Type fcType = TYPE_NORMAL;
                if (battlerWeatherAffected && (weather & B_WEATHER_TM_THUNDERSTORM))
                    fcType = TYPE_ELECTRIC;
                else if (battlerWeatherAffected && (weather & B_WEATHER_TM_AURORA))
                    fcType = TYPE_FAIRY;
                else if (battlerWeatherAffected && (weather & B_WEATHER_TM_ECLIPSE))
                    fcType = TYPE_GHOST;
                if (gBattleMons[battler].species == SPECIES_CASTFORM_NORMAL
                 && (gBattleMons[battler].types[0] != fcType || gBattleMons[battler].types[1] != fcType))
                {
                    SET_BATTLER_TYPE(battler, fcType);
                    PREPARE_TYPE_BUFFER(gBattleTextBuff1, fcType);
                    gBattleScripting.battler = battler;
                    BattleScriptCall(BattleScript_MimicryActivates);
                    effect++;
                }
            }
            break;
        }
''')

# damage: weather power
rep(U, '''        return (ctx->moveType == TYPE_FIRE) ? UQ_4_12(0.5) : UQ_4_12(1.5);
    }

    return UQ_4_12(1.0);
}
''', '''        return (ctx->moveType == TYPE_FIRE) ? UQ_4_12(0.5) : UQ_4_12(1.5);
    }

    // Tourmaline weathers
    if (attackerWeather & B_WEATHER_TM_THUNDERSTORM && ctx->moveType == TYPE_ELECTRIC)
        return UQ_4_12(1.3);
    if (attackerWeather & B_WEATHER_TM_AURORA && (ctx->moveType == TYPE_FAIRY || ctx->moveType == TYPE_PSYCHIC))
        return UQ_4_12(1.3);
    if (attackerWeather & B_WEATHER_TM_ECLIPSE && (ctx->moveType == TYPE_GHOST || ctx->moveType == TYPE_DARK))
        return UQ_4_12(1.3);

    return UQ_4_12(1.0);
}
''')
# damage: terrain power
rep(U, '''    if (IsPsychicTerrainAffected(battlerAtk, ctx->abilities[battlerAtk], ctx->holdEffects[battlerAtk], ctx->terrain) && moveType == TYPE_PSYCHIC)
        modifier = uq4_12_multiply(modifier, (B_TERRAIN_TYPE_BOOST >= GEN_8 ? UQ_4_12(1.3) : UQ_4_12(1.5)));
''', '''    if (IsPsychicTerrainAffected(battlerAtk, ctx->abilities[battlerAtk], ctx->holdEffects[battlerAtk], ctx->terrain) && moveType == TYPE_PSYCHIC)
        modifier = uq4_12_multiply(modifier, (B_TERRAIN_TYPE_BOOST >= GEN_8 ? UQ_4_12(1.3) : UQ_4_12(1.5)));
    // Tourmaline terrains
    if (IsBattlerTerrainAffected(battlerAtk, ctx->abilities[battlerAtk], ctx->holdEffects[battlerAtk], B_TERRAIN_TOXIC, ctx->terrain) && moveType == TYPE_POISON)
        modifier = uq4_12_multiply(modifier, UQ_4_12(1.3));
    if (IsBattlerTerrainAffected(battlerAtk, ctx->abilities[battlerAtk], ctx->holdEffects[battlerAtk], B_TERRAIN_MAGMA, ctx->terrain) && moveType == TYPE_FIRE)
        modifier = uq4_12_multiply(modifier, UQ_4_12(1.3));
    if (IsBattlerTerrainAffected(battlerDef, ctx->abilities[battlerDef], ctx->holdEffects[battlerDef], B_TERRAIN_MAGMA, ctx->terrain) && moveType == TYPE_WATER)
        modifier = uq4_12_multiply(modifier, UQ_4_12(0.5));
''')
# defense in weathers
rep(U, '''    if (attackerWeather  & B_WEATHER_SNOW
	 && IS_BATTLER_OF_TYPE(battlerDef, TYPE_ICE)
	 && usesDefStat)
        modifier = uq4_12_multiply_half_down(modifier, UQ_4_12(1.5));
''', '''    if (attackerWeather  & B_WEATHER_SNOW
	 && IS_BATTLER_OF_TYPE(battlerDef, TYPE_ICE)
	 && usesDefStat)
        modifier = uq4_12_multiply_half_down(modifier, UQ_4_12(1.5));
    // Tourmaline: Eclipse raises Defense of Ghost and Dark types, Aurora raises Sp. Def of Fairy types
    if (attackerWeather & B_WEATHER_TM_ECLIPSE && usesDefStat && IS_BATTLER_ANY_TYPE(battlerDef, TYPE_GHOST, TYPE_DARK))
        modifier = uq4_12_multiply_half_down(modifier, UQ_4_12(1.5));
    if (attackerWeather & B_WEATHER_TM_AURORA && !usesDefStat && IS_BATTLER_OF_TYPE(battlerDef, TYPE_FAIRY))
        modifier = uq4_12_multiply_half_down(modifier, UQ_4_12(1.5));
''')
# accuracy in eclipse
rep(U, '''    if (weather & B_WEATHER_FOG)
        calc = (calc * 60) / 100; // modified by 3/5
''', '''    if (weather & B_WEATHER_FOG)
        calc = (calc * 60) / 100; // modified by 3/5

    // Tourmaline: in an Eclipse only Ghost and Dark moves keep their full accuracy
    if (weather & B_WEATHER_TM_ECLIPSE && GetBattleMoveType(cv->move) != TYPE_GHOST && GetBattleMoveType(cv->move) != TYPE_DARK)
        calc = (calc * 85) / 100;
''')
# no freezing in magma terrain
rep(U, '''        else if (IS_BATTLER_OF_TYPE(battlerDef, TYPE_ICE) || IsBattlerWeatherAffected(GetBattlerHoldEffect(battlerDef), GetWeather(), B_WEATHER_SUN))
        {
            battleScript = BattleScript_DoesntAffectScripting;
        }''', '''        else if (IS_BATTLER_OF_TYPE(battlerDef, TYPE_ICE) || IsBattlerWeatherAffected(GetBattlerHoldEffect(battlerDef), GetWeather(), B_WEATHER_SUN)
              || gFieldTimers.terrain == B_TERRAIN_MAGMA) // Tourmaline
        {
            battleScript = BattleScript_DoesntAffectScripting;
        }''')

BM = 'src/battle_main.c'
rep(BM, '''    // other abilities
    if (ability == ABILITY_QUICK_FEET''', '''    // Tourmaline: Electric types are faster in a thunderstorm
    if (weather & B_WEATHER_TM_THUNDERSTORM && IS_BATTLER_OF_TYPE(battler, TYPE_ELECTRIC))
        speed = (speed * 150) / 100;

    // other abilities
    if (ability == ABILITY_QUICK_FEET''')
rep(BM, '''            else if (weather & B_WEATHER_ICY_ANY)
                return TYPE_ICE;
''', '''            else if (weather & B_WEATHER_ICY_ANY)
                return TYPE_ICE;
            else if (weather & B_WEATHER_TM_THUNDERSTORM)
                return TYPE_ELECTRIC;
            else if (weather & B_WEATHER_TM_AURORA)
                return TYPE_FAIRY;
            else if (weather & B_WEATHER_TM_ECLIPSE)
                return TYPE_GHOST;
''')

# ---------- end of turn ----------
E = 'src/battle_end_turn.c'
rep(E, '''    case BATTLE_WEATHER_NONE:
    case BATTLE_WEATHER_COUNT:
        break;
    }

    return effect;''', '''    case BATTLE_WEATHER_TM_THUNDERSTORM: // Tourmaline
        if (!IS_BATTLER_ANY_TYPE(battler, TYPE_ELECTRIC, TYPE_GROUND, TYPE_STEEL)
         && ability != ABILITY_OVERCOAT
         && ability != ABILITY_LIGHTNING_ROD
         && ability != ABILITY_VOLT_ABSORB
         && ability != ABILITY_MOTOR_DRIVE
         && gBattleMons[battler].volatiles.semiInvulnerable != STATE_UNDERGROUND
         && gBattleMons[battler].volatiles.semiInvulnerable != STATE_UNDERWATER
         && cv->holdEffects[battler] != HOLD_EFFECT_SAFETY_GOGGLES
         && !IsAbilityAndRecord(battler, ability, ABILITY_MAGIC_GUARD))
        {
            SetPassiveDamageAmount(battler, GetNonDynamaxMaxHP(battler) / 16);
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_TM_STORM;
            BattleScriptCall(BattleScript_DamagingWeather);
            effect = TRUE;
        }
        break;
    case BATTLE_WEATHER_TM_AURORA: // Tourmaline
        if (!IsBattlerAtMaxHp(battler)
         && !gBattleMons[battler].volatiles.healBlockTimer
         && !IsSemiInvulnerable(battler, CHECK_ALL))
        {
            SetHealAmount(battler, GetNonDynamaxMaxHP(battler) / 16);
            BattleScriptCall(BattleScript_TmAuroraHeals);
            effect = TRUE;
        }
        break;
    case BATTLE_WEATHER_TM_ECLIPSE:
        break;
    case BATTLE_WEATHER_NONE:
    case BATTLE_WEATHER_COUNT:
        break;
    }

    return effect;''')
rep(E, '''            SetHealAmount(battler, GetNonDynamaxMaxHP(battler) / 16);
            BattleScriptCall(BattleScript_GrassyTerrainHeals);
            effect = TRUE;
        }
''', '''            SetHealAmount(battler, GetNonDynamaxMaxHP(battler) / 16);
            BattleScriptCall(BattleScript_GrassyTerrainHeals);
            effect = TRUE;
        }
        else if (gFieldTimers.terrain == B_TERRAIN_TOXIC // Tourmaline
         && !IS_BATTLER_ANY_TYPE(battler, TYPE_POISON, TYPE_STEEL)
         && !IsSemiInvulnerable(battler, CHECK_ALL)
         && IsBattlerGrounded(battler, cv->abilities[battler], cv->holdEffects[battler])
         && !IsAbilityAndRecord(battler, cv->abilities[battler], ABILITY_MAGIC_GUARD))
        {
            SetPassiveDamageAmount(battler, GetNonDynamaxMaxHP(battler) / 12);
            BattleScriptCall(BattleScript_TmToxicTerrainHurts);
            effect = TRUE;
        }
        else if (gFieldTimers.terrain == B_TERRAIN_MAGMA // Tourmaline
         && IS_BATTLER_OF_TYPE(battler, TYPE_FIRE)
         && !IsBattlerAtMaxHp(battler)
         && !gBattleMons[battler].volatiles.healBlockTimer
         && !IsSemiInvulnerable(battler, CHECK_ALL)
         && IsBattlerGrounded(battler, cv->abilities[battler], cv->holdEffects[battler]))
        {
            SetHealAmount(battler, GetNonDynamaxMaxHP(battler) / 16);
            BattleScriptCall(BattleScript_TmMagmaTerrainHeals);
            effect = TRUE;
        }
''')

# ---------- battle scripts ----------
BS = 'data/battle_scripts_1.s'
ins_after(BS, '''BattleScript_PsychicSurgeActivates::
	pause B_WAIT_TIME_SHORT
	call BattleScript_AbilityPopUp
	printstring STRINGID_TERRAINBECOMESPSYCHIC
	waitmessage B_WAIT_TIME_LONG
	playanimation BS_SCRIPTING, B_ANIM_RESTORE_BG
	call BattleScript_ActivateTerrainEffects
	return
''', '''
BattleScript_TmTerrainSurgeActivates::
	pause B_WAIT_TIME_SHORT
	call BattleScript_AbilityPopUp
	printfromtable gTerrainStringIds
	waitmessage B_WAIT_TIME_LONG
	playanimation BS_SCRIPTING, B_ANIM_RESTORE_BG
	call BattleScript_ActivateTerrainEffects
	return

BattleScript_TmToxicTerrainHurts::
	printstring STRINGID_TM_TOXICTERRAIN_HURT
	waitmessage B_WAIT_TIME_LONG
	effectivenesssound
	hitanimation BS_ATTACKER
	goto BattleScript_DoTurnDmg

BattleScript_TmMagmaTerrainHeals::
	playanimation BS_ATTACKER, B_ANIM_SIMPLE_HEAL
	printstring STRINGID_TM_MAGMATERRAIN_HEAL
	waitmessage B_WAIT_TIME_LONG
	healthbarupdate BS_ATTACKER
	datahpupdate BS_ATTACKER, ASSURANCE_DOUBLE
	return

BattleScript_TmAuroraHeals::
	playanimation BS_ATTACKER, B_ANIM_SIMPLE_HEAL
	printstring STRINGID_TM_AURORA_HEAL
	waitmessage B_WAIT_TIME_LONG
	healthbarupdate BS_ATTACKER
	datahpupdate BS_ATTACKER, ASSURANCE_DOUBLE
	return
''')
BSH = 'include/battle_scripts.h'
ins_after(BSH, 'extern const u8 BattleScript_MoveUsedPsychicTerrainPrevents[];\n',
    'extern const u8 BattleScript_TmTerrainSurgeActivates[];\nextern const u8 BattleScript_TmToxicTerrainHurts[];\n'
    'extern const u8 BattleScript_TmMagmaTerrainHeals[];\nextern const u8 BattleScript_TmAuroraHeals[];\n')

# ---------- animations ----------
AS = 'data/battle_anim_scripts.s'
ins_before(AS, 'gBattleAnimGeneral_ProtectedItself::\n', '''gBattleAnimGeneral_TmThunderstorm::
	playsewithpan SE_M_RAIN_DANCE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_BlendBattleAnimPal, 10, (F_PAL_BG | F_PAL_BATTLERS_2), 2, 0, 7, RGB(3, 3, 9)
	waitforvisualfinish
	createvisualtask AnimTask_CreateRaindrops, 2, 0, 3, 60
	delay 18
	invert_screen_color scenery=1 | 2 | 4
	playsewithpan SE_M_THUNDER_WAVE, SOUND_PAN_TARGET
	delay 2
	invert_screen_color scenery=1 | 2 | 4
	delay 22
	invert_screen_color scenery=1 | 2 | 4
	playsewithpan SE_M_THUNDER_WAVE, SOUND_PAN_ATTACKER
	delay 2
	invert_screen_color scenery=1 | 2 | 4
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, (F_PAL_BG | F_PAL_BATTLERS_2), 2, 7, 0, RGB(3, 3, 9)
	waitforvisualfinish
	end

gBattleAnimGeneral_TmAurora::
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 3, 0, 9, RGB(6, 31, 18)
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 3, 9, 0, RGB(6, 31, 18)
	waitforvisualfinish
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 3, 0, 9, RGB(26, 10, 31)
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 3, 9, 0, RGB(26, 10, 31)
	waitforvisualfinish
	end

gBattleAnimGeneral_TmEclipse::
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_BlendBattleAnimPal, 10, (F_PAL_BG | F_PAL_BATTLERS_2), 4, 0, 13, RGB(2, 0, 6)
	waitforvisualfinish
	delay 20
	createvisualtask AnimTask_BlendBattleAnimPal, 10, (F_PAL_BG | F_PAL_BATTLERS_2), 4, 13, 0, RGB(2, 0, 6)
	waitforvisualfinish
	end

''')
BA = 'src/battle_anim.c'
rep(BA, '    [B_ANIM_TM_RAID_AURA]           = gBattleAnimGeneral_TourmalineRaidAura,\n',
        '    [B_ANIM_TM_RAID_AURA]           = gBattleAnimGeneral_TourmalineRaidAura,\n'
        '    [B_ANIM_TM_THUNDERSTORM]        = gBattleAnimGeneral_TmThunderstorm,\n'
        '    [B_ANIM_TM_AURORA]              = gBattleAnimGeneral_TmAurora,\n'
        '    [B_ANIM_TM_ECLIPSE]             = gBattleAnimGeneral_TmEclipse,\n')
ins_after('include/battle_anim_scripts.h', 'extern const u8 gBattleAnimGeneral_TourmalineRaidAura[];\n',
    'extern const u8 gBattleAnimGeneral_TmThunderstorm[];\nextern const u8 gBattleAnimGeneral_TmAurora[];\nextern const u8 gBattleAnimGeneral_TmEclipse[];\n')

# backgrounds
G = 'src/graphics.c'
s = rd(G)
i = s.index('backgrounds/psychic_terrain.bin", ".smolTM");\n')
j = s.index('#endif\n', i) + len('#endif\n')
s = s[:j] + '''
// Tourmaline terrains
const u32 gBattleAnimBgImage_ToxicTerrain[] = INCGFX_U32("graphics/battle_anims/backgrounds/toxic_terrain.png", ".4bpp.smol");
const u16 gBattleAnimBgPalette_ToxicTerrain[] = INCGFX_U16("graphics/battle_anims/backgrounds/toxic_terrain.pal", ".gbapal");
const u32 gBattleAnimBgTilemap_ToxicTerrain[] = INCGFX_U32("graphics/battle_anims/backgrounds/toxic_terrain.bin", ".smolTM");
const u32 gBattleAnimBgImage_MagmaTerrain[] = INCGFX_U32("graphics/battle_anims/backgrounds/magma_terrain.png", ".4bpp.smol");
const u16 gBattleAnimBgPalette_MagmaTerrain[] = INCGFX_U16("graphics/battle_anims/backgrounds/magma_terrain.pal", ".gbapal");
const u32 gBattleAnimBgTilemap_MagmaTerrain[] = INCGFX_U32("graphics/battle_anims/backgrounds/magma_terrain.bin", ".smolTM");
''' + s[j:]
wr(G, s)
ins_after('include/graphics.h', 'extern const u32 gBattleAnimBgTilemap_PsychicTerrain[];\n',
    'extern const u32 gBattleAnimBgImage_ToxicTerrain[];\nextern const u16 gBattleAnimBgPalette_ToxicTerrain[];\nextern const u32 gBattleAnimBgTilemap_ToxicTerrain[];\n'
    'extern const u32 gBattleAnimBgImage_MagmaTerrain[];\nextern const u16 gBattleAnimBgPalette_MagmaTerrain[];\nextern const u32 gBattleAnimBgTilemap_MagmaTerrain[];\n')
ins_after('src/data/battle_anim.h', '    [BG_PSYCHIC_TERRAIN]           = {gBattleAnimBgImage_PsychicTerrain,          gBattleAnimBgPalette_PsychicTerrain,          gBattleAnimBgTilemap_PsychicTerrain},\n',
    '    [BG_TOXIC_TERRAIN]             = {gBattleAnimBgImage_ToxicTerrain,            gBattleAnimBgPalette_ToxicTerrain,            gBattleAnimBgTilemap_ToxicTerrain},\n'
    '    [BG_MAGMA_TERRAIN]             = {gBattleAnimBgImage_MagmaTerrain,            gBattleAnimBgPalette_MagmaTerrain,            gBattleAnimBgTilemap_MagmaTerrain},\n')
ins_after('src/pokemon_sprite_visualizer.c', '    [BG_PSYCHIC_TERRAIN]           = _("Psychic Terrain"),\n',
    '    [BG_TOXIC_TERRAIN]             = _("Toxic Terrain"),\n    [BG_MAGMA_TERRAIN]             = _("Magma Terrain"),\n')

# ---------- battle info ----------
ins_after('include/constants/battle_info.h', '    INFO_PSYCHIC_TERRAIN,\n',
    '    INFO_TOXIC_TERRAIN,\n    INFO_MAGMA_TERRAIN,\n    INFO_TM_THUNDERSTORM,\n    INFO_TM_AURORA,\n    INFO_TM_ECLIPSE,\n')
I = 'src/battle_info.c'
ins_before(I, '    [INFO_THROAT_CHOP] =\n', '''    [INFO_TOXIC_TERRAIN] =
    {
        COMPOUND_STRING("Toxic Terrain"),
        COMPOUND_STRING("Grounded Pokémon that are not Poison or Steel types lose 1/12 of their HP each turn. Poison-type moves get 30% stronger.")
    },
    [INFO_MAGMA_TERRAIN] =
    {
        COMPOUND_STRING("Magma Terrain"),
        COMPOUND_STRING("Fire-type moves get 30% stronger and Water-type moves are halved. Grounded Fire types heal each turn and nobody can be frozen.")
    },
    [INFO_TM_THUNDERSTORM] =
    {
        COMPOUND_STRING("Thunderstorm"),
        COMPOUND_STRING("Electric-type moves get 30% stronger and Electric types are faster. Pokémon that are not Electric, Ground or Steel types lose 1/16 of their HP each turn.")
    },
    [INFO_TM_AURORA] =
    {
        COMPOUND_STRING("Aurora"),
        COMPOUND_STRING("Fairy- and Psychic-type moves get 30% stronger. Every Pokémon heals 1/16 of its HP each turn and Fairy types get a higher Sp. Def.")
    },
    [INFO_TM_ECLIPSE] =
    {
        COMPOUND_STRING("Eclipse"),
        COMPOUND_STRING("Ghost- and Dark-type moves get 30% stronger, Ghost and Dark types get a higher Defense, and other moves are less accurate.")
    },
''')
rep(I, '    case BATTLE_WEATHER_STRONG_WINDS:  return INFO_STRONG_WINDS;\n',
       '    case BATTLE_WEATHER_STRONG_WINDS:  return INFO_STRONG_WINDS;\n'
       '    case BATTLE_WEATHER_TM_THUNDERSTORM: return INFO_TM_THUNDERSTORM;\n'
       '    case BATTLE_WEATHER_TM_AURORA:     return INFO_TM_AURORA;\n'
       '    case BATTLE_WEATHER_TM_ECLIPSE:    return INFO_TM_ECLIPSE;\n')
rep(I, '    case B_TERRAIN_PSYCHIC:  return INFO_PSYCHIC_TERRAIN;\n',
       '    case B_TERRAIN_PSYCHIC:  return INFO_PSYCHIC_TERRAIN;\n    case B_TERRAIN_TOXIC:    return INFO_TOXIC_TERRAIN;\n    case B_TERRAIN_MAGMA:    return INFO_MAGMA_TERRAIN;\n')

# ---------- abilities: data and German text ----------
NEWAB = [
 ('ABILITY_TOXIC_SURGE', 'Toxic Surge', 'Makes the field toxic.', 'Giftquell', 'Erzeugt bei Kampfantritt ein Giftfeld.'),
 ('ABILITY_MAGMA_SURGE', 'Magma Surge', 'Covers the field in magma.', 'Glutquell', 'Erzeugt bei Kampfantritt ein Glutfeld.'),
 ('ABILITY_STORM_BRINGER', 'Storm Bringer', 'Summons a thunderstorm.', 'Sturmbringer', 'Ruft bei Kampfantritt ein Gewitter herbei.'),
 ('ABILITY_AURORA_GLOW', 'Aurora Glow', 'Summons an aurora.', 'Polarschein', 'Lässt bei Kampfantritt ein Polarlicht erstrahlen.'),
 ('ABILITY_ECLIPSE_CALL', 'Eclipse Call', 'Summons an eclipse.', 'Schattenruf', 'Ruft bei Kampfantritt eine Finsternis herbei.'),
]
ins_before('src/data/abilities.h', '    [ABILITY_MISTY_SURGE] =\n', ''.join(
    '    [%s] =\n    {\n        .name = _("%s"),\n        .description = COMPOUND_STRING("%s"),\n        .aiRating = 8,\n    },\n\n' % (k, n, d) for k, n, d, gn, gd in NEWAB))
ins_after('src/tourmaline_names_de.c', '    [ABILITY_PSYCHIC_SURGE] = COMPOUND_STRING("Psycho-Erzeuger"),\n',
    ''.join('    [%s] = COMPOUND_STRING("%s"),\n' % (k, gn) for k, n, d, gn, gd in NEWAB))
ins_before('src/tourmaline_descs_de.c', '    [ABILITY_PSYCHIC_SURGE] = COMPOUND_STRING(\n',
    ''.join('    [%s] = COMPOUND_STRING(\n        "{FONT_NARROWER}%s"),\n' % (k, gd) for k, n, d, gn, gd in NEWAB))

print('patched fields and weathers')
