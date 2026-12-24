"""Ten new evolutions of Eevee. One slender fox body in three poses; everything else is drawn for each."""
from pix import *

BG = (152, 208, 160)
WH = (255, 255, 255)
K = {'K': 1, 'W': 15, 'I': 14, 'i': 13}


def ramp(*c):
    return [tuple(int(h[i:i + 2], 16) for i in (0, 2, 4)) for h in c]


def pal(ol, fur, acc, sec, cream, iris):
    """outline, 4 fur tones, 3 accent tones, 2 second tones, 2 light tones, dark and light iris"""
    p = [BG] + ramp(ol, *fur.split(), *acc.split(), *sec.split(), *cream.split(), *iris.split()) + [WH]
    assert len(p) == 15, len(p)
    return p[:12] + [p[11]] + p[12:]


# 0 bg, 1 outline, 2-5 fur, 6-8 accent, 9-10 second, 11-12 light, 13-14 iris, 15 white
def fix(p):
    q = p[:]
    q[12] = p[11]
    return q


MATS = {'ol': [1], 'fur': [2, 3, 4, 5], 'dfur': [2, 2, 3, 4], 'acc': [6, 7, 8], 'dacc': [6, 6, 7], 'sec': [9, 10], 'cream': [11, 12], 'glow': [14], 'wh': [12, 15], 'dark': [1, 2, 3]}


def P(ol, fur, acc, sec, cream, iris):
    p = [BG] + ramp(ol) + ramp(*fur.split()) + ramp(*acc.split()) + ramp(*sec.split()) + ramp(*cream.split()) + ramp(*iris.split()) + [WH]
    assert len(p) == 16, len(p)
    return p


def leg(x0, y0, x1, y1, r0, r1, mat='fur', foot=None, knee=0, tag=None):
    mx, my = (x0 + x1) / 2 + knee, (y0 + y1) / 2
    r, x = r1 + .5, x1 - .6
    return [T([(x0, y0, r0), (mx, my, (r0 + r1) / 2), (x1, y1 - 2, r1)], mat, tag=tag),
            B([(x - r - 1.1, y1 + .7), (x - r - .6, y1 - 1.7), (x, y1 - 2.7), (x + r, y1 - 1.8), (x + r + .2, y1 + .7)], foot or mat, tag=tag, sep=foot is not None)]


def ear(x, y, a, l, w, mat='fur', inner='acc', peak=.42, bend=0):
    r = math.radians(a)
    return [F(x, y, a, l, w, mat, peak=peak, bend=bend),
            F(x + math.sin(r) * l * .16 - .5, y - math.cos(r) * l * .16, a, l * .66, w * .52, inner, peak=peak, bend=bend, tag='front', sep=False)]


def body(pose, mat='fur', far='dfur', foot=None):
    """the parts behind the chest: far legs, trunk, near legs"""
    p = []
    if pose == 'stand':
        p += leg(33, 47, 34, 60, 2.5, 1.7, far, foot) + leg(44, 46, 42.5, 60, 3.2, 1.7, far, foot, knee=1.6)
        p += [B([(25, 46), (27, 40.5), (34, 39), (43, 39), (49, 43), (48, 49), (40, 50), (30, 51.5)], mat)]
        p += leg(28.5, 48, 27, 61.4, 3, 1.9, mat, foot) + leg(47, 46, 49.4, 61.4, 4.1, 1.9, mat, foot, knee=2.2)
    elif pose == 'sit':
        p += leg(32, 49, 33.4, 60.4, 2.4, 1.7, far, foot)
        p += [B([(25, 46), (28, 39), (34, 38.5), (41, 43), (46.5, 51), (46, 59), (40, 61.4), (32, 60), (27, 54)], mat)]
        p += [B([(35, 57), (37.4, 51), (43, 50), (47.6, 54), (47.4, 60), (43, 62), (36, 62)], mat)]
        p += [B([(31.4, 62.1), (31.6, 60), (35, 59), (41, 59.6), (41, 62.1)], foot or mat, sep=foot is not None)]
        p += leg(28.4, 48, 27, 61.6, 3, 1.9, mat, foot)
    elif pose == 'dash':
        p += leg(31, 45, 21, 54, 2.6, 1.7, far, foot) + leg(47, 43, 57, 55, 3.4, 1.7, far, foot, knee=2)
        p += [B([(24, 44), (27, 37.5), (35, 36.5), (45, 36), (51, 40), (50, 46), (41, 47), (30, 49)], mat)]
        p += leg(29, 46, 26, 59.4, 3, 1.9, mat, foot, knee=-2) + leg(48, 43, 52.6, 60, 4.2, 1.9, mat, foot, knee=3)
    return p


