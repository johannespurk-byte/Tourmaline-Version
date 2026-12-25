#!/usr/bin/env python3
"""Tourmaline: the sprites of the two rivals from CORALIA ISLE. Run from the repository root.
   LINNEA: ginger hair with a braid and a twinflower, a blue dress. CORVIN: raven hair, a dark coat and a red scarf.
   graphics/trainers/front_pics/{linnea,corvin}.png (battle) and graphics/object_events/pics/people/{linnea,corvin}.png (maps)"""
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


def outline(im, layer, line=15):
    """puts a drawn layer (0 = empty) onto the picture, with a dark line around it"""
    w, h = im.size
    a, b = im.load(), layer.load()
    for y in range(h):
        for x in range(w):
            if b[x, y]:
                a[x, y] = b[x, y]
            elif any(0 <= x + i < w and 0 <= y + j < h and b[x + i, y + j] for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))) and a[x, y] == 0:
                a[x, y] = line


def stamp(px, x, y, rows):
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            if c != '.':
                px[x + i, y + j] = int(c, 16)


# ------------------------------------------------------------------ LINNEA in battle
im = load(F + 'picnicker.png')
px = im.load()
hair = {5: 10, 6: 11, 8: 9, 12: 11, 13: 11}
for y in range(64):
    for x in range(64):
        c = px[x, y]
        if y <= 19 and x < 40:                            # the cap becomes hair
            px[x, y] = hair.get(c, c)
        elif y >= 49:                                     # socks in the colour of the dress
            px[x, y] = {9: 8, 10: 5, 11: 6}.get(c, c)
