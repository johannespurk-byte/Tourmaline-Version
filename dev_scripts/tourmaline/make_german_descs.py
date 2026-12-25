#!/usr/bin/env python3
"""Tourmaline: German descriptions for moves, items, abilities and Pokédex entries.

Takes the German texts from the PokeAPI flavor-text tables (move_flavor_text, item_flavor_text,
ability_flavor_text, pokemon_species_flavor_text), newest game first, and keeps the first one that
fits the space the game gives each kind (lines and pixel width, measured with the game's font).
Moves the Tourmaline reworks changed get the hand-written texts of german_move_descs.py; Mega
Stones get a German text made from the Pokémon's German name. Anything that fits nowhere stays
English. Writes src/tourmaline_descs_de.c. Texts that are already in that file stay as they are
(other scripts add some of their own); only what is missing gets filled in.

Usage, from the repository root:  python3 dev_scripts/tourmaline/make_german_descs.py <csv folder>
"""
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from desc_common import KINDS, CHARCODE, game_descs, text_width
from german_move_descs import REWORKED_MOVES_DE
from german_hand_moves1 import HAND_MOVES_1
from german_hand_moves2 import HAND_MOVES_2
from german_hand_items import HAND_ITEMS
from german_hand_abilities import HAND_ABILITIES
from german_hand_species import HAND_SPECIES

DE, EN = '6', '9'
CSV = sys.argv[1]
# lines and pixel width of the windows: moves 144 (battle), items 109 (bag), abilities 144 (summary)
SPACE = {'move': (2, 144), 'item': (3, 109), 'ability': (1, 144), 'species': (4, 222)}
# a text that does not fit in the normal font may use a narrower one (it starts with a font code)
FONTS = {'move': ('normal', 'narrow', 'narrower'), 'item': ('normal', 'narrow', 'narrower'),
         'ability': ('normal', 'narrow', 'narrower'),
         'species': ('normal',)}
FONT_CODE = {'normal': '', 'narrow': '{FONT_NARROW}', 'narrower': '{FONT_NARROWER}'}
FIX = {'\u2019': '’', "'": '’', '\u2018': '’', '\u201e': '“', '\u201c': '“', '\u201d': '”',
       '\u2013': '-', '\u2014': '-', '\u2026': '...', '\u00ad': '', '\u00a0': ' ', '\u2002': ' '}


def read(name):
    with open(os.path.join(CSV, name + '.csv'), encoding='utf-8') as f:
        return list(csv.DictReader(f))


def norm(s):
    s = s.lower().replace('é', 'e').replace('♀', 'f').replace('♂', 'm')
    return re.sub(r'[^a-z0-9]', '', s)


def clean(t):
    t = t.replace('\f', ' ').replace('\n', ' ')
    t = ''.join(FIX.get(c, c) for c in t)
    t = re.sub(r'\s+', ' ', t).strip()
    if t == 'N/A':
        return None
    t = t.replace('POKéMON', 'Pokémon').replace('POKEMON', 'Pokémon')
    if any(c not in CHARCODE for c in t) or '"' in t or '{' in t:
        return None
    return t


def wrap1(t, lines, width, font):
    out, cur = [], ''
    for w in t.split(' '):
        nxt = (cur + ' ' + w) if cur else w
        if text_width(nxt, font) <= width:
            cur = nxt
        else:
            if not cur or text_width(w, font) > width:
                return None
            out.append(cur)
            cur = w
    out.append(cur)
    return '\n'.join(out) if len(out) <= lines else None


# the usual abbreviations of the German games, used only when a text does not fit otherwise
ABBREV = [('Spezial-Verteidigung', 'Spez.-Vert.'), ('Spezial-Angriff', 'Spez.-Angr.'), ('Spezialangriff', 'Spez.-Angr.'),
          ('Spezialverteidigung', 'Spez.-Vert.'), ('Verteidigung', 'Vert.'), ('Initiative', 'Init.'),
          ('eventuell', 'evtl.'), ('Eventuell', 'Evtl.'), ('Statuswerte', 'Werte'), ('Statuswert', 'Wert'),
          ('Statusprobleme', 'Statusprobl.'), ('Volltrefferquote', 'Volltreffer-Rate'), ('Anwenders', 'Anw.'),
          ('Anwender', 'Anw.'), ('Attacken', 'Att.'), ('Attacke', 'Att.'), ('gegnerischen', 'gegn.'),
          ('gegnerische', 'gegn.'), ('Pokémon', 'PKMN'), ('Runden', 'Rd.'), ('Genauigkeit', 'Genauigk.'),
          ('Fähigkeit', 'Fähigk.'), ('zum Beispiel', 'z. B.'), ('Trainers', 'Trainers'), (' und ', ' u. '),
          ('Der Anw. ', 'Anw. '), ('Die Att. ', 'Att. ')]


