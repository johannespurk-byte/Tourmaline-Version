#!/usr/bin/env python3
"""Turmalin: hält STORY_GUIDE.md aktuell.

Die Geschichte in STORY_GUIDE.md ist von Hand geschrieben. Alles zwischen <!-- AUTO name --> und <!-- ENDE name -->
kommt aus den Daten des Spiels und wird hier neu geschrieben: Trainer, Raids, Totems, Items, Läden, wilde Pokémon,
Geheimcodes und Level-Limits.

  python3 dev_scripts/tourmaline/story_guide.py            nach jeder Änderung am Spiel, aus dem Hauptordner
  python3 dev_scripts/tourmaline/story_guide.py --check    ändert nichts; Exit-Code 1, wenn der Guide veraltet ist
"""
import glob
import json
import os
import re
import sys

GUIDE = 'STORY_GUIDE.md'
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
PROBLEMS = []

# wie die Karten im Guide heißen, in der Reihenfolge der Reise
PLACES = {
    'CoraliaIsle': 'INSEL CORALIA', 'CoraliaIsle_Home_Room': 'Dein Zimmer', 'CoraliaIsle_Home_Hall': 'Dein Haus, Flur', 'CoraliaIsle_Home_Kitchen': 'Dein Haus, Küche',
    'CoraliaIsle_Home_ParentsRoom': 'Zimmer der Eltern', 'CoraliaIsle_House1': 'INSEL CORALIA, Haus 1', 'CoraliaIsle_House2': 'INSEL CORALIA, Haus 2',
    'CoraliaIsle_House3': 'INSEL CORALIA, Haus 3', 'CoraliaIsle_Lab': 'LABOR', 'CoraliaIsle_WestBeach': 'STRAND CORALIA, Westen', 'CoraliaIsle_SouthBeach': 'STRAND CORALIA, Süden', 'CoraliaIsle_NightBeach': 'STRAND CORALIA, der letzte Abend',
    'CoraliaIsle_Trail': 'INSELPFAD', 'CoraliaIsle_Coast': 'LEUCHTTURMWEG',
    'Mossgrove': 'MOOSHAIN', 'Mossgrove_House1': 'MOOSHAIN, Haus des Schnitzers', 'Mossgrove_House2': 'MOOSHAIN, Haus mit SAMURZEL', 'Mossgrove_House3': 'MOOSHAIN, Haus der Oma',
    'Mossgrove_House4': 'MOOSHAIN, Haus von SILVAN', 'Mossgrove_HerbShop': 'MOOSHAIN, Kräuterladen', 'Mossgrove_Mart': 'MOOSHAIN, MARKT',
    'Mossgrove_PokemonCenter_1F': 'MOOSHAIN, POKéMON-CENTER', 'Mossgrove_PokemonCenter_2F': 'MOOSHAIN, POKéMON-CENTER oben',
    'Mossgrove_TrialWoods': 'BLÜTENWALD', 'Mossgrove_Gym': 'ARENA VON MOOSHAIN',
    'CoraliaIsle_Lighthouse_Hall': 'LEUCHTTURM, Erdgeschoss', 'CoraliaIsle_Lighthouse_Engine': 'LEUCHTTURM, 1. Maschinen', 'CoraliaIsle_Lighthouse_Oil': 'LEUCHTTURM, 2. Öl',
    'CoraliaIsle_Lighthouse_Home': 'LEUCHTTURM, 3. Wohnung', 'CoraliaIsle_Lighthouse_Lenses': 'LEUCHTTURM, 4. Spiegel', 'CoraliaIsle_Lighthouse_Signal': 'LEUCHTTURM, 5. Signale',
    'CoraliaIsle_Lighthouse_Lamp': 'LEUCHTTURM, Dach', 'CoraliaIsle_Lighthouse_Cellar': 'LEUCHTTURM, Keller',
    'Palmera_Beach': 'PALMERA-STRAND', 'Palmera': 'PALMERA', **{'Palmera_House%d' % i: 'PALMERA, Hütte %d' % i for i in range(1, 10)},
    'Palmera_Mart': 'PALMERA, MARKT', 'Palmera_PokemonCenter_1F': 'PALMERA, POKéMON-CENTER', 'Palmera_PokemonCenter_2F': 'PALMERA, POKéMON-CENTER oben',
}
LINK_ROOMS = {'BattleColosseum_2P', 'BattleColosseum_4P', 'RecordCorner', 'TradeCenter', 'UnionRoom'}
FORMS = {'ETERNIA': 'Eternia-%s', 'ALOLA': 'Alola-%s', 'GALAR': 'Galar-%s', 'HISUI': 'Hisui-%s', 'PALDEA': 'Paldea-%s'}
TYPES = dict(NORMAL='Normal', FIGHTING='Kampf', FLYING='Flug', POISON='Gift', GROUND='Boden', ROCK='Gestein', BUG='Käfer', GHOST='Geist', STEEL='Stahl', FIRE='Feuer', WATER='Wasser',
             GRASS='Pflanze', ELECTRIC='Elektro', PSYCHIC='Psycho', ICE='Eis', DRAGON='Drache', DARK='Unlicht', FAIRY='Fee')
