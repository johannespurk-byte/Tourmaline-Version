#!/usr/bin/env python3
"""Tourmaline: paints the stages of the raid screens (before and after a raid), one for each arena.
   -> graphics/tourmaline_raid/{den,mega,tera,dynamax,primal}.png with _pal.bin and _map.bin (see make_ui_art.py)
   Usage: python3 dev_scripts/tourmaline/make_raid_screens.py [names]

Behind the boss is a portal. Its tiles use palette 0: colours 1-8 are a circle that raid_screen.c turns in
every frame, in the colours of the aura of the boss; 9-15 belong to the scene around it. The scene itself
has the other palettes."""
import math, os, random, sys
import numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import make_ui_art as ui
from make_ui_art import BAYER, H, Layer, S, W, best_palette, crystal_shape, grad, grid, img, small

OUT = 'graphics/tourmaline_raid'
CX, CY, RAD, STEPS = 56, 76, 37, 8      # RAID_PIC_X, RAID_PIC_Y in boss_internal.h
PALS = 4                                # of the scene


def floor(a, horizon, near, far, lines, every=17):
    """a floor in perspective, its lines run to the portal"""
    x, y = grid()
    d = np.clip((y - horizon) / (H - horizon), 0, 1)
    c = grad([(0, far), (1, near)], d ** .7)
    depth = 1 / (d + .09)
    u = (x - CX) * depth / every
    v = depth * 2.6
    edge = np.minimum(np.abs(u - np.round(u)) / depth * 9, np.abs(v - np.round(v)) * 5 * (d + .1))
    c = c + np.clip(1 - edge * 6, 0, 1)[..., None] * np.array(lines)
    return np.where((y > horizon)[..., None], c, a)


def glow(im, x, y, r, color, a=150, ry=None):
    l = Layer(im); l.e(x, y, r, color + (a,), ry=ry); return l.done(r / 2.2)


def beams(im, color, seed, a=34):
    l = Layer(im); rnd = random.Random(seed)
    for i in range(7):
        x = rnd.uniform(-10, 130); w = rnd.uniform(4, 13)
        l.p(((CX + (x - CX) * .3 - w * .2, 0), (CX + (x - CX) * .3 + w * .3, 0), (x + w, 118), (x - w, 118)), color + (a,))
    return l.done(1.2)


def pedestal(im, top, side, rim, light):
    """a round stage with a shining edge; the boss floats above it"""
    l = Layer(im); l.e(CX, 123, 62, (0, 0, 0, 170), ry=13); im = l.done(3)
    l = Layer(im)
    for k, (r, y, h) in enumerate(((56, 119, 7), (46, 112, 7))):
        l.e(CX, y + h, r, side + (255,), ry=r * .2)
        l.r(CX - r, y, CX + r, y + h, side + (255,))
        for i in range(13):                     # blocks in its side
            t = math.pi * (i + .5) / 13
            l.l(((CX + r * math.cos(t), y + r * .2 * math.sin(t)), (CX + r * math.cos(t), y + h + r * .2 * math.sin(t))), tuple(int(c * .55) for c in side) + (255,), .8)
        l.e(CX, y, r, top + (255,), rim + (255,), 1.3, ry=r * .2)
        l.e(CX, y, r - 6, None, light + (200 if k else 90,), 1, ry=(r - 6) * .2)
    im = l.done()
    return glow(im, CX, 112, 34, light, 90, ry=6)


def ring(im, stone, rim):
    """the frame of the portal"""
    l = Layer(im); l.e(CX, CY, RAD + 9, (0, 0, 0, 150)); im = l.done(4)
    l = Layer(im)
    l.e(CX, CY, RAD + 5, tuple(int(c * .5) for c in stone) + (255,))
    l.e(CX, CY, RAD + 4.2, stone + (255,))
    l.e(CX, CY, RAD + 1.6, tuple(int(c * .45) for c in stone) + (255,))
    for i in range(16):
        t = i * math.tau / 16 + .1
        q = [(CX + r * math.cos(t + w), CY + r * math.sin(t + w)) for r, w in ((RAD + 1.6, -.02), (RAD + 4.4, -.02), (RAD + 4.4, .02), (RAD + 1.6, .02))]
        l.p(q, tuple(int(c * .45) for c in stone) + (255,))
    for i in range(8):
        t = i * math.tau / 8 + math.pi / 8
        x, y = CX + (RAD + 3) * math.cos(t), CY + (RAD + 3) * math.sin(t)
        l.p(((x, y - 3.4), (x + 2.8, y), (x, y + 3.4), (x - 2.8, y)), rim + (255,), (255, 255, 255, 220), .5)
    return l.done()


