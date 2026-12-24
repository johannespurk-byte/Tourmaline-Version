"""Forms of Eternia, part 4: candy ghosts (Gastly), bells (Beldum), sky whales (Wailmer) and manticores (Skorupi)."""
from pix import *
from art_eon import P
from art_walk import C, legs, eyes
from art_forms1 import K, MATS, GR, eyepair, mouth, lobes, feet, smile
from art_forms3 import GRIM, grim, teeth, cloud

# ------------------------------------------------------------------ candy ghosts
CANDY = P('1c0c24', 'b04880 e47cb0 ffb0d4 ffe0f0', '1c8068 54d0a4 b8fce0', '3c1c5c 7444a0', 'd4c4e4 fffcff', 'a81434 ff4868')
CANDY_S = P('0c1420', '2870a8 58a8e0 98d4fc dcf4ff', 'b07808 ffc83c fff4b0', '4c1438 902c68', 'd8d0c4 fffcf0', '1c7c3c 50e070')
SLY = ['KKKKK', 'KWIIK', '.KWIK', '..KK.']
SLYF = ['KKKK', 'KIWK', '.KK.']


def sly(x, y, gap):
    return [stamp(int(x), int(y), ['..KKK', '.KIIK', 'KWIIK', '.KKK.'], GRIM, 'eye'), stamp(int(x - gap), int(y) + 1, ['KKK.', 'KIIK', 'KWIK', '.KK.'], GRIM, 'eye')]


def swirl(x, y, r, mat, turns=1.4, a0=0):
    n = 16
    return [T([(x + math.cos(a0 + turns * 2 * math.pi * i / n) * r * (1 - i / n * .85), y + math.sin(a0 + turns * 2 * math.pi * i / n) * r * (1 - i / n * .85), .45) for i in range(n + 1)], mat, sep=False)]


def grin(x, y, w, h, n):
    """a wide grin of sugar cubes"""
    p = [B([(x - w, y - h * .5), (x, y + h * .1), (x + w, y - h * .5), (x + w * .8, y + h * .6), (x, y + h * 1.3), (x - w * .8, y + h * .6)], 'light', sep=False, tag='front', flat=12)]
    for i in range(1, n):
        q = x - w + 2 * w * i / n
        p += [T([(q, y - h * .2, .3), (q, y + h * 1.05, .3)], 'dark', sep=False, tag='front', flat=9)]
    return p


def gastly(f=0):
    p = [G([(23, 46), (40, 46), (32.6, 62.6)], 'light'), T([(28.6, 50, .4), (35.4, 54, .4)], 'main', sep=False)]
    q = []
    for i in range(10):
        a = 2 * math.pi * i / 10
        q += [E(31 + math.cos(a) * 19, 31 + math.sin(a) * 16 + (f if i % 2 else -f), 7.6, 7, 'acc' if i in (2, 3, 4) else 'main')]
    q += [F(49, 18, 40, 13 + f, 7, 'main'), F(14, 17, -46, 12 - f, 6, 'acc')]
    q += [E(30, 31, 16.4, 15.4, 'sec'), E(24, 23, 4, 2.4, 'sec', sep=False, flat=10)]
    q += sly(32, 25, 13) + grin(25, 37, 9, 3.6, 5) + [G([(18.6, 35.6), (21.4, 36.6), (19.4, 40.6)], 'light', sep=False, tag='front', flat=12)]
    return p + shift(q, 0, f)


def hand(x, y, s, flip=1):
    p = [F(x, y, a * flip, 8 * s, 3.4 * s, 'acc') for a in (-62, -28, 6)]
    return p + [E(x, y, 4.4 * s, 4 * s, 'acc')] + swirl(x, y, 2.6 * s, 'main')


def haunter(f=0):
    p = hand(54, 38 - 2 * f, 1.05, -1)
    p += [B([(29, 34), (41, 35), (45, 45), (42, 53), (48, 57), (55, 55 + f), (52, 61), (42, 62), (33, 58), (27, 47)], 'main'), T([(36, 40, .6), (38, 50, .7), (43, 58, .6)], 'acc', sep=False)]
    h = [F(18, 18, -46, 15, 9, 'main'), F(40, 17, 40, 16, 10, 'main'), F(28, 13, -8, 13, 8, 'acc'), F(44, 27, 82, 13, 8, 'acc'), F(12, 28, -96, 9, 7, 'acc')]
    h += [B([(9.6, 28), (13, 18), (22, 12), (33, 12), (42, 19), (45, 30), (40, 40), (28, 44), (16, 40)], 'main')] + swirl(37, 32, 5, 'acc')
    h += sly(28, 20, 13) + grin(22, 32, 10, 4.4, 6) + [F(20, 37, 184, 8, 4, 'iris', sep=False, tag='front')]
    p += shift(h, 0, f)
    return p + hand(9, 49 + 2 * f, 1.0, 1)