RAID_TYPES = dict(NORMAL='Normal', MEGA='Mega', TERA='Tera', DYNAMAX='Dynamax')
CATCH = dict(NONE='nein', RANDOM='normale Chance', GUARANTEED='sicher')


def read(path):
    with open(path, encoding='utf-8') as f:
        return f.read()


def names(table):
    text = read('src/tourmaline_names_de.c')
    part = text[text.index('gTourmaline%sNamesDe[' % table):]
    return dict(re.findall(r'\[(\w+)\] = COMPOUND_STRING\("([^"]*)"\)', part[:part.index('\n};')]))


SPECIES, ITEMS, MOVES, ABILITIES = names('Species'), names('Item'), names('Move'), names('Ability')
# gleicher Name in beiden Sprachen: Er steht nur in den Daten der Pokémon und Items
def english():
    for path in glob.glob('src/data/pokemon/species_info/gen_*.h'):
        now = None
        for line in read(path).split('\n'):
            m = re.match(r'\s*\[(SPECIES_\w+)\]', line)
            now = m[1] if m else now
            m = re.search(r'\.speciesName = _\("([^"]*)"\)', line)
            if m and now:
                SPECIES.setdefault(now, m[1])
    for name, text in re.findall(r'\[(ITEM_\w+)\] =\s*\{\s*\.name = \w+\("([^"]*)"\)', read('src/data/items.h')):
        ITEMS.setdefault(name, text)


english()
SPECIES.update(SPECIES_FLABEBE_RED='Flabébé', SPECIES_VIVILLON_MEADOW='Vivillon')         # stehen dort in einem Makro
ALIAS = dict(re.findall(r'\b(ITEM_\w+)\s*=\s*(ITEM_\w+)', read('include/constants/items.h')))
ALIAS.update(re.findall(r'#define\s+(ITEM_\w+)\s+(ITEM_\w+)', read('include/constants/items.h')))
ALIAS.update(re.findall(r'\b(SPECIES_\w+)\s*=\s*(SPECIES_\w+)', read('include/constants/species.h')))
ALIAS.update(re.findall(r'#define\s+(SPECIES_\w+)\s+(SPECIES_\w+)', read('include/constants/species.h')))


def look(table, name):
    for _ in range(4):
        if name in table:
            return table[name]
        name = ALIAS.get(name, name)
    PROBLEMS.append('kein deutscher Name für ' + name)
    return name


def species(name):
    s = look(SPECIES, name)
    form = FORMS.get(name.rsplit('_', 1)[-1])
    return form % s if form and '-' not in s else s


def item(name, n=1):
    if name.startswith('ITEM_TM_'):
        s = 'TM ' + MOVES.get('MOVE_' + name[8:], look(ITEMS, name))
    else:
        s = look(ITEMS, name)
    return '%d× %s' % (n, s) if n > 1 else s


def money(n):
    return '{:,}'.format(int(n)).replace(',', '.') + ' ¥'


def constant(prefix, text):
    """Name aus der .party-Datei -> Konstante"""
    text = text.strip()
    if text.startswith(prefix):
        return text
    text = text.replace('♀', '_F').replace('♂', '_M').replace("'", '').replace('’', '').replace('.', '').replace('é', 'e')
    return prefix + re.sub(r'[^A-Z0-9]+', '_', text.upper()).strip('_')


def table(head, rows):
    if not rows:
        return '*Noch nichts.*'
    return '\n'.join(['| ' + ' | '.join(head) + ' |', '|' + '---|' * len(head)] + ['| ' + ' | '.join(str(c).replace('|', '/') for c in r) + ' |' for r in rows])


