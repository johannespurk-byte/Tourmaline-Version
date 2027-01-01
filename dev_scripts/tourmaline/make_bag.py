#!/usr/bin/env python3
"""Draws the bag: tabs for the twelve pockets, the gem for the item, the list and the description.

Writes graphics/bag/dark.png (tiles, four palettes) and dark.bin. The order of the icons is the
order of enum Pocket in include/constants/item.h. Palette 0 is the resting picture, 1 the writing,
2 the tab that is open, 3 the chosen row. Colour 15 is that of the pocket (sPocketColors in
src/item_menu.c); the game puts it in.
"""
import os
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
ROW[CARD], ROW[LINE] = (8, 11, 17), (17, 31, 23)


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


def picture():
    im = Image.new('P', (240, 160), GROUND)
    d = ImageDraw.Draw(im)
    for y in range(0, 160):                     # thin slanted lines
        for x in range(0, 240):
            if (x + y) % 16 == 0 and y >= 16:
                im.putpixel((x, y), LINE)
    d.rectangle((0, 0, 239, 15), TAB); d.rectangle((0, 14, 239, 15), MARK)
    for i in range(12):
        im.paste(icon(i), (24 + i * 16, 0))
    # the name of the pocket
    d.polygon(((0, 18), (105, 18), (109, 22), (109, 31), (0, 31)), CARD)
    d.line((0, 31, 109, 31), ACCENT); d.rectangle((0, 18, 2, 30), ACCENT)
    # the gem
    for r, c in ((34, BORDER), (33, CARD), (26, LINE), (25, TAB)):
        d.polygon(((56, 66 - r), (56 + r, 66), (56, 66 + r), (56 - r, 66)), c)
    for a, b in (((22, 66), (39, 66)), ((73, 66), (90, 66)), ((56, 32), (56, 41)), ((56, 91), (56, 100))):
        d.line((a, b), ACCENT)
    for x, y in ((16, 44), (96, 44), (16, 88), (96, 88)):
        d.polygon(((x, y - 3), (x + 3, y), (x, y + 3), (x - 3, y)), ACCENT)
    # the description
    d.rectangle((0, 102, 109, 159), CARD); d.line((0, 101, 109, 101), BORDER); d.line((109, 102, 109, 159), BORDER)
    # the list
    d.rectangle((112, 16, 239, 143), CARD)
    for i in range(8):
        d.line((114, 31 + i * 16, 237, 31 + i * 16), LINE)
    d.line((112, 16, 112, 143), BORDER); d.line((239, 16, 239, 143), BORDER)
    d.rectangle((112, 144, 239, 159), DARK); d.line((112, 144, 239, 144), BORDER)
    return im


def main():
    im = picture()
    tiles, cells = {bytes(64): 0}, []
    for y in range(32):
        for x in range(32):
            if x >= 30 or y >= 20:
                cells.append(0)
                continue
            tile = im.crop((x * 8, y * 8, x * 8 + 8, y * 8 + 8)).tobytes()
            cells.append(tiles.setdefault(tile, len(tiles)))
    rows = (len(tiles) + 15) // 16
    sheet = Image.new('P', (128, rows * 8), 0)
    for tile, i in tiles.items():
        sheet.paste(Image.frombytes('P', (8, 8), tile), (i % 16 * 8, i // 16 * 8))
    flat = []
    for color in REST + TEXT + OPEN + ROW:
        flat += [c * 8 + c // 4 for c in color]
    sheet.putpalette(flat)
    sheet.save(os.path.join(OUT, 'dark.png'), bits=8)
    with open(os.path.join(OUT, 'dark.bin'), 'wb') as f:
        for cell in cells:
            f.write(cell.to_bytes(2, 'little'))
    print(len(tiles), 'tiles')


main()
