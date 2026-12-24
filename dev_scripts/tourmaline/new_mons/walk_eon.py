"""Followers of Plaguin and the new evolutions of Eevee, seen from the front and from behind."""
from pix import *
from art_walk import C, legs, eyes
import art_eon, art_plague, art_dream, art_forms1, art_forms2, art_forms3, art_forms4

GR = 30.4


def crystal(x, y, a, l, w):
    return art_eon.shard(x, y, a, l, w)


def ears(kind, c, north):
    p = []
    for sd in (-1, 1):
        x, y = 16 + sd * c.hr * .55, c.hy - c.hh * .45
        q = lambda dx, dy: (x + sd * dx, y + dy)
        if kind == 'fox':
            p += [F(x, y, sd * 20, 8.6, 4.8, 'fur', peak=.42)] + ([] if north else [F(x, y - .6, sd * 20, 6, 2.4, 'sec', sep=False)])
        elif kind == 'mist':
            p += [F(x, y, sd * 26, 10, 4.8, 'fur', bend=sd * .1)] + ([] if north else [F(x, y - .8, sd * 26, 6.6, 2.4, 'acc', bend=sd * .1, sep=False)])
        elif kind == 'horn':
            p += [T([(x, y + .6, 1.1), (x + sd * 1.2, y - 4, .9), (x + sd * 4, y - 7.4, .5)], 'cream'), F(x + sd * 1.8, y + 2.4, sd * 72, 6, 3.6, 'fur')]
        elif kind == 'feeler':
            p += [T([(x - sd, y, .7), (x + sd * 1.6, y - 5, .6), (x + sd * 5, y - 7, .5)], 'fur')]
            for i in range(3):
                p += [F(x + sd * (1.4 + i * 1.5), y - 4.4 - i * .9, sd * a, 3.6, 2, 'sec') for a in (-10, 150)]
        elif kind == 'helm':
            p += [G([q(-2.4, 1), q(1.4, -8.4), q(3, 2)], 'fur')] + ([] if north else [G([q(-.8, 0), q(1.2, -5.6), q(1.8, .6)], 'acc', sep=False)])
        elif kind == 'slate':
            p += [G([q(-2.2, 1), q(-.6, -7.6), q(3.2, -6.8), q(2.8, 1.6)], 'fur')] + ([] if north else [G([q(-.6, -.4), q(.6, -5.6), q(2, -5.2), q(1.6, 0)], 'acc', sep=False)])
        elif kind == 'big':
            p += [F(x, y + .6, sd * 38, 11.6, 8, 'fur', peak=.54)] + ([] if north else [F(x + sd * .5, y, sd * 38, 8.8, 4.8, 'cream', peak=.54, sep=False)])
        elif kind == 'frill':
            p += [G([q(-2, 1), q(-1, -5), q(1, -3.4), q(2.6, -6.6), q(4, -3.4), q(6.8, -4), q(5.6, .4), q(2, 2.6)], 'acc')] + ([] if north else [G([q(-.6, .4), q(.6, -2), q(3.6, -2), q(3.2, .4)], 'sec', sep=False)])
        elif kind == 'horns2':
            p += [T([(x, y + .6, 1), (x + sd * 1.4, y - 3.4, 1.3), (x + sd * 3.2, y - 6, 2.2)], 'fur'), E(x + sd * 3.8, y - 6.8, 2.9, 1.8, 'acc', rot=sd * 40)]
            if not north:
                p += [E(x + sd * 3.9, y - 7, 1.6, .9, 'dark', rot=sd * 40, flat=2)]
        elif kind == 'wing':
            for a, l, m in ((78, 6.4, 'fur'), (52, 8.6, 'acc'), (28, 9.6, 'fur'), (10, 8.4, 'acc')):
                p += [F(x, y + 1, sd * a, l, 3.6, m, peak=.6)]
    return p


