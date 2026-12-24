"""Forms of Eternia, part 2: desert serpents (Snivy), drum apes (Chimchar) and hot spring walruses (Spheal)."""
from pix import *
from art_eon import P
from art_walk import C, legs, eyes
from art_forms1 import K, MATS, GR, eyepair, mouth, lobes, feet, smile

# ------------------------------------------------------------------ desert serpents
NILE = P('1a1008', '7c5018 b88430 e4b850 fce890', '0c6470 24b0ac 98f0dc', '1c2c74 3c5cc0', 'c8a884 fff4d8', '8c1c1c f05038')
NILE_S = P('140c18', '3c3448 645878 9890ac d0c8dc', '8c6408 e8b020 fff098', '6c1424 c03448', 'a8a0b4 f4f0f8', '106c60 40e0b0')


def eyemark(x, y, r):
    """the eye pattern of the hood"""
    return [E(x, y, r, r * 1.15, 'acc', sep=False), E(x, y, r * .62, r * .7, 'sec', sep=False), E(x, y, r * .26, r * .3, 'light', sep=False, flat=12)]


def lotus(x, y, a, s):
    """tail tip: an open lotus"""
    p = [F(x, y, a + d, 11 * s, 5 * s, 'sec') for d in (-62, 62)] + [F(x, y, a + d, 12.4 * s, 5 * s, 'acc') for d in (-31, 31)]
    return p + [F(x, y, a, 13.6 * s, 5.4 * s, 'light'), E(x, y, 2.2 * s, 2 * s, 'sec')]


def uraeus(x, y, s=1.0):
    """the little snake on the headband"""
    return [T([(x, y, 1.1 * s), (x - 1.4 * s, y - 3 * s, 1.2 * s), (x - .4 * s, y - 5.6 * s, 1 * s), (x - 2.4 * s, y - 6.6 * s, .8 * s)], 'light'), E(x - .8 * s, y - 2.6 * s, .8, .8, 'iris', sep=False, flat=14)]


def snivy(f=0):
    p = [T([(35, 52, 3), (43, 57, 2.4), (50, 54, 2), (52, 46 + f, 1.6)], 'main')] + lotus(52, 46 + f, 14, 1.05)
    p += [T([(28, 50, 2.6), (26, 56, 2.2), (25, 60, 2)], 'main'), T([(35, 50, 2.8), (36, 56, 2.4), (36, 60, 2.2)], 'main'), E(23.6, 61, 3.4, 1.9, 'main'), E(35, 61.2, 3.6, 2, 'main')]
    p += [T([(27, 41, 1.5), (20, 45, 1.3), (17, 42 - f, 1.2)], 'main')]
    p += [B([(27, 35), (35, 35), (39, 44), (38, 52), (32, 55.6), (26, 53), (24.4, 45)], 'main'), B([(26, 38), (31, 37), (32.6, 45), (31, 53.6), (27, 52.4), (25, 45)], 'light', sep=False)]
    p += [T([(35, 41, 1.7), (41, 46, 1.5), (39, 50 - f, 1.3)], 'main')]
    # collar: a small hood that is only starting to open
    p += [F(33, 36, 104, 16, 9, 'acc'), F(28, 36, -106, 13, 8, 'acc'), F(33, 36, 104, 11, 4, 'sec', sep=False), F(28, 36, -106, 9, 3.6, 'sec', sep=False), T([(25, 36.4, 1.2), (30, 38, 1.4), (36, 36.2, 1.2)], 'light')]
    h = [B([(9.4, 27), (12, 21.4), (18, 16), (26, 11.6), (35, 12), (41.6, 17.6), (42.6, 25), (39, 31.6), (31, 35), (20, 34.4), (12, 32)], 'main')]
    h += [B([(10, 28.6), (17, 28.4), (27, 30.6), (33, 33.6), (28, 35), (19, 34.2), (12, 32)], 'light', sep=False, tag='front')]
    h += [G([(15, 18.4), (22, 13), (30, 10.8), (38, 13.8), (40.4, 17.8), (31, 15), (22, 17.6), (15.6, 21.4)], 'sec'), T([(15.6, 21, .7), (22, 17.4, .8), (31, 14.8, .8), (40.6, 18, .7)], 'light', sep=False)]
    h += uraeus(20.4, 15.4, 1.05) + eyepair(26, 20, 10)
    h += [T([(29, 26.6, .5), (33, 27.4, .6), (36, 30, .5)], 'acc', sep=False, tag='front', flat=7)] + mouth(14, 29)
    return p + shift(h, 0, f)


