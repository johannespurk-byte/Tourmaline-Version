#!/usr/bin/env python3
"""Tourmaline: the rooms of the FROSTHORN: the ICE HALL of the second totem trial, the GYM of FIRNHEIM, the bath house and two kinds of chalets.
   Run from the repository root: python3 dev_scripts/tourmaline/island/frost_rooms.py [folder for previews]
   frost_halls.json tells frost.py and frost_gym.py where things are and which metatiles can change."""
import json
import math
import os
import random
import sys
from collections import deque
from PIL import Image, ImageDraw
from frost_art import ICE, SNOW, COLD, brazier, altar, crystal, boulder, ice
from grove_rooms import *
from make_island import SEC, MB_NORTH_DOOR, MB_EXIT, register
from tsbuild import Builder

OUT = 'dev_scripts/tourmaline/island/frost_halls.json'
MB_ICE, MB_COUNTER = 0x20, 0x80
NIGHT = [(72, 88, 136), (48, 64, 112), (32, 40, 88), (24, 24, 64)]
AURORA = [(208, 255, 232), (112, 240, 184), (48, 184, 152), (152, 120, 232)]


def finish(m, name, folder, layout, changes=(), beh=None):
    """writes tileset and layout; changes: (name, x, y, picture of 16 x 16 that can take the place of this cell)"""
    full = m.low.copy()
    full.alpha_composite(m.mid)
    b = Builder('data/tilesets/primary/building')
    black = b.cell(Image.new('RGBA', (16, 16), (0, 0, 0, 255)))
    kinds = {'N': MB_NORTH_DOOR, 'S': MB_EXIT, 'I': MB_ICE, 'C': MB_COUNTER}
    blocks = []
    for y in range(m.h):
        for x in range(m.w):
            box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
            high = m.high.crop(box)
            ch = m.grid[y][x]
            blocks.append(b.cell(full.crop(box), None, high if high.getbbox() else None, kinds.get(ch, 0)) | (ch in '#C') << 10 | 3 << 12)
    out = {}
    for n, x, y, im in changes:
        box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
        p = full.crop(box)
        p.alpha_composite(im)
        out.setdefault(n, []).append([x, y, blocks[y * m.w + x] & 1023, b.cell(p, None, None, 0)])
    b.build(SEC + folder)
    register(name, folder, layout, 'gTileset_Building', m.w, m.h, blocks, [black | 1 << 10] * 4)
    m.picture = full
    m.picture.alpha_composite(m.high)
    return out


