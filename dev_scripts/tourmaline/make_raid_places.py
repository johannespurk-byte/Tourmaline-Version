#!/usr/bin/env python3
"""Tourmaline: zeichnet die Raid-Orte der Karten (4 Bilder zu je 64x64, untereinander).
   -> graphics/object_events/pics/raids/{den,mega,tera,dynamax,nest,nest_rare,nest_empty}.png"""
import math, os, random
from PIL import Image

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
OUT = 'graphics/object_events/pics/raids/'
os.makedirs(OUT, exist_ok=True)
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


class Pic:
    def __init__(self, colors):
        self.pal = [(115, 197, 164)] + colors
        self.px = [[0] * 64 for _ in range(64)]

    def dot(self, x, y, c):
        x, y = int(x), int(y)
        if 0 <= x < 64 and 0 <= y < 64:
            self.px[y][x] = c

    def dither(self, x, y, c, amount):
        if amount * 16 > BAYER[int(y) % 4][int(x) % 4] + 0.5:
            self.dot(x, y, c)

    def poly(self, pts, c):
        ys = [p[1] for p in pts]
        for y in range(int(min(ys)), int(max(ys)) + 1):
            xs = []
            for (x1, y1), (x2, y2) in zip(pts, pts[1:] + pts[:1]):
                if (y1 <= y + .5) != (y2 <= y + .5):
                    xs.append(x1 + (y + .5 - y1) * (x2 - x1) / (y2 - y1))
            xs.sort()
            for a, b in zip(xs[::2], xs[1::2]):
                for x in range(math.ceil(a - .5), math.floor(b - .5) + 1):
                    self.dot(x, y, c)

    def outline(self, inside, c):
        """dunkler Rand um alles, was eine Farbe aus inside hat"""
        old = [r[:] for r in self.px]
        for y in range(64):
            for x in range(64):
                if old[y][x] in inside:
                    continue
                for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if 0 <= a < 64 and 0 <= b < 64 and old[b][a] in inside:
                        self.px[y][x] = c


def ring(p, cx, cy, rx, ry, dark, stone, light, inner):
    """ein Kranz aus Steinen um eine leuchtende Öffnung; inner(d) = Farbe zur Mitte hin"""
    for y in range(64):
        for x in range(64):
            d = math.hypot((x + .5 - cx) / rx, (y + .5 - cy) / ry)
            if d <= .74:
                p.dot(x, y, inner(d / .74))
            elif d <= 1:
                a = math.atan2((y - cy) / ry, (x - cx) / rx)
                gap = abs(math.sin(a * 5.5 + .4)) < .2
                top = (y + .5 - cy) / ry < -.1 or d < .86
                p.dot(x, y, dark if gap else light if top and d < .9 else stone)


def pillar(p, cx, base, top, half, colors, t):
    """Lichtsäule, die nach oben verblasst; colors: außen -> innen"""
    for y in range(top, base):
        f = (y - top) / (base - top)
        w = half * (.72 + .28 * f) + math.sin(y * .35 + t * math.pi / 2) * .9
        for x in range(int(cx - w), int(cx + w) + 1):
            d = abs(x + .5 - cx) / w
            c = colors[min(len(colors) - 1, int((1 - d) * len(colors)))]
            p.dither(x, y, c, min(1, (f * 1.25 + .05) * (1.15 - d * .5)))


def motes(p, seed, t, area, colors):
    r = random.Random(seed)
    for i in range(9):
        x, y0, sp = r.uniform(area[0], area[2]), r.uniform(0, 1), r.choice((1, 1, 2))
        f = (y0 + t * sp / 4) % 1
        y = area[3] - f * (area[3] - area[1])
        x += math.sin(f * 9 + i) * 2
        c = colors[i % len(colors)]
        p.dot(x, y, c)
        if i % 3 == 0:
            for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                p.dot(x + a, y + b, colors[-1])


