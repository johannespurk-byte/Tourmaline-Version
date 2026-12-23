# Tourmaline: 12 moves for the new terrains and weathers, and who learns them.
import re, sys
ROOT = '/home/wargun/Tourmaline-Version/'
def rd(p): return open(ROOT + p, encoding='utf-8').read()
def wr(p, s): open(ROOT + p, 'w', encoding='utf-8').write(s)
def rep(p, old, new, count=1):
    s = rd(p)
    n = s.count(old)
    if n != count:
        sys.exit('ANCHOR %s x%d (want %d): %r' % (p, n, count, old[:90]))
    wr(p, s.replace(old, new))
def ins_after(p, a, t): rep(p, a, a + t)
def ins_before(p, a, t): rep(p, a, t + a)

if 'MOVE_STORM_CALL' in rd('include/constants/moves.h'):
    sys.exit('already patched')

# ---------- move effects that set the new fields ----------
SE = 'include/constants/battle_set_effect.h'
ins_after(SE, '    MOVE_EFFECT_DAZE, // Tourmaline\n',
    '    MOVE_EFFECT_TM_TOXIC_TERRAIN, // Tourmaline fields\n    MOVE_EFFECT_TM_MAGMA_TERRAIN,\n'
    '    MOVE_EFFECT_TM_THUNDERSTORM,\n    MOVE_EFFECT_TM_AURORA,\n    MOVE_EFFECT_TM_ECLIPSE,\n')
C = 'src/battle_set_effect.c'
rep(C, '''    case MOVE_EFFECT_SNOW:
        weather = BATTLE_WEATHER_SNOW;
        break;
''', '''    case MOVE_EFFECT_SNOW:
        weather = BATTLE_WEATHER_SNOW;
        break;
    case MOVE_EFFECT_TM_THUNDERSTORM: // Tourmaline
        weather = BATTLE_WEATHER_TM_THUNDERSTORM;
        break;
    case MOVE_EFFECT_TM_AURORA:
        weather = BATTLE_WEATHER_TM_AURORA;
        break;
    case MOVE_EFFECT_TM_ECLIPSE:
        weather = BATTLE_WEATHER_TM_ECLIPSE;
        break;
''')
rep(C, '''    case MOVE_EFFECT_PSYCHIC_TERRAIN:
        terrain = B_TERRAIN_PSYCHIC;
        break;
''', '''    case MOVE_EFFECT_PSYCHIC_TERRAIN:
        terrain = B_TERRAIN_PSYCHIC;
        break;
    case MOVE_EFFECT_TM_TOXIC_TERRAIN: // Tourmaline
        terrain = B_TERRAIN_TOXIC;
        break;
    case MOVE_EFFECT_TM_MAGMA_TERRAIN:
        terrain = B_TERRAIN_MAGMA;
        break;
''')
ins_after(C, '    [MOVE_EFFECT_PSYCHIC_TERRAIN] = HandleSetEffectTerrain,\n',
    '    [MOVE_EFFECT_TM_TOXIC_TERRAIN] = HandleSetEffectTerrain,\n    [MOVE_EFFECT_TM_MAGMA_TERRAIN] = HandleSetEffectTerrain,\n'
    '    [MOVE_EFFECT_TM_THUNDERSTORM] = HandleSetEffectWeather,\n    [MOVE_EFFECT_TM_AURORA] = HandleSetEffectWeather,\n    [MOVE_EFFECT_TM_ECLIPSE] = HandleSetEffectWeather,\n')
ins_after(C, '    case MOVE_EFFECT_PSYCHIC_TERRAIN:\n    case MOVE_EFFECT_DEFOG:\n',
    '    case MOVE_EFFECT_TM_TOXIC_TERRAIN:\n    case MOVE_EFFECT_TM_MAGMA_TERRAIN:\n    case MOVE_EFFECT_TM_THUNDERSTORM:\n    case MOVE_EFFECT_TM_AURORA:\n    case MOVE_EFFECT_TM_ECLIPSE:\n')