def den():
    x, y = grid(); rnd = random.Random(4)
    im = img(grad([(0, (126, 62, 58)), (.35, (70, 30, 62)), (1, (18, 10, 34))], np.hypot(x - CX, (y - 70) * 1.2) / 150))
    im = beams(im, (255, 196, 110), 3)
    for k, (c, amp) in enumerate((((58, 26, 58), 26), ((36, 17, 44), 15), ((18, 9, 27), 6))):       # rock from above and from the side
        l = Layer(im)
        pts = [(0, 0)]
        for i in range(0, 25):
            pts.append((i * 10, 4 + amp * .5 + rnd.random() * amp + (18 - 5 * k) * abs(i * 10 - CX) / 120))
        l.p(pts + [(240, 0)], c + (255,))
        for side in (0, 1):
            pts = [(240 * side, 0)]
            for i in range(0, 15):
                w = (34 - 9 * k) * (.5 + .7 * rnd.random()) * (1.5 - .8 * math.sin(i / 14 * math.pi)) * (1.9 if side else .6)
                pts.append((abs(240 * side - w), i * 9))
            l.p(pts + [(240 * side, 126)], c + (255,))
        im = l.done()
    a = floor(np.asarray(im).astype(float), 98, (30, 15, 34), (104, 52, 56), (36, 20, 14), 30)
    im = img(a); l = Layer(im)
    for xx, h, w, lean in ((4, 30, 5, -4), (13, 20, 4, 2), (106, 26, 5, 5), (114, 40, 6, 7), (226, 44, 8, 6), (212, 24, 5, -3)):
        crystal_shape(l, xx, 118, h, w, lean, ((120, 30, 70), (206, 64, 92), (255, 168, 120), (255, 226, 190)))
    return pedestal(ring(l.done(), (122, 84, 92), (255, 190, 90)), (112, 74, 84), (62, 38, 58), (232, 170, 120), (255, 196, 110))


def mega():
    x, y = grid()
    im = img(grad([(0, (28, 16, 66)), (.5, (92, 34, 110)), (.72, (226, 92, 150)), (1, (255, 176, 150))], y / 104 + np.sin(x / 40) * .02))
    l = Layer(im); rnd = random.Random(8)
    for i in range(60):
        l.e(rnd.uniform(0, 240), rnd.uniform(0, 62), rnd.choice((.5, .6, .9)), (255, 236, 255, rnd.randint(90, 230)))
    for k in range(2):                                                                        # the helix of the mega evolution in the sky
        for i in range(120):
            t = i / 5 + k * math.pi
            l.e(i * 2.1, 26 + 11 * math.sin(t) + i * .1, 1.2 + .7 * math.cos(t), ((255, 128, 200), (96, 226, 220))[k] + (int(150 + 90 * math.cos(t)),))
    im = l.done(.3); l = Layer(im)
    for c, base, amp, f in (((98, 44, 108), 84, 9, 26), ((58, 28, 82), 92, 7, 17)):
        l.p([(0, 130)] + [(i * 4, base - amp * abs(math.sin(i * 4 / f)) - amp * .5 * math.sin(i * 4 / 9)) for i in range(61)] + [(240, 130)], c + (255,))
    im = l.done()
    im = img(floor(np.asarray(im).astype(float), 97, (26, 20, 56), (118, 54, 116), (36, 44, 50), 22)); l = Layer(im)
    for xx, h, w in ((3, 62, 9), (110, 66, 9), (134, 44, 7), (232, 78, 11), (206, 50, 8), (174, 38, 6)):   # standing stones with runes
        b = 101 + h / 5
        l.p(((xx - w, b), (xx - w * .8, b - h), (xx + w * .2, b - h - 5), (xx + w * .9, b - h + 2), (xx + w, b)), (62, 46, 92, 255), (28, 18, 50, 255), .8)
        l.p(((xx + w * .2, b), (xx + w * .2, b - h - 5), (xx + w * .9, b - h + 2), (xx + w, b)), (40, 28, 68, 255))
        for i in range(int(h / 13)):
            yy = b - 9 - i * 12
            l.p(((xx - w * .3, yy - 4), (xx, yy), (xx - w * .3, yy + 4), (xx - w * .6, yy)), None, (110, 240, 226, 255), .9)
    return pedestal(ring(l.done(), (118, 92, 150), (110, 240, 226)), (98, 72, 134), (52, 36, 84), (210, 150, 230), (110, 240, 226))


