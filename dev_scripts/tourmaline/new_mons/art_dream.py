"""The dream sheep of Eternia: Mareep, Flaaffy and Ampharos as Psychic types (battle pictures and followers)."""
from pix import *
from art_eon import P, NEAR, FAR
from art_walk import C, legs, eyes

K = {'K': 1, 'W': 15, 'I': 14, 'i': 13}
# 2-5 night wool, 6-8 gold, 9-10 lilac skin, 11-12 moonlight, 13-14 violet eyes
PAL = P('16122e', '202858 343f8c 5262b8 8a9ae4', 'b0701c f0bc44 fff2a4', '9484c4 d4c6f2', 'c4b8cc fcf6e0', '6428a8 cc94ff')
SHINY = P('2a1024', '5c2448 943c6c c8609a f0a0c4', '2c7c98 60c8e0 c8f8fc', 'b0988c f0dcc8', 'd0b8b0 fff8ec', '18707c 50e0d0')
MATS = {'ol': [1], 'wool': [2, 3, 4, 5], 'dwool': [1, 2, 3], 'gold': [6, 7, 8], 'skin': [9, 9, 10, 10], 'dskin': [2, 9], 'moon': [11, 12], 'glow': [14, 15], 'wh': [12, 15], 'dark': [1, 2]}


def star(x, y, r, tag=None, mat='gold'):
    q = []
    for i in range(8):
        a, k = math.pi * i / 4, (r if i % 2 == 0 else r * .36)
        q.append((x + math.sin(a) * k, y - math.cos(a) * k))
    return G(q, mat, tag=tag, sep=False, flat={'gold': 8, 'moon': 12}[mat])


def moon(x, y, r, a0, a1, w, tag=None):
    """a crescent: an arc around (x, y) that is thick in the middle"""
    n = 8
    return T([(x + math.cos(math.radians(a0 + (a1 - a0) * i / n)) * r, y + math.sin(math.radians(a0 + (a1 - a0) * i / n)) * r, .4 + w * math.sin(math.pi * i / n)) for i in range(n + 1)], 'gold', tag=tag)


def cloud(cs, mat='wool', group='w', tag=None):
    return [E(x, y, r, r * .94, mat, group=group, tag=tag) for x, y, r in cs]


def orb(x, y, r, f=0):
    """a dream in a glass ball: a small moon in it"""
    r += .5 * f
    return [E(x, y, r, r, 'gold'), E(x - r * .3, y - r * .34, r * .3, r * .26, 'wh', sep=False, flat=15)]


def leg(x, y0, y1, r, mat='skin', foot='dwool'):
    return [T([(x, y0, r), (x, y1 - 2.4, r * .92)], mat), B([(x - r - .8, y1 + .5), (x - r - .3, y1 - 2.4), (x, y1 - 3.2), (x + r, y1 - 2.4), (x + r + .4, y1 + .5)], foot)]


def face(x, y):
    """eyes, nose and mouth; (x, y) is the middle of the head"""
    x, y = int(round(x)), int(round(y))
    return [stamp(x - 1, y - 4, NEAR, K, 'eye'), stamp(x - 8, y - 3, FAR, K, 'eye'),
            S({(x - 5, y + 2): 1, (x - 4, y + 2): 1, (x - 5, y + 4): 1, (x - 4, y + 4): 1, (x - 3, y + 3): 1, (x - 6, y + 3): 1})]


