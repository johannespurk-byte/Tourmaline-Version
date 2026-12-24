"""Forms of Eternia, part 3: sand sharks (Carvanha), thunderbirds (Swablu) and temple guards (Aron)."""
from pix import *
from art_eon import P
from art_walk import C, legs, eyes
from art_forms1 import K, MATS, GR, eyepair, mouth, lobes, feet, smile, bolt

GRIM = {'K': 1, 'W': 15, 'I': 14, 'i': 13}
ANGRY = ['KKK..', 'KIIKK', 'KIWK.', '.KKK.']
ANGRYF = ['..KKK', 'KKIIK', '.KKK.']


def grim(x, y, gap=0):
    """an angry eye, facing left; gap: distance of the far eye"""
    p = [stamp(int(x), int(y), ['.KKKK', 'KKIIK', '.KWIK', '..KK.'], GRIM, 'eye')]
    return p + ([stamp(int(x - gap), int(y) + 1, ['KKK.', 'KIKK', 'KWK.', '.K..'], GRIM, 'eye')] if gap else [])


def sawfin(x, y, r, a0, a1, n, mat='sec'):
    """a piece of a saw blade around (x, y), angles clockwise from the top"""
    pts = [(x, y)]
    for i in range(2 * n + 1):
        a = math.radians(a0 + (a1 - a0) * i / (2 * n)); q = r if i % 2 else r * .74
        pts.append((x + math.sin(a) * q, y - math.cos(a) * q))
    return [G(pts, mat), E(x, y, r * .3, r * .3, 'light', sep=False, flat=11)]


def teeth(x0, y0, x1, y1, n, h):
    """a row of teeth along a line, pointing down (h > 0) or up"""
    p = []
    for i in range(n):
        ax, ay = x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n
        bx, by = x0 + (x1 - x0) * (i + 1) / n, y0 + (y1 - y0) * (i + 1) / n
        p += [G([(ax, ay), (bx, by), ((ax + bx) / 2, (ay + by) / 2 + h)], 'light', sep=False, tag='front', flat=12)]
    return p


# ------------------------------------------------------------------ sand sharks
SAND = P('1c100c', '78502c b08048 dcb06c f8dca0', '742810 bc5424 f09850', '444c60 98a4b8', 'c8c8cc fcfcf4', 'a01810 ff5838')
SAND_S = P('100c18', '3c3058 5c4c88 8c78b8 c4b4e4', '0c5450 1c948c 70dcc8', '6c5018 d8b048', 'c4c4d0 fcfcff', '987008 ffe040')


def plates(pts):
    """rivets"""
    return [E(x, y, .8, .8, 'light', sep=False, flat=11) for x, y in pts]


def carvanha(f=0):
    # sand that sprays up
    p = [E(x, y, r, r * .7, 'main') for x, y, r in ((12, 61, 4), (22, 62, 5), (33, 61.6, 6), (44, 62, 5), (53, 61.4, 3.4))]
    h = [G([(46, 40), (55, 27), (60, 29), (56, 40), (61, 52), (55, 54), (47, 45)], 'acc')]
    h += sawfin(33, 26, 17, -28, 62, 4)
    h += [B([(8, 38), (12, 29), (21, 22), (33, 21.6), (43, 28), (50, 38), (49, 46), (40, 54), (27, 57), (16, 54), (10, 47)], 'main')]
    h += [G([(26, 23), (33, 21.6), (43, 28), (48, 35), (38, 36), (28, 31)], 'acc', sep=False)] + plates(((30, 25.6), (37, 28), (43, 32.6)))
    h += [B([(16, 54), (24, 50), (36, 51), (43, 50), (38, 55), (27, 57)], 'light', sep=False)]
    # the mouth
    h += [B([(8.6, 41), (18, 40), (28, 42), (30, 47), (24, 52), (15, 52), (10, 47)], 'dark', sep=False, tag='front', flat=1)]
    h += teeth(9, 41, 28.6, 42, 5, 4.6) + teeth(12, 51, 26, 51, 4, -4.4)
    h += [F(39, 47, 140, 13, 7, 'acc'), F(34, 53, 186, 8, 5, 'acc')]
    h += grim(24, 30) + [stamp(10, 32, ['KKK', 'KIK', 'KWK'], GRIM, 'eye')]
    h += [T([(43, 37, .5), (44.4, 41, .6), (43, 45, .5)], 'dmain', sep=False), T([(46, 38, .4), (47, 41, .5), (46, 44, .4)], 'dmain', sep=False)]
    return p + shift(h, 0, f)


