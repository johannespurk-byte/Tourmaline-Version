"""Forms of Eternia, part 1: ember roses (Budew), tourmaline golems (Rolycoly) and death's-head moths (Caterpie)."""
from pix import *
from art_eon import P, NEAR, FAR
from art_walk import C, legs, eyes

K = {'K': 1, 'W': 15, 'I': 14, 'i': 13}
MATS = {'ol': [1], 'main': [2, 3, 4, 5], 'dmain': [1, 2, 3], 'acc': [6, 7, 8], 'dacc': [6, 6, 7], 'sec': [9, 10], 'light': [11, 12], 'iris': [13, 14], 'glow': [14, 15], 'wh': [12, 15], 'dark': [1, 2]}


def eyepair(x, y, gap=9, key=K):
    """the near eye at (x, y), the far one gap pixels to the left"""
    x, y = int(round(x)), int(round(y))
    return [stamp(x, y, NEAR, key, 'eye'), stamp(x - gap, y + 1, FAR, key, 'eye')]


def mouth(x, y, c=1):
    x, y = int(round(x)), int(round(y))
    return [S({(x, y + 1): c, (x + 1, y): c, (x + 2, y + 1): c, (x + 3, y + 1): c, (x + 4, y): c})]


def lobes(x, y, r, n, w, mat, a0=0, group=None, **k):
    return [E(x + math.sin(a0 + 2 * math.pi * i / n) * r, y - math.cos(a0 + 2 * math.pi * i / n) * r, w, w, mat, group=group, **k) for i in range(n)]


def rose(x, y, r, outer='sec', inner='acc'):
    """a rose whose heart glows like a coal"""
    return lobes(x, y, r * .62, 6, r * .56, outer) + lobes(x, y, r * .3, 4, r * .42, inner, .6) + [E(x, y, r * .3, r * .28, inner, sep=False, flat=8), E(x - r * .08, y - r * .1, r * .13, r * .13, 'wh', sep=False, flat=15)]


def spark(x, y, r):
    return [G([(x, y - r), (x + r * .5, y), (x, y + r), (x - r * .5, y)], 'acc', sep=False, flat=8)]


# ------------------------------------------------------------------ ember roses
ROSE = P('1c0e14', '2c2228 4c3a3c 705850 9c8470', '9c2410 f06420 ffd45c', '74142c c83448', 'b8a49c f4eae0', '9c3408 ffa030')
ROSE_S = P('0e1420', '20283c 384860 587490 88a8bc', '1c58a8 38acf0 b4f4ff', '3c2478 7c50c4', 'a4a8bc e8f0fa', '1c60b0 60d0ff')


def leafs(x, y, angs, l, w, mat='main', tag=None):
    return [F(x, y, a, l, w, mat, tag=tag) for a in angs]


def budew(f=0):
    p = [E(26, 60.4, 4.4, 2.4, 'main'), E(38, 60.4, 4.6, 2.4, 'main')]
    p += [B([(20, 50), (24, 43), (32, 40.6), (40, 43), (44, 50), (42, 57), (36, 60.6), (28, 60.6), (22, 57)], 'main')]
    p += [T([(38, 46, .5), (40, 50, .7), (38.6, 54, .5)], 'acc', sep=False), T([(41.4, 47, .4), (42.4, 51, .5)], 'acc', sep=False)]
    h = leafs(31, 43, (-112, -80, 80, 112), 14, 6.4, 'sec')
    h += [B([(18.6, 35), (21, 28), (28, 24.6), (36, 25.4), (41.4, 30), (42, 37), (37.6, 42.6), (30, 44), (22.4, 41.4)], 'light')]
    # two closed buds, glowing at the seams
    for x, y, a, l, w in ((36, 28, 26, 23, 14), (25.6, 28, -24, 21, 12.4)):
        h += [F(x, y, a + f * 2, l, w, 'sec', peak=.42), F(x, y - .4, a + f * 2, l * .8, w * .4, 'acc', peak=.42, sep=False), F(x, y + .6, a - 26, l * .44, w * .4, 'main'), F(x, y + .6, a + 26, l * .44, w * .4, 'main')]
    h += [B([(20, 31.6), (24, 27), (31, 26), (38, 27.4), (41.6, 32), (36, 30.4), (30, 31.6), (25, 30.4)], 'main')]
    h += eyepair(29, 32, 9) + mouth(23, 39)
    return p + shift(h, 0, f)