def servine(f=0):
    p = [T([(31, 50, 4), (38, 57, 3.6), (47, 59, 2.8), (54, 54, 2.2), (55.6, 46 + f, 1.7)], 'main')] + lotus(55.4, 46 + f, 6, 1.05)
    p += [T([(26, 53, 2.4), (23, 58, 2.1), (22, 61, 1.8)], 'main'), T([(34, 54, 2.6), (35, 58, 2.3), (34, 61, 2)], 'main'), E(20.6, 61.6, 3.4, 1.7, 'main'), E(33, 61.8, 3.6, 1.7, 'main')]
    # the hood
    p += [B([(32, 18), (42, 20), (49.6, 28), (48.6, 37), (40, 43), (31, 45), (23, 42), (16, 36), (16.4, 27), (22, 20)], 'main'), B([(33, 21), (41, 23), (46.4, 29), (45.4, 35.4), (39, 40), (31, 42), (24, 39.4), (18.8, 35), (19, 28.6), (24, 22.6)], 'sec', sep=False)]
    p += eyemark(42, 32, 3.6) + eyemark(21.4, 33, 2.4)
    p += [T([(30, 28, 3.8), (30.4, 38, 4.2), (29, 47, 4.8), (31, 53, 4.6)], 'main'), T([(28, 32, 2), (28.2, 40, 2.5), (26.6, 48, 2.8), (28.6, 54, 2.4)], 'light', sep=False)]
    p += [T([(26, 44, 1.3), (19, 48, 1.1), (15, 45 - f, 1)], 'main'), T([(34, 44, 1.5), (40, 49, 1.3), (37, 53 - f, 1.1)], 'main'), T([(24.8, 42.6, 1.1), (30, 44, 1.3), (35.4, 42, 1.1)], 'acc')]
    h = [B([(9, 23.4), (12, 18), (18, 13), (26, 9), (34, 10), (39, 15), (39, 22), (35, 28), (27, 30.6), (18, 30), (11, 28)], 'main')]
    h += [B([(9.6, 25), (17, 25), (26, 27.2), (30, 29.6), (25, 30.6), (17, 29.8), (11, 28)], 'light', sep=False, tag='front')]
    h += [G([(15, 15.6), (21, 9), (30, 6.8), (38, 10.6), (43, 18), (39.6, 20), (35, 14), (27, 12), (20, 14.6), (15.4, 18.4)], 'sec'), T([(15.4, 18, .7), (20, 14.4, .8), (28, 11.8, .8), (35, 13.8, .8), (39.4, 19.6, .6)], 'light', sep=False)]
    h += uraeus(19.6, 12.4, 1.1) + eyepair(24, 17, 9)
    h += [T([(27, 23, .5), (31, 23.8, .6), (34, 26.6, .5)], 'acc', sep=False, tag='front', flat=7)] + mouth(13, 25)
    return p + shift(h, 0, f)


def band(x0, y0, x1, y1, w=1.1):
    return [T([(x0, y0, w), ((x0 + x1) / 2 + (y0 - y1) * .12, (y0 + y1) / 2 + (x1 - x0) * .12, w), (x1, y1, w)], 'acc', sep=False)]


def serperior(f=0):
    # coils
    p = [T([(18, 57, 3), (10, 57, 2.4), (5.4, 52, 1.8), (6, 46 + f, 1.4)], 'main')] + lotus(6, 46 + f, -4, .8)
    p += [T([(33, 49, 4.6), (44, 46, 5), (54, 49, 5), (57, 54, 4.4), (50, 58, 4.6)], 'main')]
    p += [T([(52, 57.6, 4.4), (42, 59, 4.8), (30, 59, 4.6), (18, 57, 3.6), (14, 53, 3), (20, 48.6, 3.6), (30, 48.6, 4.6)], 'main')]
    p += [T([(48, 60.6, 1.3), (40, 61.4, 1.5), (30, 61.4, 1.5), (20, 59.4, 1.2)], 'light', sep=False)]
    p += band(38, 54.6, 38.6, 63) + band(25, 54.4, 24, 62.4) + band(48, 42, 49.6, 50.4)
    # hood
    p += [B([(33, 10), (44, 12), (53, 20), (55.6, 30), (50, 39), (40, 46), (32, 48), (24, 45), (15, 38), (11, 29), (14, 20), (22, 12)], 'main'), B([(33, 13), (43, 15), (50, 22), (52, 30), (47, 37), (39, 43), (32, 45), (25, 42), (17.6, 36), (14, 29), (16.6, 22), (23, 15)], 'sec', sep=False)]
    for a, b, c, d in ((45, 38, 52, 27), (40, 42, 50, 34), (20, 38, 14.4, 28), (25, 42, 17, 34)):
        p += [T([(a, b, .5), (c, d, .5)], 'light', sep=False, flat=11)]
    p += eyemark(45, 25, 4.8) + eyemark(18.4, 26, 3.4)
    # neck
    p += [T([(31, 20, 4), (31.6, 31, 4.6), (31, 41, 5.2), (32, 49, 5)], 'main'), T([(29.4, 22, 2.4), (29.6, 32, 3), (29, 42, 3.4), (30, 50, 3)], 'light', sep=False)]
    for y in (28, 33, 38, 43):
        p += [T([(26.8, y, .4), (32, y + .6, .4)], 'light', sep=False, flat=11)]
    p += [T([(26, 34, 1.3), (31, 36, 1.7), (37, 33.6, 1.3)], 'acc'), G([(29, 36), (33, 36), (31, 41)], 'iris')]
    h = [B([(8.6, 19), (12, 14), (18, 9.6), (26, 7), (34, 8), (38.4, 13), (38, 19), (33.6, 24.4), (26, 26.4), (17, 25.6), (10, 23.6)], 'main')]
    h += [B([(9, 20.6), (17, 20.8), (25, 23), (29, 25.4), (24, 26.4), (16, 25.4), (10, 23.6)], 'light', sep=False, tag='front')]
    # tall crown with a sun disc
    h += [G([(20, 9), (18.6, 1.6), (25, 4.4), (30, .6), (33, 5), (40.4, 3.6), (36.4, 11.6), (28, 8.6)], 'sec'), T([(17.4, 11.6, .8), (24, 8.4, 1), (31, 8.6, 1), (38, 13, .8)], 'light'), E(27.6, 5.4, 1.9, 1.9, 'iris')]
    h += eyepair(23, 13, 9) + [T([(26, 18.8, .5), (30, 19.6, .6), (34, 22.6, .5)], 'acc', sep=False, tag='front', flat=7)] + mouth(12, 21)
    return p + shift(h, 0, f)


