#!/usr/bin/env python3
"""Tourmaline: nine new starters (three lines) with three Megas and three new abilities.

Grass:  Lotling -> Lotari -> Mandalotus (Grass/Psychic), hidden ability Enlighten
Fire:   Emberkit -> Cinderlynx -> Frostblaze (Fire/Ice), hidden ability Frostfire
Water:  Finnip -> Reeflance -> Toxirion (Water/Poison), hidden ability Venom Spines
Megas:  Mandalotus (Psychic Surge), Frostblaze (Aurora Glow), Toxirion (Toxic Surge)

They replace Treecko, Torchic and Mudkip as Prof. Zeder's starters and in the rival's teams.
Graphics come from make_starters_gfx.py (which also writes gfx_info.json), cries from
make_starter_cries.py. The dex bits of the new national numbers are stored at the end of
SaveBlock1, so old saves stay valid. Run from the repository root. Writes nothing if a step fails.
"""
import re, sys, json, os

HERE = os.path.dirname(os.path.abspath(__file__))
files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]
def sub(p, old, new, count=1):
    n = load(p).count(old)
    if n != count:
        sys.exit(f'{p}: expected {count} match, found {n}:\n{old[:300]}')
    files[p] = files[p].replace(old, new)
def put(p, text):
    files[p] = text

if 'SPECIES_LOTLING' in load('include/constants/species.h'):
    sys.exit('already patched')
for name in ('Enlighten', 'Frostfire', 'Venom Spines'):
    if '_("%s")' % name in load('src/data/abilities.h'):
        sys.exit('ability name exists: ' + name)

INFO = json.load(open(os.path.join(HERE, 'gfx_info.json')))

# ------------------------------------------------------------------ the species
S = [
 dict(key='LOTLING', camel='Lotling', en='Lotling', de='Lotini', dir='lotling', types='TYPE_GRASS',
      stats=[50, 45, 50, 48, 70, 55], ab=('OVERGROW', 'ENLIGHTEN'), evo=(16, 'LOTARI'), ev='SpAttack', evn=1, exp=62,
      cat='Lotus', h=4, w=60, color='GREEN', eggs='EGG_GROUP_FIELD, EGG_GROUP_GRASS', anim='ANIM_V_SQUISH_AND_BOUNCE',
      back='BACK_ANIM_CONCAVE_ARC_SMALL', size='S', elev=0, family='grass',
      dex=['It sits still for hours with its eyes', 'closed. The lotus on its head opens', 'a little more each time it learns', 'something new.'],
      dexde='Es sitzt stundenlang still mit geschlossenen Augen. Die Lotusblüte auf seinem Kopf öffnet sich jedes Mal ein Stück, wenn es etwas Neues lernt.'),
 dict(key='LOTARI', camel='Lotari', en='Lotari', de='Lotari', dir='lotari', types='TYPE_GRASS',
      stats=[65, 55, 65, 62, 88, 70], ab=('OVERGROW', 'ENLIGHTEN'), evo=(36, 'MANDALOTUS'), ev='SpAttack', evn=2, exp=142,
      cat='Meditation', h=10, w=210, color='GREEN', eggs='EGG_GROUP_FIELD, EGG_GROUP_GRASS', anim='ANIM_SWING_CONVEX',
      back='BACK_ANIM_CONCAVE_ARC_SMALL', size='M', elev=0, family='grass',
      dex=['It climbs the highest trees to sit', 'in the morning sun. With its ringed', 'tail it keeps its balance even when', 'it meditates on a thin branch.'],
      dexde='Es klettert auf die höchsten Bäume, um in der Morgensonne zu sitzen. Sein geringelter Schweif hält es auch auf dünnen Ästen im Gleichgewicht.'),
 dict(key='MANDALOTUS', camel='Mandalotus', en='Mandalotus', de='Mandalotus', dir='mandalotus', types='TYPE_GRASS, TYPE_PSYCHIC',
      stats=[85, 70, 85, 80, 115, 95], ab=('OVERGROW', 'ENLIGHTEN'), evo=None, ev='SpAttack', evn=3, exp=265,
      cat='Lotus Sage', h=15, w=480, color='GREEN', eggs='EGG_GROUP_FIELD, EGG_GROUP_GRASS', anim='ANIM_GROW_VIBRATE',
      back='BACK_ANIM_CONCAVE_ARC_LARGE', size='L', elev=4, family='grass', mega='MANDALOTUS_MEGA',
      dex=['It floats above the ground in deep', 'thought. The lotus behind its head', 'glows when it sees the future, and', 'its third eye never closes.'],
      dexde='In tiefe Gedanken versunken schwebt es über dem Boden. Die Lotusblüte hinter seinem Kopf leuchtet, wenn es die Zukunft sieht.'),
 dict(key='EMBERKIT', camel='Emberkit', en='Emberkit', de='Glutling', dir='emberkit', types='TYPE_FIRE',
      stats=[45, 62, 43, 65, 55, 48], ab=('BLAZE', 'FROSTFIRE'), evo=(16, 'CINDERLYNX'), ev='Speed', evn=1, exp=62,
      cat='Ember Kit', h=4, w=50, color='RED', eggs='EGG_GROUP_FIELD', anim='ANIM_V_SQUISH_AND_BOUNCE',
      back='BACK_ANIM_CONCAVE_ARC_SMALL', size='S', elev=0, family='fire',
      dex=['The tufts on its ears burn like', 'little candles. On cold nights it', 'curls up in the snow and melts a', 'warm hollow around itself.'],
      dexde='Die Pinsel an seinen Ohren brennen wie kleine Kerzen. In kalten Nächten rollt es sich im Schnee ein und schmilzt eine warme Mulde.'),
 dict(key='CINDERLYNX', camel='Cinderlynx', en='Cinderlynx', de='Glutluchs', dir='cinderlynx', types='TYPE_FIRE',
      stats=[60, 80, 58, 85, 67, 55], ab=('BLAZE', 'FROSTFIRE'), evo=(36, 'FROSTBLAZE'), ev='Speed', evn=2, exp=142,
      cat='Cinder', h=9, w=240, color='RED', eggs='EGG_GROUP_FIELD', anim='ANIM_H_SHAKE',
      back='BACK_ANIM_CONCAVE_ARC_LARGE', size='M', elev=0, family='fire',
      dex=['It hunts in the snowy mountains.', 'Its collar of embers keeps it warm,', 'and frost forms on its paws without', 'ever hurting it.'],
      dexde='Es jagt in verschneiten Bergen. Sein Kragen aus Glut hält es warm, und an seinen Pfoten bildet sich Reif, ohne ihm zu schaden.'),
 dict(key='FROSTBLAZE', camel='Frostblaze', en='Frostblaze', de='Polarflamm', dir='frostblaze', types='TYPE_FIRE, TYPE_ICE',
      stats=[75, 115, 70, 110, 85, 75], ab=('BLAZE', 'FROSTFIRE'), evo=None, ev='Attack', evn=3, exp=265,
      cat='Polar Flame', h=16, w=880, color='RED', eggs='EGG_GROUP_FIELD', anim='ANIM_GROW_VIBRATE',
      back='BACK_ANIM_CONCAVE_ARC_LARGE', size='L', elev=0, family='fire', mega='FROSTBLAZE_MEGA',
      dex=['Its mane burns hot at the roots and', 'freezes at the tips. Where it walks,', 'fire and ice meet, and the air', 'shimmers in many colours.'],
      dexde='Seine Mähne brennt an den Wurzeln und gefriert an den Spitzen. Wo es geht, treffen Feuer und Eis aufeinander.'),
 dict(key='FINNIP', camel='Finnip', en='Finnip', de='Stachling', dir='finnip', types='TYPE_WATER',
      stats=[55, 55, 58, 45, 55, 50], ab=('TORRENT', 'VENOM_SPINES'), evo=(16, 'REEFLANCE'), ev='HP', evn=1, exp=62,
      cat='Spine Fish', h=3, w=40, color='BLUE', eggs='EGG_GROUP_WATER_2', anim='ANIM_V_SQUISH_AND_BOUNCE',
      back='BACK_ANIM_CONCAVE_ARC_SMALL', size='S', elev=8, family='water',
      dex=['It hides between corals and puffs', 'up its striped fins to look bigger.', 'Its little spines sting, so other', 'fish leave it alone.'],
      dexde='Es versteckt sich zwischen Korallen und spreizt seine gestreiften Flossen, um größer zu wirken. Seine kleinen Stacheln brennen.'),
 dict(key='REEFLANCE', camel='Reeflance', en='Reeflance', de='Rifflanz', dir='reeflance', types='TYPE_WATER',
      stats=[72, 70, 75, 55, 68, 65], ab=('TORRENT', 'VENOM_SPINES'), evo=(36, 'TOXIRION'), ev='HP', evn=2, exp=142,
      cat='Reef Lance', h=11, w=320, color='BLUE', eggs='EGG_GROUP_WATER_2', anim='ANIM_SWING_CONVEX',
      back='BACK_ANIM_CONCAVE_ARC_SMALL', size='M', elev=0, family='water',
      dex=['It guards its reef with the long', 'spine on its head. It stands on its', 'curled tail and fans its fins wide', 'to warn off intruders.'],
      dexde='Mit dem langen Stachel auf dem Kopf bewacht es sein Riff. Es steht auf seinem eingerollten Schwanz und spreizt warnend die Flossen.'),
 dict(key='TOXIRION', camel='Toxirion', en='Toxirion', de='Toxirion', dir='toxirion', types='TYPE_WATER, TYPE_POISON',
      stats=[95, 90, 95, 70, 90, 90], ab=('TORRENT', 'VENOM_SPINES'), evo=None, ev='Defense', evn=3, exp=265,
      cat='Venom Knight', h=20, w=1100, color='BLUE', eggs='EGG_GROUP_WATER_2', anim='ANIM_GROW_VIBRATE',
      back='BACK_ANIM_CONCAVE_ARC_LARGE', size='L', elev=0, family='water', mega='TOXIRION_MEGA',
      dex=['A knight of the deep sea. Its fins', 'spread like a cape, and every spine', 'of its crown holds a poison strong', 'enough to stop a Gyarados.'],
      dexde='Ein Ritter der Tiefsee. Seine Flossen breiten sich wie ein Umhang aus, und jeder Stachel seiner Krone trägt ein starkes Gift.'),
]
MEGAS = [
 dict(key='MANDALOTUS_MEGA', base='MANDALOTUS', camel='MandalotusMega', dir='mandalotus/mega', types='TYPE_GRASS, TYPE_PSYCHIC',
      stats=[85, 80, 100, 95, 150, 120], ability='PSYCHIC_SURGE', stone='MANDALOTUSITE', stone_en='Mandalotusite', stone_de='Mandalotusnit',
      h=18, w=520, elev=4, icon=((136, 56, 168), (240, 184, 248)), icon2=((24, 88, 80), (160, 232, 200)),
      dex=['Its third eye opens and it rises on', 'a throne of a thousand petals. Its', 'thoughts alone can bend the field', 'around it.'],
      dexde='Sein drittes Auge öffnet sich, und es schwebt auf einem Thron aus tausend Blütenblättern. Seine Gedanken verändern das Kampffeld.'),
 dict(key='FROSTBLAZE_MEGA', base='FROSTBLAZE', camel='FrostblazeMega', dir='frostblaze/mega', types='TYPE_FIRE, TYPE_ICE',
      stats=[75, 145, 80, 130, 115, 85], ability='AURORA_GLOW', stone='FROSTBLAZITE', stone_en='Frostblazite', stone_de='Polarflammnit',
      h=18, w=960, elev=0, icon=((48, 200, 168), (168, 104, 232)), icon2=((216, 112, 40), (252, 212, 128)),
      dex=['Its mane turns into a burning', 'aurora. The sky above it glows', 'green and violet, and the cold light', 'makes its attacks even fiercer.'],
      dexde='Seine Mähne wird zu einem brennenden Polarlicht. Der Himmel über ihm leuchtet grün und violett, und seine Angriffe werden noch wilder.'),
 dict(key='TOXIRION_MEGA', base='TOXIRION', camel='ToxirionMega', dir='toxirion/mega', types='TYPE_WATER, TYPE_POISON',
      stats=[95, 115, 115, 80, 115, 110], ability='TOXIC_SURGE', stone='TOXIRIONITE', stone_en='Toxirionite', stone_de='Toxirionit',
      h=22, w=1250, elev=0, icon=((120, 40, 160), (200, 104, 232)), icon2=((24, 48, 112), (144, 192, 240)),
      dex=['A crown of venom spines rises from', 'its head, and a poison cloud drifts', 'around it. The whole field becomes', 'toxic where it fights.'],
      dexde='Eine Krone aus Giftstacheln wächst aus seinem Kopf, und eine Giftwolke umgibt es. Wo es kämpft, wird das ganze Feld giftig.'),
]
ALL = S + MEGAS
BYKEY = {s['key']: s for s in S}