def tophat(x, y, s, tilt=0):
    r = math.radians(tilt); c, k = math.cos(r), math.sin(r)
    q = lambda pts: [(x + (u * c - v * k) * s, y + (u * k + v * c) * s) for u, v in pts]
    return [G(q([(-6, 0), (-7, -11), (7, -11), (6, 0)]), 'sec'), G(q([(-6.1, -.6), (-6.4, -3.8), (6.4, -3.8), (6.1, -.6)]), 'acc', sep=False), G(q([(-10.4, 1.4), (-9.6, -.8), (9.6, -.8), (10.4, 1.4)]), 'sec')]


def gengar(f=0):
    p = [F(48, 45, 104, 14, 8, 'acc'), F(46, 51, 122, 11, 6, 'acc')]
    p += [E(22, 60, 6, 3, 'main'), E(41, 60, 6.4, 3, 'main')]
    p += [F(49, 28, 60, 13, 8, 'main'), F(52, 38, 82, 10, 7, 'main'), F(16, 19, -34, 15, 9, 'main'), F(43, 17, 34, 16, 10, 'main')]
    p += [B([(9, 36), (13, 23), (24, 16), (37, 16), (49, 24), (54, 38), (51, 52), (41, 60), (24, 60.6), (13, 53)], 'main')]
    p += swirl(45, 44, 6, 'acc') + [E(30, 20, 5, 2, 'main', sep=False, flat=5)]
    p += [T([(12, 40, 2.4), (5, 43 + f, 2.1), (3.6, 49 + f, 1.8)], 'main'), T([(47, 41, 2.8), (56, 46 - f, 2.4), (54, 53 - f, 2)], 'main')]
    p += [F(3.6, 50 + f, a, 5, 2.4, 'acc') for a in (150, 180, 210)] + [F(54, 54 - f, a, 5.4, 2.6, 'acc') for a in (150, 180, 210)]
    h = sly(32, 27, 16) + grin(26, 41, 13.6, 6, 8)
    h += tophat(29, 16 + f * .6, 1.0, -9)
    # a bow tie
    return p + h + [G([(20, 54), (26, 56), (20, 59.4)], 'iris', tag='front'), G([(32.6, 54), (26.6, 56), (32.6, 59.4)], 'iris', tag='front'), E(26.4, 56.4, 1.6, 1.6, 'iris', tag='front')]


def gengar_mega(f=0):
    p = [E(19, 60.4, 7, 2.8, 'main'), E(45, 60.4, 7, 2.8, 'main')]
    p += [F(54, 38, 66, 11, 8, 'acc'), F(10, 38, -66, 11, 8, 'acc'), F(55, 47, 92, 9, 7, 'main'), F(9, 47, -92, 9, 7, 'main')]
    p += [B([(6, 45), (9, 34), (19, 28), (32, 26.6), (46, 28), (55, 35), (58, 46), (54, 56), (43, 61), (22, 61), (10, 56)], 'main')]
    p += grin(30, 46, 20, 9, 11) + sly(36, 33, 20) + swirl(51, 39, 4, 'acc') + swirl(12, 38, 3, 'acc')
    # the carousel: a floor, poles with little horses, a striped roof with a ball on top
    c = [G([(14, 27.4), (50, 27.4), (48, 31), (16, 31)], 'sec')]
    for i, x in enumerate((19, 27, 37, 45)):
        dy = f * (1 if i % 2 else -1)
        c += [T([(x, 15, .8), (x, 28, .8)], 'light', flat=11), E(x, 22.6 + dy, 3.4, 2, 'acc' if i % 2 else 'light'), F(x - 2.4, 22 + dy, -40, 4.6, 2.4, 'acc' if i % 2 else 'light')]
    c += [G([(10, 17), (32, 3.6), (54, 17)], 'main')]
    for a, b in ((14.6, 21), (28, 36), (43, 49.6)):
        c += [G([(a, 16.6), (32, 4), (b, 16.6)], 'acc', sep=False)]
    c += [E(x, 17.6, 2.8, 2, 'sec') for x in (12.6, 18, 23.6, 29.2, 34.8, 40.4, 46, 51.4)] + [E(32, 3.4, 2.4, 2.4, 'iris')]
    return p + shift(c, 0, 0)


# ------------------------------------------------------------------ bells of a sunken cathedral
BELL = P('1a0e0c', '5c3410 98602c cc9848 f8d888', '14605c 38a890 98e8cc', '34202c 685060', 'b89048 fff4b8', 'a81c1c ff6040')
BELL_S = P('0c1018', '34404c 5c7080 90a8b4 d0e4e8', '742c78 b860b8 f0b0f0', '201c3c 50487c', '8494a4 f8ffff', '1c6cb0 50d0ff')