def sharpedo(f=0):
    p = [E(x, y, r, r * .7, 'main') for x, y, r in ((22, 62, 5), (32, 61.6, 6), (43, 61, 6), (53, 62, 4))]
    h = [G([(50, 44), (57, 30), (63, 27), (60, 41), (63, 56), (57, 55), (49, 50)], 'acc'), G([(56, 34), (61.6, 29), (59, 40)], 'sec', sep=False)]
    h += sawfin(36, 20, 18.6, -26, 66, 5)
    h += [B([(2.6, 23), (8, 16.6), (19, 12), (33, 13.4), (45, 21), (53, 34), (55, 46), (48, 55), (35, 58), (22, 53), (12, 43), (6, 33)], 'main')]
    h += [G([(26, 12.4), (34, 13.6), (45, 21), (52, 33), (43, 35), (34, 27), (25, 20)], 'acc', sep=False), G([(4, 22), (12, 15), (22, 12), (22, 18), (13, 21), (6, 26)], 'sec', sep=False)]
    h += plates(((29, 17), (37, 22), (44, 29), (8.6, 20.6), (18, 15.6)))
    h += [B([(20, 50), (28, 46), (38, 48), (50, 50), (45, 56), (34, 58), (24, 54)], 'light', sep=False)]
    h += [B([(6, 30), (16, 28), (27, 32), (31, 39), (27, 46), (18, 47), (11, 41)], 'dark', sep=False, tag='front', flat=1)]
    h += teeth(6, 30.4, 28.6, 33, 6, 5.4) + teeth(12.6, 42.6, 28, 44.6, 5, -5)
    h += [F(41, 43, 152, 18, 9, 'acc'), F(41.6, 45, 152, 11, 3.6, 'sec', sep=False), F(28, 51, 206, 11, 6, 'acc')]
    h += grim(22, 20) + [stamp(7, 22, ['KKK', 'KIK', 'KWK'], GRIM, 'eye')]
    for i in range(3):
        h += [T([(43 + i * 3, 33 + i, .5), (45 + i * 3, 37.4 + i, .6), (43.6 + i * 3, 42 + i, .5)], 'dmain', sep=False)]
    return p + shift(h, 0, f)


# ------------------------------------------------------------------ thunderbirds
STORM = P('0c0e18', '282c3e 464e64 6e7890 a4aec4', 'b07008 ffcc28 fff8a4', '1c4c90 4c98e0', 'b8c4d8 f8fcff', '6c28a8 d08cff')
STORM_S = P('140810', '3c2038 643858 94587c d09cbc', '0c7c8c 38dcdc c8fffc', '4c4c5c a8a8bc', 'd0b8cc fff4fc', 'a01c30 ff7070')


def cloud(pts, mat='main'):
    return [E(x, y, r, r * .92, mat) for x, y, r in pts]


def zap(x, y, s, a=0):
    """a lightning bolt, about 9 * s high"""
    r = math.radians(a); c, k = math.cos(r), math.sin(r)
    return [G([(x + (u * c - v * k) * s, y + (u * k + v * c) * s) for u, v in ((1.6, -4.6), (-2, .4), (-.2, .4), (-1.4, 4.6), (2.4, -1), (.4, -1))], 'acc', sep=False, flat=7)]


def swablu(f=0):
    u = 2 * f
    p = cloud(((50, 30 + u, 6), (56, 36 + u, 5), (49, 38 + u, 6.6), (43, 34 + u, 6)))
    p += [F(38, 50, 118, 13, 6, 'sec'), F(38, 50, 98, 11, 5, 'acc')]
    p += [T([(27, 55, 1), (26, 60, .9)], 'acc'), T([(33, 55, 1), (33, 60.4, .9)], 'acc'), F(26, 60.6, -100, 5, 2, 'acc'), F(33, 61, -100, 5, 2, 'acc')]
    h = [B([(16, 38), (19, 29), (27, 24), (36, 26), (41, 33), (42, 43), (37, 52), (28, 56), (20, 53), (16, 46)], 'sec')]
    h += [B([(18, 45), (24, 42), (31, 45), (33, 51), (28, 55.6), (21, 53)], 'light', sep=False, tag='front')]
    h += [G([(26, 27), (22, 14), (28, 18), (28, 7), (34, 17), (39, 13), (36, 28)], 'acc')]
    h += [G([(17, 38), (10.6, 41), (17.6, 43)], 'acc', tag='front')] + eyepair(27, 32, 9)
    h += [E(30, 40, 2.2, 1.5, 'acc', sep=False, tag='front', flat=7)]
    p += h
    p += cloud(((14, 47 - u, 4.4), (9.4, 43 - u, 4), (8, 49 - u, 4)))
    p += cloud(((41, 41 - u, 6), (49, 45 - u, 6.6), (56, 43 - u, 5), (54, 50 - u, 5), (45, 49 - u, 6))) + zap(48, 44 - u, 1, 24)
    return p