def mareep(f=0):
    p = [T([(48, 45, 1.5), (54, 46, 1.4), (57.4, 41, 1.3), (56.6, 36, 1.2)], 'skin'), T([(53, 46.2, 1.7), (55, 45, 1.7)], 'dwool', sep=False)] + orb(56.6, 32.4, 4.4, f)
    p += leg(33.6, 50, 60, 2.3, 'dskin') + leg(45, 50, 60, 2.3, 'dskin')
    p += leg(28, 50, 62, 2.6) + leg(41, 50, 62, 2.6)
    p += cloud([(27, 45, 6), (31, 36, 7.4), (40, 33.4, 7.4), (47.4, 38, 6.6), (49, 45.4, 5.4), (43, 50, 5.6), (34, 50.4, 5.8), (38, 42, 10)])
    p += [star(39, 38, 3.6), star(47, 44, 2.6), star(33.6, 46.4, 2.2), star(45, 33.4, 1.8)]
    h = [F(28.4, 34.6, 104, 11, 5.4, 'skin', bend=.12), F(29, 35, 104, 7, 2.6, 'dwool', bend=.12, sep=False)]
    h += [moon(29.6, 23.4, 4.6, 170, -100, 2.1)]
    h += [B([(8.4, 37), (10.4, 30.6), (16, 27), (23, 27.4), (28, 31.6), (28.6, 37.6), (25, 42.8), (18, 44.6), (11.4, 42.6)], 'skin')]
    h += [F(12, 32, -108, 8, 4, 'skin')]
    h += [moon(11.4, 25, 3.5, 20, 280, 1.6)]
    h += cloud([(14, 27.4, 4), (19.6, 24.4, 5), (25.6, 27.6, 4.4)], group='t')
    h += [star(19.8, 24, 2.6)]
    h += face(18.6, 36)
    return p + shift(h, 0, f)


def flaaffy(f=0):
    p = [T([(38, 52, 1.7), (46, 55, 1.5), (52.6, 50, 1.4), (52, 43, 1.2)], 'skin'), T([(48.6, 54, 1.7), (51, 52, 1.7)], 'dwool', sep=False)] + orb(52, 39, 4.6, f)
    p += [B([(33, 62.4), (33.4, 58.4), (38, 57), (42.6, 59), (43, 62.4)], 'dwool'), B([(20, 62.4), (20.6, 58.6), (25, 57.4), (29, 59.4), (29.4, 62.4)], 'dwool')]
    p += [B([(24, 42), (30, 38), (37, 40), (41.6, 48), (41, 56), (35, 60.4), (27, 60.4), (22, 56), (21.6, 48)], 'skin')]
    p += [B([(23, 49), (27, 45), (31.4, 48), (32, 54), (28, 58.4), (23.4, 56)], 'moon', sep=False, tag='front')]
    # arms: one waves
    p += [T([(24, 43, 2.2), (17.4, 46 + f, 2), (13.4, 43 - f, 1.7)], 'skin'), E(12.6, 41.6 - f, 2.4, 2.2, 'dwool')]
    p += [T([(38, 43, 2.5), (43, 48, 2.2), (41 + f, 53, 1.9)], 'skin'), E(40.6 + f, 54.4, 2.6, 2.3, 'dwool')]
    p += cloud([(22, 38, 5), (28, 41.4, 5.6), (35, 41, 5.6), (40, 36.4, 5.2), (31, 36, 7)])
    p += [star(35, 41, 2.6), star(25, 40, 2)]
    h = [F(34.6, 26, 98, 12, 5.6, 'skin', bend=.14), F(35.4, 26.2, 98, 7.6, 2.6, 'dwool', bend=.14, sep=False)]
    h += [moon(35, 15, 5.4, 160, -110, 2.4)]
    h += [B([(14.4, 27.6), (16.4, 21), (22, 17.4), (29.4, 17.8), (34.4, 22), (35, 28.6), (31, 34), (24, 36), (17, 33.6)], 'skin')]
    h += [F(18, 23, -104, 9.4, 4.4, 'skin')]
    h += [moon(16.4, 15.4, 4.2, 20, 285, 1.9)]
    h += cloud([(19.6, 17.4, 4.2), (25.6, 12.6, 5.6), (31.6, 17, 4.8), (25.6, 18, 4.4)], group='t')
    h += [star(25.6, 12.6, 3)]
    h += face(24.6, 27)
    return p + shift(h, 0, f)


