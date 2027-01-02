#!/usr/bin/env python3
"""Tourmaline: writes docs/tourmaline/Balance_Paket_4.md from rebalance4_data.py and the log of rebalance4.py.
Usage: python3 dev_scripts/tourmaline/make_balance_doc.py <log.json>"""
import json, re, sys
sys.path.insert(0, 'dev_scripts/tourmaline')
import rebalance4_data as D
log = json.load(open(sys.argv[1]))


def table(name):
    s = open('src/tourmaline_names_de.c', encoding='utf-8').read()
    return dict(re.findall(r'\[%s_(\w+)\] = COMPOUND_STRING\("([^"]*)"\)' % name, s))


MV, AB, SP = table('MOVE'), table('ABILITY'), table('SPECIES')
TY = dict(FIRE='Feuer', WATER='Wasser', GRASS='Pflanze', ELECTRIC='Elektro', ICE='Eis', FIGHTING='Kampf', POISON='Gift', GROUND='Boden', FLYING='Flug',
          PSYCHIC='Psycho', BUG='Käfer', ROCK='Gestein', GHOST='Geist', DRAGON='Drache', DARK='Unlicht', STEEL='Stahl', FAIRY='Fee', SOUND='Schall', NORMAL='Normal')


def sp(c):
    base = SP.get(c) or re.sub(r'_(MEGA|ALOLA|GALAR|HISUI|PALDEA|ETERNIA).*', '', c).title()
    form = ' '.join(w for w in ('MEGA_X', 'MEGA_Y', 'MEGA', 'ALOLA', 'GALAR', 'HISUI', 'PALDEA', 'ETERNIA') if re.search(r'_%s\b' % w, c))
    form = form.split(' ')[0].replace('_', ' ').title()
    return base + (' (%s)' % form if form else '')


o = ['# Balance, Paket 4', '', 'Gemacht von `dev_scripts/tourmaline/rebalance4.py` mit den Listen aus `rebalance4_data.py`.', '',
     '## Neue Attacken', '', '| Attacke | Typ | Stärke | Genauigkeit | Was sie tut |', '|---|---|---|---|---|']
for m in D.NEW:
    o.append('| %s | %s | %s | %s | %s |' % (m['de'], TY[m['type']], m['power'] or '–', m['acc'] or '–', m['desc_de']))
o += ['', '## Attacken, die niemand mehr lernt', '', 'Ihre Daten bleiben in der ROM, damit alte Spielstände funktionieren: ' + ', '.join(MV.get(b, b.replace('_', ' ').title()) for b in D.BAD_MOVES) + '.',
      '', '## Die 100 TMs', '', '| TM | Attacke | TM | Attacke | TM | Attacke | TM | Attacke |', '|---|---|---|---|---|---|---|---|']
for i in range(25):
    o.append('| ' + ' | '.join('%d | %s' % (i + k + 1, MV.get(D.TMS[i + k], D.TMS[i + k].replace('_', ' ').title())) for k in (0, 25, 50, 75)) + ' |')
o += ['', '## Neue Fähigkeiten', '', '| Fähigkeit | Wirkung | Pokémon |', '|---|---|---|']
for c, v in D.NEW_ABILITIES.items():
    o.append('| %s | %s | %s |' % (v[1], v[3], ', '.join(sp(n) for n, a in D.ABIL.items() if c in a)))
o += ['', '## Alte Fähigkeiten mit zusätzlicher Wirkung', '', '| Fähigkeit | Wirkung |', '|---|---|']
o += ['| %s | %s |' % (AB.get(c, c.title()), v[1]) for c, v in D.UPGRADES.items()]
o += ['', '## Neue Typen', '', '| Pokémon | vorher | jetzt |', '|---|---|---|']
ty = lambda t: '/'.join(TY.get(x, x) for x in t.split('/'))
o += ['| %s | %s | %s |' % (sp(a), ty(b), ty(c)) for a, b, c in log['types']]
o += ['', '## Neue Basiswerte', '', 'KP / Angriff / Verteidigung / Spezial-Angriff / Spezial-Verteidigung / Initiative', '', '| Pokémon | vorher | jetzt |', '|---|---|---|']
f = lambda s: ' / '.join(str(s[i]) for i in (0, 1, 2, 4, 5, 3)) + ' = **%d**' % sum(s)
o += ['| %s | %s | %s |' % (sp(a), f(b), f(c)) for a, b, c in log['stats']]
o += ['', '## Neue Entwicklungen', '', '| Pokémon | jetzt |', '|---|---|']


def evo(t):
    out = []
    for m in re.finditer(r'\{(EVO_\w+), (\w+), SPECIES_(\w+)(, CONDITIONS\((.*?)\)\})?', t):
        how = 'Level ' + m.group(2) if m.group(1) == 'EVO_LEVEL' else 'Item' if m.group(1) == 'EVO_ITEM' else None
        if not how:
            continue
        c = m.group(5) or ''
        how += ', nachts' if 'IF_TIME, TIME_NIGHT' in c else ', am Tag' if 'IF_NOT_TIME, TIME_NIGHT' in c else ''
        how += ', männlich' if 'MON_MALE' in c else ', weiblich' if 'MON_FEMALE' in c else ''
        out.append('%s (%s)' % (sp(m.group(3)), how))
    return ', '.join(out)


o += ['| %s | %s |' % (sp(a), evo(c)) for a, b, c in log['evos']]
open('docs/tourmaline/Balance_Paket_4.md', 'w', encoding='utf-8').write('\n'.join(o) + '\n')
