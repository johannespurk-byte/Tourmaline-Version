#!/usr/bin/env python3
"""Draws the party menu: dark cards in two staggered columns like in Black and White.

Writes graphics/party_menu/bg.png (tiles and the eleven palettes), bg.bin, the two buttons and
card.png (112x40, once with room for the HP, once without, once empty). Run it again after changing
a colour here; src/party_menu.c and src/data/party_menu.h use the files.
"""
import os
from PIL import Image

OUT = os.path.join(os.path.dirname(__file__), '..', '..', 'graphics', 'party_menu')
W, H = 112, 40


def pal(rows):
    flat = []
    for row in rows:
        row = row + [(0, 0, 0)] * (16 - len(row))
        for color in row:
            flat += [c * 8 + c // 4 for c in color]
    return flat


def box(outline, fill, band, dark, gem, shine, extra):
    """One palette of a card: 1 outline, 2 shadow, 3 text, 4 fill, 5 lower band, 6 dark edge,
    7 gem behind the Pokémon, 8 its shine, 9-12 HP bar and gender, 13 empty bar, 14/15 'HP'."""
    return [(0, 0, 0), outline, (2, 1, 5), (31, 31, 31), fill, band, dark, gem, shine] + extra + [(9, 9, 13), (31, 26, 10), (22, 15, 6)]


GREEN = [(18, 31, 21), (9, 25, 15), (12, 24, 31), (4, 8, 16)]
YELLOW = [(31, 28, 10), (27, 20, 3), (31, 18, 25), (14, 4, 10)]
RED = [(31, 15, 13), (25, 6, 7), (31, 0, 31), (31, 0, 31)]
NONE = [(0, 0, 0)] * 4
MINT, GOLD = (17, 31, 23), (31, 27, 12)
PALETTES = [
    [(3, 2, 7), (4, 3, 9), (6, 4, 12), (8, 6, 15)],                                             # 0 ground
    [(3, 2, 7), (4, 3, 9), (6, 4, 12), (9, 8, 16), (6, 5, 11), (4, 3, 8)],                       # 1 pattern, button
    [(3, 2, 7), (4, 3, 9), (6, 4, 12), MINT, (6, 15, 14), (3, 8, 9)],                            # 2 chosen button
    box((10, 10, 19), (5, 5, 12), (7, 7, 15), (3, 3, 8), (8, 8, 17), (12, 11, 21), GREEN),       # 3 normal
    box((9, 13, 22), (4, 7, 14), (6, 9, 17), (3, 4, 9), (7, 11, 19), (11, 15, 24), YELLOW),      # 4 partner
    box((14, 6, 10), (8, 3, 7), (10, 4, 8), (5, 2, 5), (11, 5, 9), (15, 8, 12), RED),            # 5 fainted
    box(MINT, (12, 9, 4), (15, 11, 5), (7, 5, 3), (12, 24, 19), (18, 31, 24), NONE),             # 6 chosen for something
    box(MINT, (4, 12, 13), (5, 15, 15), (2, 7, 8), (9, 9, 16), (12, 12, 20), NONE),              # 7 cursor
    box(MINT, (4, 11, 18), (5, 14, 21), (2, 6, 11), (9, 9, 16), (12, 12, 20), NONE),             # 8 cursor on partner
    box(MINT, (15, 5, 8), (18, 7, 10), (9, 2, 5), (9, 9, 16), (12, 12, 20), NONE),               # 9 cursor on fainted
    box(GOLD, (12, 9, 4), (15, 11, 5), (7, 5, 3), (20, 16, 7), (27, 22, 10), NONE),              # 10 being moved
]
# an empty place uses 1, 11 and 12 of palette 1
PALETTES[1] += [(0, 0, 0)] * (11 - len(PALETTES[1])) + [(4, 3, 9), (3, 2, 7)]
PALETTES[1][1:2] = [(7, 6, 13)]                 # outline of an empty place; the pattern uses 2


def cut(x, y, x0, y0, x1, y1, size):
    """Is the point inside a box whose corners are cut off (top left and bottom right more)?"""
    if not (x0 <= x <= x1 and y0 <= y <= y1):
        return False
    return (x - x0) + (y - y0) >= size and (x1 - x) + (y1 - y) >= size and \
           (x1 - x) + (y - y0) >= 2 and (x - x0) + (y1 - y) >= 2


def card(kind):
    im = Image.new('P', (W, H), 0)
    p = im.load()
    for y in range(H):
        for x in range(W):
            if not cut(x, y, 0, 0, W - 2, H - 2, 6):
                continue
            edge = not cut(x, y, 1, 1, W - 3, H - 3, 6)
            if kind == 2:
                p[x, y] = 1 if edge else 12 if (x + y) % 8 < 2 else 11
                continue
            p[x, y] = 1 if edge else 5 if y >= 24 else 4
            if not edge and not cut(x, y, 2, 2, W - 4, H - 4, 6):
                p[x, y] = 6
            # the gem behind the Pokémon
            d = abs(x - 18) + abs(y - 19)
            if d <= 16 and not edge:
                p[x, y] = 8 if d == 16 else 7
    if kind == 0:
        for y in range(16, 23):                 # the frame of the HP bar
            for x in range(54, 106):
                if cut(x, y, 54, 16, 105, 22, 1) and (x, y) not in ((54, 22), (105, 16)):
                    p[x, y] = 2
    return im


def button(im, at):
    """Six tiles: left, middle and right of a button that is two tiles high"""
    p = im.load()
    for i, (cx, cy) in enumerate(((0, 0), (1, 0), (2, 0), (0, 1), (1, 1), (2, 1))):
        for y in range(8):
            for x in range(8):
                gx, gy = cx * 8 + x, cy * 8 + y
                if cut(gx, gy, 0, 0, 23, 14, 4):
                    edge = not cut(gx, gy, 1, 1, 22, 13, 4)
                    p[(at + i) % 8 * 8 + x, (at + i) // 8 * 8 + y] = 3 if edge else 4 if gy < 8 else 5
    return im


def main():
    colors = pal(PALETTES)
    tiles = Image.new('P', (64, 32), 0)
    p = tiles.load()
    # tiles 1-16: thin gems on a 32x32 field
    for y in range(32):
        for x in range(32):
            d = abs(x - 15.5) + abs(y - 15.5)
            tile = 1 + y // 8 * 4 + x // 8
            on = d in (12, 13) or (d < 13 and (y == 11 and abs(x - 15.5) < 9)) or d in (31,)
            if on:
                p[tile % 8 * 8 + x % 8, tile // 8 * 8 + y % 8] = 2
    button(tiles, 17)
    tiles.putpalette(colors)
    tiles.save(os.path.join(OUT, 'bg.png'), bits=8)

    cells = []
    for y in range(32):
        for x in range(32):
            tile = 1 + y % 4 * 4 + x % 4
            if 23 <= x < 30 and y in (17, 18):
                tile = 17 + (y - 17) * 3 + (0 if x == 23 else 2 if x == 29 else 1)
            cells.append(tile | 1 << 12)
    with open(os.path.join(OUT, 'bg.bin'), 'wb') as f:
        for cell in cells:
            f.write(cell.to_bytes(2, 'little'))
    for name in ('cancel_button.bin', 'confirm_button.bin'):
        with open(os.path.join(OUT, name), 'wb') as f:
            for y in range(2):
                for x in range(7):
                    f.write((17 + y * 3 + (0 if x == 0 else 2 if x == 6 else 1) | 1 << 12).to_bytes(2, 'little'))

    sheet = Image.new('P', (W, H * 3), 0)
    for kind in range(3):
        sheet.paste(card(kind), (0, H * kind))
    sheet.putpalette(colors[3 * 48:4 * 48] + [0] * (768 - 48))
    sheet.save(os.path.join(OUT, 'card.png'), bits=4)


main()