def ampharos(f=0):
    # the tail with a dream in it
    p = [T([(38, 50, 3), (47, 55, 2.4), (55, 51, 2), (56, 42, 1.7), (54.6, 36, 1.5)], 'wool'), T([(48, 55, 2.6), (50.4, 54.6, 2.6)], 'gold', sep=False), T([(55.8, 46, 2.1), (55.9, 44, 2.1)], 'gold', sep=False)]
    p += orb(54, 30.4, 5.6, f) + [star(55.4, 31.6, 3)]
    # the cape of wool
    p += [B([(33, 30), (41, 34), (46, 43), (47.4, 52 + f), (43, 50 + f), (40, 54 + f), (36, 49)], 'dwool')]
    p += [B([(34, 62.6), (34.4, 58), (39, 56), (44, 58.6), (44.4, 62.6)], 'wool'), B([(18.6, 62.6), (19, 58.4), (23.4, 56.8), (28, 59), (28.4, 62.6)], 'wool')]
    p += [B([(24, 38), (30, 34), (37, 37), (42, 46), (41.4, 55), (36, 60.4), (27, 60.4), (21, 56), (20, 47)], 'wool')]
    p += [B([(21.4, 47), (25, 41), (31, 42), (33.4, 49), (31.6, 56), (26, 59), (21.6, 55)], 'moon', sep=False, tag='front')]
    p += [star(37.6, 52, 2.4), star(39.4, 45, 1.8)]
    # arms
    p += [T([(24, 40, 2.4), (16.6, 45 + f, 2.1), (11.4, 42 - f, 1.6)], 'wool'), E(10.4, 40.8 - f, 2.2, 2, 'skin')]
    p += [T([(36.6, 40, 2.8), (41.6, 46.4, 2.4), (37 - f, 51.4, 1.9)], 'wool'), E(35.8 - f, 52.4, 2.4, 2.1, 'skin')]
    # the neck and the ruff
    p += [T([(30, 38, 5.6), (29.4, 31, 4.6), (28, 24, 4.4)], 'wool'), T([(29.6, 27.6, 4.9), (29.7, 29, 5)], 'gold', sep=False)]
    p += cloud([(22, 37, 3.8), (26.6, 39.6, 4.2), (32.4, 39.4, 4.4), (37.4, 36, 4.2), (30, 35.6, 5)], mat='moon')
    p += [star(29.4, 38.4, 2.8, tag='front')]
    h = [T([(33, 19, 1.8), (39, 20, 1.6), (43.6, 23, 1.1)], 'wool'), T([(38, 19.7, 1.9), (39.6, 20.3, 1.8)], 'gold', sep=False)]
    h += [moon(35, 8.4, 5.4, 150, -115, 2.4)]
    h += [B([(14, 20.6), (16.6, 14.4), (22, 10.6), (29, 10.8), (34, 15), (34.4, 21), (30, 26), (22.6, 27.4), (16.4, 25.4)], 'wool')]
    h += [B([(14.4, 22), (17.6, 19.6), (22, 20.6), (23.6, 23.4), (20.6, 26.6), (16.4, 25.6)], 'moon', sep=False, tag='front')]
    h += [T([(18, 14, 1.6), (12, 13, 1.4), (8, 15, 1)], 'wool'), T([(13, 13, 1.7), (11.6, 13.1, 1.6)], 'gold', sep=False)]
    h += [moon(16.6, 8.8, 4.2, 30, 290, 1.9)]
    h += [E(24, 11.4, 3.4, 3.4, 'gold'), E(23, 10.2, 1, .9, 'wh', sep=False, flat=15)]
    h += face(24, 20)
    return p + shift(h, 0, f)


def _orb(x, y, r):
    return [E(x, y, r, r, 'gold'), E(x - .6, y - .7, .7, .6, 'wh', sep=False, flat=15)]


