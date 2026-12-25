#!/usr/bin/env python3
"""Tourmaline: the whirl of the nightmare scene (src/tourmaline/nightmare.c), 256x256 with 14 shades.
   It looks the same after half a turn, so half of the tiles is enough. Run from the repository root."""
import math
import os
import struct
from PIL import Image

OUT = 'graphics/tourmaline_nightmare/'
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


def shade(x, y):
    dx, dy = x - 127.5, (y - 127.5) * 1.15
    r = math.hypot(dx, dy)
    a = math.atan2(dy, dx)
    p = a / math.pi * 14 + 13 * math.log(r + 6) + 1.3 * math.sin(6 * a + r / 13)   # two arms with frayed edges
    return 1 + int(p + BAYER[y % 4][x % 4] / 16) % 14


os.makedirs(OUT, exist_ok=True)
im = Image.new('P', (128, 256))
im.putpalette([v for i in range(16) for v in (i * 17, i * 12, min(255, i * 20))] + [0] * (768 - 48))
px = im.load()
tmap = []
for ty in range(32):
    for tx in range(32):
        n = ty * 32 + tx
        bank = min(7, int(math.hypot(tx - 15.5, ty - 15.5) / 2.4))
        if n < 512:
            for j in range(8):
                for i in range(8):
                    px[n % 16 * 8 + i, n // 16 * 8 + j] = shade(tx * 8 + i, ty * 8 + j)
            tmap.append(n | bank << 12)
        else:
            tmap.append(1023 - n | 0xC00 | bank << 12)          # the opposite tile, turned round
im.save(OUT + 'whirl.png', bits=4)
open(OUT + 'whirl.bin', 'wb').write(struct.pack('<1024H', *tmap))
