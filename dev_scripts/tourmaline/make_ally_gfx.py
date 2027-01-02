#!/usr/bin/env python3
"""Tourmaline: the helpers of a raid seen from behind (they fight at the player's side).
   graphics/trainers/back_pics/tm_{linnea,corvin,serica,zeder}.png, 64x64 for each of the 4 pictures of the throw.
   They are made from back pictures of the game: other colours, and what makes each of them special."""
import os
from PIL import Image

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
D = 'graphics/trainers/back_pics/'


def load(name, frames):
    im = Image.open(D + name + '.png')
    pal = [tuple(im.getpalette()[i * 3:i * 3 + 3]) for i in range(16)]
    out = Image.new('P', (64, 64 * len(frames)))
    for i, f in enumerate(frames):
        out.paste(im.crop((0, f * 64, 64, f * 64 + 64)), (0, i * 64))
    return out, pal


def save(im, pal, name, colors):
    for i, c in colors.items():
        pal[i] = tuple(int(c[k:k + 2], 16) for k in (0, 2, 4))
    im.putpalette([v for c in pal for v in c])
    im.save(D + name + '.png', bits=4)


def hairline(px, f, limit):
    """the first row (from the top) in which a colour of the list is found"""
    return next(y for y in range(64) if any(px[x, f * 64 + y] in limit for x in range(64)))


# CORVIN: raven hair, dark coat, red scarf
im, pal = load('steven', (0, 1, 2, 3))
px = im.load()
for f, (x0, x1, y0) in enumerate(((27, 42, 36), (28, 43, 36), (23, 36, 36), (22, 35, 36))):
    o = f * 64
    for y in range(4):                                  # the scarf
        for x in range(x0, x1):
            if px[x, o + y0 + y] != 0 or y > 1:
                px[x, o + y0 + y] = 15 if y == 3 else 13 if y == 2 or (x + y) % 5 == 0 else 12
    for k in range(15):                                 # its end flies behind him
        y = o + y0 + 1 + (k * k) // 40
        for j, c in enumerate((15, 12, 12, 13, 15)):
            x = x0 - 1 - k
            if 0 <= x and (k < 13 or j in (1, 2, 3)):
                px[x, y + j - 1] = 15 if k == 14 else c
save(im, pal, 'tm_corvin', {7: '504c70', 8: '322e4c', 9: '7078b8', 10: '444a88', 11: '2a2c58'})

# LINNEA: ginger hair with a twinflower, a blue dress
im, pal = load('may', (0, 1, 2, 3))
px = im.load()
for f, (x, y) in enumerate(((25, 24), (26, 24), (22, 26), (26, 23))):
    for dx, dy, c in ((0, -1, 9), (-1, 0, 9), (1, 0, 9), (0, 1, 9), (0, 0, 13), (-1, -1, 15), (1, -1, 15), (-1, 1, 15), (1, 1, 15), (0, -2, 15), (-2, 0, 15), (2, 0, 15), (0, 2, 15)):
        px[x + dx, f * 64 + y + dy] = c
save(im, pal, 'tm_linnea', {4: '8c3c1c', 5: '5878b8', 6: '28407c', 7: 'e88430', 8: '682c18', 9: 'f8c8e0', 10: 'ffb050', 11: 'e07c28', 12: '78b8f8', 13: '3c80d8'})

# SERICA: long lilac hair, golden feelers, a white robe
im, pal = load('dawn_back', (0, 2, 3, 4))
px = im.load()
for f in range(4):
    o = f * 64
    top = hairline(px, f, (1, 3, 5))
    for y in range(64):
        for x in range(64):
            c = px[x, o + y]
            if y < top + 17 and c in (1, 3, 5) and (y < top + 13 or x > 20):
                px[x, o + y] = {1: 14, 3: 14 if (x + y) % 2 and x < 30 else 10, 5: 10}[c]
    x = [x for x in range(64) if px[x, o + top + 2] != 0]
    a = sum(x) // len(x) + 3
    for s in (-1, 1):                                   # feelers
        for k in range(8):
            xx, yy = a + s * (2 + k * 3 // 4), top + 1 - int(k * 1.3)
            if yy >= 1:
                px[xx, o + yy] = 15
                px[xx + s, o + yy] = 13
        px[a + s * 8, o + max(1, top - 8)] = 15
save(im, pal, 'tm_serica', {1: 'ffffff', 3: 'e8e0f4', 5: 'b8a8d8', 7: 'ffffff', 8: 'd870b0', 9: 'e4daf0', 10: '9c84cc', 11: '8068a0', 12: '64508c', 13: '281c3c', 14: 'c8b0f0', 15: 'f8c838'})

# PROF. ZEDER: grey hair, a white coat
im, pal = load('old_man', (0, 1, 2, 3))
save(im, pal, 'tm_zeder', {9: 'f8fcff', 10: 'd4dcec', 11: 'a0a8c0', 12: 'ffffff', 13: 'c0c8dc', 4: '606880', 5: 'b0a8a0', 6: '807870', 7: '585048', 8: '989088', 14: 'd0c8c0'})