LEARN = {
 'grass1': [(1, 'POUND'), (1, 'LEER'), (3, 'ABSORB'), (6, 'CONFUSION'), (9, 'LEAFAGE'), (12, 'MEDITATE'), (15, 'MEGA_DRAIN')],
 'fire1': [(1, 'SCRATCH'), (1, 'TAIL_WHIP'), (3, 'EMBER'), (6, 'POWDER_SNOW'), (9, 'QUICK_ATTACK'), (12, 'BITE'), (15, 'FLAME_WHEEL')],
 'water1': [(1, 'TACKLE'), (1, 'WATER_GUN'), (3, 'POISON_STING'), (6, 'BUBBLE'), (9, 'AQUA_JET'), (12, 'ACID'), (15, 'BUBBLE_BEAM')],
}
LEVELUP = {
 'LOTLING': LEARN['grass1'] + [(18, 'MAGICAL_LEAF'), (21, 'PSYBEAM'), (24, 'SYNTHESIS'), (27, 'GIGA_DRAIN'), (30, 'CALM_MIND'),
                               (33, 'ZEN_HEADBUTT'), (36, 'ENERGY_BALL'), (39, 'PSYCHIC'), (42, 'PETAL_DANCE')],
 'LOTARI': LEARN['grass1'] + [(20, 'MAGICAL_LEAF'), (24, 'PSYBEAM'), (28, 'SYNTHESIS'), (32, 'GIGA_DRAIN'), (36, 'CALM_MIND'),
                              (40, 'ZEN_HEADBUTT'), (44, 'ENERGY_BALL'), (48, 'PSYCHIC'), (52, 'PETAL_DANCE')],
 'MANDALOTUS': [(0, 'PSYSHOCK')] + LEARN['grass1'] + [(20, 'MAGICAL_LEAF'), (24, 'PSYBEAM'), (28, 'SYNTHESIS'), (32, 'GIGA_DRAIN'),
                (38, 'CALM_MIND'), (42, 'ZEN_HEADBUTT'), (46, 'ENERGY_BALL'), (50, 'PSYCHIC'), (54, 'GRASSY_TERRAIN'),
                (58, 'PETAL_DANCE'), (62, 'EXPANDING_FORCE'), (66, 'LEAF_STORM')],
 'EMBERKIT': LEARN['fire1'] + [(18, 'ICE_SHARD'), (21, 'FIRE_FANG'), (24, 'FURY_SWIPES'), (27, 'ICE_FANG'), (30, 'SLASH'),
                               (33, 'FLAMETHROWER'), (36, 'CRUNCH'), (39, 'FLARE_BLITZ')],
 'CINDERLYNX': LEARN['fire1'] + [(20, 'ICE_SHARD'), (24, 'FIRE_FANG'), (28, 'FURY_SWIPES'), (32, 'ICE_FANG'), (36, 'SLASH'),
                                 (40, 'FIRE_LASH'), (44, 'CRUNCH'), (48, 'FLAMETHROWER'), (52, 'FLARE_BLITZ')],
 'FROSTBLAZE': [(0, 'ICICLE_CRASH')] + LEARN['fire1'] + [(20, 'ICE_SHARD'), (24, 'FIRE_FANG'), (28, 'FURY_SWIPES'), (32, 'ICE_FANG'),
                (38, 'SLASH'), (42, 'FIRE_LASH'), (46, 'CRUNCH'), (50, 'TRIPLE_AXEL'), (54, 'FLAMETHROWER'), (58, 'FREEZE_DRY'),
                (62, 'FLARE_BLITZ')],
 'FINNIP': LEARN['water1'] + [(18, 'WATER_PULSE'), (21, 'VENOSHOCK'), (24, 'PIN_MISSILE'), (27, 'AQUA_TAIL'), (30, 'TOXIC_SPIKES'),
                              (33, 'POISON_JAB'), (36, 'LIQUIDATION'), (39, 'HYDRO_PUMP')],
 'REEFLANCE': LEARN['water1'] + [(20, 'WATER_PULSE'), (24, 'VENOSHOCK'), (28, 'PIN_MISSILE'), (32, 'AQUA_TAIL'), (36, 'TOXIC_SPIKES'),
                                 (40, 'POISON_JAB'), (44, 'LIQUIDATION'), (48, 'BARB_BARRAGE'), (52, 'HYDRO_PUMP')],
 'TOXIRION': [(0, 'SLUDGE_WAVE')] + LEARN['water1'] + [(20, 'WATER_PULSE'), (24, 'VENOSHOCK'), (28, 'PIN_MISSILE'), (32, 'AQUA_TAIL'),
              (38, 'TOXIC_SPIKES'), (42, 'POISON_JAB'), (46, 'BARB_BARRAGE'), (50, 'LIQUIDATION'), (54, 'GUNK_SHOT'),
              (58, 'BANEFUL_BUNKER'), (62, 'HYDRO_PUMP')],
}
COMMON = ['TOXIC', 'HIDDEN_POWER', 'PROTECT', 'FRUSTRATION', 'RETURN', 'DOUBLE_TEAM', 'FACADE', 'SECRET_POWER', 'REST', 'ATTRACT',
          'ENDURE', 'MIMIC', 'SLEEP_TALK', 'SNORE', 'SUBSTITUTE', 'SWAGGER', 'DOUBLE_EDGE', 'BODY_SLAM']