# ---------- the moves ----------
# key, en name, en desc (2 lines), de name, de desc (2 lines), type, cat, power, acc, pp, extra fields, anim
MOVES = [
 ('STORM_CALL', 'Storm Call', ('Calls a thunderstorm that', 'lasts for 5 turns.'), 'Sturmruf', ('Ruft ein Gewitter herbei, das', '5 Runden lang tobt.'),
  'ELECTRIC', 'STATUS', 0, 0, 5, 'weather:BATTLE_WEATHER_TM_THUNDERSTORM:MOVE_EFFECT_TM_THUNDERSTORM', 'gBattleAnimMove_TmStormCall'),
 ('STORM_STRIKE', 'Storm Strike', ('Lightning from the clouds.', 'Stronger in a thunderstorm.'), 'Gewitterschlag', ('Ein Blitz aus den Wolken. Im', 'Gewitter stärker.'),
  'ELECTRIC', 'SPECIAL', 80, 100, 15, 'chance:MOVE_EFFECT_PARALYSIS:10', 'gBattleAnimMove_Thunderbolt'),
 ('SKY_LIGHT', 'Sky Light', ('Makes an aurora shine for', '5 turns.'), 'Himmelslicht', ('Lässt 5 Runden lang ein', 'Polarlicht erstrahlen.'),
  'FAIRY', 'STATUS', 0, 0, 5, 'weather:BATTLE_WEATHER_TM_AURORA:MOVE_EFFECT_TM_AURORA', 'gBattleAnimMove_TmSkyLight'),
 ('AURORA_RAY', 'Aurora Ray', ('A ray of polar light. May', 'lower Sp. Atk. Aurora boost.'), 'Nordlichtstrahl', ('Strahl aus Polarlicht. Senkt evtl.', 'Sp.-Ang. Im Polarlicht stärker.'),
  'FAIRY', 'SPECIAL', 80, 100, 15, 'chance:MOVE_EFFECT_STAT_MINUS:20:spAtk', 'gBattleAnimMove_AuroraBeam'),
 ('DARKEN', 'Darken', ('Covers the sun with an', 'eclipse for 5 turns.'), 'Verfinsterung', ('Verdeckt die Sonne 5 Runden', 'lang mit einer Finsternis.'),
  'GHOST', 'STATUS', 0, 0, 5, 'weather:BATTLE_WEATHER_TM_ECLIPSE:MOVE_EFFECT_TM_ECLIPSE', 'gBattleAnimMove_TmDarken'),
 ('SHADOW_CORONA', 'Shadow Corona', ('A dark corona burns the foe.', 'Stronger in an eclipse.'), 'Schattenkorona', ('Eine dunkle Korona brennt. In', 'der Finsternis stärker.'),
  'GHOST', 'SPECIAL', 85, 100, 10, 'chance:MOVE_EFFECT_STAT_MINUS:20:spDef', 'gBattleAnimMove_ShadowBall'),
 ('TOXIC_TERRAIN', 'Toxic Terrain', ('Floods the field with toxic', 'acid for 5 turns.'), 'Giftfeld', ('Flutet das Feld 5 Runden', 'lang mit giftiger Säure.'),
  'POISON', 'STATUS', 0, 0, 10, 'terrain:B_TERRAIN_TOXIC:MOVE_EFFECT_TM_TOXIC_TERRAIN', 'gBattleAnimMove_TmToxicTerrain'),
 ('ACID_FLOOD', 'Acid Flood', ('A wave of acid. May poison.', 'Stronger on Toxic Terrain.'), 'Säureflut', ('Eine Welle aus Säure. Vergiftet', 'evtl. Im Giftfeld stärker.'),
  'POISON', 'SPECIAL', 85, 100, 10, 'chance:MOVE_EFFECT_POISON:20', 'gBattleAnimMove_SludgeWave'),
 ('ACID_STRIKE', 'Acid Strike', ('A corrosive hit. Strikes first', 'on Toxic Terrain.'), 'Ätzschlag', ('Ein ätzender Hieb. Im Giftfeld', 'schlägt er zuerst zu.'),
  'POISON', 'PHYSICAL', 70, 100, 15, 'chance:MOVE_EFFECT_POISON:10', 'gBattleAnimMove_PoisonJab'),
 ('MAGMA_TERRAIN', 'Magma Terrain', ('Covers the field in magma', 'for 5 turns.'), 'Glutfeld', ('Bedeckt das Feld 5 Runden', 'lang mit Magma.'),
  'FIRE', 'STATUS', 0, 0, 10, 'terrain:B_TERRAIN_MAGMA:MOVE_EFFECT_TM_MAGMA_TERRAIN', 'gBattleAnimMove_TmMagmaTerrain'),
 ('MAGMA_WAVE', 'Magma Wave', ('A wave of magma. May burn.', 'Stronger on Magma Terrain.'), 'Magmawelle', ('Eine Welle aus Magma. Verbrennt', 'evtl. Im Glutfeld stärker.'),
  'FIRE', 'SPECIAL', 85, 100, 10, 'chance:MOVE_EFFECT_BURN:20', 'gBattleAnimMove_LavaPlume'),
 ('EMBER_RUSH', 'Ember Rush', ('A glowing charge. Strikes', 'first on Magma Terrain.'), 'Glutstoß', ('Ein glühender Ansturm. Im', 'Glutfeld schlägt er zuerst zu.'),
  'FIRE', 'PHYSICAL', 70, 100, 15, 'chance:MOVE_EFFECT_BURN:10', 'gBattleAnimMove_FlameCharge'),
]

