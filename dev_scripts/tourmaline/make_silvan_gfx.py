#!/usr/bin/env python3
"""Tourmaline: the sprites of SILVAN, who leads the first totem trial (MOSSGROVE). Run from the repository root.
   Chestnut hair with a wreath of leaves and a white blossom, a moss green jacket and a cape that ends in leaves.
   graphics/trainers/front_pics/silvan.png (battle) and graphics/object_events/pics/people/silvan.png (maps)"""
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


# ------------------------------------------------------------------ in battle
im = load(F + 'cooltrainer_m.png')
px = im.load()
for y in range(36, 60):                                   # trousers and boots in the colours of bark
    for x in range(64):
        px[x, y] = {5: 3, 6: 10, 7: 11, 8: 9}.get(px[x, y], px[x, y])
cape = Image.new('P', (64, 64))
d = ImageDraw.Draw(cape)
d.polygon([(26, 21), (21, 27), (18, 36), (14, 46), (11, 55), (17, 51), (20, 57), (24, 50), (28, 55), (31, 47), (36, 53), (39, 47), (45, 55), (46, 49), (52, 54), (49, 43), (45, 34), (39, 25)], fill=7)
c = cape.load()
for y in range(20, 58):
    for x in range(64):
        if c[x, y]:
            edge = any(not c[x + i, y + j] for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))
            c[x, y] = 15 if edge else 6 if x < 20 or x > 47 or (x + y // 3) % 7 == 0 else 7
for a, b in (((22, 30), (14, 51)), ((25, 40), (20, 54)), ((43, 33), (50, 51)), ((41, 38), (45, 52))):    # the veins of the leaves
    d.line([a, b], fill=5)
for y in range(64):
    for x in range(64):
        if px[x, y] == 0 and c[x, y]:
            px[x, y] = c[x, y]
# the wreath
LEAF = ('.88.', '8658', '8668', '.88.')
for x, y in ((19, 9), (23, 7), (27, 6), (31, 6), (34, 8)):
    stamp(px, x, y, LEAF)
stamp(px, 18, 5, ('.fff.', 'feeef', 'fecef', 'feeef', '.fff.'))   # the blossom
save(im, [KEY, (255, 230, 205), (246, 205, 156), (205, 156, 115), (115, 82, 65), (176, 224, 128), (96, 168, 88), (56, 112, 72), (32, 72, 56),
          (72, 40, 24), (184, 120, 72), (128, 72, 40), (255, 246, 189), (213, 205, 131), (255, 255, 255), (0, 0, 0)], F + 'silvan.png')

# ------------------------------------------------------------------ on the maps
im = load(P + 'man_3.png')
px = im.load()
for f in range(9):
    x0, o = f * 16, 0 if f < 3 else 1
    side, back = f in (2, 7, 8), f in (1, 5, 6)
    # wreath and blossom
    if side:
        stamp(px, x0 + 2, 13 + o, ('.8.8.8.8..', '9898989898'), (5, 6, 7))
        stamp(px, x0 + 8, 11 + o, ('ee', 'ee'))
    else:
        stamp(px, x0 + 2, 13 + o, ('..8.8.8.8.8.', '989898989898'), (5, 6, 7))
        stamp(px, x0 + (11 if not back else 3), 12 + o, ('ee', 'ee'))
    # the cape
    if back:
        stamp(px, x0 + 3, 22 + o, ('.99999999.', '9989889899', '9989889899', '9989889899', '9989889899', 'a99a99a99a', '.aa.aa.aa.'))
    elif side:
        for j in range(6):
            stamp(px, x0 + 11 + (j > 2), 22 + o + j, ('9a',) if j < 5 else ('a.',), (0, 9, 10, 15))
save(im, [KEY, (255, 213, 180), (255, 197, 148), (222, 148, 115), (123, 65, 65), (184, 120, 72), (136, 80, 40), (72, 40, 24), (152, 216, 112), (64, 144, 72), (24, 72, 48),
          (144, 104, 72), (96, 64, 48), (48, 32, 24), (255, 255, 255), (0, 0, 0)], P + 'silvan.png')

if '--preview' in sys.argv:
    out = Image.new('RGB', (1160, 780), 'white')
    out.paste(Image.open(F + 'silvan.png').convert('RGB').resize((512, 512), 0), (0, 0))
    out.paste(Image.open(P + 'silvan.png').convert('RGB').resize((1152, 256), 0), (0, 520))
    out.save(sys.argv[-1])