def altaria(f=0):
    u = 2 * f
    p = cloud(((44, 20 + u, 5), (51, 14 + u, 6), (58, 18 + u, 5), (56, 26 + u, 6.6), (48, 28 + u, 7), (41, 32 + u, 6))) + zap(52, 21 + u, 1, 24)
    p += [F(49, 50, 104, 15, 7, 'sec'), F(48, 52, 122, 15, 7, 'acc'), F(48, 50, 86, 13, 5, 'acc')]
    p += [T([(31, 56, 1.1), (30, 60.6, 1)], 'acc'), T([(39, 56, 1.1), (39.4, 60.8, 1)], 'acc'), F(30, 61, -98, 6.4, 2.2, 'acc'), F(39.4, 61.4, -98, 6.4, 2.2, 'acc')]
    p += [B([(24, 42), (30, 36), (41, 37), (50, 44), (49, 52), (40, 57), (30, 56), (24, 50)], 'sec')]
    p += [T([(31, 44, 5), (24, 38, 3.8), (21, 30, 3), (23, 22, 2.6)], 'sec'), T([(27, 47, 2.4), (21, 40, 1.8), (18.6, 31, 1.2)], 'light', sep=False, tag='front')]
    p += cloud(((25, 46, 5), (31, 50, 5.6), (38, 53, 5), (22, 40, 3.6)))
    # near wing
    p += cloud(((38, 42 - u, 6), (46, 44 - u, 7), (55, 42 - u, 6), (60, 48 - u, 4), (53, 50 - u, 6), (44, 51 - u, 5.6))) + zap(48, 46 - u, 1.15, 20) + zap(57, 45 - u, .8, 20)
    h = [G([(24, 15), (29, 3), (31, 9), (39, 3), (36, 12), (44, 12), (34, 19), (28, 21)], 'acc')]
    h += [B([(14, 18), (18, 12), (25, 10.6), (31, 14), (31.6, 21), (27, 25.6), (19, 25)], 'sec'), G([(15, 18), (6.4, 21), (15.6, 23)], 'acc', tag='front')]
    h += eyepair(23, 14, 7) + [E(25.4, 21.6, 1.8, 1.3, 'acc', sep=False, tag='front', flat=7)]
    h += [T([(29, 23, 1), (35, 28 + f, .9), (34, 34 + f, .7)], 'acc')]
    return p + shift(h, 0, f)


# ------------------------------------------------------------------ temple guards
STONE = P('141418', '46464c 727270 a09e90 d0ccb8', '285818 549c30 a4dc60', 'a83c70 f894bc', 'b0a484 f4ecd0', '0c8490 68f8e4')
STONE_S = P('180e0a', '5c3420 90583c c08860 ecc49c', '7c4808 d89428 ffe078', '4c4ca8 a0a4f8', 'b0b0a8 f8f8f0', '981c60 ff80c8')


def rune(x, y, k, s=1.0):
    """a glowing sign"""
    q = {0: ((0, -2, 0, 2), (0, -2, 1.6, -.6), (0, .4, 1.6, 1.8)), 1: ((-1.4, -2, 1.4, 0), (1.4, 0, -1.4, 2)), 2: ((0, -2, 0, 2), (-1.6, 0, 1.6, 0)), 3: ((-1.4, 2, 0, -2), (0, -2, 1.4, 2))}[k % 4]
    return [T([(x + a * s, y + b * s, .45), (x + c * s, y + d * s, .45)], 'glow', sep=False, flat=14) for a, b, c, d in q]


def moss(pts):
    return [E(x, y, r, r * .62, 'acc') for x, y, r in pts]