def tera():
    x, y = grid(); rnd = random.Random(12)
    im = img(grad([(0, (120, 226, 226)), (.3, (44, 130, 168)), (.7, (22, 56, 110)), (1, (10, 20, 56))], np.hypot(x - CX, (y - 76) * 1.1) / 165))
    im = beams(im, (200, 255, 250), 9, 40)
    for k, (c, n, hh) in enumerate((((( 24, 74, 120), (34, 102, 146), (60, 146, 180), (110, 196, 216)), 15, 74), (((16, 48, 96), (28, 82, 134), (70, 158, 196), (170, 238, 240)), 11, 56))):
        l = Layer(im)
        for i in range(n):
            xx = i * 246 / (n - 1) + rnd.uniform(-6, 6)
            h = hh * (.5 + .7 * rnd.random()) * (.6 + .6 * min(1, abs(xx - CX) / 70))
            crystal_shape(l, xx, 112, h, h * .13 + 3, rnd.uniform(-9, 9), c)
            crystal_shape(l, xx + rnd.uniform(-8, 8), -4, -h * .5, h * .1 + 3, rnd.uniform(-5, 5), c)
        im = l.done()
    im = img(floor(np.asarray(im).astype(float), 99, (10, 26, 62), (50, 128, 158), (40, 66, 66), 24)); l = Layer(im)
    g = ((34, 86, 150), (64, 160, 200), (176, 246, 240), (255, 255, 255))
    p = ((140, 40, 120), (226, 84, 160), (255, 190, 220), (255, 255, 255))
    for xx, h, w, lean, c in ((2, 46, 7, -5, g), (12, 26, 5, 3, p), (104, 24, 5, 3, p), (113, 48, 8, 6, g), (232, 58, 10, 6, g), (216, 30, 6, -5, p), (150, 22, 5, 3, g)):
        crystal_shape(l, xx, 120, h, w, lean, c)
    return pedestal(ring(l.done(), (96, 152, 186), (255, 255, 255)), (84, 150, 182), (34, 72, 120), (200, 250, 250), (190, 255, 248))