def roselia(f=0):
    p = leafs(34, 45, (150, 172), 14, 7, 'dmain')
    p += [T([(28, 48, 2.1), (27, 55, 1.8), (26, 60, 1.8)], 'main'), T([(35, 48, 2.3), (36, 55, 2), (37, 60, 1.9)], 'main'), F(27.6, 61.6, -78, 7.4, 4, 'main'), F(38.4, 61.8, -78, 7.4, 4, 'main')]
    # arms with the roses
    p += [T([(28, 38, 1.7), (20, 41, 1.5), (13, 38 + f, 1.4)], 'main')] + leafs(14, 41 + f, (-150, 150), 8, 4.4, 'main') + rose(11.4, 36 + f, 8.4)
    p += [B([(26, 36), (32, 33.6), (37, 37), (38, 44), (35, 49), (28, 49), (25.4, 44)], 'light')]
    p += leafs(32, 43, (196, 172, 146, 222), 13, 7, 'sec') + [T([(28, 39, .4), (31, 41, .5), (35, 39.4, .4)], 'acc', sep=False, flat=7)]
    p += [T([(35.6, 38, 1.8), (43, 42, 1.6), (49, 39 - f, 1.4)], 'main')] + leafs(49, 42 - f, (-150, 150), 9, 4.6, 'main') + rose(51.4, 36 - f, 9.4, 'acc', 'acc')
    h = leafs(33, 24, (60, 92, 122), 15, 7, 'main') + leafs(29, 28, (-108, 152), 10, 5, 'main')
    h += [B([(20.6, 25), (23, 18.6), (29, 15.6), (36, 17), (39.6, 22), (39, 29), (34.4, 34), (27, 34.4), (22, 31)], 'light')]
    h += leafs(30, 20, (-62, -30, 0, 32, 58), 13.6, 6.4, 'main') + [F(26, 17, -14, 8, 3, 'acc'), F(33.6, 16.4, 18, 9, 3, 'acc'), F(29.6, 16, 2, 11, 3.4, 'acc')]
    h += eyepair(29, 23, 8) + mouth(24, 30)
    return p + shift(h, 0, f)


def roserade(f=0):
    # the cape: burnt cloth with a glowing hem
    p = [B([(32, 27), (41, 29), (49, 40), (54.6 + f, 54), (56 + f, 61), (49, 58), (44, 62), (38, 57), (32, 50)], 'acc'), B([(32, 27), (40, 29), (46.6, 40), (51.6 + f, 52), (52 + f, 57.4), (47, 54.4), (43, 58.4), (38, 54), (32, 48)], 'dmain')]
    for x, y in ((47, 46), (44, 52), (50, 54), (41, 45)):
        p += spark(x, y, 1.8)
    p += [T([(27.6, 46, 2.1), (26, 54, 1.8), (24.6, 60.4, 1.6)], 'main'), T([(33.4, 46, 2.3), (34.4, 54, 1.9), (35, 60.4, 1.7)], 'main'), F(26.6, 62, -80, 8, 3.6, 'sec'), F(37, 62, -80, 8, 3.6, 'sec')]
    p += [T([(27, 34, 1.8), (19, 38, 1.6), (12.6, 34 + 2 * f, 1.4)], 'main')] + leafs(12, 37 + 2 * f, (-160, -110, 130), 8.4, 4.6, 'main') + rose(10, 30 + 2 * f, 8.6, 'acc', 'acc') + rose(17.4, 27 + 2 * f, 5.4)
    p += [B([(25, 32), (31, 29.6), (36, 32), (37, 40), (34.4, 47), (28, 47.4), (24.6, 41)], 'sec'), G([(25.6, 32), (31, 31), (35.6, 32.4), (31, 41)], 'light', sep=False)]
    p += leafs(31, 43, (200, 176, 152), 12, 6.4, 'main')
    p += [T([(35, 34, 1.9), (42, 40, 1.7), (45, 46 - f, 1.4)], 'main')] + leafs(46, 47 - f, (60, 110, 200), 9, 4.6, 'main') + rose(47, 50 - f, 8.4, 'sec', 'acc') + rose(39.6, 53 - f, 5.6, 'acc', 'acc')
    h = [E(37.6, 21, 5, 4.4, 'acc')] + leafs(38, 21, (70, 100, 130), 10, 6, 'acc')
    h += [B([(20.4, 20), (22.6, 14), (28, 11), (35, 12.4), (38.6, 17), (38, 24), (33.6, 29), (27, 29.4), (22, 26)], 'light')]
    # hair: a rose in full bloom
    h += lobes(30.4, 10.4, 5.6, 7, 4.2, 'acc', .3) + lobes(30, 10.2, 3, 5, 3.4, 'acc') + [E(30, 9.8, 1.9, 1.7, 'wh', sep=False, flat=8)]
    # mask of ash
    h += [G([(17.4, 16.4), (24, 18.6), (29, 18), (38.6, 14.8), (37.6, 23.4), (31, 24.8), (26.4, 22.6), (20.6, 24.4)], 'main', tag='front')]
    h += [S({(29, 20): 14, (30, 20): 14, (31, 20): 15, (32, 20): 14, (30, 21): 14, (31, 21): 13, (32, 21): 14, (33, 19): 14, (33, 20): 14, (31, 22): 13, (32, 22): 13, (21, 20): 14, (22, 20): 15, (23, 21): 14, (22, 21): 14, (22, 22): 13, (23, 22): 13}, 'eye')]
    h += mouth(23, 26)
    return p + shift(h, 0, f)


