#!/usr/bin/env python3
"""Tourmaline: icons of the Infinite Candy, the Infinite Repel and the PokeVial.
From the repository root:  python3 dev_scripts/tourmaline/make_infinite_items.py"""
from PIL import Image
D = 'graphics/items/'
BG = (152, 208, 160)
INF = ['..KKK.KKK..', '.KYYYKYYYK.', 'KYKKYYYKKYK', 'KYKKYYYKKYK', '.KYYYKYYYK.', '..KKK.KKK..']


def save(px, pal, name):
    pal = pal + [(0, 0, 0)] * (16 - len(pal))
    im = Image.new('P', (24, 24)); im.putdata([c for r in px for c in r]); im.putpalette([v for c in pal for v in c])
    im.save(D + 'icons/%s.png' % name, bits=4)
    open(D + 'icon_palettes/%s.pal' % name, 'w', newline='\r\n').write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in pal))


def sign(px, x, y, k, g):
    for j, r in enumerate(INF):
        for i, ch in enumerate(r):
            if ch != '.':
                px[y + j][x + i] = k if ch == 'K' else g


def recolor(src, dst, hue):
    im = Image.open(D + 'icons/%s.png' % src)
    v = open(D + 'icon_palettes/%s.pal' % src).read().split()[3:]
    old = [tuple(int(x) for x in v[i * 3:i * 3 + 3]) for i in range(16)]
    data = list(im.getdata()); w, h = im.size
    used = sorted(set(data) - {0})
    pal, m = [BG], {0: 0}
    for c in used:
        r, g, b = old[c]
        lum = (r * 3 + g * 5 + b * 2) / 2550
        sat = max(old[c]) - min(old[c])
        if sat > 50 and lum > .12:
            t = tuple(min(255, int(q * lum * 1.25 + (255 * max(0, lum - .65)))) for q in hue)
        else:
            t = old[c]
        m[c] = len(pal); pal.append(t)
    assert len(pal) <= 14, len(pal)
    k, g = len(pal), len(pal) + 1
    pal += [(56, 32, 16), (255, 216, 72)]
    px = [[m[data[y * w + x]] for x in range(w)] for y in range(h)]
    sign(px, 12, 17, k, g)
    save(px, pal, dst)


VIAL = [
 '........................',
 '........KKKKKKK.........',
 '.......KRRRRRrrK........',
 '.......KRWRRRrrK........',
 '.......KKKKwKKKK........',
 '.......KwwKKKwgK........',
 '........KKKKKKK.........',
 '.........KcCcK..........',
 '.........KCcbK..........',
 '........KKCcbKK.........',
 '.......KCCcccbbK........',
 '......KCWCccccbbK.......',
 '.....KCWCcccccccbK......',
 '.....KCCPPPPPPPPbK......',
 '....KCWPPLPPPPPPpbK.....',
 '....KCPPLPPWWPPPppK.....',
 '....KCPPPPPWWPPPppK.....',
 '....KCPPPWWWWWWPppK.....',
 '....KCPPPWWWWWWPppK.....',
 '.....KPPPPPWWPPppK......',
 '.....KpPPPPWWPpppK......',
 '......KppPPPPpppK.......',
 '.......KKppppppK........',
 '.........KKKKKK.........']
VP = {'.': 0, 'K': 1, 'R': 2, 'r': 3, 'W': 4, 'w': 5, 'g': 6, 'C': 7, 'c': 8, 'b': 9, 'P': 10, 'p': 11, 'L': 12}
if __name__ == '__main__':
    recolor('rare_candy', 'infinite_candy', (255, 150, 220))
    recolor('repel', 'infinite_repel', (170, 130, 255))
    px = [[VP[c] for c in r.ljust(24, '.')] for r in VIAL]
    sign(px, 12, 17, 1, 13)
    save(px, [BG, (40, 32, 56), (232, 64, 64), (160, 32, 48), (255, 255, 255), (232, 232, 240), (168, 168, 184), (216, 240, 248), (160, 208, 232), (104, 152, 192), (248, 96, 152), (192, 48, 112), (255, 176, 208), (255, 216, 72)], 'poke_vial')