def bell(x, y, s, a=0, clap=True, tag=None, swing=0):
    """a bell: (x, y) is its crown, a the angle it hangs in (0: straight down)"""
    r = math.radians(a); c, k = math.cos(r), math.sin(r)
    q = lambda pts: [(x + (u * c - v * k) * s, y + (u * k + v * c) * s) for u, v in pts]
    p = []
    if clap:
        (bx, by), = q([(swing, 13.4)]); p += [E(bx, by, 2 * s, 2 * s, 'sec', tag=tag)]
    p += [G(q([(-1.6, .6), (-1.6, -2.4), (1.6, -2.4), (1.6, .6)]), 'light', tag=tag)]
    p += [B(q([(-3.6, 1), (0, -.4), (3.6, 1), (5, 5), (5.6, 9), (8, 12.4), (0, 13.4), (-8, 12.4), (-5.6, 9), (-5, 5)]), 'main', tag=tag)]
    p += [G(q([(-5.4, 7.4), (5.4, 7.4), (5.7, 9), (-5.7, 9)]), 'acc', sep=False, tag=tag), G(q([(-7.6, 11.2), (7.6, 11.2), (8, 12.8), (-8, 12.8)]), 'light', sep=False, tag=tag)]
    return p


def redeye(x, y, r):
    return [E(x, y, r, r, 'light', tag='face'), E(x - r * .1, y, r * .68, r * .68, 'iris', sep=False, tag='face'), E(x - r * .3, y - r * .3, r * .2, r * .2, 'wh', sep=False, tag='face', flat=15)]


def beldum(f=0):
    # a clapper with one eye
    p = [T([(53, 14, 2.4), (43, 25, 3), (30, 39, 4)], 'main'), E(54.6, 12.4, 5, 5, 'light'), E(54.6, 12.4, 2.4, 2.4, 'sec', sep=False)]
    p += [T([(47.6, 16.6, .9), (51.4, 20.4, .9)], 'acc', sep=False), T([(41, 23, 1), (45.4, 27.4, 1)], 'acc', sep=False)]
    for a in (-60, 0, 60):
        r = math.radians(45 + a); p += [F(53 + math.sin(r) * 3, 13 - math.cos(r) * 3, 45 + a, 9, 4, 'main')]
    p += [E(24, 45, 14, 13.4, 'main'), T([(13, 37, 1.1), (20, 48, 1.3), (32, 55, 1.1)], 'acc', sep=False), T([(16.4, 34, .6), (24, 44, .7), (35, 52, .6)], 'light', sep=False)]
    p += [G([(33, 53), (39, 62), (29, 57.6)], 'light'), G([(12, 53), (9, 62), (18, 58)], 'light')]
    p += redeye(19.6, 44, 6)
    return shift(p, 0, f)


def metang(f=0):
    # two bells for arms
    p = bell(51, 28 - f, 1.35, -26, swing=2 * f) + [T([(44, 27, 2.6), (51, 27 - f, 2.4)], 'main')]
    p += [G([(22, 13), (28, 5), (32, 12)], 'light'), G([(36, 12), (43, 6), (44, 15)], 'light')]
    p += [B([(12, 25), (19, 15), (32, 11), (45, 15), (51, 25), (46, 36), (32, 40), (18, 36)], 'main')]
    p += [G([(29, 12), (34, 12), (33, 39), (30, 39)], 'acc', sep=False)]
    for x, y in ((20, 19), (42, 18), (44, 31), (21, 33)):
        p += [E(x, y, 1.1, 1.1, 'light', sep=False, flat=12)]
    p += redeye(24, 26, 4.4) + redeye(39.6, 25.6, 4.8) + [T([(27, 34, .5), (31.6, 35, .6), (37, 34, .5)], 'dark', sep=False, tag='face', flat=1)]
    p += [T([(16, 30, 2.6), (12, 33 + f, 2.4)], 'main')] + bell(12, 35 + f, 1.35, 12, swing=-2 * f)
    return p


