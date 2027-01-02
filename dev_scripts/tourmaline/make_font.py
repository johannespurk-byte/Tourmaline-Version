#!/usr/bin/env python3
"""Tourmaline: draws the letters of all Latin fonts anew: round, half-bold shapes that can be told apart.
   Every letter keeps the width of its cell, so all texts still fit into their windows. Run from the root of the repository.

   A letter is given by its rows, / ends a row and *n repeats one. Capitals have nine rows, small letters six (and what hangs below),
   letters that go up (b d f h k l t) nine; the lower fonts leave out repeated rows."""
import re
import sys

from PIL import Image

PATH = 'graphics/fonts/latin_%s.png'
#         width of the ink, rows of capitals, rows of small letters, base line (row after the last)
FONTS = dict(normal=(5, 9, 6, 12), short=(5, 8, 5, 11), small=(4, 7, 5, 11), narrow=(4, 9, 6, 12), small_narrow=(4, 7, 5, 11), short_narrow=(4, 8, 5, 11),
             narrower=(3, 9, 6, 12), small_narrower=(3, 7, 5, 11), short_narrower=(3, 8, 5, 11))

CAPS5 = {
    'A': '.###./##..#*3/#####/##..#*4', 'B': '####./##..#*3/####./##..#*3/####.', 'C': '.###./##..#/##...*5/##..#/.###.', 'D': '####./##..#*7/####.',
    'E': '#####/##...*3/####./##...*3/#####', 'F': '#####/##...*3/####./##...*4', 'G': '.###./##..#/##...*2/##.##/##..#*3/.####', 'H': '##..#*4/#####/##..#*4',
    'I': '####/.##.*7/####', 'J': '...##*6/#..##*2/.###.', 'K': '##..#*2/##.#./###../##.../###../##.#./##..#*2', 'L': '##...*8/#####',
    'M': '##...##/###.###/#######*2/##.#.##*2/##...##*3', 'N': '##..#*2/###.#*2/##.##*2/##..#*3', 'O': '.###./##..#*7/.###.', 'P': '####./##..#*3/####./##...*4',
    'Q': '.###./##..#*5/##.##/##.#./.##.#', 'R': '####./##..#*3/####./##.#./##.#./##..#*2', 'S': '.####/##...*3/.###./...##*3/####.', 'T': '#####/.##..*8',
    'U': '##..#*8/.###.', 'V': '##.##*6/.###.*2/..#..', 'W': '##...##*3/##.#.##*3/#######/###.###/##...##', 'X': '##.##*3/.###.*3/##.##*3',
    'Y': '##.##*3/.###.*2/..#..*4', 'Z': '#####/...##*2/..##./..#../.##../##...*2/#####',
    '0': '.###./##..#*7/.###.', '1': '..##./.###./..##.*6/.####', '2': '.###./##..#/...##*2/..##./.##../##...*2/#####', '3': '####./...##*3/.###./...##*3/####.',
    '4': '...##/..###/.#.##*2/#..##*2/#####/...##*2', '5': '#####/##...*2/####./...##*4/####.', '6': '.###./##...*3/####./##..#*3/.###.',
    '7': '#####/...##*2/..##.*2/..##./.##..*3', '8': '.###./##..#*3/.###./##..#*3/.###.', '9': '.###./#..##*3/.####/...##*3/.###.',
    'ß': '.###./##..#*2/##.#./##.#./##..#*3/##.#.', '?': '.###./#..##/...##*2/..##./..##./...../..##.*2', '!': '##*6/../##*2',
}
LOW5 = {  # rows from the top of the small letters; '^' starts nine rows from the base line
    'a': '.###./...##/.####/#..##*2/.####', 'b': '^##...*3/####./##..#*4/####.', 'c': '.####/##...*4/.####', 'd': '^...##*3/.####/#..##*4/.####',
    'e': '.###./##..#/#####/##...*2/.####', 'f': '^..###/.##../.##../#####/.##..*5', 'g': '.####/#..##*4/.####/...##/####.', 'h': '^##...*3/####./##..#*5',
    'i': '^##*2/../##*6', 'j': '^..##*2/..../..##*6/..##/###.', 'k': '^##...*3/##..#/##.#./###../##.#./##..#*2', 'l': '^##.*8/.##',
    'm': '######./##.#.##*5', 'n': '####./##..#*5', 'o': '.###./##..#*4/.###.', 'p': '####./##..#*4/####./##...*2', 'q': '.####/#..##*4/.####/...##*2',
    'r': '##.#/###./##..*4', 's': '.####/##.../.###./...##*2/####.', 't': '^...../.##../.##../#####/.##..*4/..###', 'u': '##..#*5/.####',
    'v': '##.##*3/.###.*2/..#..', 'w': '##.#.##*4/#######/.##.##.', 'x': '##.##*2/.###.*2/##.##*2', 'y': '##..#*4/.####/...##/####.', 'z': '#####/...##/..##./.##../##.../#####',
}
CAPS4 = {
    'A': '.##./#..#*3/####/#..#*4', 'B': '###./#..#*3/###./#..#*3/###.', 'C': '.###/#...*7/.###', 'D': '###./#..#*7/###.', 'E': '####/#...*3/###./#...*3/####',
    'F': '####/#...*3/###./#...*4', 'G': '.###/#...*3/#.##/#..#*3/.###', 'H': '#..#*4/####/#..#*4', 'I': '###/.#.*7/###', 'J': '...#*6/#..#*2/.##.',
    'K': '#..#*2/#.#./#.#./##../#.#./#.#./#..#*2', 'L': '#...*8/####', 'M': '#...#/##.##*2/#.#.#*2/#...#*4', 'N': '#..#*2/##.#*2/#.##*2/#..#*3', 'O': '.##./#..#*7/.##.',
    'P': '###./#..#*3/###./#...*4', 'Q': '.##./#..#*6/#.##/.###', 'R': '###./#..#*3/###./#.#./#.#./#..#*2', 'S': '.###/#...*3/.##./...#*3/###.', 'T': '###/.#.*8',
    'U': '#..#*8/.##.', 'V': '#..#*6/#.#./#.#./.#..', 'W': '#...#*4/#.#.#*2/#####/##.##/#...#', 'X': '#..#*3/.##.*3/#..#*3', 'Y': '#.#*4/.#.*5', 'Z': '####/...#*2/..#.*2/.#..*2/#.../####',
    '0': '.##./#..#*7/.##.', '1': '.#./##./.#.*6/###', '2': '.##./#..#/...#*2/..#./.#../#...*2/####', '3': '###./...#*3/.##./...#*3/###.',
    '4': '..#./.##.*2/#.#.*3/####/..#.*2', '5': '####/#...*2/###./...#*4/###.', '6': '.##./#...*3/###./#..#*3/.##.', '7': '####/...#*2/..#.*3/.#..*3',
    '8': '.##./#..#*3/.##./#..#*3/.##.', '9': '.##./#..#*3/.###/...#*3/.##.', 'ß': '.##./#..#*2/#.#./#.#./#..#*3/#.#.', '?': '.##./#..#/...#*2/..#./.#../..../.#..*2', '!': '.#*6/../.#*2',
}
LOW4 = {
    'a': '.##./...#/.###/#..#*2/.###', 'b': '^#...*3/###./#..#*4/###.', 'c': '.###/#...*4/.###', 'd': '^...#*3/.###/#..#*4/.###', 'e': '.##./#..#/####/#...*2/.###',
    'f': '^.##/#../#../###/#..*5', 'g': '.###/#..#*4/.###/...#/###.', 'h': '^#...*3/###./#..#*5', 'i': '^.#*2/../.#*6', 'j': '^..#*2/.../..#*6/..#/##.',
    'k': '^#...*3/#..#/#.#./##../#.#./#..#*2', 'l': '^.#.*8/..#', 'm': '##.#./#.#.#*5', 'n': '###./#..#*5', 'o': '.##./#..#*4/.##.', 'p': '###./#..#*4/###./#...*2',
    'q': '.###/#..#*4/.###/...#*2', 'r': '#.##/##../#...*4', 's': '.###/#.../.##./...#*2/###.', 't': '^.../.#./.#./###/.#.*4/..#', 'u': '#..#*5/.###', 'v': '#..#*4/#.#./.#..',
    'w': '#...#*2/#.#.#*3/.#.#.', 'x': '#..#/#..#/.##.*2/#..#/#..#', 'y': '#..#*4/.###/...#/###.', 'z': '####/...#/..#./.#../#.../####',
}


