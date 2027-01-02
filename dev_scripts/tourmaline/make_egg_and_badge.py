#!/usr/bin/env python3
"""Tourmaline: the EGG that totem LILLIGANT leaves behind (graphics/object_events/pics/misc/tm_totem_egg.png) and the SILK BADGE of
   MOSSGROVE and the AURORA BADGE of FIRNHEIM as the first badges on the TRAINER CARD (graphics/trainer_card/badges.png). Run from the repository root."""
from PIL import Image

KEY = (115, 197, 164)
PAL = [KEY, (255, 255, 246), (238, 238, 213), (205, 205, 172), (148, 148, 123), (123, 205, 98), (74, 156, 82), (246, 172, 197), (222, 115, 156), (255, 230, 123), (57, 57, 65)]
EGG = (
    '......a7a.......',
    '.....a797a......',
    '....aa878aa.....',
    '...a11578521a...',
    '...a11155221a...',
    '..a1111222223a..',
    '..a1156122233a..',
    '.a11566222663a..',
    '.a111622256633a.',
    '.a112222225633a.',
    '.a122266222333a.',
    '.a222655622334a.',
    '..a22266223334a.',
    '..a3222233344a..',
    '...aa333444aa...',
    '.....aaaaaa.....')
im = Image.new('P', (16, 16))
im.putpalette([v for c in PAL + [(0, 0, 0)] * (16 - len(PAL)) for v in c])
for y, r in enumerate(EGG):
    for x, c in enumerate(r.ljust(16, '.')[:16]):
        im.putpixel((x, y), 0 if c == '.' else int(c, 16))
im.save('graphics/object_events/pics/misc/tm_totem_egg.png', bits=4)

# a round frame with a web in it. 0: background, 1-4: light to dark, f: line
BADGE = (
    '.....ffffff.....',
    '...ff112222ff...',
    '..f1144114422f..',
    '.f112444444223f.',
    '.f142144441243f.',
    'f11442111122443f',
    'f14441244214442f',
    'f21111411411112f',
    'f21111411411112f',
    'f24441244214442f',
    'f22442111122443f',
    '.f342144441243f.',
    '.f322444444233f.',
    '..f3344114433f..',
    '...ff333333ff...',
    '.....ffffff.....')
# a crystal of ice; inside, a bolt of lightning in front of the northern lights. 7, 8: blue, b, c: violet, 9, a: gold
AURORA = (
    '.......ff.......',
    '.....ff11ff.....',
    '...ff112222ff...',
    '.ff1128877822ff.',
    'f11288877aa7822f',
    'f1288877aa97882f',
    'f128877aa978882f',
    'f12877aaaaab882f',
    'f1287bbb9aabc83f',
    'f228bbcc9abcc83f',
    'f22bbcc9abccc83f',
    'f22bcc99bccc833f',
    '.ff22c9ccc8233f.',
    '...ff22cc333f...',
    '.....ff33ff.....',
    '.......ff.......')
im = Image.open('graphics/trainer_card/badges.png')
for n, badge in enumerate((BADGE, AURORA)):
    for y, r in enumerate(badge):
        for x, c in enumerate(r.ljust(16, '.')[:16]):
            im.putpixel((n * 16 + x, y), 0 if c == '.' else int(c, 16))
im.save('graphics/trainer_card/badges.png', bits=4)