TEACH = {
 'grass': COMMON + ['CALM_MIND', 'BULLET_SEED', 'SUNNY_DAY', 'TAUNT', 'LIGHT_SCREEN', 'GIGA_DRAIN', 'SAFEGUARD', 'SOLAR_BEAM',
                    'IRON_TAIL', 'DIG', 'PSYCHIC', 'SHADOW_BALL', 'BRICK_BREAK', 'REFLECT', 'AERIAL_ACE', 'SKILL_SWAP', 'SNATCH',
                    'CUT', 'FLASH', 'STRENGTH', 'ROCK_SMASH', 'DREAM_EATER', 'SEISMIC_TOSS', 'THUNDER_WAVE', 'METRONOME'],
 'fire': COMMON + ['ROAR', 'SUNNY_DAY', 'TAUNT', 'ICE_BEAM', 'BLIZZARD', 'HAIL', 'IRON_TAIL', 'DIG', 'BRICK_BREAK', 'FLAMETHROWER',
                   'FIRE_BLAST', 'AERIAL_ACE', 'THIEF', 'OVERHEAT', 'BULK_UP', 'CUT', 'STRENGTH', 'ROCK_SMASH', 'ICY_WIND'],
 'water': COMMON + ['WATER_PULSE', 'HAIL', 'TAUNT', 'ICE_BEAM', 'BLIZZARD', 'RAIN_DANCE', 'SLUDGE_BOMB', 'TORMENT', 'THIEF',
                    'SURF', 'WATERFALL', 'DIVE', 'ICY_WIND'],
}
TEACH_FINAL = {'grass': ['HYPER_BEAM'], 'fire': ['HYPER_BEAM', 'EARTHQUAKE'], 'water': ['HYPER_BEAM', 'BRICK_BREAK', 'EARTHQUAKE']}
SCALE = {'S': (541, 19, 256, 0), 'M': (366, 7, 256, 0), 'L': (256, 0, 290, 1)}
STAT_FIELDS = ['baseHP', 'baseAttack', 'baseDefense', 'baseSpeed', 'baseSpAttack', 'baseSpDefense']


def c_lines(lines, indent):
    return '\n'.join(indent + '"%s%s"' % (l.replace('"', '\\"'), '\\n' if i < len(lines) - 1 else '') for i, l in enumerate(lines))


def wrap_de(text, width=38):
    lines, cur = [], ''
    for w in text.split():
        if cur and len(cur) + 1 + len(w) > width:
            lines.append(cur); cur = w
        else:
            cur = (cur + ' ' + w).strip()
    lines.append(cur)
    assert len(lines) <= 4, text
    return lines


# ------------------------------------------------------------------ constants
first = 1603
order = [s['key'] for s in S] + [m['key'] for m in MEGAS]
sub('include/constants/species.h', '    SPECIES_FLAMIGO_MEGA = 1602,\n',
    '    SPECIES_FLAMIGO_MEGA = 1602,\n    // Tourmaline: the new starters of Eternia and their Megas\n'
    + ''.join('    SPECIES_%s = %d,\n' % (k, first + i) for i, k in enumerate(order)))

D = 'include/constants/pokedex.h'
sub(D, '    NATIONAL_DEX_PECHARUNT,\n};', '    NATIONAL_DEX_PECHARUNT,\n    // Tourmaline: the new starters of Eternia\n'
    + ''.join('    NATIONAL_DEX_%s,\n' % s['key'] for s in S) + '};')
sub(D, '    #define NATIONAL_DEX_COUNT  NATIONAL_DEX_PECHARUNT\n', '    #define NATIONAL_DEX_COUNT  NATIONAL_DEX_TOXIRION // Tourmaline: the new starters\n')
sub(D, '#define FOREACH_SPECIES_IN_HOENN_DEX_ORDER(F) \\\n    F(TREECKO) \\\n',
    '#define FOREACH_SPECIES_IN_HOENN_DEX_ORDER(F) \\\n' + ''.join('    F(%s) \\\n' % s['key'] for s in S) + '    F(TREECKO) \\\n')

# ------------------------------------------------------------------ dex flags past Pecharunt live at the end of SaveBlock1
G = 'include/global.h'
sub(G, '#define NUM_DEX_FLAG_BYTES ROUND_BITS_TO_BYTES(POKEMON_SLOTS_NUMBER)\n',
    '// Tourmaline: the dex flags stay as big as before the new starters, so old saves keep working.\n'
    '// National numbers past Pecharunt keep their bits in tourmalineDexSeen2/Caught2 (end of SaveBlock1).\n'
    '#define NUM_DEX_FLAG_BYTES ROUND_BITS_TO_BYTES(NATIONAL_DEX_PECHARUNT + 1)\n'
    '#define NUM_DEX_FLAG_BYTES_EXTRA 8\n')