NEAR = ['.KKKK.', 'KWWIIK', 'KWKIIK', 'KIKIiK', 'KIKiiK', '.KiiK.']
FAR = ['.KK', 'KWI', 'KKI', 'KKi', '.Ki']
NEARS = ['KKKKK..', 'KWIIIK.', '.KKIiKK', '..KiiK.']   # a sharp look
FARS = ['.KKK', 'KWIK', '.KiK']


def head(cx=21, cy=28.6, sharp=False, muzzle='cream', nose=1, smile=True, mat='fur', cheeks=True):
    """skull, cheek fur and face; the ears are drawn by the design"""
    x, y = cx - 21, cy - 28.6
    q = lambda pts: [(a + x, b + y) for a, b in pts]
    p = []
    if cheeks:
        p += [F(29 + x, 31 + y, 112, 7.4, 5, mat), F(28 + x, 33.4 + y, 136, 6.4, 4.6, mat)]
    p += [B(q([(9.4, 31), (11.4, 24), (17, 20), (24.6, 19.6), (30.6, 23.4), (32.4, 29.4), (29.4, 35), (21.6, 37.6), (13, 36.4)]), mat)]
    if muzzle:
        p += [B(q([(9.6, 32.6), (13, 30.6), (18, 31.4), (19.8, 34), (16.8, 36.8), (12, 36)]), muzzle, tag='front', sep=False)]
    xx, yy = int(round(x)), int(round(y))
    if sharp:
        p += [stamp(18 + xx, 25 + yy, NEARS, K, 'eye'), stamp(9 + xx, 25 + yy, FARS, K, 'eye')]
    else:
        p += [stamp(19 + xx, 24 + yy, NEAR, K, 'eye'), stamp(10 + xx, 25 + yy, FAR, K, 'eye')]
    p += [S({(13 + xx, 31 + yy): nose, (14 + xx, 31 + yy): nose, (13 + xx, 32 + yy): 1})]
    if smile:
        p += [S({(12 + xx, 34 + yy): 1, (13 + xx, 33 + yy): 1, (14 + xx, 34 + yy): 1, (15 + xx, 34 + yy): 1, (16 + xx, 33 + yy): 1})]
    return p


def tuft(cx, cy, angs, l, w, mat, tag=None, peak=.45):
    return [F(cx + math.sin(math.radians(a)) * .6, cy, a, l, w, mat, tag=tag, peak=peak) for a in angs]


# ---------------------------------------------------------------- the ten
def valoreon(f=0):
    """a boxer: wrapped paws, headband, one paw up"""
    w = 5 * f
    p = tuft(48, 42, (30 - w, 52 - w, 76 - w), 15, 8, 'cream') + tuft(47, 43, (40 - w, 64 - w), 11, 7, 'fur')
    p += leg(44, 46, 42.5, 60, 3.2, 1.8, 'dfur', 'cream', knee=1.6) + leg(33, 47, 34, 60, 2.6, 1.8, 'dfur', 'cream')
    p += [B([(24, 45), (26, 39), (34, 38), (43, 38.6), (50, 42.6), (49, 49), (40, 50), (30, 51.5)], 'fur')]
    p += leg(47, 46, 50, 61.4, 4.6, 2.2, 'fur', 'cream', knee=2.4)
    p += [G([(47, 54.4), (52.4, 54), (52.6, 56), (47.2, 56.6)], 'cream', sep=False)]
    # the raised paw
    p += [T([(28, 46, 3.2), (21, 50 - f, 2.6), (15, 45.4 - 2 * f, 2.2)], 'fur'), E(12.6, 43.6 - 2 * f, 3.8, 3.6, 'cream'), G([(10, 41.2 - 2 * f), (15.6, 45.4 - 2 * f), (14.8, 46.6 - 2 * f), (9.4, 42.8 - 2 * f)], 'acc', sep=False)]
    h = tuft(24, 38, (196, 170, 218), 9, 6, 'cream', 'front')
    h += [F(30, 24, 74 + w, 21, 5, 'acc', bend=.16), F(30, 25, 96 + w, 18, 5, 'acc', bend=.14)]
    h += ear(17, 22, -24, 15, 7.5, inner='sec') + head(sharp=True)
    h += [B([(10.6, 25.6), (15, 22), (23, 20.8), (31, 23.6), (31.6, 26), (23, 23.8), (15.6, 24.8), (10.8, 28)], 'acc', tag=None, sep=False)]
    h += [E(30.6, 25, 1.8, 1.8, 'acc')] + ear(26.4, 21, 30, 17, 8.5, inner='sec') + tuft(20.6, 21.6, (-22, 6), 6.5, 4, 'fur')
    return p + shift(h, 0, f)


