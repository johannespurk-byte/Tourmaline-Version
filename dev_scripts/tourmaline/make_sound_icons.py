#!/usr/bin/env python3
"""Tourmaline: the icons of the Sound type, made from the letters of the existing icons.

- graphics/types/sound.png and graphics/types/tera/sound.png: "SOUND" (the S of STELLR, OUND of GROUND)
  in the colours of palette 3 (move_types_3.pal): fill = index 13 (new), highlight 11, shadow 12
- graphics/types/battle_icons2.png: a note on the free tenth frame, colour index 12 (new)
Run from the repository root.
"""
from PIL import Image

T = 'graphics/types/'
TEAL = (48, 192, 168)
TEXT_ROWS = range(4, 12)


def grid(path):
    im = Image.open(path)
    px = im.load()
    return im, [[px[x, y] for x in range(im.width)] for y in range(im.height)]


def glyphs(g):
    """Letters of an icon: runs of columns with text pixels (15 white, 14 grey) in the text rows."""
    cols = [x for x in range(32) if any(g[y][x] == 15 for y in TEXT_ROWS)]
    runs, start = [], cols[0]
    for a, b in zip(cols, cols[1:] + [None]):
        if b != a + 1:
            runs.append((start, a + 1))
            start = b
    return runs


def make(stellar_path, ground_path, out_path, fill_old, hi_old, lo_old):
    _, st = grid(stellar_path)
    gim, gr = grid(ground_path)
    s_runs, g_runs = glyphs(st), glyphs(gr)
    # letters: S from STELLR, then O U N D from GROUND (its last four letters)
    letters = [(st, s_runs[0])] + [(gr, r) for r in g_runs[-4:]]
    out = [row[:] for row in gr]
    x0, x1 = g_runs[0][0], g_runs[-1][1]
    for y in TEXT_ROWS:
        for x in range(x0, x1 + 1):
            if out[y][x] in (14, 15):
                out[y][x] = fill_old
    width = sum(b - a for _, (a, b) in letters)
    x = (32 - width) // 2
    for src, (a, b) in letters:
        for y in TEXT_ROWS:
            for c in range(a, b):
                v = src[y][c]
                if v in (14, 15):
                    out[y][x + c - a] = v
                    # the text's shadow pixel right of a letter
                    if c + 1 < 32 and src[y][c + 1] == 14 and c + 1 >= b:
                        out[y][x + c - a + 1] = 14
        x += b - a
    remap = {fill_old: 13, hi_old: 11, lo_old: 12}
    im = Image.new('P', (32, 16))
    im.putpalette(Image.open(stellar_path).getpalette())
    im.putdata([remap.get(v, v) for row in out for v in row])
    pal = im.getpalette()
    pal[13 * 3:13 * 3 + 3] = TEAL
    im.putpalette(pal)
    im.save(out_path)
    print('wrote', out_path)


make(T + 'stellar.png', T + 'ground.png', T + 'sound.png', 4, 7, 6)
make(T + 'tera/stellar.png', T + 'tera/ground.png', T + 'tera/sound.png', 4, 7, 6)

# battle icon: a note on the free last frame of the second sheet
im = Image.open(T + 'battle_icons2.png')
pal = im.getpalette()
pal[12 * 3:12 * 3 + 3] = TEAL
im.putpalette(pal)
NOTE = ['11111111',
        '1CCCCCCC',
        '1CCC22CC',
        '1CCC2C2C',
        '1CCC2CC2',
        '1CCC2CCC',
        '1CCC2CCC',
        '1C222CCC',
        '1C222CCC',
        '1CC2CCCC',
        '1CCCCCCC',
        '11111111']
px = im.load()
for y in range(16):
    for x in range(8):
        px[x, 144 + y] = 0
for y, row in enumerate(NOTE):
    for x, c in enumerate(row):
        px[x, 144 + y] = {'1': 1, '2': 2, 'C': 12}[c]
im.save(T + 'battle_icons2.png')
print('wrote', T + 'battle_icons2.png')
