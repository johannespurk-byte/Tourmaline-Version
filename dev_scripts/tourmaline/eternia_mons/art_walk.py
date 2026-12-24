"""Follower sprites seen from the front and from behind (the side view uses the battle design)."""
from pix import *
import art_grass, art_fire, art_water, art_cat, art_bird, art_dragon

GR = 30.4


class C:
    """A chibi: head and body sizes; positions are derived from them."""
    def __init__(self, hr, hh, br, bh, leg):
        self.hr, self.hh, self.br, self.bh, self.leg = hr, hh, br, bh, leg
        self.by = GR - leg - bh * .8       # body centre
        self.hy = self.by - bh * .75 - hh * .62   # head centre


def legs(c, mat, foot, st, spread=.62, r=1.7):
    out = []
    for i, sd in enumerate((-1, 1)):
        x = 16 + sd * c.br * spread
        up = 1.2 if st == i + 1 else 0
        out += [T([(x, c.by + c.bh * .4, r + .3), (x, GR - 1.6 - up, r)], mat), E(x, GR - 1 - up, r + .4, 1.4, foot)]
    return out


def eyes(c, iris, north, y=.12, dx=.46, tall=3):
    if north:
        return []
    out = {}
    yy = int(round(c.hy + c.hh * y)) - 1
    for sd in (-1, 1):
        x = int(round(16 + sd * c.hr * dx - .5))
        for j in range(tall):
            out[(x, yy + j)] = 1 if j < tall - 1 else iris
        out[(x + (1 if sd > 0 else -1), yy)] = 1
    return [S(out, 'eye')]


def elk(stage, north, st):
    c = [C(6.4, 5.4, 4.2, 4, 3.6), C(5.6, 5, 4.6, 4.4, 5), C(5.6, 5, 5.6, 5, 5)][stage]
    p = []
    if stage == 2:
        ant = [[(16 + sd * 2.4, c.hy - 3), (16 + sd * 5, c.hy - 5), (16 + sd * 12.5, c.hy - 4), (16 + sd * 14, c.hy - 8), (16 + sd * 12, c.hy - 8), (16 + sd * 12.4, c.hy - 12), (16 + sd * 9.4, c.hy - 9.6), (16 + sd * 7, c.hy - 12.6), (16 + sd * 5.4, c.hy - 9)] for sd in (-1, 1)]
        for sd, a in zip((-1, 1), ant):
            p += [G(a, 'leaf'), E(16 + sd * 9.4, c.hy - 7, 1.6, 1.1, 'psy', flat=11), E(16 + sd * 9.4, c.hy - 7, .6, .8, 'psy', flat=1)]
    elif stage == 1:
        for sd in (-1, 1):
            p += [T([(16 + sd * 2, c.hy - 4, .9), (16 + sd * 4.6, c.hy - 8, .8)], 'fur'), G([(16 + sd * 3, c.hy - 7), (16 + sd * 3.4, c.hy - 11), (16 + sd * 6, c.hy - 9.6), (16 + sd * 8.6, c.hy - 11), (16 + sd * 8.4, c.hy - 7), (16 + sd * 5.4, c.hy - 6)], 'leaf')]
    else:
        for sd in (-1, 1):
            p += [T([(16 + sd * 2, c.hy - 4, .7), (16 + sd * 3, c.hy - 7.6, .7)], 'fur'), F(16 + sd * 3, c.hy - 6.6, sd * 40, 4, 2.8, 'leaf')]
    p += legs(c, 'fur', 'hoof', st)
    p += [E(16, c.by, c.br, c.bh, 'fur')]
    if stage:
        for a in (-50, -25, 50, 25, 0):
            p += [F(16 + a * .05, c.by - c.bh * .8, 180 + a, 6.4 + stage, 5, 'leaf')]
    else:
        p += [F(14.6, c.by - 3, 200, 5, 4, 'leaf'), F(17.4, c.by - 3, 160, 5, 4, 'leaf')]
    for sd in (-1, 1):
        p += [F(16 + sd * c.hr * .75, c.hy - 1.6, sd * 72, 6.4, 3.8, 'leaf' if stage == 0 else 'fur')]
    p += [E(16, c.hy, c.hr, c.hh, 'fur')]
    if north:
        p += [F(16, c.by + 2.5, 0, 6, 4.4, 'leaf')]
    else:
        p += [E(16, c.hy + c.hh * .62, 2.8, 2, 'cream', sep=False), S({(15, int(c.hy + c.hh * .5)): 1, (16, int(c.hy + c.hh * .5)): 1}, 'eye')]
        p += [G([(16, c.hy - c.hh - 1), (17.8, c.hy - c.hh + 1), (16, c.hy - c.hh * .25), (14.2, c.hy - c.hh + 1)], 'psy')]
    return p + eyes(c, 10 if stage < 2 else 14, north)