def tower(f, mega):
    p = []
    if mega:
        for i, (x, y) in enumerate(((21, 4), (45, 4), (11, 11), (55, 11), (5, 20), (59, 20), (5, 30), (59, 30))):
            p += bell(x, y + (f if i % 2 else -f), .52, 0, swing=2 * f)
    # far legs
    for x0, x1, x2, w in ((24, 11, 6, 3.4), (42, 55, 59, 3.4)):
        p += [T([(x0, 38, w), (x1, 34, w), (x2, 46, w * .9)], 'main'), G([(x2 - 3.4, 45), (x2 + 3.4, 45), (x2 + 2.4, 53), (x2, 56), (x2 - 2.4, 53)], 'light')]
    # the tower: a big bell under a roof
    p += [G([(24, 15), (33, 4), (43, 15)], 'acc'), T([(33, 5, .8), (33, 1.4, .7)], 'light'), G([(23, 14.6), (44, 14.6), (43, 18), (24, 18)], 'light')]
    p += [B([(24, 19), (33, 16.4), (43, 19), (47, 29), (49, 39), (54, 47), (33, 51), (13, 47), (18, 39), (20, 29)], 'main')]
    p += [G([(20.4, 28), (46.6, 28), (47.2, 31), (19.8, 31)], 'acc', sep=False), G([(13.6, 45), (53, 45), (54, 48), (13, 48)], 'light', sep=False)]
    # the cross of the original, engraved
    p += [T([(22, 25, 1.2), (31, 38, 1.6), (40, 45, 1.2)], 'light', sep=False), T([(43, 24, 1.2), (31, 38, 1.6), (19, 45, 1.2)], 'light', sep=False)]
    p += redeye(24, 36, 3.6) + redeye(38.6, 36, 4)
    p += [G([(27, 42.6), (35.4, 42.6), (33.6, 45), (29, 45)], 'dark', sep=False, tag='face', flat=1), E(32 - 2 * f, 52.6, 4.4, 3.6, 'sec')]
    # near legs
    for x0, x1, x2, w in ((21, 13, 15, 4), (45, 53, 50, 4.2)):
        p += [T([(x0, 45, w), (x1, 46 + (f if x0 < 30 else -f), w), (x2, 54, w * .9)], 'main'), G([(x2 - 4.4, 53), (x2 + 4.4, 53), (x2 + 3.4, 60), (x2, 63), (x2 - 3.4, 60)], 'light'), T([(x2 - 4, 54, .9), (x2 + 4, 54, .9)], 'acc', sep=False)]
    return p


def metagross(f=0):
    return tower(f, False)


def metagross_mega(f=0):
    return tower(f, True)


# ------------------------------------------------------------------ sky whales
SKY = P('080a1c', '18205c 283c8c 4864c0 88a4ec', 'a87c18 ffe068 fffcd0', '54388c a47cdc', 'a8b8e0 f8faff', '1c8ca0 7cf4f8')
SKY_S = P('180814', '4c1840 7c2c60 b05088 e8a0c8', '1c78a0 70dcf8 e0fcff', '8c4c20 e8a060', 'd8b8c8 fff8fc', 'a08010 fff070')


def constellation(pts):
    p = [T([(a[0], a[1], .3), (b[0], b[1], .3)], 'main', sep=False, flat=5) for a, b in zip(pts, pts[1:])]
    for x, y in pts:
        x, y = int(x), int(y)
        p += [S({(x, y): 8, (x - 1, y): 7, (x + 1, y): 7, (x, y - 1): 7, (x, y + 1): 7}, None)]
    return p


def wailmer(f=0):
    p = [F(49, 41, 66, 13, 9, 'main'), F(50, 42, 30, 11, 7, 'sec')]
    p += [E(31, 36, 23, 21, 'main'), B([(8.6, 41), (20, 43), (34, 46), (49, 46), (44, 54), (31, 57), (17, 53)], 'sec', sep=False)]
    for i in range(5):
        p += [T([(13 + i * 7, 44.6 + i * .4, .4), (17 + i * 5.6, 53 + i * .2, .4)], 'main', sep=False)]
    p += constellation(((26, 21), (33, 18), (41, 23), (38, 30), (46, 34)))
    p += [F(39, 47, 128 - 8 * f, 17, 9, 'sec')]
    p += cloud(((16, 55, 5), (24, 58, 6), (33, 58.4, 6), (41, 56.6, 5), (48, 54, 3.4)), 'light')
    p += eyepair(26, 35, 15) + mouth(17, 41) + [T([(30, 15.6, .8), (30, 11, .7), (27, 8 + f, .6)], 'light'), T([(30, 11, .7), (34, 8 - f, .6)], 'light')]
    return shift(p, 0, f)


def wailord(f=0):
    p = [F(56, 28, 28, 15, 9, 'sec'), F(57, 30, 86, 10, 8, 'main')]
    p += [T([(44, 31, 9), (53, 29, 5), (58, 29, 3)], 'main')]
    p += [B([(1.6, 34), (4, 24), (13, 17), (27, 14.6), (41, 18), (51, 25), (53, 32), (46, 40), (33, 46), (17, 47), (6, 43)], 'main')]
    p += [B([(2.4, 38), (12, 38.6), (26, 40), (42, 38), (46, 40), (33, 46), (17, 47), (6, 43)], 'sec', sep=False)]
    for i in range(6):
        p += [T([(7 + i * 6, 40, .4), (10 + i * 5.4, 45.4 - abs(i - 2) * .3, .4)], 'main', sep=False)]
    p += constellation(((17, 21), (24, 18), (31, 22), (29, 29), (38, 32), (44, 26)))
    # fins like sails
    p += [G([(27, 16), (33, 2 + f), (42, 5 + f), (40, 19)], 'sec'), T([(30, 15, .4), (34.6, 4 + f, .4)], 'light', sep=False), T([(35, 16, .4), (38.6, 5 + f, .4)], 'light', sep=False)]
    p += [G([(24, 40), (37, 38), (47, 54 - 2 * f), (36, 57 - 2 * f), (27, 51)], 'sec'), T([(28, 42, .4), (37, 56 - 2 * f, .4)], 'light', sep=False), T([(33, 40, .4), (42.6, 55 - 2 * f, .4)], 'light', sep=False)]
    p += cloud(((8, 50, 4), (15, 53, 5.4), (24, 55, 5.4), (50, 47, 4), (56, 50, 3.6), (44, 49, 3)), 'light')
    p += eyepair(20, 30, 13) + [T([(3, 36.6, .4), (10, 37.4, .5), (17, 37, .4)], 'dark', sep=False, tag='front', flat=1)]
    return shift(p, 0, f)