# the letters of the font short that have a narrower cell
SHORT = {
    'f': '^.###/.##./.##./####/.##.*5', 'k': '^##..*3/##.#*2/###.*2/##.#*2', 'n': '###./##.#*5', 's': '.###/##../.##./..##*2/###.', 't': '^..../.##./.##./####/.##.*4/..##',
    'l': '^.##.*8/..##', 'j': '^...##*2/...../...##*6/...##/.###.', '!': '.##*6/.../.##*2',
}
# letters that get wider cells: {font: {letter: width}}
WIDER = {f: dict.fromkeys('mwMW', 8 if v[0] == 5 else 6) for f, v in FONTS.items()}


def rows(s):
    out = []
    for part in s.split('/'):
        m = re.match(r'(.*?)(?:\*(\d))?$', part)
        out += [m.group(1)] * int(m.group(2) or 1)
    return out


def shrink(r, n, keep=0):
    """leave out repeated rows (from the longest run) until n are left"""
    r = list(r)
    while len(r) > n:
        runs, i = [], 0
        while i < len(r):
            j = i
            while j < len(r) and r[j] == r[i]:
                j += 1
            runs.append((j - i, i)); i = j
        k, i = max(runs, key=lambda t: (t[0], t[1]))
        del r[i]
    return r


def shapes(font):
    """letter -> (first row in the cell, rows)"""
    ink, cap, low, base = FONTS[font]
    caps, lows = (CAPS5, LOW5) if ink == 5 else (CAPS4, LOW4)
    if font == 'short':
        caps, lows = {**caps, '!': SHORT['!']}, {**lows, **{c: s for c, s in SHORT.items() if c != '!'}}
    if ink == 3:   # the narrowest fonts: only the letters that need more room
        caps, lows = {c: CAPS4[c] for c in 'MW'}, {c: LOW4[c] for c in 'mw'}
    if low == 5 and ink != 3:   # all five rows are needed, otherwise it looks like a 7
        lows = {**lows, 'z': '#####/...##/..##./.##../#####' if ink == 5 else '####/..#./.#../#.../####'}
    out = {}
    for c, s in caps.items():
        out[c] = base - cap, shrink(rows(s), cap)
    for c, s in lows.items():
        r = rows(s.lstrip('^'))
        if s[0] == '^':
            tail, r = r[9:], r[:9]
            top, body = r[:3], r[3:]
            if cap - low < 3:
                top = top[3 - (cap - low):] if c not in 'fij' else [top[0], top[2]]
            out[c] = base - cap, top + shrink(body, low) + tail
        else:
            body, tail = (r[:6], r[6:]) if c in 'gpq' else (r[:5], r[5:]) if c == 'y' else (r, [])
            out[c] = base - low, shrink(body, low) + tail
    if font.startswith('small'):   # only one row fits below the base line
        for c in set('gpqyj') & set(out):
            y, r = out[c]
            if len(r) + y > base + 1:
                out[c] = y, r[:base - y] + [r[-1]]
    if ink == 3:
        return out
    w = ink
    dots = {5: '##.##', 4: '#..#'}[ink]
    for a, b in zip('äöü', 'aou'):
        y, r = out[b]
        out[a] = y - 2, [dots, '.' * w] + r
    for a, b in zip('ÄÖÜ', 'AOU'):
        y, r = out[b]
        out[a] = y - 2, [dots, '.' * w] + r
    acute = ['...##', '..##.'] if ink == 5 else ['..#.', '.#..']
    out['é'] = out['e'][0] - 3, acute + ['.' * w] + out['e'][1]
    out['É'] = out['E'][0] - 3, acute + ['.' * w] + out['E'][1]
    return out


