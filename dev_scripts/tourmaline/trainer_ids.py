#!/usr/bin/env python3
"""Tourmaline: numbers for the trainers of src/data/trainers_tourmaline.party. Runs with every make.
   A trainer without a number gets the next free one. A number is never changed or given away again, because
   the save file remembers defeated trainers by it. The file is only written if there is something new."""
import re
import sys

PARTY, OUT = 'src/data/trainers_tourmaline.party', 'include/constants/opponents_tourmaline.h'
START, MAX = 1000, 4000

text = re.sub(r'/\*.*?\*/', '', open(PARTY, encoding='utf-8').read(), flags=re.S)
names = list(dict.fromkeys(re.findall(r'(?m)^=== (\w+) ===', text)))
fixed = set(re.findall(r'#define (TRAINER_\w+)', open('include/constants/opponents.h', encoding='utf-8').read()))
try:
    old = open(OUT, encoding='utf-8').read()
except FileNotFoundError:
    old = ''
ids = {n: int(i) for n, i in re.findall(r'#define (TRAINER_\w+) +(\d+)$', old, flags=re.M)}
ids.pop('TRAINER_TOURMALINE_START', None)
ids.pop('TRAINER_TOURMALINE_MAX', None)
for n in names:
    if not re.fullmatch(r'TRAINER_[A-Z0-9_]+', n):
        sys.exit('%s: a name must be TRAINER_ and then only A-Z, 0-9 and _: %s' % (PARTY, n))
    if n not in fixed and n not in ids:
        ids[n] = max(ids.values(), default=START - 1) + 1
if len(ids) > MAX:
    sys.exit('%s: more than %d trainers' % (PARTY, MAX))
new = """#ifndef GUARD_CONSTANTS_OPPONENTS_TOURMALINE_H
#define GUARD_CONSTANTS_OPPONENTS_TOURMALINE_H

// Written by dev_scripts/tourmaline/trainer_ids.py: the numbers of the trainers in src/data/trainers_tourmaline.party.
// Never change or reuse a number, the save file remembers defeated trainers by it. Do commit this file.

#define TRAINER_TOURMALINE_START                1000
#define TRAINER_TOURMALINE_MAX                  4000

""" + ''.join('#define %-39s %d\n' % x for x in sorted(ids.items(), key=lambda x: x[1])) + """
#define TRAINERS_COUNT_TOURMALINE               (TRAINER_TOURMALINE_START + %d)

#endif // GUARD_CONSTANTS_OPPONENTS_TOURMALINE_H
""" % (max(ids.values(), default=START - 1) + 1 - START)
if new != old:
    open(OUT, 'w', encoding='utf-8').write(new)