# ------------------------------------------------------------------ manticores
MANT = P('18060c', '4c0c1c 841c34 bc3c4c f08480', '9c5008 f0a028 ffe890', '34204c 74509c', 'c4ac98 fcf0dc', '1c7c28 90f44c')
MANT_S = P('0a1010', '14383c 24605c 48948c 98d8c8', '8c1c4c e84c88 ffb4d4', '4c3010 a47838', 'b4bcb8 f4fff8', 'a04c08 ffb838')


def mane(x, y, r, a0, a1, n, l, w=4.4):
    return [F(x + math.sin(math.radians(a)) * r, y - math.cos(math.radians(a)) * r, a, l, w, 'acc') for a in [a0 + (a1 - a0) * i / (n - 1) for i in range(n)]]


def claw(x, y, s, a):
    r = math.radians(a); c, k = math.cos(r), math.sin(r)
    q = lambda pts: [(x + (u * c - v * k) * s, y + (u * k + v * c) * s) for u, v in pts]
    return [B(q([(0, -2), (-5, -5), (-10, -3), (-12, .6), (-7, -.4), (-4, 1)]), 'main'), B(q([(0, 2), (-4, 4), (-9, 3.6), (-10.4, 1.6), (-6, 1.4), (-3, 0)]), 'main'), E(x, y, 3.6 * s, 3.4 * s, 'main')]


def chain(pts, mat='main'):
    """a tail of plates"""
    p = []
    for (x0, y0, r0), (x1, y1, r1) in zip(pts, pts[1:]):
        for t in (0, .5):
            p += [E(x0 + (x1 - x0) * t, y0 + (y1 - y0) * t, r0 + (r1 - r0) * t, (r0 + (r1 - r0) * t) * .92, mat)]
    x, y, r = pts[-1]
    return p + [E(x, y, r, r, mat)]


def sting(x, y, a, s):
    return [E(x, y, 3.4 * s, 3.2 * s, 'main'), F(x + math.sin(math.radians(a)) * 2 * s, y - math.cos(math.radians(a)) * 2 * s, a, 10 * s, 4 * s, 'acc')] + [E(x + math.sin(math.radians(a)) * 13 * s, y - math.cos(math.radians(a)) * 13 * s, 1, 1, 'iris', sep=False, flat=14)]


def skorupi(f=0):
    p = chain(((44, 48, 5), (53, 44, 4.4), (57, 34, 4), (54, 24 + f, 3.6), (46, 18 + f, 3.2))) + sting(42, 16.6 + f, 250, 1)
    for x0, x1, x2 in ((36, 44, 48), (44, 52, 56)):
        p += [T([(x0, 50, 1.8), (x1, 47, 1.6), (x2, 61, 1)], 'main')]
    p += [B([(24, 42), (33, 37), (44, 40), (50, 48), (45, 55), (32, 56), (24, 52)], 'main'), T([(37, 38.6, .5), (40, 46, .6), (38, 55, .5)], 'dmain', sep=False)]
    p += [T([(30, 53, 1.8), (35, 55, 1.6), (36, 61.4, 1)], 'main')]
    h = mane(22, 36, 10, -70, 150, 9, 10)
    h += [B([(9, 37), (12, 29), (20, 25), (29, 27), (34, 34), (33, 43), (26, 48), (16, 47), (10.6, 43)], 'main')]
    h += [G([(12, 42), (15, 42), (13, 48.6)], 'light', tag='front'), G([(21, 43), (24.4, 42.6), (23.6, 49)], 'light', tag='front')] + eyepair(22, 33, 11)
    p += shift(h, 0, f)
    return p + [T([(28, 50, 2.2), (22, 55 - f, 2), (17, 55 - f, 1.8)], 'main')] + claw(15, 55 - f, .95, 0)


