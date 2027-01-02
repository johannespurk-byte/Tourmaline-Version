"""Tourmaline: plays the animation of every move and lists those that never end or leave sprites behind.

    python3 dev_scripts/tourmaline/anims.py [double] [turn2] [first last]

Needs the ROM of scenario 19 in ~/tvap (monkey.sh 19 0 builds it). After a hang the run goes on
with the next move."""
import concurrent.futures as cf
import os
import re
import struct
import subprocess
import sys

AP = os.path.expanduser('~/tvap')
rom = bytearray(open(AP + '/pokeemerald.gba', 'rb').read())
pos = rom.index(struct.pack('<II', 0x5EED1234, 1)) + 4
flags = (1 << 31 if 'double' in sys.argv else 0) | (1 << 30 if 'turn2' in sys.argv else 0)
nums = [int(a) for a in sys.argv[1:] if a.isdigit()]
names = {}
src = subprocess.run(['cpp', '-P', '-I', 'include', 'include/constants/moves.h'], capture_output=True, text=True).stdout
n = -1
for e in src[src.index('{') + 1:src.index('}')].split(','):
    k, _, v = (x.strip() for x in e.partition('='))
    if k:
        n = (names[v] if v in names else eval(v, {}, names)) if v else n + 1
        names[k] = n
last_move = names['MOVES_COUNT_ALL'] - 1
names = {k: v for k, v in names.items() if k.startswith('MOVE_')}
label = {}
for k, v in names.items():
    label.setdefault(v, k)
first, last = nums if len(nums) == 2 else (1, last_move)
STEP = 40


def diff(a, b):
    out = []
    for i, what in enumerate(('sprites', 'matrices', 'palettes', 'tasks')):
        x, y = a >> 8 * i & 255, b >> 8 * i & 255
        if x != y:
            out.append('%s %d -> %d' % (what, x, y))
    return ', '.join(out)


def run(start):
    out, cur, end = [], start, min(start + STEP, last + 1)
    while cur < end:
        r = bytearray(rom)
        r[pos:pos + 4] = struct.pack('<I', flags | ((end - cur) << 16) | cur)
        f = '/tmp/anims_%d.gba' % start
        open(f, 'wb').write(r)
        try:
            t = subprocess.run([AP + '/tools/mgba/mgba-rom-test', '-l15', '-ClogLevel.gba.dma=16', '-Rr0', f],
                               capture_output=True, timeout=400).stdout.decode(errors='replace')
        except subprocess.TimeoutExpired:
            out.append((cur, 'TIMEOUT of the emulator, block %d-%d' % (cur, end)))
            break
        for m in re.finditer(r'AP animleak ([^\n]*)', t):
            w = [int(x, 16) for x in m[1].split()]
            out.append((w[0], 'side %d: ' % w[1] + diff(w[2], w[3])))
        for m in re.finditer(r'AP animtint ([^\n]*)', t):
            w = [int(x, 16) for x in m[1].split()]
            out.append((w[0], 'side %d: COLOUR stays on palettes %s' % (w[1], ' '.join(
                ('BG%d' % i if i < 16 else 'OBJ%d' % (i - 16)) for i in range(32) if w[2] >> i & 1))))
        m = re.search(r'AP animhang ([^\n]*)', t)
        if m:
            w = [int(x, 16) for x in m[1].split()]
            out.append((w[0], 'side %d: HANGS, %d sprites/tasks left, script %x' % (w[1], w[2], w[4])))
            cur = w[0] + 1
            continue
        for m in set(re.findall(r'AP assert ([^\n|]*)', t)):
            out.append((cur, 'assert %s, block %d-%d' % (m, cur, end)))
        if 'AP exit' not in t:
            out.append((cur, 'no result (crash?), block %d-%d: %s' % (cur, end, t[-200:])))
        elif not re.search(r'AP exit 0x0+\s', t + '\n'):
            out.append((cur, 'exit %s, block %d-%d' % (re.search(r'AP exit (\w+)', t)[1], cur, end)))
        break
    os.remove(f)
    return out


with cf.ThreadPoolExecutor(14) as ex:
    res = sorted(x for r in ex.map(run, range(first, last + 1, STEP)) for x in r)
for k, t in res:
    print(k, label.get(k), t)
print(len(res), 'findings, moves', first, '-', last)