def crystal(p, x, base, w, h, lean, shades, tip=.28):
    """ein Kristall mit drei Flächen: links hell, Mitte, rechts dunkel"""
    light, mid, dark, shine = shades
    tx = x + lean
    l, r = x - w / 2, x + w / 2
    sl, sr = l + lean * (1 - tip), r + lean * (1 - tip)
    sy = base - h * (1 - tip)
    m1, m2 = l + w * .36, l + w * .7
    s1, s2 = sl + w * .36, sl + w * .7
    p.poly([(l, base - 2), (sl, sy), (tx, base - h), (s1, sy), (m1, base)], light)
    p.poly([(m1, base), (s1, sy), (tx, base - h), (s2, sy), (m2, base)], mid)
    p.poly([(m2, base), (s2, sy), (tx, base - h), (sr, sy), (r, base - 2)], dark)
    for k in range(int(h * .45)):
        a, b = int(sl + 1.6 + (l - sl) * k / (base - sy)), int(sy + 2 + k)
        if 0 <= a < 64 and p.px[b][a] == light:
            p.dot(a, b, shine)


def den(t):
    # 1 Umriss 2-4 Stein 5-9 Energie 10 weiß
    p = Pic([(40, 28, 48), (84, 72, 96), (128, 114, 136), (178, 166, 182), (120, 18, 88), (190, 34, 118),
             (238, 74, 150), (252, 140, 186), (255, 206, 226), (255, 255, 255)])
    pillar(p, 32, 54, 2, 10, [6, 7, 8, 9, 10], t)
    under = [r[:] for r in p.px]
    wave = [(0, .15), (.05, .1), (.1, .15), (.05, .2)][t]
    ring(p, 32, 54, 17, 9, 1, 2, 3, lambda d: 10 if d < .3 + wave[0] else 9 if d < .5 + wave[0] else 7 if d < .78 else 6)
    for y in range(46, 56):  # die Säule steigt aus der Öffnung
        for x in range(24, 41):
            if under[y][x] and p.px[y][x] in (6, 7):
                p.px[y][x] = 8
    for a in range(0, 360, 40):
        x, y = 32 + math.cos(math.radians(a)) * 15.5, 53 + math.sin(math.radians(a)) * 7.6
        p.dot(x, y, 4); p.dot(x + 1, y, 4)
    p.outline({2, 3, 4}, 1)
    motes(p, 3, t, (18, 6, 46, 50), [8, 9, 10])
    return p


def mega(t):
    p = Pic([(38, 20, 60), (74, 40, 118), (118, 66, 176), (164, 108, 220), (208, 164, 246), (246, 230, 255),
             (240, 92, 150), (252, 188, 84), (110, 226, 190), (92, 84, 108), (142, 132, 156), (255, 255, 255)])
    for y in range(64):
        for x in range(64):
            d = math.hypot((x - 32) / 26, (y - 32) / 28)
            if d < 1:
                p.dither(x, y, 5 if d < .6 else 4, (1 - d) * (.44 + .04 * math.sin(t * math.pi / 2)))
    s = (4, 3, 2, 5)
    crystal(p, 20, 58, 9, 24, -7, s)
    crystal(p, 45, 58, 9, 21, 7, s)
    crystal(p, 32, 60, 17, 50, 0, (5, 4, 3, 6))
    crystal(p, 24, 60, 8, 15, -3, s)
    crystal(p, 41, 60, 8, 17, 3, s)
    # das Zeichen der Mega-Entwicklung, frei nachempfunden: eine bunte Doppelwelle im Kristall
    for k in range(20):
        y = 30 + k
        a = math.sin((k + t * 5) * .33) * 3.4
        for c, o in ((7, a), (9, -a)):
            p.dot(32 + o, y, c); p.dot(33 + o, y, c)
        if abs(a) < 1: p.dot(32, y, 8); p.dot(33, y, 8)
    p.outline({2, 3}, 1)
    for x in range(15, 50):
        for y in range(58, 62):
            if math.hypot((x - 32) / 18, (y - 58) / 4) < 1 and p.px[y][x] == 0:
                p.dot(x, y, 11 if (x * 7 + y * 3) % 5 else 10)
    glint(p, [(27, 24), (36, 34), (22, 42), (42, 44)][t], 12, 6)
    motes(p, 5, t, (10, 4, 54, 50), [5, 6, 12])
    return p


def glint(p, at, white, soft):
    x, y = at
    p.dot(x, y, white)
    for k in (1, 2):
        for a, b in ((k, 0), (-k, 0), (0, k), (0, -k)):
            p.dot(x + a, y + b, white if k == 1 else soft)


