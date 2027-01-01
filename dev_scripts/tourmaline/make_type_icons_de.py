#!/usr/bin/env python3
"""Tourmaline: the type signs with German names, from the English ones in graphics/types/.
Writes graphics/tourmaline_ui/types_de.png (one sign below the other, in the order of enum Type).
Run from the repository root."""
from PIL import Image

NAMES = [('none', None), ('normal', 'NORMAL'), ('fight', 'KAMPF'), ('flying', 'FLUG'), ('poison', 'GIFT'), ('ground', 'BODEN'),
         ('rock', 'GESTEIN'), ('bug', 'KÄFER'), ('ghost', 'GEIST'), ('steel', 'STAHL'), ('mystery', None), ('fire', 'FEUER'),
         ('water', 'WASSER'), ('grass', 'PFLANZE'), ('electric', 'ELEKTRO'), ('psychic', 'PSYCHO'), ('ice', 'EIS'),
         ('dragon', 'DRACHE'), ('dark', 'UNLICHT'), ('fairy', 'FEE'), ('stellar', None), ('sound', None)]
FONT = {
    'A': '010 101 101 111 101 101 101', 'B': '110 101 101 110 101 101 110', 'C': '011 100 100 100 100 100 011',
    'D': '110 101 101 101 101 101 110', 'E': '111 100 100 110 100 100 111', 'F': '111 100 100 110 100 100 100',
    'G': '011 100 100 101 101 101 011', 'H': '101 101 101 111 101 101 101', 'I': '1 1 1 1 1 1 1',
    'K': '101 101 110 100 110 101 101', 'L': '100 100 100 100 100 100 111', 'M': '10001 11011 10101 10101 10001 10001 10001',
    'N': '1001 1101 1101 1011 1011 1001 1001', 'O': '010 101 101 101 101 101 010', 'P': '110 101 101 110 100 100 100',
    'R': '110 101 101 110 110 101 101', 'S': '011 100 100 010 001 001 110', 'T': '111 010 010 010 010 010 010',
    'U': '101 101 101 101 101 101 111', 'W': '10001 10001 10001 10101 10101 11011 10001', 'Y': '101 101 101 010 010 010 010',
    'Z': '111 001 001 010 100 100 111', 'Ä': '101 000 010 101 111 101 101',
}
out = None
for i, (name, german) in enumerate(NAMES):
    im = Image.open('graphics/types/%s.png' % name)
    if out is None:
        out = Image.new('P', (32, 16 * len(NAMES)))
        out.putpalette(Image.open('graphics/types/fire.png').getpalette())
    if german:
        px, ground = im.load(), im.getpixel((3, 3))
        for y in range(3, 13): # the ground without the word
            for x in range(1, 31):
                px[x, y] = ground
        width = sum(len(FONT[c].split()[0]) + 1 for c in german)
        x0 = (32 - width) // 2 + (width < 32)
        dots = []
        pal = im.getpalette()
        old = {v for v in Image.open('graphics/types/%s.png' % name).crop((3, 4, 29, 12)).convert('P').tobytes()} - {ground}
        ink = max(old, key=lambda v: sum(pal[v * 3:v * 3 + 3]))     # the letters are the lightest colour ...
        shade = min(old, key=lambda v: sum(pal[v * 3:v * 3 + 3]))   # ... and their shadow the darkest
        for c in german:
            rows = FONT[c].split()
            dots += [(x0 + x, 4 + y) for y, row in enumerate(rows) for x, v in enumerate(row) if v == '1']
            x0 += len(rows[0]) + 1
        for x, y in dots:
            for a, b in ((1, 0), (0, 1), (1, 1)):
                if x + a < 32 and (x + a, y + b) not in dots:
                    px[x + a, y + b] = shade
        for x, y in dots:
            px[x, y] = ink
    out.paste(im, (0, 16 * i))
out.save('graphics/tourmaline_ui/types_de.png', bits=4)
