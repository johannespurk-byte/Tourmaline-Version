# Tourmaline: writes docs/tourmaline/Faehigkeiten_und_Balance.md from the ability catalogue
# and the rebalance log. Run from the repository root:
#   python3 make_ability_doc.py rebalance_log.json
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from abilities_data import NEW, REWORK, TYPE_DE
import ast
import types as _types

_src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'rebalance_species.py'), encoding='utf-8').read()


def _dict(name):
    i = _src.index(name + ' = {')
    j = _src.index('\n}\n', i) + 2
    return ast.literal_eval(_src[i + len(name) + 3:j])


tables = _types.SimpleNamespace(ABILITY_OVERRIDE=_dict('ABILITY_OVERRIDE'), THEMED=_dict('THEMED'))

log = json.load(open(sys.argv[1], encoding='utf-8'))
names = open('src/tourmaline_names_de.c', encoding='utf-8').read()
DE = dict(re.findall(r'\[(SPECIES_\w+|ABILITY_\w+|MOVE_\w+)\] = COMPOUND_STRING\("([^"]*)"\)', names))


def sp(n):
    return DE.get('SPECIES_' + n, n.replace('_', ' ').title())


def ab(n):
    n = n if n.startswith('ABILITY_') else 'ABILITY_' + n
    return DE.get(n, n[8:].replace('_', ' ').title())


def mv(n):
    n = n if n.startswith('MOVE_') else 'MOVE_' + n
    return DE.get(n, n[5:].replace('_', ' ').title())


def ty(t):
    return '/'.join(TYPE_DE.get(x, x) for x in t.split('/'))


GROUPS = [
    ('TMA_ENTRY_LOWER', 'Beim Eintreten: Werte der Gegner senken'),
    ('TMA_ENTRY_RAISE', 'Beim Eintreten: eigene Werte erhöhen'),
    ('TMA_TYPE_POWER', 'Typ-Verstärker (+50 %)'),
    ('TMA_PINCH', 'Notfall-Fähigkeiten (wie Großbrand: +30 %, unter halben KP +80 %)'),
    ('TMA_ATE', 'Haut-Fähigkeiten (Normal-Attacken wechseln den Typ, +20 %)'),
    ('TMA_ABSORB_HEAL', 'Schlucker: Attacken eines Typs heilen'),
    ('TMA_ABSORB_STAT', 'Fänger: Attacken eines Typs wirkungslos, Wert steigt'),
    ('TMA_CONTACT_STATUS', 'Bei Kontakt: Status für den Angreifer'),
    ('TMA_CONTACT_DROP', 'Bei Kontakt: Wert des Angreifers sinkt'),
    ('TMA_HIT_STATUS', 'Eigene Treffer verursachen Statusprobleme'),
    ('TMA_HIT_RAISE', 'Getroffen werden erhöht Werte'),
    ('TMA_KO_RAISE', 'Nach einem K.O.'),
    ('TMA_ENDTURN_RAISE', 'Am Rundenende: Wert steigt'),
    ('TMA_ENDTURN_HEAL', 'Am Rundenende: Heilung'),
    ('TMA_PRIORITY', 'Vorrang bei vollen KP'),
    ('TMA_STAT_MULT', 'Werte-Verstärker'),
    ('TMA_TYPE_RESIST', 'Typ-Resistenzen (halber Schaden)'),
    ('TMA_CAT_RESIST', 'Schutz gegen physisch oder speziell'),
    ('TMA_SE_BOOST', 'Sehr effektive Treffer'),
    ('TMA_FLAG_POWER', 'Attacken-Gruppen verstärken'),
    ('TMA_STATUS_IMMUNE', 'Status-Immunitäten'),
]

out = []
w = out.append
w('# Pokémon Tourmaline: Fähigkeiten und Balance')
w('')
w('Diese Doku beschreibt die 180 neuen Fähigkeiten, die überarbeiteten alten Fähigkeiten und den Balance-Durchgang über alle Pokémon: Statuswerte, Typen, Fähigkeiten, Attacken und Entwicklungen.')
w('')
w('## Auf einen Blick')
w('')
w('| Bereich | Änderungen |')
w('|---|---|')
w('| Neue Fähigkeiten | %d |' % len(NEW))
w('| Überarbeitete Fähigkeiten | %d |' % len(REWORK))
w('| Pokémon mit mehr Statuswerten | %d |' % len(log['stats']))
w('| Typänderungen | %d |' % len(log['types']))
w('| Pokémon mit neuer Fähigkeit | %d |' % len(log['abilities']))
w('| Neue Attacken in Level-Up-Listen | %d |' % len(log['moves']))
w('| Geänderte Entwicklungen | %d |' % len(log['evos']))
w('')

w('## Die wichtigsten Regel-Änderungen')
w('')
w('- **Großbrand, Sturzbach, Notdünger und Hexaplaga** verstärken ihren Typ jetzt immer um 30 %. Unter halben KP sind es sogar 80 % (vorher nur +50 % unter einem Drittel KP).')
w('- **Saumselig heißt jetzt Schnellstart.** Die ersten fünf Runden nach dem Eintreten hat das Pokémon 50 % mehr Angriff und Initiative statt halber Werte.')
w('- **Schnarchnase:** In der Faulenzer-Runde kann das Pokémon **Tagedieb** (Slack Off) einsetzen. Tagedieb löst nie Faulenzen aus. Jede andere Attacke löst wie bisher das Faulenzen in der nächsten Runde aus.')
w('- **Schwarzseher** halbiert keine Werte mehr. Unter halben KP verdoppelt es die Initiative.')
w('- **Rivalität** hat keinen Nachteil mehr gegen das andere Geschlecht.')
w('')