def phanteon(f=0):
    """a ghost: legs of mist, a mane of will-o'-the-wisps"""
    w = 6 * f
    p = [T([(46, 43, 3), (54, 43, 3), (58, 35, 2.6), (54, 28 - f, 1.8), (57 + f, 21 - f, .6)], 'fur')] + [F(54.5, 29 - f, 14 + w, 13, 6.4, 'acc', bend=.1)]
    for x, y, a, l, wd, m in ((34, 46, 176, 14, 5, 'dfur'), (44, 45, 170, 14, 5.6, 'dfur')):
        p += [F(x, y, a + w * .6, l, wd, m, peak=.3)]
    p += [B([(25, 46), (27, 40.5), (34, 39), (43, 39), (49, 42), (48.6, 48), (40, 49), (30, 50.5)], 'fur')]
    for x, y, a in ((28.6, 45, 190), (47, 44, 166)):
        p += [F(x, y, a - w * .6, 17, 7, 'fur', peak=.3), F(x + math.sin(math.radians(a)) * 9, y + 9, a - w, 9, 4, 'acc', peak=.35, sep=False)]
    # lost flames
    p += [F(39, 60 - f, 10, 6, 3.6, 'acc'), F(19, 58 + f, -14, 5.4, 3.4, 'acc'), F(56, 57 + f, 8, 5, 3, 'acc')]
    h = []
    for x, y, a, l in ((31, 30, 60, 14), (32, 34, 86, 14), (31, 38, 112, 13), (27, 41, 146, 11)):
        h += [F(x, y, a + w, l, 7, 'acc', bend=-.12), F(x + 1, y, a + w, l * .62, 3.6, 'sec', bend=-.1, sep=False)]
    h += tuft(22, 38, (204, 180), 10, 6.6, 'acc', 'front')
    h += ear(16.4, 22, -30, 18, 8, bend=.12) + head(muzzle=None, smile=True, mat='fur')
    h += ear(26.6, 21.6, 28, 20, 9, bend=.14)
    h += [F(20.5, 24, -6 + w, 9, 4.6, 'acc'), F(20.5, 24, -6 + w, 5, 2.4, 'sec', sep=False)]
    return p + shift(h, 0, f)


def draceon(f=0):
    """a dragon: scales, horns, a golden frill"""
    p = [T([(46, 45, 4), (55, 47, 3.4), (59.6, 40, 2.8), (56, 32 - f, 2.2), (59, 25 - f, 1.4)], 'fur')]
    p += [G([(59, 26 - f), (55, 22 - f), (59.6, 13 - f), (63.4, 21.4 - f)], 'acc')]
    for x, y, a in ((54, 43.6, 20), (57.4, 38, -30), (54.4, 32, -50)):
        p += [F(x, y, a, 5, 3.6, 'acc')]
    p += [F(x, 41, a, 7, 5, 'acc', peak=.3) for x, a in ((33, 8), (38.4, 14), (44, 24))]
    p += body('stand', foot='acc')
    p += [B([(26, 45.6), (30, 48), (34, 51), (30, 51.6), (26, 49.6)], 'cream', tag='front', sep=False)]
    h = []
    for a, l in ((40, 15), (64, 16), (88, 16), (112, 15), (138, 13)):
        h += [F(26, 32, a, l, 7.6, 'acc', peak=.62)]
    h += tuft(23, 38, (198, 172), 9, 7, 'cream', 'front')
    h += [T([(17, 22, 1.8), (14, 14, 1.4), (16.6, 7, .5)], 'cream')] + ear(14.6, 23.6, -66, 10, 5.6)
    h += head(sharp=True, muzzle='cream')
    h += [T([(25, 21.6, 2.1), (27.4, 12, 1.6), (33.4, 5.6, .5)], 'cream')] + ear(29.6, 24.6, 62, 13, 7)
    h += [G([(17.4, 21.4), (20.4, 15.4), (23, 20.6)], 'acc'), S({(24, 32): 6, (26, 31): 6, (25, 34): 6, (28, 32): 6})]
    return p + shift(h, 0, f)