def wolf(stage, north, st):
    c = [C(6.4, 5.6, 4.4, 4.2, 2.6), C(6, 5.2, 4.8, 4.6, 4.4), C(6.6, 5.6, 6, 5.4, 4.4)][stage]
    fur = 'coat' if stage == 0 else 'fur'
    p = []
    if stage:
        for a, m in ((-100, 'ice'), (-60, 'ice'), (60, 'coat'), (100, 'coat')):
            p += [F(16, c.hy + 3, a, 9 + stage * 2, 5.4, m)]
    p += legs(c, fur, 'fur' if stage == 0 else 'glow', st)
    if stage:
        q = p[-1]; q.mat = 'ice'
    p += [E(16, c.by, c.br, c.bh, fur)]
    m = 'cream' if stage < 2 else 'coat'
    for a in (-40, 40, 0):
        p += [F(16 + a * .06, c.by - c.bh * .8, 180 + a, 6 + stage, 5, m if not (stage == 2 and a < 0) else 'ice')]
    for sd in (-1, 1):
        p += [F(16 + sd * c.hr * .6, c.hy - c.hh * .4, sd * 20, 8.6 + stage * .4, 5, fur, peak=.3)]
        if not north:
            p += [F(16 + sd * c.hr * .62, c.hy - c.hh * .5, sd * 20, 6, 2.4, 'fur' if stage == 0 else ('ice' if sd < 0 else 'glow'), peak=.3, sep=False)]
        if stage == 0:
            p += [F(16 + sd * 6.4, c.hy - 9, sd * 20, 3.6, 2.4, 'glow')]
    p += [E(16, c.hy, c.hr, c.hh, fur)]
    if north:
        p += [F(16, c.by + 3, 10, 9, 5, 'coat' if stage == 0 else 'coat')] + ([F(15, c.by + 3, -28, 8, 4, 'ice')] if stage else [])
    else:
        p += [E(16, c.hy + c.hh * .6, 3, 2.1, 'cream', sep=False), S({(15, int(c.hy + c.hh * .35)): 1, (16, int(c.hy + c.hh * .35)): 1}, 'eye')]
        if stage == 2:
            p += [S({(15, int(c.hy - 4)): 14, (16, int(c.hy - 4)): 14, (15, int(c.hy - 5)): 14, (16, int(c.hy - 5)): 14, (15, int(c.hy - 3)): 5, (16, int(c.hy - 3)): 5})]
    if stage == 1:
        p += [F(15, c.hy - 4, -14, 5, 3, 'glow'), F(17.4, c.hy - 4, 14, 5, 3, 'ice')]
    return p + eyes(c, 14, north)


