#!/usr/bin/env python3
"""Tourmaline: paints the backgrounds of the full-screen menus (src/tourmaline/ui_kit.c).

Each picture is painted four times as large in true colour, made small and then given a few palettes
of 15 colours; every tile of 8x8 uses one of them. Writes for each one to graphics/tourmaline_ui:
  NAME.png      the picture as 4-bit indices (30x20 tiles)
  NAME_pal.bin  its palettes, NAME_map.bin the number of the palette of each tile
"crystal" has one palette only, a ramp that the game tints in the colour of the screen.
Usage: python3 dev_scripts/tourmaline/make_ui_art.py [names]"""
import math, os, random, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

OUT = 'graphics/tourmaline_ui'
S, W, H = 4, 240, 160
BAYER = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]) / 16 - .47


def grad(stops, t):
    """colours along t (0..1); stops: [(place, (r, g, b))]"""
    t = np.clip(t, 0, 1)
    xs = [s[0] for s in stops]
    return np.stack([np.interp(t, xs, [s[1][k] for s in stops]) for k in range(3)], -1)


def grid():
    y, x = np.mgrid[0:H * S, 0:W * S]
    return x / S, y / S


def img(a):
    return Image.fromarray(np.clip(a, 0, 255).astype('uint8'), 'RGB')


class Layer:
    """something drawn over a picture, with its own alpha"""
    def __init__(self, base):
        self.base, self.im = base, Image.new('RGBA', base.size, (0, 0, 0, 0))
        self.d = ImageDraw.Draw(self.im)

    def p(self, pts, fill=None, line=None, width=1):
        pts = [(x * S, y * S) for x, y in pts]
        if fill:
            self.d.polygon(pts, fill)
        if line:
            self.d.line(pts + [pts[0]], line, int(width * S), joint='curve')

    def l(self, pts, color, width=1):
        self.d.line([(x * S, y * S) for x, y in pts], color, max(1, int(width * S)), joint='curve')

    def e(self, x, y, r, fill=None, line=None, width=1, ry=None):
        ry = r if ry is None else ry
        self.d.ellipse([(x - r) * S, (y - ry) * S, (x + r) * S, (y + ry) * S], fill, line, int(width * S))

    def r(self, x0, y0, x1, y1, fill=None, radius=0, line=None, width=1):
        self.d.rounded_rectangle([x0 * S, y0 * S, x1 * S - 1, y1 * S - 1], radius * S, fill, line, int(width * S))

    def done(self, blur=0):
        if blur:
            self.im = self.im.filter(ImageFilter.GaussianBlur(blur * S))
        return Image.alpha_composite(self.base.convert('RGBA'), self.im).convert('RGB')