def codes():
    m = {}
    for line in open('charmap.txt', encoding='utf-8'):
        r = re.match(r"'(\\?.)'\s*=\s*([0-9A-F]{2})\s*(@.*)?$", line.strip())
        if r:
            m.setdefault(r.group(1), int(r.group(2), 16))
    return m


def draw(im, font, cells):
    cc, px = codes(), im.load()
    for c, (y0, r) in shapes(font).items():
        if c not in cc:
            sys.exit('no code for ' + c)
        n = cc[c]
        X, Y, w = n % 16 * 16, n // 16 * 16, cells[n]
        ink = {(x, y0 + y) for y, row in enumerate(r) for x, v in enumerate(row) if v == '#'}
        if any(x >= w or y < 0 or y > 15 for x, y in ink):
            sys.exit('%s: %s does not fit into %d' % (font, c, w))
        for y in range(16):
            for x in range(16):
                old = px[X + x, Y + y]
                if old in (1, 2):
                    px[X + x, Y + y] = 3
        for y in range(16):   # the paper of the cell
            for x in range(w):
                px[X + x, Y + y] = 3
        for x, y in ink:
            for dx, dy in ((1, 0), (0, 1), (1, 1)):
                if (x + dx, y + dy) not in ink and x + dx < w and y + dy < 15:
                    px[X + x + dx, Y + y + dy] = 2
        for x, y in ink:
            px[X + x, Y + y] = 1


def widths(font):
    t = open('src/fonts.c', encoding='utf-8').read()
    name = 'gFont%sLatinGlyphWidths' % ''.join(p.capitalize() for p in font.split('_'))
    s = re.search(name + r'\[\]\s*=\s*\{(.*?)\};', t, re.S).group(1)
    w = [int(x) for x in re.findall(r'\d+', re.sub(r'//.*', '', s))]
    for c, n in WIDER[font].items():
        w[codes()[c]] = n
    return w


def write_widths(font):
    t = open('src/fonts.c', encoding='utf-8').read()
    name = 'gFont%sLatinGlyphWidths' % ''.join(p.capitalize() for p in font.split('_'))
    m = re.search(name + r'\[\]\s*=\s*\{(.*?)\};', t, re.S)
    n, new = iter(widths(font)), m.group(1)
    new = re.sub(r'\d+', lambda k: k.group(0) if int(k.group(0)) == (v := next(n)) else str(v), new)
    open('src/fonts.c', 'w', encoding='utf-8').write(t[:m.start(1)] + new + t[m.end(1):])


def make(font):
    im = Image.open(PATH % font)
    draw(im, font, widths(font))
    return im


if __name__ == '__main__':
    for font in FONTS:
        trns = Image.open(PATH % font).info.get('transparency')
        im = make(font)
        write_widths(font)
        im.save(PATH % font, **({'transparency': trns} if trns is not None else {}))