def tail(kind, x, y, north):
    """a tail whose root is at (x, y), standing up"""
    if kind == 'fluff':
        return [F(x, y, a, 9, 5, 'cream') for a in (-22, 22, 0)] + [F(x, y + .6, 0, 5.4, 3.6, 'fur')]
    if kind == 'mist':
        return [T([(x, y, 1.4), (x + 1, y - 4, 1.1)], 'fur'), F(x + 1, y - 3.4, 6, 7, 4, 'acc')]
    if kind == 'dragon':
        return [T([(x, y, 1.6), (x + 1.4, y - 3.6, 1.2), (x + .4, y - 6.6, .9)], 'fur'), G([(x - 1.8, y - 8), (x + .4, y - 12.4), (x + 2.6, y - 8), (x + .4, y - 6.2)], 'acc')]
    if kind == 'beetle':
        return [B([(x - 2, y), (x + 2, y), (x + 2.6, y + 3), (x, y + 5), (x - 2.6, y + 3)], 'acc')]
    if kind == 'blade':
        return [G([(x - 1.6, y - 2), (x - 1.4, y - 9), (x + .8, y - 13), (x + 1.8, y - 9), (x + 1.6, y - 2)], 'fur'), G([(x - 2.4, y - 2.6), (x + 2.4, y - 2.6), (x + 2.4, y - 1), (x - 2.4, y - 1)], 'acc')]
    if kind == 'stone':
        return [E(x, y, 2.4, 2, 'fur')] + crystal(x, y - .6, -24, 6.4, 3.2) + crystal(x, y - .6, 26, 6.4, 3.2) + crystal(x, y - .6, 0, 9, 3.6)
    if kind == 'dune':
        return [B([(x - 1.6, y + 1), (x + 1.6, y + 1), (x + 2.8, y - 5), (x + 1, y - 10), (x - 1.4, y - 5)], 'fur'), F(x + .6, y - 4.6, 6, 6.4, 3.6, 'cream', sep=False)]
    if kind == 'drop':
        return [T([(x, y, 1.4), (x + .6, y - 4.6, 1.1)], 'fur'), T([(x + .2, y - 1.8, 1.4), (x + .4, y - 3, 1.3)], 'sec', sep=False), B([(x + .6, y - 11), (x + 2.8, y - 7), (x + .6, y - 4), (x - 1.6, y - 7)], 'acc')]
    if kind == 'clef':
        return [T([(x - 1.6, y - .6, .8), (x + 1.8, y - 1, .9), (x + 2, y - 4, .9), (x - 1.4, y - 4.6, .9), (x - .6, y - 8, .8), (x + 1.6, y - 11, .8), (x + 2, y - 8, .7), (x - .6, y - 4, .6)], 'acc')]
    return [E(x - 1.4, y - 1, 2.6, 2.4, 'cream', group='c'), E(x + 1.6, y - 3.4, 2.8, 2.6, 'cream', group='c'), E(x - .4, y - 6.4, 2.4, 2.4, 'cream', group='c'), E(x + 2, y - 8.6, 1.8, 1.8, 'cream', group='c')]


SPEC = {  # ears, tail, feet, ruff
 'VALOREON': ('fox', 'fluff', 'cream', 'cream'), 'PHANTEON': ('mist', 'mist', 'acc', 'acc'), 'DRACEON': ('horn', 'dragon', 'acc', 'acc'), 'CHITINEON': ('feeler', 'beetle', 'sec', 'sec'),
 'FERREON': ('helm', 'blade', 'fur', 'dark'), 'LITHOREON': ('slate', 'stone', 'fur', None), 'TERREON': ('big', 'dune', 'acc', 'cream'), 'TOXEON': ('frill', 'drop', 'acc', 'acc'),
 'SONEON': ('horns2', 'clef', 'acc', 'cream'), 'ZEPHYREON': ('wing', 'cloud', 'cream', 'cream')}


