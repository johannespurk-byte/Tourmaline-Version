#!/usr/bin/env python3
"""Tourmaline: die bewegten Hintergründe der Raid-Bildschirme (240x160, 15 Farben).
   -> graphics/tourmaline_raid/{den,mega,tera,dynamax,primal}.png

Farbe 1-12 ist ein Farbkreis: raid_screen.c dreht ihn in jedem Bild weiter, dadurch bewegt sich das
Muster. Die Farben selbst kommen im Spiel aus .auraColor des Bosses. 13 = dunkel, 14 = Aura, 15 = hell.
Die Mitte der Muster ist der Platz des Bosses."""
import math, os, random
from PIL import Image

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
OUT = 'graphics/tourmaline_raid/'
W, H, CX, CY, STEPS = 240, 160, 58, 72, 12
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


def den(x, y, d, a):        # Strahlen aus dem Bau
    return a / math.tau * 8 * STEPS + math.sin(d / 14) * 1.5


def mega(x, y, d, a):       # die Spirale der Mega-Entwicklung
    return a / math.tau * 3 * STEPS + math.log(d + 6) * 13


R = random.Random(18)
CELLS = [(R.uniform(-10, W + 10), R.uniform(-10, H + 10), R.uniform(0, STEPS), R.uniform(0, math.tau)) for _ in range(75)]


def tera(x, y, d, a):       # geschliffene Kristalle, jeder glitzert für sich
    near = sorted((math.hypot(x - c[0], (y - c[1]) * 1.15), c) for c in CELLS)[:2]
    d0, c = near[0]
    if near[1][0] - d0 < .9:
        return None
    # jeder Kristall hat Flächen, die das Licht anders brechen
    side = int(((math.atan2(y - c[1], x - c[0]) + c[3]) % math.tau) / math.tau * 5)
    return c[2] + side * 1.9 + d0 / 9


def dynamax(x, y, d, a):    # der Sturm über dem Stadion
    w = math.sin(x / 23 + y / 31) * 2.4 + math.sin(y / 11 - x / 37) * 1.8 + math.sin((x + y) / 9) * .7
    return a / math.tau * 2 * STEPS + d / 7 + w * 1.6


def primal(x, y, d, a):     # Magma und Meer
    wave = math.sin(x / 13) * 5 + math.sin(x / 7 + y / 19) * 3
    return (y + wave) / 5.5 + math.sin(x / 31 + y / 47) * 4


for name, f in (('den', den), ('mega', mega), ('tera', tera), ('dynamax', dynamax), ('primal', primal)):
    im = Image.new('P', (W, H))
    pal = [0, 0, 0]
    for i in range(STEPS):
        v = int(255 * (1 - abs(i / STEPS * 2 - 1)))
        pal += [v, v // 2, 255 - v]
    pal += [16, 16, 32, 255, 96, 160, 255, 255, 255]
    im.putpalette(pal)
    px = im.load()
    for y in range(H):
        for x in range(W):
            dx, dy = x + .5 - CX, (y + .5 - CY) * 1.1
            d = math.hypot(dx, dy)
            t = (BAYER[y % 4][x % 4] + .5) / 16
            p = f(x, y, d, math.atan2(dy, dx))
            c = 15 if p is None else 1 + int(math.floor(p + t)) % STEPS
            # ein heller Kranz hinter dem Boss, zum Rand hin Nacht
            if 44 <= d < 46.2 or 50 <= d < 51:
                c = 15
            elif d < 44 and (1 - d / 44) * .55 + .12 > t:
                c = 13
            elif d > 70 and (d - 70) / 170 > t:
                c = 13
            px[x, y] = c
    im.save(OUT + name + '.png', bits=4)