# ------------------------------------------------------------------ tourmaline golems
GEM = P('10141e', '2c3244 4a546a 727e96 a6b2c4', 'a01c60 f060a0 ffc8e0', '10806c 58e4b0', '94481c e89c58', 'b07c08 fff070')
GEM_S = P('1c1410', '4c3830 74584c a08470 d0b8a0', '1c48b0 5098ff c8e8ff', 'b06810 ffd050', '5c6474 b4c0cc', 'a82820 ff8c68')


def gem(x, y, a, l, w):
    """a watermelon tourmaline: green outside, pink heart, light edge"""
    r = math.radians(a); dx, dy = math.sin(r), -math.cos(r); px, py = -dy, dx
    q = lambda t, u: (x + dx * l * t + px * w * u, y + dy * l * t + py * w * u)
    return [G([q(0, -.5), q(.74, -.5), q(1, -.06), q(.74, .5), q(0, .5)], 'sec'), G([q(0, -.12), q(.74, -.14), q(1, -.06), q(.74, .3), q(0, .28)], 'acc', sep=False), G([q(.08, -.02), q(.7, -.04), q(.7, .1), q(.08, .1)], 'acc', sep=False, flat=8)]


def wheel(x, y, r, f=0):
    a = .5 * f
    p = [E(x, y, r, r, 'light'), E(x, y, r * .62, r * .62, 'dmain', sep=False)]
    for i in range(2):
        c, s = math.cos(a + i * math.pi / 2) * r * .74, math.sin(a + i * math.pi / 2) * r * .74
        p += [T([(x - c, y - s, r * .13), (x + c, y + s, r * .13)], 'light', sep=False, flat=12)]
    return p + [E(x, y, r * .26, r * .26, 'light')]


def bolt(x0, y0, x1, y1, w=1.6):
    mx, my = (x0 + x1) / 2, (y0 + y1) / 2
    nx, ny = (y1 - y0) * .22, -(x1 - x0) * .22
    return [G([(x0, y0), (mx + nx - w, my + ny), (mx - nx * .2, my - ny * .2), (x1, y1), (mx - nx + w, my - ny), (mx + nx * .2, my + ny * .2)], 'iris', flat=14)]


def rolycoly(f=0):
    p = wheel(33, 54, 8, f)
    h = gem(41, 29, 34, 15, 7) + gem(24, 28, -28, 12, 6) + gem(32.6, 27, 4, 18, 8.4)
    h += [G([(15, 41), (17.4, 31), (24, 25.4), (34, 23.8), (44, 27), (50, 35), (50.4, 45), (45, 52), (35, 54.6), (23, 53.4), (16.6, 48)], 'main')]
    h += [G([(38, 33), (44, 31), (47.4, 37), (43, 41)], 'dmain', sep=False), G([(40, 45), (46, 44), (43.6, 49)], 'dmain', sep=False)] + gem(47, 44, 70, 7, 4.4)
    h += eyepair(26, 36, 9)
    h += [G([(18.6, 46), (31, 45), (30, 48.4), (20, 49)], 'dark', sep=False, tag='front'), G([(20.6, 46), (23, 45.8), (21.8, 47.6)], 'light', sep=False, tag='front', flat=12), G([(26.6, 45.6), (29, 45.4), (27.8, 47.4)], 'light', sep=False, tag='front', flat=12)]
    return p + shift(h, 0, f)


def carkol(f=0):
    p = wheel(23, 55.4, 5.4, f) + wheel(51, 55, 5.4, f)
    h = gem(48, 31, 40, 16, 8) + gem(29, 31, -20, 14, 7) + gem(41, 29, 18, 21, 9) + gem(34, 30, -4, 23, 9.6) + gem(24, 34, -44, 9, 6)
    h += [G([(12.4, 35), (57, 33), (54.4, 49), (49, 54), (22, 55), (15.4, 49)], 'main')]
    h += [G([(10.4, 32.6), (58.6, 30.4), (59.4, 35), (10.4, 37.4)], 'light')]
    h += [G([(38, 39), (53.6, 38), (52, 48), (40, 50)], 'dmain', sep=False)] + gem(42, 48, 46, 9, 5) + gem(48, 48, -36, 7, 4.4)
    for x in (16, 28, 40, 52):
        h += [E(x, 35, .9, .9, 'light', sep=False, flat=11)]
    h += eyepair(28, 40, 9)
    h += [G([(18.4, 48.6), (32, 48), (30.6, 51.8), (20.4, 52)], 'dark', sep=False, tag='front'), G([(20.8, 48.8), (23.6, 48.7), (22.2, 50.6)], 'light', sep=False, tag='front', flat=12), G([(27, 48.4), (29.8, 48.3), (28.4, 50.4)], 'light', sep=False, tag='front', flat=12)]
    return p + shift(h, 0, f) + wheel(29, 57, 6, f) + wheel(43.6, 57, 6, f)