def fern(x, y, angs, l):
    p = []
    for a in angs:
        r = math.radians(a)
        p += [F(x, y, a, l, l * .34, 'acc')]
    return p


def tree(x, y, s, a=0, bloom=False, seed=0):
    """a small tree that serves as a horn"""
    r = math.radians(a); dx, dy = math.sin(r), -math.cos(r)
    tx, ty = x + dx * 11 * s, y + dy * 11 * s
    p = [T([(x, y, 2 * s), (x + dx * 6 * s - dy * .8, y + dy * 6 * s, 1.4 * s), (tx, ty, 1 * s)], 'light')]
    m = 'sec' if bloom else 'acc'
    p += [E(tx + ox * s, ty + oy * s, q * s, q * .84 * s, m) for ox, oy, q in ((-4.4, .6, 3.8), (4.4, .4, 3.8), (0, -3, 4.4), (0, 1, 3.8))]
    if bloom:
        p += [E(tx + ox * s, ty + oy * s, .8, .8, 'light', sep=False, flat=12) for ox, oy in ((-4, -1), (1, -4), (4, 0), (0, 1))]
    return p


def claws(xs, y):
    return [G([(x - 1.6, y + .6), (x, y - 2.4), (x + 1.6, y + .6)], 'light') for x in xs]


def aron(f=0):
    p = [G([(41, 49), (49, 49), (51, 61.6), (41, 61.6)], 'dmain'), G([(27, 52), (33, 52), (33.6, 61.6), (26, 61.6)], 'dmain')]
    p += [G([(28, 36), (38, 31), (50, 36), (55, 46), (52, 55), (30, 56)], 'main')] + moss(((40, 33, 5), (47, 36, 4.4)))
    p += fern(45, 34, (8, 40, 66), 12) + rune(44, 46, 2, 1.3)
    p += [G([(33, 51), (42, 51), (43.4, 61.8), (32, 61.8)], 'main'), G([(48, 50), (55, 49), (57, 61.8), (47.6, 61.8)], 'main')] + claws((34, 38, 41.6, 50, 54), 61.4)
    h = [G([(8.6, 39), (12, 30), (20, 25), (31, 25), (38, 32), (38.4, 43), (33, 51), (21, 53), (12, 49)], 'main')]
    h += [G([(9, 44), (20, 44), (26, 47), (24, 52.6), (17, 52.4), (11.6, 49)], 'light', sep=False, tag='front')]
    h += [E(29.6, 40, 3.8, 4, 'dmain', sep=False, tag='front'), E(14, 40.4, 2.6, 3.4, 'dmain', sep=False, tag='front')] + eyepair(28, 37, 15)
    h += rune(21.4, 34, 0, 1.5) + moss(((20, 26, 4), (27, 25, 5), (34, 28.6, 4))) + fern(27, 24, (-26, 4), 9)
    h += [T([(13, 48.4, .4), (20, 48.6, .5), (25, 48, .4)], 'dark', sep=False, tag='front', flat=1)]
    return p + shift(h, 0, f)


def lairon(f=0):
    p = [G([(47, 46), (56, 46), (58, 61.6), (47, 61.6)], 'dmain'), G([(22, 48), (30, 48), (31, 61.6), (21, 61.6)], 'dmain')]
    p += [G([(52, 40), (60, 44 + f), (63, 53 + f), (57, 50 + f), (51, 48)], 'main')]
    p += [G([(22, 32), (32, 25), (47, 26), (57, 35), (58, 47), (51, 54), (30, 55), (22, 49)], 'main')]
    for x in (36, 45):
        p += [T([(x, 26, .6), (x + 3, 36, .7), (x + 2, 50, .6)], 'dmain', sep=False)]
    p += moss(((34, 26, 5), (42, 25, 5.6), (50, 29, 5), (56, 36, 3.4))) + fern(43, 24, (-20, 12, 44), 13) + fern(53, 31, (50, 80), 10)
    p += rune(41.6, 40, 1, 1.6) + rune(52, 42, 3, 1.4)
    p += [G([(31, 47), (42, 47), (43.6, 61.8), (30, 61.8)], 'main'), G([(51, 47), (60, 45), (62, 61.8), (51, 61.8)], 'main')] + claws((32, 36.4, 41, 53, 58), 61.4)
    h = [G([(20, 24), (15, 13), (25, 21)], 'light'), G([(30, 24), (33, 12), (37, 26)], 'light')]
    h += [G([(3, 36), (8, 27), (17, 22), (29, 22), (37, 30), (37, 42), (30, 50), (17, 51), (7, 46)], 'main')]
    h += [G([(3.6, 41), (14, 41), (21, 45), (19, 50.4), (12, 50), (6.4, 46)], 'light', sep=False, tag='front')]
    h += [E(25.6, 37, 4, 4, 'dmain', sep=False, tag='front'), E(9.6, 37, 2.4, 3.4, 'dmain', sep=False, tag='front')] + eyepair(24, 34, 15)
    h += rune(17, 30, 2, 1.7) + moss(((16, 23, 3.6), (24, 22, 4.4), (32, 25, 4)))
    h += [T([(8, 45, .4), (14, 45.6, .5), (19.6, 45, .4)], 'dark', sep=False, tag='front', flat=1)]
    return p + shift(h, 0, f)