def drapion(f=0):
    # wings, then two tails
    p = []
    for sd, x0, tip in ((1, 40, ((61, 6 - 2 * f), (63, 20 - f), (58, 30), (50, 33))), (-1, 24, ((9, 5 - 2 * f), (3, 15 - f), (6, 24), (14, 29)))):
        a, b, c, d = tip
        p += [G([(x0, 32), (x0 + sd * 7, 18), a, ((a[0] + b[0]) / 2 - sd * 4, (a[1] + b[1]) / 2 + 2), b, ((b[0] + c[0]) / 2 - sd * 4, (b[1] + c[1]) / 2), c, d], 'sec')]
        p += [T([(x0, 31, 1.4), (x0 + sd * 7, 18, 1.2), (a[0], a[1], .8)], 'main'), T([(x0 + sd * 7, 18, .7), (b[0], b[1], .5)], 'main', sep=False), T([(x0 + sd * 6, 20, .7), (c[0], c[1], .5)], 'main', sep=False)]
    p += chain(((44, 52, 4.4), (54, 50, 4), (58, 40, 3.4), (54, 32 + f, 3))) + sting(51.6, 30 + f, 300, .85)
    p += chain(((42, 55, 4.4), (52, 58, 3.6), (60, 55, 3), (61, 48 - f, 2.6))) + sting(60, 45 - f, 336, .75)
    for x0, x1, x2 in ((38, 47, 50), (26, 18, 14)):
        p += [T([(x0, 50, 2.6), (x1, 50, 2.2), (x2, 61.6, 1.2)], 'main')]
    p += [B([(23, 34), (33, 30), (42, 34), (44, 46), (39, 56), (28, 57), (22, 47)], 'main')]
    for y in (38, 43, 48, 53):
        p += [T([(25, y, .5), (32, y + 1.6, .6), (40, y, .5)], 'light', sep=False, flat=11)]
    p += [T([(30, 54, 2.4), (28, 57, 2), (27, 62, 1.2)], 'main'), T([(37, 54, 2.4), (41, 57, 2), (41, 62, 1.2)], 'main')]
    h = mane(28, 20, 9, -100, 150, 12, 12, 5)
    h += [B([(12, 20), (15, 12), (23, 8.6), (33, 10), (39, 17), (38, 26), (31, 32), (21, 31.6), (14, 27)], 'main')]
    h += [G([(18, 11), (22, 3), (25, 10)], 'light'), G([(29, 10), (35, 3), (35, 12)], 'light')]
    h += [G([(13.6, 25), (17, 25.6), (14, 32.6)], 'light', tag='front'), G([(23, 27), (27, 26.4), (26, 34)], 'light', tag='front')] + eyepair(26, 16, 12)
    p += shift(h, 0, f)
    p += [T([(25, 37, 2.8), (17, 42 + f, 2.4), (13, 40 + f, 2.2)], 'main')] + claw(12, 40 + f, 1, 10)
    return p + [T([(41, 38, 3), (47, 45 - f, 2.6), (42, 48 - f, 2.2)], 'main')] + claw(41, 48 - f, .95, -8)


# ------------------------------------------------------------------ followers
def walk_ghost(k, north, st):
    u = (0, -1, 1)[st % 3]
    p = []
    if k == 'GASTLY':
        p += [G([(13, 24), (19, 24), (16.4, 31)], 'light')]
        for i in range(8):
            a = 2 * math.pi * i / 8
            p += [E(16 + math.cos(a) * 8.6, 15.4 + math.sin(a) * 7.6 + (u if i % 2 else 0), 3.8, 3.6, 'acc' if i in (1, 2, 3) else 'main')]
        p += [E(16, 15.4, 7.4, 7, 'main' if north else 'sec')] + (swirl(16, 15.4, 5, 'acc') if north else [])
        y, w = 13, 5
    elif k == 'HAUNTER':
        for sd in (-1, 1):
            p += [F(16 + sd * 11, 22 + u * sd, sd * a, 5, 2.4, 'acc') for a in (-30, 10, 50)] + [E(16 + sd * 11, 23 + u * sd, 2.6, 2.4, 'acc')]
        p += [B([(11, 18), (21, 18), (20, 26), (17, 30.6), (14, 26)], 'main')]
        p += [F(16 + sd * 5, 10, sd * 40, 9, 6, 'main') for sd in (-1, 1)] + [F(16, 8, 0, 7, 5, 'acc')] + [E(16, 14, 8, 7, 'main')] + (swirl(16, 14, 5, 'acc') if north else [])
        y, w = 12, 6
    else:
        p += [E(16 + sd * 4.6, 29.4 - (st == i + 1), 3.2, 1.7, 'main') for i, sd in enumerate((-1, 1))]
        p += [F(16 + sd * 6, 12, sd * 36, 9, 6, 'main') for sd in (-1, 1)] + [E(16 + sd * 9.4, 22 + u * sd, 2.2, 3.4, 'main') for sd in (-1, 1)]
        p += [E(16, 19.6, 9, 9, 'main')] + (swirl(16, 20, 5.6, 'acc') if north else []) + tophat(16, 11.4, .6, 0)
        y, w = 16, 6.6
    if north:
        return p
    p += grin(16, y + 6, w, 2.4, 5)
    return p + [stamp(9, y, ['KK..', 'KIKK', 'KWIK', '.KK.'], GRIM, 'eye'), stamp(19, y, ['..KK', 'KKIK', 'KIWK', '.KK.'], GRIM, 'eye')]