def tera(t):
    p = Pic([(18, 44, 78), (30, 96, 148), (52, 156, 200), (110, 212, 232), (190, 246, 250), (255, 255, 255),
             (240, 150, 214), (200, 110, 226), (252, 226, 130), (150, 240, 170), (88, 92, 118), (136, 142, 166)])
    for y in range(64):
        for x in range(64):
            d = math.hypot((x - 32) / 28, (y - 40) / 24)
            if d < 1:
                p.dither(x, y, 5, (1 - d) * (.42 + .04 * math.cos(t * math.pi / 2)))
    b = (4, 3, 2, 5)
    crystal(p, 15, 57, 9, 20, -7, b)
    crystal(p, 49, 57, 9, 22, 7, b)
    crystal(p, 23, 59, 12, 34, -5, (5, 4, 3, 6))
    crystal(p, 42, 59, 12, 30, 6, (7, 8, 2, 6))
    crystal(p, 32, 60, 14, 42, 1, (6, 5, 4, 6))
    crystal(p, 27, 61, 8, 14, -2, (9, 10, 3, 6))
    crystal(p, 38, 61, 8, 13, 2, b)
    # ein Regenbogen wandert über die Flächen
    for y in range(12, 60):
        for x in range(8, 58):
            if p.px[y][x] in (4, 5) and (x + y * 2 + t * 9) % 36 < 4:
                p.dot(x, y, (7, 9, 10, 8)[(x + y * 2 + t * 9) // 36 % 4])
    p.outline({2, 3}, 1)
    for x in range(10, 55):
        for y in range(57, 62):
            if math.hypot((x - 32) / 22, (y - 57) / 5) < 1 and p.px[y][x] == 0:
                p.dot(x, y, 12 if (x * 5 + y * 3) % 4 else 11)
    glint(p, [(31, 24), (44, 36), (20, 36), (51, 42)][t], 6, 5)
    motes(p, 8, t, (8, 8, 56, 52), [5, 6])
    return p


def dynamax(t):
    p = Pic([(44, 8, 24), (92, 14, 40), (146, 20, 52), (206, 36, 66), (244, 84, 92), (255, 156, 140),
             (255, 220, 204), (74, 60, 78), (118, 100, 118), (168, 150, 164), (255, 255, 255)])
    pillar(p, 32, 54, 10, 8, [4, 5, 6, 7], t)
    under = [r[:] for r in p.px]
    ring(p, 32, 54, 18, 9.5, 1, 8, 9, lambda d: 7 if d < .28 else 6 if d < .45 else 5 if d < .68 else 4)
    for y in range(46, 56):
        for x in range(25, 40):
            if under[y][x] and p.px[y][x] in (4, 5):
                p.px[y][x] = 6
    for a in range(20, 380, 45):  # spitze Steine
        x, y = 32 + math.cos(math.radians(a)) * 16, 54 + math.sin(math.radians(a)) * 8
        p.poly([(x - 3, y + 2), (x, y - 5), (x + 3, y + 2)], 9)
        p.dot(x, y - 3, 10); p.dot(x - 1, y - 1, 10)
    p.outline({8, 9, 10}, 1)
    # der Sturm darüber: drei kreisende Wolkenarme
    for k in range(3):
        for s in range(46):
            a = s * .085 + k * 2.094 + t * .5236
            r = 27 - s * .42
            x, y = 32 + math.cos(a) * r, 14 + math.sin(a) * r * .34
            size = 3.6 * (1 - s / 60)
            for dy in range(-3, 4):
                for dx in range(-3, 4):
                    d = math.hypot(dx, dy * 1.3)
                    if d <= size:
                        c = 5 if dy < -size * .35 else 4 if dy < size * .3 else 3
                        if 0 <= y + dy < 64 and 0 <= x + dx < 64:
                            p.dot(x + dx, y + dy, c)
    p.outline({3}, 2)
    if t in (1, 3):  # ein Blitz
        x, y = (22, 18) if t == 1 else (43, 20)
        for k in range(16):
            p.dot(x, y + k, 11); p.dot(x + 1, y + k, 7)
            x += (1, 1, -1, -1, -1, 1)[k % 6] * (1 if t == 1 else -1)
    motes(p, 11, t, (18, 18, 46, 50), [6, 7, 11])
    return p


def nest_base(p, lit):
    """ein Hügel aus bemoosten Steinen mit einem Krater"""
    rnd = random.Random(7)
    for y in range(36, 62):
        for x in range(64):
            d = math.hypot((x + .5 - 32) / 25, (y + .5 - 50) / 11.5)
            if d <= 1:
                p.dot(x, y, 2 if y > 54 + (x % 7) / 3 else 3)
    for i in range(26):                                     # Steine im Kranz
        a = i / 26 * math.tau
        x, y = 32 + math.cos(a) * 20.5, 49.5 + math.sin(a) * 9
        r = rnd.uniform(2.6, 4)
        for yy in range(-4, 5):
            for xx in range(-4, 5):
                d = math.hypot(xx, yy * 1.2)
                if d <= r:
                    p.dot(x + xx, y + yy, 1 if d > r - .8 and yy > 0 else 4 if yy < -r * .25 and xx < r * .3 else 3 if yy < r * .4 else 2)
        if i % 3 == 0 and y < 56:                           # Moos
            for xx in range(-2, 3):
                p.dot(x + xx, y - 2 + abs(xx) // 2, 12 if xx % 2 else 13)
    for y in range(40, 58):
        for x in range(10, 55):
            d = math.hypot((x + .5 - 32) / 15.5, (y + .5 - 48.5) / 6.2)
            if d <= 1:
                p.dot(x, y, lit(d, y))


def nest(t, rare=False):
    # 1 Umriss 2-4 Stein 5-10 Energie 11 weiß 12/13 Moos
    glow = [(70, 20, 120), (112, 40, 190), (166, 78, 244), (208, 138, 255), (236, 196, 255)] if rare else [(14, 62, 110), (20, 110, 160), (40, 170, 206), (110, 222, 230), (190, 250, 244)]
    p = Pic([(34, 30, 46), (78, 76, 88), (118, 116, 124), (164, 162, 164)] + glow + [(246, 130, 184) if not rare else (255, 220, 110), (255, 255, 255), (58, 122, 62), (104, 176, 84)])
    pillar(p, 32, 50, 0, 11, [5, 6, 7, 8, 9], t)
    under = [r[:] for r in p.px]
    nest_base(p, lambda d, y: 11 if d < .3 + .06 * (t % 2) else 9 if d < .5 else 8 if d < .7 else 7 if d < .87 else 6)
    for y in range(30, 50):                                 # die Säule steigt aus dem Krater
        for x in range(22, 43):
            if under[y][x] in (7, 8, 9) and (y < 43 or p.px[y][x] in (6, 7)):
                p.px[y][x] = under[y][x]
    p.outline({2, 3, 4}, 1)
    for k in range(3):                                      # Ringe aus Licht steigen auf
        y = 40 - (k * 13 + t * 3.25) % 39
        w = 12 - y / 9
        for a in range(0, 360, 6):
            p.dot(32 + math.cos(math.radians(a)) * w, y + math.sin(math.radians(a)) * w * .28, 9 if a < 180 else 7)
    motes(p, 6, t, (17, 2, 47, 44), [9, 10, 11])
    return p


def nest_rare(t):
    return nest(t, True)


def nest_empty(t):
    p = Pic([(34, 30, 46), (78, 76, 88), (118, 116, 124), (164, 162, 164), (20, 18, 30), (38, 36, 54), (58, 56, 76), (110, 222, 230),
             (190, 250, 244), (246, 130, 184), (255, 255, 255), (58, 122, 62), (104, 176, 84)])
    nest_base(p, lambda d, y: 5 if d < .68 else 6 if d < .88 else 7)
    p.outline({2, 3, 4}, 1)
    if t % 2:                                               # ein letzter Funke
        p.dot(27 + t * 3, 48, 8); p.dot(27 + t * 3, 46, 9)
    return p


for name, draw in (('den', den), ('mega', mega), ('tera', tera), ('dynamax', dynamax), ('nest', nest), ('nest_rare', nest_rare), ('nest_empty', nest_empty)):
    pics = [draw(t) for t in range(4)]
    img = Image.new('P', (64, 256))
    pal = pics[0].pal + [(0, 0, 0)] * (16 - len(pics[0].pal))
    img.putpalette([v for c in pal for v in c])
    for t, p in enumerate(pics):
        for y in range(64):
            for x in range(64):
                img.putpixel((x, y + t * 64), p.px[y][x])
    img.save(OUT + name + '.png', bits=4)
print('fertig')