ins_before('include/constants/moves.h', '    MOVES_COUNT_TOURMALINE,\n', ''.join('    MOVE_%s,\n' % m[0] for m in MOVES))

def move_entry(m):
    key, en, ed, de, dd, typ, cat, pw, acc, pp, extra, anim = m
    kind = extra.split(':')
    lines = ['    [MOVE_%s] =' % key, '    {', '        .name = COMPOUND_STRING("%s"),' % en,
             '        .description = COMPOUND_STRING(', '            "%s\\n"' % ed[0], '            "%s"),' % ed[1]]
    if kind[0] == 'weather':
        lines += ['        .effect = EFFECT_WEATHER,']
    elif kind[0] == 'terrain':
        lines += ['        .effect = EFFECT_TERRAIN,']
    else:
        lines += ['        .effect = EFFECT_HIT,']
    lines += ['        .power = %d,' % pw, '        .type = TYPE_%s,' % typ, '        .accuracy = %d,' % acc, '        .pp = %d,' % pp]
    if kind[0] in ('weather', 'terrain'):
        lines += ['        .target = TARGET_FIELD,', '        .priority = 0,', '        .category = DAMAGE_CATEGORY_STATUS,',
                  '        .zMove = { .effect = Z_EFFECT_SPD_UP_1 },', '        .ignoresProtect = TRUE,', '        .mirrorMoveBanned = TRUE,']
        if kind[0] == 'weather':
            lines += ['        .argument = { .weatherType = %s },' % kind[1]]
        else:
            lines += ['        .argument = { .terrainType = %s },' % kind[1], '        .skyBattleBanned = TRUE,']
        lines += ['        .additionalEffects = ADDITIONAL_EFFECTS({', '            .moveEffect = %s,' % kind[2], '        }),']
    else:
        lines += ['        .target = TARGET_SELECTED,', '        .priority = 0,', '        .category = DAMAGE_CATEGORY_%s,' % cat]
        if cat == 'PHYSICAL':
            lines += ['        .makesContact = TRUE,']
        lines += ['        .additionalEffects = ADDITIONAL_EFFECTS({', '            .moveEffect = %s,' % kind[1]]
        if len(kind) > 3:
            lines += ['            .%s = 1,' % kind[3]]
        lines += ['            .chance = %s,' % kind[2], '        }),']
    lines += ['        .contestEffect = CONTEST_EFFECT_BETTER_WHEN_AUDIENCE_EXCITED,', '        .contestCategory = CONTEST_CATEGORY_COOL,',
              '        .contestComboStarterId = 0,', '        .contestComboMoves = {0},', '        .battleAnimScript = %s,' % anim, '    },', '']
    return '\n'.join(lines) + '\n'

ins_before('src/data/moves_info.h', '    [MOVE_BREAKNECK_BLITZ] =\n', ''.join(move_entry(m) for m in MOVES))
ins_after('src/tourmaline_names_de.c', '    [MOVE_SOOTHING_TONE] = COMPOUND_STRING("Sanfter Klang"),\n',
    ''.join('    [MOVE_%s] = COMPOUND_STRING("%s"),\n' % (m[0], m[3]) for m in MOVES))