sub(G, '    u8 tourmalineRaidBits2[(TOURMALINE_MAX_RAIDS - TOURMALINE_FIRST_RAIDS) / 8];\n',
    '    u8 tourmalineRaidBits2[(TOURMALINE_MAX_RAIDS - TOURMALINE_FIRST_RAIDS) / 8];\n'
    '    u8 tourmalineDexSeen2[NUM_DEX_FLAG_BYTES_EXTRA];\n    u8 tourmalineDexCaught2[NUM_DEX_FLAG_BYTES_EXTRA];\n')
PX = 'src/pokedex.c'
sub(PX, '''    u32 index, bit, mask;
    s8 retVal = 0;

    nationalDexNo--;
    index = nationalDexNo / 8;
    bit = nationalDexNo % 8;
    mask = 1 << bit;

    switch (caseID)
    {
    case FLAG_GET_SEEN:
        retVal = ((gSaveBlock1Ptr->dexSeen[index] & mask) != 0);
        break;
    case FLAG_GET_CAUGHT:
         retVal = ((gSaveBlock1Ptr->dexCaught[index] & mask) != 0);
        break;
    case FLAG_SET_SEEN:
        gSaveBlock1Ptr->dexSeen[index] |= mask;
        break;
    case FLAG_SET_CAUGHT:
        gSaveBlock1Ptr->dexCaught[index] |= mask;
        break;
    }''', '''    u32 index, bit, mask;
    s8 retVal = 0;
    u8 *seen, *caught;

    nationalDexNo--;
    index = nationalDexNo / 8;
    bit = nationalDexNo % 8;
    mask = 1 << bit;

    // Tourmaline: the new starters keep their bits at the end of SaveBlock1
    if (index < NUM_DEX_FLAG_BYTES)
    {
        seen = &gSaveBlock1Ptr->dexSeen[index];
        caught = &gSaveBlock1Ptr->dexCaught[index];
    }
    else if (index - NUM_DEX_FLAG_BYTES < NUM_DEX_FLAG_BYTES_EXTRA)
    {
        seen = &gSaveBlock1Ptr->tourmalineDexSeen2[index - NUM_DEX_FLAG_BYTES];
        caught = &gSaveBlock1Ptr->tourmalineDexCaught2[index - NUM_DEX_FLAG_BYTES];
    }
    else
    {
        return 0;
    }

    switch (caseID)
    {
    case FLAG_GET_SEEN:
        retVal = ((*seen & mask) != 0);
        break;
    case FLAG_GET_CAUGHT:
         retVal = ((*caught & mask) != 0);
        break;
    case FLAG_SET_SEEN:
        *seen |= mask;
        break;
    case FLAG_SET_CAUGHT:
        *caught |= mask;
        break;
    }''')
sub(PX, '''    for (i = 0; i < NUM_DEX_FLAG_BYTES; i++)
    {
        gSaveBlock1Ptr->dexCaught[i] = 0;
        gSaveBlock1Ptr->dexSeen[i] = 0;
    }
''', '''    for (i = 0; i < NUM_DEX_FLAG_BYTES; i++)
    {
        gSaveBlock1Ptr->dexCaught[i] = 0;
        gSaveBlock1Ptr->dexSeen[i] = 0;
    }
    for (i = 0; i < NUM_DEX_FLAG_BYTES_EXTRA; i++)
    {
        gSaveBlock1Ptr->tourmalineDexCaught2[i] = 0;
        gSaveBlock1Ptr->tourmalineDexSeen2[i] = 0;
    }
''')
for p in ('src/new_game.c', 'src/debug.c'):
    sub(p, '    memset(&gSaveBlock1Ptr->dexSeen, 0, sizeof(gSaveBlock1Ptr->dexSeen));\n',
        '    memset(&gSaveBlock1Ptr->dexSeen, 0, sizeof(gSaveBlock1Ptr->dexSeen));\n'
        '    memset(&gSaveBlock1Ptr->tourmalineDexCaught2, 0, sizeof(gSaveBlock1Ptr->tourmalineDexCaught2));\n'
        '    memset(&gSaveBlock1Ptr->tourmalineDexSeen2, 0, sizeof(gSaveBlock1Ptr->tourmalineDexSeen2));\n')

# ------------------------------------------------------------------ Pokedex sort orders
O = 'src/data/pokemon/pokedex_orders.h'
parts = re.split(r'(const enum NationalDexOrder gPokedexOrder_\w+\[\] =\n\{\n)', load(O))
assert len(parts) == 7, len(parts)


def alpha_insert(body):
    lines = body.split('\n')
    for s in S:
        new = '    NATIONAL_DEX_%s,' % s['key']
        for i, ln in enumerate(lines):
            m = re.match(r'    NATIONAL_DEX_(\w+),', ln)
            if m and m.group(1) > s['key']:
                lines.insert(i, new)
                break
        else:
            sys.exit('alphabetical: no place for ' + s['key'])
    return '\n'.join(lines)


NEAR = {'LOTLING': 'TREECKO', 'LOTARI': 'GROVYLE', 'MANDALOTUS': 'SCEPTILE', 'EMBERKIT': 'TORCHIC', 'CINDERLYNX': 'COMBUSKEN',
        'FROSTBLAZE': 'BLAZIKEN', 'FINNIP': 'MUDKIP', 'REEFLANCE': 'MARSHTOMP', 'TOXIRION': 'SWAMPERT'}


def near_insert(body):
    for k, ref in NEAR.items():
        old = '    NATIONAL_DEX_%s,\n' % ref
        assert body.count(old) == 1, (ref, body.count(old))
        body = body.replace(old, old + '    NATIONAL_DEX_%s,\n' % k)
    return body


parts[2] = alpha_insert(parts[2])
parts[4] = near_insert(parts[4])
parts[6] = near_insert(parts[6])
put(O, ''.join(parts))

# ------------------------------------------------------------------ cries
sub('include/constants/cries.h', '#endif //P_FAMILY_PECHARUNT\n    CRY_COUNT,', '#endif //P_FAMILY_PECHARUNT\n    // Tourmaline: the new starters\n'
    + ''.join('    CRY_%s,\n' % s['key'] for s in S) + '    CRY_COUNT,')
cries = '\n@ Tourmaline: the new starters\n' + ''.join('''	.align 2
Cry_%s::
.if TESTING == FALSE
	.incbin "sound/direct_sound_samples/cries/%s.bin"
.endif
''' % (s['camel'], s['dir']) for s in S)
sub('sound/direct_sound_data.inc', '.endif @ P_FAMILY_PECHARUNT\n', '.endif @ P_FAMILY_PECHARUNT\n' + cries)
CT = 'sound/cry_tables.inc'
sub(CT, '	cry Cry_Pecharunt\n.endif @ P_FAMILY_PECHARUNT\n', '	cry Cry_Pecharunt\n.endif @ P_FAMILY_PECHARUNT\n' + ''.join('	cry Cry_%s\n' % s['camel'] for s in S))
sub(CT, '	cry_reverse Cry_Pecharunt\n.endif @ P_FAMILY_PECHARUNT\n', '	cry_reverse Cry_Pecharunt\n.endif @ P_FAMILY_PECHARUNT\n' + ''.join('	cry_reverse Cry_%s\n' % s['camel'] for s in S))