def chitineon(f=0):
    """a beetle: wing cases, feelers, a comb of bristles"""
    w = 7 * f
    p = [F(41, 37, 66 - w, 22, 8, 'cream', peak=.6), F(41, 38, 84 - w, 20, 7, 'cream', peak=.6)]
    p += [B([(44, 42), (52, 43), (58, 49), (59, 55), (53, 54), (46, 50)], 'acc')] + [T([(49, 44.6, .5), (48.4, 51, .5)], 'dacc', flat=6), T([(53.6, 46, .5), (52, 53, .5)], 'dacc', flat=6)]
    p += body('dash', foot='sec')
    # elytra
    p += [B([(27, 39), (33, 33.6 - f), (43, 32 - f), (52, 36 - f), (56, 43 - f), (48, 43), (36, 43.6)], 'acc'), T([(29, 39.4, .5), (42, 38.4 - f, .5), (55, 42 - f, .5)], 'acc', flat=6, sep=False),
          E(38, 35.6 - f, 2.2, 1.5, 'sec', sep=False), E(46, 37 - f, 2, 1.4, 'sec', sep=False)]
    h = tuft(25, 36, (120, 146), 10, 6, 'sec') + tuft(23, 37, (204, 178), 9, 6.4, 'sec', 'front')
    h += [T([(16.6, 21, 1), (12, 12, .9), (5, 8, .8)], 'fur')] + [F(12 - i * 2.4, 11.6 - i * 1.4, a, 6, 2.8, 'sec') for i in range(3) for a in (-8, 200)]
    h += head(muzzle='cream')
    h += [T([(25.6, 20.6, 1.1), (30, 11, 1), (38, 7, .9)], 'fur')] + [F(30 + i * 2.8, 11 - i * 1.4, a, 6.6, 3, 'sec') for i in range(3) for a in (6, 160)]
    h += ear(28.6, 23, 58, 10, 5.4, inner='sec') + [G([(16, 20.6), (20.6, 26), (25, 19.8), (20, 17.4)], 'acc')]
    return p + shift(h, 0, f)


