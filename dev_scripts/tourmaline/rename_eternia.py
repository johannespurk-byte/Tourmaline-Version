#!/usr/bin/env python3
"""Tourmaline: the region is called ETERNIA and the professor is PROF. CEDAR (German: PROF. ZEDER).

Changes only the text the player reads: .string lines of the script files, string literals in C
files, and the German dialogue sources (dev_scripts/tourmaline/dialogue_de, battle_de). Labels,
constants and file names (REGION_HOENN, ..._Birch...) stay as they are.
make_german_battle.py is not run again: src/tourmaline_battle_de.c has later hand fixes.
Afterwards run make_german_dialogue.py to rebuild data/text_de/dialogue_de.inc.
Prints English lines that grew wider than a message box. Run from the repository root.
"""
import glob, os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__))))
from desc_common import text_width

RULES = [
    (r'\bHOENN\b', 'ETERNIA'), (r'\bHoenn\b', 'Eternia'),
    (r'\bBIRCH\b', 'CEDAR'), (r'\bBirch\b', 'Cedar'),
    (r'\bHOENNS\b', 'ETERNIAS'), (r'\bBIRKS\b', 'ZEDERS'), (r'\bBIRK\b', 'ZEDER'), (r'\bBirks\b', 'Zeders'), (r'\bBirk\b', 'Zeder'),
]
def rename(s):
    for a, b in RULES:
        s = re.sub(a, b, s)
    return s

changed, wide = {}, []
STR = re.compile(r'"((?:[^"\\]|\\.)*)"')

def fix_literals(line):
    return STR.sub(lambda m: '"' + rename(m.group(1)) + '"', line)

# script and text files
for p in sorted(glob.glob('data/maps/*/scripts.inc') + glob.glob('data/scripts/*.inc') + glob.glob('data/text/*.inc')
                + glob.glob('data/*.s') + glob.glob('data/*.inc')):
    src = open(p, encoding='utf-8').read()
    out = []
    for line in src.split('\n'):
        if re.match(r'\s*\.string\s+"', line):
            new = fix_literals(line)
            if new != line:
                text = STR.search(new).group(1)
                for part in re.split(r'\\[nlp]', text):
                    plain = re.sub(r'\{[^}]*\}', 'XXXXXXX', part).replace('$', '')
                    if text_width(plain) > 208:
                        wide.append((p, plain))
            line = new
        out.append(line)
    new = '\n'.join(out)
    if new != src:
        changed[p] = new

# C sources: only string literals, not includes or graphics paths
for p in sorted(glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.h', recursive=True)):
    src = open(p, encoding='utf-8').read()
    if not re.search(r'HOENN|Hoenn|BIRCH|Birch|BIRK|Birk', src):
        continue
    out = []
    for line in src.split('\n'):
        if '"' in line and not re.search(r'#include|INCGFX|INCBIN|graphics/|\.png|\.pal', line):
            line = fix_literals(line)
        out.append(line)
    new = '\n'.join(out)
    if new != src:
        changed[p] = new

# German sources
for p in sorted(glob.glob('dev_scripts/tourmaline/dialogue_de/*.txt') + glob.glob('dev_scripts/tourmaline/battle_de/*.txt')):
    src = open(p, encoding='utf-8').read()
    out = []
    for line in src.split('\n'):
        if ' = ' in line and not line.startswith('#'):
            k, v = line.split(' = ', 1)
            line = k + ' = ' + rename(v)
        elif line.startswith('#'):
            line = rename(line)
        out.append(line)
    new = '\n'.join(out)
    if new != src:
        changed[p] = new
p = 'dev_scripts/tourmaline/german_hand_species.py'
s = open(p, encoding='utf-8').read()
s2 = fix_literals(s.replace("'auf ihren Reisen durch Hoenn'", "'auf ihren Reisen durch Eternia'"))
if s2 != s:
    changed[p] = s2

for p, t in changed.items():
    open(p, 'w', encoding='utf-8').write(t)
print('changed', len(changed), 'files')
for p, l in wide:
    print('WIDE', p, l)
