#!/usr/bin/env python3
"""Tourmaline: third-type abilities (and Levitate adds the Flying type) plus signature
abilities for the legendary Pokemon that had none. Run from the repository root."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, 'dev_scripts/tourmaline')
from species_lib import Data

files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]
def sub(p, old, new, count=1):
    n = load(p).count(old)
    if n != count:
        sys.exit(f'{p}: expected {count} match, found {n}:\n{old[:200]}')
    files[p] = files[p].replace(old, new)

TYPE_DE = {'FIRE': 'Feuer', 'WATER': 'Wasser', 'GRASS': 'Pflanze', 'ELECTRIC': 'Elektro', 'ICE': 'Eis',
           'FIGHTING': 'Kampf', 'POISON': 'Gift', 'GROUND': 'Boden', 'FLYING': 'Flug', 'PSYCHIC': 'Psycho',
           'BUG': 'Käfer', 'ROCK': 'Gestein', 'GHOST': 'Geist', 'DRAGON': 'Drache', 'DARK': 'Unlicht',
           'STEEL': 'Stahl', 'FAIRY': 'Fee', 'SOUND': 'Schall'}
TYPE_EN = {t: t.capitalize() for t in TYPE_DE}

THIRD = [  # constant, English, German, type
    ('EMBER_SOUL', 'Ember Soul', 'Glutseele', 'FIRE'),
    ('TIDE_SOUL', 'Tide Soul', 'Gezeitenseele', 'WATER'),
    ('GROVE_SOUL', 'Grove Soul', 'Hainseele', 'GRASS'),
    ('SPARK_SOUL', 'Spark Soul', 'Funkenseele', 'ELECTRIC'),
    ('FROST_SOUL', 'Frost Soul', 'Frostseele', 'ICE'),
    ('WARRIOR_SOUL', 'Warrior Soul', 'Kämpferseele', 'FIGHTING'),
    ('VENOM_SOUL', 'Venom Soul', 'Giftseele', 'POISON'),
    ('EARTH_SOUL', 'Earth Soul', 'Erdseele', 'GROUND'),
    ('SKY_SOUL', 'Sky Soul', 'Himmelsseele', 'FLYING'),
    ('PSI_SOUL', 'Psi Soul', 'Psychoseele', 'PSYCHIC'),
    ('SWARM_SOUL', 'Swarm Soul', 'Schwarmseele', 'BUG'),
    ('STONE_SOUL', 'Stone Soul', 'Steinseele', 'ROCK'),
    ('PHANTOM_SOUL', 'Phantom Soul', 'Phantomseele', 'GHOST'),
    ('DRAGON_SOUL', 'Dragon Soul', 'Drachenseele', 'DRAGON'),
    ('SHADE_SOUL', 'Shade Soul', 'Schattenseele', 'DARK'),
    ('STEEL_SOUL', 'Steel Soul', 'Stahlseele', 'STEEL'),
    ('FAE_SOUL', 'Fae Soul', 'Feenseele', 'FAIRY'),
    ('ECHO_SOUL', 'Echo Soul', 'Echoseele', 'SOUND'),
]

# constant, English, German, species, effects, English text, German text
SIG = [
    ('PSI_OVERLORD', 'Psi Overlord', 'Psi-Herrscher', ['MEWTWO'],
     ['TMA_TYPE_POWER, TYPE_PSYCHIC, 140', 'TMA_SE_BOOST, 120'],
     'Psychic moves and super effective hits are stronger.', 'Psycho-Attacken und sehr effektive Treffer sind stärker.'),
    ('ORIGIN_GENE', 'Origin Gene', 'Urgen', ['MEW'],
     ['TMA_ENTRY_RAISE, STAT_ATK, 1', 'TMA_ENTRY_RAISE, STAT_SPATK, 1'],
     'Raises Attack and Sp. Atk when it enters battle.', 'Erhöht beim Eintritt Angriff und Spezial-Angriff.'),
    ('GLACIAL_WINGS', 'Glacial Wings', 'Eisschwingen', ['ARTICUNO'],
     ['TMA_TYPE_POWER, TYPE_ICE, 130', 'TMA_TYPE_RESIST, TYPE_FIRE, TYPE_ROCK, 60'],
     'Stronger Ice moves; takes less from Fire and Rock.', 'Stärkere Eis-Attacken, nimmt weniger Feuer/Gestein.'),
    ('THUNDER_WINGS', 'Thunder Wings', 'Donnerschwingen', ['ZAPDOS'],
     ['TMA_TYPE_POWER, TYPE_ELECTRIC, 130', 'TMA_HIT_STATUS, MOVE_EFFECT_PARALYSIS, 20, TMF_ANY'],
     'Stronger Electric moves; its hits may paralyze.', 'Stärkere Elektro-Attacken, Treffer können paralysieren.'),
    ('PHOENIX_FLAME', 'Phoenix Flame', 'Phönixflamme', ['MOLTRES'],
     ['TMA_TYPE_POWER, TYPE_FIRE, 130', 'TMA_ENDTURN_HEAL, TMC_ALWAYS, 16'],
     'Stronger Fire moves; heals a little every turn.', 'Stärkere Feuer-Attacken, heilt sich jede Runde etwas.'),
    ('STORM_GUARDIAN', 'Storm Guardian', 'Sturmhüter', ['LUGIA'],
     ['TMA_CAT_RESIST, 1, 70', 'TMA_CAT_RESIST, 0, 85'],
     'Takes much less damage, above all from special moves.', 'Nimmt viel weniger Schaden, vor allem von Spezial-Attacken.'),
    ('HOLY_PHOENIX', 'Holy Phoenix', 'Heiliger Phönix', ['HO_OH'],
     ['TMA_ENDTURN_HEAL, TMC_ALWAYS, 8', 'TMA_STATUS_IMMUNE, TMS_ALL'],
     'Heals every turn and cannot get a status problem.', 'Heilt sich jede Runde und bekommt keine Statusprobleme.'),
    ('THUNDER_BEAST', 'Thunder Beast', 'Donnerbestie', ['RAIKOU'],
     ['TMA_TYPE_POWER, TYPE_ELECTRIC, 130', 'TMA_PRIORITY, 0, TYPE_ELECTRIC, TMC_FULL_HP'],
     'Stronger Electric moves, which go first at full HP.', 'Stärkere Elektro-Attacken, bei vollen KP mit Vorrang.'),
    ('VOLCANO_BEAST', 'Volcano Beast', 'Vulkanbestie', ['ENTEI'],
     ['TMA_TYPE_POWER, TYPE_FIRE, 130', 'TMA_KO_RAISE, STAT_ATK'],
     'Stronger Fire moves; a KO raises its Attack.', 'Stärkere Feuer-Attacken, ein K.O. erhöht den Angriff.'),
    ('PURE_SPRING', 'Pure Spring', 'Reine Quelle', ['SUICUNE'],
     ['TMA_STATUS_IMMUNE, TMS_ALL', 'TMA_TYPE_POWER, TYPE_WATER, 125'],
     'Stronger Water moves and no status problems.', 'Stärkere Wasser-Attacken und keine Statusprobleme.'),
    ('TIME_BLOOM', 'Time Bloom', 'Zeitblüte', ['CELEBI'],
     ['TMA_ENDTURN_HEAL, TMC_ALWAYS, 8', 'TMA_TYPE_POWER, TYPE_GRASS, 130'],
     'Stronger Grass moves; heals every turn.', 'Stärkere Pflanzen-Attacken, heilt sich jede Runde.'),
    ('LIVING_STONE', 'Living Stone', 'Lebender Stein', ['REGIROCK'],
     ['TMA_CAT_RESIST, 0, 65', 'TMA_TYPE_POWER, TYPE_ROCK, 125'],
     'Stronger Rock moves; takes less physical damage.', 'Stärkere Gestein-Attacken, weniger physischer Schaden.'),
    ('LIVING_ICE', 'Living Ice', 'Lebendes Eis', ['REGICE'],
     ['TMA_CAT_RESIST, 1, 65', 'TMA_TYPE_POWER, TYPE_ICE, 125'],
     'Stronger Ice moves; takes less special damage.', 'Stärkere Eis-Attacken, weniger Spezial-Schaden.'),
    ('LIVING_STEEL', 'Living Steel', 'Lebender Stahl', ['REGISTEEL'],
     ['TMA_CAT_RESIST, 0, 80', 'TMA_CAT_RESIST, 1, 80'],
     'Takes less damage from every attack.', 'Nimmt von jeder Attacke weniger Schaden.'),
    ('EON_SHIELD', 'Eon Shield', 'Äonenschild', ['LATIAS'],
     ['TMA_CAT_RESIST, 1, 70', 'TMA_ENDTURN_HEAL, TMC_ALWAYS, 16'],
     'Takes less special damage and heals every turn.', 'Weniger Spezial-Schaden, heilt sich jede Runde.'),
    ('EON_LANCE', 'Eon Lance', 'Äonenlanze', ['LATIOS'],
     ['TMA_TYPE_POWER, TYPE_DRAGON, 130', 'TMA_TYPE_POWER, TYPE_PSYCHIC, 130'],
     'Powers up Dragon and Psychic moves.', 'Verstärkt Drachen- und Psycho-Attacken.'),
    ('WISH_STAR', 'Wish Star', 'Wunschstern', ['JIRACHI'],
     ['TMA_TYPE_POWER, TYPE_STEEL, 125', 'TMA_TYPE_POWER, TYPE_PSYCHIC, 125'],
     'Powers up Steel and Psychic moves.', 'Verstärkt Stahl- und Psycho-Attacken.'),
    ('COSMIC_VIRUS', 'Cosmic Virus', 'Kosmovirus', ['DEOXYS_NORMAL', 'DEOXYS_ATTACK', 'DEOXYS_DEFENSE', 'DEOXYS_SPEED'],
     ['TMA_SE_BOOST, 130', 'TMA_ENTRY_RAISE, STAT_SPEED, 1'],
     'Raises Speed on entry; super effective hits hurt more.', 'Erhöht beim Eintritt die Initiative, sehr effektive Treffer stärker.'),
    ('TIME_LORD', 'Time Lord', 'Zeitherr', ['DIALGA', 'DIALGA_ORIGIN'],
     ['TMA_TYPE_POWER, TYPE_DRAGON, 125', 'TMA_TYPE_POWER, TYPE_STEEL, 125'],
     'Powers up Dragon and Steel moves.', 'Verstärkt Drachen- und Stahl-Attacken.'),
    ('SPACE_LORD', 'Space Lord', 'Raumherr', ['PALKIA', 'PALKIA_ORIGIN'],
     ['TMA_TYPE_POWER, TYPE_DRAGON, 125', 'TMA_TYPE_POWER, TYPE_WATER, 125'],
     'Powers up Dragon and Water moves.', 'Verstärkt Drachen- und Wasser-Attacken.'),
    ('SHADOW_LORD', 'Shadow Lord', 'Schattenherr', ['GIRATINA_ALTERED', 'GIRATINA_ORIGIN'],
     ['TMA_TYPE_POWER, TYPE_GHOST, 125', 'TMA_TYPE_POWER, TYPE_DRAGON, 125'],
     'Powers up Ghost and Dragon moves.', 'Verstärkt Geist- und Drachen-Attacken.'),
    ('MAGMA_CORE', 'Magma Core', 'Magmakern', ['HEATRAN'],
     ['TMA_TYPE_POWER, TYPE_FIRE, 130', 'TMA_TYPE_RESIST, TYPE_WATER, TYPE_GROUND, 70'],
     'Stronger Fire moves; takes less from Water and Ground.', 'Stärkere Feuer-Attacken, weniger Wasser/Boden-Schaden.'),
    ('LUNAR_VEIL', 'Lunar Veil', 'Mondschleier', ['CRESSELIA'],
     ['TMA_CAT_RESIST, 1, 70', 'TMA_STATUS_IMMUNE, TMS_SLEEP'],
     'Takes less special damage and cannot fall asleep.', 'Weniger Spezial-Schaden, kann nicht einschlafen.'),
    ('NIGHTMARE_LORD', 'Nightmare Lord', 'Albtraumherr', ['DARKRAI'],
     ['TMA_TYPE_POWER, TYPE_DARK, 130', 'TMA_HIT_STATUS, MOVE_EFFECT_SLEEP, 10, TMF_ANY'],
     'Stronger Dark moves; its hits may put foes to sleep.', 'Stärkere Unlicht-Attacken, Treffer können einschläfern.'),
    ('MIND_KEEPER', 'Mind Keeper', 'Geisteshüter', ['UXIE'],
     ['TMA_CAT_RESIST, 0, 75', 'TMA_CAT_RESIST, 1, 75'],
     'Takes less damage from every attack.', 'Nimmt von jeder Attacke weniger Schaden.'),
    ('HEART_KEEPER', 'Heart Keeper', 'Herzenshüter', ['MESPRIT'],
     ['TMA_ENDTURN_HEAL, TMC_ALWAYS, 12', 'TMA_STATUS_IMMUNE, TMS_ALL'],
     'Heals every turn and cannot get a status problem.', 'Heilt sich jede Runde und bekommt keine Statusprobleme.'),
    ('WILL_KEEPER', 'Will Keeper', 'Willenshüter', ['AZELF'],
     ['TMA_TYPE_POWER, TYPE_PSYCHIC, 140', 'TMA_ENTRY_RAISE, STAT_SPEED, 1'],
     'Stronger Psychic moves; raises Speed on entry.', 'Stärkere Psycho-Attacken, erhöht beim Eintritt Initiative.'),
    ('SWORD_OATH', 'Sword Oath', 'Schwerteid', ['COBALION', 'TERRAKION', 'VIRIZION', 'KELDEO_ORDINARY', 'KELDEO_RESOLUTE'],
     ['TMA_FLAG_POWER, TMF_SLICE, 130', 'TMA_KO_RAISE, STAT_ATK'],
     'Stronger slicing moves; a KO raises its Attack.', 'Stärkere Schneide-Attacken, ein K.O. erhöht den Angriff.'),
]

# Pokemon that get a third-type ability (slot 2 if empty, else the hidden one)
THIRD_FOR = {
    'NINETALES': 'FAE_SOUL', 'ARCANINE': 'DRAGON_SOUL', 'LAPRAS': 'PSI_SOUL', 'GENGAR': 'SHADE_SOUL',
    'SCYTHER': 'STEEL_SOUL', 'LUCARIO': 'PSI_SOUL', 'MILOTIC': 'DRAGON_SOUL', 'AGGRON': 'EARTH_SOUL',
    'TYRANITAR': 'DRAGON_SOUL', 'ABSOL': 'PHANTOM_SOUL', 'ZOROARK': 'PHANTOM_SOUL', 'NOIVERN': 'DRAGON_SOUL',
    'HOUNDOOM': 'PHANTOM_SOUL', 'ESPEON': 'FAE_SOUL', 'SYLVEON': 'PSI_SOUL', 'BLASTOISE': 'STEEL_SOUL',
    'VOLCARONA': 'SKY_SOUL', 'HYDREIGON': 'SKY_SOUL', 'SNORLAX': 'EARTH_SOUL', 'ALAKAZAM': 'FAE_SOUL',
    'KINGDRA': 'SKY_SOUL', 'MAGNEZONE': 'SKY_SOUL', 'STARMIE': 'FAE_SOUL', 'JOLTEON': 'SKY_SOUL',
    'FLAREON': 'WARRIOR_SOUL', 'VAPOREON': 'FAE_SOUL', 'LEAFEON': 'WARRIOR_SOUL', 'GLACEON': 'FAE_SOUL',
    'UMBREON': 'PHANTOM_SOUL', 'GARDEVOIR': 'SKY_SOUL', 'EXPLOUD': 'DRAGON_SOUL', 'KRICKETUNE': 'STEEL_SOUL',
}

AB = 'include/constants/abilities.h'
if 'ABILITY_EMBER_SOUL' in load(AB):
    sys.exit('already patched')
sub(AB, '    ABILITIES_COUNT_GEN9,\n', '    ABILITY_EMBER_SOUL,    // Tourmaline: third types and legendary signatures\n'
    + ''.join(f'    ABILITY_{c},\n' for c, *_ in THIRD[1:]) + ''.join(f'    ABILITY_{c},\n' for c, *_ in SIG)
    + '    ABILITIES_COUNT_GEN9,\n')

H = 'include/tourmaline_abilities.h'
sub(H, '    TMA_STATUS_IMMUNE,  // a = TMS_* mask\n', '    TMA_STATUS_IMMUNE,  // a = TMS_* mask\n    TMA_ADD_TYPE,       // a = type: it gets this type as a third type when it enters\n')
I = 'src/data/tourmaline_abilities_impl.h'
s = load(I)
a = s.index('u32 TmAbility_OnSwitchIn(enum BattlerId battler, enum Ability ability)')
k = s.index('        case TMA_ENTRY_LOWER:\n', a)
files[I] = s[:k] + '''        case TMA_ADD_TYPE: // Tourmaline: a third type, without a message
            if (!IS_BATTLER_OF_TYPE(battler, e->a))
                gBattleMons[battler].types[2] = e->a;
            break;
''' + s[k:]

# Levitate users get the Flying type
E = 'src/data/tourmaline_ability_effects.h'
s = load(E)
k = s.rindex('};')
add = '    [ABILITY_LEVITATE] = {{TMA_ADD_TYPE, TYPE_FLYING}},\n'
add += ''.join(f'    [ABILITY_{c}] = {{{{TMA_ADD_TYPE, TYPE_{t}}}}},\n' for c, _, _, t in THIRD)
add += ''.join(f'    [ABILITY_{c}] = {{' + ', '.join('{%s}' % x for x in eff) + '},\n' for c, _, _, _, eff, _, _ in SIG)
files[E] = s[:k] + add + s[k:]

A = 'src/data/abilities.h'
old = '''    [ABILITY_ECLIPSE_CALL] =
    {
        .name = _("Eclipse Call"),
        .description = COMPOUND_STRING("Summons an eclipse."),
        .aiRating = 8,
    },
'''
new = old
for c, en, de, t in THIRD:
    new += f'''
    [ABILITY_{c}] =
    {{
        .name = _("{en}"),
        .description = COMPOUND_STRING("Gives it the {TYPE_EN[t]} type as a third type."),
        .aiRating = 6,
    }},
'''
for c, en, de, sp, eff, ten, tde in SIG:
    new += f'''
    [ABILITY_{c}] =
    {{
        .name = _("{en}"),
        .description = COMPOUND_STRING("{ten}"),
        .aiRating = 9,
    }},
'''
sub(A, old, new)
# Levitate text
s = load(A)
k = s.index('    [ABILITY_LEVITATE] =')
j = s.index('.description = COMPOUND_STRING(', k)
e = s.index('),', j)
files[A] = s[:j] + '.description = COMPOUND_STRING("Floats: Ground immune and a third Flying type.")' + s[e + 1:]

N = 'src/tourmaline_names_de.c'
old = '    [ABILITY_ECLIPSE_CALL] = COMPOUND_STRING("Schattenruf"),\n'
sub(N, old, old + ''.join(f'    [ABILITY_{c}] = COMPOUND_STRING("{de}"),\n' for c, en, de, *_ in THIRD + [x[:3] for x in SIG]))
D = 'src/tourmaline_descs_de.c'
old = '    [ABILITY_ECLIPSE_CALL] = COMPOUND_STRING(\n        "{FONT_NARROWER}Ruft bei Kampfantritt eine Finsternis herbei."),\n'
new = old + ''.join(f'    [ABILITY_{c}] = COMPOUND_STRING(\n        "{{FONT_NARROWER}}Gibt ihm den Typ {TYPE_DE[t]} als dritten Typ."),\n' for c, en, de, t in THIRD)
new += ''.join(f'    [ABILITY_{c}] = COMPOUND_STRING(\n        "{{FONT_NARROWER}}{tde}"),\n' for c, en, de, sp, eff, ten, tde in SIG)
sub(D, old, new)
s = load(D)
if '[ABILITY_LEVITATE] = COMPOUND_STRING(' in s:
    k = s.index('[ABILITY_LEVITATE] = COMPOUND_STRING(')
    e = s.index('),\n', k)
    files[D] = s[:k] + '[ABILITY_LEVITATE] = COMPOUND_STRING(\n        "{FONT_NARROWER}Schwebt: immun gegen Boden, dritter Typ Flug.")' + s[e + 1:]

for p, t in files.items():
    open(p, 'w', encoding='utf-8').write(t)

# ---- give the abilities to the Pokemon
d = Data()
log = []
for c, en, de, sps, *_ in SIG:
    for name in sps:
        sp = d.species.get(name)
        if not sp or not sp.abilities:
            print('no species', name)
            continue
        old = sp.abilities
        a2 = old[0] if old[1] == 'ABILITY_NONE' else old[1]
        a3 = old[2] if old[2] != 'ABILITY_NONE' else old[0]
        sp.set_abilities(['ABILITY_' + c, a2, a3])
        log.append((name, old, sp.abilities))
for name, c in THIRD_FOR.items():
    sp = d.species.get(name)
    if not sp or not sp.abilities:
        print('no species', name)
        continue
    old = sp.abilities
    new = list(old)
    if new[1] == 'ABILITY_NONE':
        new[1] = 'ABILITY_' + c
    else:
        new[2] = 'ABILITY_' + c
    sp.set_abilities(new)
    log.append((name, old, new))
d.save()
for l in log:
    print(*l)
print('abilities given:', len(log))