# ------------------------------------------------------------------ graphics declarations
GP = 'src/data/graphics/pokemon.h'
gfx = '\n// Tourmaline: the new starters of Eternia and their Megas\n'
for s in ALL:
    n, d = s['camel'], s['dir']
    gfx += ('    const u32 gMonFrontPic_%s[] = INCGFX_U32("graphics/pokemon/%s/anim_front.png", ".4bpp.smol");\n'
            '    const u16 gMonPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/normal.pal", ".gbapal");\n'
            '    const u32 gMonBackPic_%s[] = INCGFX_U32("graphics/pokemon/%s/back.png", ".4bpp.smol");\n'
            '    const u16 gMonShinyPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/shiny.pal", ".gbapal");\n'
            '    const u8 gMonIcon_%s[] = INCGFX_U8("graphics/pokemon/%s/icon.png", ".4bpp.rlfast");\n') % (n, d, n, d, n, d, n, d, n, d)
    if s in S:
        gfx += ('#if P_FOOTPRINTS\n    const u8 gMonFootprint_%s[] = INCGFX_U8("graphics/pokemon/%s/footprint.png", ".1bpp");\n#endif\n'
                '#if OW_POKEMON_OBJECT_EVENTS\n'
                '    const u32 gObjectEventPic_%s[] = INCGFX_COMP("graphics/pokemon/%s/overworld.png", ".4bpp", "-mwidth 4 -mheight 4");\n'
                '#if OW_PKMN_OBJECTS_SHARE_PALETTES == FALSE\n'
                '    const u16 gOverworldPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/overworld_normal.pal", ".gbapal");\n'
                '    const u16 gShinyOverworldPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/overworld_shiny.pal", ".gbapal");\n'
                '#endif\n#endif\n') % (n, d, n, d, n, d, n, d)
put(GP, load(GP).rstrip('\n') + '\n' + gfx)

# ------------------------------------------------------------------ learnsets and follower pics (included by pokemon.c)
LD = 'src/data/pokemon/tourmaline_starters_data.h'
t = '// Tourmaline: learnsets and follower pictures of the new starters (dev_scripts/tourmaline/starters/patch_new_starters.py)\n\n'
for s in S:
    t += 'static const struct LevelUpMove s%sLevelUpLearnset[] = {\n' % s['camel']
    t += ''.join('    LEVEL_UP_MOVE(%2d, MOVE_%s),\n' % (lv, mv) for lv, mv in LEVELUP[s['key']])
    t += '    LEVEL_UP_END\n};\n\n'
    moves = TEACH[s['family']] + (TEACH_FINAL[s['family']] if s['evo'] is None else [])
    t += 'static const u16 s%sTeachableLearnset[] = {\n' % s['camel'] + ''.join('    MOVE_%s,\n' % m for m in sorted(set(moves))) + '    MOVE_UNAVAILABLE,\n};\n\n'
t += '#if OW_POKEMON_OBJECT_EVENTS\n'
for s in S:
    t += 'static const struct SpriteFrameImage sPicTable_%s[] = {\n    overworld_ascending_frames(gObjectEventPic_%s, 4, 4),\n};\n' % (s['camel'], s['camel'])
t += '#endif //OW_POKEMON_OBJECT_EVENTS\n'
put(LD, t)
sub('src/pokemon.c', '#include "data/object_events/object_event_pic_tables_followers.h"\n',
    '#include "data/object_events/object_event_pic_tables_followers.h"\n#include "data/pokemon/tourmaline_starters_data.h"\n')


# ------------------------------------------------------------------ species entries
def entry(s, m=None):
    base = BYKEY[m['base']] if m else s
    key = m['key'] if m else s['key']
    camel = m['camel'] if m else s['camel']
    info = INFO[key]
    stats = m['stats'] if m else s['stats']
    types = m['types'] if m else s['types']
    if m:
        ab = '{ ABILITY_%s, ABILITY_%s, ABILITY_%s }' % ((m['ability'],) * 3)
    else:
        ab = '{ ABILITY_%s, ABILITY_NONE, ABILITY_%s }' % s['ab']
    sc = SCALE[base['size']]
    elev = m['elev'] if m else s['elev']
    e = '    [SPECIES_%s] =\n    {\n' % key
    e += ''.join('        .%-13s = %d,\n' % (f, v) for f, v in zip(STAT_FIELDS, stats))
    e += '        .types = MON_TYPES(%s),\n' % types
    e += '        .catchRate = 45,\n'
    e += '        .expYield = %d,\n' % (315 if m else s['exp'])
    e += '        .evYield_%s = %d,\n' % (base['ev'], base['evn'])
    e += '        .genderRatio = PERCENT_FEMALE(12.5),\n        .eggCycles = 20,\n        .friendship = STANDARD_FRIENDSHIP,\n'
    e += '        .growthRate = GROWTH_MEDIUM_SLOW,\n'
    e += '        .eggGroups = MON_EGG_GROUPS(%s),\n' % ('EGG_GROUP_NO_EGGS_DISCOVERED' if m else base['eggs'])
    e += '        .abilities = %s,\n' % ab
    e += '        .bodyColor = BODY_COLOR_%s,\n' % base['color']
    e += '        .speciesName = _("%s"),\n' % base['en']
    e += '        .cryId = CRY_%s,\n' % base['key']
    e += '        .natDexNum = NATIONAL_DEX_%s,\n' % base['key']
    e += '        .categoryName = _("%s"),\n' % base['cat']
    e += '        .height = %d,\n        .weight = %d,\n' % ((m['h'], m['w']) if m else (s['h'], s['w']))
    e += '        .description = COMPOUND_STRING(\n%s),\n' % c_lines((m or s)['dex'], '            ')
    e += '        .pokemonScale = %d,\n        .pokemonOffset = %d,\n        .trainerScale = %d,\n        .trainerOffset = %d,\n' % sc
    e += '        .frontPic = gMonFrontPic_%s,\n' % camel
    e += '        .frontPicSize = MON_COORDS_SIZE(%d, %d),\n' % tuple(info['front_size'])
    e += '        .frontPicYOffset = %d,\n' % info['front_y']
    e += ('        .frontAnimFrames = ANIM_FRAMES(\n            ANIMCMD_FRAME(0, 8),\n            ANIMCMD_FRAME(1, 18),\n'
          '            ANIMCMD_FRAME(0, 8),\n            ANIMCMD_FRAME(1, 18),\n            ANIMCMD_FRAME(0, 4),\n        ),\n')
    e += '        .frontAnimId = %s,\n' % base['anim']
    if elev:
        e += '        .enemyMonElevation = %d,\n' % elev
    e += '        .backPic = gMonBackPic_%s,\n' % camel
    e += '        .backPicSize = MON_COORDS_SIZE(%d, %d),\n' % tuple(info['back_size'])
    e += '        .backPicYOffset = %d,\n' % info['back_y']
    e += '        .backAnimId = %s,\n' % base['back']
    e += '        .palette = gMonPalette_%s,\n        .shinyPalette = gMonShinyPalette_%s,\n' % (camel, camel)
    e += '        .iconSprite = gMonIcon_%s,\n        .iconPalIndex = %d,\n' % (camel, info['icon_pal'])
    e += '        SHADOW(0, %d, SHADOW_SIZE_%s)\n' % (6 if base['size'] == 'S' else 10, {'S': 'S', 'M': 'M', 'L': 'L'}[base['size']])
    if not m:
        e += '        FOOTPRINT(%s)\n' % camel
        e += ('        OVERWORLD(\n            sPicTable_%s,\n            SIZE_32x32,\n            SHADOW_SIZE_M,\n            TRACKS_%s,\n'
              '            sAnimTable_Following,\n            gOverworldPalette_%s,\n            gShinyOverworldPalette_%s\n        )\n') % (
              camel, 'NONE' if s['key'] in ('FINNIP', 'MANDALOTUS') else 'FOOT', camel, camel)
    e += '        .levelUpLearnset = s%sLevelUpLearnset,\n' % base['camel']
    e += '        .teachableLearnset = s%sTeachableLearnset,\n' % base['camel']
    if m:
        e += '        .isMegaEvolution = TRUE,\n'
    if base['key'] in ('MANDALOTUS', 'FROSTBLAZE', 'TOXIRION'):
        e += '        .formSpeciesIdTable = s%sFormSpeciesIdTable,\n        .formChangeTable = s%sFormChangeTable,\n' % (base['camel'], base['camel'])
    if not m and s['evo']:
        e += '        .evolutions = EVOLUTION({EVO_LEVEL, %d, SPECIES_%s}),\n' % s['evo']
    e += '    },\n\n'
    return e


