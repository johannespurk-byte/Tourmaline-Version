#!/usr/bin/env python3
"""Tourmaline dark mode for the text boxes and menus of the game.

Light text on a dark violet box: the standard menu palette, the message box of the overworld,
the four extra text palettes, and the white inside of all 20 window frames. Colour pairs that
are used as text + shadow (red, green, blue) get a bright text colour and a dark shadow.

Run from the repository root. Safe to run again: palettes that are already dark are skipped.
"""
import colorsys
import re
from PIL import Image

FILL = (36, 30, 54)      # inside of the boxes (was white)
INNER = (64, 56, 90)     # light inner edge of the frames
TEXT = (240, 240, 248)   # the normal text (was dark grey)
SHADOW = (14, 10, 24)    # its shadow (was light grey)

# text colours 1..9 of a text palette: fill, text, shadow, red, red shadow, green, green shadow, blue, blue shadow
TEXT_COLORS = {
    1: FILL, 2: TEXT, 3: SHADOW,
    4: (255, 112, 120), 5: (96, 20, 36),
    6: (120, 228, 120), 7: (22, 66, 26),
    8: (132, 172, 255), 9: (28, 38, 100),
}


def is_dark(rgb):
    return sum(rgb) < 3 * 128


def read_jasc(path):
    lines = open(path).read().split('\n')
    assert lines[0].strip() == 'JASC-PAL'
    n = int(lines[2])
    return [tuple(int(v) for v in lines[3 + i].split()) for i in range(n)]


def write_jasc(path, colors):
    out = ['JASC-PAL', '0100', str(len(colors))] + [f'{r} {g} {b}' for r, g, b in colors]
    open(path, 'w', newline='\r\n').write('\n'.join(out) + '\n')


def darken_text_colors(colors, extra=None):
    colors = list(colors)
    for i, c in TEXT_COLORS.items():
        colors[i] = c
    for i, c in (extra or {}).items():
        colors[i] = c
    return colors


def text_palette_file(path, extra=None):
    colors = read_jasc(path)
    if is_dark(colors[1]):
        print(f'{path}: already dark')
        return
    write_jasc(path, darken_text_colors(colors, extra))
    print(f'{path}: dark')


def png_palette(path, change):
    im = Image.open(path)
    pal = im.getpalette()
    colors = [tuple(pal[i * 3:i * 3 + 3]) for i in range(16)]
    new = change(colors)
    if new is None:
        print(f'{path}: already dark')
        return
    flat = [v for c in new for v in c]
    im.putpalette(flat + pal[48:])
    im.save(path, bits=4)
    print(f'{path}: dark')


def light_grey(rgb):
    h, l, s = colorsys.rgb_to_hls(*(v / 255 for v in rgb))
    return l > 0.78 and s < 0.35


# the standard menu palette (start menu, item menus, yes/no boxes, ...)
text_palette_file('graphics/interface/std_menu.pal')
for n in range(1, 5):
    path = f'graphics/text_window/text_pal{n}.pal'
    colors = read_jasc(path)
    if not is_dark(colors[1]) and light_grey(colors[1]):
        write_jasc(path, darken_text_colors(colors))
        print(f'{path}: dark')
    else:
        print(f'{path}: left as it is')


# the box of the overworld messages and the standard window: 1..9 are the text colours,
# the light greys of the box itself turn dark
def message_box(colors):
    if is_dark(colors[1]):
        return None
    new = darken_text_colors(colors)
    for i in range(10, 16):
        if light_grey(colors[i]):
            new[i] = FILL if sum(colors[i]) > 3 * 240 else INNER
    return new


png_palette('graphics/text_window/message_box.png', message_box)
png_palette('graphics/text_window/std.png', message_box)


# the 20 frames: their white inside becomes the dark fill, the light inner edge a dark violet
def frame(colors):
    if is_dark(colors[14]):
        return None
    new = list(colors)
    for i in range(1, 16):
        if light_grey(colors[i]):
            new[i] = FILL if sum(colors[i]) > 3 * 240 else INNER
    return new


for n in range(1, 21):
    png_palette(f'graphics/text_window/{n}.png', frame)