def _head(c, north, wool):
    p = []
    for sd in (-1, 1):
        x = 16 + sd * c.hr * .8
        p += [F(x, c.hy + .4, sd * 104, 6.4, 3.6, 'skin' if wool else 'wool', bend=sd * .1)]
        p += [moon(16 + sd * (c.hr * .74), c.hy - c.hh - .6, 2.5, 90 + sd * 50, 90 - sd * 200, 1.3)]
    p += [E(16, c.hy, c.hr, c.hh, 'skin' if wool else 'wool')]
    if wool:
        y = c.hy - c.hh * (1.1 if not north else .3)
        p += cloud([(12, y + .6, 3), (16, y - 1.2, 3.6), (20, y + .6, 3)] + ([(16, y + 2, 5)] if north else []), group='t') + [star(16, y - .8, 1.9)]
    else:
        p += [E(16, c.hy - c.hh * .7, 1.9, 1.9, 'gold')] if not north else []
        if not north:
            p += [E(16, c.hy + c.hh * .56, 3, 1.9, 'moon', sep=False)]
    if not north:
        yy = int(c.hy + c.hh * .45)
        p += [S({(15, yy): 1, (16, yy): 1, (14, yy + 1): 1, (17, yy + 1): 1}, 'eye')]
    return p + eyes(c, 14, north, dx=.5)


def chibi(key, north, st):
    if key == 'MAREEP_ETERNIA':
        c = C(6.6, 5.4, 7.4, 6, 3.6)
        tail = [T([(21, c.by, 1), (24.6, c.by - 3.4, .9)], 'skin')] + _orb(25, c.by - 6, 2.4)
        p = ([] if north else tail) + legs(c, 'skin', 'dwool', st, r=1.6)
        y = c.by
        p += cloud([(10.4, y, 3.6), (12, y - 3.6, 3.4), (16, y - 4.6, 3.6), (20, y - 3.6, 3.4), (21.6, y, 3.6), (19, y + 3, 3.2), (13, y + 3, 3.2), (16, y, 5)])
        p += [star(11.4, y + .6, 1.6), star(20.8, y - .8, 1.6)] + ([star(16, y + 1, 2.4)] if north else [])
        if north:
            p += [T([(16, y + 1, 1), (17, y - 2, .9)], 'skin')] + _orb(17, y - 4, 2.3)
        return p + _head(c, north, True)
    big = key == 'AMPHAROS_ETERNIA'
    c = C(6.4, 5.4, 4.8, 5, 4)
    body = 'wool' if big else 'skin'
    y = c.by
    tail = [T([(20, y + 2, 1.2), (24.4, y, 1)], body)] + _orb(25.2, y - 3.6, 2.7 if big else 2.3)
    p = ([] if north else tail) + legs(c, body, 'dwool' if not big else 'wool', st, r=1.8)
    for i, sd in enumerate((-1, 1)):
        p += [F(16 + sd * 3.6, y - 1.6, sd * (130 + (10 if st == i + 1 else 0)), 6.4, 3.4, body)]
    p += [E(16, y, c.br, c.bh, body)]
    if not north:
        p += [E(16, y + 1, 3, 3.4, 'moon', sep=False)]
    if big and north:
        p += [B([(11, y - 4), (21, y - 4), (22, y + 3), (18.4, y + 2), (16, y + 4), (13.6, y + 2), (10, y + 3)], 'dwool'), star(16, y - .6, 2.2)]
    p += cloud([(11.6, y - 3.4, 2.4), (14.4, y - 2.6, 2.6), (17.6, y - 2.6, 2.6), (20.4, y - 3.4, 2.4)], mat='moon' if big else 'wool')
    if north:
        p += [T([(16, y + 2.6, 1.2), (18, y, 1)], body)] + _orb(18.4, y - 2, 2.3)
    return p + _head(c, north, not big)


FORMS = {'MAREEP_ETERNIA': (mareep, PAL, SHINY, MATS), 'FLAAFFY_ETERNIA': (flaaffy, PAL, SHINY, MATS), 'AMPHAROS_ETERNIA': (ampharos, PAL, SHINY, MATS)}
HEIGHT = {'MAREEP_ETERNIA': 24, 'FLAAFFY_ETERNIA': 27, 'AMPHAROS_ETERNIA': 31}