def pillar(x, y, h, w):
    return [G([(x - w, y), (x + w, y), (x + w, y - h), (x - w, y - h)], 'light'), T([(x - w * .3, y - 1, .4), (x - w * .3, y - h + 1, .4)], 'main', sep=False), T([(x + w * .4, y - 1, .4), (x + w * .4, y - h + 1, .4)], 'main', sep=False),
            G([(x - w - 1.4, y - h - 2.4), (x + w + 1.4, y - h - 2.4), (x + w, y - h), (x - w, y - h)], 'light'), G([(x - w - 1, y + 2), (x + w + 1, y + 2), (x + w, y), (x - w, y)], 'light')]


def guard(f, mega):
    p = [G([(44, 44), (55, 48), (62, 57 + f), (63, 62), (52, 60), (42, 55)], 'main')]
    if mega:
        p += pillar(52, 27, 14, 2.6) + pillar(14, 27, 11, 2.2)
    p += [G([(18, 47), (29, 48), (29, 61.8), (15, 61.8)], 'main'), G([(36, 48), (48, 46), (51, 61.8), (36, 61.8)], 'main')] + claws((17, 22, 26.6, 38.4, 43, 48), 61.4)
    p += [G([(17, 31), (24, 24), (38, 22.6), (50, 28), (53, 40), (48, 51), (34, 55), (21, 51), (15, 41)], 'main')]
    p += [G([(24, 36), (33, 33), (41, 36), (42, 46), (34, 51), (25, 47)], 'light', sep=False)]
    p += rune(33, 42, 0, 2.2) + rune(27.6, 43, 3, 1.3) + rune(38.4, 42.6, 1, 1.3)
    p += moss(((40, 24, 5), (48, 28, 5), (20, 28, 4)) + (((53, 36, 3.6), (16, 35, 3)) if mega else ())) + fern(50, 28, (40, 70, 100), 11 if not mega else 9)
    p += [G([(18, 31), (10, 35 + f), (4, 43 + f), (6, 50 + f), (13, 51 + f), (18, 43)], 'main'), G([(49, 30), (57, 35 - f), (61, 44 - f), (59, 52 - f), (51, 52 - f), (48, 41)], 'main')]
    p += claws((5.6, 9, 12.4), 51 + f) + claws((52.4, 56, 59), 52.6 - f) + rune(55, 41 - f, 2, 1.4)
    h = tree(35, 17, .98 if mega else .8, 22, mega) + tree(21, 16, .9 if mega else .74, -22, mega)
    h += [G([(8, 25), (12, 18), (20, 14), (32, 14), (39, 20), (39, 29), (32, 35), (20, 36), (11, 32)], 'main')]
    h += [G([(8.4, 28), (17, 28), (24, 30.6), (22, 35.6), (15, 35), (10.4, 32)], 'light', sep=False, tag='front'), G([(11, 27), (13.6, 27), (12, 22.6)], 'light', tag='front')]
    h += [E(27.4, 24.6, 3.8, 3.6, 'dmain', sep=False, tag='front'), E(13.6, 23.6, 2.4, 3, 'dmain', sep=False, tag='front')] + eyepair(26, 22, 14)
    h += rune(20, 20.6, 2, 1.4) + moss(((20, 14.6, 3.6), (28, 14, 4.4), (35, 17, 3.6)))
    h += [T([(11, 31.4, .4), (17, 32, .5), (23, 31.4, .4)], 'dark', sep=False, tag='front', flat=1)]
    return p + shift(h, 0, f)


