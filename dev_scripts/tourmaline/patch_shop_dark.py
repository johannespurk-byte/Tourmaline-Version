#!/usr/bin/env python3
"""Tourmaline: the shop in the colours of the other menus: only the palette of graphics/shop/menu.png changes."""
from PIL import Image
P = 'graphics/shop/menu.png'
DARK = {1: (28, 24, 44), 2: (48, 42, 72), 3: (64, 56, 92), 4: (88, 80, 120), 5: (104, 96, 136), 6: (16, 14, 28), 7: (64, 224, 168), 8: (64, 224, 168),
        9: (36, 32, 56), 10: (46, 40, 72), 11: (80, 72, 112)}
for p in (P, 'graphics/shop/money.png'):
    im = Image.open(p)
    pal = im.getpalette()
    for i, c in DARK.items():
        pal[i * 3:i * 3 + 3] = c
    im.putpalette(pal)
    im.save(p, bits=4)
