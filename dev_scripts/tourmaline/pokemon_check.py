#!/usr/bin/env python3
"""Turmalin: Passen die abgeschalteten Pokémon-Familien noch zum Spiel?

In include/config/species_enabled.h steht FALSE bei allen Familien, die in ETERNIA nirgends vorkommen; sie brauchen
dann keinen Platz in der ROM. Dieses Werkzeug sucht alle Pokémon in wilden Begegnungen, Trainern, Raids, Totems,
Karten und im Turmalin-Code und meldet

  FEHLT    das Pokémon wird benutzt, seine Familie ist aber abgeschaltet -> dort TRUE eintragen (Exit-Code 1)
  UNNÖTIG  die Familie ist an, wird aber nirgends gefunden (nur ein Hinweis)

  python3 dev_scripts/tourmaline/pokemon_check.py          aus dem Hauptordner des Projekts
"""
import glob
import re
import sys


def read(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        return f.read()


def families():
    """Pokémon -> Familie, aus den #if P_FAMILY_... der Datendateien"""
    fam = {}
    for path in glob.glob('src/data/pokemon/species_info/gen_*.h'):
        stack = []
        for line in read(path).split('\n'):
            line = line.strip()
            if re.match(r'#\s*if', line):
                m = re.search(r'P_FAMILY_\w+', line)
                stack.append(m[0] if m else None)
            elif re.match(r'#\s*endif', line) and stack:
                stack.pop()
            else:
                m = re.match(r'\[(SPECIES_\w+)\]', line)
                family = next((s for s in stack if s), None)
                if m and family:
                    fam[m[1]] = family
    # other names for the same species (SPECIES_FLABEBE = SPECIES_FLABEBE_RED)
    alias = dict(re.findall(r'\b(SPECIES_\w+)\s*=\s*(SPECIES_\w+)', read('include/constants/species.h')))
    alias.update(re.findall(r'#define\s+(SPECIES_\w+)\s+(SPECIES_\w+)', read('include/constants/species.h')))
    for name, other in alias.items():
        for _ in range(4):
            other = alias.get(other, other)
        if other in fam:
            fam.setdefault(name, fam[other])
    return fam


def party_species(text):
    """die erste Zeile jedes Pokémon: Name (Art) (M) @ Item"""
    for block in re.split(r'\n\s*\n', text):
        line = block.strip().split('\n')[0].split('@')[0]
        if not line or line.startswith(('=', '/', '#', 'Name')):
            continue
        line = re.sub(r'\((M|F)\)', '', line).strip()
        m = re.search(r'\(([^)]+)\)$', line)
        name = (m[1] if m else line).upper().replace("'", '').replace('’', '').replace('.', '')
        yield 'SPECIES_' + re.sub(r'[^A-Z0-9_]+', '_', name).strip('_') if not name.startswith('SPECIES_') else name


def used():
    found = {}
    for path in ['src/data/trainers.party', 'src/data/trainers_tourmaline.party', 'src/data/battle_partners.party']:
        for species in party_species(read(path)):
            found.setdefault(species, path)
    skip = ('autopilot', 'names', 'descs')  # tests and the lists of all German names
    paths = (['src/data/wild_encounters.json', 'src/starter_choose.c'] + glob.glob('src/tourmaline*.c')
             + glob.glob('src/tourmaline/*.c') + glob.glob('src/data/tourmaline/**/*.h', recursive=True)
             + glob.glob('src/data/tourmaline*.h') + glob.glob('data/scripts/*.inc') + ['data/event_scripts.s']
             + glob.glob('data/maps/*/map.json') + glob.glob('data/maps/*/*.inc') + glob.glob('data/tourmaline/*'))
    for path in paths:
        if not any(s in path for s in skip):
            for species in re.findall(r'\bSPECIES_\w+', read(path)):
                found.setdefault(species, path)
    return found


def main():
    fam = families()
    off = set(re.findall(r'#define\s+(P_FAMILY_\w+)\s+FALSE', read('include/config/species_enabled.h')))
    needed, bad = set(), 0
    # families that other data builds on: the shapes of TURMALIN's own evolutions
    for table in re.findall(r's(\w+?)FormSpeciesIdTable', read('src/data/pokemon/species_info/tourmaline_new_mons.h')):
        species = 'SPECIES_' + re.sub(r'(?<!^)(?=[A-Z])', '_', table).upper()
        needed.add(fam.get(species))
    for species, path in sorted(used().items()):
        family = fam.get(species)
        needed.add(family)
        if family in off:
            bad += 1
            print(f'FEHLT    {species} ({path}): {family} ist abgeschaltet')
    for family in sorted(set(fam.values()) - off - needed):
        if off:  # seit alle Pokémon im Spiel sind, wäre das nur eine lange Liste
            print(f'UNNÖTIG  {family}')
    print(f'{len(set(fam.values()) - off)} Familien an, {len(off)} aus, {bad} Fehler')
    return bad


if __name__ == '__main__':
    sys.exit(1 if main() else 0)