def ferreon(f=0):
    """a knight: plates, visor, a blade for a tail"""
    p = [T([(46, 43, 2.6), (53, 43, 2.2), (55, 37, 1.9)], 'dark'), G([(52, 38 - f), (50, 24 - f), (58, 8 - f), (62, 20 - f), (58.6, 38 - f)], 'fur'), G([(57.6, 10.4 - f), (61.4, 20.4 - f), (58, 37 - f), (56.4, 37 - f)], 'cream', sep=False),
         G([(50.4, 37 - f), (60, 37 - f), (59.4, 40.4 - f), (51, 40.4 - f)], 'acc')]
    p += body('stand', mat='fur', far='dark', foot='fur')
    p += [B([(33, 38), (40, 36.6), (46, 38.4), (46, 44), (39, 46), (33.4, 44)], 'fur'), B([(43, 40), (49, 39), (53, 43.6), (51, 50), (45, 50)], 'fur')]
    p += [G([(38.6, 37), (40.2, 37), (40.2, 45.6), (38.6, 45.6)], 'acc', sep=False)]
    p += [G([(25, 54), (29.4, 54), (29.4, 55.6), (25, 55.6)], 'acc', sep=False), G([(47.4, 54), (52, 54), (52, 55.6), (47.6, 55.6)], 'acc', sep=False)]
    h = [B([(17, 38), (24, 35), (32, 35), (36, 41), (32, 48), (24, 49), (18, 45)], 'dark')]
    h += [S({(x, y): 4 for y in range(38, 48) for x in range(18, 35) if (x + y) % 3 == 0 and (x - 26.5) ** 2 / 70 + (y - 42) ** 2 / 34 < 1})]
    h += [G([(24, 46.4), (26.6, 43), (29.2, 46.4), (26.6, 50)], 'acc')]
    h += [G([(16, 22), (10, 7), (21, 19)], 'fur'), G([(16, 19), (12.4, 11), (19, 18.6)], 'acc', sep=False)]
    h += head(sharp=True, muzzle='cream', cheeks=False)
    h += [B([(12, 24), (16.4, 19), (24.6, 17.8), (31.6, 21.4), (34, 28), (32, 34.6), (27.6, 36), (28, 29), (25, 23.8), (18, 23)], 'fur'), G([(20, 24.4), (17.4, 14), (22.6, 14.4)], 'acc')]
    h += [G([(24.6, 19.6), (31, 3.6), (32.4, 22.4)], 'fur'), G([(27, 19), (30.4, 8.6), (30.6, 20)], 'acc', sep=False), S({(30, 29): 15, (30, 33): 15, (27, 21): 15})]
    return p + shift(h, 0, f)


def shard(x, y, a, l, w, mat='acc', mat2='sec'):
    r = math.radians(a); dx, dy = math.sin(r), -math.cos(r); px, py = -dy, dx
    q = lambda t, u: (x + dx * l * t + px * w * u, y + dy * l * t + py * w * u)
    return [G([q(0, -.34), q(.7, -.5), q(1, 0), q(.7, .5), q(0, .34)], mat), G([q(.04, .02), q(.72, .06), q(.96, 0), q(.7, .4), q(.04, .26)], mat2, sep=False)]


def lithoreon(f=0):
    """slate with tourmalines growing out of it"""
    p = [B([(45, 44), (51, 40), (56, 41), (58, 47), (53, 51), (47, 50)], 'fur')]
    for a, l, w in ((10, 15, 6), (72, 13, 5.6), (40, 19, 7)):
        p += shard(53, 44, a, l + f, w)
    p += body('stand')
    p += [G([(32, 39.6), (36, 37), (40, 40), (37, 43.6)], 'dfur', sep=False), G([(41, 40), (46, 39.4), (47.6, 43.4), (43, 45.4)], 'dfur', sep=False)]
    p += shard(36, 40, -6, 9 + f, 4.6) + shard(41, 40, 16, 11 + f, 5)
    p += [S({(29, 52): 14, (28, 53): 14, (28, 54): 14, (29, 55): 14, (49, 51): 14, (50, 52): 14, (49, 53): 14, (50, 54): 14})]
    h = []
    for x, y, a, l, w in ((29, 31, 50, 14, 6), (30, 35, 80, 15, 6.4), (29, 39, 112, 13, 6)):
        h += shard(x, y, a, l, w)
    h += [B([(17, 37), (24, 35), (31, 36), (32, 42), (27, 48), (19, 45)], 'fur')] + shard(21.6, 38, 200, 10, 5.4) + shard(26.6, 38, 172, 11, 5.6)
    h += [G([(15, 24), (9.6, 10), (15.6, 8), (21, 21)], 'fur'), G([(15.4, 20), (12.4, 12), (15, 11), (18, 19.6)], 'acc', sep=False)]
    h += head(muzzle='cream', cheeks=False)
    h += [G([(24, 21), (28.4, 5.4), (34.6, 8.4), (32, 24)], 'fur'), G([(27, 20), (30, 9.6), (32.4, 11), (30.4, 21)], 'acc', sep=False)]
    h += shard(20.4, 22.4, -4, 8, 4.6) + [S({(26, 33): 14, (27, 32): 14, (28, 33): 14})]
    return p + shift(h, 0, f)