stamp(px, 28, 11, ('bbabbb', 'baaabb', 'aaabaab', 'aabbaab', 'abaaaba'))
stamp(px, 25, 15, ('bbaaabaaaab', 'baabaaabaaab', 'bab9baaab9bab', 'ab9.9bab9.9bb', 'b9...9b9...9b'))
stamp(px, 28, 18, ('.12...1.',))
px[38, 17] = px[38, 18] = 0
for y, a, b in ((38, 26, 38), (39, 25, 39), (40, 24, 40), (41, 24, 41), (42, 23, 41), (43, 23, 42), (44, 23, 42), (45, 24, 41)):   # shorts -> skirt
    for x in range(a, b + 1):
        px[x, y] = 8 if x in (a, b) or y == 45 else 6 if (x - y // 3) % 5 == 0 or x > 36 else 5 if x < 33 else 6
for x in range(25, 41):
    if px[x, 44] in (5, 6):
        px[x, 44] = 7
braid = Image.new('P', (64, 64))
stamp(braid.load(), 17, 23, ('...ab.', '..aab.', '..ab9.', '.aab..', '.ab9..', 'aab...', 'ab9...', 'aab...', '.ab9..', '.aab..', '.cc...', 'cddc..', '.ab...', '.b9...'))
outline(im, braid)
stamp(px, 23, 13, ('.cc.', 'ceec', 'cedc', '.dd.'))        # the twinflower
stamp(px, 21, 16, ('.cc', 'ced', '.d.'))
save(im, [KEY, (255, 230, 205), (246, 205, 156), (205, 156, 115), (115, 82, 65), (160, 216, 248), (96, 160, 224), (224, 232, 248), (48, 80, 136), (136, 56, 40),
          (255, 184, 96), (224, 120, 56), (255, 152, 184), (208, 80, 128), (255, 255, 255), (0, 0, 0)], F + 'linnea.png')

# ------------------------------------------------------------------ CORVIN in battle
im = load(F + 'rich_boy.png')
px = im.load()
for y in range(64):
    for x in range(64):
        c = px[x, y]
        if y >= 58 and c == 12:
            px[x, y] = 13
        elif c == 12:
            px[x, y] = 3
        elif c == 4 and y < 25:
            px[x, y] = 11 if y < 21 else 3
coat = Image.new('P', (64, 64))                           # the long coat
d = ImageDraw.Draw(coat)
d.polygon([(26, 41), (24, 46), (21, 53), (20, 56), (26, 55), (30, 45)], fill=6)
d.polygon([(37, 41), (40, 46), (43, 53), (45, 57), (39, 55), (34, 45)], fill=6)
d.line([(25, 45), (22, 54)], fill=5); d.line([(39, 46), (42, 54)], fill=7); d.line([(28, 46), (26, 54)], fill=7)
c = coat.load()
for y in range(41, 58):
    for x in range(64):
        if c[x, y]:
            edge = not all(c[x + i, y + j] for i, j in ((1, 0), (-1, 0), (0, 1))) and y > 44
            px[x, y] = 15 if edge else c[x, y]
spikes = Image.new('P', (64, 64))                         # raven hair
d = ImageDraw.Draw(spikes)
for p in (((24, 16), (19, 12), (26, 11)), ((25, 12), (24, 7), (30, 9)), ((29, 10), (31, 6), (34, 9)), ((33, 10), (39, 7), (38, 12)), ((36, 13), (42, 12), (39, 17)), ((23, 20), (18, 19), (24, 15))):
    d.polygon(p, fill=10)
s = spikes.load()
for x, y in ((25, 9), (26, 10), (31, 8), (32, 9), (37, 9), (36, 10), (21, 12), (22, 13), (40, 13)):
    if s[x, y]:
        s[x, y] = 11
outline(im, spikes)
for y in range(9, 19):                                    # shine
    for x in range(22, 40):
        if px[x, y] == 14 and y < 16:
            px[x, y] = 9
stamp(px, 28, 14, ('ab.ab.a', 'b..b.ab', '...b..b'))
scarf = Image.new('P', (64, 64))
d = ImageDraw.Draw(scarf)
d.polygon([(27, 24), (37, 24), (38, 27), (36, 29), (28, 28), (26, 26)], fill=12)
d.polygon([(36, 25), (43, 23), (50, 26), (54, 24), (53, 29), (47, 30), (42, 27), (37, 28)], fill=12)
d.line([(28, 27), (36, 28)], fill=4); d.line([(38, 27), (43, 26), (48, 29), (52, 28)], fill=4); d.line([(28, 25), (35, 25)], fill=12)
outline(im, scarf)
for x in range(27, 38):
    if px[x, 29] in (5, 6, 7, 8, 1, 2, 3):
        px[x, 29] = 15
stamp(px, 38, 31, ('.e', 'e9', '9.'))                      # a feather on the lapel
# index 4 (brown) shades the scarf and the skin, 9 is the shine of the hair
save(im, [KEY, (255, 222, 205), (238, 180, 148), (197, 139, 106), (136, 40, 56), (104, 96, 136), (72, 64, 104), (48, 40, 72), (32, 24, 48), (152, 136, 224),
          (64, 56, 104), (40, 32, 64), (224, 64, 72), (96, 72, 88), (255, 255, 255), (0, 0, 0)], F + 'corvin.png')

# ------------------------------------------------------------------ LINNEA on the maps
im = load(P + 'girl_2.png')
px = im.load()
for y in range(32):
    for x in range(im.width):
        if px[x, y] in (8, 9) and y < 20:
            px[x, y] = 14
        elif px[x, y] == 10 and y < 20:
            px[x, y] = 10
for f, x, y in ((0, 12, 17), (3, 12, 18), (4, 12, 18)):    # the flower is seen from the front, too
    stamp(px, f * 16 + x - 1, y - 1, ('ee', 'ee'))
save(im, [KEY, (255, 213, 180), (255, 197, 148), (222, 148, 115), (123, 65, 65), (192, 224, 248), (136, 176, 232), (56, 80, 144), (96, 160, 224), (64, 112, 184), (32, 48, 96),
          (255, 176, 88), (224, 120, 56), (120, 48, 32), (255, 144, 184), (0, 0, 0)], P + 'linnea.png')

# ------------------------------------------------------------------ CORVIN on the maps
im = load(P + 'boy_3.png')
px = im.load()
for f in range(9):
    y0 = 22 if f < 3 else 23
    for x in range(f * 16, f * 16 + 16):
        for y in range(y0, 32):
            c = px[x, y]
            if y == y0 and c in (5, 6, 7, 8, 9, 10, 15) and f % 16 in (0, 3, 4, 1, 5, 6) and 3 < x % 16 < 12:
                px[x, y] = 11
            elif y == y0 + 1 and c in (5, 8, 9) and f in (0, 3, 4) and 5 < x % 16 < 10:
                px[x, y] = 12
            elif c == 5 and f in (0, 3, 4):
                px[x, y] = 11
    if f in (0, 3, 4):
        stamp(px, f * 16 + 5, y0, ('bbbbbb', ))
    if f in (1, 5, 6):                                    # the ends of the scarf on the back
        stamp(px, f * 16 + 8, y0 + 1, ('bc', 'bc', 'b.'))
    if f in (2, 7, 8):                                    # they fly behind him
        stamp(px, f * 16 + 4, y0, ('.bbbb', ) if f == 2 else ('.bbbb', ))
        stamp(px, f * 16 + 9, y0, ('bbbbb', '...cb') if f == 2 else ('bbbbbb', '....cb'))
save(im, [KEY, (255, 213, 180), (255, 197, 148), (222, 148, 115), (123, 65, 65), (128, 112, 208), (64, 56, 104), (24, 16, 40), (104, 96, 136), (72, 64, 104), (40, 32, 64),
          (224, 64, 72), (152, 40, 56), (65, 65, 82), (255, 255, 255), (0, 0, 0)], P + 'corvin.png')

if '--preview' in sys.argv:
    out = Image.new('RGB', (1160, 1080), 'white')
    for i, n in enumerate(('linnea', 'corvin')):
        out.paste(Image.open(F + n + '.png').convert('RGB').resize((512, 512), 0), (i * 580, 0))
        out.paste(Image.open(P + n + '.png').convert('RGB').resize((1152, 256), 0), (0, 540 + i * 270))
    out.save(sys.argv[-1])