# ---------------------------------------------------------------- Karten
MAPS = {}
for path in glob.glob('data/maps/*/map.json'):
    MAPS[os.path.basename(os.path.dirname(path))] = json.load(open(path, encoding='utf-8'))
for m in MAPS:
    if m not in PLACES and m not in LINK_ROOMS:
        PROBLEMS.append('Karte %s fehlt in PLACES (dev_scripts/tourmaline/story_guide.py)' % m)
        PLACES[m] = m
MAP_ID = {j['id']: m for m, j in MAPS.items()}
SCRIPTS = {m: read('data/maps/%s/scripts.inc' % m) for m in PLACES if os.path.exists('data/maps/%s/scripts.inc' % m)}


# ---------------------------------------------------------------- Trainer
def parties():
    """[(Überschrift, [(TRAINER_..., Stufe, Felder, Pokémon)])]"""
    text, out = read('src/data/trainers_tourmaline.party'), []
    text = text[text.index('*/') + 2:]
    for part in re.split(r'/\* =+\n', text)[1:]:
        head, body = part.split('*/', 1)
        title = re.sub(r'^\d+\.\s*', '', head.strip().split('\n')[0].strip())
        found = []
        for m in re.finditer(r'(?s)=== (\w+) ===\n(.*?)(?=\n=== |\Z)', re.sub(r'(?s)/\*.*?\*/', '', body)):
            blocks = [b.strip().split('\n') for b in re.split(r'\n\s*\n', m[2].strip()) if b.strip()]
            fields = dict(l.split(':', 1) for l in blocks[0] if ':' in l)
            found.append((m[1], fields.get('Difficulty', 'Normal').strip(), {k.strip(): v.strip() for k, v in fields.items()}, blocks[1:]))
        out.append((title, found))
    return out


def mon(lines):
    first, _, held = lines[0].partition('@')
    first = re.sub(r'\((M|F)\)', '', first).strip()
    m = re.search(r'\(([^)]+)\)$', first)
    level = next((l.split(':')[1].strip() for l in lines if l.startswith('Level:')), '100')
    s = '%s %s' % (species(constant('SPECIES_', m[1] if m else first)), level)
    return s + (' (%s)' % item(constant('ITEM_', held)) if held.strip() else '')


EFFECTS = {
    'Rain': 'Regen', 'Sun': 'Sonne', 'Sandstorm': 'Sandsturm', 'Hail': 'Hagel', 'Snow': 'Schnee', 'Fog': 'Nebel', 'Thunderstorm': 'Gewitter',
    'Aurora': 'Polarlicht', 'Eclipse': 'Finsternis', 'Grassy Terrain': 'Grasfeld', 'Misty Terrain': 'Nebelfeld', 'Electric Terrain': 'Elektrofeld',
    'Psychic Terrain': 'Psychofeld', 'Toxic Terrain': 'Säurefeld', 'Magma Terrain': 'Magmafeld', 'Trick Room': 'Bizarroraum', 'Wonder Room': 'Wunderraum',
    'Magic Room': 'Magieraum', 'Reflect': 'Reflektor', 'Light Screen': 'Lichtschild', 'Aurora Veil': 'Auroraschleier', 'Tailwind': 'Rückenwind',
    'Safeguard': 'Bodyguard', 'Mist': 'Weißnebel', 'Stealth Rock': 'Tarnsteine', 'Spikes': 'Stachler', 'Toxic Spikes': 'Giftspitzen',
    'Sticky Web': 'Klebenetz', 'Clear Hazards': 'räumt Fallen weg', 'Haze': 'alle Werte wieder normal', 'Heal': 'heilt sich', 'Heal Team': 'heilt sein Team',
    'Cure': 'heilt seinen Status', 'Focus Energy': 'Energiefokus', 'Aqua Ring': 'Wasserring',
}
STATS = {'Atk': 'Angriff', 'Def': 'Verteidigung', 'SpA': 'Sp.-Angriff', 'SpD': 'Sp.-Verteidigung', 'Spe': 'Initiative', 'Acc': 'Genauigkeit', 'Eva': 'Fluchtwert', 'All': 'alle Werte'}


STARTERS = ('FERNAWN', 'STAGLADE', 'KINDLUP', 'RIMEWULF', 'GILLKIN', 'AXOLURK')


