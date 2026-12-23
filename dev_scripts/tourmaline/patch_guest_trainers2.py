#!/usr/bin/env python3
"""Tourmaline: the second round of guest characters as opponents (after patch_guest_trainers.py).
Their defeated flags continue in the free block 0x020-0x04F. Run from the repository root."""
import sys

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new):
    n = load(path).count(old)
    if n != 1:
        sys.exit(f'{path}: expected 1 match, found {n}:\n{old}')
    files[path] = files[path].replace(old, new)


o = 'include/constants/opponents.h'
if 'TRAINER_GUEST_COURTNEY' in load(o):
    sys.exit('already patched')
FULL = 'Full Restore / Full Restore'
# id, name, class, pic, gender, music, AI, items, party
GUESTS = [
    ('COURTNEY', 'COURTNEY', 'Magma Admin', 'Courtney', 'Female', 'Magma', 'Smart Trainer', 'Hyper Potion / Hyper Potion',
     [('Mightyena', 44), ('Crobat', 45), ('Camerupt @ Cameruptite', 46)]),
    ('MARS', 'MARS', 'Pkmn Trainer 1', 'Mars', 'Female', 'Galactic', 'Smart Trainer', 'Hyper Potion / Hyper Potion',
     [('Golbat', 47), ('Bronzong', 47), ('Purugly', 48)]),
    ('SATURN', 'SATURN', 'Pkmn Trainer 1', 'Saturn', 'Male', 'Galactic', 'Smart Trainer', 'Hyper Potion / Hyper Potion',
     [('Kadabra', 47), ('Bronzong', 47), ('Toxicroak', 48)]),
    ('BARRY', 'BARRY', 'Pkmn Trainer 1', 'Barry', 'Male', 'Barry', 'Smart Trainer', FULL,
     [('Staraptor', 50), ('Heracross', 50), ('Roserade', 50), ('Floatzel', 50), ('Rapidash', 50), ('Empoleon', 52)]),
    ('CYNTHIA', 'CYNTHIA', 'Champion', 'Cynthia', 'Female', 'Cynthia', 'Smart Trainer', FULL,
     [('Spiritomb', 62), ('Roserade', 61), ('Togekiss', 62), ('Milotic', 62), ('Lucario', 63), ('Garchomp @ Garchompite', 65)]),
    ('HUGH', 'MATISSE', 'Pkmn Trainer 1', 'Hugh', 'Male', 'Intense', 'Smart Trainer', FULL,
     [('Unfezant', 50), ('Simisage', 49), ('Bouffalant', 50), ('Eelektross', 50), ('Emboar', 52)]),
    ('LUCIAN', 'LUCIAN', 'Elite Four', 'Lucian', 'Male', 'Elite Four', 'Smart Trainer', FULL,
     [('Mr. Mime', 57), ('Espeon', 57), ('Bronzong', 58), ('Alakazam', 58), ('Gallade', 60)]),
    ('FLINT', 'IGNAZ', 'Elite Four', 'Flint', 'Male', 'Elite Four', 'Smart Trainer', FULL,
     [('Rapidash', 57), ('Drifblim', 57), ('Lopunny', 58), ('Infernape', 58), ('Magmortar', 60)]),
    ('SHAUNTAL', 'ANISSA', 'Elite Four', 'Shauntal', 'Female', 'Elite Four', 'Smart Trainer', FULL,
     [('Cofagrigus', 57), ('Drifblim', 57), ('Golurk', 58), ('Jellicent', 58), ('Chandelure', 60)]),
    ('MARSHAL', 'EUGEN', 'Elite Four', 'Marshal', 'Male', 'Elite Four', 'Smart Trainer', FULL,
     [('Throh', 57), ('Sawk', 57), ('Breloom', 58), ('Mienshao', 58), ('Conkeldurr', 60)]),
    ('CAITLIN', 'KATTLEA', 'Elite Four', 'Caitlin', 'Female', 'Elite Four', 'Smart Trainer', FULL,
     [('Musharna', 57), ('Sigilyph', 57), ('Reuniclus', 58), ('Metagross', 58), ('Gothitelle', 60)]),
    ('SCIENTIST_COAT', 'FORSCHERIN', 'Scientist Frlg', 'Scientist Coat', 'Female', 'Female', 'Basic Trainer', 'Hyper Potion',
     [('Magneton', 46), ('Porygon2', 46), ('Klinklang', 47)]),
    ('WALLY_ORAS', 'HEIKO', 'Pkmn Trainer 1', 'Wally Oras', 'Male', 'Male', 'Smart Trainer', FULL,
     [('Altaria', 53), ('Delcatty', 53), ('Roserade', 53), ('Magnezone', 53), ('Gallade @ Galladite', 55)]),
]
FIRST = 887
N = len(GUESTS)
old = '#define TRAINER_GUEST_PHYCO                     886\n'
sub(o, old, old + ''.join(f'#define TRAINER_GUEST_{gid:<26}{FIRST + i}\n' for i, (gid, *_) in enumerate(GUESTS)))
sub(o, '#define TRAINERS_COUNT_EMERALD     887\n#define MAX_TRAINERS_COUNT_EMERALD 887\n',
    f'#define TRAINERS_COUNT_EMERALD     {FIRST + N}\n#define MAX_TRAINERS_COUNT_EMERALD {FIRST + N}\n')

party = '\n'
for gid, name, cls, pic, gender, music, ai, items, mons in GUESTS:
    party += f'=== TRAINER_GUEST_{gid} ===\nName: {name}\nClass: {cls}\nPic: {pic}\nGender: {gender}\nMusic: {music}\n'
    party += f'Items: {items}\nDouble Battle: No\nAI: {ai}\n'
    for species, level in mons:
        party += f'\n{species}\nLevel: {level}\n'
    party += '\n'
p = 'src/data/trainers.party'
files[p] = load(p).rstrip('\n') + '\n' + party.rstrip('\n') + '\n'
for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('patched', len(files), 'files,', N, 'more guest trainers')