def eon(key, north, st):
    ear, tl, foot, ruff = SPEC[key]
    c = C(6.4, 5.2, 4.4, 4.2, 4)
    p = []
    if not north and tl != 'beetle':
        p += tail(tl, 22.4, c.by, north)
    if key == 'PHANTEON':
        for i, sd in enumerate((-1, 1)):
            p += [F(16 + sd * 2.6, c.by + 1, 180 - sd * 8, 7 - (1.4 if st == i + 1 else 0), 4, 'fur', peak=.3), F(16 + sd * 3, c.by + 4.4, 180 - sd * 8, 3.4, 2.2, 'acc', sep=False)]
    else:
        p += legs(c, 'fur', foot, st, r=1.6)
    p += [E(16, c.by, c.br, c.bh, 'fur')]
    if key == 'CHITINEON' and north:
        p += [B([(12, c.by - 3), (16, c.by - 4.4), (20, c.by - 3), (20.6, c.by + 2), (16, c.by + 4.6), (11.4, c.by + 2)], 'acc'), T([(16, c.by - 4, .4), (16, c.by + 4, .4)], 'acc', flat=6, sep=False), E(13.6, c.by, 1, 1, 'sec', sep=False), E(18.4, c.by, 1, 1, 'sec', sep=False)]
    if key == 'TOXEON' and north:
        p += [E(13.6, c.by + 1, 1.5, 1.5, 'sec', sep=False), E(18.6, c.by + 1, 1.5, 1.5, 'sec', sep=False)]
    if north and tl != 'beetle':
        p += tail(tl, 16.6, c.by + 1.4, north)
    # ruff
    if key == 'LITHOREON':
        for a in (-104, -72, 72, 104):
            p += crystal(16, c.by - 4, a, 9, 3.6)
        p += [] if north else crystal(14.4, c.by - 3.6, 200, 6, 3.2) + crystal(17.6, c.by - 3.6, 160, 6, 3.2)
    elif ruff:
        for a in ((-98, 98) if key != 'PHANTEON' else (-110, -76, 76, 110)):
            p += [F(16, c.by - 3.6, a, 8.6, 5, ruff, peak=.5)]
        for a in ((-34, 34, 0) if not north else (-60, 60)):
            p += [F(16 + a * .05, c.by - 3.6, 180 + a, 6.4 if not north else 6, 4.6, ruff)]
    if key == 'FERREON' and not north:
        p += [G([(14.4, c.by - .6), (16, c.by - 2.2), (17.6, c.by - .6), (16, c.by + 1.4)], 'acc')]
    if key == 'VALOREON':
        x = 1 if north else -1
        p += [F(16 + x * 5, c.hy - 1, x * 76, 8, 2.8, 'acc'), F(16 + x * 5, c.hy, x * 104, 7, 2.8, 'acc')]
    p += ears(ear, c, north)
    p += [E(16, c.hy, c.hr, c.hh, 'fur')]
    top = c.hy - c.hh
    if key == 'VALOREON':
        p += [G([(16 - c.hr, c.hy - 2.6), (16 + c.hr, c.hy - 2.6), (16 + c.hr, c.hy - .8), (16 - c.hr, c.hy - .8)], 'acc', sep=False)] if north else [B([(9.8, c.hy - 1.6), (13, c.hy - 3.4), (19, c.hy - 3.4), (22.2, c.hy - 1.6), (19, c.hy - 1.8), (13, c.hy - 1.8)], 'acc', sep=False)]
    elif key == 'PHANTEON':
        p += [F(16, top + 1.6, 0, 5, 3, 'acc')]
    elif key == 'DRACEON':
        p += [G([(14.6, top + 1), (16, top - 2.4), (17.4, top + 1)], 'acc')]
    elif key == 'CHITINEON':
        p += [G([(13.4, top + .4), (16, top + (3.4 if not north else 6)), (18.6, top + .4)], 'acc', sep=False)]
    elif key == 'FERREON':
        p += [G([(15, top + 2), (14.6, top - 2), (17.4, top - 2), (17, top + 2)], 'acc')]
    elif key == 'LITHOREON':
        p += crystal(16, top + 2, 0, 5, 3)
    elif key == 'TERREON':
        p += [F(16, top + 1.4, a, 3.4, 2.4, 'cream') for a in (-24, 24)]
    elif key == 'TOXEON':
        p += [E(16, top + 1.6, 1.6, 1.2, 'sec', sep=False)]
    elif key == 'SONEON':
        p += [T([(16, top + 1.4, .7), (15.2, top - 1.4, .6), (17, top - 2.6, .5)], 'acc')]
    elif key == 'ZEPHYREON':
        p += [F(16, top + 1.6, a, 4, 2.6, 'cream') for a in (-22, 18)]
    if not north:
        yy = int(c.hy + c.hh * .4)
        if key != 'PHANTEON':
            p += [E(16, c.hy + c.hh * .6, 2.9, 1.8, 'cream', sep=False)]
        p += [S({(15, yy): 1, (16, yy): 1, (14, yy + 2): 1, (15, yy + 1): 1, (16, yy + 1): 1, (17, yy + 2): 1}, 'eye')]
    return p + eyes(c, 14, north, dx=.5)