def golem(f, mega):
    p = []
    if mega:
        for x, y, a, l, w in ((50, 34, 66, 17, 9), (17, 30, -58, 14, 8), (46, 26, 44, 23, 10), (22, 24, -34, 20, 9), (40, 23, 18, 22, 11), (30, 23, -8, 21.6, 11.6)):
            p += gem(x, y, a, l, w)
        p += bolt(22, 9 + f, 11, 16 - f) + bolt(37, 5 - f, 46, 6 + f) + bolt(52, 13 + f, 61, 24 - f)
    else:
        for x, y, a, l, w in ((49, 33, 60, 13, 8), (45, 27, 38, 19, 9), (24, 26, -36, 15, 7.6), (39, 24, 16, 21, 10), (31, 23, -10, 21, 9.6)):
            p += gem(x, y, a, l, w)
    # legs
    p += [G([(20, 48), (30, 48), (31, 61.6), (17.6, 61.6)], 'main'), G([(38, 48), (50, 47), (53, 61.8), (38, 61.8)], 'main')]
    for x in (19.6, 24, 28.4, 40.6, 45.2, 50):
        p += [G([(x - 1.8, 62.4), (x, 58.6), (x + 1.8, 62.4)], 'light')]
    # the trunk
    p += [G([(17, 32), (24, 24), (36, 21.4), (48, 25), (55, 34), (54, 46), (47, 53.4), (33, 55), (20.4, 51), (15.4, 42)], 'main')]
    p += [G([(24, 40), (33, 36), (42, 39), (43, 48), (34, 52), (25, 49)], 'dmain', sep=False)] + (gem(29, 49, -16, 12, 6) + gem(38, 49, 18, 11, 6) + gem(33.6, 50, 0, 14.6, 7) if mega else gem(31, 49, -12, 10, 5.4) + gem(37, 49, 14, 10, 5.4))
    # arms
    p += [G([(18, 32), (10, 36 + f), (5.4, 45 + f), (7, 53 + f), (14, 54 + f), (17.4, 46), (20, 41)], 'main'), G([(51, 32), (58, 38 - f), (61.4, 47 - f), (59, 55 - f), (51, 55.4 - f), (49.6, 46), (48, 40)], 'main')]
    p += [G([(5, 47 + f), (8, 45 + f), (16.6, 47.4 + f), (16, 50.6 + f), (5.8, 50.6 + f)], 'light', sep=False), G([(50, 48 - f), (60.8, 46.4 - f), (60.8, 49.8 - f), (50.4, 51.6 - f)], 'light', sep=False)]
    h = [G([(13.4, 27), (17, 20.4), (25, 17.6), (33, 20), (35.6, 27), (32, 34), (23, 36.4), (15.6, 33)], 'main')]
    h += gem(31.6, 20.6, 34, 9 if mega else 7, 5) + (gem(18.6, 21, -30, 9, 5) if mega else [])
    h += [G([(15, 22.4), (26, 20.6), (33, 22.6), (26, 24.4), (16.4, 25)], 'dmain', sep=False)]
    h += eyepair(24, 23, 9)
    h += [G([(15.6, 30.4), (28.6, 30), (27, 33.6), (17.6, 33.8)], 'dark', sep=False, tag='front'), G([(18, 30.6), (20.6, 30.5), (19.3, 32.5)], 'light', sep=False, tag='front', flat=12), G([(24, 30.3), (26.6, 30.2), (25.3, 32.2)], 'light', sep=False, tag='front', flat=12)]
    return p + shift(h, 0, f)


def coalossal(f=0):
    return golem(f, False)


def coalossal_mega(f=0):
    return golem(f, True)


# ------------------------------------------------------------------ death's-head moths
MOTH = P('0e0a1e', '241f40 403a68 686298 a09cc8', 'a05808 ffb430 fff2a4', 'a49cb4 ece8f4', '2c98a8 a4f8ec', 'b06008 ffc840')
MOTH_S = P('1a0a14', '40182c 6c2c44 a05068 d490a0', '3c7c1c 98e048 ecffb0', 'b0a090 f4ecd8', '8c3cb0 e8a8ff', '3c8018 a8f060')


def skull(x, y, s=1.0, tag='front'):
    q = lambda a, b: (x + a * s, y + b * s)
    return [B([q(-3.4, -1), q(-2.4, -3.8), q(0, -4.6), q(2.4, -3.8), q(3.4, -1), q(1.8, 1.4), q(1.6, 3.4), q(-1.6, 3.4), q(-1.8, 1.4)], 'sec', tag=tag, sep=False, flat=10),
            E(q(-1.4, 0)[0], q(0, -1)[1], s, 1.1 * s, 'dark', tag=tag, sep=False, flat=1), E(q(1.4, 0)[0], q(0, -1)[1], s, 1.1 * s, 'dark', tag=tag, sep=False, flat=1)]


def lamp(x, y, r):
    """a round eye like a lantern"""
    x, y = int(round(x)), int(round(y))
    big = ['.KKKK.', 'KAWWAK', 'KAWKAK', 'KAAKAK', 'KaAAaK', '.KKKK.']
    small = ['.KK.', 'KWAK', 'KKAK', 'KAaK', '.KK.']
    return [stamp(x, y, big if r > 2.5 else small, {'K': 1, 'A': 7, 'a': 6, 'W': 8}, 'eye')]