def rock_wall(m, h=3):
    """a wall of dark ice in the north, h cells high"""
    m.to('low')
    rnd = random.Random(8)
    W = m.w * 16
    m.r(0, 0, W, h * 16, NIGHT[2])
    ys = [(rnd.randrange(0, h * 16 - 20), rnd.randrange(12, 26)) for _ in range(8)]
    for x in range(-8, W, 8):
        y, n = ys[x // 8 % 8]
        m.d.polygon([(x, y + n), (x + 6, y), (x + 13, y + n)], fill=NIGHT[1], outline=NIGHT[3]); m.d.line((x + 6, y + 1, x + 3, y + n - 2), fill=NIGHT[0])
    m.r(0, 0, W, 3, NIGHT[3])
    for x in range(W):
        y = h * 16 - 7 + round(2 * math.sin(x * math.tau / 32) + math.sin(x * math.tau / 64))
        m.r(x, y, 1, h * 16 - y, NIGHT[3])
    for x in range(3, W, 8):                            # icicles on the ceiling
        for j in range((4, 9, 6, 12, 5, 8, 11, 6)[x // 8 % 8]):
            m.r(x - max(0, 2 - j // 3), 3 + j, max(1, 5 - j // 2), 1, ICE[1] if j % 4 else ICE[0])
    m.solid(0, 0, m.w, h)


def pillar_of_ice(m, x, y, k):
    """a block that stops everybody who slides"""
    X, Y = x * 16, y * 16
    m.r(X, Y, 16, 16, ICE[3]); m.r(X + 1, Y, 14, 9, ICE[1]); m.r(X + 2, Y + 1, 12, 7, ICE[0] if k % 2 else ICE[1]); m.r(X + 1, Y + 9, 14, 6, ICE[2])
    m.r(X + 3, Y + 2, 5, 1, SNOW[0]); m.r(X + 3, Y + 3, 2, 1, SNOW[0]); m.r(X + 4 + k % 5, Y + 10, 1, 4, ICE[1]); m.r(X + 10, Y + 11, 1, 3, ICE[3]); m.r(X, Y + 15, 16, 1, NIGHT[2])
    m.solid(x, y)


# ------------------------------------------------------------------ the ICE HALL

HW, HH = 30, 30
FIELD = 3, 9, 27, 24                                     # the floor of ice: x0, y0, x1, y1 (not included)


def slides(rocks, snow, start, lamps):
    """{place where one can stand: number of moves}; every move on the ice goes on until something is in the way"""
    x0, y0, x1, y1 = FIELD
    ice = lambda c: x0 <= c[0] < x1 and y0 <= c[1] < y1 and c not in rocks and c not in snow and c not in lamps
    free = lambda c: 1 <= c[0] < HW - 1 and 8 <= c[1] < HH - 1 and c not in rocks and c not in lamps and (ice(c) or c in snow or c[1] < y0 or c[1] >= y1 or not x0 <= c[0] < x1)
    dist, todo = {start: 0}, deque([start])
    while todo:
        p = todo.popleft()
        for d in ((0, 1), (0, -1), (1, 0), (-1, 0)):
            c = p[0] + d[0], p[1] + d[1]
            if not free(c):
                continue
            slid = ice(c)
            while ice(c) and free((c[0] + d[0], c[1] + d[1])):
                c = c[0] + d[0], c[1] + d[1]
            if c not in dist:
                dist[c] = dist[p] + (1 if slid else 0)
                todo.append(c)
    return dist


def plan_hall():
    """rocks on the ice, so that every fire bowl and the throne can be reached from everywhere, but never straight away"""
    x0, y0, x1, y1 = FIELD
    lamps = [(6, 20), (22, 19), (8, 12), (23, 11)]
    best = None
    for seed in (181,):                                  # the best of range(3000); try more after every change of the plan
        rnd = random.Random(seed)
        rocks = {(rnd.randrange(x0, x1), rnd.randrange(y0, y1)) for _ in range(34)}
        # only the middle opens to the south and to the north
        rocks |= {(x, y1) for x in range(1, HW - 1) if x not in (14, 15)} | {(x, y0 - 1) for x in range(1, HW - 1) if x not in (14, 15)} | {(x, y) for x in (2, x1) for y in range(y0 - 1, y1 + 1)}
        snow = {(x, y + 1) for x, y in lamps}
        rocks -= snow | set(lamps) | {(x, y + 2) for x, y in lamps} | {(14, y1 - 1), (15, y1 - 1), (14, y0), (15, y0)}
        rocks -= {(x + i, y) for x, y in lamps for i in (-1, 1)}
        start = 14, 27
        d = slides(rocks, snow, start, set(lamps))
        goals = [(x, y + 1) for x, y in lamps] + [(14, 7 + 1)]
        if any(g not in d for g in goals):
            continue
        if any(start not in slides(rocks, snow, c, set(lamps)) for c in d):
            continue
        score = min(d[g] for g in goals) * 10 + sum(min(d[g], 12) for g in goals)
        if best is None or score > best[0]:
            best = score, seed, rocks, snow, [d[g] for g in goals]
    if best is None:
        raise SystemExit('no ICE HALL can be solved')
    print('ICE HALL: seed %d, moves to the bowls and the throne: %s' % (best[1], best[4]))
    return best[2], best[3], lamps


def hall():
    rocks, snow, lamps = plan_hall()
    m = Room(HW, HH)
    rock_wall(m)
    m.to('low')
    rnd = random.Random(3)
    x0, y0, x1, y1 = FIELD
    floors = []
    for _ in range(3):
        f = Image.new('RGBA', (16, 16), SNOW[2] + (255,))
        for _ in range(5):
            a, b, c = rnd.randrange(14), rnd.randrange(16), SNOW[1 if rnd.random() < .6 else 3]
            ImageDraw.Draw(f).line((a, b, a + 1, b), fill=c)
        floors.append(f)
    for y in range(3, HH):
        for x in range(HW):
            X, Y = x * 16, y * 16
            if x0 <= x < x1 and y0 <= y < y1 and (x, y) not in snow:
                m.im.paste(ice((x * 5 + y * 3) % 7 == 0), (X, Y)); m.grid[y][x] = 'I'
                if (x + 2 * y) % 5 == 0:
                    m.r(X + 2, Y + 12, 5, 1, ICE[2]); m.r(X + 7, Y + 11, 3, 1, ICE[2])
            else:
                m.im.paste(floors[(x * 3 + y * 5) % 7 % 3], (X, Y))
    for x in range(3, HW - 3):                            # the edges of the ice
        m.r(x * 16, y0 * 16, 16, 1, ICE[3]); m.r(x * 16, y1 * 16 - 1, 16, 1, ICE[3])
    m.r(0, 48, HW * 16, 4, SNOW[3])
    for y in range(3, HH):                               # the walls at the sides
        for x in (0, HW - 1):
            m.r(x * 16, y * 16, 16, 16, NIGHT[3]); m.r(x * 16 + (12 if x == 0 else 0), y * 16, 4, 16, NIGHT[1]); m.solid(x, y)
    for x, y in sorted(rocks):
        pillar_of_ice(m, x, y, (x * 3 + y) % 3)
    for x in range(HW):                                   # the south
        if x not in (14, 15):
            m.r(x * 16, (HH - 1) * 16, 16, 16, NIGHT[3]); m.r(x * 16, (HH - 1) * 16, 16, 3, NIGHT[1]); m.solid(x, HH - 1)
    m.to('mid')
    m.paste(altar(), 12 * 16 + 8, 4 * 16); m.solid(12, 4, 6, 3)
    for x, y in ((3, 3), (8, 4), (20, 4), (25, 3), (4, 25), (24, 25)):
        m.paste(crystal(2, (ICE if x % 2 else [(232, 216, 248), (200, 176, 232), (160, 136, 208), (112, 88, 160)])), x * 16, y * 16); m.solid(x, y + 1, 2, 1)
        if y < 5:
            m.solid(x, y, 2, 1)
    changes = []
    low, lit = brazier(), brazier(True)
    for i, (x, y) in enumerate(lamps):
        m.paste(low, x * 16, y * 16 - 16); m.solid(x, y)
        for j in (0, 1):
            changes.append(('bowl%d' % i, x, y - 1 + j, lit.crop((0, j * 16, 16, j * 16 + 16))))
    m.solid(14, HH - 1, 2, 1, 'S')
    return m, changes, dict(lamps=lamps, rocks=sorted(rocks), snow=sorted(snow))


# ------------------------------------------------------------------ the GYM of FIRNHEIM: a dark hall in which the northern lights show the way

GW = 13
#         first row of each field; the field is 7 wide (columns 3 to 9) and 5 high. The safe cells from south to north
FIELDS = ((24, [(6, 4), (6, 3), (5, 3), (5, 2), (5, 1), (6, 1), (6, 0)]),
          (16, [(4, 4), (4, 3), (3, 3), (3, 2), (4, 2), (5, 2), (6, 2), (7, 2), (7, 1), (7, 0)]),
          (8, [(8, 4), (8, 3), (7, 3), (6, 3), (6, 4), (5, 4), (4, 4), (4, 3), (4, 2), (5, 2), (5, 1), (6, 1), (7, 1), (7, 0)]))
GH = 34


def gym():
    m = Room(GW, GH)
    m.to('low')
    W = GW * 16
    m.r(0, 0, W, GH * 16, NIGHT[1])
    for y in range(2, GH):                                # polished black stone
        for x in range(GW):
            X, Y = x * 16, y * 16
            m.r(X, Y, 16, 16, NIGHT[1] if (x + y) % 2 else NIGHT[2]); m.r(X, Y, 16, 1, NIGHT[0]); m.r(X, Y, 1, 16, NIGHT[0]); m.r(X + 3, Y + 3, 4, 1, NIGHT[0])
    m.r(0, 0, W, 32, NIGHT[3]); m.r(0, 29, W, 3, GOLD[2]); m.r(0, 29, W, 1, GOLD[0])
    for k, (c, a) in enumerate(((3, 7), (2, 9), (1, 12), (0, 14), (1, 16))):       # the northern lights on the wall
        for x in range(W):
            y = a + round(4 * math.sin(x * .05 + .4) + 2 * math.sin(x * .13))
            m.r(x, y, 1, 3, AURORA[c])
    for i in range(28):
        m.r((i * 53) % W, (i * 17) % 26 + 1, 1, 1, SNOW[0])
    m.solid(0, 0, GW, 2)
    for y in range(2, GH - 1):                            # the walls at the sides
        for x in (0, GW - 1):
            m.r(x * 16, y * 16, 16, 16, NIGHT[3]); m.r(x * 16 + (14 if x == 0 else 0), y * 16, 2, 16, GOLD[2]); m.solid(x, y)
    changes, fields = [], []
    dark, shine = Image.new('RGBA', (16, 16)), Image.new('RGBA', (16, 16))
    d = ImageDraw.Draw(shine)
    d.rectangle((0, 0, 15, 15), fill=AURORA[2]); d.rectangle((1, 1, 14, 14), fill=AURORA[1]); d.rectangle((4, 4, 11, 11), fill=AURORA[0]); d.rectangle((6, 6, 9, 9), fill=SNOW[0])
    for n, (y0, way) in enumerate(FIELDS):
        m.to('low')
        for y in range(y0, y0 + 5):
            for x in range(3, 10):
                X, Y = x * 16, y * 16
                m.r(X, Y, 16, 16, NIGHT[3]); m.r(X + 1, Y + 1, 14, 14, NIGHT[2]); m.r(X + 2, Y + 2, 12, 1, NIGHT[1]); m.r(X + 2, Y + 2, 1, 12, NIGHT[1]); m.r(X + 7, Y + 7, 2, 2, AURORA[2])
        m.r(3 * 16 - 2, y0 * 16 - 2, 7 * 16 + 4, 2, GOLD[2]); m.r(3 * 16 - 2, (y0 + 5) * 16, 7 * 16 + 4, 2, GOLD[2])
        for x in (1, 2, 10, 11):                          # coils beside the fields
            for y in range(y0, y0 + 5):
                X, Y = x * 16, y * 16
                m.r(X, Y, 16, 16, NIGHT[3])
                if (x in (2, 10)) and y % 2 == 0:
                    m.box(X + 3, Y + 1, 10, 14, GOLD[2], round=1)
                    for k in range(3, 13, 3):
                        m.r(X + 4, Y + k, 8, 1, GOLD[0]); m.r(X + 4, Y + k + 1, 8, 1, GOLD[3])
                elif x in (1, 11):
                    m.r(X + 6, Y, 4, 16, BLUE[3]); m.r(X + 7, Y, 1, 16, BLUE[1])
                m.solid(x, y)
        cells = [(x, y0 + y) for x, y in way]
        for x, y in cells:
            changes.append(('field%d' % n, x, y, shine))
        fields.append(dict(y=y0, way=cells, switch=[2, y0 + 5]))
        X, Y = 32, (y0 + 5) * 16                          # the switch in front of the field
        m.to('mid')
        m.box(X + 2, Y + 1, 12, 13, GREY[1]); m.r(X + 3, Y + 2, 10, 2, GREY[0]); m.box(X + 5, Y + 5, 6, 6, AURORA[1]); m.r(X + 6, Y + 6, 2, 2, SNOW[0]); m.solid(2, y0 + 5)
    m.to('mid')
    for x, y in ((1, 2), (11, 2), (1, 6), (11, 6), (1, 31), (11, 31)):
        m.paste(crystal(1), x * 16, y * 16 - 16 if y > 2 else y * 16); m.solid(x, y if y > 2 else y + 1)
        if y == 2:
            m.solid(x, 2)
    m.to('low')
    cx, cy = 104, 72                                      # the flash under the leader
    m.d.ellipse((cx - 38, cy - 20, cx + 37, cy + 19), fill=GOLD[2]); m.d.ellipse((cx - 36, cy - 18, cx + 35, cy + 17), fill=NIGHT[2])
    m.d.polygon([(cx + 6, cy - 16), (cx - 12, cy + 2), (cx - 2, cy + 2), (cx - 8, cy + 15), (cx + 12, cy - 4), (cx + 2, cy - 4)], fill=GOLD[1])
    m.to('mid')
    for x in (4, 8):                                      # statues
        X, Y = x * 16, 31 * 16
        m.box(X, Y + 4, 16, 12, GREY[1]); m.r(X + 1, Y + 5, 14, 2, GREY[0]); m.r(X + 4, Y + 9, 8, 4, GOLD[1]); pokeball(m, X + 8, Y - 4, 7, GREY); m.solid(x, 31)
    for x in range(GW):
        if x not in (6,):
            m.r(x * 16, (GH - 1) * 16, 16, 16, NIGHT[3]); m.solid(x, GH - 1)
    exit_mat(m, 6, BLUE, 1)
    return m, changes, dict(fields=fields)


# ------------------------------------------------------------------ chalets and the bath house

def chalet_room(kind):
    """9 x 8: thick logs, a fire and furs. The way out is at 4"""
    m = Room(9, 8)
    logs(m, wood=OAK if kind == 0 else WALNUT)
    c, c2 = (RED, GOLD) if kind == 0 else (BLUE, LILAC)
    m.to('mid')
    fireplace(m, 16, 0); m.solid(1, 0, 2, 3)
    m.to('low')
    window(m, 62, 4, 22, c)
    m.to('mid')
    bed(m, 7 * 16 - 2, 30, 18, 34, c) if kind == 0 else shelf(m, 6 * 16, 4, 44)
    m.solid(7, 2, 1, 2) if kind == 0 else m.solid(6, 2, 3, 1)
    rug(m, 40, 62, 64, 40, c, c2[1])
    m.to('mid')
    table(m, 20 if kind else 92, 66, 34, 26, c2)
    m.solid(1 if kind else 6, 4, 2, 2)
    plant(m, 0, 96 - 8, c2) if kind == 0 else barrel(m, 8 * 16 - 1, 84, RED)
    m.solid(0, 6) if kind == 0 else m.solid(8, 5, 1, 2)
    for i, x in enumerate((110, 122, 134) if kind == 0 else (52,)):   # skis on the wall
        if kind:
            m.to('low'); m.r(x - 4, 6, 2, 24, RED[1]); m.r(x, 6, 2, 24, RED[1]); m.r(x - 4, 5, 2, 1, RED[2]); m.r(x, 5, 2, 1, RED[2]); m.to('mid')
    exit_mat(m, 4, c, 1)
    for x in range(9):
        if x != 4:
            m.solid(x, 7)
    return m


def bath():
    """13 x 10: a pool of hot water, steam, benches"""
    m = Room(13, 10)
    logs(m, wood=OAK)
    m.to('low')
    for y in range(3, 8):                                 # the pool
        for x in range(4, 12):
            X, Y = x * 16, y * 16
            m.r(X, Y, 16, 16, MINT[2]); m.r(X + (y * 5) % 9, Y + 4, 6, 1, MINT[1]); m.r(X + (x * 7) % 10, Y + 11, 5, 1, MINT[1]); m.r(X + 9, Y + 7, 2, 1, WHITE[0])
            m.solid(x, y)
    for x in range(62, 194, 12):
        for y, k in ((40, 0), (124, 1)):
            m.box(x, y, 13, 10, GREY[1 if (x // 12 + k) % 2 else 0], round=2); m.r(x + 3, y + 2, 5, 1, WHITE[0])
    for y in range(48, 124, 10):
        for x in (58, 188):
            m.box(x, y, 11, 11, GREY[0 if (y // 10) % 2 else 1], round=2); m.r(x + 2, y + 2, 4, 1, WHITE[0])
    m.to('mid')
    for x, y in ((90, 50), (128, 62), (160, 48), (104, 84), (146, 90)):
        for k in range(16):
            m.r(x + round(3 * math.sin(k * .5)), y + k, 3, 1, WHITE[0] if k % 3 else WHITE[1])
    m.to('low')
    for x, c in ((70, PINK), (104, MINT), (150, LILAC)):
        m.r(x, 6, 22, 2, WALNUT[2]); m.r(x + 2, 8, 18, 14, c[1]); m.r(x + 2, 19, 18, 2, c[2]); m.r(x + 4, 8, 2, 11, c[0])
    lantern(m, 48, 6); lantern(m, 180, 6)
    m.to('mid')
    for y in (4, 6):
        m.box(3, y * 16, 12, 14, OAK[1]); m.r(4, y * 16 + 1, 10, 3, OAK[0]); m.solid(0, y)
    plant(m, 0, 32, PINK); m.solid(0, 2, 1, 2)
    barrel(m, 16, 32, BLUE); m.solid(1, 2, 1, 2)
    exit_mat(m, 2, PINK, 2)
    for x in range(13):
        if x not in (2, 3):
            m.solid(x, 9)
    return m


def build(folder=None):
    data, rooms = {}, {}
    m, c, info = hall()
    data['hall'] = dict(info, cells=finish(m, 'TmFrostHall', 'tm_frost_hall', 'LAYOUT_TM_FROST_HALL', c)); rooms['hall'] = m
    m, c, info = gym()
    data['gym'] = dict(info, cells=finish(m, 'TmFrostGym', 'tm_frost_gym', 'LAYOUT_TM_FROST_GYM', c)); rooms['gym'] = m
    for n, m in (('Chalet1', chalet_room(0)), ('Chalet2', chalet_room(1)), ('Bath', bath())):
        finish(m, 'TmFrost' + n, 'tm_frost_' + n.lower(), 'LAYOUT_TM_FROST_' + n.upper()); rooms[n] = m
    text = json.dumps(data) + '\n'
    if not os.path.exists(OUT) or open(OUT).read() != text:
        open(OUT, 'w').write(text)
    if folder:
        for n, m in rooms.items():
            im = m.picture.convert('RGB')
            im.resize((im.width * 2, im.height * 2), 0).save('%s/room_%s.png' % (folder, n))
    return rooms


if __name__ == '__main__':
    build(*sys.argv[1:])