# ------------------------------------------------------------------ drum apes
DRUM = P('0e0c20', '232660 3c4298 6470cc a0b0f0', '8c1c1c dc4830 ff9c70', '74441c d89c50', 'c8a48c fae6d0', '0c8c84 68f4d8')
DRUM_S = P('1c0c10', '6c2818 a84c28 dc8040 ffc080', '14507c 2c90c8 90d8f8', '343440 8c90a4', 'b8a898 f8ecdc', '8c1c70 ff74c0')


def taiko(x, y, rx, ry, mark=True):
    p = [E(x, y, rx, ry, 'acc'), E(x, y, rx * .76, ry * .78, 'light')]
    n = 8
    for i in range(n):
        a = 2 * math.pi * (i + .5) / n
        p += [E(x + math.cos(a) * rx * .88, y + math.sin(a) * ry * .88, .6, .6, 'sec', sep=False, flat=10)]
    if mark:
        p += [T([(x + math.cos(math.radians(a)) * rx * .36, y + math.sin(math.radians(a)) * ry * .36, .3 + a / 420) for a in range(0, 330, 40)], 'main', sep=False)]
    return p


def mallet(x, y, r):
    return [E(x, y, r, r, 'sec'), E(x, y, r * .55, r * .55, 'acc', sep=False)]


def wave(x, y, r, a0, a1, w=.9, mat='glow'):
    """a sound wave: an arc around (x, y)"""
    n = 9
    return [T([(x + math.sin(math.radians(a0 + (a1 - a0) * i / n)) * r, y - math.cos(math.radians(a0 + (a1 - a0) * i / n)) * r, .25 + w * math.sin(math.pi * i / n)) for i in range(n + 1)], mat)]


def apehead(x, y, s, f):
    q = lambda pts: [(x + a * s, y + b * s) for a, b in pts]
    h = [E(x + 12.6 * s, y + .6 * s, 4.6 * s, 5 * s, 'main'), E(x + 12.8 * s, y + .8 * s, 2.7 * s, 3.1 * s, 'light', sep=False), E(x - 13 * s, y + 1.6 * s, 3 * s, 4 * s, 'main')]
    h += [B(q([(-12, 0), (-10, -7), (-3, -10.6), (6, -9.6), (11.6, -3), (11, 5), (5, 10), (-4, 10.6), (-10, 7)]), 'main')]
    h += [B(q([(-11.6, 2), (-9.6, -4), (-5, -4.6), (-1.6, -2), (3, -4.4), (7.4, -1), (7, 5), (2, 9.6), (-5, 10), (-10, 7)]), 'light', tag='front')]
    return h