def effects(text):
    out = []
    for part in text.split('/'):
        m = re.match(r'(.+?)(?:\s+(\d+|Always))?$', part.strip())
        s = EFFECTS.get(m[1])
        if s is None:
            PROBLEMS.append('Effekt "%s" fehlt in EFFECTS' % m[1])
            s = m[1]
        if m[2]:
            s += ' um %s %%' % m[2] if m[1].startswith('Heal') else ' ×%s' % m[2] if m[1].endswith('Spikes') else ' (dauerhaft)' if m[2] == 'Always' else ' (%s Runden)' % m[2]
        out.append(s)
    return out


def boosts(text):
    return [STATS.get(p.split()[1], p.split()[1]) + ' ' + p.split()[0] for p in text.split('/')]


def event(fields, word):
    """was die Felder "<word> Effects", "<word> Boosts" ... tun, auf Deutsch"""
    out = []
    if word + ' Effects' in fields:
        out += effects(fields[word + ' Effects'])
    if word + ' Boosts' in fields:
        out += boosts(fields[word + ' Boosts'])
    if word + ' Ability' in fields:
        out.append('neue Fähigkeit')
    if word + ' Moves' in fields:
        out.append('lernt ' + ', '.join(look(MOVES, constant('MOVE_', x)) for x in fields[word + ' Moves'].split('/')))
    return ', '.join(out)


def specials(fields, mons):
    """[(wann, was)]: Phasen, Eintritt, Vermächtnis, letztes Aufbäumen ..."""
    out = []
    add = lambda when, what: out.append((when, what)) if what else None
    add('zu Beginn', event(fields, 'Start'))
    if 'Every Turns' in fields:
        add('alle %s Runden' % fields['Every Turns'], event(fields, 'Every'))
    add('sein letztes Pokémon kommt', event(fields, 'Final'))
    if 'Team Boosts' in fields:
        add('jedes Pokémon kommt in den Kampf', ', '.join(boosts(fields['Team Boosts'])))
    if fields.get('Lead') in ('Random', 'Best'):
        add('vor dem Kampf', {'Random': 'der Zufall entscheidet, wer beginnt', 'Best': 'beginnt mit dem Pokémon, das am besten gegen dein erstes passt'}[fields['Lead']])
    for lines in mons:
        name = mon(lines).rsplit(' (', 1)[0].rsplit(' ', 1)[0]
        parts = [[]]                                    # the fields of the Pokémon, then those of each phase
        for l in lines:
            key, colon, v = l.partition(':')
            if not colon:
                continue
            if key == 'Phase HP':
                parts.append([])
            parts[-1 if key.startswith('Phase') else 0].append((key, v.strip()))
        own = dict(parts[0])
        add('%s kommt in den Kampf' % name, event(own, 'Entry'))
        if 'Every Turns' in own:
            add('alle %s Runden mit %s' % (own['Every Turns'], name), event(own, 'Every'))
        add('%s ist besiegt' % name, event(own, 'Legacy') and 'das Nächste bekommt: ' + event(own, 'Legacy'))
        if 'Max HP' in own:
            add(name, 'KP %s %%' % own['Max HP'].rstrip('%'))
        if 'Damage Cap' in own:
            add(name, 'kein Treffer nimmt ihm mehr als %s %% KP' % own['Damage Cap'].rstrip('%'))
        if 'Immune' in own:
            add(name, 'geschützt vor ' + ' und '.join({'Status': 'Statusproblemen', 'Stat Drops': 'gesenkten Werten'}[x.strip()] for x in own['Immune'].split('/')))
        if 'Random Item' in own:
            add(name, 'trägt eins davon: ' + ', '.join(item(constant('ITEM_', x)) for x in own['Random Item'].split('/')))
        for part in parts[1:]:
            phase = dict(part)
            add('%s ab %s %% KP' % (name, phase['Phase HP'].rstrip('%')), event(phase, 'Phase'))
        if own.get('Last Stand') == 'Yes':
            add('%s würde besiegt' % name, 'hält einmal mit 1 KP stand')
    return out