def caterpie(f=0):
    p = []
    for i, (x, y, r) in enumerate(((55, 55, 4.6), (49.4, 53.6 - f, 6), (42, 52.6, 7.2), (33.6, 51 + f, 8))):
        p += [E(x, y, r, r, 'main'), E(x - .6, y + r * .1, r * .3, r * .3, 'light', sep=False)] if i else [E(x, y, r, r, 'main'), F(x + 2, y - 2, 40, 9, 3.6, 'light')]
    for x in (31, 37, 43, 49.4):
        p += [E(x, 60.6, 2.3, 1.7, 'sec')]
    h = [T([(27, 29, 1), (30, 21, 1.2), (37, 15 + f, 1.4)], 'light'), T([(20, 28, 1), (18, 20, 1.2), (12, 14.4 + f, 1.4)], 'light')]
    h += [B([(10.6, 41), (12.6, 32.4), (19, 27.4), (28, 27.4), (34.6, 32.4), (36, 41), (31.4, 49), (22, 51.6), (14, 48.6)], 'main')]
    h += [B([(11.4, 44), (18, 41.6), (26, 44), (25, 49.4), (18.6, 50.6), (13.4, 48.4)], 'sec', sep=False, tag='front')] + skull(28, 31.6, .8, tag=None)
    h += lamp(21, 35, 3) + lamp(12, 36, 2)
    h += mouth(15, 45)
    return p + shift(h, 0, f)


def metapod(f=0):
    p = [B([(29, 6), (36, 10), (42, 20), (47, 32), (48, 45), (44, 56), (35, 62), (25, 60), (19, 52), (17.6, 42), (22, 32), (23.4, 20), (24.6, 11)], 'sec')]
    # strips of the shroud and the dark between them
    for a, b, c, d in ((24, 17, 41, 22.6), (18, 52, 47.6, 49), (23, 58, 44, 56), (22, 33, 46.6, 38)):
        p += [G([(a, b), (c, d), (c, d + 2.6), (a, b + 2)], 'dmain', sep=False)]
    p += [T([(31, 8, .4), (33, 20, .5), (32, 30, .4)], 'sec', sep=False, flat=9)]
    p += [B([(18.4, 42), (21, 36), (28, 34.6), (36, 37), (37.6, 43), (32, 48), (23, 48)], 'dmain', tag='front')]
    p += lamp(28, 38, 3) + lamp(20, 39, 2)
    p += [G([(26.4, 35), (36.4, 38), (35.6, 39.8), (26.6, 38.4)], 'sec', sep=False, tag='front'), G([(18.6, 37), (25, 36), (25, 39), (18.6, 40.4)], 'sec', sep=False, tag='front')]
    p += skull(34, 28, 1.1, tag=None)
    # loose ends and a wisp
    p += [F(45, 50, 118, 10 + f, 5, 'sec'), F(29, 9, -20, 8 + f, 4, 'sec'), F(42, 17, 40, 9 + f, 4, 'light'), F(18.4, 54, 236, 8 + f, 3.6, 'light')]
    return p


def moonhalo(x, y):
    n = 10
    return [T([(x + math.cos(math.radians(-30 + 240 * i / n)) * 5.4, y + math.sin(math.radians(-30 + 240 * i / n)) * 5.4, .2 + 1.9 * math.sin(math.pi * i / n)) for i in range(n + 1)], 'acc')]