def doctor(north, st):
    p = []
    for i, sd in enumerate((-1, 1)):
        p += [E(16 + sd * 2.8, GR - .8 - (1 if st == i + 1 else 0), 2.2, 1.3, 'ice')]
    p += [F(16 + sd * 4, 21, 180 - sd * 20, 8, 4, 'dcoat') for sd in (-1, 1)]
    for i, sd in enumerate((-1, 1)):
        p += [F(16 + sd * 4.4, 18.6, sd * (128 + (8 if st == i + 1 else 0)), 7.6, 3.8, 'coat')]
    p += [E(16, 23, 5.6, 6.2, 'coat')]
    if not north:
        p += [E(16, 23, 3.4, 5, 'bone', sep=False)]
    p += [G([(10.6, 23.6), (21.4, 23.6), (21.2, 25.4), (10.8, 25.4)], 'dcoat', sep=False), E(13, 26.4, 1.5, 1.7, 'tox'), E(19.6, 26.4, 1.4, 1.6, 'glass' if not north else 'tox')]
    p += [F(16, 18, a, 7.4, 4.4, 'ice', peak=.5) for a in ((-96, 96, -146, 146, 180) if not north else (-96, 96, -130, 130))]
    p += [E(16, 13.4, 6, 5.2, 'coat')]
    if not north:
        p += [E(16, 14, 4.8, 4.2, 'bone', sep=False)]
        for sd in (-1, 1):
            p += [E(16 + sd * 2.9, 12.8, 2.4, 2.4, 'dcoat'), E(16 + sd * 2.9, 12.8, 1.5, 1.5, 'glass', sep=False)]
        p += [G([(14.4, 14.4), (17.6, 14.4), (16.6, 20.4), (15.4, 21.6)], 'ice')]
    p += [B([(6.6, 9.4), (11, 7.4), (21, 7.4), (25.4, 9.4), (21, 11), (11, 11)], 'coat'), B([(11.4, 8.6), (12, 3.4), (16, 2), (20, 3.4), (20.6, 8.6)], 'coat'), G([(11.4, 7), (20.6, 7), (20.8, 9), (11.2, 9)], 'tox', sep=False)]
    p += [F(20.4 if not north else 11.6, 7.4, 34 if not north else -34, 6, 2.4, 'ice')] + [F(16 + sd * 8, 9.6, 180, 2.8, 1.6, 'ice') for sd in (-1, 1)]
    return p


FORMS = {**art_plague.FORMS, **art_eon.FORMS, **art_dream.FORMS, **art_forms1.FORMS, **art_forms2.FORMS, **art_forms3.FORMS, **art_forms4.FORMS}


def chibi(key, north, st):
    for art in (art_dream, art_forms1, art_forms2, art_forms3, art_forms4):
        if key in art.FORMS:
            return art.chibi(key, north, st)
    return doctor(north, st) if key == 'PLAGUIN' else eon(key, north, st)


HEIGHT = {'PLAGUIN': 29, **art_dream.HEIGHT, **art_forms1.HEIGHT, **art_forms2.HEIGHT, **art_forms3.HEIGHT, **art_forms4.HEIGHT}


def frames(key):
    """Six 32x32 frames: south x2, north x2, west x2."""
    battle, pal, sh, mats = FORMS[key]
    out = [render(chibi(key, north, st), mats, 32, 32) for north in (False, True) for st in (1, 2)]
    x0, y0, x1, y1 = fbox(battle(0))
    s = min(HEIGHT.get(key, 28) / (y1 - y0), 31 / (x1 - x0))
    for f in (0, 1):
        out.append(render(battle(0), mats, 32, 32, s=s, ox=16 - (x0 + x1) / 2 * s, oy=31 - y1 * s - f))
    return out