def terreon(f=0):
    """a desert fox: huge ears, a mane like a dune, cave paintings"""
    w = 4 * f
    p = [B([(44, 50), (50, 47), (54, 40), (52, 32 - f), (55, 25 - f), (61, 29 - f), (62.6, 40), (58, 52), (49, 58), (43, 57)], 'fur')]
    p += [B([(52, 33 - f), (55, 25 - f), (61, 29 - f), (62, 35), (57, 33)], 'cream', sep=False), T([(47, 53, .9), (55, 48, .9), (58, 40, .9)], 'acc', sep=False)]
    p += body('sit', foot='acc')
    p += [T([(38, 47, .8), (41.6, 50, .8)], 'acc', sep=False), T([(36, 50, .8), (39, 53, .7)], 'acc', sep=False), E(43, 56, 2.6, 2.6, 'acc', sep=False), E(43, 56, 1.3, 1.3, 'fur', sep=False)]
    h = [B([(15, 38), (22, 34), (31, 34), (37, 38), (36, 43), (31, 42), (29.6, 47), (24, 45), (21, 49), (17, 44)], 'cream'), T([(19, 41, .7), (26, 39.6, .7), (34, 40, .7)], 'sec', flat=9, sep=False)]
    h += ear(16, 23, -36 - w, 21, 13, inner='cream', peak=.52) + head(muzzle='cream')
    h += ear(26.6, 22.6, 40 + w, 24, 15, inner='cream', peak=.52)
    h += [F(20.4, 22.6, a, 6, 3.6, 'cream') for a in (-24, 14)] + [S({(17, 21): 7, (17, 22): 7, (22, 21): 7, (22, 22): 7, (27, 31): 7, (28, 31): 7, (27, 33): 7, (28, 33): 7})]
    return p + shift(h, 0, f)


def toxeon(f=0):
    """a poison frog's colours: rings, frilled ears, a drop at the tail"""
    p = [T([(46, 45, 3.2), (54, 46, 2.8), (58.4, 39, 2.4), (55, 31 - f, 2), (56, 26 - f, 1.6)], 'fur'), T([(54.8, 47, 2.9), (56.6, 44.8, 2.8)], 'sec', sep=False), T([(57.8, 37.4, 2.6), (56.6, 34.4, 2.4)], 'sec', sep=False)]
    p += [B([(56.4, 11 - f), (60.6, 20 - f), (60, 26 - f), (56, 28.4 - f), (52, 26 - f), (52, 20 - f)], 'acc'), E(54.4, 21 - f, 1, 1.8, 'wh', flat=15, sep=False)]
    p += body('stand', foot='acc')
    p += [E(38, 43.4, 3.2, 2.6, 'sec', sep=False), E(38, 43.4, 1.5, 1.1, 'fur', sep=False), E(47, 47, 2.9, 2.9, 'sec', sep=False), E(47, 47, 1.3, 1.3, 'fur', sep=False), G([(25.6, 53), (30, 53), (29.8, 55), (25.6, 55)], 'sec', sep=False)]
    h = [B([(17, 38), (23, 35), (31, 35), (35, 39), (32.4, 43), (30, 41.4), (28, 46), (25, 43), (21.4, 47), (19, 42)], 'acc')]
    h += [G([(15, 25), (6, 21), (5, 13 + f), (9.6, 16), (12, 10 + f), (14.4, 15.6), (18.6, 13), (19, 22)], 'acc'), G([(14, 23), (8, 19), (11.4, 17), (17, 20)], 'sec', sep=False)]
    h += head(muzzle='cream')
    h += [G([(26, 21.6), (27, 10.6 + f), (31, 14.4), (34.6, 8.6 + f), (36.6, 14.6), (42.6, 13 + f), (40, 21), (32, 27)], 'acc'), G([(28.4, 21), (30.6, 16), (36, 16.4), (36, 20), (31, 24)], 'sec', sep=False)]
    h += [E(20.6, 21.4, 2.4, 1.8, 'sec', sep=False), E(20.6, 21.4, 1, .8, 'fur', sep=False), S({(27, 31): 10, (28, 31): 10, (28, 32): 10})]
    return p + shift(h, 0, f)