def abbreviate(t):
    for a, b in ABBREV:
        t = t.replace(a, b)
    return t


def wrap(t, lines, width, fonts=('normal',)):
    for text in (t, abbreviate(t)):
        for font in fonts:
            w = wrap1(text, lines, width, font)
            if w is not None:
                return FONT_CODE[font] + w
    return None


def flavor(kind_csv, names_csv, flavor_csv, id_col, order_col, fid_col=None):
    fid_col = fid_col or id_col
    ident = {r['id']: r['identifier'] for r in read(kind_csv)}
    en_names = {}
    for r in read(names_csv):
        if r['local_language_id'] == EN:
            en_names[r[id_col]] = r['name']
    texts = {}
    for r in read(flavor_csv):
        if r['language_id'] == DE:
            texts.setdefault(r[fid_col], []).append((int(r[order_col]), r['flavor_text']))
    by_ident, by_en = {}, {}
    for i, lst in texts.items():
        lst = [t for _, t in sorted(lst, key=lambda x: -x[0])]
        if i in ident:
            by_ident[re.sub(r'[^a-z0-9]', '_', ident[i].lower())] = lst
        if i in en_names:
            by_en.setdefault(norm(en_names[i]), lst)
    return by_ident, by_en


def game_names(prefix, path_list, field):
    out = {}
    for p in path_list:
        text = open(p, encoding='utf-8').read()
        heads = list(re.finditer(r'\[(' + prefix + r'\w+)\]\s*=\s*\{', text))
        for i, m in enumerate(heads):
            end = heads[i + 1].start() if i + 1 < len(heads) else len(text)
            f = re.search(r'\.' + field + r'\s*=\s*(?:_|COMPOUND_STRING|ITEM_NAME)\("((?:[^"\\]|\\.)*)"', text[m.end():end])
            if f:
                out.setdefault(m.group(1), f.group(1))
    return out


# German species names, for the Mega Stone texts
species_de = {}
_ids = {r['id']: r for r in read('pokemon_species')}
_en, _de = {}, {}
for r in read('pokemon_species_names'):
    if r['local_language_id'] == EN:
        _en[r['pokemon_species_id']] = r['name']
    elif r['local_language_id'] == DE:
        _de[r['pokemon_species_id']] = r['name']
for i in _en:
    if i in _de:
        species_de[norm(_en[i])] = _de[i]

SOURCES = {
    'move': flavor('moves', 'move_names', 'move_flavor_text', 'move_id', 'version_group_id'),
    'item': flavor('items', 'item_names', 'item_flavor_text', 'item_id', 'version_group_id'),
    'ability': flavor('abilities', 'ability_names', 'ability_flavor_text', 'ability_id', 'version_group_id'),
    'species': flavor('pokemon_species', 'pokemon_species_names', 'pokemon_species_flavor_text', 'pokemon_species_id', 'version_id', 'species_id'),
}
FIELD = {'move': 'name', 'item': 'name', 'ability': 'name', 'species': 'speciesName'}
ARRAYS = {'move': ('gTourmalineMoveDescsDe', 'MOVES_COUNT_ALL'), 'item': ('gTourmalineItemDescsDe', 'ITEMS_COUNT'),
          'ability': ('gTourmalineAbilityDescsDe', 'ABILITIES_COUNT'), 'species': ('gTourmalineSpeciesDescsDe', 'NUM_SPECIES')}
HAND = {'move': {**HAND_MOVES_1, **HAND_MOVES_2}, 'item': HAND_ITEMS, 'ability': HAND_ABILITIES,
        'species': HAND_SPECIES}
MEGA = re.compile(r'^This stone enables (.+?) to Mega Evolve in battle\.$')

# what the file already has
kept, kept_order = {}, {}
_old = open('src/tourmaline_descs_de.c', encoding='utf-8').read()
for m in re.finditer(r'\[((MOVE|ITEM|ABILITY|SPECIES)_\w+)\] = COMPOUND_STRING\(((?:\s*"(?:[^"\\]|\\.)*")+)\)', _old):
    text = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(3))).replace('\\n', '\n')
    if text != 'N/A':
        kept[m.group(1)] = text
        kept_order.setdefault(m.group(2).lower(), []).append(m.group(1))