def axo(stage, north, st):
    c = [C(7.4, 5.8, 4, 3.6, 1.6), C(6.6, 5.4, 4.4, 4.8, 3), C(7, 5.6, 5, 5.4, 3.4)][stage]
    p = []
    for sd in (-1, 1):
        for a, l in ((32, 6.6), (62, 7), (92, 6.4)):
            x, y = 16 + sd * c.hr * .75, c.hy - 1
            r = math.radians(sd * a)
            p += [F(x, y, sd * a, l + stage * .4, 4.2, 'gill', peak=.6), E(x + math.sin(r) * (l - .4), y - math.cos(r) * (l - .4), .9, .9, 'tox')]
    p += legs(c, 'body', 'body', st)
    if stage == 2:
        p += [G([(16 - c.br, c.by - 4), (16 + c.br, c.by - 4), (16 + c.br + 2, GR - 1.6), (16 - c.br - 2, GR - 1.6)], 'cloak')] if not north else []
        p += legs(c, 'body', 'body', st)
    for sd in (-1, 1):
        p += [T([(16 + sd * c.br * .8, c.by - 2, 1.6), (16 + sd * (c.br + 2), c.by + 1, 1.3)], 'body')]
    p += [E(16, c.by, c.br, c.bh, 'body')]
    if not north:
        p += [E(16, c.by + .6, c.br * .6, c.bh * .8, 'belly', sep=False)]
    if stage:
        p += [G([(16 - c.br, c.by + 1), (16 + c.br, c.by + 1), (16 + c.br, c.by + 3), (16 - c.br, c.by + 3)], 'cloak'), F(13, c.by - 3.6, 215, 5, 4, 'gill'), F(19, c.by - 3.6, 145, 5, 4, 'gill')]
        if not north:
            p += [E(16, c.by + 2, 1.1, 1.1, 'gold', flat=15)]
        fx = 16 + (-1 if north else 1) * (c.br + 3)
        p += [G([(fx - .8, c.by - 3), (fx + .8, c.by - 3), (fx + .8, c.by - .4), (fx - .8, c.by - .4)], 'gold', flat=15), E(fx, c.by + 1.4, 2.2, 2.2, 'tox')]
    if north and stage == 2:
        p += [G([(16 - c.br, c.by - 4), (16 + c.br, c.by - 4), (16 + c.br + 1.6, GR - 2), (16 + 2, GR - 3), (16, GR - 1.6), (16 - 2, GR - 3), (16 - c.br - 1.6, GR - 2)], 'cloak')]
    if north:
        p += [T([(16, c.by + 2, 1.8), (17, GR - 2.4, 1.5), (21, GR - 3, 1)], 'body'), F(17, GR - 3, 75, 6, 3, 'gill')]
    p += [E(16, c.hy, c.hr, c.hh, 'body')]
    if not north:
        p += [B([(16 - c.hr * .7, c.hy + c.hh * .35), (16, c.hy + c.hh * .3), (16 + c.hr * .7, c.hy + c.hh * .35), (16 + c.hr * .4, c.hy + c.hh * .95), (16 - c.hr * .4, c.hy + c.hh * .95)], 'belly', sep=False)]
        p += [G([(16, c.hy - c.hh - 1), (17.8, c.hy - c.hh + 1.4), (16, c.hy - .6), (14.2, c.hy - c.hh + 1.4)], 'gem')]
        yy = int(c.hy + c.hh * .5)
        p += [S({(14, yy): 1, (15, yy): 1, (16, yy): 1, (17, yy): 1}, 'eye')]
    return p + eyes(c, 10, north, y=0, dx=.6)


