#!/usr/bin/env python3
"""Tourmaline: the sprites of the FROSTHORN. Run from the repository root.
   EIRA, the guardian of the second totem: snow-white hair, a crown of ice, a dress like a glacier.
   EINAR, the leader of the ELECTRIC gym of FIRNHEIM: hair like the northern lights, a violet guitar and never a jacket.
   graphics/trainers/front_pics/eira.png, einar.png (battle) and graphics/object_events/pics/people/eira.png, einar.png (maps)"""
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


# ------------------------------------------------------------------ EIRA
im = load(F + 'elite_four_glacia.png')
px = im.load()
back = Image.new('P', (64, 64))
d = ImageDraw.Draw(back)
d.polygon([(28, 5), (33, 9), (35, 18), (38, 26), (44, 31), (47, 38), (42, 37), (34, 31), (27, 24)], fill=10)   # long hair in the wind
d.line([(33, 12), (35, 21), (40, 29), (44, 34)], fill=9); d.line([(31, 16), (33, 24), (38, 31)], fill=11)
b = back.load()
for y in range(64):
    for x in range(64):
        if px[x, y] == 0:
            if b[x, y]:
                px[x, y] = b[x, y]
            elif any(0 <= x + i < 64 and 0 <= y + j < 64 and b[x + i, y + j] for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                px[x, y] = 15
for x, y, n in ((20, 2, 4), (24, 0, 5), (28, 1, 4)):       # the crown
    for j in range(n):
        k = 1 if j < 2 else 2
        for i in range(k):
            px[x + i, y + j] = 14 if i == 0 else 6
        px[x + k, y + j] = 8
        if px[x - 1, y + j] == 0:
            px[x - 1, y + j] = 8
save(im, [KEY, (255, 226, 214), (244, 190, 168), (200, 140, 124), (104, 80, 104), (136, 152, 200), (120, 208, 248), (64, 144, 216), (32, 72, 144), (255, 255, 255), (200, 220, 248), (120, 144, 200),
          (232, 240, 255), (184, 204, 240), (255, 255, 255), (16, 20, 48)], F + 'eira.png')
im = load(P + 'hex_maniac.png')
px = im.load()
for f in range(9):                                        # the crown
    o = 0 if f < 3 else 1
    side = f in (2, 7, 8)
    top = next(y for y in range(32) if any(px[f * 16 + x, y] for x in range(16)))
    for x in ((5, 7) if side else (5, 7, 9)):
        px[f * 16 + x, top - 1] = 8; px[f * 16 + x, top] = 14
save(im, [KEY, (255, 226, 205), (246, 200, 176), (213, 148, 132), (104, 72, 96), (224, 236, 250), (150, 176, 220), (64, 88, 152), (128, 208, 248), (64, 136, 216), (32, 72, 144), (255, 255, 255),
          (232, 240, 255), (176, 200, 236), (255, 255, 255), (16, 20, 48)], P + 'eira.png')

# ------------------------------------------------------------------ EINAR
im = load(F + 'guitarist.png')
px = im.load()
d = ImageDraw.Draw(im)
for pts in ([(25, 5), (22, 0), (28, 3)], [(28, 4), (29, 0), (33, 3)], [(32, 4), (37, 1), (36, 6)], [(35, 6), (41, 5), (37, 10)]):   # hair that stands on end
    d.polygon(pts, fill=10, outline=15); d.line([pts[1], ((pts[0][0] + pts[2][0]) // 2, max(pts[0][1], pts[2][1]))], fill=9)
for y in (17, 18, 19):                                    # a scarf
    for x in range(26, 36):
        if px[x, y] in (1, 2, 3, 4) and y > 16:
            px[x, y] = 12 if y < 19 else 13
d.polygon([(35, 18), (42, 15), (47, 17), (44, 19), (36, 20)], fill=12, outline=15); d.line([(37, 19), (43, 17)], fill=13)
d.line([(21, 38), (19, 41)], fill=9); d.line([(19, 41), (21, 41)], fill=9); d.line([(21, 41), (19, 44)], fill=9)       # a flash on the guitar
save(im, [KEY, (255, 222, 205), (238, 180, 148), (200, 136, 104), (96, 64, 72), (160, 168, 200), (112, 120, 160), (72, 80, 128), (40, 44, 88), (200, 255, 232), (72, 216, 168), (205, 180, 148),
          (184, 120, 248), (120, 64, 200), (255, 255, 255), (16, 12, 32)], F + 'einar.png')
im = load(P + 'man_3.png')
save(im, [KEY, (255, 213, 189), (246, 190, 156), (213, 144, 115), (96, 56, 72), (192, 255, 228), (80, 216, 168), (24, 112, 112), (200, 144, 255), (136, 80, 216), (64, 32, 120), (176, 112, 96), (80, 48, 80),
          (32, 28, 72), (255, 255, 255), (16, 12, 32)], P + 'einar.png')

if '--preview' in sys.argv:
    out = Image.new('RGB', (1160, 780), 'white')
    for i, n in enumerate(('eira', 'einar')):
        out.paste(Image.open(F + n + '.png').convert('RGB').resize((512, 512), 0), (i * 560, 0))
        out.paste(Image.open(P + n + '.png').convert('RGB').resize((576, 128), 0), (i * 580, 530))
    out.save(sys.argv[-1])
