#!/usr/bin/env python3
"""Tourmaline mugshots: a new banner for the mugshot battle transition and 16 colours.

Writes graphics/battle_transitions/elite_four_bg.png and elite_four_bg_map.bin (the banner)
and one palette per colour (<colour>_bg.pal). Run from the repository root.

Palette layout of the banner (BG palette 15):
  0      transparent
  1..4   dark metal, darkest first (frames and the zigzag edge)
  5..9   the opponent's colour, darkest first
  10..14 the player's colour (brendan_bg.pal / may_bg.pal), darkest first
  15     white (highlights and speed lines)
"""
import random
import struct
from PIL import Image

D = 'graphics/battle_transitions/'
W, H = 256, 160
METAL = [(16, 14, 24), (36, 32, 50), (64, 60, 82), (100, 96, 120)]
WHITE = (255, 255, 255)
PLAYER = [(106, 180, 213), (123, 197, 230), (139, 213, 246), (156, 230, 255), (172, 246, 255)]

COLORS = {
    'purple':     ((110, 0, 140), (255, 96, 255)),
    'green':      ((0, 130, 20), (140, 255, 140)),
    'pink':       ((210, 50, 140), (255, 176, 240)),
    'blue':       ((0, 16, 130), (90, 110, 240)),
    'yellow':     ((176, 164, 30), (255, 255, 140)),
    'brown':      ((84, 46, 18), (196, 136, 82)),
    'gold':       ((164, 112, 0), (255, 232, 96)),
    'silver':     ((96, 98, 104), (222, 224, 230)),
    'red':        ((136, 0, 8), (255, 92, 84)),
    'orange':     ((188, 72, 0), (255, 196, 82)),
    'white':      ((176, 178, 196), (255, 255, 255)),
    'black':      ((6, 6, 10), (72, 72, 86)),
    'light_blue': ((56, 150, 214), (184, 240, 255)),
    'dark_green': ((0, 54, 26), (44, 136, 74)),
    'bronze':     ((116, 64, 26), (228, 162, 98)),
    'platinum':   ((122, 126, 158), (246, 246, 255)),
}


def shades(dark, light, n=5):
    return [tuple(round(d + (l - d) * i / (n - 1)) for d, l in zip(dark, light)) for i in range(n)]


def palette(opp, player=PLAYER):
    return [(0, 0, 0)] + METAL + opp + player + [WHITE]


def write_jasc(path, colors):
    out = ['JASC-PAL', '0100', str(len(colors))] + [f'{r} {g} {b}' for r, g, b in colors]
    open(path, 'w', newline='\r\n').write('\n'.join(out) + '\n')


def tri(x, period=16, amp=4):
    p = x % period
    return abs(p - period // 2) * amp * 2 // period


def draw():
    img = [[0] * W for _ in range(H)]
    rnd = random.Random(7)

    def band(top, bottom, first, slope):
        """A banner: shades first..first+4, diagonal stripes, glossy top, speed lines."""
        h = bottom - top
        for y in range(top, bottom):
            t = (y - top) / h
            level = 4 - min(4, int(t * 4.6))          # light at the top, dark at the bottom
            for x in range(W):
                stripe = ((x + slope * y) // 16) % 2      # 16 px wide stripes, 32 px period
                v = max(0, level - stripe)
                img[y][x] = first + v
        # a glossy line along the stripe edges
        for y in range(top, bottom):
            for x in range(W):
                if (x + slope * y) % 16 == 0 and ((x + slope * y) // 16) % 2 == 0:
                    img[y][x] = 15 if y < top + h // 3 else first + 4
        # speed lines
        for _ in range(14):
            y = rnd.randrange(top + 3, bottom - 3)
            x0 = rnd.randrange(W)
            n = rnd.randrange(18, 64)
            for i in range(n):
                img[y][(x0 + i) % W] = 15

    def frame_top(y_top, y_body, y_bot):
        # white highlight line, dark frame, body, then a zigzag dark edge with a white rim
        for x in range(W):
            img[y_top][x] = 15
            img[y_top + 1][x] = 1
            img[y_top + 2][x] = 2
        band(y_top + 3, y_bot, 5, 1)
        for x in range(W):
            z = y_bot + tri(x)
            for y in range(y_bot, z + 1):
                img[y][x] = 1 if y < z else 2
            img[z + 1][x] = 15

    def frame_bottom(y_top, y_bot):
        for x in range(W):
            z = y_top - tri(x + 8)
            img[z - 1][x] = 15
            for y in range(z, y_top + 1):
                img[y][x] = 2 if y == z else 1
        band(y_top + 1, y_bot - 3, 10, -1)
        for x in range(W):
            img[y_bot - 3][x] = 2
            img[y_bot - 2][x] = 1
            img[y_bot - 1][x] = 15

    frame_top(12, 15, 70)       # top banner: y 12..~76 (scrolls with the top half)
    frame_bottom(88, 146)       # bottom banner: y ~83..145
    # a dark band between the two zigzag edges
    for y in range(70, 88):
        for x in range(W):
            if img[y][x] == 0:
                img[y][x] = 1
    return img


def build():
    img = draw()
    tiles, index, tmap = [], {}, []
    for ty in range(H // 8):
        for tx in range(W // 8):
            t = tuple(img[ty * 8 + y][tx * 8 + x] for y in range(8) for x in range(8))
            if t not in index:
                index[t] = len(tiles)
                tiles.append(t)
            tmap.append(index[t])
    assert all(v == 0 for v in tiles[0]), 'tile 0 must be empty'
    print(len(tiles), 'tiles')
    cols = 16
    rows = (len(tiles) + cols - 1) // cols
    sheet = Image.new('P', (cols * 8, rows * 8), 0)
    px = sheet.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[(i % cols) * 8 + x, (i // cols) * 8 + y] = t[y * 8 + x]
    pal = palette(shades(*COLORS['purple']))
    sheet.putpalette([v for c in pal for v in c])
    sheet.save(D + 'elite_four_bg.png', bits=4)
    # tilemap: palette 15 on every tile, 32x20
    open(D + 'elite_four_bg_map.bin', 'wb').write(struct.pack('<%dH' % len(tmap), *[(15 << 12) | t for t in tmap]))
    return img


def preview(img, path):
    out = Image.new('RGB', (W * 2, H * 4 + 12))
    for k, name in enumerate(['purple', 'gold', 'black', 'light_blue']):
        pal = palette(shades(*COLORS[name]))
        for y in range(H):
            for x in range(W):
                v = img[y][x]
                out.putpixel((x, y + k * H), pal[v] if v else (40, 40, 40))
        for y in range(H):
            for x in range(W):
                v = img[y][x]
                c = palette(shades(*COLORS[['silver', 'red', 'bronze', 'platinum'][k]]))[v] if v else (40, 40, 40)
                out.putpixel((x + W, y + k * H), c)
    out.save(path)


if __name__ == '__main__':
    import sys
    img = build()
    for name, ends in COLORS.items():
        write_jasc(D + f'{name}_bg.pal', palette(shades(*ends)))
    if len(sys.argv) > 1:
        preview(img, sys.argv[1])