def moth(f, mega):
    u = 3 * f
    p = []
    wm = 'dmain' if mega else 'main'
    # far wings, then near wings
    p += [B([(28, 34), (20, 22 + u), (9, 11 + u), (3, 13 + u), (3, 24 + u), (9, 34 + u), (20, 38)], wm), B([(28, 38), (17, 40 - u), (9, 47 - u), (10, 55 - u), (17, 57 - u), (26, 47)], wm)]
    p += [B([(35, 34), (41, 21 + u), (51, 8 + u), (60, 8 + u), (63, 18 + u), (59, 31 + u), (48, 38)], wm), B([(36, 38), (49, 40 - u), (58, 47 - u), (58.6, 56 - u), (50, 60 - u), (39, 49)], wm)]
    if mega:
        # church windows of moonlight
        for q in (((24, 30), (16, 21 + u), (9, 15 + u), (13, 25 + u)), ((8, 17 + u), (6, 23 + u), (11, 31 + u), (12, 25 + u)), ((25, 34), (13, 26 + u), (13, 32 + u), (20, 35)), ((39, 30), (45, 20 + u), (52, 12 + u), (51, 22 + u)), ((54, 11 + u), (59.6, 11 + u), (60, 18 + u), (53.6, 22 + u)), ((41, 33), (52, 24.6 + u), (59, 21.4 + u), (56, 30 + u), (47, 35))):
            p += [G(q, 'light', sep=False)]
        for q in (((23, 42), (15, 43 - u), (12, 49 - u), (18, 49 - u)), ((14, 51 - u), (19, 51 - u), (24, 46), (17, 55 - u)), ((41, 41), (49, 43 - u), (55, 48 - u), (48, 49 - u)), ((41, 45), (47, 51 - u), (55, 51 - u), (55, 55 - u), (50, 57 - u))):
            p += [G(q, 'acc', sep=False)]
    else:
        p += [T([(6, 17 + u, .7), (12, 27 + u, 1.1), (22, 34, .7)], 'sec', sep=False), T([(58, 14 + u, .8), (53, 26 + u, 1.3), (42, 34, .8)], 'sec', sep=False)]
        p += [E(12, 21 + u, 2.6, 2.6, 'acc', sep=False), E(12, 21 + u, 1.1, 1.1, 'dark', sep=False, flat=1), E(52, 18 + u, 3.6, 3.6, 'acc', sep=False), E(52, 18 + u, 1.6, 1.6, 'dark', sep=False, flat=1)]
        p += [E(15, 49 - u, 1.8, 1.8, 'light', sep=False), E(51, 50 - u, 2.4, 2.4, 'light', sep=False)]
    # the body
    p += [B([(27, 40), (32, 38), (37, 41), (38, 50), (35, 58), (31.6, 60.4), (28, 56), (26, 48)], 'dmain'), G([(26.4, 46), (37.8, 46), (37.6, 48.4), (26.4, 48.4)], 'acc', sep=False), G([(27.4, 52), (37, 52), (36, 54.2), (28.4, 54.2)], 'acc', sep=False)]
    p += [F(31.6, 37, a, 10, 7, 'main', peak=.5) for a in (-112, 112, -146, 146, 180)] + [E(31.6, 37, 6, 5.4, 'main')] + skull(31.6, 39, 1.25, tag=None)
    p += [T([(28, 42, 1.1), (23, 46, .9), (20.6, 43, .8)], 'sec'), T([(36, 42, 1.1), (40, 47, .9), (37, 50, .8)], 'sec')]
    h = []
    for sd, x in ((-1, 26), (1, 35)):
        h += [T([(x, 20, .8), (x + sd * 5, 11, .7), (x + sd * 11, 8, .5)], 'sec')] + [F(x + sd * (2 + i * 2.6), 15.4 - i * 2.4, sd * a, 5, 1.9, 'sec') for i in range(3) for a in (-20, 120)]
    h += [B([(18.4, 27), (21, 20), (28, 16.8), (36, 18.4), (41, 24.6), (40, 31.4), (33.6, 35.4), (25, 34.8), (19.6, 32)], 'main')]
    h += lamp(29, 22, 3) + lamp(20, 23, 2) + mouth(23, 30)
    if mega:
        h += moonhalo(31, 9)
        ly = 50 + f
        p += [T([(20, 42, .7), (16, 42, .7), (16, ly - 7, .7)], 'acc')]
        p += [G([(12, ly - 4.6), (20, ly - 4.6), (18, ly - 7.6), (14, ly - 7.6)], 'acc'), B([(12.6, ly - 4), (19.4, ly - 4), (21, ly + 1), (19, ly + 5), (13, ly + 5), (11, ly + 1)], 'light'), G([(12, ly + 4.6), (20, ly + 4.6), (18.6, ly + 7), (13.4, ly + 7)], 'acc'),
              S({(16, ly - 1): 15, (16, ly): 15, (15, ly + 1): 15, (16, ly + 1): 15, (17, ly + 1): 15, (16, ly + 2): 15, (15, ly): 15})]
    return p + shift(h, 0, f)


def butterfree(f=0):
    return moth(f, False)


def butterfree_mega(f=0):
    return moth(f, True)


# ------------------------------------------------------------------ followers
GR = 30.4


def feet(st, x=2.8, mat='main', r=2.1):
    return [E(16 + sd * x, GR - .8 - (1 if st == i + 1 else 0), r, 1.4, mat) for i, sd in enumerate((-1, 1))]


def smile(y):
    y = int(y)
    return [S({(15, y): 1, (16, y): 1, (14, y - 1): 1, (17, y - 1): 1}, 'eye')]