def chimchar(f=0):
    p = [T([(38, 52, 2.2), (48, 55, 2), (55, 48, 1.7), (54, 38 - f, 1.4), (49, 32 - 2 * f, 1.2)], 'main')] + mallet(48, 29.6 - 2 * f, 4.4)
    p += taiko(41, 42, 9.4, 10)
    p += [T([(29, 52, 2.8), (25, 57, 2.4), (25, 60, 2.2)], 'main'), T([(36, 52, 3), (39, 57, 2.6), (38, 60, 2.4)], 'main'), E(22.6, 61, 4, 1.9, 'light'), E(36.4, 61.2, 4.2, 1.9, 'light')]
    p += [T([(27, 41, 2.1), (19, 43, 1.8), (14.6, 38 + 2 * f, 1.7)], 'main'), E(13.6, 36.6 + 2 * f, 2.6, 2.5, 'light')]
    p += [B([(26, 38), (35, 37.6), (39.6, 45), (38, 53), (31, 56), (25, 53), (23.6, 45)], 'main'), B([(24.6, 42), (30, 41), (32.6, 47), (30, 54), (26, 52.6)], 'light', sep=False, tag='front')]
    p += [T([(26, 39.6, 1), (32, 46, 1.1), (39, 50, 1)], 'sec')]
    p += [T([(36, 42, 2.3), (43, 48, 2), (40, 53 - 2 * f, 1.8)], 'main'), E(39, 54.4 - 2 * f, 2.7, 2.5, 'light')]
    h = apehead(27, 26, 1.06, f) + [F(29, 17, a, l, 5, 'main') for a, l in ((-34, 9), (30, 11), (-4, 13))] + [F(29, 16.4, -4, 8, 2.2, 'glow', sep=False)]
    h += eyepair(27, 22, 10) + mouth(20, 32)
    return p + shift(h, 0, f)


def monferno(f=0):
    p = [T([(41, 48, 2.2), (50, 52, 2), (58, 45, 1.7), (58, 33 - f, 1.4), (53, 25 - 2 * f, 1.2)], 'main')] + mallet(51.6, 22 - 2 * f, 4.8)
    p += taiko(44, 36, 10, 10.6)
    p += [T([(36, 48, 4), (44, 53, 3.2), (42, 59, 2.4)], 'main'), E(40, 61, 4.8, 1.9, 'light'), T([(29, 48, 3.4), (22, 52, 2.8), (21, 58, 2.2)], 'main'), E(18.6, 60.6, 4.4, 1.9, 'light')]
    p += [T([(28, 34, 2.6), (18, 36, 2.2), (11, 29 + 2 * f, 2)], 'main'), E(9.6, 27 + 2 * f, 3, 2.9, 'light'), T([(15, 33.4 + f, 1.4), (12.4, 30.4 + 2 * f, 1.4)], 'acc', sep=False)]
    p += [B([(26, 31), (36, 30), (41.4, 37), (40, 46), (34, 51.6), (27, 50), (24, 42)], 'main'), B([(25, 35), (31, 34), (34, 41), (31, 49), (27, 48)], 'light', sep=False, tag='front')]
    p += [T([(26, 32, 1), (33, 40, 1.2), (40.6, 45, 1.1)], 'sec')]
    p += [T([(38, 35, 2.8), (46, 43, 2.4), (41, 49 - 2 * f, 2.1)], 'main'), E(39, 50.6 - 2 * f, 3.1, 2.9, 'light'), T([(45, 46 - f, 1.5), (42.6, 48.4 - 2 * f, 1.5)], 'acc', sep=False)]
    h = [F(34, 16, a, l, 6, 'main') for a, l in ((92, 14), (64, 16), (36, 17), (8, 15), (-20, 11))] + [F(34, 16, a, l, 2.4, 'glow', sep=False) for a, l in ((64, 12), (36, 13), (8, 11))]
    h += apehead(26, 19, 1.0, f) + [T([(17, 12.6, 1), (25, 11, 1.2), (34, 12.6, 1)], 'acc'), E(23, 11.4, 1.6, 1.6, 'glow')]
    h += eyepair(26, 15, 9) + mouth(20, 25)
    return p + shift(h, 0, f)


