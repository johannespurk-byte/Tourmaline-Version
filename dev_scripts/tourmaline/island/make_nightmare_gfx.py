#!/usr/bin/env python3
"""Tourmaline: the pictures of the nightmare scene (src/tourmaline/nightmare.c): the whirl, 256x256 with 14 shades
   (it looks the same after half a turn, so half of the tiles is enough), and the small sprites: eyes, hands, orbs and
   lightning in the palette DARK, petals, sparks, the shield and flowers in the palette LIGHT.
   Run from the repository root."""
import math
import os
import struct
from PIL import Image

OUT = 'graphics/tourmaline_nightmare/'
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


def shade(x, y):
    dx, dy = x - 127.5, (y - 127.5) * 1.15
    r = math.hypot(dx, dy)
    a = math.atan2(dy, dx)
    p = a / math.pi * 14 + 13 * math.log(r + 6) + 1.3 * math.sin(6 * a + r / 13)   # two arms with frayed edges
    return 1 + int(p + BAYER[y % 4][x % 4] / 16) % 14


os.makedirs(OUT, exist_ok=True)
im = Image.new('P', (128, 256))
im.putpalette([v for i in range(16) for v in (i * 17, i * 12, min(255, i * 20))] + [0] * (768 - 48))
px = im.load()
tmap = []
for ty in range(32):
    for tx in range(32):
        n = ty * 32 + tx
        bank = min(7, int(math.hypot(tx - 15.5, ty - 15.5) / 2.4))
        if n < 512:
            for j in range(8):
                for i in range(8):
                    px[n % 16 * 8 + i, n // 16 * 8 + j] = shade(tx * 8 + i, ty * 8 + j)
            tmap.append(n | bank << 12)
        else:
            tmap.append(1023 - n | 0xC00 | bank << 12)          # the opposite tile, turned round
im.save(OUT + 'whirl.png', bits=4)
open(OUT + 'whirl.bin', 'wb').write(struct.pack('<1024H', *tmap))

# ------------------------------------------------------------------ the sprites; frames are below each other

DARK = [(0, 0, 0), (96, 0, 40), (208, 16, 56), (255, 120, 72), (32, 0, 24), (24, 8, 40), (120, 56, 176), (184, 32, 136), (248, 96, 176), (255, 224, 248),
        (120, 104, 216), (208, 200, 255), (64, 24, 104)]
LIGHT = [(0, 0, 0), (232, 112, 160), (248, 168, 200), (255, 224, 236), (255, 255, 255), (255, 240, 136), (248, 208, 72), (96, 200, 224), (184, 240, 248),
         (56, 144, 72), (112, 200, 96), (176, 128, 232)]


def sheet(name, w, h, frames, pal, pixel):
    """pixel(frame, x, y) -> colour; x and y are the middle of a pixel, seen from the middle of the frame"""
    im = Image.new('P', (w, h * frames))
    im.putpalette([v for c in pal for v in c] + [0] * (768 - 3 * len(pal)))
    for f in range(frames):
        for y in range(h):
            for x in range(w):
                im.putpixel((x, f * h + y), pixel(f, x + .5 - w / 2, y + .5 - h / 2))
    im.save(OUT + name + '.png', bits=4)


def eyes(f, x, y):                              # closed, half open, open
    side = 1 if x > 0 else -1
    u, v = abs(x) - 14, y + (abs(x) - 14) * .35  # slanted towards the middle
    if abs(u) > 11:
        return 0
    lid = (1 - (u / 11.5) ** 2) * (1.2, 3.6, 7)[f]
    if abs(v) > lid:
        return 0
    if abs(v) > lid - 1.3 or not f:
        return 1
    if abs(u + 1) < 1.3 and f:
        return 4
    return 3 if abs(u + 1) < 5 and abs(v) < lid * .55 else 2


BONES = [((0, 34), (1, 8), 7, 5), ((1, 8), (-1, -2), 7, 6), ((-5, 0), (-12, -12), 2.6, 2), ((-12, -12), (-10, -21), 2, .6), ((-3, -4), (-5, -19), 2.6, 2),
         ((-5, -19), (-2, -29), 2, .6), ((1, -4), (4, -20), 2.6, 2), ((4, -20), (6, -30), 2, .6), ((5, -2), (11, -14), 2.4, 2), ((11, -14), (13, -23), 2, .6), ((5, 5), (13, 0), 2.4, .8)]


def hand(f, x, y):                              # an arm of shadow with claws
    best = 99
    for (ax, ay), (bx, by), r1, r2 in BONES:
        t = max(0, min(1, ((x - ax) * (bx - ax) + (y - ay) * (by - ay)) / ((bx - ax) ** 2 + (by - ay) ** 2)))
        best = min(best, math.hypot(x - ax - t * (bx - ax), y - ay - t * (by - ay)) - r1 - t * (r2 - r1))
    return 0 if best > 1 else 6 if best > -.4 else 12 if best > -1.6 else 5


def orb(f, x, y):
    r = math.hypot(x, y) + (.4 if f else 0) * math.sin(5 * math.atan2(y, x))
    return 0 if r > 7 - f else 6 if r > 5.8 - f else 7 if r > 4.4 - f else 8 if r > 2.4 else 9


def bolt(f, x, y):                              # one stroke with a fork, twice
    way = ((4, 1, -7, -2, 6, 2, -4, 3, -1), (-6, 0, 5, -3, -8, -2, 3, -2, 1))[f]
    p = (y + 32) / 8
    i = min(7, int(p))
    mid = way[i] + (way[i + 1] - way[i]) * (p - i)
    d = abs(x - mid)
    fork = abs(x - (way[4] + (y - 0) * (.7 if f else -.7))) if 0 < y < 18 else 99
    return 9 if d < 1 else 11 if d < 2 or fork < .8 else 10 if d < 3.2 or fork < 1.6 else 0


def petal(f, x, y):
    a = f * math.pi / 4 + .3
    u, v = x * math.cos(a) + y * math.sin(a), -x * math.sin(a) + y * math.cos(a)
    w = 3.4 * math.sqrt(max(0, 1 - (u / 6) ** 2)) * (1 + u / 14)
    if abs(v) > w or (u > 4 and abs(v) < (u - 4) * .9):
        return 0
    return 1 if abs(v) > w - .9 or u < -4 else 3 if u > 1 and v < 0 else 2


def spark(f, x, y):
    x, y = abs(x), abs(y)
    n = (7.5, 4.5)[f]
    if x + y < n * .35:
        return 4
    return 5 if min(x, y) < 1 and max(x, y) < n * .75 else 6 if min(x, y) < 1 and max(x, y) < n else 0


def ring(f, x, y):                              # the shield: a bright edge, inside only every other pixel here and there
    r, a = math.hypot(x, y), math.atan2(y, x)
    if r > 31:
        return 0
    if r > 28.5:
        return 7 if r > 30 else 4 if math.cos(a + 2.3) > .5 else 8
    if r > 26.5:
        return 8
    lines = min(abs((x * math.cos(k) + y * math.sin(k)) % 13 - 6.5) for k in (0, math.pi / 3, 2 * math.pi / 3))
    return 8 if lines < .6 and int(x + 32) % 2 == int(y + 32) % 2 else 0


def flower(f, x, y):                            # sprout, bud, half open, open
    top = (3, -1, -3, -4)[f]
    r, a = math.hypot(x, y - top), math.atan2(y - top, x)
    size = (0, 2.2, 3.8, 5.2)[f]
    if f and r < size * (.72 + .28 * abs(math.cos(2.5 * a))):
        return 5 if r < 1.5 and f > 1 else 3 if r < size * .55 else 2 if r < size * .85 else 1
    if abs(x) < 1 and y > top:
        return 9
    if y > 3 and abs(abs(x) - (7 - y)) < 1.1 and abs(x) < 4.5:
        return 10
    return 0


sheet('eyes', 64, 32, 3, DARK, eyes)
sheet('hand', 32, 64, 1, DARK, hand)
sheet('orb', 16, 16, 2, DARK, orb)
sheet('bolt', 32, 64, 2, DARK, bolt)
sheet('petal', 16, 16, 4, LIGHT, petal)
sheet('spark', 16, 16, 2, LIGHT, spark)
sheet('ring', 64, 64, 1, LIGHT, ring)
sheet('flower', 16, 16, 4, LIGHT, flower)