def soneon(f=0):
    """a melody: bells for ears, a clef for a tail"""
    p = [T([(45, 44, 2.6), (53, 47, 2.4), (59, 41, 2.2), (57, 33 - f, 2), (50.6, 34 - f, 1.8), (51, 40 - f, 1.6), (55, 40.6 - f, 1.4)], 'acc', group='t')]
    p += [T([(57, 34 - f, 2), (51.6, 24 - f, 1.8), (53, 13 - f, 1.6), (57.4, 10 - f, 1.5), (58.6, 16 - f, 1.4), (52, 25 - f, 1.3), (48, 31 - f, 1.2)], 'acc', group='t')]
    p += body('stand', foot='acc')
    p += [T([(35, 45, .7), (38, 41.6, .7), (41, 45, .7), (44, 41.6, .7), (47, 45, .7)], 'sec', sep=False)]
    h = [G([(16, 40), (19, 34), (30, 33), (36, 33.6), (34, 37), (39, 38.4), (33.4, 41), (36, 45.6), (29.6, 44.4), (28.6, 50), (24.4, 45.4), (20.6, 49), (19.6, 43.4)], 'cream'), T([(20, 41, .7), (24, 39, .7), (28, 41.6, .7), (32, 38.6, .7)], 'sec', sep=False)]
    # trumpets
    h += [T([(17, 23, 1.6), (13, 16, 2), (8.6, 10.6, 3.6)], 'fur'), E(7, 8.8 + f, 4.8, 3, 'acc', rot=-40), E(6.6, 8.4 + f, 3, 1.6, 'dark', rot=-40, flat=2)]
    h += head(muzzle='cream')
    h += [T([(26, 22, 1.8), (30, 14.6, 2.3), (35.6, 9.4, 4)], 'fur'), E(37.6, 7.6 + f, 5.6, 3.4, 'acc', rot=40), E(38.2, 7 + f, 3.6, 1.9, 'dark', rot=40, flat=2)]
    h += [T([(20, 22.4, 1), (18.6, 16.6, .9), (21.6, 14, .8)], 'acc'), E(19.8, 23, 1.8, 1.5, 'acc')]
    h += [S({(28, 31): 10, (28, 32): 10, (28, 33): 10, (27, 34): 10, (26, 34): 10, (29, 31): 10})]
    return p + shift(h, 0, f)


def zephyreon(f=0):
    """the wind: wings for ears, a cloud for a tail"""
    w = 8 * f
    p = [E(50, 38 - f, 4.6, 4, 'cream', group='c'), E(54, 32 - f, 5.4, 5, 'cream', group='c'), E(59, 26 - f, 4, 4, 'cream', group='c'), E(49.6, 31 - f, 4, 3.6, 'cream', group='c'), E(54.6, 24 - f, 3.6, 3, 'cream', group='c')]
    p += body('dash', foot='cream')
    p += [F(38, 39, a, 15, 6, 'acc', peak=.6) for a in (54 - w, 70 - w, 86 - w)]
    h = []
    for a, l in ((60, 13), (86, 13), (112, 12), (140, 11)):
        h += [F(27, 34, a, l, 7, 'cream', peak=.62)]
    h += tuft(23, 37, (210, 186, 162), 10, 6.6, 'cream', 'front', .55)
    for a, l in ((-74, 10), (-54, 14), (-34, 17)):
        h += [F(16, 23, a - w * .7, l, 5.4, 'acc' if a != -54 else 'fur', peak=.6)]
    h += head(muzzle='cream')
    for a, l in ((80, 12), (62, 17), (44, 21), (28, 22)):
        h += [F(26.6, 23, a + w * .7, l, 6.4, 'acc' if a in (62, 28) else 'fur', peak=.6)]
    h += [F(20, 22.6, a, 7.6, 4, 'cream') for a in (-30, 2)] + [S({(27, 32): 7, (28, 32): 7, (28, 33): 7})]
    return p + shift(h, 0, f)