def trainer_tables():
    used = {}
    for m, text in SCRIPTS.items():
        for t in re.findall(r'^\s*trainerbattle\w*\s+(TRAINER_\w+)', text, re.M):
            used.setdefault(t, m)
    seen, out = set(), []
    starter = {'': species('SPECIES_FERNAWN'), '_FIRE': species('SPECIES_KINDLUP'), '_WATER': species('SPECIES_GILLKIN')}
    for title, found in parties():
        rows, special = [], []
        for name, level, fields, mons in found:
            base = re.sub(r'_(FIRE|WATER)$', '', name)
            rival = any(n in (base + '_FIRE', base + '_WATER') for n, *_ in found)
            if base not in used:
                PROBLEMS.append('Trainer %s steht auf keiner Karte' % name)
            seen.add(name)
            who = fields.get('Name', name)
            if rival:
                who += ', wenn du %s hast' % starter[name[len(base):]]
            for a, b in specials(fields, mons):
                if rival: # one row for all three teams
                    for x in STARTERS:
                        a = re.sub(r'^%s\b' % species('SPECIES_' + x), 'sein Starter' if who.startswith('CORVIN') else 'ihr Starter', a)
                row = (fields.get('Name', name), {'Normal': 'Normal', 'Hard': 'Schwer', 'Extreme': 'Extrem'}[level], a, b)
                if row not in special:
                    special.append(row)
            extra = []
            if fields.get('Double Battle') == 'Yes':
                extra.append('Doppelkampf')
            if 'Reward' in fields:
                extra.append('Belohnung: ' + ', '.join(reward(p) for p in fields['Reward'].split('/')))
            rows.append((who, PLACES[used[base]] if base in used else '?', {'Normal': 'Normal', 'Hard': 'Schwer', 'Extreme': 'Extrem'}[level],
                         ', '.join(mon(x) for x in mons) + (' – ' + '; '.join(extra) if extra else '')))
        bosses = {r[0] for r in rows if r[2] != 'Normal'}
        rows = [('**%s**' % r[0] if r[0] in bosses else r[0], r[1], r[2] if r[0] in bosses else 'alle', r[3]) for r in rows]
        out.append('#### %s\n\n%s' % (title, table(('Trainer', 'Ort', 'Stufe', 'Team mit Level'), rows)))
        if special:
            out.append('**Besonderheiten im Kampf**\n\n' + table(('Trainer', 'Stufe', 'Wann', 'Was passiert'), special))
    for t in used:
        if t not in seen:
            PROBLEMS.append('Trainer %s hat kein Team in trainers_tourmaline.party' % t)
    return '\n\n'.join(out)


def reward(text):
    m = re.match(r'(.+?)(?:\s+x(\d+))?$', text.strip())
    return item(constant('ITEM_', m[1]), int(m[2] or 1))


# ---------------------------------------------------------------- Raids und Totems
def field(text, name, other=None):
    m = re.search(r'^    \.%s\s*=\s*([^,\n]+)' % name, text, re.M)
    return m[1].strip() if m else other


def gifts(text):
    out = []
    for kind, args in re.findall(r'GIFT_(\w+)\(([^)]*)\)', text):
        a = [x.strip() for x in args.split(',')]
        if kind == 'ITEM':
            out.append(item(a[0], int(a[1])))
        elif kind == 'MONEY':
            out.append(money(a[0]))
        elif kind in ('MON', 'SHINY_MON'):
            out.append(('schillerndes ' if kind == 'SHINY_MON' else '') + '%s (Lv. %s)' % (species(a[0]), a[1]))
        elif kind == 'FLAG':
            out.append('schaltet etwas frei')
    return ', '.join(out)


def moves(text, name='moves'):
    m = re.search(r'\.%s = \{([^}]*)\}' % name, text)
    return ', '.join(look(MOVES, x) for x in re.findall(r'MOVE_\w+', m[1]) if x != 'MOVE_NONE') if m else ''


def boss_level(text):
    mode, off = field(text, 'levelMode', ''), int(field(text, 'levelOffset', '0'))
    if mode == 'BOSS_LEVEL_AT_LEAST':
        return 'wie dein stärkstes Pokémon, mindestens %s' % field(text, 'level')
    if mode == 'BOSS_LEVEL_PARTY':
        return 'dein stärkstes Pokémon' + (' %+d' % off if off else '')
    return field(text, 'level', '?')


