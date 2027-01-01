#!/usr/bin/env python3
"""Tourmaline: graphics of the full-screen start menu.

Writes graphics/tourmaline_start_menu/:
  bg.png, bg.bin, bg.pal   the background with the top bar, six party cards, the info bar and
                           the menu panel (BG1, palette 0)
  text.pal                 the palette of the text windows and the icons (BG palette 15)
  icons.png                the 16x16 menu icons, one below the other, in the colors of text.pal
Run from the repository root.
"""
import os
import random
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gfxlib import indexed, make_tilemap, write_jasc, gba, bayer  # noqa: E402

D = 'graphics/tourmaline_start_menu/'
os.makedirs(D, exist_ok=True)

# ------------------------------------------------------------------ background palette
BG = [
    (0, 0, 0),         # 0 backdrop
    (12, 10, 30),      # 1 night
    (21, 18, 46),      # 2
    (31, 26, 64),      # 3
    (42, 35, 80),      # 4 panel
    (58, 49, 112),     # 5 panel light
    (90, 74, 154),     # 6 border
    (224, 80, 140),    # 7 tourmaline pink
    (255, 140, 192),   # 8 pink light
    (64, 200, 144),    # 9 tourmaline green
    (32, 136, 96),     # 10 green dark
    (216, 208, 255),   # 11 pale
    (255, 255, 255),   # 12 star
    (7, 6, 15),        # 13 shadow
    (35, 29, 70),      # 14 card
    (70, 60, 134),     # 15 card top light
]
W, H = 240, 160
img = indexed((W, H), BG)
p = img.load()

# night gradient with dithering
for y in range(H):
    for x in range(W):
        t = (y / H) * 0.75 + (x / W) * 0.35
        t = min(max(t, 0), 1) * 2
        lo = int(t)
        frac = t - lo
        c = 1 + lo + (1 if frac > bayer(x, y) else 0)
        p[x, y] = min(c, 3)

# light streaks and a few stars
rnd = random.Random(7)
for i in range(3):
    x0 = 30 + i * 70
    for y in range(H):
        x = x0 + y // 2
        if 0 <= x < W and bayer(x, y) < 0.35:
            p[x, y] = 4
for _ in range(40):
    x, y = rnd.randrange(W), rnd.randrange(18, H)
    p[x, y] = rnd.choice((11, 11, 12, 6))


def rect(x0, y0, x1, y1, fill, border=None, round_=True):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            corner = round_ and (x in (x0, x1)) and (y in (y0, y1))
            if corner:
                continue
            edge = x in (x0, x1) or y in (y0, y1)
            p[x, y] = border if (edge and border is not None) else fill


# top bar and its two-colored line
rect(0, 0, W - 1, 15, 4, round_=False)
for x in range(W):
    p[x, 0] = 5
    t = x / (W - 1)
    p[x, 16] = 7 if t + (bayer(x, 16) - 0.5) * 0.5 < 0.5 else 9
    p[x, 17] = 13

# party cards
for i in range(6):
    y0 = 19 + i * 21
    rect(4, y0, 123, y0 + 19, 14, 6)
    for x in range(5, 123):
        p[x, y0 + 1] = 15
    accent, dark = (7, 8) if i % 2 == 0 else (9, 10)
    for y in range(y0 + 2, y0 + 18):
        p[5, y] = accent
        p[6, y] = dark

# info bar
rect(4, 146, 123, 157, 4, 6)

# menu panel with a two-colored top edge
rect(128, 19, 235, 157, 4, 6)
for x in range(130, 234):
    p[x, 20] = 7 if x < 182 else 9

sheet, tilemap, n = make_tilemap(img, 0, 32, 32, max_tiles=512)
sheet.save(D + 'bg.png', bits=4)
open(D + 'bg.bin', 'wb').write(tilemap)
write_jasc(D + 'bg.pal', [gba(c) for c in BG])
print('bg tiles:', n)

# ------------------------------------------------------------------ text palette
TEXT = [
    (0, 0, 0),         # 0 transparent
    (248, 248, 248),   # 1 white
    (40, 32, 72),      # 2 shadow
    (176, 168, 208),   # 3 light gray
    (232, 80, 140),    # 4 pink
    (255, 150, 200),   # 5 pink light
    (88, 216, 120),    # 6 HP green
    (240, 200, 64),    # 7 HP yellow
    (232, 72, 72),     # 8 HP red
    (24, 20, 48),      # 9 bar background
    (150, 50, 110),    # 10 selection bar
    (248, 208, 96),    # 11 gold
    (96, 152, 240),    # 12 blue
    (160, 104, 56),    # 13 brown
    (64, 200, 144),    # 14 tourmaline green
    (8, 8, 16),        # 15 black
]
write_jasc(D + 'text.pal', [gba(c) for c in TEXT])

