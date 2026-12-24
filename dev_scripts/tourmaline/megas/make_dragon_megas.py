#!/usr/bin/env python3
"""Tourmaline: Mega Haxorus, Dragapult, Hydreigon and Kingdra.

The body of the base form gets new colours; wings, blades, armour, fins and flames are drawn
with the shape renderer of ../eternia_mons/pix.py, behind and in front of the body.
Run from the repository root. --sheet FILE writes a preview only.
"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'eternia_mons'))
import pix
from pix import *
from PIL import Image

P = 'graphics/pokemon/'


def read_pal(p):
    v = open(p).read().split()
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(16)]


def write_pal(p, pal):
    with open(p, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in pal))


# ---------------------------------------------------------------- Haxorus: Dragon/Steel
def hax_behind(f):
    d = 3 * f
    return [F(34, 22 + d, 14, 24, 8, 'blade', bend=.18), F(38, 24 + d, 36, 25, 8, 'blade', bend=.14), F(41, 27 + d, 60, 20, 7, 'blade', bend=.1),
            B([(51 - f * 1.5, 14 - f), (55 - f * 1.5, 4), (62, 1), (60, 8), (63, 16), (60, 24), (57, 17)], 'blade'),
            F(31, 21 + d, -4, 20, 7, 'steel')]


def hax_front(f):
    d = 9 * f
    h = -2 * f
    o = [G([(9 + h, 16 + d), (10 + h, 10 + d), (13 + h, 1 + d), (17 + h, 10 + d), (17 + h, 14 + d), (13 + h, 12 + d)], 'steel'),
         F(13 + h, 12 + d, 0, 6, 3, 'gold')]
    s = 2 * f
    o += [B([(29, 20 + s), (34, 15 + s), (42, 18 + s), (45, 25 + s), (40, 30 + s), (32, 28 + s)], 'steel'),
          F(35, 19 + s, 8, 9, 6, 'gold'), F(41, 21 + s, 48, 9, 5, 'gold'),
          G([(16, 31 + s), (9, 40 + s), (6, 48 + s), (13, 43 + s), (22, 32 + s)], 'blade'),
          B([(26, 37), (32, 36), (36, 41), (34, 46), (28, 45), (24, 41)], 'steel'), F(30, 40, -38, 10, 5, 'gold'),
          G([(33, 27 + s), (37, 31 + s), (33, 36 + s), (30, 31 + s)], 'gold')]
    return o


def hax_bback(f):
    return [F(18, 44, -14, 42, 12, 'blade', bend=.1), F(29, 38, -6, 38, 12, 'blade', bend=.08), F(9, 54, -20, 34, 11, 'blade', bend=.08),
            F(38, 24, -6, 22, 7, 'steel')]


def hax_bfront(f):
    return [F(12, 53, 24, 9, 5, 'gold'), F(23, 45, 26, 9, 5, 'gold'), F(34, 38, 24, 9, 5, 'gold'),
            G([(43, 24), (45, 10), (48, 3), (51, 13), (50, 25), (47, 22)], 'steel'), F(47, 23, 0, 9, 4, 'gold')]


# ---------------------------------------------------------------- Dragapult: Dragon/Ghost, a stealth bomber
def flame(x, y, a, l, w, bend=0.0):
    return [F(x, y, a, l, w, 'ghost', bend=bend), F(x, y, a, l * .6, w * .5, 'white', bend=bend, flat=14, sep=False)]


def drap_behind(f):
    o = [G([(44, 20), (63.5, 17), (60, 24), (63.5, 29), (59, 33), (62, 41), (53, 40), (45, 34)], 'night'),
         G([(46, 24), (61, 19), (58, 24.4), (60.6, 29), (56, 32), (58, 38), (50, 36)], 'pink', depth=.5),
         G([(35, 23), (14, 23.6), (18, 28), (11, 32), (18, 35), (15, 42), (25, 42), (35, 36)], 'night'),
         G([(33, 25), (18, 25), (21, 28.4), (15, 32), (21.4, 34), (19.6, 39.4), (26, 39), (33, 33)], 'pink', depth=.5)]
    o += flame(51, 48, 118, 13, 7, -.2) + flame(45, 54, 132, 12, 7, -.2)
    return o


def drap_front(f):
    o = flame(4, 27, -10, 14, 6, .25) + flame(9, 28, 18, 13, 6, .2) + flame(6, 31, -58, 8, 5, .2)
    o += [G([(22, 9), (25, 2), (29, -1), (30, 8)], 'night'), G([(24, 9), (26.6, 4), (28, 2.4), (28.6, 8.4)], 'pink', depth=.5)]
    o += [F(20, 57, 200, 7, 5, 'ghost'), F(29, 58, 180, 6, 5, 'ghost')]
    return o


def drap_bback(f):
    return [G([(30, 28), (12, 36), (1, 48), (12, 47), (10, 57), (20, 53), (26, 59), (34, 44)], 'night'),
            G([(28, 33), (14, 39), (7, 45), (15, 44.6), (14, 52), (21, 49), (26, 53), (30, 42)], 'pink', depth=.5),
            G([(38, 40), (53, 44), (63, 42), (58, 49), (63, 56), (52, 54), (47, 60), (38, 54)], 'night'),
            G([(40, 43), (52, 46.4), (58, 45.4), (55, 49), (58, 53), (51, 51.4), (47, 55), (40, 51)], 'pink', depth=.5)]


def drap_bfront(f):
    return flame(17, 58, -30, 12, 7, .2) + flame(24, 60, -8, 13, 7, .1) + flame(31, 60, 14, 11, 6, .1)


# ---------------------------------------------------------------- Hydreigon: Dark/Dragon
def hyd_behind(f):
    d = 3 * f
    return [G([(34, 20), (42, 3 + d), (60, 0 + d), (58, 7 + d), (63.5, 13 + d), (57, 17 + d), (63.5, 25 + d), (56, 28 + d), (60, 37 + d), (46, 34)], 'fire', depth=.7),
            G([(28, 20), (24, 4 + d * .5), (10, 0 + d * .5), (3, 4 + d), (7, 9 + d), (0.5, 15 + d), (3, 24), (22, 28)], 'fire', depth=.7),
            F(47, 34, 118, 17, 7, 'night', bend=-.1), F(46, 38, 140, 14, 6, 'night', bend=-.1),
            F(20, 38, 226, 17, 7, 'night', bend=.12), F(24, 40, 208, 16, 6, 'night', bend=.12)]


def hyd_front(f):
    d = 2 * f
    o = [E(28.6, 28 + f, 4.4, 4.6, 'fire'), E(28.4, 27.6 + f, 2, 2.2, 'hot', flat=15, sep=False)]
    o += [F(13, 19 + d, -8, 8, 3, 'hot'), F(17, 19 + d, 14, 7, 3, 'hot'), F(9, 20 + d, -36, 7, 3, 'hot')]
    o += [F(23, 22 + d, 60, 7, 5, 'bone'), F(35, 25 + f, 14, 8, 4, 'bone'), F(6, 33 - f, -20, 6, 3, 'hot')]
    o += [G([(35, 58), (31, 60), (26, 57), (29, 63.5), (37, 63.5), (41, 61)], 'fire')]
    return o


def hyd_bback(f):
    return [G([(24, 34), (24, 20), (30, 8), (37, 4), (40, 8), (52, 1), (51, 12), (64, 17), (56, 28), (63.5, 40), (54, 48), (40, 46)], 'fire', depth=.7),
            G([(4, 30), (2, 20), (7, 14), (18, 9), (20, 22), (14, 32)], 'fire', depth=.7)]


def hyd_bfront(f):
    return [F(27, 40, -14, 14, 4.4, 'bone', peak=.25), F(37, 40, 10, 14, 4.4, 'bone', peak=.25), F(18, 43, -24, 13, 4.4, 'bone', peak=.25),
            E(32, 41, 3.4, 3, 'fire'), E(32, 41, 1.6, 1.4, 'hot', flat=15, sep=False)]


# ---------------------------------------------------------------- Kingdra: Water/Dragon, a leafy sea dragon king
def frond(x, y, a, l, w, b=0.0):
    return [F(x, y, a, l, w, 'fin', bend=b), T([(x, y, .7), (x + math.sin(math.radians(a)) * l * .7, y - math.cos(math.radians(a)) * l * .7, .5)], 'gold', flat=14, sep=False)]


def king_behind(f):
    b = -4 * f
    o = []
    for a, l, w in ((22, 29, 9), (48, 29, 10), (74, 26, 10), (100, 23, 9)):
        o += frond(38 + b, 33, a - 3 * f, l, w, .1)
    for a, l, w in ((-62, 22, 8), (-88, 24, 9), (-114, 23, 9), (-140, 18, 8)):
        o += frond(27 + b, 39, a + 4 * f, l, w, -.1)
    o += frond(42, 60, 250, 17, 8, .1) + frond(47, 60, 112, 15, 8, -.1)
    return o


def king_front(f):
    h = -7 * f
    b = -5 * f
    o = [F(22 + h, 10, -20, 11, 4.4, 'gold'), F(26 + h, 9, 2, 12, 4.8, 'gold'), F(31 + h, 11, 30, 12, 4.4, 'gold')]
    o += [B([(18 + h, 12), (26 + h, 7.6), (34 + h, 12), (33 + h, 14), (26 + h, 10.8), (19 + h, 14.6)], 'gold'), E(25.6 + h, 9.6, 2, 2, 'gem', flat=8)]
    o += [B([(25 + b, 30), (31 + b, 27.6), (36 + b, 30), (36 + b, 33), (30 + b, 31.4), (25 + b, 33.4)], 'gold'), E(30 + b, 31.4, 2.4, 2.4, 'gem')]
    return o


def king_bback(f):
    o = []
    for a, l, w in ((-30, 34, 10), (-54, 32, 10), (-78, 28, 10)):
        o += frond(27, 50, a, l, w, .08)
    for a, l, w in ((62, 27, 10), (88, 25, 9), (36, 22, 8)):
        o += frond(38, 52, a, l, w, -.08)
    return o


def king_bfront(f):
    return [F(34, 18, -24, 14, 5, 'gold'), F(41, 17, 0, 15, 5.4, 'gold'), F(47, 21, 24, 13, 5, 'gold'),
            B([(31, 20), (40, 15.6), (50, 22), (49, 25), (40, 19.4), (32, 23)], 'gold'), E(41, 18.6, 2, 2, 'gem', flat=8),
            B([(28, 46), (34, 44), (41, 47), (41, 50.6), (34, 48), (28, 50)], 'gold')]


MEGAS = {
    'haxorus': dict(front='anim_front', line=2, behind=hax_behind, over=hax_front, bbehind=hax_bback, bover=hax_bfront,
        mats={'steel': [6, 10, 9, 7], 'blade': [1, 3, 5, 13], 'gold': [14, 15, 13]},
        pal={6: (44, 52, 76), 10: (92, 106, 136), 9: (152, 168, 194), 7: (222, 232, 244), 11: (40, 44, 20), 4: (74, 80, 28), 8: (116, 124, 40),
             1: (92, 12, 12), 3: (196, 32, 20), 5: (248, 104, 36), 13: (255, 220, 112), 14: (136, 84, 20), 15: (224, 160, 40)},
        spal={6: (32, 30, 44), 10: (64, 62, 84), 9: (104, 104, 132), 7: (176, 180, 208), 11: (72, 44, 12), 4: (120, 80, 20), 8: (176, 128, 40),
              1: (16, 56, 96), 3: (24, 128, 192), 5: (80, 208, 240), 13: (216, 255, 255), 14: (112, 116, 132), 15: (208, 212, 224)}),
    'dragapult': dict(front='front', line=3, behind=drap_behind, over=drap_front, bbehind=drap_bback, bover=drap_bfront,
        mats={'night': [3, 1, 2, 4], 'pink': [6, 6, 9, 5], 'ghost': [8, 7, 12, 14], 'white': [14]},
        pal={1: (30, 22, 50), 2: (58, 42, 96), 4: (98, 76, 152), 5: (255, 84, 188), 6: (168, 24, 120), 9: (224, 48, 152),
             15: (52, 44, 116), 8: (64, 60, 156), 7: (92, 100, 208), 12: (140, 172, 248), 14: (220, 244, 255), 11: (150, 128, 160), 13: (212, 196, 220)},
        spal={1: (40, 20, 24), 2: (92, 36, 44), 4: (148, 64, 64), 5: (255, 208, 72), 6: (184, 104, 16), 9: (232, 156, 32),
              15: (24, 80, 72), 8: (24, 116, 100), 7: (56, 172, 140), 12: (128, 228, 176), 14: (232, 255, 224), 11: (160, 144, 116), 13: (224, 212, 184)}),
    'hydreigon': dict(front='anim_front', line=3, behind=hyd_behind, over=hyd_front, bbehind=hyd_bback, bover=hyd_bfront,
        mats={'night': [3, 1, 2, 4], 'fire': [7, 5, 6, 14], 'hot': [5, 6, 14], 'bone': [2, 13, 13]},
        pal={8: (26, 18, 60), 10: (62, 46, 124), 9: (108, 86, 188), 7: (112, 12, 44), 5: (190, 24, 60), 6: (248, 84, 68), 14: (255, 188, 88), 15: (255, 248, 200),
             1: (30, 22, 36), 2: (50, 38, 58), 4: (78, 64, 88), 11: (72, 20, 56), 12: (176, 72, 104)},
        spal={8: (16, 56, 36), 10: (36, 108, 60), 9: (88, 168, 84), 7: (56, 20, 104), 5: (120, 44, 184), 6: (196, 104, 248), 14: (248, 176, 255), 15: (255, 240, 255),
              1: (30, 28, 28), 2: (52, 50, 48), 4: (86, 84, 78), 11: (40, 32, 72), 12: (136, 96, 176)}),
    'kingdra': dict(front='anim_front', line=2, behind=king_behind, over=king_front, bbehind=king_bback, bover=king_bfront,
        mats={'fin': [4, 9, 10, 6], 'gold': [13, 14, 15], 'gem': [8, 8, 7]},
        pal={4: (22, 34, 92), 1: (34, 68, 164), 5: (52, 112, 208), 3: (112, 184, 244), 6: (196, 248, 240), 9: (24, 124, 132), 10: (72, 200, 184),
             8: (232, 40, 88), 13: (124, 72, 28), 14: (232, 168, 44), 15: (255, 236, 144)},
        spal={4: (64, 28, 96), 1: (112, 48, 156), 5: (156, 80, 200), 3: (212, 152, 240), 6: (255, 232, 180), 9: (176, 72, 56), 10: (240, 144, 88),
              8: (40, 200, 224), 13: (84, 88, 108), 14: (176, 184, 204), 15: (244, 248, 255)}),
}


def compose(base, behind, over, mats, line):
    pix.OUTLINE = line
    a = render(behind, mats)
    b = render(over, mats)
    px = base.load()
    return [[b[y][x] or px[x, y] or a[y][x] for x in range(64)] for y in range(64)]


def build(m):
    c = MEGAS[m]
    fr, bk = Image.open(P + m + '/' + c['front'] + '.png'), Image.open(P + m + '/back.png')
    pn, ps = read_pal(P + m + '/normal.pal'), read_pal(P + m + '/shiny.pal')
    for i, v in c['pal'].items():
        pn[i] = v
    for i, v in c['spal'].items():
        ps[i] = v
    frames = []
    for k in range(2):
        cell = fr.crop((0, 64 * min(k, fr.height // 64 - 1), 64, 64 * min(k, fr.height // 64 - 1) + 64))
        frames.append(compose(cell, c['behind'](k), c['over'](k), c['mats'], c['line']))
        if fr.height == 64:
            break
    # the back sprites end above row 64 (backPicYOffset): nothing may hang below the body
    bb = bk.getbbox() if bk.mode != 'P' else bk.point(lambda v: 255 if v else 0).convert('L').getbbox()
    back = compose(bk, c['bbehind'](0), c['bover'](0), c['mats'], c['line'])
    for y in range(bb[3], 64):
        back[y] = [0] * 64
    return frames, back, pn, ps


ICONS = [read_pal('graphics/pokemon/icon_palettes/pal%d.pal' % i) for i in range(6)] if os.path.exists('graphics/pokemon/icon_palettes/pal0.pal') else None


def icon(m, frames, pn):
    """32x32, two frames: the new front sprite at half size, in the best shared icon palette."""
    g = frames[0]
    x0, y0, x1, y1 = bbox(g)
    s = max(x1 - x0 + 1, y1 - y0 + 1) / 30.0
    small = blank(32, 32)
    ox, oy = (32 - (x1 - x0 + 1) / s) / 2, 31 - (y1 - y0 + 1) / s
    for y in range(32):
        for x in range(32):
            cnt, tot = {}, 0
            for j in range(4):
                for i in range(4):
                    sx, sy = int(x0 + (x + (i + .5) / 4 - ox) * s), int(y0 + (y + (j + .5) / 4 - oy) * s)
                    if x0 <= sx <= x1 and y0 <= sy <= y1 and g[sy][sx]:
                        v = g[sy][sx]
                        cnt[v] = cnt.get(v, 0) + (0.6 if sum(pn[v]) < 120 else 1)
                        tot += 1
            if tot >= 7:
                small[y][x] = max(cnt, key=cnt.get)
    ol = [r[:] for r in small]
    for y in range(32):
        for x in range(32):
            if small[y][x] and any(not (0 <= x + a < 32 and 0 <= y + b < 32) or not small[y + b][x + a] for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                ol[y][x] = MEGAS[m]['line']
    def d(a, b):
        return 3 * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2 + 2 * (a[2] - b[2]) ** 2
    used = [v for r in ol for v in r if v]
    best = min(range(6), key=lambda i: sum(min(d(pn[v], c) for c in ICONS[i][1:]) for v in used))
    mp = {v: min(range(1, 16), key=lambda k: d(pn[v], ICONS[best][k])) for v in set(used)}
    mp[0] = 0
    out = [[mp[v] for v in r] for r in ol]
    return out + [[0] * 32] + out[:-1], best


def show(g, pal, z=5):
    im = Image.new('RGB', (len(g[0]), len(g)), (200, 220, 200))
    for y, r in enumerate(g):
        for x, v in enumerate(r):
            if v:
                im.putpixel((x, y), pal[v])
    return im.resize((im.width * z, im.height * z), 0)


def main():
    sheet = sys.argv[sys.argv.index('--sheet') + 1] if '--sheet' in sys.argv else None
    rows = []
    for m in MEGAS:
        fr, bk, pn, ps = build(m)
        ic, ip = icon(m, fr, pn)
        print(m, 'icon palette', ip)
        if sheet:
            rows.append([show(fr[0], pn), show(fr[-1], pn), show(fr[0], ps), show(bk, pn), show(ic, ICONS[ip])])
            continue
        N = P + m + '/mega/'
        os.makedirs(N, exist_ok=True)
        to_image([r for f in fr for r in f], pn).save(N + MEGAS[m]['front'] + '.png', transparency=0)
        to_image(bk, pn).save(N + 'back.png', transparency=0)
        to_image(ic, ICONS[ip]).save(N + 'icon.png', transparency=0)
        write_pal(N + 'normal.pal', pn)
        write_pal(N + 'shiny.pal', ps)
    if sheet:
        im = Image.new('RGB', (4 * 324 + 164, len(rows) * 324), (120, 120, 120))
        for j, r in enumerate(rows):
            for i, c in enumerate(r):
                im.paste(c, (i * 324, j * 324))
        im.save(sheet)


if __name__ == '__main__':
    main()