def aggron(f=0):
    return guard(f, False)


def aggron_mega(f=0):
    p = guard(f, True)
    # the big tree in bloom on its back
    t = [T([(43, 28, 3), (45, 18, 2.4), (43, 10, 1.8)], 'light')]
    t += [E(x, y + (f if i % 2 else 0), r, r * .82, 'sec') for i, (x, y, r) in enumerate(((36, 8, 5), (52, 9, 5.4), (57, 14, 4), (44, 5, 5.6), (48, 12, 5), (39, 12, 4.4)))]
    t += [E(x, y, .9, .9, 'light', sep=False, flat=12) for x, y in ((35, 6), (43, 3.6), (51, 6.6), (56, 12), (46, 9.6), (39, 11))]
    return t + p


# ------------------------------------------------------------------ followers
def walk_shark(k, north, st):
    big = k == 'SHARPEDO'
    r, cy = (8.6, 18) if big else (7.6, 20)
    dy = (0, -1, 0)[st % 3]
    p = [E(16 + d, 28.6, q, q * .6, 'main') for d, q in ((-8, 3), (0, 4), (8, 3))]
    fin = sawfin(16, cy - r * .5 + dy, 10 if big else 8, -40, 40, 3)
    p += fin if not north else []
    p += [F(16 + sd * r * .7, cy + 3 + dy, sd * 112, 8, 5, 'acc') for sd in (-1, 1)]
    p += [E(16, cy + dy, r, r * 1.02, 'main'), G([(16 - r * .8, cy - 3 + dy), (16 - r * .4, cy - r + dy), (16 + r * .4, cy - r + dy), (16 + r * .8, cy - 3 + dy), (16, cy - 1.4 + dy)], 'acc', sep=False)]
    if north:
        return p + fin + [G([(16, cy + 2), (11, cy + 10), (16, cy + 8), (21, cy + 10)], 'acc')]
    y = int(cy + dy)
    p += [B([(10.4, y + 2), (16, y + 1), (21.6, y + 2), (20, y + 7), (12, y + 7)], 'dark', sep=False, tag='front', flat=1)]
    p += teeth(11, y + 1.6, 21, y + 1.6, 4, 2.6) + teeth(12.6, y + 7, 19.4, y + 7, 3, -2.2)
    return p + [stamp(9, y - 3, ['KK..', 'KIKK', '.KWK'], GRIM, 'eye'), stamp(19, y - 3, ['..KK', 'KKIK', 'KWK.'], GRIM, 'eye')]


def walk_bird(k, north, st):
    u = (0, -1.5, 1.5)[st % 3]
    alt = k == 'ALTARIA'
    p = [T([(16 + sd * 2.6, 27, .8), (16 + sd * 2.6, 30, .8)], 'acc') for sd in (-1, 1)]
    wings = []
    for sd in (-1, 1):
        wings += cloud([(16 + sd * a, b + u, r) for a, b, r in (((8, 21, 3.6), (12, 17.6, 3.4), (12.4, 22.4, 2.8)) if alt else ((7, 22, 3.2), (10.6, 20, 3), (10.4, 23.8, 2.4)))])
    p += [] if north else wings
    if alt:
        p += [E(16, 23, 6, 5, 'sec')] + cloud(((11.6, 24.6, 2.8), (16, 26, 3.2), (20.4, 24.6, 2.8), (16, 20.6, 3))) + [T([(16, 20, 2.4), (16, 13, 2.2)], 'sec')]
        hy, r = 10.4, 4.6
    else:
        hy, r = 18.6, 7
    p += [G([(12, hy - 2), (11, hy - r - 5), (14.4, hy - r - 1.6), (16, hy - r - 7), (17.6, hy - r - 1.6), (21, hy - r - 5), (20, hy - 2)], 'acc')]
    p += [E(16, hy, r, r * .94, 'sec')]
    if north:
        return p + wings + [F(16, 25, 180, 7, 4, 'acc')]
    if not alt:
        p += [E(16, hy + 4.4, 4, 2.6, 'light', sep=False)]
    y = int(hy)
    p += [G([(14.4, hy + .6), (17.6, hy + .6), (16, hy + 3.4)], 'acc')]
    d = 4 if alt else 5
    return p + [stamp(16 - d, y - 2, ['KK', 'WK', 'KK'], K, 'eye'), stamp(14 + d, y - 2, ['KK', 'KW', 'KK'], K, 'eye')]