out = ['// Tourmaline: German descriptions, made by dev_scripts/tourmaline/make_german_descs.py',
       '// from the PokeAPI flavor texts. Do not edit by hand.',
       '#include "global.h"', '#include "constants/species.h"', '#include "constants/moves.h"',
       '#include "constants/items.h"', '#include "constants/abilities.h"', '#include "tourmaline_names.h"', '']
report = []
for kind, (paths, prefix) in KINDS.items():
    lines, width = SPACE[kind]
    by_ident, by_en = SOURCES[kind]
    names = game_names(prefix, paths, FIELD[kind])
    entries = []
    for p in paths:
        entries += game_descs(p, prefix)
    english_of = dict(entries)
    first_of_name = {}
    for c, _ in entries:
        first_of_name.setdefault(names.get(c), c)
    rows, nofit, missing, failed_hand = [], 0, 0, []
    done = {}
    for const, english in entries:
        key = const[len(prefix):].lower()
        cands = None
        hand = REWORKED_MOVES_DE.get(const) if kind == 'move' else None
        if hand is not None:
            w = wrap(hand, lines, width, FONTS[kind])
            if w is None:
                failed_hand.append(const)
            else:
                rows.append((const, w))
                done[const] = w
            continue
        flat = re.sub(r'\s+', ' ', english.replace('\n', ' ')).strip()
        m = MEGA.match(flat) if kind == 'item' else None
        if m:
            sp = species_de.get(norm(m.group(1)), m.group(1))
            cands = ['Mit diesem Stein kann %s im Kampf die Mega-Entwicklung vollziehen.' % sp,
                     'Mit diesem Stein kann %s im Kampf mega-entwickeln.' % sp,
                     'Lässt %s im Kampf mega-entwickeln.' % sp]
        elif kind == 'species':
            # the Pokémon itself (or its first form), and other forms that share its English entry
            first = first_of_name.get(names.get(const))
            cands = by_ident.get(key)
            if cands is None and first == const:
                cands = by_en.get(norm(names.get(const, '')))
            if cands is None:
                if first and first != const and english_of.get(first) == english and first in done:
                    rows.append((const, done[first]))
                    done[const] = done[first]
                    continue
        elif kind == 'item' and re.match('ITEM_[TH]M_', const): # what the move does
            move = const[8:]
            cands = [REWORKED_MOVES_DE.get('MOVE_' + move)] if 'MOVE_' + move in REWORKED_MOVES_DE else []
            cands += SOURCES['move'][0].get(move.lower(), [])
            cands += [HAND['move'][move]] if move in HAND['move'] else []
            cands = cands or None
        else:
            cands = by_ident.get(key) or by_en.get(norm(names.get(const, '')))
        found = None
        hkey = const[len(prefix):]
        if hkey in HAND.get(kind, {}): # written by hand: fits the numbers of this game
            found = wrap(HAND[kind][hkey], lines, width, FONTS[kind])
            if not found:
                failed_hand.append(const)
        for t in cands or []:
            if found:
                break
            t = clean(t)
            found = wrap(t, lines, width, FONTS[kind]) if t else None
            if found:
                break
        if found:
            rows.append((const, found))
            done[const] = found
        elif not cands:
            missing += 1
        else:
            nofit += 1
    rows = [(c, kept[c]) for c in kept_order.get(kind, [])] + [(c, w) for c, w in rows if c not in kept]
    arr, count = ARRAYS[kind]
    out.append('const u8 *const %s[%s] =' % (arr, count))
    out.append('{')
    for c, w in rows:
        body = '\n'.join('        "%s"' % l for l in w.replace('\n', '\\n\n').split('\n'))
        out.append('    [%s] = COMPOUND_STRING(\n%s),' % (c, body))
    out.append('};')
    out.append('')
    report.append('%-8s %4d of %4d German, %3d without German text, %3d too long everywhere' % (kind, len(rows), len(entries), missing, nofit))
    if kind != 'species':
        have = {c for c, _ in rows}
        report.append('    English only: ' + ' '.join(c for c, _ in entries if c not in have))
    if failed_hand:
        report.append('    hand-written texts that do not fit: ' + ', '.join(failed_hand))
open('src/tourmaline_descs_de.c', 'w', encoding='utf-8').write('\n'.join(out))
print('\n'.join(report))