def cat(stage, north, st):
    c = [C(6.6, 5.4, 4, 4, 2.4), C(6, 5, 4.4, 4.2, 4.6), C(6.4, 5.2, 5, 4.8, 4.8)][stage]
    p = []
    if stage == 2 and not north:
        p += [B([(20, c.by + 2), (25, c.by), (27, c.by - 8), (25, c.by - 14), (21.6, c.by - 12), (23, c.by - 6)], 'fur'), F(24.8, c.by - 7, 0, 7.4, 3.4, 'pois', sep=False)]
    elif not north:
        p += [T([(19, c.by + 2, 1.3), (24.6, c.by + 1, 1.2), (25.4, c.by - 5, 1.1)], 'fur'), F(25.4, c.by - 4, 6, 5, 3.4, 'pois')]
    if stage == 2:
        for a in (-105, -75, 75, 105):
            p += [F(16, c.by - 4, a, 9, 6, 'pois', peak=.6)]
    p += legs(c, 'fur', 'cream' if stage < 2 else 'pois', st, r=1.5)
    p += [E(16, c.by, c.br, c.bh, 'fur')]
    if stage == 1:
        p += [G([(11.4, c.by - 4.4), (20.6, c.by - 4.4), (20.4, c.by - 1.6), (11.6, c.by - 1.6)], 'pois'), F(19, c.by - 3, 150, 6, 3, 'pois')]
    elif not north:
        for a in ((-26, 26, 0) if stage else (0,)):
            p += [F(16 + a * .06, c.by - 3.4, 180 + a, 6, 5, 'cream')]
        if stage:
            p += [F(16, c.by - 2.6, -100, 5, 3, 'leaf'), F(16, c.by - 2.6, 100, 5, 3, 'leaf'), E(14.4, c.by - 1.6, 1.5, 1.5, 'berry'), E(17.6, c.by - 1.6, 1.5, 1.5, 'berry')]
    for sd in (-1, 1):
        p += [F(16 + sd * c.hr * .62, c.hy - c.hh * .35, sd * 22, 8, 5.6, 'fur', peak=.28)]
        if not north:
            p += [F(16 + sd * c.hr * .64, c.hy - c.hh * .45, sd * 22, 5.4, 2.8, 'pink' if stage < 2 else 'pois', peak=.3, sep=False)]
    p += [E(16, c.hy, c.hr, c.hh, 'fur')]
    p += [G([(14.4, c.hy - c.hh), (16, c.hy - (1.6 if not north else -1)), (17.6, c.hy - c.hh)], 'pois', sep=False)]
    if north:
        if stage == 2:
            p += [B([(14, c.by + 3), (18, c.by + 3), (19.6, c.by - 5), (17, c.by - 12), (13, c.by - 8)], 'fur'), F(16.4, c.by - 5, 4, 6.6, 3.6, 'pois', sep=False)]
        else:
            p += [T([(16, c.by + 3, 1.3), (18.6, c.by - 1, 1.2), (17, c.by - 5, 1.1)], 'fur'), F(17, c.by - 4, -6, 5, 3.4, 'pois')]
    else:
        yy = int(c.hy + c.hh * .4)
        p += [E(16, c.hy + c.hh * .6, 2.8, 1.8, 'cream', sep=False), S({(15, yy): 13, (16, yy): 13, (14, yy + 2): 1, (15, yy + 1): 1, (16, yy + 1): 1, (17, yy + 2): 1}, 'eye')]
    if stage == 0:
        p += [E(10.6, c.hy - 4.6, 1.4, 1.4, 'berry'), F(10.6, c.hy - 5, -60, 3.4, 2.2, 'leaf'), F(10.6, c.hy - 5, 20, 3.4, 2.2, 'leaf')]
    if stage == 2:
        p += art_cat.flower(21.6 if not north else 10.4, c.hy - 4.6, 2.8, 12)
    return p + eyes(c, 10, north, dx=.5)


