#!/usr/bin/env python3
"""Prints the parties of the rivals from the log of autopilot.sh 28: teams.py LOG [part of a trainer name]"""
import re, sys


def names(path, prefix):
    out = {}
    for line in open(path):
        m = re.match(r'\s*(?:#define\s+)?%s(\w+)\s*=?\s*(\d+)\b' % prefix, line)
        if m:
            out.setdefault(int(m.group(2)), m.group(1))
    return out


SPECIES = names('include/constants/species.h', 'SPECIES_')
MOVES = names('include/constants/moves.h', 'MOVE_')
TRAINERS = names('include/constants/opponents.h', 'TRAINER_')
TRAINERS.update(names('include/constants/opponents_tourmaline.h', 'TRAINER_'))
rows = {}
for line in open(sys.argv[1], errors='ignore'):
    if 'AP team' in line:
        v = [int(x, 16) for x in line.split('AP team')[1].split()]
        rows.setdefault(tuple(v[:3]), []).append('%s%s L%d (%s)' % (SPECIES.get(v[4], v[4]), '' if v[10] else ' WRONG NAME', v[5], ', '.join(MOVES.get(m, str(m)) for m in v[6:10] if m)))
for (diff, starter, trainer), mons in sorted(rows.items()):
    name = TRAINERS.get(trainer, str(trainer))
    if len(sys.argv) < 3 or sys.argv[2] in name:
        print(['EASY', 'NORMAL', 'HARD', 'EXTREME'][diff], ['GRASS', 'FIRE', 'WATER'][starter], name, ' / '.join(mons))
