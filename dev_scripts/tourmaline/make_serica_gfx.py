#!/usr/bin/env python3
"""Tourmaline: the sprites of SERICA, the weaver who leads the BUG gym of MOSSGROVE. Run from the repository root.
   Silver lilac hair with the feelers of a moth, a kimono of white silk with a golden web, a plum coloured skirt and a spindle of thread.
   graphics/trainers/front_pics/serica.png (battle) and graphics/object_events/pics/people/serica.png (maps)"""
import sys
from PIL import Image, ImageDraw

F, P = 'graphics/trainers/front_pics/', 'graphics/object_events/pics/people/'
KEY = (115, 197, 164)


def load(path):
    im = Image.open(path)
    out = Image.new('P', im.size)
    out.putdata(list(im.getdata()))
    return out


def save(im, pal, path):
    im.putpalette([v for c in pal for v in c])
    im.save(path, bits=4)


def stamp(px, x, y, rows, only=None):
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            if c != '.' and (only is None or px[x + i, y + j] in only):
                px[x + i, y + j] = int(c, 16)

LINE, GOLD, HAIR, SHINE = 15, 7, 9, 8

# ------------------------------------------------------------------ in battle
im = load(F + 'leader_erika_frlg.png')
px = im.load()
for y in range(64):                                       # the grey pattern of the sleeves becomes plain silk
    for x in range(64):
        if px[x, y] == 7 and y < 60:
            px[x, y] = 6
back = Image.new('P', (64, 64))                           # long hair that falls down behind her
d = ImageDraw.Draw(back)
d.polygon([(27, 8), (39, 9), (43, 16), (44, 25), (48, 34), (51, 44), (48, 47), (45, 40), (40, 28)], fill=HAIR)
d.line([(43, 20), (47, 33), (49, 43)], fill=SHINE)
b = back.load()
for y in range(64):
    for x in range(64):
        if px[x, y] == 0 and b[x, y]:
            px[x, y] = b[x, y]
        elif px[x, y] == 0 and any(0 <= x + i < 64 and 0 <= y + j < 64 and b[x + i, y + j] for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))):
            px[x, y] = LINE
d = ImageDraw.Draw(im)
for pts in ([(30, 7), (28, 4), (25, 2), (22, 2), (21, 4)], [(32, 7), (34, 4), (37, 2), (40, 2), (41, 4)]):      # the feelers of a moth
    d.line([(x + 1, y) for x, y in pts], fill=LINE); d.line(pts, fill=GOLD)
d.ellipse((29, 8, 33, 11), fill=LINE); d.rectangle((30, 9, 32, 10), fill=GOLD); px[30, 9] = 14          # the clasp
cx, cy = 22, 45                                          # a golden web on the big sleeve
for tx, ty in ((20, 34), (26, 33), (19, 41), (19, 48), (21, 53), (25, 40)):
    d.line([(cx, cy), (tx, ty)], fill=GOLD)
d.line([(20, 41), (22, 39), (24, 40), (24, 44)], fill=GOLD); d.line([(20, 42), (20, 47), (22, 49)], fill=GOLD)
d.line([(43, 38), (46, 45)], fill=GOLD); d.line([(46, 38), (42, 45)], fill=GOLD); d.line([(41, 41), (47, 42)], fill=GOLD)
im2 = load(F + 'leader_erika_frlg.png').load()
for y in range(64):                                       # the web stays on the sleeves
    for x in range(64):
        if px[x, y] == GOLD and 32 <= y < 56 and im2[x, y] not in (5, 6, 7):
            px[x, y] = im2[x, y]
stamp(px, 9, 41, ('.fffff.', 'fccbbbf', '.fffff.', '.fcedf.', '.fccdf.', '.fcedf.', '.fccdf.', '.fffff.', 'fccbbbf', '.fffff.'))     # the spindle in her hand
save(im, [KEY, (255, 230, 213), (246, 197, 172), (205, 148, 131), (98, 65, 90), (248, 248, 255), (213, 209, 235), (238, 189, 74), (230, 222, 250), (164, 148, 205),
          (131, 119, 172), (98, 41, 90), (222, 123, 172), (164, 74, 131), (255, 255, 255), (24, 16, 32)], F + 'serica.png')

# ------------------------------------------------------------------ on the maps
im = load(P + 'teala.png')
px = im.load()
for f in range(9):
    x0, o = f * 16, 0 if f < 3 else 1
    side, behind = f in (2, 7, 8), f in (1, 5, 6)
    for y in range(22 + o, 32):                           # white silk above, the plum coloured skirt below
        for x in range(x0, x0 + 16):
            if px[x, y] in (5, 6, 7) and y < 27 + o:
                px[x, y] = {5: 14, 6: 13, 7: 12}[px[x, y]]
            elif px[x, y] in (11, 12, 13):
                px[x, y] = {11: 5, 12: 6, 13: 7}[px[x, y]]
    if side:
        stamp(px, x0 + 3, 8 + o, ('b.b...', '.bb...', '..bb..'))
        stamp(px, x0 + 5, 12 + o, ('bb',), (8, 9, 10))
    else:
        stamp(px, x0 + 3, 8 + o, ('bb......bb', '.bb....bb.', '..bb..bb..'))
        if not behind:
            stamp(px, x0 + 7, 12 + o, ('bb', 'bb'), (8, 9, 10))
save(im, [KEY, (255, 222, 197), (246, 197, 172), (213, 148, 131), (115, 74, 90), (222, 123, 172), (172, 82, 139), (98, 41, 90), (238, 230, 255), (180, 164, 222),
          (82, 65, 123), (238, 189, 74), (139, 127, 180), (213, 209, 235), (255, 255, 255), (24, 16, 32)], P + 'serica.png')

if '--preview' in sys.argv:
    out = Image.new('RGB', (1160, 780), 'white')
    out.paste(Image.open(F + 'serica.png').convert('RGB').resize((512, 512), 0), (0, 0))
    out.paste(Image.open(P + 'serica.png').convert('RGB').resize((1152, 256), 0), (0, 520))
    out.save(sys.argv[-1])