SP = 'src/data/pokemon/species_info/tourmaline_starters.h'
t = '// Tourmaline: the new starters of Eternia and their Megas (dev_scripts/tourmaline/starters/patch_new_starters.py)\n\n'
for s in S:
    t += entry(s)
    if s.get('mega'):
        t += '#if P_MEGA_EVOLUTIONS\n' + entry(None, [m for m in MEGAS if m['key'] == s['mega']][0]) + '#endif //P_MEGA_EVOLUTIONS\n\n'
put(SP, t)
sub('src/data/pokemon/species_info.h', '    #include "species_info/gen_9_families.h"\n',
    '    #include "species_info/gen_9_families.h"\n    #include "species_info/tourmaline_starters.h"\n')

# ------------------------------------------------------------------ form tables
FS = 'src/data/pokemon/form_species_tables.h'
add = '\n// Tourmaline: the new starters\n'
FC = 'src/data/pokemon/form_change_tables.h'
fc = '\n// Tourmaline: the Megas of the new starters\n'
for m in MEGAS:
    b = BYKEY[m['base']]
    add += 'static const u16 s%sFormSpeciesIdTable[] = {\n    SPECIES_%s,\n#if P_MEGA_EVOLUTIONS\n    SPECIES_%s,\n#endif\n    FORM_SPECIES_END,\n};\n\n' % (b['camel'], b['key'], m['key'])
    fc += '''
static const struct FormChange s%sFormChangeTable[] =
{
#if P_MEGA_EVOLUTIONS
    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_%s, ITEM_%s},
#if B_FAINTING_KEEPS_FORM >= GEN_CHAMPIONS
    {FORM_CHANGE_FAINT,                      SPECIES_%s, DONT_REVERT_FORM_AFTER_FAINTING_IN_BATTLE},
#else
    {FORM_CHANGE_FAINT,                      SPECIES_%s},
#endif
    {FORM_CHANGE_END_BATTLE,                 SPECIES_%s},
#endif
    {FORM_CHANGE_TERMINATOR},
};
''' % (b['camel'], m['key'], m['stone'], b['key'], b['key'], b['key'])
put(FS, load(FS).rstrip('\n') + '\n' + add)
sub(FC, '\n#undef WHEN_LEARNED\n', fc + '\n#undef WHEN_LEARNED\n')

# ------------------------------------------------------------------ Mega Stones
sub('include/constants/items.h', '    ITEM_FLAMIGONITE = 937,\n',
    '    ITEM_FLAMIGONITE = 937,\n' + ''.join('    ITEM_%s = %d,\n' % (m['stone'], 938 + i) for i, m in enumerate(MEGAS)))
entries, pals, externs, de_names, de_descs = '', '', '', '', ''
for m in MEGAS:
    b = BYKEY[m['base']]
    camel = ''.join(w.capitalize() for w in m['stone'].split('_'))
    entries += '''
    [ITEM_%s] =
    {
        .name = ITEM_NAME("%s"),
        .price = 0,
        .holdEffect = HOLD_EFFECT_MEGA_STONE,
        .description = COMPOUND_STRING(
            "This stone enables\\n"
            "%s to\\n"
            "Mega Evolve in battle."),
        .pocket = POCKET_ITEMS,
        .sortType = ITEM_TYPE_MEGA_STONE,
        .type = ITEM_USE_BAG_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_CannotUse,
        .flingPower = 80,
        .iconPic = gItemIcon_TourmalineMegaStone,
        .iconPalette = gItemIconPalette_%s,
    },
''' % (m['stone'], m['stone_en'], b['en'], camel)
    pals += 'const u16 gItemIconPalette_%s[] = INCGFX_U16("graphics/items/icon_palettes/%s.pal", ".gbapal");\n' % (camel, m['stone'].lower())
    externs += 'extern const u16 gItemIconPalette_%s[];\n' % camel
    de_names += '    { ITEM_%s, COMPOUND_STRING("%s") },\n' % (m['stone'], m['stone_de'])
    de_descs += ('    [ITEM_%s] = COMPOUND_STRING(\n        "{FONT_NARROWER}Mit diesem Stein kann\\n"\n'
                 '        "%s\\n"\n        "die Mega-Entwicklung vollziehen."),\n') % (m['stone'], b['de'])
sub('src/data/items.h', '        .iconPalette = gItemIconPalette_Flamigonite,\n    },\n', '        .iconPalette = gItemIconPalette_Flamigonite,\n    },\n' + entries)
sub('src/data/graphics/items.h', 'const u16 gItemIconPalette_JadeOrb[]', pals + 'const u16 gItemIconPalette_JadeOrb[]')
sub('include/graphics.h', 'extern const u16 gItemIconPalette_JadeOrb[];\n', 'extern const u16 gItemIconPalette_JadeOrb[];\n' + externs)
sub('src/item.c', '    { ITEM_FLAMIGONITE, COMPOUND_STRING("Flaminknonit") },\n', '    { ITEM_FLAMIGONITE, COMPOUND_STRING("Flaminknonit") },\n' + de_names)
sub('src/tourmaline_descs_de.c', '    [ITEM_NORMAL_GEM] = COMPOUND_STRING(', de_descs + '    [ITEM_NORMAL_GEM] = COMPOUND_STRING(')


def read_pal(p):
    v = open(p).read().split()
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(16)]


