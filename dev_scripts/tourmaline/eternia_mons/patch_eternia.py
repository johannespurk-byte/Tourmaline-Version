#!/usr/bin/env python3
"""Tourmaline, one time: builds the new Eternia Pokemon into the game.

Adds the cat, bird and dragon lines next to the starters (which were renamed in place), four
signature moves, the ability Sound Cascade, wild places, the secret code ETERNIA and a cry of
its own for every Mega. Data and graphics come from make_mons.py, cries from make_cries.py.
Run from the repository root. Writes nothing if a step fails.
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from mon_data import *
import make_cries

files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]
def sub(p, old, new, count=1):
    n = load(p).count(old)
    if n != count:
        sys.exit('%s: expected %d, found %d:\n%s' % (p, count, n, old[:300]))
    files[p] = files[p].replace(old, new)

if 'SPECIES_TOXIKIT' in load('include/constants/species.h'):
    sys.exit('already patched')
NEW = [m for m in MONS if m['fam'] in (CAT, BIRD, DRAGON)]
STARTERS = [m for m in MONS if m not in NEW]

# ------------------------------------------------------------------ constants
sub('include/constants/species.h', '    SPECIES_TOXOLOTL_MEGA = 1614,\n', '    SPECIES_TOXOLOTL_MEGA = 1614,\n    // Tourmaline: the cat, bird and dragon lines of Eternia\n'
    + ''.join('    SPECIES_%s = %d,\n' % (m['key'], 1615 + i) for i, m in enumerate(NEW)))
D = 'include/constants/pokedex.h'
sub(D, '    NATIONAL_DEX_TOXOLOTL,\n', '    NATIONAL_DEX_TOXOLOTL,\n' + ''.join('    NATIONAL_DEX_%s,\n' % m['key'] for m in NEW))
sub(D, 'NATIONAL_DEX_COUNT  NATIONAL_DEX_TOXOLOTL // Tourmaline: the new starters', 'NATIONAL_DEX_COUNT  NATIONAL_DEX_CRESCENDRAKE // Tourmaline: the new Pokemon of Eternia')
sub(D, '    F(TOXOLOTL) \\\n', '    F(TOXOLOTL) \\\n' + ''.join('    F(%s) \\\n' % m['key'] for m in NEW))

O = 'src/data/pokemon/pokedex_orders.h'
parts = re.split(r'(const enum NationalDexOrder gPokedexOrder_\w+\[\] =\n\{\n)', load(O))
assert len(parts) == 7
body = parts[2]
for m in STARTERS:
    assert body.count('    NATIONAL_DEX_%s,\n' % m['key']) == 1
    body = body.replace('    NATIONAL_DEX_%s,\n' % m['key'], '')
lines = body.split('\n')
for m in MONS:
    for i, ln in enumerate(lines):
        q = re.match(r'    NATIONAL_DEX_(\w+),', ln)
        if q and q.group(1) > m['key']:
            lines.insert(i, '    NATIONAL_DEX_%s,' % m['key'])
            break
    else:
        sys.exit('alphabetical: ' + m['key'])
parts[2] = '\n'.join(lines)
NEAR = {'TOXIKIT': 'SKITTY', 'STRAYVENN': 'ZIGZAGOON', 'BELLADONYX': 'PERSIAN', 'HOOPLET': 'TAILLOW', 'PHAROOPOE': 'SWELLOW', 'CHIMELET': 'BAGON', 'ARPEGGON': 'SHELGON', 'CRESCENDRAKE': 'SALAMENCE'}
for k in (4, 6):
    for a, r in NEAR.items():
        old = '    NATIONAL_DEX_%s,\n' % r
        assert parts[k].count(old) == 1, r
        parts[k] = parts[k].replace(old, old + '    NATIONAL_DEX_%s,\n' % a)
files[O] = ''.join(parts)

# ------------------------------------------------------------------ cries: the new Pokemon and every Mega without its own
megas = make_cries.species()
files[make_cries.LIST] = ''
CAMEL = lambda k: ''.join(w.capitalize() for w in k.split('_'))
# the base file: forms such as Hisuian Zoroark use the cry of the species
pairs = [(sp, cry) for sp, cry in megas]
files[make_cries.LIST] = ''.join('%s %s\n' % p for p in pairs)
allc = [(m['key'], m['camel'], m['key'].lower()) for m in NEW] + [(sp, CAMEL(sp), sp.lower()) for sp, _ in pairs]
sub('include/constants/cries.h', '    CRY_TOXOLOTL,\n', '    CRY_TOXOLOTL,\n' + ''.join('    CRY_%s,\n' % c[0] for c in allc[:len(NEW)])
    + '    // Tourmaline: Megas that only had the cry of their base form (make_cries.py)\n' + ''.join('    CRY_%s,\n' % c[0] for c in allc[len(NEW):]))
files['sound/direct_sound_data.inc'] = load('sound/direct_sound_data.inc').rstrip('\n') + '\n\n@ Tourmaline: the new Pokemon of Eternia and the Mega cries\n' + ''.join(
    '\t.align 2\nCry_%s::\n.if TESTING == FALSE\n\t.incbin "sound/direct_sound_samples/cries/%s.bin"\n.endif\n' % c[1:] for c in allc)
CT = 'sound/cry_tables.inc'
sub(CT, '\tcry Cry_Toxolotl\n', '\tcry Cry_Toxolotl\n' + ''.join('\tcry Cry_%s\n' % c[1] for c in allc))
sub(CT, '\tcry_reverse Cry_Toxolotl\n', '\tcry_reverse Cry_Toxolotl\n' + ''.join('\tcry_reverse Cry_%s\n' % c[1] for c in allc))
import glob
todo = dict(pairs)
for f in sorted(glob.glob('src/data/pokemon/species_info/gen_*.h')):
    s = load(f)
    def rep(q):
        sp = q.group(1)
        if sp not in todo:
            return q.group(0)
        c = todo.pop(sp)
        assert q.group(0).count('.cryId = CRY_%s,' % c) >= 1, sp
        return q.group(0).replace('.cryId = CRY_%s,' % c, '.cryId = CRY_%s,' % sp)
    files[f] = re.sub(r'^    \[SPECIES_(\w+)\] =\n    \{\n(.*?)^    \},\n', rep, s, flags=re.S | re.M)
    if files[f] == s:
        del files[f]
left = [k for k in todo if BY.get(k.replace('_MEGA', '')) is None]
assert not left, left

# ------------------------------------------------------------------ graphics
gfx = '\n// Tourmaline: the cat, bird and dragon lines of Eternia\n'
for m in NEW:
    n, d = m['camel'], m['key'].lower()
    gfx += ('    const u32 gMonFrontPic_%s[] = INCGFX_U32("graphics/pokemon/%s/anim_front.png", ".4bpp.smol");\n'
            '    const u16 gMonPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/normal.pal", ".gbapal");\n'
            '    const u32 gMonBackPic_%s[] = INCGFX_U32("graphics/pokemon/%s/back.png", ".4bpp.smol");\n'
            '    const u16 gMonShinyPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/shiny.pal", ".gbapal");\n'
            '    const u8 gMonIcon_%s[] = INCGFX_U8("graphics/pokemon/%s/icon.png", ".4bpp.rlfast");\n') % ((n, d) * 5)
    gfx += ('#if P_FOOTPRINTS\n    const u8 gMonFootprint_%s[] = INCGFX_U8("graphics/pokemon/%s/footprint.png", ".1bpp");\n#endif\n'
            '#if OW_POKEMON_OBJECT_EVENTS\n    const u32 gObjectEventPic_%s[] = INCGFX_COMP("graphics/pokemon/%s/overworld.png", ".4bpp", "-mwidth 4 -mheight 4");\n'
            '#if OW_PKMN_OBJECTS_SHARE_PALETTES == FALSE\n    const u16 gOverworldPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/overworld_normal.pal", ".gbapal");\n'
            '    const u16 gShinyOverworldPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/overworld_shiny.pal", ".gbapal");\n#endif\n#endif\n') % ((n, d) * 4)
files['src/data/graphics/pokemon.h'] = load('src/data/graphics/pokemon.h').rstrip('\n') + '\n' + gfx

# Mega Stones in the colours of the new Megas
def read_pal(p):
    v = open(p).read().split()
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(16)]
base = read_pal('graphics/items/icon_palettes/venusaurite.pal')
for m in MEGAS:
    (ad, al), (bd, bl) = m['icon'], m['icon2']
    p = list(base)
    p[10], p[6], p[3], p[4] = ad, al, bd, bl
    p[7] = tuple((x + y) // 2 for x, y in zip(al, bl)); p[8] = tuple((x + y) // 2 for x, y in zip(ad, bl))
    files['graphics/items/icon_palettes/%s.pal' % m['stone'].lower()] = 'JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in p)

# ------------------------------------------------------------------ German names and dex texts
NDE, DDE = 'src/tourmaline_names_de.c', 'src/tourmaline_descs_de.c'
sub(NDE, '    [SPECIES_TOXOLOTL_MEGA] = COMPOUND_STRING("Toxolotl"),\n', '    [SPECIES_TOXOLOTL_MEGA] = COMPOUND_STRING("Toxolotl"),\n' + ''.join('    [SPECIES_%s] = COMPOUND_STRING("%s"),\n' % (m['key'], m['de']) for m in NEW))


def wrap(text, width=38):
    out, cur = [], ''
    for w in text.split():
        if cur and len(cur) + 1 + len(w) > width:
            out.append(cur); cur = w
        else:
            cur = (cur + ' ' + w).strip()
    out.append(cur)
    assert len(out) <= 4, (len(out), text)
    return out


def desc(kind, key, lines):
    return '    [%s_%s] = COMPOUND_STRING(\n' % (kind, key) + '\n'.join('        "%s%s"' % (l, '\\n' if i < len(lines) - 1 else '') for i, l in enumerate(lines)) + '),\n'


t = load(DDE)
for m in STARTERS + MEGAS:
    t, n = re.subn(r'    \[SPECIES_%s\] = COMPOUND_STRING\(\n(?:        "[^\n]*"\n)*        "[^\n]*"\),\n' % m['key'], lambda _: desc('SPECIES', m['key'], wrap(m['dexde'])), t)
    assert n == 1, (m['key'], n)
files[DDE] = t
sub(DDE, '    [SPECIES_ZARUDE] = COMPOUND_STRING(', ''.join(desc('SPECIES', m['key'], wrap(m['dexde'])) for m in NEW) + '    [SPECIES_ZARUDE] = COMPOUND_STRING(')

# ------------------------------------------------------------------ signature moves
MOVES = [
 dict(key='FATEBLOOM', en='Fatebloom', de='Schicksalsblüte', type='GRASS', type2='PSYCHIC', cat='SPECIAL', power=90, acc=100, pp=10, target='SELECTED',
      desc=['Grass and Psychic at once. May', 'lower the foe\'s Sp. Def.'], descde=['Pflanze und Psycho zugleich.', 'Senkt evtl. die Spez.-Vert.'], extra='', eff=[('STAT_MINUS,\n            .spDef = 1', 20)], anim='FleurCannon', contest=('BADLY_STARTLE_MON_WITH_GOOD_APPEAL', 'BEAUTY')),
 dict(key='RAGNAROK_FANG', en='Ragnarok Fang', de='Ragnarökbiss', type='FIRE', type2='ICE', cat='PHYSICAL', power=95, acc=95, pp=10, target='SELECTED',
      desc=['A bite of fire and ice at the', 'same time. May burn the foe.'], descde=['Ein Biss aus Feuer und Eis', 'zugleich. Verbrennt eventuell.'], extra='        .makesContact = TRUE,\n        .bitingMove = TRUE,\n', eff=[('BURN', 10)], anim='RagnarokFang', contest=('BADLY_STARTLE_MON_WITH_GOOD_APPEAL', 'COOL')),
 dict(key='ELIXIR_SURGE', en='Elixir Surge', de='Elixierflut', type='WATER', type2=None, cat='SPECIAL', power=80, acc=100, pp=10, target='SELECTED',
      desc=['Restores half the damage dealt.', 'The brew may also poison.'], descde=['Heilt um den halben Schaden.', 'Das Gebräu vergiftet eventuell.'], extra='        .healingMove = B_HEAL_BLOCKING >= GEN_6,\n', eff=[('ABSORB', None), ('POISON', 20)], anim='BouncyBubble', contest=('BADLY_STARTLE_MON_WITH_GOOD_APPEAL', 'SMART')),
 dict(key='GRAND_FINALE', en='Grand Finale', de='Großes Finale', type='SOUND', type2='DRAGON', cat='SPECIAL', power=110, acc=95, pp=5, target='BOTH',
      desc=['Sound and Dragon at once. It', 'strikes both foes.'], descde=['Schall und Drache zugleich.', 'Trifft beide Gegner.'], extra='        .soundMove = TRUE,\n        .ignoresSubstitute = B_UPDATED_MOVE_FLAGS >= GEN_6,\n', eff=[], anim='ClangorousSoulblaze', contest=('BADLY_STARTLE_MON_WITH_GOOD_APPEAL', 'COOL')),
]
contest_ok = open('include/constants/contest.h', encoding='utf-8').read() if os.path.exists('include/constants/contest.h') else ''
sub('include/constants/moves.h', '    MOVE_EMBER_RUSH,\n    MOVES_COUNT_TOURMALINE,', '    MOVE_EMBER_RUSH,\n    // Tourmaline: signature moves of the new Eternia Pokemon\n' + ''.join('    MOVE_%s,\n' % m['key'] for m in MOVES) + '    MOVES_COUNT_TOURMALINE,')
txt = ''
for m in MOVES:
    txt += '    [MOVE_%s] =\n    {\n        .name = COMPOUND_STRING("%s"),\n        .description = COMPOUND_STRING(\n            "%s\\n"\n            "%s"),\n' % (m['key'], m['en'], *m['desc'])
    txt += '        .effect = %s,\n        .power = %d,\n        .type = TYPE_%s,\n        .accuracy = %d,\n        .pp = %d,\n        .target = TARGET_%s,\n        .priority = 0,\n        .category = DAMAGE_CATEGORY_%s,\n' % (
        'EFFECT_TWO_TYPED_MOVE' if m['type2'] else 'EFFECT_HIT', m['power'], m['type'], m['acc'], m['pp'], m['target'], m['cat'])
    if m['type2']:
        txt += '        .argument = { .type = TYPE_%s },\n' % m['type2']
    txt += m['extra']
    if m['eff']:
        txt += '        .additionalEffects = ADDITIONAL_EFFECTS(' + ', '.join('{\n            .moveEffect = MOVE_EFFECT_%s,\n            %s,\n        }' % (e, '.argument.absorbPercentage = 50' if c is None else '.chance = %d' % c) for e, c in m['eff']) + '),\n'
    txt += '        .contestEffect = CONTEST_EFFECT_BETTER_WHEN_AUDIENCE_EXCITED,\n        .contestCategory = CONTEST_CATEGORY_%s,\n        .contestComboStarterId = 0,\n        .contestComboMoves = {0},\n        .battleAnimScript = gBattleAnimMove_%s,\n    },\n\n' % (m['contest'][1], m['anim'])
sub('src/data/moves_info.h', '    [MOVE_BREAKNECK_BLITZ] =\n', txt + '    [MOVE_BREAKNECK_BLITZ] =\n')
q = re.search(r'    \[MOVE_EMBER_RUSH\] = COMPOUND_STRING\("[^"]*"\),\n', load(NDE)).group(0)
sub(NDE, q, q + ''.join('    [MOVE_%s] = COMPOUND_STRING("%s"),\n' % (m['key'], m['de']) for m in MOVES))
sub(DDE, '    [MOVE_BREAKNECK_BLITZ] = COMPOUND_STRING(', ''.join(desc('MOVE', m['key'], ['{FONT_NARROW}' + m['descde'][0], m['descde'][1]]) for m in MOVES) + '    [MOVE_BREAKNECK_BLITZ] = COMPOUND_STRING(')
# Ragnarok Fang: the animations of Fire Fang and Ice Fang in a row
AN = 'data/battle_anim_scripts.s'
def script(name):
    q = re.search(r'^gBattleAnimMove_%s::\n(.*?)^\tend\n' % name, load(AN), re.S | re.M)
    return q.group(1)
fire, ice = script('FireFang'), script('IceFang')
assert ':' not in fire + ice, 'the fang scripts have labels'
sub(AN, 'gBattleAnimMove_FireFang::\n', '@ Tourmaline: fire, then ice\ngBattleAnimMove_RagnarokFang::\n' + fire + ice + '\tend\n\ngBattleAnimMove_FireFang::\n')
for p in ('include/battle_anim_scripts.h',):
    s = load(p)
    q = re.search(r'extern const u8 gBattleAnimMove_FireFang\[\];\n', s)
    files[p] = s[:q.end()] + 'extern const u8 gBattleAnimMove_RagnarokFang[]; // Tourmaline\n' + s[q.end():]

# ------------------------------------------------------------------ the ability Sound Cascade
sub('include/constants/abilities.h', '    ABILITY_VENOM_GILLS,\n', '    ABILITY_VENOM_GILLS,\n    ABILITY_SOUND_CASCADE, // Tourmaline: the instrument dragons\n')
sub('src/data/abilities.h', '    [ABILITY_CHARGED_WEB] =\n', '''    [ABILITY_SOUND_CASCADE] =
    {
        .name = _("Sound Cascade"),
        .description = COMPOUND_STRING("Sound moves in a row grow stronger each time."),
        .aiRating = 7,
    },

    [ABILITY_CHARGED_WEB] =
''')
sub(NDE, '    [ABILITY_VENOM_GILLS] = COMPOUND_STRING("Giftkiemen"),\n', '    [ABILITY_VENOM_GILLS] = COMPOUND_STRING("Giftkiemen"),\n    [ABILITY_SOUND_CASCADE] = COMPOUND_STRING("Klangkaskade"),\n')
sub(DDE, '    [ABILITY_CHARGED_WEB] = COMPOUND_STRING(\n', '    [ABILITY_SOUND_CASCADE] = COMPOUND_STRING(\n        "{FONT_NARROWER}Schall-Attacken in Folge werden jedes Mal um 20 % stärker."),\n    [ABILITY_CHARGED_WEB] = COMPOUND_STRING(\n')
sub('include/tourmaline_mega_abilities.h', 'void Tourmaline_EnlightenClear(u32 battler);\n', '''void Tourmaline_EnlightenClear(u32 battler);

// Sound Cascade (the instrument dragons): every Sound move in a row is 20% stronger, up to 60%
void Tourmaline_CascadeAfterMove(u32 battler, u32 moveType);
u32 Tourmaline_CascadeCount(u32 battler);
''')
MC = 'src/tourmaline_mega_abilities.c'
sub(MC, 'static EWRAM_DATA u8 sEnlightened = 0;                     // Enlighten: one bit per battler\n', 'static EWRAM_DATA u8 sEnlightened = 0;                     // Enlighten: one bit per battler\nstatic EWRAM_DATA u8 sCascade[MAX_BATTLERS_COUNT] = {0};   // Sound Cascade: Sound moves in a row\n')
sub(MC, '    sEnlightened = 0;\n', '    sEnlightened = 0;\n    memset(sCascade, 0, sizeof(sCascade));\n')
s = load(MC)
i = s.index('void Tourmaline_EnlightenClear(u32 battler)')
files[MC] = s[:i] + s[i:].replace('    sEnlightened &= ~(1u << battler);\n', '    sEnlightened &= ~(1u << battler);\n    sCascade[battler] = 0;\n', 1) + '''
// Sound Cascade: counts the Sound moves used in a row (up to 3); any other move ends the chain
void Tourmaline_CascadeAfterMove(u32 battler, u32 moveType)
{
    if (moveType != TYPE_SOUND || GetBattlerAbility(battler) != ABILITY_SOUND_CASCADE)
        sCascade[battler] = 0;
    else if (sCascade[battler] < 3)
        sCascade[battler]++;
}

u32 Tourmaline_CascadeCount(u32 battler)
{
    return sCascade[battler];
}
'''
sub('src/battle_move_resolution.c', '                Tourmaline_EnlightenAfterMove(cv->battlerAtk, cv->move);\n', '                Tourmaline_EnlightenAfterMove(cv->battlerAtk, cv->move);\n                Tourmaline_CascadeAfterMove(cv->battlerAtk, gLastUsedMoveType[cv->battlerAtk]);\n')
sub('src/battle_util.c', '    case ABILITY_ENLIGHTEN: // Tourmaline: the new Grass starters\n', '''    case ABILITY_SOUND_CASCADE: // Tourmaline: the instrument dragons
        if (moveType == TYPE_SOUND)
           modifier = uq4_12_multiply(modifier, UQ_4_12(1.0) + Tourmaline_CascadeCount(battlerAtk) * UQ_4_12(0.2));
        break;
    case ABILITY_ENLIGHTEN: // Tourmaline: the new Grass starters
''')

# ------------------------------------------------------------------ wild places
W = 'src/data/wild_encounters.json'
s = load(W)
PLACES = {'gRoute101': {0: 'TOXIKIT', 4: 'TOXIKIT', 2: 'HOOPLET', 7: 'HOOPLET'}, 'gRoute102': {1: 'TOXIKIT', 3: 'HOOPLET'}, 'gRoute103': {1: 'TOXIKIT', 2: 'HOOPLET'},
          'gRoute104': {2: 'TOXIKIT', 7: 'HOOPLET'}, 'gRoute116': {0: 'TOXIKIT', 5: 'HOOPLET'}, 'gMeteorFalls_B1F_2R': {4: 'CHIMELET'}}
for label, slots in PLACES.items():
    i = s.index('"base_label": "%s"' % label)
    a = s.index('"land_mons"', i); b = s.index(']', a)
    n = [-1]
    def rep(q):
        n[0] += 1
        return '"species": "SPECIES_%s"' % slots[n[0]] if n[0] in slots else q.group(0)
    s = s[:a] + re.sub(r'"species": "SPECIES_\w+"', rep, s[a:b]) + s[b:]
    assert n[0] == 11, (label, n)
files[W] = s

# ------------------------------------------------------------------ secret code ETERNIA
SC = 'src/data/tourmaline_secret_codes.h'
s = load(SC)
assert '"ETERNIA"' not in s
n = len(re.findall(r'^    // \d+$', s, re.M))
code = '''    // %d
    {
        .code = COMPOUND_STRING("ETERNIA"),
        .rewards =
        {
%s        },
        .message = COMPOUND_STRING("The new Pokémon of Eternia\\nwant to travel with you."),
        .messageDE = COMPOUND_STRING("Die neuen Pokémon von Eternia\\nwollen mit dir reisen."),
    },
''' % (n, ''.join('            GIFT_MON(SPECIES_%s, 5),\n' % k for k in ('FERNAWN', 'KINDLUP', 'GILLKIN', 'TOXIKIT', 'HOOPLET', 'CHIMELET')))
i = s.rindex('};')
files[SC] = s[:i] + code + s[i:]

# ------------------------------------------------------------------ the hand lists of the German generators
H = 'dev_scripts/tourmaline/german_hand_species.py'
files[H] = load(H).rstrip('\n') + '\n\n# Tourmaline: the new Pokemon of Eternia (texts from eternia_mons/mon_data.py)\nHAND_SPECIES.update({\n' + ''.join("    '%s': %r,\n" % (m['key'], m['dexde']) for m in MONS + MEGAS) + '})\n'
H = 'dev_scripts/tourmaline/german_hand_names.py'
files[H] = load(H).rstrip('\n') + '\n\n# Tourmaline: the new Pokemon of Eternia\nHAND_NAMES.update({\n' + ''.join("    'SPECIES_%s': %r,\n" % (m['key'], m['de']) for m in NEW) + ''.join("    'MOVE_%s': %r,\n" % (m['key'], m['de']) for m in MOVES) + "    'ABILITY_SOUND_CASCADE': 'Klangkaskade',\n})\n"

for p, t in files.items():
    open(p, 'w', encoding='utf-8', newline='\r\n' if p.endswith('.pal') else None).write(t)
print('patched', len(files), 'files;', len(pairs), 'Mega cries')