def infernape(f=0):
    # the ring of drums
    p = [T([(38 + math.cos(math.radians(a)) * 20, 28 + math.sin(math.radians(a)) * 20, 1.3) for a in range(-200, 41, 20)], 'sec')]
    for a in (-172, -128, -84, -40, 4):
        x, y = 38 + math.cos(math.radians(a)) * 19, 28 + math.sin(math.radians(a)) * 20 + (f if a % 8 == 4 else 0)
        p += [E(x, y, 6, 6, 'acc'), E(x, y, 3.4, 3.4, 'light', sep=False), E(x, y, 1.3, 1.3, 'main', sep=False)]
    p += [T([(40, 46, 2), (50, 52, 1.8), (58, 56, 1.5), (61, 50 - f, 1.2)], 'main')] + mallet(60.4, 47 - f, 3)
    p += [T([(36, 45, 4.2), (45, 50, 3.4), (45, 58, 2.4)], 'main'), E(43, 61, 5, 2, 'light'), T([(29, 45, 3.8), (20, 48, 3), (18.4, 57, 2.2)], 'main'), E(16, 60.6, 4.8, 2, 'light')]
    p += [T([(43, 54.4, 2.6), (47.4, 55, 2.4)], 'acc'), T([(17, 53, 2.4), (21, 53.6, 2.4)], 'acc')]
    p += [T([(28, 31, 3), (18, 35, 2.6), (9, 30 + 2 * f, 2.2)], 'main'), T([(13.6, 33 + 1.4 * f, 2.8), (11, 31.2 + 2 * f, 2.6)], 'acc'), E(7.4, 28.4 + 2 * f, 3.4, 3.3, 'light')]
    p += [B([(24, 29), (36, 27.6), (42.6, 33), (40, 42), (35, 48), (28, 48), (23.6, 39)], 'main'), B([(24, 32), (31, 31), (35, 36), (32, 45), (28, 46), (25, 39)], 'light', sep=False, tag='front')]
    p += [T([(25, 44, 1.5), (31, 47, 1.8), (39, 44, 1.5)], 'acc'), F(30, 47, 192, 9, 4, 'acc'), T([(26, 35.6, .5), (30, 36.6, .6), (34, 35.4, .5)], 'light', sep=False, flat=11)]
    p += [T([(39, 32, 3.2), (48, 38, 2.8), (45, 46 - 2 * f, 2.4)], 'main'), T([(47.6, 41 - f, 2.8), (46.6, 43.6 - 2 * f, 2.6)], 'acc'), E(43.6, 48.4 - 2 * f, 3.5, 3.3, 'light')]
    # a mane of sound waves
    h = [B([(18, 15), (20, 7), (28, 3), (38, 5), (44, 12), (45, 22), (40, 30), (34, 28), (30, 16)], 'main')]
    for i, r in enumerate((11, 14, 17)):
        h += wave(28, 18, r, 6 - i * 10, 120 + i * 4, 1)
    h += apehead(26, 17.4, .94, f) + [T([(17, 11, 1.1), (25, 9.4, 1.4), (34, 11.4, 1.1)], 'light'), E(23, 10, 1.8, 1.8, 'glow')]
    h += [F(25, 7.4, a, l, 4, 'main') for a, l in ((-40, 8), (-12, 9))]
    h += eyepair(25, 14, 9) + mouth(19, 23)
    return p + shift(h, 0, f)


# ------------------------------------------------------------------ hot spring walruses
BATH = P('28101c', '94405c d07088 f4a4b0 ffd8d8', '1c5898 48a0e0 b4e4ff', '1c1a30 645c88', 'b8c8d4 fafeff', '3c1c2c 84485c')
BATH_S = P('10201c', '2c7064 50a890 90d8b8 d0f8e0', 'a84818 f09040 ffd8a0', '4c1c28 b05868', 'c8c0b0 fffcf0', '183c34 387c6c')


def steam(x, y, s=1.0, f=0):
    return [T([(x, y, .9 * s), (x + 2.2 * s, y - 3.4 * s, 1.9 * s), (x - 1 * s + f, y - 7 * s, 1.8 * s), (x + 1.6 * s + f, y - 11 * s, .7 * s)], 'light')]


def towel(x, y, w, h):
    """a folded towel lying on the head"""
    p = [B([(x - w, y + h * .4), (x - w * .9, y - h * .6), (x, y - h), (x + w * .9, y - h * .5), (x + w, y + h * .5), (x, y + h * .2)], 'light')]
    for d in (-.56, .56):
        p += [T([(x + w * d - .4, y - h * .78 + abs(d) * h * .2, .8), (x + w * d, y + h * .2, .8)], 'acc', sep=False)]
    return p


def spheal(f=0):
    p = steam(46, 18, 1, f) + steam(14, 20, .8, -f)
    p += [F(50, 53, 116, 13, 8, 'main'), F(50, 52, 72, 11, 7, 'main')]
    p += [E(32, 40, 21, 20.4, 'main'), B([(13, 44), (22, 40), (33, 44), (38, 53), (32, 60), (22, 58), (15, 52)], 'light', sep=False)]
    p += [E(44, 34, 2, 1.7, 'dmain', sep=False), E(48, 40, 1.4, 1.2, 'dmain', sep=False), E(42, 41, 1.2, 1, 'dmain', sep=False)]
    p += [F(40, 50, 146, 14, 8, 'main'), F(18, 54, 214, 10, 6.4, 'main')]
    h = [E(21, 40.6, 7.2, 5, 'light', sep=False, tag='front'), E(20, 37, 2.2, 1.5, 'sec', tag='front')]
    h += [G([(16.6, 43.6), (19, 43.8), (17.6, 47)], 'sec', tag='front'), G([(23.4, 43.8), (26, 43.4), (25, 47.2)], 'sec', tag='front')]
    h += towel(30, 20.4, 13, 5) + eyepair(28, 31, 14) + [E(34, 40, 2.6, 1.7, 'acc', sep=False, tag='front', flat=5)]
    return p + shift(h, 0, f)


