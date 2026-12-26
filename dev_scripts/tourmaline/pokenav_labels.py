#!/usr/bin/env python3
# Tourmaline: writes the name of the region into the two labels of the POKéNAV that were "HOENN MAP".
# Usage from the repo root: python3 dev_scripts/tourmaline/pokenav_labels.py
import struct
from PIL import Image

G = {  # the letters of the POKéNAV, 9 rows
    'E': '1111 1 1 1 111 1 1 1 1111', 'T': '11111 001 001 001 001 001 001 001 001', 'R': '1111 10001 10001 10001 1111 101 1001 10001 10001',
    'N': '10001 10001 11001 11001 10101 10101 10011 10011 10001', 'I': '11111 001 001 001 001 001 001 001 11111', 'A': '0111 10001 10001 10001 11111 10001 10001 10001 10001',
    'M': '10001 11011 11011 10101 10101 10001 10001 10001 10001', 'P': '1111 10001 10001 10001 1111 1 1 1 1',
}


def bits(p):  # the bit depth of a PNG
    return struct.unpack('>B', open(p, 'rb').read()[24:25])[0]


def write(im, text, x, y, right, back):
    for a in range(x, right):
        for b in range(y, y + 10):
            im.putpixel((a, b), back)
    white = set()
    for c in text:
        if c != ' ':
            white |= {(x + i, y + j) for j, row in enumerate(G[c].split()) for i, v in enumerate(row) if v == '1'}
        x += 3 if c == ' ' else 5 if c == 'E' else 6
    assert x <= right, (text, x, right)
    for a, b in white:
        for p in ((a + 1, b), (a, b + 1), (a + 1, b + 1)):
            im.putpixel(p, 2)
    for p in white:
        im.putpixel(p, 1)


p = 'graphics/pokenav/options/hoenn_map.png'  # four pieces of 32x16 below each other
im = Image.open(p); im.load()
n = im.height // 16
o = Image.new('P', (32 * n, 16))
for k in range(n):
    o.paste(im.crop((0, 16 * k, 32, 16 * k + 16)), (32 * k, 0))
write(o, 'ETERNIA MAP', 16, 4, 112, 4)
for k in range(n):
    im.paste(o.crop((32 * k, 0, 32 * k + 32, 16)), (0, 16 * k))
im.save(p, bits=bits(p))

p = 'graphics/pokenav/left_headers/hoenn_map.png'  # only 52 pixels: the name alone, in the middle
im = Image.open(p); im.load()
write(im, '', 4, 7, 56, 8)
write(im, 'ETERNIA', 9, 7, 56, 8)
im.save(p, bits=bits(p))