def walk_bell(k, north, st):
    u = (0, -1, 1)[st % 3]
    if k == 'BELDUM':
        p = [T([(16, 6 + u * .5, 1.8), (16, 16, 2.4)], 'main'), E(16, 5 + u * .5, 3, 3, 'light'), T([(13.6, 11, .7), (18.4, 11, .7)], 'acc', sep=False)]
        p += [F(16, 5 + u * .5, a, 6.4, 3, 'main') for a in (-70, 70, 0)]
        p += [G([(16 + sd * 3, 26), (16 + sd * 7, 25), (16 + sd * 7, 30.6)], 'light') for sd in (-1, 1)]
        p += [E(16, 21, 7.6, 7, 'main'), T([(9.4, 24, .8), (16, 26, .9), (22.6, 24, .8)], 'acc', sep=False)]
        return p + ([] if north else redeye(16, 20, 3.8))
    if k == 'METANG':
        p = []
        for sd in (-1, 1):
            p += [T([(16 + sd * 6, 14, 1.6), (16 + sd * 10.6, 15 + u * sd, 1.5)], 'main')] + bell(16 + sd * 10.4, 17 + u * sd, .68, 0, swing=sd * u)
        p += [G([(16 + sd * 2, 8), (16 + sd * 5, 3), (16 + sd * 7, 10)], 'light') for sd in (-1, 1)]
        p += [E(16, 13.6, 8.4, 7, 'main'), G([(14.6, 7), (17.4, 7), (17.4, 20), (14.6, 20)], 'acc', sep=False)]
        return p + ([] if north else redeye(12, 13.4, 2.6) + redeye(20, 13.4, 2.6))
    p = [T([(16 + sd * 6, 20, 2), (16 + sd * 11, 18, 2), (16 + sd * 12.4, 25, 1.7)], 'main') for sd in (-1, 1)] + [G([(16 + sd * 12.4 - 1.8, 24), (16 + sd * 12.4 + 1.8, 24), (16 + sd * 12.4, 29 - (st == i + 1))], 'light') for i, sd in enumerate((-1, 1))]
    p += [G([(11, 6), (16, .8), (21, 6)], 'acc'), G([(10.6, 6), (21.4, 6), (21, 8), (11, 8)], 'light')]
    p += [B([(11.4, 8), (16, 7), (20.6, 8), (22.6, 15), (24, 20), (26, 24), (16, 26), (6, 24), (8, 20), (9.4, 15)], 'main'), G([(9.6, 13), (22.4, 13), (22.8, 14.8), (9.2, 14.8)], 'acc', sep=False), T([(6.6, 23.4, .8), (16, 25, .8), (25.4, 23.4, .8)], 'light', sep=False)]
    p += [E(16, 27, 2.4, 2, 'sec')] + [T([(16 + sd * 7, 24, 1.8), (16 + sd * 7.6, 28, 1.5)], 'main') for sd in (-1, 1)] + [G([(16 + sd * 7.6 - 2, 27), (16 + sd * 7.6 + 2, 27), (16 + sd * 7.6, 31.4 - (st == i + 1))], 'light') for i, sd in enumerate((1, -1))]
    return p + ([] if north else redeye(12.4, 18.4, 2.3) + redeye(19.6, 18.4, 2.3))


def walk_whale(k, north, st):
    u = (0, -1, 1)[st % 3]
    big = k == 'WAILORD'
    w, h, cy = (10.4, 9, 16) if big else (9, 8.6, 17)
    p = [F(16 + sd * w * .8, cy + 3, sd * (112 + 9 * u), 9 if big else 7, 5, 'sec') for sd in (-1, 1)]
    if big and not north:
        p += [G([(13, cy - h + 2), (16, cy - h - 6), (19, cy - h + 2)], 'sec')]
    p += [E(16, cy, w, h, 'main')]
    if north:
        p += constellation(((11, int(cy) - 3), (16, int(cy) - 5), (20, int(cy) - 1), (15, int(cy) + 2)))
        p += [F(16, cy + 6, 180 + sd * 58, 7, 4, 'sec') for sd in (-1, 1)] + ([G([(14, cy - 3), (16, cy - h - 5), (18, cy - 3)], 'sec')] if big else [])
    else:
        p += [B([(16 - w * .8, cy + 2), (16, cy + 3), (16 + w * .8, cy + 2), (16 + w * .5, cy + h * .86), (16, cy + h), (16 - w * .5, cy + h * .86)], 'sec', sep=False)]
        p += constellation(((12, int(cy) - 5), (16, int(cy) - 6), (20, int(cy) - 4)))
    p += cloud(((9, 26, 3), (14, 28 + u * .4, 3.4), (19, 28 - u * .4, 3.4), (23.6, 26, 2.8)), 'light')
    if north:
        return p
    y = int(cy)
    return p + [stamp(8, y - 1, ['KKK', 'KWI', 'KII'], K, 'eye'), stamp(21, y - 1, ['KKK', 'IWK', 'IIK'], K, 'eye'), S({(x, y + 3): 1 for x in range(12, 20)}, 'eye')]


