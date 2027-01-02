#!/usr/bin/env python3
"""Draws the bag: tabs for the twelve pockets, a stage for the chosen item, the open pocket with its
cells and the description.

Writes graphics/bag/dark.png (tiles, five palettes) and dark.bin. The order of the icons is the
order of enum Pocket in include/constants/item.h. Palette 0 is the resting picture, 1 the writing,
2 the tab that is open, 3 the chosen cell, 4 the stage: a ramp from the night to the colour of the
pocket (sPocketColors in src/item_menu.c; the game puts it in, as colour 15 of the others).
Below the picture, from row 20 on, the map holds the pieces that the game copies (see src/tourmaline/bag_grid.h):
a cell with and one without an item, the row of a list and the empty pocket.
"""
import math, os, random
from PIL import Image, ImageDraw

OUT = os.path.join(os.path.dirname(__file__), '..', '..', 'graphics', 'bag')
(CLEAR, GROUND, LINE, CARD, BORDER, TAB, MARK, WHITE, DARK, RED, GOLD, GREEN, BLUE, PINK, GREY, ACCENT) = range(16)
BASE = [(0, 0, 0), (2, 2, 6), (4, 4, 9), (5, 5, 11), (10, 10, 19), (4, 3, 9), (7, 6, 14), (31, 31, 31), (1, 1, 4),
        (28, 8, 9), (31, 24, 8), (9, 26, 13), (9, 17, 31), (29, 13, 25), (17, 17, 23), (17, 31, 23)]


