#!/usr/bin/env python3
"""Draws the party menu: six leaning cards at the left, a board with the chosen Pokémon at the right.

Writes graphics/party_menu/bg.png (a whole screen, the buttons and the eleven palettes), bg.bin, the
two buttons, card.png (136x24: with room for the HP, without, empty) and the status icons in both
languages (graphics/interface/status_icons*.png). Run it again after changing a colour here;
src/party_menu.c and src/data/party_menu.h use the files.
"""
import os
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'graphics')
OUT = os.path.join(ROOT, 'party_menu')
W, H = 136, 24
BOARD = 17                  # the first column of the board
FOOT = 18                   # the first row of the line at the bottom


def pal(rows):
    flat = []
    for row in rows:
        row = row + [(0, 0, 0)] * (16 - len(row))
        for color in row:
            flat += [c * 8 + c // 4 for c in color]
    return flat


def box(outline, fill, band, dark, gem, shine, extra):
    """One palette of a card: 1 outline, 2 shadow, 3 text, 4 fill, 5 lower band, 6 dark edge,
    7 ground of the Pokémon, 8 its edge, 9-12 HP bar and gender, 13 empty bar, 14/15 free."""
    return [(0, 0, 0), outline, (1, 1, 4), (31, 31, 31), fill, band, dark, gem, shine] + extra + [(7, 7, 11), (31, 26, 10), (22, 15, 6)]


GREEN = [(18, 31, 21), (9, 25, 15), (12, 24, 31), (4, 8, 16)]
YELLOW = [(31, 28, 10), (27, 20, 3), (31, 18, 25), (14, 4, 10)]
RED = [(31, 15, 13), (25, 6, 7), (31, 0, 31), (31, 0, 31)]
NONE = [(0, 0, 0)] * 4
MINT, GOLD = (17, 31, 23), (31, 27, 12)
GROUND = [(1, 2, 5), (2, 2, 6), (2, 3, 7), (3, 4, 9), (3, 5, 11), (4, 7, 13),                   # 0-5 the slopes
          (9, 12, 18), (2, 4, 8), (3, 6, 10), (4, 9, 13), (5, 12, 16), (8, 18, 20),             # 6 edge, 7-11 the light on the board
          MINT, (1, 1, 3), (6, 8, 14), (12, 24, 21)]                                            # 12 line, 13 foot, 14 rows, 15 glow
PALETTES = [
    GROUND,                                                                                     # 0 ground and board
    [(1, 1, 3), (1, 1, 3), (2, 2, 6), (9, 10, 16), (5, 6, 11), (4, 4, 8)],                       # 1 button
    [(1, 1, 3), (1, 1, 3), (2, 2, 6), (31, 31, 31), (7, 20, 17), (4, 13, 13)],                   # 2 chosen button
    box((8, 10, 17), (3, 5, 10), (2, 4, 8), (2, 2, 5), (5, 7, 13), (8, 11, 18), GREEN),         # 3 normal
    box((9, 13, 22), (4, 7, 14), (3, 5, 11), (2, 3, 7), (6, 10, 18), (11, 15, 24), YELLOW),      # 4 partner
    box((17, 6, 9), (8, 3, 6), (6, 2, 5), (4, 1, 3), (11, 4, 7), (16, 7, 10), RED),             # 5 fainted
    box(MINT, (12, 9, 4), (9, 7, 3), (5, 4, 2), (20, 15, 6), (27, 22, 10), NONE),                # 6 chosen for something
    box((31, 31, 31), (5, 17, 15), (4, 13, 13), (1, 5, 6), (10, 27, 20), (20, 31, 26), NONE),    # 7 cursor
    box((31, 31, 31), (5, 13, 22), (4, 10, 18), (2, 5, 9), (10, 21, 28), (20, 28, 31), NONE),    # 8 cursor on partner
    box((31, 31, 31), (19, 6, 9), (15, 4, 7), (6, 1, 3), (27, 10, 12), (31, 18, 18), NONE),      # 9 cursor on fainted
    box(GOLD, (12, 9, 4), (9, 7, 3), (5, 4, 2), (20, 15, 6), (27, 22, 10), NONE),                # 10 being moved
]
# an empty place uses 1, 11 and 12 of palette 1
PALETTES[1] += [(0, 0, 0)] * (11 - len(PALETTES[1])) + [(2, 3, 7), (2, 2, 6)]
PALETTES[1][1] = (4, 5, 10)


def card(kind):
    """Both ends lean like the boxes in battle; the left one stands at the edge of the screen."""
    im = Image.new('P', (W, H), 0)
    p = im.load()
    for y in range(1, H - 1):
        right = W - 2 - (y - 1) // 3
        for x in range(right + 1):
            edge = y in (1, H - 2) or x == right
            if kind == 2:
                p[x, y] = 1 if edge else 12 if (x + y) % 8 < 2 else 11
                continue
            slope = 38 - y // 3             # where the ground of the Pokémon ends
            p[x, y] = 1 if edge else 7 if x < slope else 8 if x == slope else 5 if y >= 13 else 4
            if not edge and (y == H - 3 or x == right - 1):
                p[x, y] = 6
    if kind == 0:
        for y in range(15, 20):             # the frame of the HP bar
            for x in range(40, 90):
                if (x, y) not in ((40, 15), (89, 15), (40, 19), (89, 19)):
                    p[x, y] = 2
    return im


def button(p, x0, y0):
    for y in range(1, 15):
        for x in range(2, 55):
            left, right = 6 - y // 3, 54 - y // 3
            if left <= x <= right:
                p[x0 + x, y0 + y] = 3 if y in (1, 14) or x in (left, right) else 4 if y < 8 else 5


def screen():
    im = Image.new('P', (240, 160), 0)
    p = im.load()
    bayer = ((0, 8, 2, 10), (12, 4, 14, 6), (3, 11, 1, 9), (15, 7, 13, 5))
    for y in range(160):
        for x in range(240):
            # broad leaning stripes, lighter towards the upper right
            level = (x + (160 - y)) / 400 * 4.2 + bayer[y % 4][x % 4] / 16 - 0.5
            level += 0.9 if (x * 3 + y) % 168 < 84 else 0
            p[x, y] = max(0, min(5, int(level)))
    # the board: a spot of light behind the Pokémon, rows for the words below it
    x0, x1 = BOARD * 8 + 2, 238
    for y in range(2, FOOT * 8 - 2):
        lean = (FOOT * 8 - 3 - y) // 24
        for x in range(x0 + lean - 2, x1):
            edge = y in (2, FOOT * 8 - 3) or x == x1 - 1
            if y < 72:
                dx, dy = (x - 188) / 50, (y - 40) / 34
                light = 4.9 - (dx * dx + dy * dy) * 3.2 + bayer[y % 4][x % 4] / 16 - 0.5
                # a ring and rays, as on a stage
                d = (dx * dx + dy * dy) ** 0.5
                if 0.93 < d < 1.0 and (x + y) % 2:
                    light += 1.2
                color = 7 + max(0, min(4, int(light)))
                if ((x - 188) / 30) ** 2 + ((y - 65) / 5) ** 2 < 1:
                    color = 10 if (x + y) % 2 else 9        # the ground it stands on
            else:
                color = 13 if y < 73 else 7
                if 86 <= y < 99 or 112 <= y < 125:
                    color = 8
            p[x, y] = 6 if edge else color
        for x in range(x0 + lean - 2, x0 + lean + 1):
            p[x, y] = 12
    # the line at the bottom
    for y in range(FOOT * 8, 160):
        for x in range(240):
            p[x, y] = 12 if y == FOOT * 8 and x < 126 else 6 if y == FOOT * 8 else 13
    return im


def tiles_of(im):
    return [im.crop((x, y, x + 8, y + 8)) for y in range(0, im.height, 8) for x in range(0, im.width, 8)]


def background():
    plain = screen()
    button_im = Image.new('P', (56, 16), 0)
    p = button_im.load()
    for x in range(56):
        p[x, 0] = 3                         # the line goes on above the button
    button(p, 0, 0)
    tiles, index, cells = [], {}, []

    def add(tile):
        key = tile.tobytes()
        if key not in index:
            index[key] = len(tiles)
            tiles.append(tile)
        return index[key]

    add(Image.new('P', (8, 8), 13))
    grid = [add(t) for t in tiles_of(plain)]
    buttons = [add(t) for t in tiles_of(button_im)]
    for y in range(32):
        for x in range(32):
            if y >= 20 or x >= 30:
                cells.append(0)
            elif y >= FOOT and x >= 23:
                cells.append(buttons[(y - FOOT) * 7 + x - 23] | 1 << 12)
            else:
                cells.append(grid[y * 30 + x])
    while len(tiles) % 16:
        tiles.append(Image.new('P', (8, 8), 0))
    sheet = Image.new('P', (128, len(tiles) // 16 * 8), 0)
    for i, tile in enumerate(tiles):
        sheet.paste(tile, (i % 16 * 8, i // 16 * 8))
    sheet.putpalette(pal(PALETTES))
    sheet.save(os.path.join(OUT, 'bg.png'), bits=8)
    with open(os.path.join(OUT, 'bg.bin'), 'wb') as f:
        for cell in cells:
            f.write(cell.to_bytes(2, 'little'))
    for name in ('cancel_button.bin', 'confirm_button.bin'):
        with open(os.path.join(OUT, name), 'wb') as f:
            for tile in buttons:
                f.write((tile | 1 << 12).to_bytes(2, 'little'))
    print(len(tiles), 'tiles')


LETTERS = {
    'A': '010101111101101', 'B': '110101110101110', 'D': '110101101101110', 'E': '111100110100111', 'F': '111100110100100',
    'G': '011100101101011', 'I': '111010010010111', 'K': '101101110101101', 'L': '100100100100111', 'N': '110101101101101',
    'O': '111101101101111', 'P': '110101110100100', 'R': '110101110101101', 'S': '011100010001110', 'T': '111010010010010',
    'Z': '111001010100111', 
}
STATUS = [('PSN', 'GIF', 3), ('PAR', 'PAR', 4), ('SLP', 'SLF', 5), ('FRZ', 'GFR', 6), ('BRN', 'BRT', 7),
          ('PRS', 'PRS', 8), ('FNT', 'KO', 9), ('FRB', 'FRB', 10), ('DAZ', 'BEN', 11)]
STATUS_COLORS = [(0, 0, 0), (31, 31, 31), (2, 2, 5), (20, 7, 23), (23, 16, 2), (13, 14, 18), (6, 18, 27), (27, 9, 4),
                 (27, 10, 18), (17, 3, 5), (9, 13, 28), (6, 19, 15)]


def status(column, name):
    im = Image.new('P', (32, 8 * len(STATUS)), 0)
    p = im.load()
    for i, row in enumerate(STATUS):
        for y in range(8):
            for x in range(24 - 2):
                p[x + 2 - y // 3, i * 8 + y] = row[2]
        for n, letter in enumerate(row[column]):
            for j, bit in enumerate(LETTERS[letter]):
                if bit == '1':
                    p[13 - 2 * len(row[column]) + n * 4 + j % 3, i * 8 + 1 + j // 3] = 1
    im.putpalette(pal([STATUS_COLORS]) + [0] * (768 - 48))
    im.save(os.path.join(ROOT, 'interface', name), bits=4)


def main():
    background()
    sheet = Image.new('P', (W, H * 3), 0)
    for kind in range(3):
        sheet.paste(card(kind), (0, H * kind))
    sheet.putpalette(pal(PALETTES)[3 * 48:4 * 48] + [0] * (768 - 48))
    sheet.save(os.path.join(OUT, 'card.png'), bits=4)
    status(0, 'status_icons.png')
    status(1, 'status_icons_de.png')


main()
