#!/usr/bin/env python3
"""Tourmaline: paints the GYM of MOSSGROVE, a weaving mill in which spiders help, and writes its tileset and layout.
   The plan of the chambers is in gym_plan.py. Run from the repository root: python3 dev_scripts/tourmaline/island/gym_room.py [preview.png]
   gym.py needs to know which metatiles are the closed and the open webs: webs.json."""
import json
import os
import sys
from PIL import Image, ImageDraw
import gym_plan as plan
from grove_rooms import *
from make_island import SEC, register
from tsbuild import Builder

FLOOR = [(160, 120, 104), (136, 96, 88), (112, 72, 72), (88, 56, 64)]
THREAD = {'Blue': [(208, 240, 248), (112, 200, 248), (64, 136, 224)], 'Gold': [(248, 240, 176), (248, 208, 72), (216, 152, 32)],
          'Red': [(248, 208, 216), (248, 120, 144), (208, 56, 96)], 'Silk': [(248, 248, 248), (224, 224, 232), (192, 192, 208)]}
OUT = 'dev_scripts/tourmaline/island/webs.json'


def line(d, a, b, c):
    d.line((a, b), fill=c)


def web(w, h, c):
    """a closed web that fills an opening of w x h pixels"""
    im = Image.new('RGBA', (w, h))
    d = ImageDraw.Draw(im)
    cx, cy, p = w // 2, h // 2, THREAD[c]
    ends = [(0, 0), (w // 2, 0), (w - 1, 0), (w - 1, h // 2), (w - 1, h - 1), (w // 2, h - 1), (0, h - 1), (0, h // 2)]
    for k in (.35, .65, .92):
        ring = [(round(cx + (x - cx) * k), round(cy + (y - cy) * k)) for x, y in ends]
        for i, a in enumerate(ring):                     # the threads sag towards the middle
            b = ring[(i + 1) % 8]
            m = round((a[0] + b[0]) / 2 + (cx - (a[0] + b[0]) / 2) * .12), round((a[1] + b[1]) / 2 + (cy - (a[1] + b[1]) / 2) * .12)
            d.line((a, m, b), fill=p[1])
    for e in ends:
        d.line(((cx, cy), e), fill=p[0])
    d.rectangle((0, 0, w - 1, h - 1), outline=p[2])
    d.ellipse((cx - 3, cy - 3, cx + 3, cy + 3), fill=p[2])
    d.ellipse((cx - 2, cy - 2, cx + 2, cy + 2), fill=p[1]); d.rectangle((cx - 1, cy - 1, cx, cy), fill=p[0])
    return im


def loose(w, h, c, vertical):
    """what is left of the web when its thread has been taken up: hanging on both sides"""
    im = Image.new('RGBA', (w, h))
    d = ImageDraw.Draw(im)
    p = THREAD[c]
    if vertical:                                         # posts above and below
        for y, s in ((0, 1), (h - 1, -1)):
            d.line((0, y, w - 1, y), fill=p[2])
            for x, n in ((1, 5), (4, 3), (7, 4), (10, 3), (14, 5)):
                d.line((x, y + s, x, y + s * n), fill=p[1]); d.point((x, y + s * n), fill=p[0])
    else:
        for x, s in ((0, 1), (w - 1, -1)):
            d.line((x, 0, x, h - 1), fill=p[2])
            for y, n in ((1, 5), (4, 3), (7, 4), (10, 3), (14, 5)):
                d.line((x + s, y, x + s * n, y), fill=p[1]); d.point((x + s * n, y), fill=p[0])
    return im


def silk(w, h):
    """the curtain in front of SERICA"""
    im = Image.new('RGBA', (w, h))
    d = ImageDraw.Draw(im)
    p = THREAD['Silk']
    d.rectangle((0, 0, w - 1, h - 1), fill=p[1])
    for x in range(0, w, 4):
        d.line((x, 0, x, h), fill=p[2]); d.line((x + 1, 0, x + 1, h), fill=p[0])
    d.rectangle((0, 0, w - 1, 1), fill=GOLD[2])
    for i in range(6):                                   # it hangs on six threads
        x = 2 + i * 5 + (i > 2)
        d.rectangle((x, 0, x + 1, 3), fill=(THREAD[plan.COLORS[i % 3]][1]))
    d.line((0, h - 1, w, h - 1), fill=WHITE[3])
    return im


def silk_open(w, h):
    im = Image.new('RGBA', (w, h))
    s = silk(w, h)
    im.paste(s.crop((0, 0, 4, h)), (0, 0)); im.paste(s.crop((w - 4, 0, w, h)), (w - 4, 0))
    return im


def spindle(m, x, y, c):
    """16 x 24, the thread in the colour of the webs it moves"""
    p = THREAD[c]
    m.r(x + 7, y, 2, 24, LINE)
    m.box(x + 2, y + 2, 12, 4, OAK[1]); m.r(x + 3, y + 3, 10, 1, OAK[0])
    m.box(x + 1, y + 18, 14, 5, OAK[1]); m.r(x + 2, y + 19, 12, 1, OAK[0])
    m.box(x + 3, y + 6, 10, 12, p[1], round=1)
    for i in range(7, 17, 2):
        m.r(x + 4, y + i, 8, 1, p[2])
    m.r(x + 5, y + 7, 2, 10, p[0])


def loom(m, x, y, c):
    """32 x 30"""
    p = THREAD[c]
    m.box(x, y, 32, 28, WALNUT[1]); m.r(x + 1, y + 1, 30, 2, WALNUT[0]); m.r(x + 3, y + 4, 26, 20, LINE)
    for i in range(4, 28, 2):
        m.r(x + i, y + 4, 1, 20, WHITE[1])
    m.r(x + 4, y + 14, 24, 10, p[1])
    for i in range(4, 28, 6):
        m.r(x + i, y + 16, 3, 2, p[0]); m.r(x + i + 3, y + 20, 3, 2, p[2])
    m.r(x + 2, y + 12, 28, 2, OAK[0]); m.r(x, y + 28, 4, 3, LINE); m.r(x + 28, y + 28, 4, 3, LINE)


def cocoon(m, x, y):
    m.r(x + 5, y, 1, 4, WHITE[1]); m.d.ellipse((x, y + 3, x + 10, y + 19), fill=LINE); m.d.ellipse((x + 1, y + 4, x + 9, y + 18), fill=WHITE[1])
    for i in range(7, 18, 3):
        m.r(x + 2, y + i, 7, 1, WHITE[2])
    m.r(x + 3, y + 6, 2, 9, WHITE[0])


def banner(m, x, y, c):
    p = THREAD[c]
    m.r(x, y, 14, 2, GOLD[2]); m.r(x + 1, y + 2, 12, 18, p[2]); m.r(x + 2, y + 2, 10, 17, p[1])
    m.d.polygon(((x + 1, y + 20), (x + 7, y + 25), (x + 12, y + 20)), fill=p[2])
    for a, b in (((x + 7, y + 6), (x + 7, y + 16)), ((x + 2, y + 11), (x + 12, y + 11)), ((x + 4, y + 8), (x + 10, y + 14)), ((x + 10, y + 8), (x + 4, y + 14))):
        line(m.d, a, b, p[0])


def paint():
    m = Room(plan.W, plan.H)
    S = plan.walls()
    logs(m)
    m.to('low')
    for y in range(32, m.h * 16, 8):                     # a dark floor on which the threads shine
        row = (y - 32) // 8
        m.r(0, y, m.w * 16, 8, FLOOR[1]); m.r(0, y, m.w * 16, 1, FLOOR[0]); m.r(0, y + 7, m.w * 16, 1, FLOOR[2])
        for x in range(-64 + row * 24 % 64, m.w * 16, 64):
            m.r(x, y, 1, 7, FLOOR[2]); m.r(x + 14, y + 3, 9, 1, FLOOR[2])
    m.r(0, 32, m.w * 16, 4, FLOOR[3])
    # the big web on the floor in front of SERICA
    cx, cy = 176, 74
    for k in (1, .72, .45):
        pts = [(cx + a * 74 * k, cy + b * 34 * k) for a, b in ((0, -1), (.71, -.71), (1, 0), (.71, .71), (0, 1), (-.71, .71), (-1, 0), (-.71, -.71))]
        m.d.line(pts + pts[:1], fill=FLOOR[0] if k < 1 else GOLD[2])
    for a, b in ((0, 1), (.71, .71), (1, 0), (.71, -.71)):
        m.d.line((cx - a * 74, cy - b * 34, cx + a * 74, cy + b * 34), fill=FLOOR[0])
    m.d.ellipse((cx - 17, cy - 9, cx + 17, cy + 9), fill=GOLD[2]); m.d.ellipse((cx - 15, cy - 7, cx + 15, cy + 7), fill=PINK[2])
    rug(m, 160, 368, 32, 48, RED, GOLD[2])
    m.to('low')
    # the low walls between the chambers
    for y in range(2, m.h):
        for x in range(m.w):
            if not S[y][x] or any((x, y) == plan.spindle(r) for r in plan.SPINDLES):
                continue
            X, Y = x * 16, y * 16
            wall = lambda a, b: 0 <= a < m.w and (b >= m.h or S[b][a] and not any((a, b) == plan.spindle(r) for r in plan.SPINDLES))
            m.r(X, Y, 16, 16, WALNUT[1])
            m.r(X, Y + 7, 16, 1, WALNUT[2])
            if not wall(x, y - 1):
                m.r(X, Y, 16, 1, LINE); m.r(X, Y + 1, 16, 2, WALNUT[0])
            if x and not wall(x - 1, y):
                m.r(X, Y, 1, 16, LINE); m.r(X + 1, Y + 1, 2, 15, WALNUT[0])
            if x < m.w - 1 and not wall(x + 1, y):
                m.r(X + 15, Y, 1, 16, LINE)
            if not wall(x, y + 1):
                m.r(X, Y + 6, 16, 1, LINE); m.r(X, Y + 7, 16, 8, OAK[2]); m.r(X, Y + 8, 16, 2, OAK[1]); m.r(X, Y + 15, 16, 1, LINE)
                m.r(X + 3, Y + 11, 6, 1, OAK[3])
                m.r(X, Y + 16, 16, 3, FLOOR[2]) if y < m.h - 2 else None
            if (x * 5 + y * 3) % 7 == 0:
                m.r(X + 4, Y + 1, 7, 3, LEAF[2]); m.r(X + 5, Y + 1, 4, 2, LEAF[1])
    # the wall in the north
    ivy(m, 0, 352)
    for x, c in ((58, 'Blue'), (106, 'Gold'), (138, 'Red'), (200, 'Red'), (232, 'Gold'), (280, 'Blue')):
        banner(m, x, 3, c)
    round_window(m, 40, 14, 9); round_window(m, 311, 14, 9)
    lantern(m, 84, 8); lantern(m, 260, 8)
    m.to('mid')
    cocoon(m, 164, 3); cocoon(m, 178, 1)
    m.to('low')
    # the hall of SERICA
    for x, c in ((1, 'Blue'), (18, 'Red')):
        loom(m, x * 16 , 34, c); m.solid(x, 2, 2, 2)
        toadstool(m, (x if x > 1 else x + 1) * 16, 64, GOLD); m.solid(x if x > 1 else x + 1, 4)
    for x in (4, 16):
        plant(m, x * 16, 32, PINK); m.solid(x, 2, 1, 2)
    for r, c in plan.SPINDLES.items():
        x, y = plan.spindle(r)
        spindle(m, x * 16, y * 16 - 8, plan.COLORS[c]); m.solid(x, y)
    # the entrance
    for x in (8, 13):                                    # statues
        X = x * 16
        m.box(X, 23 * 16 + 4, 16, 12, STONE[1]); m.r(X + 1, 23 * 16 + 5, 14, 2, STONE[0]); m.r(X + 4, 23 * 16 + 9, 8, 4, GOLD[1])
        pokeball(m, X + 8, 22 * 16 + 12, 7, GREY); m.solid(x, 23)
    for x in (1, 19):
        loom(m, x * 16, 23 * 16, 'Gold'); m.solid(x, 23, 2, 2)
    for x, c in ((4, BLUE), (6, RED), (15, GOLD), (17, PINK)):    # baskets of wool
        X, Y = x * 16, 23 * 16
        m.d.ellipse((X + 1, Y, X + 8, Y + 8), fill=c[1]); m.d.ellipse((X + 7, Y + 1, X + 14, Y + 9), fill=c[2]); m.d.arc((X + 2, Y + 1, X + 7, Y + 7), 0, 270, fill=c[0])
        m.box(X, Y + 6, 16, 9, OAK[2]); m.r(X + 1, Y + 7, 14, 2, OAK[0]); m.r(X + 1, Y + 11, 14, 1, OAK[3]); m.solid(x, 23)
    exit_mat(m, 10, RED)
    for y in range(m.h - 1):
        for x in range(m.w):
            if S[y][x]:
                m.solid(x, y)
    m.solid(0, m.h - 1, 10, 1); m.solid(12, m.h - 1, 10, 1)
    return m


def build(preview=None):
    plan.check()
    m = paint()
    full = Image.alpha_composite(m.low, m.mid)
    b = Builder('data/tilesets/primary/building')
    black = b.cell(Image.new('RGBA', (16, 16), (0, 0, 0, 255)))
    webs, over = {}, {}

    def cells(name, pair, closed, opened, shut):
        """both looks of an opening"""
        for i, (x, y) in enumerate(pair):
            box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
            o = ((x - pair[0][0]) * 16, (y - pair[0][1]) * 16)
            look = []
            for im in (closed, opened):
                p = full.crop(box)
                p.alpha_composite(im.crop((o[0], o[1], o[0] + 16, o[1] + 16)))
                look.append((b.cell(p), p))
            webs.setdefault(name, []).append([x, y, look[0][0], look[1][0], shut])
            over[x, y] = look[0 if shut else 1][0] | shut << 10
            full.paste(look[0 if shut else 1][1], box[:2])
    for k, w in plan.WEBS.items():
        if w != plan.FREE:
            pair, vertical = plan.opening(*k)
            size = (16, 32) if vertical else (32, 16)
            c = plan.COLORS[w[0]]
            cells(c, pair, web(*size, c), loose(*size, c, vertical), w[1])
    cells('Curtain', plan.CURTAIN, silk(32, 16), silk_open(32, 16), True)
    blocks = []
    for y in range(m.h):
        for x in range(m.w):
            n = over.get((x, y))
            if n is None:
                ch = m.grid[y][x]
                n = b.cell(full.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)), None, None, 0x65 if ch == 'S' else 0) | (ch == '#') << 10
            blocks.append(n | 3 << 12)
    b.build(SEC + 'tm_grove_gym')
    register('TmGroveGym', 'tm_grove_gym', 'LAYOUT_TM_GROVE_GYM', 'gTileset_Building', m.w, m.h, blocks, [black | 1 << 10] * 4)
    text = json.dumps(webs, indent=1) + '\n'
    if not os.path.exists(OUT) or open(OUT).read() != text:
        open(OUT, 'w').write(text)
    if preview:
        full.convert('RGB').resize((plan.W * 32, plan.H * 32), 0).save(preview)
    return m


if __name__ == '__main__':
    build(*sys.argv[1:])