def walk_stone(k, north, st):
    p = []
    if k == 'AGGRON':
        p += [G([(16 + sd * 1.6, 23), (16 + sd * 7, 23), (16 + sd * 7.6, 30.6 - (st == i + 1)), (16 + sd * 1.6, 30.6 - (st == i + 1))], 'main') for i, sd in enumerate((-1, 1))]
        p += [G([(8.6, 17), (23.4, 17), (24, 25), (20, 28), (12, 28), (8, 25)], 'main')] + [E(16 + sd * 9.6, 21.6 + (st == i + 1), 2.8, 4.4, 'main') for i, sd in enumerate((-1, 1))]
        p += moss(((11, 18, 3), (21, 18, 3))) + ([] if north else [E(16, 23.4, 3.6, 3, 'light', sep=False)] + rune(16, 23.4, 0, 1))
        cy, r, h = 12.6, 7, 5.6
        p += tree(12.6, 9.6, .52, -16) + tree(19.4, 9.6, .52, 16)
    else:
        w = 6.4 if k == 'ARON' else 7.4
        p += [G([(16 + sd * 2, 25), (16 + sd * w, 25), (16 + sd * w, 30.6 - (st == i + 1)), (16 + sd * 2, 30.6 - (st == i + 1))], 'main') for i, sd in enumerate((-1, 1))]
        p += [G([(16 - w, 20), (16 + w, 20), (17 + w, 26), (15 - w, 26)], 'main')]
        cy, r, h = (19, 7, 6) if k == 'ARON' else (17, 7.8, 6.6)
        if north:
            cy -= 2
        if k == 'LAIRON':
            p += [G([(16 + sd * 3, cy - 4), (16 + sd * 6, cy - 12), (16 + sd * 7, cy - 3)], 'light') for sd in (-1, 1)]
        p += fern(16, cy - h + 1, (-34, 34, 0), 8)
    p += [G([(16 - r, cy + 1), (16 - r * .7, cy - h * .8), (16 - r * .3, cy - h), (16 + r * .3, cy - h), (16 + r * .7, cy - h * .8), (16 + r, cy + 1), (16 + r * .6, cy + h), (16 - r * .6, cy + h)], 'main')]
    p += moss(((13, cy - h + .6, 2.6), (18.6, cy - h + .6, 3)))
    if north:
        return p + (rune(16, 24, 2, 1.4) if k != 'AGGRON' else rune(16, 22.6, 1, 1.4)) + moss(((16, cy + 1, 4),))
    y = int(cy)
    p += [G([(12, cy + 2.6), (20, cy + 2.6), (19, cy + h), (13, cy + h)], 'light', sep=False), S({(x, y + 4): 1 for x in range(13, 19)}, 'eye')]
    return p + [stamp(10, y - 1, ['KKK', 'KWI', 'KIi'], K, 'eye'), stamp(19, y - 1, ['KKK', 'IWK', 'iIK'], K, 'eye')] + rune(16, cy - 1.6, 0, .9)


def chibi(key, north, st):
    k = key.replace('_ETERNIA', '')
    return (walk_shark if k in ('CARVANHA', 'SHARPEDO') else walk_bird if k in ('SWABLU', 'ALTARIA') else walk_stone)(k, north, st)


FORMS = {}
for k_, fn_, a_, b_ in (('CARVANHA', carvanha, SAND, SAND_S), ('SHARPEDO', sharpedo, SAND, SAND_S), ('SWABLU', swablu, STORM, STORM_S), ('ALTARIA', altaria, STORM, STORM_S),
                        ('ARON', aron, STONE, STONE_S), ('LAIRON', lairon, STONE, STONE_S), ('AGGRON', aggron, STONE, STONE_S)):
    FORMS[k_ + '_ETERNIA'] = (fn_, a_, b_, MATS)
FORMS['AGGRON_ETERNIA_MEGA'] = (aggron_mega, STONE, STONE_S, MATS)
HEIGHT = {'CARVANHA_ETERNIA': 25, 'SHARPEDO_ETERNIA': 29, 'SWABLU_ETERNIA': 25, 'ALTARIA_ETERNIA': 29, 'ARON_ETERNIA': 24, 'LAIRON_ETERNIA': 27, 'AGGRON_ETERNIA': 31}