def bosses(kind):
    order = [n for n in re.findall(r'#include "%ss/(\w+)\.h"' % kind, read('src/data/tourmaline/%ss.h' % kind)) if n != 'nests']
    data = [(n, read('src/data/tourmaline/%ss/%s.h' % (kind, n))) for n in order]
    if len(data) != len([f for f in glob.glob('src/data/tourmaline/%ss/*.h' % kind) if not f.endswith('/nests.h')]):
        PROBLEMS.append('src/data/tourmaline/%ss.h bindet nicht alle Dateien ein' % kind)
    return sorted(data, key=lambda d: int(field(d[1], 'minBadges', '0')))


def where(text):
    m = re.search(r'\.places = \{(.*)\},?(?:\s*//\s*(.*))?', text)
    if not m:
        return 'nur in der Geschichte'
    spots = re.findall(r'(MAP_\w+), (\d+), (\d+)', m[1])
    s = ' oder '.join(PLACES[MAP_ID[a]] for a, x, y in spots)
    return s + (': ' + m[2].strip() if m[2] and len(spots) == 1 else '')


def when(text):
    out = []
    if 'BOSS_TIME_NIGHT' in text:
        out.append('nur abends und nachts')
    if 'BOSS_TIME_DAY' in text:
        out.append('nur am Tag')
    if field(text, 'onePlacePerDay') == 'TRUE':
        out.append('jeden Tag an einem anderen dieser Orte')
    if field(text, 'dayChance'):
        out.append('an %s von 100 Tagen' % field(text, 'dayChance'))
    return out


def about(text):
    m = re.match(r'// (.*)', text)
    return re.sub(r' \((?:dev_scripts|src)/[^)]*\)', '', m[1]) if m else ''


def title(text):
    m = re.search(r'NAME\("[^"]*", "([^"]*)"\)', text)
    return m[1]


def raid_table():
    out = []
    for n, t in bosses('raid'):
        days = field(t, 'respawnDays', '0')
        rules = when(t)
        rules.append('Beutel erlaubt' if field(t, 'allowBag') == 'TRUE' else 'kein Beutel')
        if field(t, 'maxFaints'):
            rules.append('nach %s besiegten Pokémon ist Schluss' % field(t, 'maxFaints'))
        if field(t, 'turnLimit'):
            rules.append('höchstens %s Runden' % field(t, 'turnLimit'))
        phases = len(re.findall(r'\.(?:belowHp|lastStand) =', t))
        drops = [(look(ITEMS, a), int(b), c + (' %, ab ' + {'HARD': 'Schwer', 'EXTREME': 'Extrem'}[d] if d else ' %')) for a, b, c, d in re.findall(r'\{ \.item = (\w+), \.count = (\d+), \.chance = (\d+)(?:, \.minTier = RAID_TIER_(\w+))? \}', t)]
        first = re.search(r'\.rewards = (.*)', t)
        rows = [('Ort', where(t)), ('Sterne', '★' * int(field(t, 'stars', '1'))), ('Orden', field(t, 'minBadges', '0')), ('Level', boss_level(t)), ('Art', '%s-Raid, %d Phasenwechsel' % (RAID_TYPES[field(t, 'raidType', 'RAID_TYPE_NORMAL')[10:]], phases)),
                ('Attacken', moves(t)), ('Regeln', '; '.join(rules)), ('Fangen', CATCH[field(t, 'catchMode', 'BOSS_CATCH_NONE')[11:]]),
                ('Erster Sieg', gifts(first[1]) if first else '–'),
                ('Jeder Sieg', ', '.join(['%s%s (%s)' % ('%d× ' % b if b > 1 else '', a, c) for a, b, c in drops] + ([money(field(t, 'money'))] if field(t, 'money') else [])) or '–'),
                ('Wieder da', 'nie' if 'NEVER' in days else 'nach %s Tag%s' % (days, '' if days == '1' else 'en'))]
        out.append('#### %s\n\n%s\n\n%s' % (title(t), about(t), table(('', ''), rows)))
    return '\n\n'.join(out)


def nest_table():
    spots = re.findall(r'= NEST\((MAP_\w+), (\d+), (\d+)\), // (.*)', read('src/data/tourmaline/raids/nests.h'))
    code = read('src/tourmaline/raid_nests.c')
    out = [table(('Nest', 'Genau'), [(PLACES[MAP_ID[m]], where_) for m, x, y, where_ in spots])]
    rows = []
    for stars, name in enumerate(('One', 'Two', 'Three', 'Four', 'Five'), 1):
        names = re.findall(r'S\((\w+)\)', re.search(r's%sStars?\[\] =\n\{(.*?)\n\};' % name, code, re.S)[1])
        rows.append(('★' * stars, ', '.join(sorted(set(species('SPECIES_' + n) for n in names)))))
    megas = re.findall(r'\{S\((\w+)\), ITEM_\w+\}', code)
    rows.append(('Mega (ab ★★★★)', ', '.join(sorted(set(species('SPECIES_' + n) for n in megas)))))
    out.append(table(('Sterne', 'Mögliche Pokémon'), rows))
    return '\n\n'.join(out)