def sealeo(f=0):
    p = steam(53, 26, 1, f) + steam(10, 16, .8, -f)
    p += [F(52, 55, 74, 12, 7, 'main'), F(51, 57, 104, 13, 7, 'main')]
    p += [B([(16, 34), (24, 26), (36, 25), (46, 34), (54, 48), (53, 58), (42, 61.6), (24, 61.6), (15, 54), (12.6, 44)], 'main'), B([(14, 42), (22, 40), (30, 46), (32, 56), (27, 61.4), (20, 60), (14, 52)], 'light', sep=False)]
    for x, y, r in ((42, 38, 2), (47, 45, 1.6), (39, 45, 1.3), (45, 52, 1.8)):
        p += [E(x, y, r, r * .85, 'dmain', sep=False)]
    p += [F(36, 50, 150, 16, 9, 'main'), F(15, 52, 216, 11, 7, 'main')]
    h = [B([(10, 26), (12.6, 17), (20, 11.6), (30, 11.6), (37, 17), (39, 27), (35, 36), (25, 40), (15, 37.6)], 'main')]
    h += [E(19.4, 29, 9, 6, 'light', tag='front'), E(17.6, 24.8, 2.8, 1.9, 'sec', tag='front')]
    h += [F(14, 33, 184, 10, 3.6, 'sec', tag='front'), F(24.6, 33, 172, 11, 4, 'sec', tag='front')]
    for x, y in ((14, 29), (17, 30.6), (22, 30.4), (25, 28.6)):
        h += [S({(x, int(y)): 1}, 'eye')]
    h += towel(25.6, 11, 12, 4.6) + [F(37, 13, 160, 11, 5, 'light'), T([(37.6, 18.4, .9), (40, 19.4, .9)], 'acc', sep=False)]
    h += eyepair(26, 19, 13)
    return p + shift(h, 0, f)


def walrein(f=0):
    p = steam(56, 22, 1.1, f) + steam(50, 14, .9, -f)
    p += [F(54, 55, 68, 11, 8, 'main'), F(53, 58, 100, 12, 8, 'main')]
    p += [B([(14, 34), (22, 24), (36, 22), (48, 30), (57, 46), (56, 58), (44, 62), (22, 62), (12, 56), (10, 44)], 'main')]
    for x, y, r in ((45, 34, 2.2), (51, 42, 2), (43, 43, 1.6), (50, 51, 2.2), (42, 52, 1.5)):
        p += [E(x, y, r, r * .85, 'dmain', sep=False)]
    p += [F(39, 48, 152, 17, 11, 'main'), F(13, 52, 214, 12, 8, 'main')]
    # beard and mane of steam
    p += [E(x, y + (f if i % 2 else 0), r, r * .92, 'light') for i, (x, y, r) in enumerate(((37, 24, 5.4), (39, 32, 5.6), (36, 40, 5.4), (29, 46, 5.6), (20, 47, 5.2), (12, 42, 5), (8.6, 34, 4.4)))]
    h = [B([(8.6, 24), (11, 15), (18, 9.6), (29, 9), (36.6, 14.6), (38.4, 25), (34, 34), (24, 38), (14, 36)], 'main')]
    h += [E(x, y, r, r * .9, 'light', tag='front') for x, y, r in ((9.6, 32, 4), (31, 34, 5), (15, 37, 4.6), (24, 38, 5))]
    # obsidian tusks
    h += [G([(11, 30), (15.4, 30), (15, 42), (11.4, 53), (10, 42)], 'sec', tag='front'), G([(23, 30), (28, 29.6), (29, 42), (25.6, 54.6), (23.4, 42)], 'sec', tag='front'), T([(12.4, 32, .4), (12, 44, .3)], 'light', sep=False, tag='front', flat=11), T([(24.8, 32, .4), (25, 45, .3)], 'light', sep=False, tag='front', flat=11)]
    h += [E(18.6, 28, 9.6, 5.8, 'light', tag='front'), E(16.6, 23.6, 3, 2, 'sec', tag='front')]
    h += [S({(x, y): 1 for x, y in ((12, 28), (15, 30), (21, 30), (25, 28))}, 'eye')]
    h += towel(24.6, 8.6, 13, 5) + [F(37, 11, 164, 13, 6, 'light'), T([(37.4, 18, 1), (41, 19, 1)], 'acc', sep=False)]
    h += eyepair(26, 18, 13) + [T([(25, 16, .7), (29, 15, .9), (33, 16.4, .7)], 'light', sep=False, tag='front', flat=12)]
    return p + shift(h, 0, f)