ins_before('src/tourmaline_descs_de.c', '    [MOVE_BREAKNECK_BLITZ] = COMPOUND_STRING(\n',
    ''.join('    [MOVE_%s] = COMPOUND_STRING(\n        "{FONT_NARROW}%s\\n"\n        "%s"),\n' % (m[0], m[4][0], m[4][1]) for m in MOVES))

# ---------- animations for the setters ----------
AS = 'data/battle_anim_scripts.s'
ins_before(AS, 'gBattleAnimGeneral_TmThunderstorm::\n', '''gBattleAnimMove_TmStormCall::
	goto gBattleAnimGeneral_TmThunderstorm

gBattleAnimMove_TmSkyLight::
	goto gBattleAnimGeneral_TmAurora

gBattleAnimMove_TmDarken::
	goto gBattleAnimGeneral_TmEclipse

gBattleAnimMove_TmToxicTerrain::
	playsewithpan SE_M_TOXIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_ScaleMonAndRestore, 5, -7, -7, 11, ANIM_ATTACKER, 0
	waitforvisualfinish
	createvisualtask AnimTask_BlendMonInAndOut, 5, ANIM_ATTACKER, RGB(12, 31, 6), 12, 5, 1
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 3, 0, 8, RGB(14, 4, 20)
	delay 20
	playsewithpan SE_M_BUBBLE3, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 3, 8, 0, RGB(14, 4, 20)
	waitforvisualfinish
	end

gBattleAnimMove_TmMagmaTerrain::
	playsewithpan SE_M_FLAME_WHEEL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_ScaleMonAndRestore, 5, -7, -7, 11, ANIM_ATTACKER, 0
	waitforvisualfinish
	createvisualtask AnimTask_BlendMonInAndOut, 5, ANIM_ATTACKER, RGB(31, 14, 2), 12, 5, 1
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 3, 0, 9, RGB(28, 8, 0)
	delay 20
	playsewithpan SE_M_FLAMETHROWER, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 3, 9, 0, RGB(28, 8, 0)
	waitforvisualfinish
	end

''')
ins_after('include/battle_anim_scripts.h', 'extern const u8 gBattleAnimGeneral_TmEclipse[];\n',
    'extern const u8 gBattleAnimMove_TmStormCall[];\nextern const u8 gBattleAnimMove_TmSkyLight[];\nextern const u8 gBattleAnimMove_TmDarken[];\n'
    'extern const u8 gBattleAnimMove_TmToxicTerrain[];\nextern const u8 gBattleAnimMove_TmMagmaTerrain[];\n')

# ---------- power boosts and priority ----------
U = 'src/battle_util.c'
ins_after(U, '''    if (IsBattlerTerrainAffected(battlerDef, ctx->abilities[battlerDef], ctx->holdEffects[battlerDef], B_TERRAIN_MAGMA, ctx->terrain) && moveType == TYPE_WATER)
        modifier = uq4_12_multiply(modifier, UQ_4_12(0.5));
''', '''    // Tourmaline: moves that draw power from the new fields
    if ((ctx->move == MOVE_STORM_STRIKE && ctx->weather & B_WEATHER_TM_THUNDERSTORM)
     || (ctx->move == MOVE_AURORA_RAY && ctx->weather & B_WEATHER_TM_AURORA)
     || (ctx->move == MOVE_SHADOW_CORONA && ctx->weather & B_WEATHER_TM_ECLIPSE)
     || (ctx->move == MOVE_ACID_FLOOD && ctx->terrain == B_TERRAIN_TOXIC)
     || (ctx->move == MOVE_MAGMA_WAVE && ctx->terrain == B_TERRAIN_MAGMA))
        modifier = uq4_12_multiply(modifier, UQ_4_12(1.5));
''')
BM = 'src/battle_main.c'
ins_before(BM, '''    else if (GetMoveEffect(move) == EFFECT_GRASSY_GLIDE
''', '''    else if (((move == MOVE_ACID_STRIKE && gFieldTimers.terrain == B_TERRAIN_TOXIC)
            || (move == MOVE_EMBER_RUSH && gFieldTimers.terrain == B_TERRAIN_MAGMA)) // Tourmaline
          && IsBattlerGrounded(battler, ability, GetBattlerHoldEffect(battler)))
    {
        priority++;
    }
''')