def dynamax():
    x, y = grid(); rnd = random.Random(5)
    w = np.sin(x / 23 + y / 9) * 2.4 + np.sin(y / 5 - x / 31) * 1.8 + np.sin((x + y) / 7)
    im = img(grad([(0, (34, 8, 40)), (.4, (120, 14, 60)), (.7, (214, 40, 78)), (1, (255, 120, 104))], y / 88 + w * .035))
    l = Layer(im)
    for side in (0, 1):
        X = (lambda v: 240 - v) if side else (lambda v: v)
        l.p([(X(v), yy) for v, yy in ((0, 34), (30, 46), (70, 54), (122, 57), (122, 100), (0, 100))], (48, 16, 52, 255))
        for row in range(7):                                                                  # the crowd
            for i in range(44):
                v = i * 2.8 + row % 2 * 1.4
                top = 38 + row * 7 + (v / 122) ** .6 * (19 - row * 2.4)
                l.e(X(v), top + rnd.random(), 1.25, rnd.choice(((118, 42, 84), (156, 58, 96), (86, 30, 74), (226, 120, 130), (255, 210, 170), (70, 60, 130))) + (255,))
        l.p([(X(v), yy) for v, yy in ((0, 88), (122, 84), (122, 99), (0, 103))], (30, 12, 44, 255))
        for i in range(6):
            l.p([(X(v), yy) for v, yy in ((3 + i * 20, 91 - i * .5), (19 + i * 20, 90.6 - i * .5), (19 + i * 20, 97 - i * .5), (3 + i * 20, 98 - i * .5))], ((240, 60, 90), (255, 200, 90), (110, 120, 236))[i % 3] + (255,))
    for xx in (24, 92, 150, 214):                                                             # floodlights
        l.l(((xx, 46), (xx, 16)), (26, 10, 40, 255), 2)
        l.r(xx - 9, 8, xx + 9, 18, (40, 20, 58, 255), 1)
        for i in range(6):
            l.e(xx - 6 + i % 3 * 6, 10.6 + i // 3 * 5, 1.9, (255, 250, 226, 255))
    im = l.done()
    for xx in (24, 92, 150, 214):
        im = glow(im, xx, 13, 15, (255, 214, 190), 120)
    im = img(floor(np.asarray(im).astype(float), 99, (52, 12, 48), (176, 40, 82), (80, 50, 50), 40)); l = Layer(im)
    l.e(CX, 124, 92, None, (255, 190, 190, 210), 1.3, ry=19)
    return pedestal(ring(l.done(), (120, 56, 92), (255, 90, 110)), (140, 48, 84), (70, 18, 58), (255, 150, 150), (255, 110, 120))


def primal():
    x, y = grid(); rnd = random.Random(2)
    k = np.clip((x - 90) / 90, 0, 1)[..., None]
    a = grad([(0, (28, 10, 24)), (.5, (132, 30, 26)), (1, (255, 150, 60))], y / 100) * (1 - k) + grad([(0, (10, 18, 48)), (.5, (20, 62, 120)), (1, (90, 180, 220))], y / 100) * k
    a += (np.sin(x / 19 + np.sin(y / 8) * 2) * np.sin(y / 11 + x / 50))[..., None] * 12
    im = img(a); l = Layer(im)
    for px0, h, w in ((14, 66, 50), (100, 50, 40)):                                            # volcanoes
        l.p(((px0 - w, 108), (px0 - 8, 108 - h), (px0 + 8, 108 - h), (px0 + w, 108)), (54, 20, 30, 255))
        l.p(((px0 + 2, 108 - h), (px0 + 8, 108 - h), (px0 + w, 108), (px0 + w * .4, 108)), (34, 12, 24, 255))
        for i in range(3):
            xx = px0 + (i - 1) * 5
            l.l([(xx + (i - 1) * t * 4 + math.sin(t * 2 + i) * 2, 108 - h + t * h / 8) for t in range(8)], (255, 130, 40, 255), 2)
            l.l([(xx + (i - 1) * t * 4 + math.sin(t * 2 + i) * 2, 108 - h + t * h / 8) for t in range(8)], (255, 226, 120, 255), .8)
    for i in range(4):                                                                        # waves
        b = 74 + i * 9
        pts = [(126 + j * 2, b - (10 - i) * abs(math.sin((j * 2 + i * 13) / 17)) ** .7 * min(1, j / 14)) for j in range(58)]
        l.p([(122, 130)] + pts + [(240, 130)], ((22, 66, 124), (30, 92, 156), (26, 78, 142), (18, 54, 108))[i] + (255,))
        l.l(pts, (150, 226, 246, 230), 1)
    im = l.done()
    for xx, h in ((14, 66), (100, 50)):
        im = glow(im, xx, 106 - h, 14, (255, 150, 50), 170)
    im = img(floor(np.asarray(im).astype(float), 100, (24, 14, 28), (96, 46, 40), (70, 30, 10), 26)); l = Layer(im)
    for i in range(46):
        l.e(rnd.uniform(0, 122), rnd.uniform(4, 100), rnd.choice((.6, .9, 1.2)), (255, rnd.randint(120, 220), 70, 220))
    return pedestal(ring(l.done(), (108, 78, 78), (255, 150, 50)), (104, 70, 72), (50, 28, 40), (255, 176, 96), (255, 160, 70))


# ---------------------------------------------------------------- the patterns in the portal: places in the circle of colours

R = random.Random(18)
CELLS = [(R.uniform(CX - RAD, CX + RAD), R.uniform(CY - RAD, CY + RAD), R.uniform(0, STEPS), R.uniform(0, math.tau)) for _ in range(13)]


def p_den(x, y, d, a):
    return a / math.tau * 6 * STEPS + math.sin(d / 8) * 1.5


def p_mega(x, y, d, a):
    return a / math.tau * 3 * STEPS + math.log(d + 4) * 9


def p_tera(x, y, d, a):
    near = sorted((math.hypot(x - c[0], (y - c[1]) * 1.15), c) for c in CELLS)[:2]
    c = near[0][1]
    side = int(((math.atan2(y - c[1], x - c[0]) + c[3]) % math.tau) / math.tau * 5)
    return c[2] * .6 + side * .9 + near[0][0] / 9


def p_dynamax(x, y, d, a):
    return a / math.tau * 2 * STEPS + d / 4 + (math.sin(x / 9 + y / 12) + math.sin(y / 6 - x / 14)) * 1.3


def p_primal(x, y, d, a):
    return (y + math.sin(x / 7) * 3 + math.sin(x / 4 + y / 9) * 1.5) / 4 + math.sin(x / 15 + y / 20) * 3


SCENES = {'den': (den, p_den), 'mega': (mega, p_mega), 'tera': (tera, p_tera), 'dynamax': (dynamax, p_dynamax), 'primal': (primal, p_primal)}


def convert(name, pic, pattern):
    a = small(pic)
    yy, xx = np.mgrid[0:H, 0:W]
    inside = np.hypot(xx + .5 - CX, yy + .5 - CY) < RAD + .6
    # the pedestal stands in front of the portal
    inside &= ~(((xx + .5 - CX) / 46) ** 2 + ((yy + .5 - 112) / 9.2) ** 2 < 1) & (yy < 112)
    tile = lambda m: m.reshape(20, 8, 30, 8, *m.shape[2:]).swapaxes(1, 2).reshape(600, 64, *m.shape[2:])
    tiles, ins = tile(a), tile(inside)
    portal = ins.any(1)
    which = np.zeros(600, int)
    # the scene
    free = np.flatnonzero(~portal); t = tiles[free]
    feat = np.concatenate([t.mean(1), t.std(1)], 1)
    cent = feat[np.argsort(feat[:, :3].sum(1))[np.linspace(0, len(free) - 1, PALS).astype(int)]]
    k = ((feat[:, None] - cent[None]) ** 2).sum(-1).argmin(1)
    for _ in range(6):
        pals = [best_palette(t[k == i].reshape(-1, 3), i) if (k == i).any() else best_palette(t[:4].reshape(-1, 3), i) for i in range(PALS)]
        k = np.stack([((t[:, :, None] - p[None, None]) ** 2).sum(-1).min(-1).sum(-1) for p in pals], 1).argmin(1)
    which[free] = k + 1
    # the seven colours around the portal
    u = tiles[portal][~ins[portal]]
    full = best_palette(u, 1)
    w = np.array([((u[:, None] - full[None]) ** 2).sum(-1).argmin(1) == i for i in range(15)]).sum(1)
    near = list(full)
    while len(near) > 7:                        # join the two that are the most alike
        n = len(near); best = min(((((near[i] - near[j]) ** 2).sum() * min(w[i], w[j]), i, j) for i in range(n) for j in range(i)))
        _, i, j = best
        near[j] = (near[i] * w[i] + near[j] * w[j]) / max(1, w[i] + w[j]); w[j] += w[i]
        near.pop(i); w = np.delete(w, i)
    near = np.array(near)
    b = np.tile(BAYER, (2, 2)).reshape(64)
    v = np.zeros((600, 64), 'uint8')
    for i in range(600):
        p = np.round(near if portal[i] else pals[which[i] - 1])
        v[i] = ((tiles[i][:, None] + b[:, None, None] * 1.6 - p[None]) ** 2).sum(-1).argmin(1) + (9 if portal[i] else 1)
    v = v.reshape(20, 30, 8, 8).swapaxes(1, 2).reshape(H, W)
    for y, x in zip(*np.nonzero(inside)):
        dx, dy = x + .5 - CX, y + .5 - CY
        v[y, x] = 1 + int(math.floor(pattern(x, y, math.hypot(dx, dy), math.atan2(dy, dx)) + BAYER[y % 4, x % 4] + .5)) % STEPS
    circle = [(31 * i / STEPS, 12, 31 - 31 * i / STEPS) for i in range(STEPS)]
    allp = [np.vstack([circle, np.round(near)])] + [np.round(p) for p in pals]
    im = Image.fromarray(v, 'P'); im.putpalette([0, 0, 0] + [int(c * 255 / 31) for c in allp[0].reshape(-1)])
    im.save('%s/%s.png' % (OUT, name), bits=4)
    words = []
    for p in allp:
        words += [0] + [r | g << 5 | bl << 10 for r, g, bl in np.clip(p, 0, 31).astype(int)]
    np.array(words, '<u2').tofile('%s/%s_pal.bin' % (OUT, name))
    which.astype('uint8').tofile('%s/%s_map.bin' % (OUT, name))
    return v, which, allp


if __name__ == '__main__':
    os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
    for n, (scene, pattern) in SCENES.items():
        if len(sys.argv) > 1 and n not in sys.argv[1:]:
            continue
        v, which, pals = convert(n, scene(), pattern)
        if os.environ.get('SHEET'):             # how it looks in the game
            full = np.zeros((H, W, 3), 'uint8')
            for i in range(600):
                y, x = i // 30 * 8, i % 30 * 8
                full[y:y + 8, x:x + 8] = np.vstack([[0, 0, 0], pals[which[i]]])[v[y:y + 8, x:x + 8]] / 31 * 255
            Image.fromarray(full).resize((480, 320), 0).save('%s/%s.png' % (os.environ['SHEET'], n))
        print(n)