basepal = read_pal('graphics/items/icon_palettes/venusaurite.pal')
for m in MEGAS:
    (a_dark, a_light), (b_dark, b_light) = m['icon'], m['icon2']
    pal = list(basepal)
    pal[10], pal[6] = a_dark, a_light
    pal[3], pal[4] = b_dark, b_light
    pal[7] = tuple((x + y) // 2 for x, y in zip(a_light, b_light))
    pal[8] = tuple((x + y) // 2 for x, y in zip(a_dark, b_light))
    files['graphics/items/icon_palettes/%s.pal' % m['stone'].lower()] = 'JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in pal)

# ------------------------------------------------------------------ German names, Pokedex texts
NDE = 'src/tourmaline_names_de.c'
sub(NDE, '    [SPECIES_FLAMIGO_MEGA] = COMPOUND_STRING("Flaminkno"),\n', '    [SPECIES_FLAMIGO_MEGA] = COMPOUND_STRING("Flaminkno"),\n'
    + ''.join('    [SPECIES_%s] = COMPOUND_STRING("%s"),\n' % (k, BYKEY[k.replace('_MEGA', '')]['de']) for k in order))
dex_de = ''.join('    [SPECIES_%s] = COMPOUND_STRING(\n%s),\n' % (s['key'], c_lines(wrap_de(s['dexde']), '        ')) for s in ALL)
sub('src/tourmaline_descs_de.c', '    [SPECIES_ZARUDE] = COMPOUND_STRING(', dex_de + '    [SPECIES_ZARUDE] = COMPOUND_STRING(')
H = 'dev_scripts/tourmaline/german_hand_species.py'
files[H] = (load(H).rstrip('\n') + '\n\n# Tourmaline: the new starters and their Megas\nHAND_SPECIES.update({\n'
            + ''.join("    '%s': %r,\n" % (s['key'], s['dexde']) for s in ALL) + '})\n')
HN = 'dev_scripts/tourmaline/german_hand_names.py'
files[HN] = (load(HN).rstrip('\n') + '\n\n# Tourmaline: the new starters, their Mega Stones and abilities\nHAND_NAMES.update({\n'
             + ''.join("    'SPECIES_%s': %r,\n" % (k, BYKEY[k.replace('_MEGA', '')]['de']) for k in order)
             + ''.join("    'ITEM_%s': %r,\n" % (m['stone'], m['stone_de']) for m in MEGAS)
             + "    'ABILITY_ENLIGHTEN': 'Erleuchtung',\n    'ABILITY_FROSTFIRE': 'Frostglut',\n    'ABILITY_VENOM_SPINES': 'Nesselgift',\n})\n")

# ------------------------------------------------------------------ abilities
sub('include/constants/abilities.h', '    ABILITY_CHARGED_WEB,\n    ABILITIES_COUNT_GEN9,',
    '    ABILITY_CHARGED_WEB,\n    ABILITY_ENLIGHTEN,     // Tourmaline: the new starters\n    ABILITY_FROSTFIRE,\n    ABILITY_VENOM_SPINES,\n    ABILITIES_COUNT_GEN9,')
sub('src/data/abilities.h', '''    [ABILITY_CHARGED_WEB] =
    {
        .name = _("Charged Web"),''', '''    [ABILITY_ENLIGHTEN] =
    {
        .name = _("Enlighten"),
        .description = COMPOUND_STRING("After a status move, its next attack is 1.5x stronger."),
        .aiRating = 6,
    },

    [ABILITY_FROSTFIRE] =
    {
        .name = _("Frostfire"),
        .description = COMPOUND_STRING("Fire may freeze, Ice may burn. Takes half Fire/Ice damage."),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_VENOM_SPINES] =
    {
        .name = _("Venom Spines"),
        .description = COMPOUND_STRING("Contact may badly poison. Its Water moves may poison."),
        .aiRating = 6,
    },

    [ABILITY_CHARGED_WEB] =
    {
        .name = _("Charged Web"),''')
sub(NDE, '    [ABILITY_CHARGED_WEB] = COMPOUND_STRING("Starkstromnetz"),\n', '    [ABILITY_CHARGED_WEB] = COMPOUND_STRING("Starkstromnetz"),\n'
    '    [ABILITY_ENLIGHTEN] = COMPOUND_STRING("Erleuchtung"),\n    [ABILITY_FROSTFIRE] = COMPOUND_STRING("Frostglut"),\n'
    '    [ABILITY_VENOM_SPINES] = COMPOUND_STRING("Nesselgift"),\n')
sub('src/tourmaline_descs_de.c', '    [ABILITY_CHARGED_WEB] = COMPOUND_STRING(\n', '''    [ABILITY_ENLIGHTEN] = COMPOUND_STRING(
        "{FONT_NARROWER}Nach einer Status-Attacke trifft die nächste Attacke 1,5-mal so stark."),
    [ABILITY_FROSTFIRE] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuer kann einfrieren, Eis verbrennen. Halber Feuer- und Eisschaden."),
    [ABILITY_VENOM_SPINES] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt kann schwer vergiften. Wasser-Attacken können vergiften."),
    [ABILITY_CHARGED_WEB] = COMPOUND_STRING(
''')
MH = 'include/tourmaline_mega_abilities.h'
sub(MH, 'const u8 *Tourmaline_GetChargedWebMessage(void);\n', '''const u8 *Tourmaline_GetChargedWebMessage(void);

// Enlighten (the new Grass starters): a status move makes the next damaging move stronger
void Tourmaline_EnlightenAfterMove(u32 battler, u32 move);
bool32 Tourmaline_IsEnlightened(u32 battler);
void Tourmaline_EnlightenClear(u32 battler);
''')
MC = 'src/tourmaline_mega_abilities.c'
sub(MC, 'static EWRAM_DATA bool8 sWebLocked[NUM_BATTLE_SIDES] = {0}; // the Charged Web on this side\n',
    'static EWRAM_DATA bool8 sWebLocked[NUM_BATTLE_SIDES] = {0}; // the Charged Web on this side\n'
    'static EWRAM_DATA u8 sEnlightened = 0;                     // Enlighten: one bit per battler\n')
sub(MC, '    sMirageReady = 0;\n', '    sMirageReady = 0;\n    sEnlightened = 0;\n')
files[MC] = load(MC).rstrip('\n') + '''

// Enlighten: after a status move the next damaging move gets x1.5; any other move ends it
void Tourmaline_EnlightenAfterMove(u32 battler, u32 move)
{
    if (GetBattlerAbility(battler) == ABILITY_ENLIGHTEN && IsBattleMoveStatus(move))
        sEnlightened |= 1u << battler;
    else
        sEnlightened &= ~(1u << battler);
}

bool32 Tourmaline_IsEnlightened(u32 battler)
{
    return (sEnlightened & (1u << battler)) != 0;
}

void Tourmaline_EnlightenClear(u32 battler)
{
    sEnlightened &= ~(1u << battler);
}
'''
BU = 'src/battle_util.c'
sub(BU, '''    case ABILITY_PHANTOM_MIRAGE: // Tourmaline: Mega Zoroark
        if (moveType == TYPE_GHOST)
           modifier = uq4_12_multiply(modifier, UQ_4_12(1.2));
        break;
''', '''    case ABILITY_PHANTOM_MIRAGE: // Tourmaline: Mega Zoroark
        if (moveType == TYPE_GHOST)
           modifier = uq4_12_multiply(modifier, UQ_4_12(1.2));
        break;
    case ABILITY_ENLIGHTEN: // Tourmaline: the new Grass starters
        if (Tourmaline_IsEnlightened(battlerAtk))
           modifier = uq4_12_multiply(modifier, UQ_4_12(1.5));
        break;
''')
sub(BU, '''    case ABILITY_THICK_FAT:
        if (moveType == TYPE_FIRE || moveType == TYPE_ICE)
        {
            modifier = uq4_12_multiply_half_down(modifier, UQ_4_12(0.5));
            if (ctx->updateFlags)
                RecordAbilityBattle(battlerDef, ABILITY_THICK_FAT);
        }
        break;
''', '''    case ABILITY_FROSTFIRE: // Tourmaline: the new Fire starters
    case ABILITY_THICK_FAT:
        if (moveType == TYPE_FIRE || moveType == TYPE_ICE)
        {
            modifier = uq4_12_multiply_half_down(modifier, UQ_4_12(0.5));
            if (ctx->updateFlags)
                RecordAbilityBattle(battlerDef, ctx->abilities[battlerDef]);
        }
        break;
''')
sub(BU, '''        case ABILITY_POISON_POINT:
            if (GetConfig(B_ABILITY_TRIGGER_CHANCE) >= GEN_4 ? RandomPercentage(RNG_POISON_POINT, 30) : RandomChance(RNG_POISON_POINT, 1, 3))
''', '''        case ABILITY_VENOM_SPINES: // Tourmaline: contact may badly poison the attacker
            if (RandomPercentage(RNG_POISON_POINT, 30))
            {
                enum Ability abilityAtk = GetBattlerAbility(gBattlerAttacker);
                if (IsBattlerAlive(gBattlerAttacker)
                 && !gSpecialStatuses[gBattlerAttacker].attackerInParty
                 && !gBattleStruct->unableToUseMove
                 && IsBattlerTurnDamaged(battler, EXCLUDING_SUBSTITUTES)
                 && CanBePoisoned(battler, gBattlerAttacker, gLastUsedAbility, abilityAtk)
                 && !CanBattlerAvoidContactEffects(gBattlerAttacker, battler, abilityAtk, GetBattlerHoldEffect(gBattlerAttacker), move))
                {
                    gEffectBattler = gBattlerAttacker;
                    gBattleScripting.battler = battler;
                    gBattleScripting.moveEffect = MOVE_EFFECT_TOXIC;
                    PREPARE_ABILITY_BUFFER(gBattleTextBuff1, gLastUsedAbility);
                    BattleScriptCall(BattleScript_AbilityStatusEffect);
                    effect++;
                }
            }
            break;
        case ABILITY_POISON_POINT:
            if (GetConfig(B_ABILITY_TRIGGER_CHANCE) >= GEN_4 ? RandomPercentage(RNG_POISON_POINT, 30) : RandomChance(RNG_POISON_POINT, 1, 3))
''')
sub(BU, '''        switch (gLastUsedAbility) // Should always reset battler to gBattlerAttacker to have correct gBattlerAbility at the end
        {
        case ABILITY_POISON_TOUCH:
''', '''        switch (gLastUsedAbility) // Should always reset battler to gBattlerAttacker to have correct gBattlerAbility at the end
        {
        case ABILITY_VENOM_SPINES: // Tourmaline: its Water moves may poison
        case ABILITY_FROSTFIRE:    // Tourmaline: its Fire moves may freeze, its Ice moves may burn
        {
            u32 statusEffect = 0;
            enum Ability abilityDef = GetBattlerAbility(battler);
            if (!IsBattlerAlive(battler)
             || IsMoveEffectBlockedByTarget(abilityDef)
             || !IsBattlerTurnDamaged(battler, EXCLUDING_SUBSTITUTES))
                break;
            if (gLastUsedAbility == ABILITY_VENOM_SPINES)
            {
                if (moveType == TYPE_WATER && CanBePoisoned(gBattlerAttacker, battler, gLastUsedAbility, abilityDef)
                 && RandomPercentage(RNG_POISON_TOUCH, 30))
                    statusEffect = MOVE_EFFECT_POISON;
            }
            else if (moveType == TYPE_FIRE)
            {
                if (CanBeFrozen(gBattlerAttacker, battler, abilityDef) && RandomPercentage(RNG_POISON_TOUCH, 20))
                    statusEffect = MOVE_EFFECT_FREEZE_OR_FROSTBITE;
            }
            else if (moveType == TYPE_ICE)
            {
                if (CanBeBurned(gBattlerAttacker, battler, abilityDef) && RandomPercentage(RNG_POISON_TOUCH, 20))
                    statusEffect = MOVE_EFFECT_BURN;
            }
            if (statusEffect)
            {
                gEffectBattler = battler;
                gBattleScripting.battler = gBattlerAttacker;
                gBattleScripting.moveEffect = statusEffect;
                PREPARE_ABILITY_BUFFER(gBattleTextBuff1, gLastUsedAbility);
                BattleScriptCall(BattleScript_AbilityStatusEffect);
                effect++;
            }
            break;
        }
        case ABILITY_POISON_TOUCH:
''')
sub('src/battle_move_resolution.c', '''                gLastMoves[cv->battlerAtk] = gChosenMove;
                gLastResultingMoves[cv->battlerAtk] = cv->move;
                gLastUsedMoveType[cv->battlerAtk] = GetBattleMoveType(cv->move);
''', '''                gLastMoves[cv->battlerAtk] = gChosenMove;
                gLastResultingMoves[cv->battlerAtk] = cv->move;
                gLastUsedMoveType[cv->battlerAtk] = GetBattleMoveType(cv->move);
                Tourmaline_EnlightenAfterMove(cv->battlerAtk, cv->move);
''')
sub('src/battle_move_resolution.c', '''        if (battler == gBattlerAttacker)
            continue;

        if (!(gBattleMons[battler].status1 & STATUS1_ICY_ANY)''', '''        if (battler == gBattlerAttacker)
            continue;

        // Tourmaline: the cold fire of Frostfire does not thaw (its Fire moves can even freeze)
        if (cv->abilities[cv->battlerAtk] == ABILITY_FROSTFIRE)
            continue;

        if (!(gBattleMons[battler].status1 & STATUS1_ICY_ANY)''')
sub('src/battle_main.c', '    gLastMoves[battlerLeavingField] = MOVE_NONE;\n',
    '    gLastMoves[battlerLeavingField] = MOVE_NONE;\n    Tourmaline_EnlightenClear(battlerLeavingField);\n')

# ------------------------------------------------------------------ the starters and the rival
sub('src/starter_choose.c', '''#define GRASS_STARTER (IS_FRLG ? SPECIES_BULBASAUR  : SPECIES_TREECKO)
#define FIRE_STARTER  (IS_FRLG ? SPECIES_CHARMANDER : SPECIES_TORCHIC)
#define WATER_STARTER (IS_FRLG ? SPECIES_SQUIRTLE   : SPECIES_MUDKIP )''', '''// Tourmaline: the starters of Eternia
#define GRASS_STARTER (IS_FRLG ? SPECIES_BULBASAUR  : SPECIES_LOTLING)
#define FIRE_STARTER  (IS_FRLG ? SPECIES_CHARMANDER : SPECIES_EMBERKIT)
#define WATER_STARTER (IS_FRLG ? SPECIES_SQUIRTLE   : SPECIES_FINNIP )''')
SWAP = {'Treecko': 'Lotling', 'Grovyle': 'Lotari', 'Sceptile': 'Mandalotus', 'Torchic': 'Emberkit', 'Combusken': 'Cinderlynx',
        'Blaziken': 'Frostblaze', 'Mudkip': 'Finnip', 'Marshtomp': 'Reeflance', 'Swampert': 'Toxirion'}
TP = 'src/data/trainers.party'
blocks = re.split(r'(?m)^(?==== )', load(TP))
nswap = [0]
for i, b in enumerate(blocks):
    if re.match(r'=== TRAINER_(BRENDAN|MAY)_', b):
        def rep(mm):
            nswap[0] += 1
            return SWAP[mm.group(1)] + mm.group(2)
        blocks[i] = re.sub(r'(?m)^(%s)(\b.*)$' % '|'.join(SWAP), rep, b)
put(TP, ''.join(blocks))
print('rival species swapped:', nswap[0])
sub('data/scripts/debug.inc', '	givemon SPECIES_TREECKO, 20, ITEM_NONE\n	givemon SPECIES_TORCHIC, 20, ITEM_NONE\n	givemon SPECIES_MUDKIP, 20, ITEM_NONE\n',
    '	givemon SPECIES_LOTLING, 20, ITEM_NONE\n	givemon SPECIES_EMBERKIT, 20, ITEM_NONE\n	givemon SPECIES_FINNIP, 20, ITEM_NONE\n')
sub('src/tourmaline_autopilot.c', '    ScriptGiveMon(SPECIES_TREECKO, 5, ITEM_NONE);\n', '    ScriptGiveMon(SPECIES_LOTLING, 5, ITEM_NONE);\n')

# ------------------------------------------------------------------ secret code MEGASTEIN10
SCD = 'src/data/tourmaline_secret_codes.h'
s_ = load(SCD)
n = len(re.findall(r'^    // \d+$', s_, re.M))
code = '''    // %d
    {
        .code = COMPOUND_STRING("MEGASTEIN10"),
        .rewards =
        {
%s        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\\nnutze die Mega-Entwicklung."),
    },
''' % (n, ''.join('            GIFT_ITEM(ITEM_%s, 1),\n' % m['stone'] for m in MEGAS))
i = s_.rindex('};')
put(SCD, s_[:i] + code + '};' + s_[i + 2:])

for p, t in files.items():
    open(p, 'w', encoding='utf-8', newline='\r\n' if p.endswith('.pal') else None).write(t)
print('patched', len(files), 'files')