def bird(stage, north, st):
    c = [C(5.8, 5.2, 5.2, 5, 1.6), C(5.4, 5, 6, 6, 2.2)][stage]
    p = []
    for i, sd in enumerate((-1, 1)):
        up = 1 if st == i + 1 else 0
        p += [T([(16 + sd * 2.4, c.by + 3, .8), (16 + sd * 2.4, GR - 1 - up, .8)], 'gold'), E(16 + sd * 2.6, GR - .8 - up, 1.8, .9, 'gold')]
    if north:
        p += [G([(13.6, c.by + 2), (18.4, c.by + 2), (19.6, GR - 1), (12.4, GR - 1)], 'dark'), G([(13, GR - 5), (19, GR - 5), (19.2, GR - 3.4), (12.8, GR - 3.4)], 'cream', sep=False)]
    for a in ((-40, 40, -14, 14) if stage else (-26, 26, 0)):
        r = math.radians(a); l = 9.5 if stage else 6.4
        p += [F(16, c.hy - 2.6, a, l, 4, 'sand', peak=.66), F(16 + math.sin(r) * l * .7, c.hy - 2.6 - math.cos(r) * l * .7, a, l * .34, 3.4, 'dark', sep=False)]
    p += [E(16, c.by, c.br, c.bh, 'sand')]
    if not north:
        p += [E(16, c.by + 1.2, c.br * .62, c.bh * .72, 'cream', sep=False)]
    for i, sd in enumerate((-1, 1)):
        fl = 2.4 if st else 0
        if stage:
            q = [(16 + sd * c.br * .7, c.by - 4), (16 + sd * (c.br + 5.4), c.by - 4.4 - fl), (16 + sd * (c.br + 6.4), c.by - 1 - fl), (16 + sd * (c.br + 5), c.by + 1.4 - fl), (16 + sd * (c.br + 3), c.by + 3.4 - fl * .5), (16 + sd * c.br * .6, c.by + 4)]
        else:
            q = [(16 + sd * c.br * .6, c.by - 3.4), (16 + sd * (c.br + 1.6), c.by - 1 - fl * .4), (16 + sd * (c.br + 1.4), c.by + 3 - fl * .8), (16 + sd * c.br * .7, c.by + 3.6)]
        p += [G(q, 'dark')]
        x = 16 + sd * (c.br + (2.4 if stage else .3))
        p += [G([(x - .9, c.by - 3.6 - fl * .6), (x + .9, c.by - 3.6 - fl * .6), (x + .9, c.by + 3 - fl * .6), (x - .9, c.by + 3 - fl * .6)], 'cream', sep=False)]
    p += [G([(11.6, c.by - 5.4), (20.4, c.by - 5.4), (20, c.by - 2.4), (16, c.by - 1), (12, c.by - 2.4)], 'lapis')]
    if not north:
        p += [G([(16, c.by - 2.8), (17.6, c.by - 1), (16, c.by + 1.4), (14.4, c.by - 1)], 'gold')]
    p += [E(16, c.hy, c.hr, c.hh, 'sand')]
    if not north:
        p += [G([(14.4, c.hy + .8), (17.6, c.hy + .8), (16, c.hy + 6)], 'beak')]
    return p + eyes(c, 11, north, y=0, dx=.56)


def dragon(stage, north, st):
    c = [C(6.8, 5.6, 4.6, 4.4, 1.6), C(6, 5, 5, 5.2, 2.6), C(6.2, 5.2, 5.8, 5.8, 3)][stage]
    p = []
    hl = [6.4, 7, 8][stage]
    for sd in (-1, 1):
        if stage:
            w = [0, 7, 9.4][stage]; h = [0, 8, 12][stage]; fl = 1.4 if st else 0
            p += [G([(16 + sd * 3, c.by - 3), (16 + sd * (4 + w * .3), c.by - 3 - h - fl), (16 + sd * (5 + w), c.by - 2 - h - fl), (16 + sd * (4 + w), c.by - h * .4), (16 + sd * (4.4 + w), c.by + 1), (16 + sd * 4, c.by + 3)], 'glow', depth=.5)]
            p += [T([(16 + sd * (5 + w * .62), c.by - 2 - h - fl, .4), (16 + sd * (4 + w * .5), c.by + 1, .4)], 'ivory', flat=7, sep=False)]
            p += [T([(16 + sd * 3, c.by - 3, .9), (16 + sd * (4 + w * .3), c.by - 3 - h - fl, .9)], 'brass'), T([(16 + sd * (4 + w * .3), c.by - 3 - h - fl, .9), (16 + sd * (5 + w), c.by - 2 - h - fl, .7)], 'brass')]
    p += legs(c, 'scale', 'scale', st, r=1.9)
    for sd in (-1, 1):
        p += [T([(16 + sd * c.br * .8, c.by - 2, 1.5), (16 + sd * (c.br + 1.6), c.by + 1.4, 1.3)], 'scale')]
    p += [E(16, c.by, c.br, c.bh, 'scale')]
    if not north:
        p += [E(16, c.by + .8, c.br * .6, c.bh * .8, 'ivory', sep=False)]
        yy = int(c.by)
        p += [S({(x, yy + j): 1 for j in ((0, 2) if stage < 2 else (-1, 1, 3)) for x in (16, 17)})]
    else:
        p += [T([(16, c.by + 2, 1.9), (17.6, GR - 2.6, 1.6), (22.6, GR - 3, 1.1)], 'scale'), E(24, GR - 3.4, 1.9, 1.9, 'brass')]
    for sd in (-1, 1):
        x, y = 16 + sd * 3, c.hy - c.hh * .5
        r = math.radians(sd * 30)
        ex, ey = x + math.sin(r) * hl, y - math.cos(r) * hl
        p += [T([(x, y, .8), (x + math.sin(r) * hl * .7, y - math.cos(r) * hl * .7, .9), (ex, ey, 1.9)], 'brass'), E(ex, ey, 1.4, .9, 'ol', rot=sd * 30, flat=8)]
        p += [F(16 + sd * c.hr * .7, c.hy + 1.6, sd * 100, 5, 3.6, 'glow')]
    p += [E(16, c.hy, c.hr, c.hh, 'scale')]
    if not north:
        p += [E(16, c.hy + c.hh * .62, c.hr * .6, 2, 'ivory', sep=False)]
        yy = int(c.hy + c.hh * .6)
        p += [S({(15, yy): 1, (16, yy): 1}, 'eye')]
    return p + eyes(c, 12, north, y=0, dx=.5)