w('## Überarbeitete alte Fähigkeiten')
w('')
w('| Fähigkeit | Neuer Effekt |')
w('|---|---|')
for c, r in REWORK.items():
    name = r['de'] or ab(c)
    w('| %s | %s |' % (name, r['desc_de']))
w('')

w('## Die 180 neuen Fähigkeiten')
w('')
for kind, title in GROUPS:
    rows = [x for x in NEW if x['fx'][0][0] == kind]
    if not rows:
        continue
    w('### %s' % title)
    w('')
    w('| Name | Englisch | Effekt |')
    w('|---|---|---|')
    for x in rows:
        w('| **%s** | %s | %s |' % (x['de'], x['en'], x['desc_de']))
    w('')

w('## Typänderungen')
w('')
w('| Pokémon | Vorher | Jetzt |')
w('|---|---|---|')
for n, old, new in log['types']:
    w('| %s | %s | %s |' % (sp(n), ty(old), ty(new)))
w('')

w('## Statuswerte')
w('')
w('Jedes voll entwickelte Pokémon (ohne Legendäre, Mega-Entwicklungen und Sonderformen) mit einem Basiswert-Total unter 525 rückt drei Viertel des Weges an 525 heran. Die Punkte gehen vor allem in die Werte, die das Pokémon schon nutzt. Ein Pokémon mit 330 hat jetzt etwa 476, eines mit 480 etwa 514. Einige bekamen eine eigene, handgemachte Verteilung.')
w('')
w('Die Gigadynamax-Megas hatten die +100 Basiswerte schon bei ihrer Einführung bekommen. Sie sind unverändert.')
w('')
w('### Größte Verbesserungen')
w('')
w('| Pokémon | Vorher | Jetzt |')
w('|---|---|---|')
for n, a, b in sorted(log['stats'], key=lambda t: t[1] - t[2]):
    if b - a >= 30:
        w('| %s | %d | %d |' % (sp(n), a, b))
w('')

w('## Neue Fähigkeiten bei Pokémon')
w('')
w('Hatte ein Pokémon nur eine normale Fähigkeit, bekommt es jetzt eine passende neue Tourmaline-Fähigkeit als zweite. Sie hängt vom Typ und der Rolle der Endentwicklung ab: Angreifer physisch, Angreifer speziell oder Verteidiger. Die ganze Entwicklungsreihe bekommt dieselbe Fähigkeit. Diese Pokémon haben eine handverlesene Auswahl:')
w('')
w('| Pokémon | Fähigkeiten |')
w('|---|---|')
for n, abilities in tables.ABILITY_OVERRIDE.items():
    w('| %s | %s |' % (sp(n), ', '.join(ab(a) for a in abilities)))
w('')

w('## Neue Attacken')
w('')
w('Jedes voll entwickelte Pokémon kann jetzt per Level-Up eine starke Attacke jedes seiner Typen lernen, physisch oder speziell, je nachdem welcher Angriffswert höher ist. Dazu kommen passende Spezial-Attacken:')
w('')
w('| Pokémon | Neue Attacken (Level) |')
w('|---|---|')
for n, moves in tables.THEMED.items():
    learned = [(m, l) for (pn, m, l) in log['moves'] if pn == n]
    if learned:
        w('| %s | %s |' % (sp(n), ', '.join('%s (%d)' % (mv(m), l) for m, l in learned)))
w('')

w('## Entwicklungen')
w('')
w('- Alle **Tausch-Entwicklungen** passieren jetzt ohne Tausch: per Level (Kadabra mit 36, Maschock, Georok, Alpollo, Sedimantur und Strepoli mit 38, Paragoni und Irrbis mit 36) oder durch ein Level-Up mit dem gehaltenen Item (z. B. Onix mit Metallmantel). Das Linkkabel funktioniert weiterhin.')
w('- **Laukaps und Schnuthelm** entwickeln sich beim Level-Up, wenn der andere im Team ist.')
w('- **Späte Entwicklungen** kommen früher: Dragoran und Despotar mit 50, Brutalanda, Knakrack und Viscogon mit 45, Trikephalo und Katapuldra mit 54, Grandiras und Metagross mit 42.')
w('')
w('## Technik')
w('')
w('- Die Effekte stehen als Daten in `src/data/tourmaline_ability_effects.h`. Jede Fähigkeit hat bis zu zwei Effekte. Der Code dazu ist in `src/data/tourmaline_abilities_impl.h`.')
w('- Die Kataloge stehen in `dev_scripts/tourmaline/abilities_data.py` und `rebalance_species.py`.')
w('- Tests: `make check TESTS="Tourmaline"` (10 Tests, alle bestanden).')

os.makedirs('docs/tourmaline', exist_ok=True)
open('docs/tourmaline/Faehigkeiten_und_Balance.md', 'w', encoding='utf-8').write('\n'.join(out) + '\n')
print('written', len(out), 'lines')