def walk_mant(k, north, st):
    u = (0, -1, 1)[st % 3]
    big = k == 'DRAPION'
    p = []
    wings = []
    if big:
        for sd in (-1, 1):
            wings += [G([(16 + sd * 4, 18), (16 + sd * 9, 8), (16 + sd * 14.6, 4 + u), (16 + sd * 14, 11 + u), (16 + sd * 11.6, 13), (16 + sd * 11, 18)], 'sec'), T([(16 + sd * 4, 18, .9), (16 + sd * 9, 8, .8), (16 + sd * 14.4, 4.4 + u, .6)], 'main')]
    tails = []
    for sd in ((-1, 1) if big else (1,)):
        x = 16 + sd * (7.6 if big else 6)
        tails += chain(((16 + sd * 3, 25, 2.2), (x + sd * 2, 22, 2), (x + sd * 2.6, 15, 1.8))) + [F(x + sd * 2.4, 13.6, -sd * 40, 6, 2.8, 'acc')]
    p += [] if north else wings + tails
    for i, sd in enumerate((-1, 1)):
        for j in (0, 1):
            p += [T([(16 + sd * 3, 24 + j, 1.1), (16 + sd * (7 + j), 23.4 + j * 2, 1), (16 + sd * (8 - j * 2), 30.4 - (st == i + 1), .8)], 'main')]
    p += [E(16, 24, 5, 4.4, 'main')]
    cy = 14.6 if big else 17
    p += mane(16, cy, 4.6, -120, 120, 9, 7.6, 3.6) + [E(16, cy, 6, 5.6, 'main')]
    if north:
        return p + mane(16, cy, 1, -150, 150, 6, 6, 3.4) + wings + [T([(16, 25, 1.8), (17 + u, 20, 1.5)], 'main'), F(17 + u, 19, 14, 5, 2.4, 'acc')]
    p += [E(16 + sd * 7, 25.4 + u * sd * .5, 2.8, 2.2, 'main') for sd in (-1, 1)]
    if big:
        p += [G([(16 + sd * 1.4, cy - 4), (16 + sd * 4, cy - 9), (16 + sd * 4.6, cy - 3)], 'light') for sd in (-1, 1)]
    y = int(cy)
    p += [G([(16 + sd * 2 - 1, y + 3.4), (16 + sd * 2 + 1, y + 3.4), (16 + sd * 2, y + 6.4)], 'light', tag='front') for sd in (-1, 1)]
    return p + [stamp(11, y - 1, ['KKK', 'KWI', 'KIi'], K, 'eye'), stamp(18, y - 1, ['KKK', 'IWK', 'iIK'], K, 'eye')]


def chibi(key, north, st):
    k = key.replace('_ETERNIA', '')
    return (walk_ghost if k in ('GASTLY', 'HAUNTER', 'GENGAR') else walk_bell if k in ('BELDUM', 'METANG', 'METAGROSS') else walk_whale if k in ('WAILMER', 'WAILORD') else walk_mant)(k, north, st)


FORMS = {}
for k_, fn_, a_, b_ in (('GASTLY', gastly, CANDY, CANDY_S), ('HAUNTER', haunter, CANDY, CANDY_S), ('GENGAR', gengar, CANDY, CANDY_S), ('BELDUM', beldum, BELL, BELL_S), ('METANG', metang, BELL, BELL_S),
                        ('METAGROSS', metagross, BELL, BELL_S), ('WAILMER', wailmer, SKY, SKY_S), ('WAILORD', wailord, SKY, SKY_S), ('SKORUPI', skorupi, MANT, MANT_S), ('DRAPION', drapion, MANT, MANT_S)):
    FORMS[k_ + '_ETERNIA'] = (fn_, a_, b_, MATS)
FORMS['GENGAR_ETERNIA_MEGA'] = (gengar_mega, CANDY, CANDY_S, MATS)
FORMS['METAGROSS_ETERNIA_MEGA'] = (metagross_mega, BELL, BELL_S, MATS)
HEIGHT = {'GASTLY_ETERNIA': 27, 'HAUNTER_ETERNIA': 28, 'GENGAR_ETERNIA': 30, 'BELDUM_ETERNIA': 27, 'METANG_ETERNIA': 27, 'METAGROSS_ETERNIA': 31, 'WAILMER_ETERNIA': 26, 'WAILORD_ETERNIA': 30, 'SKORUPI_ETERNIA': 26, 'DRAPION_ETERNIA': 31}