LINES = {'FERNAWN': (elk, 0), 'STAGLADE': (elk, 1), 'ORACERVID': (elk, 2), 'KINDLUP': (wolf, 0), 'RIMEWULF': (wolf, 1), 'FENRIGORE': (wolf, 2),
         'GILLKIN': (axo, 0), 'AXOLURK': (axo, 1), 'TOXOLOTL': (axo, 2), 'TOXIKIT': (cat, 0), 'STRAYVENN': (cat, 1), 'BELLADONYX': (cat, 2),
         'HOOPLET': (bird, 0), 'PHAROOPOE': (bird, 1), 'CHIMELET': (dragon, 0), 'ARPEGGON': (dragon, 1), 'CRESCENDRAKE': (dragon, 2)}
FORMS = {}
for m in (art_grass, art_fire, art_water, art_cat, art_bird, art_dragon):
    FORMS.update(m.FORMS)
HEIGHT = {0: 22, 1: 27, 2: 30}


def frames(key):
    """Six 32x32 frames: south x2, north x2, west x2."""
    fn, stage = LINES[key]
    battle, pal, sh, mats = FORMS[key]
    out = []
    for north in (False, True):
        for st in (1, 2):
            out.append(render(fn(stage, north, st), mats, 32, 32))
    x0, y0, x1, y1 = fbox(battle(0))
    s = min(HEIGHT[stage] / (y1 - y0), 31 / (x1 - x0))
    for f in (0, 1):
        q = battle(0)
        out.append(render(q, mats, 32, 32, s=s, ox=16 - (x0 + x1) / 2 * s, oy=31 - y1 * s - f))
    return out


def icon(key):
    battle, pal, sh, mats = FORMS[key]
    base = key.replace('_MEGA', '')
    h = {0: 24, 1: 28, 2: 31}[LINES[base][1]]
    x0, y0, x1, y1 = fbox(battle(0))
    s = min(h / (y1 - y0), 31.5 / (x1 - x0))
    return [render(battle(0), mats, 32, 32, s=s, ox=16 - (x0 + x1) / 2 * s, oy=31 - y1 * s - f) for f in (0, 1)]


if __name__ == '__main__':
    import sys
    Z = 5
    im = Image.new('RGB', (32 * 7 * Z * 2 + 20, 32 * Z * 9), (255, 255, 255))
    for i, k in enumerate(LINES):
        g = blank(224, 32)
        for j, fr in enumerate(frames(k) + icon(k)[:1]):
            paste(g, fr, 32 * j, 0)
        im.paste(to_image(g, FORMS[k][1]).convert('RGB').resize((224 * Z, 32 * Z), Image.NEAREST), ((i // 9) * (224 * Z + 20), (i % 9) * 32 * Z))
    im.save(sys.argv[1])