# ------------------------------------------------------------------ followers
def walk_snake(k, north, st):
    c = C(6, 5, 3.6, 4.2, 3) if k == 'SNIVY' else C(5.6, 4.6, 3.4, 5, 3) if k == 'SERVINE' else C(5.4, 4.4, 3.8, 5, 2.6)
    y = c.by
    sw = (0, 1, -1)[st % 3]
    p = [T([(16, 27, 2), (22, 27, 1.7), (25 + sw, 22, 1.3)], 'main')] + lotus(25 + sw, 22, 10, .5) if not north else []
    if k == 'SERPERIOR':
        p += [E(16 + sw * .6, 27, 9, 3.6, 'main'), E(16 - sw * .6, 24.4, 6.6, 3, 'main'), T([(9.4, 28.4, .8), (16, 30, .9), (22.6, 28.4, .8)], 'light', sep=False)]
    else:
        p += feet(st)
    hood = {'SNIVY': 0, 'SERVINE': 7.6, 'SERPERIOR': 10}[k]
    hy = c.hy + 4.6
    hd = []
    if hood:
        hd = [E(16, hy, hood, hood * .82, 'main'), E(16, hy, hood - 1.5, hood * .82 - 1.4, 'sec', sep=False)]
        if not north or k == 'SERPERIOR':
            for sd in (-1, 1):
                hd += eyemark(16 + sd * (hood - 3.2), hy + 1, 2 if hood < 9 else 2.5)
    body = [E(16, y, c.br, c.bh + .6, 'main')] + ([] if north else [E(16, y + .4, c.br * .6, c.bh, 'light', sep=False)])
    arms = [] if k == 'SERPERIOR' else [T([(16 + sd * 3, y - 1.6, 1), (16 + sd * 5.6, y + 1 - (1 if st == i + 1 else 0), .9)], 'main') for i, sd in enumerate((-1, 1))]
    collar = [F(16, y - 2.4, sd * 108, 8, 5, 'acc') for sd in (-1, 1)] if k == 'SNIVY' else [T([(12.6, y - 1.6, .8), (16, y - .8, 1), (19.4, y - 1.6, .8)], 'acc')]
    p += body + arms + collar + hd if north else hd + body + arms + collar
    if north:
        p += [T([(16, 27, 2), (17 + sw, 23, 1.4)], 'main')] + lotus(17 + sw, 23, 0, .5)
    p += [E(16, c.hy, c.hr, c.hh, 'main')] + ([] if north else [E(16, c.hy + c.hh * .6, c.hr * .66, c.hh * .4, 'light', sep=False)])
    t = c.hy - c.hh
    p += [G([(16 - c.hr * .9, c.hy - 1.6), (16 - c.hr * .7, t + .6), (16, t - .8), (16 + c.hr * .7, t + .6), (16 + c.hr * .9, c.hy - 1.6), (16, c.hy - 3)], 'sec')]
    if k == 'SERPERIOR':
        p += [G([(12, t + 1), (11.4, t - 3.4), (14, t - 1.6), (16, t - 4.4), (18, t - 1.6), (20.6, t - 3.4), (20, t + 1)], 'sec'), T([(11.6, t + 1, .6), (16, t + .4, .7), (20.4, t + 1, .6)], 'light', sep=False)]
    if north:
        return p
    return p + [T([(16, t + 1.4, .9), (16, t - 1.8, .9)], 'light')] + eyes(c, 14, north, dx=.5) + smile(c.hy + c.hh * .8)


def walk_ape(k, north, st):
    c = C(6, 5.2, 4, 4.2, 3) if k == 'CHIMCHAR' else C(5.8, 5, 4.2, 4.6, 3.4) if k == 'MONFERNO' else C(5.6, 4.6, 4.8, 4.8, 3.6)
    y = c.by
    sw = (0, 1, -1)[st % 3]
    ring = []
    if k == 'INFERNAPE':
        ring = [T([(16 + math.cos(math.radians(a)) * 11.6, y - 3 + math.sin(math.radians(a)) * 10.4, .9) for a in range(-200, 21, 20)], 'sec')]
        for a in (-190, -145, -90, -35, 10):
            ring += [E(16 + math.cos(math.radians(a)) * 11.6, y - 3 + math.sin(math.radians(a)) * 10.4, 2.8, 2.8, 'acc'), E(16 + math.cos(math.radians(a)) * 11.6, y - 3 + math.sin(math.radians(a)) * 10.4, 1.5, 1.5, 'light', sep=False)]
    tail = [T([(18, 27, 1.2), (24, 27, 1.1), (26 + sw, 21, 1)], 'main')] + mallet(26 + sw, 19.4, 2.4)
    p = ([] if north else ring + tail) + feet(st, 3, 'light')
    p += [E(16, y, c.br, c.bh, 'main')] + ([] if north else [E(16, y + .4, c.br * .56, c.bh * .8, 'light', sep=False), T([(12.6, y - 2, .6), (19.4, y + 1.6, .6)], 'sec', sep=False)])
    for i, sd in enumerate((-1, 1)):
        dy = -1.4 if st == i + 1 else 0
        p += [T([(16 + sd * 3.6, y - 1.6, 1.3), (16 + sd * 6.6, y + 1.6 + dy, 1.2)], 'main'), E(16 + sd * 6.8, y + 2.4 + dy, 1.5, 1.5, 'acc' if k == 'INFERNAPE' else 'light')]
    if north:
        p += tail[:0] + (ring if ring else taiko(16, y - .4, 4.8, 4.4)) + [T([(16, 28, 1.1), (22, 28.6, 1), (25 + sw, 24, 1)], 'main')] + mallet(25 + sw, 22.4, 2.2)
    p += [E(16 + sd * (c.hr + .8), c.hy + .4, 2.4, 2.6, 'main') for sd in (-1, 1)]
    if not north:
        p += [E(16 + sd * (c.hr + 1), c.hy + .5, 1.2, 1.4, 'light', sep=False) for sd in (-1, 1)]
    p += [E(16, c.hy, c.hr, c.hh, 'main')]
    t = c.hy - c.hh
    p += [F(16, t + 2, a, 6.4, 3.4, 'main') for a in (-36, 36, 0)]
    if k != 'CHIMCHAR':
        p += [F(16, t + 1.6, a, 5, 1.6, 'glow', sep=False) for a in (-36, 36, 0)]
        p += [T([(16 - c.hr * .8, c.hy - 2.6, .7), (16, c.hy - 3.6, .8), (16 + c.hr * .8, c.hy - 2.6, .7)], 'acc' if k == 'MONFERNO' else 'light')]
    if north:
        return p + (wave(16, c.hy + 1, 4, -80, 80, .7) if k == 'INFERNAPE' else [])
    p += [E(16, c.hy + 1, c.hr * .82, c.hh * .66, 'light')]
    return p + eyes(c, 14, north, dx=.5) + smile(c.hy + c.hh * .7)