def walk_rose(k, north, st):
    c = C(5.8, 5, 4, 4, 3) if k != 'ROSERADE' else C(5.8, 4.8, 4, 4.4, 3.4)
    y = c.by
    p = feet(st)
    cape = [B([(11, y - 4), (21, y - 4), (24, y + 5), (16, y + 6), (8, y + 5)], 'acc'), B([(11.6, y - 4), (20.4, y - 4), (22.4, y + 3.4), (16, y + 4.6), (9.6, y + 3.4)], 'dmain')]
    if k == 'ROSERADE' and not north:
        p += cape
    p += [E(16, y, c.br, c.bh, {'BUDEW': 'main', 'ROSELIA': 'light', 'ROSERADE': 'sec'}[k])]
    if k != 'BUDEW':
        p += [F(16, y, 180 + a, 6, 4, 'sec' if k == 'ROSELIA' else 'main') for a in (-40, 40, 0)]
    if k == 'ROSERADE' and north:
        p += cape + spark(13.4, y, 1.4) + spark(18.6, y + 1.6, 1.4)
    if k == 'BUDEW':
        p += [F(16, y - 2.6, sd * a, 8, 4, 'sec') for sd in (-1, 1) for a in (96, 124)]
    else:
        for i, sd in enumerate((-1, 1)):
            dy = -1 if st == i + 1 else 0
            p += [T([(16 + sd * 3.6, y - 1.4, 1), (16 + sd * 8, y + dy, .9)], 'main')] + rose(16 + sd * 9.4, y - .6 + dy, 3.9 if k == 'ROSELIA' else 4.4, *(('sec', 'acc') if sd < 0 else ('acc', 'acc')))
    if k == 'ROSELIA':
        p += [F(16, c.hy, sd * 100, 9, 4, 'main') for sd in (-1, 1)]
    p += [E(16, c.hy, c.hr, c.hh, 'light')]
    t = c.hy - c.hh
    if north:
        p += [E(16, c.hy - .6, c.hr, c.hh - .4, 'main')]
    if k == 'BUDEW':
        for sd in (-1, 1):
            p += [F(16 + sd * 2.6, t + 2.6, sd * 24, 10.6, 7, 'sec', peak=.42), F(16 + sd * 2.6, t + 2, sd * 24, 8, 2.8, 'acc', peak=.42, sep=False)]
        p += [B([(10.6, c.hy - 1.6), (13, t), (19, t), (21.4, c.hy - 1.6), (16, c.hy - 2.6)], 'main')]
    elif k == 'ROSELIA':
        p += [F(16, t + 3, a, 8, 4, 'main') for a in (-64, 64, -34, 34, 0)] + [F(16, t + 1, a, 5.4, 2, 'acc') for a in (-14, 14)]
    else:
        p += lobes(16, t + .6, 3.8, 7, 2.9, 'acc', .3) + [E(16, t + .4, 2, 1.8, 'wh', sep=False, flat=8)]
        if not north:
            yy = int(c.hy)
            p += [G([(9.4, c.hy - 1.8), (16, c.hy - .8), (22.6, c.hy - 1.8), (21, c.hy + 2.4), (16, c.hy + 1.4), (11, c.hy + 2.4)], 'main')]
            p += [S({(x, yy + d): 14 for x in (12, 13, 18, 19) for d in (0, 1)}, 'eye'), S({(12, yy): 15, (19, yy): 15}, 'eye')]
        return p + ([] if north else smile(c.hy + c.hh * .8))
    return p + ([] if north else smile(c.hy + c.hh * .7)) + eyes(c, 14, north, dx=.5)


def walk_gem(k, north, st):
    p = []
    if k == 'ROLYCOLY':
        p += wheel(16, 26, 4.4, st)
        gems, cy, w, h = ((-26, 8, 4), (28, 8, 4), (0, 10, 5)), 18, 8, 7
    elif k == 'CARKOL':
        p += [E(16 + sd * 7, 28, 2.4, 2.8, 'light') for sd in (-1, 1)]
        gems, cy, w, h = ((-34, 9, 5), (34, 9, 5), (-12, 13, 5.4), (14, 12, 5.4)), 21, 9, 7
    else:
        for i, sd in enumerate((-1, 1)):
            y = 30.6 - (1 if st == i + 1 else 0)
            p += [G([(16 + sd * 2, 24), (16 + sd * 7.6, 24), (16 + sd * 8, y), (16 + sd * 2, y)], 'main')]
        gems, cy, w, h = ((-46, 11, 5), (46, 11, 5), (-20, 14, 6), (20, 14, 6), (0, 16, 6.4)), 19.4, 9.4, 7.6
    front = [q for a, l, gw in gems for q in gem(16 + a * .09, cy - h * .5 + (3 if north and k == 'COALOSSAL' else 0), a, l, gw)]
    if k == 'CARKOL':
        body = [G([(16 - w, cy - h * .5), (16 + w, cy - h * .5), (16 + w * .8, cy + h), (16 - w * .8, cy + h)], 'main'), G([(15 - w, cy - h * .7), (17 + w, cy - h * .7), (17 + w, cy - h * .3), (15 - w, cy - h * .3)], 'light')]
    else:
        body = [G([(16 - w, cy), (16 - w * .8, cy - h * .7), (16 - w * .3, cy - h), (16 + w * .4, cy - h), (16 + w * .85, cy - h * .65), (16 + w, cy + h * .1), (16 + w * .75, cy + h * .8), (16, cy + h), (16 - w * .8, cy + h * .8)], 'main')]
    p += body + front if north and k == 'COALOSSAL' else front + body
    if k == 'COALOSSAL':
        p += [E(16 + sd * 11, 23 + (1 if st == i + 1 else 0), 3, 5, 'main') for i, sd in enumerate((-1, 1))]
    if not north:
        y = int(cy)
        p += [stamp(11, y - 2, ['KKK', 'KWI', 'KIi', 'KKK'], K, 'eye'), stamp(18, y - 2, ['KKK', 'IWK', 'iIK', 'KKK'], K, 'eye'), S({(x, y + 4): 1 for x in range(13, 19)}, 'eye')]
    return p