# ---------- learnsets ----------
LEARN = {
 ('MOVE_STORM_CALL', 30): 'Pikachu Raichu Electrike Manectric Jolteon Mareep Flaaffy Ampharos Zapdos Raikou Shinx Luxio Luxray Rotom Castform Elekid Electabuzz Electivire Thundurus',
 ('MOVE_STORM_STRIKE', 38): 'Pikachu Raichu Electrike Manectric Jolteon Flaaffy Ampharos Zapdos Raikou Luxio Luxray Rotom Electabuzz Electivire Thundurus Magnezone Magneton',
 ('MOVE_SKY_LIGHT', 30): 'Clefairy Clefable Togepi Togetic Togekiss Ralts Kirlia Gardevoir Sylveon Xerneas Cresselia Castform Spritzee Aromatisse Flabebe Floette Florges',
 ('MOVE_AURORA_RAY', 38): 'Clefable Togetic Togekiss Kirlia Gardevoir Sylveon Xerneas Cresselia Florges Floette Aromatisse Lapras Glaceon Articuno Suicune',
 ('MOVE_DARKEN', 30): 'Gastly Haunter Gengar Sableye Absol Umbreon Misdreavus Mismagius Darkrai Houndour Houndoom Duskull Dusclops Dusknoir Castform Murkrow Honchkrow',
 ('MOVE_SHADOW_CORONA', 38): 'Haunter Gengar Sableye Mismagius Darkrai Dusclops Dusknoir Chandelure Lampent Lunala Giratina Houndoom Absol Umbreon',
 ('MOVE_TOXIC_TERRAIN', 30): 'Grimer Muk Koffing Weezing Gulpin Swalot Seviper Ekans Arbok Salandit Salazzle Mareanie Toxapex Nidoking Nidoqueen Trubbish Garbodor',
 ('MOVE_ACID_FLOOD', 38): 'Muk Weezing Swalot Seviper Arbok Salazzle Toxapex Nidoking Nidoqueen Garbodor Tentacruel Dragalge Skrelp',
 ('MOVE_ACID_STRIKE', 22): 'Grimer Muk Ekans Arbok Seviper NidoranM Nidorino Nidoking NidoranF Nidorina Nidoqueen Croagunk Toxicroak Skorupi Drapion Beedrill',
 ('MOVE_MAGMA_TERRAIN', 30): 'Slugma Magcargo Numel Camerupt Torkoal Magmar Magmortar Magby Heatran Groudon Charmander Charmeleon Charizard Combusken Blaziken Entei',
 ('MOVE_MAGMA_WAVE', 38): 'Magcargo Camerupt Torkoal Magmar Magmortar Heatran Groudon Charizard Typhlosion Entei Volcarona Coalossal',
 ('MOVE_EMBER_RUSH', 22): 'Charmander Charmeleon Charizard Torchic Combusken Blaziken Ponyta Rapidash Growlithe Arcanine Houndour Houndoom Numel Camerupt Litleo Pyroar',
}
files = ['src/data/pokemon/level_up_learnsets/gen_%d.h' % i for i in range(1, 10)]
texts = {f: rd(f) for f in files}
missing = []
for (move, lvl), names in LEARN.items():
    for n in names.split():
        var = 's%sLevelUpLearnset[] = {\n' % n
        f = next((f for f in files if var in texts[f]), None)
        if f is None:
            missing.append(n)
            continue
        s = texts[f]
        i = s.index(var) + len(var)
        j = s.index('LEVEL_UP_END', i)
        body = s[i:j]
        if move + ')' in body:
            continue
        # insert before the first entry of a higher level
        pos = None
        for mm in re.finditer(r'    LEVEL_UP_MOVE\(\s*(\d+), [A-Z0-9_]+\),\n', body):
            if int(mm.group(1)) > lvl:
                pos = mm.start()
                break
        if pos is None:
            pos = len(body) - len(body) + body.rfind('\n') + 1 if body.endswith('\n') is False else len(body)
            pos = len(body) - (len(body) - body.rstrip(' ').__len__())
        new = '    LEVEL_UP_MOVE(%2d, %s),\n' % (lvl, move)
        body = body[:pos] + new + body[pos:]
        texts[f] = s[:i] + body + s[j:]
for f in files:
    wr(f, texts[f])
print('missing learnsets:', sorted(set(missing)))
print('patched field moves')
