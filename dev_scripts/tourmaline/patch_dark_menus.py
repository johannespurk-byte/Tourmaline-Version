#!/usr/bin/env python3
"""Tourmaline dark mode for the bag, the party menu and the summary screen.

Only palettes change: light panels turn into dark violet ones, dark text turns light.
Run from the repository root. Safe to run again: it starts from the original palettes in git.
"""
import colorsys
import subprocess
from io import BytesIO
from PIL import Image

TEXT = (240, 240, 248)
SHADOW = (14, 10, 24)
TINT = (46, 34, 78)


def original(path):
    return subprocess.run(['git', 'show', 'f099ce52b7:' + path], capture_output=True, check=True).stdout


def mix(a, b, t):
    return tuple(round(x + (y - x) * t) for x, y in zip(a, b))


def dark(rgb, base=0.11, scale=0.42, tint=0.55):
    """A light colour becomes a dark one of the same hue, a little violet."""
    h, l, s = colorsys.rgb_to_hls(*(v / 255 for v in rgb))
    l2 = base + (1 - l) * scale
    s2 = min(s, 0.55)
    c = tuple(round(v * 255) for v in colorsys.hls_to_rgb(h, l2, s2))
    return mix(c, TINT, tint)


def dim(rgb, f):
    """Keep the hue and saturation, lower the brightness."""
    h, l, s = colorsys.rgb_to_hls(*(v / 255 for v in rgb))
    return tuple(round(v * 255) for v in colorsys.hls_to_rgb(h, l * f, s))


def lightness(rgb):
    return colorsys.rgb_to_hls(*(v / 255 for v in rgb))[1]


def read_jasc_bytes(data):
    lines = data.decode().replace('\r', '').split('\n')
    return [tuple(int(v) for v in lines[3 + i].split()) for i in range(int(lines[2]))]


def write_jasc(path, colors):
    out = ['JASC-PAL', '0100', str(len(colors))] + [f'{r} {g} {b}' for r, g, b in colors]
    open(path, 'w', newline='\r\n').write('\n'.join(out) + '\n')


def png_colors(im):
    pal = im.getpalette()
    return [tuple(pal[i * 3:i * 3 + 3]) for i in range(len(pal) // 3)]


def save_png(path, im, colors):
    im.putpalette([v for c in colors for v in c])
    im.save(path, bits=4) if len(colors) <= 16 else im.save(path)


# ---------------------------------------------------------------- bag
def bag(path, female):
    c = read_jasc_bytes(original(path))
    # palette 0: the screen
    c[1] = (50, 42, 78)            # description and icon boxes
    c[2] = (112, 98, 150)          # their light edge
    c[3] = (84, 72, 118)
    c[4] = (64, 54, 96)
    c[9] = (36, 30, 58)            # inside of the item list
    c[10] = (70, 56, 108)          # its top and bottom bar
    c[14] = (150, 120, 220) if not female else (220, 120, 190)   # edge of the list and the pocket bar
    c[12] = (64, 38, 104) if not female else (96, 36, 84)        # stripes
    c[13] = (42, 32, 76) if not female else (64, 28, 62)
    # palette 1: the text
    c[16 + 1] = TEXT
    c[16 + 3] = (92, 80, 128)      # shadow, also the grey cursor
    c[16 + 4] = (120, 40, 60)      # shadow of the pocket name
    c[16 + 9] = (70, 56, 108)
    c[16 + 10] = (36, 30, 58)
    c[16 + 11] = (30, 18, 50)      # the strip behind the pocket dots
    c[16 + 12] = c[12]
    c[16 + 13] = c[13]
    write_jasc(path, c)
    print(path, 'dark')


bag('graphics/bag/menu_male.pal', False)
bag('graphics/bag/menu_female.pal', True)


# ---------------------------------------------------------------- party menu
p = 'graphics/party_menu/bg.png'
im = Image.open(BytesIO(original(p)))
c = png_colors(im)
c[0] = (24, 18, 40)                          # backdrop
for pal in (1, 2):
    b = pal * 16
    c[b + 3] = (38, 30, 62)                  # outer frame
    c[b + 4] = (54, 44, 84)                  # stripes
    c[b + 5] = (46, 37, 74)
    c[b + 11] = (76, 62, 116) if pal == 1 else (60, 110, 120)
    c[b + 12] = (22, 16, 36) if pal == 1 else (20, 50, 56)
for pal in range(3, 11):
    b = pal * 16
    if b + 15 >= len(c):
        break
    # slot colours 4..8 darker, the text shadow dark
    for i in (4, 5, 6, 7, 8):
        if c[b + i] != (255, 0, 255):
            c[b + i] = dim(c[b + i], 0.55)
    c[b + 2] = (30, 24, 46)
save_png(p, im, c)
print(p, 'dark')


# ---------------------------------------------------------------- summary screen
for p in ('graphics/summary_screen/tiles.png', 'graphics/summary_screen/iv_ev_tiles.png'):
    im = Image.open(BytesIO(original(p)))
    c = png_colors(im)
    for pal in range(0, 6):
        b = pal * 16
        if pal == 4:
            continue                          # the page bar on top keeps its colours
        for i in range(1, 16):
            col = c[b + i]
            if i == 2:
                continue                      # white: the letters of the headers
            if lightness(col) >= 0.62:
                c[b + i] = dark(col)
            elif colorsys.rgb_to_hls(*(v / 255 for v in col))[2] > 0.6:
                c[b + i] = dim(col, 0.75)     # the loud frames a little calmer
        c[b + 1] = (120, 100, 170)            # the dark outlines turn into light violet edges
        c[b + 6] = (150, 130, 200)
    c[0] = (24, 18, 40)                       # backdrop
    for pal in (6, 7):
        b = pal * 16
        c[b + 1] = TEXT
        c[b + 2] = SHADOW
        c[b + 5] = (255, 110, 110)
        c[b + 6] = (96, 20, 36)
        c[b + 8] = (0, 60, 100)
        c[b + 10] = (100, 30, 30) if pal == 6 else c[b + 10]
    c[7 * 16 + 8] = (80, 80, 30)
    save_png(p, im, c)
    print(p, 'dark')