def dim(c):
    return tuple(v * 5 // 8 + 1 for v in c)


REST = BASE[:7] + [dim(c) for c in BASE[7:15]] + [BASE[15]]
REST[DARK] = BASE[DARK]
TEXT = [(0, 0, 0), (31, 31, 31), (20, 20, 26), (3, 3, 8), (31, 14, 14), (17, 31, 23)] + BASE[6:]
OPEN = list(BASE)
OPEN[TAB], OPEN[MARK] = (9, 8, 18), (17, 31, 23)
ROW = list(BASE)
ROW[CARD], ROW[LINE], ROW[BORDER], ROW[MARK] = (8, 11, 17), (17, 31, 23), (31, 31, 31), (17, 31, 23)


def icon(kind):
    im = Image.new('P', (16, 16), TAB)
    d = ImageDraw.Draw(im)
    if kind == 0:       # items: a bag
        d.rounded_rectangle((3, 5, 12, 13), 2, GOLD, DARK)
        d.arc((5, 1, 10, 8), 180, 360, GREY)
        d.line((4, 8, 11, 8), DARK); d.rectangle((7, 7, 8, 10), WHITE)
    elif kind == 1:     # medicine: a bottle with a cross
        d.rounded_rectangle((3, 4, 12, 13), 2, WHITE, DARK)
        d.rectangle((5, 1, 10, 3), BLUE, DARK)
        d.rectangle((7, 6, 8, 11), RED); d.rectangle((5, 8, 10, 9), RED)
    elif kind == 2:     # ball
        d.ellipse((2, 1, 13, 12), WHITE, DARK)
        d.pieslice((2, 1, 13, 12), 180, 360, RED, DARK)
        d.line((2, 7, 13, 7), DARK); d.rectangle((6, 5, 9, 8), DARK); d.rectangle((7, 6, 8, 7), WHITE)
    elif kind == 3:     # battle: crossed swords
        for f in (lambda x: x, lambda x: 15 - x):
            d.line((f(3), 2, f(11), 10), WHITE); d.line((f(2), 2, f(10), 10), GREY)
            d.line((f(8), 12, f(12), 8), GOLD); d.line((f(11), 11, f(13), 13), RED)
    elif kind == 4:     # training: a dumbbell
        d.rectangle((4, 6, 11, 8), GREY)
        for x in (2, 11):
            d.rectangle((x, 3, x + 2, 11), GREEN, DARK)
        for x in (1, 14):
            d.line((x, 5, x, 9), GREEN)
    elif kind == 5:     # held: a ring with a stone
        d.ellipse((3, 5, 12, 13), GOLD); d.ellipse((5, 7, 10, 11), TAB)
        d.polygon(((7, 0), (11, 3), (8, 7), (7, 7), (4, 3)), BLUE, DARK)
    elif kind == 6:     # evolution: arrow up
        d.polygon(((7, 1), (13, 7), (10, 7), (10, 13), (5, 13), (5, 7), (2, 7)), PINK, DARK)
        d.line((7, 4, 7, 11), WHITE)
    elif kind == 7:     # mega: a sphere with a wave
        d.ellipse((2, 1, 13, 12), GREEN, DARK)
        d.arc((4, 2, 9, 7), 90, 300, GOLD); d.arc((6, 6, 11, 11), 270, 120, PINK); d.point((5, 4), WHITE)
    elif kind == 8:     # treasures: a crown
        d.polygon(((2, 4), (5, 7), (7, 2), (8, 2), (10, 7), (13, 4), (12, 12), (3, 12)), GOLD, DARK)
        d.point((7, 9), RED); d.point((8, 9), RED); d.point((5, 10), BLUE); d.point((10, 10), BLUE)
    elif kind == 9:     # TMs: a disc
        d.ellipse((2, 1, 13, 12), BLUE, DARK)
        d.arc((4, 3, 11, 10), 200, 290, WHITE); d.ellipse((6, 5, 9, 8), DARK); d.rectangle((7, 6, 8, 7), WHITE)
    elif kind == 10:    # berries
        d.ellipse((2, 5, 8, 12), RED, DARK); d.ellipse((7, 6, 13, 13), PINK, DARK)
        d.line((5, 5, 8, 1), GREEN); d.line((10, 6, 8, 1), GREEN); d.rectangle((9, 1, 11, 2), GREEN); d.point((4, 7), WHITE)
    else:               # key items: a key
        d.ellipse((2, 1, 8, 7), GOLD, DARK); d.rectangle((4, 3, 6, 5), TAB)
        d.line((7, 7, 13, 13), GOLD); d.line((8, 7, 13, 12), GOLD); d.line((11, 12, 9, 14), GOLD); d.line((13, 9, 11, 9), GOLD)
    d.rectangle((0, 14, 15, 15), MARK)
    return im


RAMP = [(0, 0, 0)] + [(2 + i * 20 // 11, 1 + i * 18 // 11, 6 + i * 20 // 11) for i in range(12)] + [(26, 26, 29), (29, 29, 31), (31, 31, 31)]
DITHER = ((0, 8, 2, 10), (12, 4, 14, 6), (3, 11, 1, 9), (15, 7, 13, 5))


def stage():
    """80x104, in the ramp: beams of light over a cluster of crystals."""
    w, h = 80, 104
    v = [[0.0] * w for _ in range(h)]
    cx, cy = 39.5, 50
    for y in range(h):
        for x in range(w):
            dx, dy = x - cx, y - cy
            r, a = math.hypot(dx, dy), math.atan2(dy, dx)
            beam = max(0, math.cos(a * 7 + .5)) ** 2
            v[y][x] = max(1, 6.2 - r / 11 + beam * max(0, 2.6 - r / 26))
    im = Image.new('P', (w, h), 0)
    for y in range(h):
        for x in range(w):
            im.putpixel((x, y), max(1, min(12, int(v[y][x] + DITHER[y % 4][x % 4] / 16))))
    d = ImageDraw.Draw(im)
    rnd = random.Random(5)

    def crystal(x, base, height, width, lean, light):
        top = (x + lean, base - height)
        l, r = (x - width, base), (x + width, base)
        sl, sr = (x - width + lean * .7, base - height * .68), (x + width + lean * .7, base - height * .74)
        mid, midtop = (x - width * .2, base), (x - width * .2 + lean * .8, base - height * .62)
        d.polygon((l, sl, midtop, mid), light + 2); d.polygon((mid, midtop, sr, r), light - 1)
        d.polygon((sl, top, midtop), light + 4); d.polygon((top, sr, midtop), light + 1)
        d.line((l, sl, top, sr, r), 1); d.line((top, midtop, mid), light + 5)

    for c in ((4, 104, 46, 7, -3, 4), (75, 104, 50, 7, 4, 4), (14, 104, 30, 6, -3, 5), (66, 104, 33, 6, 4, 5), (24, 104, 17, 5, -2, 6), (56, 104, 18, 5, 2, 6)):
        crystal(*c)
    # the gem that the item floats above
    d.polygon(((18, 86), (27, 79), (52, 79), (61, 86), (40, 101), (39, 101)), 5, 1)
    d.polygon(((27, 80), (52, 80), (58, 86), (21, 86)), 9); d.polygon(((32, 81), (47, 81), (51, 85), (28, 85)), 12)
    d.line((20, 87, 59, 87), 13); d.line((32, 87, 39, 100), 8); d.line((47, 87, 40, 100), 3)
    d.polygon(((20, 88), (31, 88), (37, 98)), 7); d.polygon(((48, 88), (59, 88), (42, 98)), 3)
    for _ in range(16):     # glitter
        x, y = rnd.randrange(4, 76), rnd.randrange(20, 74)
        im.putpixel((x, y), 14)
        if rnd.random() < .4:
            for q in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                im.putpixel(q, 10)
    # the plate with the name of the pocket
    d.polygon(((0, 1), (72, 1), (79, 8), (79, 15), (0, 15)), 1)
    d.line((0, 15, 79, 15), 12); d.rectangle((0, 1, 2, 14), 12); d.line((72, 1, 79, 8), 8); d.line((0, 1, 72, 1), 5)
    return im


def cell(full):
    im = Image.new('P', (32, 32), GROUND)
    d = ImageDraw.Draw(im)
    shape = ((6, 1), (30, 1), (30, 25), (25, 30), (1, 30), (1, 6))
    d.polygon(shape, CARD if full else GROUND, BORDER if full else LINE)
    if full:
        d.line((7, 2, 29, 2), MARK); d.line((2, 7, 2, 29), MARK)
        d.line((3, 29, 24, 29), LINE); d.line((29, 3, 29, 24), LINE)
    return im


def row():
    im = Image.new('P', (160, 16), GROUND)
    d = ImageDraw.Draw(im)
    d.polygon(((6, 0), (157, 0), (157, 9), (152, 14), (1, 14), (1, 5)), CARD, BORDER)
    return im


def picture():
    im = Image.new('P', (240, 256), GROUND)
    d = ImageDraw.Draw(im)
    d.rectangle((0, 0, 239, 15), TAB); d.rectangle((0, 14, 239, 15), MARK)
    for i in range(12):
        im.paste(icon(i), (24 + i * 16, 0))
    im.paste(stage(), (0, 16))
    # the open pocket: a seam around the cells
    d.rectangle((80, 16, 239, 119), GROUND)
    for x in range(82, 239, 6):
        d.line((x, 19, x + 3, 19), BORDER)
    d.line((80, 22, 239, 22), LINE); d.line((80, 16, 239, 16), LINE)
    # the description
    d.rectangle((0, 120, 239, 159), CARD); d.line((0, 120, 239, 120), ACCENT); d.line((0, 121, 239, 121), BORDER)
    d.line((0, 135, 239, 135), LINE); d.rectangle((0, 159, 239, 159), BORDER)
    # the pieces
    im.paste(cell(True), (0, 160)); im.paste(cell(False), (32, 160)); im.paste(row(), (80, 160))
    return im


def main():
    im = picture()
    tiles, cells = {bytes(64): 0}, []
    for y in range(32):
        for x in range(32):
            if x >= 30:
                cells.append(0)
                continue
            tile = im.crop((x * 8, y * 8, x * 8 + 8, y * 8 + 8)).tobytes()
            cells.append(tiles.setdefault(tile, len(tiles)) | (0x4000 if x < 10 and 2 <= y < 15 else 0))
    assert len(tiles) <= 320, len(tiles)
    rows = (len(tiles) + 15) // 16
    sheet = Image.new('P', (128, rows * 8), 0)
    for tile, i in tiles.items():
        sheet.paste(Image.frombytes('P', (8, 8), tile), (i % 16 * 8, i // 16 * 8))
    flat = []
    for color in REST + TEXT + OPEN + ROW + RAMP:
        flat += [c * 8 + c // 4 for c in color]
    sheet.putpalette(flat)
    sheet.save(os.path.join(OUT, 'dark.png'), bits=8)
    with open(os.path.join(OUT, 'dark.bin'), 'wb') as f:
        for c in cells:
            f.write(c.to_bytes(2, 'little'))
    print(len(tiles), 'tiles')


if __name__ == '__main__':
    main()