# ------------------------------------------------------------------ icons (16x16 each)
# order = enum in src/tourmaline_start_menu.c
ICONS = ['pokedex', 'dexnav', 'pokemon', 'bag', 'pokenav', 'player', 'save', 'options', 'codes', 'debug', 'quests']
ic = indexed((16, 16 * len(ICONS)), TEXT)
q = ic.load()


def px(k, x, y, c):
    if 0 <= x < 16 and 0 <= y < 16:
        q[x, k * 16 + y] = c


def box(k, x0, y0, x1, y1, c, border=None):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            edge = x in (x0, x1) or y in (y0, y1)
            px(k, x, y, border if (edge and border is not None) else c)


def disc(k, cx, cy, r, c):
    for y in range(16):
        for x in range(16):
            if (x - cx + 0.5) ** 2 + (y - cy + 0.5) ** 2 <= r * r:
                px(k, x, y, c)


k = ICONS.index('pokedex')            # red device with a blue lens
box(k, 3, 2, 12, 13, 8, 15)
disc(k, 6, 5, 1.6, 12)
px(k, 6, 5, 1)
box(k, 5, 8, 10, 11, 9, 15)
px(k, 10, 4, 7); px(k, 9, 4, 6)

k = ICONS.index('dexnav')             # radar
disc(k, 8, 8, 6.2, 15)
disc(k, 8, 8, 5.2, 14)
disc(k, 8, 8, 3.2, 9)
disc(k, 8, 8, 1.2, 14)
for i in range(5):
    px(k, 8 + i, 8 - i // 2, 1)

k = ICONS.index('pokemon')            # poké ball
disc(k, 8, 8, 6.2, 15)
for y in range(16):
    for x in range(16):
        if (x - 7.5) ** 2 + (y - 7.5) ** 2 <= 5.2 ** 2:
            px(k, x, y, 8 if y < 7 else (1 if y > 8 else 15))
disc(k, 8, 8, 2.2, 15)
disc(k, 8, 8, 1.2, 1)

k = ICONS.index('bag')                # backpack
box(k, 3, 5, 12, 13, 13, 15)
box(k, 5, 2, 10, 5, 0, 15)
box(k, 4, 9, 11, 12, 11, 15)
px(k, 7, 10, 15); px(k, 8, 10, 15)

k = ICONS.index('pokenav')            # device with a screen
box(k, 2, 3, 13, 12, 12, 15)
box(k, 4, 5, 11, 10, 14, 15)
px(k, 6, 7, 1); px(k, 7, 7, 1); px(k, 9, 8, 1)

k = ICONS.index('player')             # trainer card
box(k, 1, 4, 14, 12, 3, 15)
disc(k, 5, 8, 2.0, 4)
box(k, 8, 6, 12, 6, 2)
box(k, 8, 8, 12, 8, 2)
box(k, 8, 10, 11, 10, 2)

k = ICONS.index('save')               # diary
box(k, 3, 2, 12, 13, 4, 15)
box(k, 5, 2, 5, 13, 5)
box(k, 7, 5, 11, 6, 1)
px(k, 12, 9, 11); px(k, 12, 10, 11)

k = ICONS.index('options')            # gear
disc(k, 8, 8, 5.2, 15)
disc(k, 8, 8, 4.2, 3)
for dx, dy in ((0, -6), (0, 5), (-6, 0), (5, 0), (-4, -4), (4, -4), (-4, 4), (4, 4)):
    box(k, 7 + dx // 2 + (dx > 0), 7 + dy // 2 + (dy > 0), 8 + dx // 2 + (dx > 0), 8 + dy // 2 + (dy > 0), 3, None)
disc(k, 8, 8, 1.8, 15)

k = ICONS.index('codes')              # key
disc(k, 5, 6, 3.2, 15)
disc(k, 5, 6, 2.2, 11)
disc(k, 5, 6, 0.9, 15)
box(k, 7, 7, 13, 8, 11, 15)
box(k, 11, 9, 12, 11, 11, 15)
px(k, 13, 9, 15)

k = ICONS.index('debug')              # bug
disc(k, 8, 9, 4.2, 15)
disc(k, 8, 9, 3.2, 14)
box(k, 8, 6, 8, 12, 15)
for x, y in ((3, 7), (3, 10), (12, 7), (12, 10), (6, 3), (10, 3)):
    px(k, x, y, 15)

k = ICONS.index('quests')             # a scroll with a list
box(k, 3, 2, 12, 13, 11, 15)
for i, c in enumerate((9, 9, 8)):
    box(k, 5, 4 + 3 * i, 6, 5 + 3 * i, c)
    box(k, 8, 4 + 3 * i, 11, 4 + 3 * i, 15)

ic.save(D + 'icons.png', bits=4)
print('icons:', len(ICONS))