def walk_seal(k, north, st):
    r, cy = {'SPHEAL': (9, 21), 'SEALEO': (9.6, 20.4), 'WALREIN': (10.6, 19.6)}[k]
    dy = (0, -1, 1)[st % 3] * .6
    p = [F(16 + sd * r * .7, 26, sd * (118 - (12 if st == i + 1 else 0)), 7.4, 5, 'main') for i, sd in enumerate((-1, 1))]
    if north:
        p += [F(16, 27, 180 + sd * 38, 6, 4, 'main') for sd in (-1, 1)]
    p += [E(16, cy, r, 30.4 - cy, 'main')]
    if north:
        p += [E(x, y, 1.1, .9, 'dmain', sep=False) for x, y in ((12.4, 22), (19, 21), (15.6, 25), (21, 25.4))]
    if k == 'WALREIN':
        p += [E(16 + math.cos(math.radians(a)) * 8, 17 + math.sin(math.radians(a)) * 6 + dy, 2.8, 2.6, 'light') for a in range(-20, 201, 32)]
    if k != 'SPHEAL':
        p += [E(16, 13.4 + dy, 7.2, 6.6, 'main')]
    hy = 18 if k == 'SPHEAL' else 13 + dy
    ty = cy - 9.6 if k == 'SPHEAL' else 6.6 + dy
    if not north:
        L = {'SPHEAL': 2.4, 'SEALEO': 4.6, 'WALREIN': 8}[k]
        p += [G([(16 + sd * 3.2 - 1.3, hy + 4), (16 + sd * 3.2 + 1.3, hy + 4), (16 + sd * 3, hy + 4 + L)], 'sec') for sd in (-1, 1)]
        p += [E(16, hy + 3, 4.6, 2.6, 'light'), E(16, hy + 1.2, 1.4, 1, 'sec')]
        yy = int(hy)
        p += [stamp(16 + d, yy - 2, ['KK', 'WK', 'KK'], K, 'eye') for d in (-6, 4)]
    return p + towel(16, ty, 6.4, 3) + (steam(24, 9, .6, dy) if k == 'WALREIN' else [])


def chibi(key, north, st):
    k = key.replace('_ETERNIA', '')
    return (walk_snake if k in ('SNIVY', 'SERVINE', 'SERPERIOR') else walk_ape if k in ('CHIMCHAR', 'MONFERNO', 'INFERNAPE') else walk_seal)(k, north, st)


FORMS = {}
for k_, fn_, a_, b_ in (('SNIVY', snivy, NILE, NILE_S), ('SERVINE', servine, NILE, NILE_S), ('SERPERIOR', serperior, NILE, NILE_S), ('CHIMCHAR', chimchar, DRUM, DRUM_S), ('MONFERNO', monferno, DRUM, DRUM_S),
                        ('INFERNAPE', infernape, DRUM, DRUM_S), ('SPHEAL', spheal, BATH, BATH_S), ('SEALEO', sealeo, BATH, BATH_S), ('WALREIN', walrein, BATH, BATH_S)):
    FORMS[k_ + '_ETERNIA'] = (fn_, a_, b_, MATS)
HEIGHT = {'SNIVY_ETERNIA': 26, 'SERVINE_ETERNIA': 28, 'SERPERIOR_ETERNIA': 31, 'CHIMCHAR_ETERNIA': 26, 'MONFERNO_ETERNIA': 28, 'INFERNAPE_ETERNIA': 31, 'SPHEAL_ETERNIA': 24, 'SEALEO_ETERNIA': 27, 'WALREIN_ETERNIA': 30}