def crystal_shape(l, x, base, height, width, lean, c, a=255):
    """a crystal that stands at x; c = (dark, mid, light, edge)"""
    top = (x + lean, base - height)
    left, right = (x - width, base), (x + width, base)
    sl, sr = (x - width + lean * .7, base - height * .7), (x + width + lean * .7, base - height * .76)
    mid, mt = (x - width * .2, base), (x - width * .2 + lean * .8, base - height * .63)
    l.p((left, sl, mt, mid), c[1] + (a,)); l.p((mid, mt, sr, right), c[0] + (a,))
    l.p((sl, top, mt), c[2] + (a,)); l.p((top, sr, mt), c[1] + (a,))
    l.l((top, mt, mid), c[3] + (a,), .7); l.l((left, sl, top, sr, right), c[3] + (a // 2,), .6)


# ---------------------------------------------------------------- the pictures

def dex():
    """the Pokédex itself: a red case around a dark screen with a scanner"""
    x, y = grid()
    r = np.hypot(x - 52, y - 72)
    a = grad([(0, (18, 92, 104)), (.35, (10, 52, 70)), (1, (5, 14, 32))], r / 190)
    # hexagons
    q = 9.0
    u, v = x / (q * 1.732), y / (q * 1.5)
    row = np.floor(v)
    cx = (np.floor(u + (row % 2) / 2) + .5 - (row % 2) / 2) * q * 1.732
    best = np.full(x.shape, 1e9); second = best.copy()
    for dr in (-1, 0, 1):
        for dc in (-1, 0, 1):
            rr = row + dr
            hx = (np.floor(u + (rr % 2) / 2) + dc + .5 - (rr % 2) / 2) * q * 1.732
            hy = (rr + .5) * q * 1.5
            d = np.hypot(x - hx, y - hy)
            second = np.where(d < best, best, np.minimum(second, d)); best = np.minimum(best, d)
    edge = np.clip(1.6 - (second - best), 0, 1)
    a = a + edge[..., None] * np.array([6, 34, 40]) * np.clip(1.3 - r / 180, .25, 1)[..., None]
    im = img(a)
    l = Layer(im)
    for rad, al in ((50, 90), (42, 60), (30, 50)):
        l.e(52, 72, rad, line=(70, 230, 214, al), width=.8)
    for k in range(48):
        t = k * math.tau / 48
        n = 54 if k % 4 else 57
        l.l(((52 + 51 * math.cos(t), 72 + 51 * math.sin(t)), (52 + n * math.cos(t), 72 + n * math.sin(t))), (70, 230, 214, 110), .7)
    l.l(((0, 72), (104, 72)), (70, 230, 214, 40), .6); l.l(((52, 18), (52, 126)), (70, 230, 214, 40), .6)
    im = l.done()
    # the case
    l = Layer(im)
    def bar(y0, y1):
        for k in range((y1 - y0) * S):
            t = k / ((y1 - y0) * S)
            c = grad([(0, (255, 120, 104)), (.12, (226, 50, 54)), (.7, (176, 24, 42)), (1, (112, 10, 32))], np.array(t))
            l.d.line([(0, y0 * S + k), (W * S, y0 * S + k)], tuple(int(v) for v in c) + (255,))
    bar(0, 17); bar(148, 160)
    l.p(((112, 0), (240, 0), (240, 17), (100, 17)), (96, 8, 28, 150))
    l.l(((113, 0), (101, 17)), (255, 130, 116, 200), .8)
    l.l(((0, 17.5), (240, 17.5)), (52, 4, 20, 255), 1)
    l.l(((0, 147.5), (240, 147.5)), (52, 4, 20, 255), 1)
    l.e(12, 9, 8, (240, 240, 244, 255)); l.e(12, 9, 6.6, (20, 80, 150, 255)); l.e(12, 9, 5.4, (52, 164, 240, 255)); l.e(10.3, 7, 2, (214, 244, 255, 255))
    for k, c in enumerate(((250, 72, 66), (252, 206, 70), (84, 224, 110))):
        l.e(25 + k * 7, 5, 2.4, (70, 6, 20, 255)); l.e(25 + k * 7, 5, 1.8, c + (255,)); l.e(24.5 + k * 7, 4.4, .6, (255, 255, 255, 255))
    return l.done(), 4


def passport():
    """the trainer card: a card that shimmers like a watermelon tourmaline"""
    x, y = grid()
    a = grad([(0, (30, 16, 44)), (1, (8, 6, 20))], np.hypot(x - 120, y - 80) / 150)
    a += ((np.floor(x / 4) + np.floor(y / 4)) % 2)[..., None] * 3
    im = img(a)
    l = Layer(im); l.r(8, 10, 236, 150, (0, 0, 0, 190), 8); im = l.done(3)
    t = (x * .8 + y * 1.1) / 330
    c = grad([(0, (248, 96, 150)), (.22, (196, 70, 160)), (.45, (104, 66, 168)), (.66, (40, 104, 160)), (.85, (34, 168, 146)), (1, (120, 232, 170))], t)
    wave = np.sin(x / 9 + np.sin(y / 17) * 2.2) * .5 + .5
    c = c * .62 + wave[..., None] ** 6 * 26
    for k, w in ((60, 10), (84, 4), (196, 16)):    # the shine
        band = np.clip(1 - np.abs(x + y * .6 - k * 1.25) / w, 0, 1)
        c += band[..., None] * 34
    card = img(c)
    mask = Image.new('L', card.size, 0)
    ImageDraw.Draw(mask).rounded_rectangle([4 * S, 4 * S, 236 * S, 146 * S], 7 * S, 255)
    im.paste(card, (0, 0), mask)
    l = Layer(im)
    # a big ball as a watermark
    l.e(206, 52, 46, line=(255, 255, 255, 34), width=5); l.l(((160, 52), (193, 52)), (255, 255, 255, 34), 5); l.l(((219, 52), (236, 52)), (255, 255, 255, 34), 5)
    l.e(206, 52, 13, line=(255, 255, 255, 40), width=4)
    l.r(4, 4, 236, 146, None, 7, (236, 236, 246, 255), 1.4); l.r(6.4, 6.4, 233.6, 143.6, None, 5.5, (70, 50, 96, 220), .8)
    l.r(8, 8, 232, 24, (16, 10, 34, 205), 4)
    l.r(8, 24, 232, 142, (14, 10, 32, 120), 4)
    return l.done(), 5


def journal():
    """the quest book: two pages on a desk of dark wood"""
    x, y = grid()
    rnd = np.random.default_rng(3)
    grain = np.sin(y * 1.3 + np.sin(x / 31) * 3 + np.sin(x / 7 + y) * .4) * 5
    a = np.array([64, 40, 34]) + grain[..., None] * np.array([1, .8, .6]) - (np.abs(x - 120) / 9)[..., None]
    a[(np.floor(y) % 40) == 0] -= 16
    im = img(a)
    l = Layer(im); l.r(7, 9, 240, 158, (0, 0, 0, 200), 4); im = l.done(2.5)
    l = Layer(im)
    l.r(3, 3, 237, 156, (78, 26, 46, 255), 5); l.r(3, 3, 237, 156, None, 5, (132, 54, 74, 255), 1)
    for px in ((6, 7), (234, 7), (6, 152), (234, 152)):
        l.p(((px[0] - 3, px[1] - 3), (px[0] + 3, px[1] - 3), (px[0] + 3, px[1] + 3), (px[0] - 3, px[1] + 3)), (226, 184, 92, 255))
    im = l.done()
    pa = np.array([240, 226, 196]) + rnd.normal(0, 1, (H, W)).repeat(S, 0).repeat(S, 1)[..., None] * 2.2
    spine = np.exp(-((x - 96) / 5.5) ** 2)
    pa = pa - spine[..., None] * np.array([64, 66, 66]) - (np.clip((np.abs(x - 120) - 100) / 14, 0, 1) ** 2)[..., None] * np.array([22, 28, 34])
    lines = ((np.floor(y) - 29) % 13 == 0) & (x > 102) & (y > 50)
    pa[lines] -= np.array([22, 18, 8])
    page = img(pa)
    mask = Image.new('L', page.size, 0)
    d = ImageDraw.Draw(mask)
    d.rounded_rectangle([7 * S, 6 * S, 96 * S, 153 * S], 3 * S, 255); d.rounded_rectangle([96 * S, 6 * S, 233 * S, 153 * S], 3 * S, 255)
    im.paste(page, (0, 0), mask)
    l = Layer(im)
    l.l(((96, 6), (96, 153)), (146, 118, 96, 255), .8)
    l.p(((218, 3), (227, 3), (227, 30), (222.5, 25), (218, 30)), (40, 176, 146, 255)); l.l(((219.2, 3), (219.2, 27)), (130, 240, 206, 255), .8)
    return l.done(), 4


def crystal():
    """one ramp only: crystals under slanted light; the game gives it its colour"""
    x, y = grid()
    t = .62 - np.hypot((x - 60) / 330, (y - 30) / 190)
    ang = np.arctan2(y + 30, x - 30)
    t = t + np.clip(np.cos(ang * 13), 0, 1) ** 3 * np.clip(.16 - y / 1500, 0, 1)
    im = img(np.clip(t, .05, .8)[..., None].repeat(3, -1) * 255)
    l = Layer(im)
    rnd = random.Random(11)
    g = lambda v: (v, v, v)
    spots = [(8, 62, 11, -6), (26, 40, 9, 4), (232, 74, 12, 7), (212, 46, 10, -4), (192, 28, 8, 3), (46, 24, 7, 3), (168, 18, 7, -3), (66, 16, 6, -2)]
    for px, h, w, lean in spots:
        crystal_shape(l, px, 160, h, w, lean, (g(34), g(70), g(112), g(166)), 235)
    for _ in range(34):
        px, py = rnd.randrange(240), rnd.randrange(120)
        l.e(px, py, rnd.choice((.5, .7, 1)), g(215) + (200,))
    return l.done(), 0


def workshop():
    """the options: glass over large cogs"""
    x, y = grid()
    a = grad([(0, (44, 30, 92)), (.5, (24, 20, 62)), (1, (9, 9, 28))], (x * .5 + y) / 260)
    im = img(a)
    l = Layer(im)

    def cog(cx, cy, r, teeth, c, turn=0):
        pts = []
        for k in range(teeth * 4):
            t = turn + k * math.tau / (teeth * 4)
            rr = r * (1.14 if k % 4 in (1, 2) else 1)
            pts.append((cx + rr * math.cos(t), cy + rr * math.sin(t)))
        l.p(pts, c)
        l.e(cx, cy, r * .62, (20, 18, 54, 255)); l.e(cx, cy, r * .5, c); l.e(cx, cy, r * .2, (20, 18, 54, 255))
    cog(214, 128, 42, 12, (62, 46, 122, 255)); cog(150, 158, 26, 9, (52, 40, 106, 255), .2); cog(236, 62, 24, 9, (52, 40, 106, 255), .1)
    cog(8, 150, 30, 10, (46, 36, 96, 255))
    im = l.done()
    l = Layer(im)
    for k in range(-4, 16):
        l.l(((k * 22, 160), (k * 22 + 90, 0)), (160, 140, 255, 12), 5)
    return l.done(), 3


def harbour():
    """the main menu: the isle at night below a moon that is a gem"""
    x, y = grid()
    a = grad([(0, (16, 12, 48)), (.3, (44, 26, 92)), (.52, (132, 54, 128)), (.62, (236, 116, 138)), (.66, (255, 190, 160)), (.665, (20, 76, 112)), (1, (6, 20, 46))], y / 160)
    glow = np.exp(-np.hypot(x - 180, (y - 40)) ** 2 / 2600)
    a += glow[..., None] * np.array([70, 80, 96])
    sea = y > 106
    sparkle = (np.sin(x * .9 + np.floor(y) * 2.7) + np.sin(x * .23 - np.floor(y) * 1.9)) > 1.82 - np.exp(-((x - 180) / (12 + (y - 106) * .6)) ** 2) * 1.35
    a[sea & sparkle & (np.floor(y) % 2 == 0)] += np.array([86, 96, 110])
    im = img(a)
    l = Layer(im)
    rnd = random.Random(8)
    for _ in range(70):
        px, py = rnd.randrange(240), rnd.randrange(78)
        l.e(px, py, rnd.choice((.4, .5, .8)), (255, 240, 255, 230))
    im = l.done()
    l = Layer(im)            # the gem in the sky
    cx, cy = 180, 38
    l.p(((cx - 22, cy - 8), (cx - 13, cy - 19), (cx + 13, cy - 19), (cx + 22, cy - 8), (cx, cy + 24)), (96, 236, 190, 255))
    l.p(((cx - 13, cy - 19), (cx - 7, cy - 8), (cx + 7, cy - 8), (cx + 13, cy - 19)), (226, 255, 240, 255))
    l.p(((cx - 22, cy - 8), (cx - 13, cy - 19), (cx - 7, cy - 8)), (160, 250, 214, 255)); l.p(((cx + 22, cy - 8), (cx + 13, cy - 19), (cx + 7, cy - 8)), (74, 204, 176, 255))
    l.p(((cx - 7, cy - 8), (cx + 7, cy - 8), (cx, cy + 24)), (255, 128, 176, 255)); l.p(((cx - 22, cy - 8), (cx - 7, cy - 8), (cx, cy + 24)), (120, 240, 196, 255))
    l.p(((cx + 22, cy - 8), (cx + 7, cy - 8), (cx, cy + 24)), (46, 162, 156, 255))
    halo = Layer(im); halo.im = l.im.copy()
    im = halo.done(6)
    l.base = im
    im = l.done()
    l = Layer(im)            # the isle with its lighthouse
    l.p(((0, 108), (0, 84), (16, 76), (34, 80), (50, 70), (66, 78), (84, 86), (104, 98), (122, 107)), (30, 20, 58, 255))
    l.p(((0, 108), (0, 94), (22, 88), (48, 92), (76, 99), (98, 107)), (20, 13, 44, 255))
    for px, h in ((10, 15), (18, 20), (27, 14), (60, 13), (70, 16), (80, 11)):
        base = 92 if px < 40 else 96
        l.p(((px - 5, base), (px, base - h), (px + 5, base)), (16, 10, 38, 255)); l.p(((px - 4, base - h * .4), (px, base - h * 1.15), (px + 4, base - h * .4)), (16, 10, 38, 255))
    l.p(((45, 78), (47, 48), (53, 48), (55, 78)), (232, 210, 226, 255)); l.p(((50, 48), (53, 48), (55, 78), (50, 78)), (168, 136, 178, 255))
    for k in (54, 64):
        l.p(((46.6, k), (53.4, k), (53.8, k + 4), (46.2, k + 4)), (214, 66, 104, 255))
    l.r(46, 42, 54, 48, (255, 232, 150, 255)); l.p(((45, 42), (50, 37), (55, 42)), (150, 40, 80, 255))
    im = l.done()
    l = Layer(im)
    l.p(((54, 43), (240, 18), (240, 50), (54, 47)), (255, 236, 170, 40)); l.p(((46, 43), (0, 34), (0, 58), (46, 47)), (255, 236, 170, 40))
    return l.done(), 7


PICTURES = dict(dex=dex, pass_=passport, journal=journal, crystal=crystal, options=workshop, harbour=harbour)


def gems():
    """64x64 tiles of outlines that drift over some of the screens; colour 15 only"""
    v = np.zeros((64, 64), 'uint8')
    for gx, gy, size in ((16, 20, 15), (48, 48, 11), (50, 10, 5), (14, 52, 6)):
        for y in range(64):
            for x in range(64):
                dx, dy = x - gx, y - gy
                d = abs(dx) + abs(dy) * 3 // 4
                if d == size or (d < size and dy == -(size // 3)) or (d < size and dy > -(size // 3) and abs(dx) == (size * 3 // 4 - dy) // 3):
                    v[y, x] = 15
    im = Image.fromarray(v, 'P')
    im.putpalette([c * 17 for c in range(16) for _ in range(3)])
    im.save(os.path.join(OUT, 'gems.png'), bits=4)


# ---------------------------------------------------------------- to tiles and palettes

def small(im):
    return np.asarray(im.resize((W, H), Image.LANCZOS)).astype(float) / 255 * 31


def best_palette(px, seed):
    """15 colours for these pixels (k-means)"""
    u, n = np.unique(np.round(px * 2) / 2, axis=0, return_counts=True)
    rng = np.random.default_rng(seed)
    w = np.sqrt(n)
    c = [u[np.argmax(n)]]
    for _ in range(14):
        d = np.min([((u - k) ** 2).sum(1) for k in c], 0) * w
        c.append(u[np.argmax(d)])
    c = np.array(c, float)
    for _ in range(12):
        k = ((u[:, None] - c[None]) ** 2).sum(-1).argmin(1)
        for i in range(len(c)):
            m = k == i
            if m.any():
                c[i] = (u[m] * w[m, None]).sum(0) / w[m].sum()
    return c


def convert(name, pic, count):
    a = small(pic)
    if count == 0:
        v = np.clip(a[..., 0] / 31 * 14 + 1 + np.tile(BAYER, (H // 4, W // 4)) * .9, 1, 15).round().astype('uint8')
        pals, which = None, None
    else:
        tiles = a.reshape(20, 8, 30, 8, 3).transpose(0, 2, 1, 3, 4).reshape(600, 64, 3)
        feat = np.concatenate([tiles.mean(1), tiles.std(1)], 1)
        cent = feat[np.argsort(feat[:, :3].sum(1))[np.linspace(0, 599, count).astype(int)]]
        which = ((feat[:, None] - cent[None]) ** 2).sum(-1).argmin(1)
        for turn in range(7):
            pals = [best_palette(tiles[which == i].reshape(-1, 3), i) if (which == i).any() else best_palette(tiles[:4].reshape(-1, 3), i) for i in range(count)]
            err = np.stack([((tiles[:, :, None] - p[None, None]) ** 2).sum(-1).min(-1).sum(-1) for p in pals], 1)
            which = err.argmin(1)
        v = np.zeros((600, 64), 'uint8')
        b = np.tile(BAYER, (2, 2)).reshape(64)
        for i in range(600):
            p = np.round(pals[which[i]])
            d = ((tiles[i][:, None] + b[:, None, None] * 1.6 - p[None]) ** 2).sum(-1)
            v[i] = d.argmin(1) + 1
        v = v.reshape(20, 30, 8, 8).transpose(0, 2, 1, 3).reshape(H, W)
    out = Image.fromarray(v, 'P')
    first = np.zeros((16, 3)) if pals is None else np.vstack([[0, 0, 0], np.round(pals[0])])
    if pals is None:
        first = np.arange(16)[:, None].repeat(3, 1) * 2
    out.putpalette([int(c * 255 / 31) for c in first.reshape(-1)])
    out.save(os.path.join(OUT, name + '.png'), bits=4)
    if pals is not None:
        words = []
        for p in pals:
            p = np.clip(np.round(p), 0, 31).astype(int)
            words += [0] + [r | g << 5 | b << 10 for r, g, b in p]
        np.array(words, '<u2').tofile(os.path.join(OUT, name + '_pal.bin'))
        which.astype('uint8').tofile(os.path.join(OUT, name + '_map.bin'))


if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True)
    gems()
    for key, f in PICTURES.items():
        name = key.rstrip('_')
        if len(sys.argv) > 1 and name not in sys.argv[1:]:
            continue
        pic, count = f()
        convert(name, pic, count)
        print(name, count)