PALS = {
 'VALOREON': (P('341812', '5e2c1e 944a2c c26e3e e69c62', '8c1428 cc2838 f05c50', '6e3a30 d08068', 'c0a890 f2e6d0', 'a86410 f8c848'), P('1a2230', '28384e 40587c 5c80a6 90b4d0', '96700c d8a81c fad85c', '34486a 86a4cc', 'b4b4c4 f0f0f6', '9c2430 f86c60')),
 'PHANTEON': (P('121432', '20265c 343e88 4e5cb0 7888d2', '3c5cc4 5ca0ec 9cdcfc', '88e0f0 e0fcff', '6070b8 a8b8ec', 'b02c88 ff80d0'), P('201028', '40204c 643874 885498 b080c0', '288c60 48cc88 98f4b8', '90f0a8 e8ffe0', '8c60a8 d0b0e4', 'b88410 ffe060')),
 'DRACEON': (P('102c24', '18503c 247c54 38a870 74d098', '946010 d49c24 f8d060', '702818 c05038', 'c4a468 f8e8b0', 'a41c20 f85c48'), P('241430', '40245c 643c8c 885cb8 b48cdc', '8c1c34 d03c50 f88080', '342054 7850a8', 'c0a8b0 f8e8ec', '186c6c 58d8c8')),
 'CHITINEON': (P('201c30', '3c3448 5c5068 807290 aca0b8', '0c5c4c 189874 5cdc98', 'a03c78 ec80b0', 'a8c8d0 e8fcfc', 'a87008 ffd438'), P('2c1c10', '4c3420 745034 9c744c c8a478', '8c1c1c d43c28 fc8848', '306898 74b8e4', 'd4c8a8 fcf8e0', '2c7828 90e058')),
 'FERREON': (P('1c2230', '404c60 6c7c92 9cacbe d0dae4', '8c6410 cc9c2c f8d86c', '34405c 5c6c8c', 'b4c0cc f4f8fc', 'a01c28 f85850'), P('2c1c14', '6c4020 a46830 d49848 f8d088', '1c4870 2c78ac 68b4e0', '503020 805030', 'd8c090 fcf4d0', '186848 50d090')),
 'LITHOREON': (P('20202c', '3c4050 5c6276 848a9c b4bac8', '10684c 28a874 7ce8ac', 'c43c80 f890b8', '9c9ca8 d8d8e0', '187858 7cf8b0'), P('2c2018', '54402c 806448 a88c68 d0b890', '244c98 3c80d4 88c4fc', 'b88414 fce068', 'b4a08c ece0cc', '20589c 80ccfc')),
 'TERREON': (P('3c2414', '8c5c2c bc8840 e0b464 f8dc98', '6c2c18 a44c28 cc7840', 'b89868 dcc090', 'd8b888 fcf4d8', '146078 48c4d4'), P('30202c', '785058 a87478 d0a09c f0cec0', '2c3064 485098 7480c4', 'b0a0a8 d4c4cc', 'd4c4cc fcf4f8', '8c4c10 f8b83c')),
 'TOXEON': (P('24103c', '441c68 6c3098 9450c0 be88e0', '7c1868 bc3898 f078c4', '84a008 d8f030', 'b090c4 ecd8f4', '587c04 d0f82c'), P('0c2830', '10485c 1c7088 309cb0 74ccd4', '943c08 dc7018 fcac50', 'b83020 f87048', '90b8c0 dcf4f4', 'a03008 fc9040')),
 'SONEON': (P('30143c', '6c3480 9854a8 c480cc e8b4e4', '946008 dca020 fcdc6c', '187c98 58d0e0', 'd4b4d4 fcf0fc', '107090 60e0f0'), P('142838', '286078 3c8ca0 64b8c4 a4e0e0', '8c2038 d04860 fc94a0', '9c6010 f8bc48', 'b4ccd0 f0fcfc', '94304c fc8898')),
 'ZEPHYREON': (P('182c50', '3868a4 5498d0 84c4ec bce4fc', '2850a0 4880d8 88b8f8', '906010 f0c048', 'b4cce4 fcfcff', '8c5808 f8c83c'), P('402030', '98485c cc7080 f0a0a0 fccccc', '9c4c18 e08838 fcc070', '2c6890 70bce8', 'e4c8c4 fffcf4', '1c5c84 58b8e8')),
}
FN = dict(VALOREON=valoreon, PHANTEON=phanteon, DRACEON=draceon, CHITINEON=chitineon, FERREON=ferreon, LITHOREON=lithoreon, TERREON=terreon, TOXEON=toxeon, SONEON=soneon, ZEPHYREON=zephyreon)
FORMS = {k: (FN[k], *PALS[k], MATS) for k in FN}