def totem_table():
    out = []
    for n, t in bosses('totem'):
        if 'Zurzeit auf keiner Karte' in t:        # fertig gebaut, wartet auf eine Prüfung auf dem Festland
            continue
        main, _, help_ = t.partition('.partners =')
        helpers = [species(a) for a in re.findall(r'\.species = (SPECIES_\w+)', help_)]
        weak = field(t, 'weakness')
        rows = [('Ort', where(t)), ('Orden', field(t, 'minBadges', '0')), ('Level', boss_level(t)), ('Wann', '; '.join(when(t)) or 'immer'), ('Attacken', moves(main)),
                ('Trägt', item(field(t, 'heldItem')) if field(t, 'heldItem') else '–'), ('Helfer', ', '.join(helpers) or '–'),
                ('Reißt die Aura auf', 'Attacken vom Typ ' + TYPES[weak[5:]] if weak else '–'), ('KP', field(t, 'hpPercent', '100') + ' %')]
        out.append('#### %s\n\n%s\n\n%s' % (title(t), about(t), table(('', ''), rows)))
    return '\n\n'.join(out)


# ---------------------------------------------------------------- Items, Läden
def item_table():
    rows = []
    for m, place in PLACES.items():
        j = MAPS[m]
        for e in j.get('object_events') or []:
            if 'FindItem' in e.get('script', ''):
                rows.append((place, item(e['trainer_sight_or_berry_tree_id']), 'liegt da', '%d, %d' % (e['x'], e['y'])))
        for e in j.get('bg_events') or []:
            if e['type'] == 'hidden_item':
                rows.append((place, item(e['item']), 'unsichtbar', '%d, %d' % (e['x'], e['y'])))
        given = []
        for name, n in re.findall(r'^\s*giveitem (ITEM_\w+)(?:, (\d+))?', SCRIPTS.get(m, ''), re.M):
            if (name, n) not in given:
                given.append((name, n))
                rows.append((place, item(name, int(n or 1)), 'Geschenk', '–'))
        random = re.findall(r'setvar VAR_0x8006, (ITEM_\w+)', SCRIPTS.get(m, ''))
        if random:
            rows.append((place, ' oder '.join(item(i) for i in random), 'Geschenk, jeden Tag eins', '–'))
    return table(('Ort', 'Item', 'Wie', 'Feld x, y'), rows)


def shop_table():
    rows = []
    for m, place in PLACES.items():
        items = re.findall(r'\.2byte (ITEM_\w+)', SCRIPTS.get(m, ''))
        if items:
            rows.append((place, ', '.join(item(i) for i in items)))
    return table(('Laden', 'Angebot'), rows)


# ---------------------------------------------------------------- wilde Pokémon
def wild_table():
    group = next(g for g in json.load(open('src/data/wild_encounters.json', encoding='utf-8'))['wild_encounter_groups'] if g.get('for_maps'))
    fields = {f['type']: f for f in group['fields']}
    kinds = [('land_mons', None, 'Gras'), ('water_mons', None, 'Surfen'), ('rock_smash_mons', None, 'Zertrümmerer'), ('fishing_mons', 'old_rod', 'Angel'), ('fishing_mons', 'good_rod', 'Profiangel'),
             ('fishing_mons', 'super_rod', 'Superangel')]
    rows, where_ = [], {}
    for e in group['encounters']:
        m = re.search('_(Evening|Night)$', e['base_label'])
        where_.setdefault(MAP_ID[e['map']], {})[m[1] if m else 'Day'] = e
    for place in sorted(where_, key=list(PLACES).index):
        for kind, rod, name in kinds:
            for time, when_ in (('Day', ', am Tag'), ('Night', ', abends und nachts')):
                e = where_[place].get(time, {})
                if kind not in e:
                    continue
                rates, chance = fields[kind]['encounter_rates'], {}
                for i, x in enumerate(e[kind]['mons']):
                    if rod is None or i in fields[kind]['groups'][rod]:
                        chance[x['species']] = chance.get(x['species'], 0) + rates[i]
                both = time == 'Day' and kind not in where_[place].get('Night', {})
                rows.append((PLACES[place], name + ('' if both else when_), ', '.join('%s %d %%' % (species(s), c) for s, c in sorted(chance.items(), key=lambda c: -c[1]))))
    return table(('Ort', 'Wo', 'Pokémon'), rows)