def walk_moth(k, north, st):
    p = []
    if k == 'CATERPIE':
        p += [E(16, 25.6, 5.6, 4.4, 'main')] + feet(st, 3.4, 'sec', 1.8)
        cy = 15.4
        p += [T([(16 + sd * 3, cy - 5, .8), (16 + sd * 5, cy - 10, 1), (16 + sd * 8, cy - 12, 1.1)], 'light') for sd in (-1, 1)] + [E(16, cy, 7.4, 6.8, 'main')]
        p += skull(16, cy - 1, .9, tag=None) + [E(16, 25.4, 1.8, 1.5, 'light', sep=False)] if north else [E(16, cy + 4, 4, 2.6, 'sec', sep=False)]
        ey = cy - 2
    elif k == 'METAPOD':
        dy = 1 if st == 2 else 0
        p += [B([(16, 3 + dy), (21, 8 + dy), (24, 17), (23, 26), (16, 30.6), (9, 26), (8, 17), (11, 8 + dy)], 'sec'), G([(10.4, 11), (22, 9), (22.6, 11), (10, 13)], 'dmain', sep=False), G([(9, 23), (23.4, 25), (23, 27), (9.4, 25)], 'dmain', sep=False), F(22, 22, 110, 6, 3.4, 'sec')]
        if north:
            return p + skull(16, 17.6, 1.1, tag=None)
        p += [E(16, 17.6, 6, 3.6, 'dmain')]
        ey = 15.6
    else:
        u = 1.5 if st == 2 else 0
        for sd in (-1, 1):
            p += [B([(16 + sd * a, b) for a, b in ((1, 19), (6, 10 + u), (12, 5 + u), (15, 8 + u), (14, 17 + u), (8, 21))], 'main'), B([(16 + sd * a, b) for a, b in ((1, 20), (8, 21 - u), (13, 25 - u), (11, 29.4 - u), (4, 25))], 'main')]
            p += [E(16 + sd * 11, 11 + u, 1.9, 1.9, 'acc', sep=False), E(16 + sd * 9, 25 - u, 1.2, 1.2, 'light', sep=False)]
        p += [E(16, 23.4, 3, 5, 'dmain'), G([(13, 23.4), (19, 23.4), (19, 25), (13, 25)], 'acc', sep=False), E(16, 18.6, 4.2, 3.4, 'sec')] + (skull(16, 19.4, .9, tag=None) if north else [])
        p += [F(16 + sd * 2.6, 9, sd * 34, 7, 2.6, 'sec') for sd in (-1, 1)] + [E(16, 12.4, 5.6, 4.8, 'main')]
        ey = 10.4
    if not north:
        big, kk = ['.KK.', 'KWAK', 'KAAK', '.KK.'], {'K': 1, 'A': 7, 'W': 8}
        p += [stamp(11, int(ey), big, kk, 'eye'), stamp(17, int(ey), big, kk, 'eye')]
    return p


def chibi(key, north, st):
    k = key.replace('_ETERNIA', '')
    return (walk_rose if k in ('BUDEW', 'ROSELIA', 'ROSERADE') else walk_gem if k in ('ROLYCOLY', 'CARKOL', 'COALOSSAL') else walk_moth)(k, north, st)


FORMS = {}
for k_, fn_, a_, b_ in (('BUDEW', budew, ROSE, ROSE_S), ('ROSELIA', roselia, ROSE, ROSE_S), ('ROSERADE', roserade, ROSE, ROSE_S), ('ROLYCOLY', rolycoly, GEM, GEM_S), ('CARKOL', carkol, GEM, GEM_S),
                        ('COALOSSAL', coalossal, GEM, GEM_S), ('CATERPIE', caterpie, MOTH, MOTH_S), ('METAPOD', metapod, MOTH, MOTH_S), ('BUTTERFREE', butterfree, MOTH, MOTH_S)):
    FORMS[k_ + '_ETERNIA'] = (fn_, a_, b_, MATS)
FORMS['COALOSSAL_ETERNIA_MEGA'] = (coalossal_mega, GEM, GEM_S, MATS)
FORMS['BUTTERFREE_ETERNIA_MEGA'] = (butterfree_mega, MOTH, MOTH_S, MATS)
HEIGHT = {'BUDEW_ETERNIA': 25, 'ROSELIA_ETERNIA': 28, 'ROSERADE_ETERNIA': 31, 'ROLYCOLY_ETERNIA': 25, 'CARKOL_ETERNIA': 28, 'COALOSSAL_ETERNIA': 31, 'CATERPIE_ETERNIA': 24, 'METAPOD_ETERNIA': 27, 'BUTTERFREE_ETERNIA': 30}