# ---------------------------------------------------------------- Codes, Limits
def code_table():
    text = re.sub(r'//.*', '', read('src/data/tourmaline_secret_codes.h'))
    text = text[text.index('sSecretCodes[]'):]
    rows = []
    for part in text.split('.code = ')[1:]:
        code = re.match(r'COMPOUND_STRING\("([^"]*)"\)', part)[1]
        got = gifts(part)
        if 'FLAG_TOURMALINE_ALL_RAIDS' in part:
            got = 'alle Raids sind sofort da, egal wie viele Orden, zu jeder Zeit'
        rows.append(('`%s`' % code, got))
    return table(('Code', 'Belohnung'), rows)


WHERE = {'CORVIN_1': 'Anfang: LINNEA und CORVIN im LABOR', 'CORVIN_2': 'CORVIN in MOOSHAIN', 'SILVAN': 'SILVAN', 'SERICA': 'Totem-Dressella, das Albtraum-Traunfugil und SERICA',
         'LINNEA': 'LINNEA am LEUCHTTURM', 'HELIO': 'SOLARA und HELIO auf dem Dach', 'NYX': 'STELLA und NYX', 'CORVIN_3': 'CORVIN am Steg'}


def cap_table():
    """die Grenze ist immer das staerkste Pokemon des naechsten Bosses"""
    text = read('src/caps.c')
    party = re.split(r'^=== (TRAINER_\w+) ===$', read('src/data/trainers_tourmaline.party'), flags=re.M)
    top = {}
    for name, block in zip(party[1::2], party[2::2]):
        m = re.search(r'^Difficulty: (\w+)', block, re.M)
        top.setdefault((name, m[1] if m else 'Normal'), max(int(x) for x in re.findall(r'^Level: (\d+)', block, re.M)))
    rows = []
    for name in re.findall(r'\{\w+,\s*\d+, TRAINER_ISLE_(\w+)\}', text):
        levels = [top.get(('TRAINER_ISLE_' + name, d)) for d in ('Normal', 'Hard', 'Extreme')]
        if None in levels or name not in WHERE:
            PROBLEMS.append('Level-Grenze: %s hat nicht drei Teams oder fehlt in WHERE' % name)
            continue
        rows.append([WHERE[name]] + levels)
    last = int(re.search(r'LEVEL_CAP_AFTER_LAST_BOSS (\d+)', text)[1])
    return table(('Bis zum Sieg gegen', 'Normal', 'Schwer', 'Extrem'), [[str(c) for c in r] for r in rows + [['danach: das Festland', last, last + 1, last + 2]]])


AUTO = {'trainer': trainer_tables, 'raids': raid_table, 'nester': nest_table, 'totems': totem_table, 'items': item_table, 'laeden': shop_table, 'wild': wild_table, 'codes': code_table, 'limits': cap_table}


def main():
    old = new = read(GUIDE)
    for name, make in AUTO.items():
        a, b = '<!-- AUTO %s -->' % name, '<!-- ENDE %s -->' % name
        if new.count(a) != 1 or new.count(b) != 1:
            sys.exit('In %s fehlt %s oder %s' % (GUIDE, a, b))
        new = new[:new.index(a) + len(a)] + '\n' + make() + '\n' + new[new.index(b):]
    for p in dict.fromkeys(PROBLEMS):
        print('ACHTUNG:', p)
    if '--check' in sys.argv:
        print('%s ist %s' % (GUIDE, 'aktuell' if old == new else 'VERALTET: python3 dev_scripts/tourmaline/story_guide.py starten'))
        sys.exit(old != new or bool(PROBLEMS))
    if old != new:
        with open(GUIDE, 'w', encoding='utf-8') as f:
            f.write(new)
    print('%s: %s' % (GUIDE, 'neu geschrieben' if old != new else 'war schon aktuell'))
    sys.exit(bool(PROBLEMS))


main()
