#!/usr/bin/env python3
"""Tourmaline: paints the cellar, the hall, five floors and the roof of the lighthouse of CORALIA ISLE and writes their tilesets and layouts.
   Run from the repository root: python3 dev_scripts/tourmaline/island/lighthouse_rooms.py [folder for previews]
   The numbers of all metatiles that the story changes go into lighthouse.json (for lighthouse.py) and
   src/data/tourmaline_lighthouse.h (for src/tourmaline/lighthouse.c)."""
import json
import math
import os
import sys
from PIL import Image, ImageDraw
from grove_rooms import *
from make_island import SEC, register, MB_NORTH_DOOR, MB_EXIT
from tsbuild import Builder

HERE = os.path.dirname(os.path.abspath(__file__))
BRICK = [(248, 240, 224), (232, 216, 200), (200, 184, 176), (152, 136, 144)]
ROCK = [(152, 152, 168), (120, 120, 144), (88, 88, 112), (56, 56, 80)]
SLAB = [(112, 128, 160), (88, 104, 136), (64, 80, 112), (48, 56, 88)]
NAVY = [(104, 128, 184), (72, 96, 152), (56, 72, 120), (40, 48, 88)]
VIOLET = [(224, 184, 248), (168, 112, 224), (112, 64, 168), (64, 32, 104)]
NIGHT = [(88, 64, 136), (64, 48, 112), (48, 32, 88), (32, 24, 64)]
BRASS = GOLD
W, H = 17, 14
MB_ICE = 0x20
CX, CY, RX, RY, WALL = 136, 136, 121, 85, 40
UP_L, UP_R = (4, 3), (12, 3)                             # the two arches with stairs in the north wall
HATCH = (3, 8)                                           # the way down from the lamp
MIRRORS = [(5, 8), (5, 5), (5, 11), (9, 5), (9, 11), (12, 11)]
SOURCE = (1, 8)
PUMP, BOILER, GENERATOR = (12, 8), (3, 8), (7, 4)       # the machines on the first floor: the cell of their upper left corner
BULBS = dict(Pump=(12, 8), Boiler=(4, 8), Generator=(10, 2))
# the store on the second floor: # barrels, o spilled oil (as slippery as ice), . dry planks; at least 10 moves, see slide()
OIL = {
    4: '    ..o#oooo.',
    5: '   ooooo#ooooo',
    6: '  ooooooo#ooooo',
    7: ' ooooo#ooooo#ooo',
    8: ' #oooooooooooooo',
    9: ' ooooooooooooooo',
    10: '  oooooooo#oooo',
    11: '   ooooooooooo',
    12: '    ooooooooo',
}
FLAGS = dict(White=8, Red=9, Blue=10, Gold=11)           # third floor: the cords on the wall
SIGNALS = dict(Red=(5, 8), Blue=(8, 5), Green=(11, 8), Gold=(8, 11))    # fifth floor
CONSOLE = (8, 8)
LAMP = (7, 6)                                            # the cells of its foot: 3 x 2


def top(x):
    t = 1 - ((x + .5 - CX) / RX) ** 2
    return CY - RY * math.sqrt(t) if t > 0 else None


def tower(m, wall, shadow=WALNUT[2], out=lambda x, y: (0, 0, 0)):
    """round walls: wall(m, x, y, k, a) paints a pixel, k pixels below the ceiling, a: the length of the arc from the middle"""
    m.to('low')
    px = m.im.load()
    for x in range(m.w * 16):
        t = top(x)
        for y in range(m.h * 16):
            if t is None:
                px[x, y] = out(x, y) + (255,)
                continue
            f, b = round(t), round(2 * CY - t)
            if y < f - WALL or y >= b + 5:
                px[x, y] = out(x, y) + (255,)
            elif y < f:
                px[x, y] = wall(x, y, y - (f - WALL), abs(math.asin((x + .5 - CX) / RX)) * RX * 1.15) + (255,)
            elif y >= b:                                 # the edge of the floor towards the viewer
                px[x, y] = (BRICK[2] if y - b < 1 else BRICK[3] if y - b < 4 else LINE) + (255,)
            elif y < f + 3:
                px[x, y] = shadow + (255,)
    for y in range(m.h):
        for x in range(m.w):
            if ((x * 16 + 8 - CX) / RX) ** 2 + ((y * 16 + 9 - CY) / RY) ** 2 > .93:
                m.solid(x, y)
    m.to('mid')


def bricks(band):
    def paint(x, y, k, a):
        if k < 2:
            return LINE
        if k < 5:
            return WHITE[1] if k < 4 else WHITE[3]
        if k > WALL - 3:
            return band[3]
        if k > WALL - 11:
            return band[0] if k == WALL - 10 else band[1] if k < WALL - 4 else band[2]
        r, j = divmod(k - 5, 6)
        s = a + (r % 2) * 9
        far = 1 if a > RX * 1.2 else 0
        if j == 5 or int(s / 18) != int((s + 1) / 18):
            return BRICK[2 + far]
        return BRICK[(0 if j == 0 else 1) + far] if (int(s / 18) * 5 + r * 3) % 7 else BRICK[1 + far]
    return paint


def planks(m, wood):
    m.to('low')
    for y in range(0, m.h * 16, 8):
        r = y // 8
        m.r(0, y, m.w * 16, 8, wood[1]); m.r(0, y, m.w * 16, 1, wood[0]); m.r(0, y + 7, m.w * 16, 1, wood[2])
        for x in range(-64 + r * 24 % 64, m.w * 16, 64):
            m.r(x, y, 1, 7, wood[2]); m.r(x + 14, y + 3, 9, 1, wood[2])
    m.to('mid')


def tiles(m, c):
    m.to('low')
    for y in range(m.h):
        for x in range(m.w):
            X, Y = x * 16, y * 16
            m.r(X, Y, 16, 16, c[1]); m.r(X, Y, 16, 1, c[0]); m.r(X, Y, 1, 16, c[0]); m.r(X, Y + 15, 16, 1, c[2]); m.r(X + 15, Y, 1, 16, c[2])
            m.dots([(X + 2, Y + 2), (X + 13, Y + 2), (X + 2, Y + 13), (X + 13, Y + 13)], c[3])
    m.to('mid')


def arch(m, c, up, dark=False):
    """a doorway with stairs, its threshold is the lower edge of the cell"""
    X, Y = c[0] * 16, c[1] * 16 + 16
    m.to('low')
    m.r(X, Y, 16, 8, m.im.getpixel((X + 8, Y + 9))[:3]) if False else None
    m.d.ellipse((X - 2, Y - 31, X + 17, Y - 12), fill=LINE); m.r(X - 2, Y - 22, 20, 22, LINE)
    m.d.ellipse((X - 1, Y - 30, X + 16, Y - 13), fill=GREY[0]); m.r(X - 1, Y - 22, 18, 22, GREY[0]); m.r(X + 15, Y - 22, 2, 22, GREY[1])
    m.d.ellipse((X + 1, Y - 28, X + 14, Y - 14), fill=LINE); m.r(X + 1, Y - 22, 14, 22, LINE)
    for i in range(5):
        if up:
            c_ = GREY[min(3, i)] if i < 4 else GREY[3]
            m.r(X + 1, Y - 4 - i * 4, 14, 4, GREY[2] if i > 2 else GREY[1]); m.r(X + 1, Y - 4 - i * 4, 14, 1, GREY[0] if i < 3 else GREY[1])
        elif i < 4:
            m.r(X + 1, Y - 3 - i * 4, 14, 3, GREY[1 + min(i, 2)]); m.r(X + 1, Y - 3 - i * 4, 14, 1, GREY[min(i, 2)])
    m.to('mid')
    m.solid(c[0], c[1], 1, 1, 'N')


def bars(m, x, y):
    """the closed gate in front of an arch, 16 x 32"""
    im = Image.new('RGBA', (16, 32))
    d = ImageDraw.Draw(im)
    for i in (1, 5, 9, 13):
        d.rectangle((i, 5, i + 1, 31), fill=GREY[3]); d.line((i, 5, i, 31), fill=GREY[0])
    for j in (11, 24):
        d.rectangle((0, j, 15, j + 1), fill=GREY[2]); d.line((0, j, 15, j), fill=GREY[0])
    d.rectangle((5, 15, 10, 21), fill=LINE); d.rectangle((6, 16, 9, 20), fill=GOLD[1]); d.rectangle((7, 17, 8, 19), fill=LINE)
    return im


def shutter():
    """a shutter of steel with an eye of glass that only opens for light, 16 x 32"""
    im = Image.new('RGBA', (16, 32))
    d = ImageDraw.Draw(im)
    for y in range(2, 32):
        d.line((0, y, 15, y), fill=(GREY[0], GREY[1], GREY[1], GREY[2])[y % 4])
    d.line((0, 2, 0, 31), fill=GREY[3]); d.line((15, 2, 15, 31), fill=GREY[3])
    d.ellipse((2, 11, 13, 22), fill=LINE); d.ellipse((3, 12, 12, 21), fill=GOLD[2]); d.ellipse((5, 14, 10, 19), fill=BLUE[2]); d.rectangle((6, 15, 7, 16), fill=WHITE[0])
    return im


def star(m, cx, cy, r, a, b, c):
    """a compass rose on the floor"""
    m.to('low')
    k = .72
    m.d.ellipse((cx - r, cy - r * k, cx + r, cy + r * k), outline=c); m.d.ellipse((cx - r + 3, cy - (r - 3) * k, cx + r - 3, cy + (r - 3) * k), outline=c)
    for n, s in ((4, .62), (0, .92)):
        for i in range(4):
            w = math.pi / 2 * i + (math.pi / 4 if n else 0)
            p = (cx + r * s * math.cos(w), cy + r * s * k * math.sin(w))
            for g, col in ((-1, a), (1, b)):
                q = (cx + r * .2 * math.cos(w + g * math.pi / 4), cy + r * .2 * k * math.sin(w + g * math.pi / 4))
                m.d.polygon((p, (cx, cy), q), fill=col)
    m.to('mid')


def crate(m, x, y, h=1):
    m.box(x, y, 16, 16 + h * 6, OAK[1]); m.r(x + 1, y + 1, 14, 3, OAK[0]); m.r(x + 1, y + 6, 14, 1, OAK[2]); m.r(x + 1, y + 13 + h * 3, 14, 1, OAK[2])
    m.d.line((x + 2, y + 7, x + 13, y + 12 + h * 3), fill=OAK[3]); m.r(x + 1, y + 7, 2, 6 + h * 3, OAK[2]); m.r(x + 13, y + 7, 2, 6 + h * 3, OAK[2])


def books(m, x, y, w=32, h=38):
    m.box(x, y, w, h, WALNUT[1]); m.r(x + 1, y + 1, w - 2, 2, WALNUT[0])
    cols = (RED, BLUE, MINT, GOLD, LILAC)
    for r in range((h - 6) // 11):
        yy = y + 4 + r * 11
        m.r(x + 2, yy, w - 4, 9, WALNUT[3])
        i, n = x + 3, r * 2
        while i < x + w - 6:
            c = cols[n * 3 % 5]
            t = (7, 8, 6)[n % 3]
            m.r(i, yy + 9 - t, 3, t, c[1]); m.r(i, yy + 9 - t, 1, t, c[0]); m.r(i + 2, yy + 9 - t, 1, t, c[2])
            i += 3 + (n % 4 == 3) * 3; n += 1
        m.r(x + 1, yy + 9, w - 2, 2, WALNUT[0])


def board(m, x, y, w, h, c, lines):
    m.to('low')
    m.box(x, y, w, h, OAK[2]); m.r(x + 2, y + 2, w - 4, h - 4, c[0])
    for i in range(lines):
        m.r(x + 4, y + 5 + i * 4, w - 9 - i % 2 * 4, 1, c[3]); m.r(x + 4, y + 5 + i * 4, 2, 1, RED[2])
    m.to('mid')


def rope(m, x, y):
    for k, c in ((0, LINE), (1, OAK[1]), (3, OAK[2]), (4, OAK[0]), (6, OAK[3])):
        m.d.ellipse((x + k, y + 3 + k * .7, x + 15 - k, y + 15 - k * .7), fill=c)


def bulb(on):
    im = Image.new('RGBA', (8, 8))
    d = ImageDraw.Draw(im)
    d.ellipse((0, 0, 7, 7), fill=LINE); d.ellipse((1, 1, 6, 6), fill=LEAF[1] if on else RED[2]); d.rectangle((2, 2, 3, 3), fill=WHITE[0] if on else RED[1])
    return im


# ------------------------------------------------------------------ the cellar: OLE is locked in here

CELLAR = """
###################
###################
#######.#######N###
#CC....#...CC.....#
#C.....#...CC.....#
#......#.......CCC#
####.###CCCC......#
#....#.......C....#
#....#..WWWWW.....#
#C......WWWWW....C#
#CC.....WWWWW...CC#
###################""".strip().split('\n')
CELLAR_W, CELLAR_H = 19, 12


def cellar():
    m = Room(CELLAR_W, CELLAR_H)
    m.to('low')
    for y in range(m.h * 16 // 8):                       # cobbles
        for x in range(-1, m.w):
            X, Y = x * 16 + y % 2 * 8, y * 8
            m.r(X, Y, 16, 8, ROCK[2]); m.r(X + 1, Y + 1, 14, 6, ROCK[1]); m.r(X + 2, Y + 1, 11, 1, ROCK[0])
    for y, row in enumerate(CELLAR):
        for x, ch in enumerate(row):
            X, Y = x * 16, y * 16
            if ch == '#':
                m.solid(x, y)
                south = y + 1 < m.h and CELLAR[y + 1][x] not in '#N' or y + 2 < m.h and CELLAR[y + 2][x] not in '#N'
                if y in (0, m.h - 1) or not south:
                    m.r(X, Y, 16, 16, ROCK[3] if 2 < y < m.h - 1 and 0 < x < m.w - 1 or 0 < y < m.h - 1 and x in (0, m.w - 1) else (0, 0, 0)); continue
                for r in range(2):                       # big stones
                    for i in range(-1, 2):
                        a = X + i * 16 + (r + y) % 2 * 8
                        for p in range(max(a, X), min(a + 16, X + 16)):
                            e = p - a
                            m.r(p, Y + r * 8, 1, 8, ROCK[2] if e else ROCK[3]); m.r(p, Y + r * 8, 1, 1, ROCK[1] if e else ROCK[3]); m.r(p, Y + r * 8 + 7, 1, 1, ROCK[3])
                if y + 1 < m.h and CELLAR[y + 1][x] not in '#N':
                    m.r(X, Y + 13, 16, 3, LINE)
                    m.r(X, Y + 16, 16, 3, ROCK[3])
    # the basin: sea water, deep and dark
    m.box(8 * 16 - 2, 8 * 16, 84, 46, ROCK[0], round=2); m.r(8 * 16 + 1, 8 * 16 + 4, 78, 39, LINE); m.r(8 * 16 + 2, 8 * 16 + 8, 76, 34, BLUE[3])
    for i, (x, y) in enumerate(((10, 12), (40, 14), (60, 20), (22, 24), (48, 30), (8, 34), (64, 36))):
        m.r(8 * 16 + x, 8 * 16 + y, 9, 1, BLUE[2]); m.r(8 * 16 + x + 3, 8 * 16 + y - 1, 4, 1, BLUE[1])
    m.solid(8, 8, 5, 3)
    m.to('mid')
    for y, row in enumerate(CELLAR):
        for x, ch in enumerate(row):
            if ch == 'C':
                crate(m, x * 16, y * 16 - 6); m.solid(x, y)
    m.to('low')
    lantern(m, 10 * 16, 22); lantern(m, 6 * 16 - 4, 22); lantern(m, 17 * 16, 22)
    m.to('mid')
    rope(m, 9 * 16, 3 * 16); m.solid(9, 3)
    arch(m, (15, 2), True)
    return m


# ------------------------------------------------------------------ the first floor: pump, boiler, generator

def pump(m):
    X, Y = PUMP[0] * 16, PUMP[1] * 16 - 16
    m.box(X, Y + 6, 32, 25, BLUE[2], round=2); m.r(X + 2, Y + 7, 28, 3, BLUE[1]); m.r(X + 2, Y + 26, 28, 3, BLUE[3])
    m.d.ellipse((X + 14, Y - 6, X + 31, Y + 11), fill=LINE); m.d.ellipse((X + 15, Y - 5, X + 30, Y + 10), fill=RED[1]); m.d.ellipse((X + 18, Y - 2, X + 27, Y + 7), fill=LINE)
    m.r(X + 22, Y - 5, 2, 15, RED[2]); m.r(X + 15, Y + 2, 15, 2, RED[2]); m.d.ellipse((X + 20, Y, X + 25, Y + 5), fill=GOLD[1])
    m.r(X + 18, Y + 16, 10, 8, LINE); m.r(X + 19, Y + 17, 8, 6, WHITE[0]); m.d.line((X + 22, Y + 22, X + 25, Y + 18), fill=RED[2])
    m.solid(PUMP[0], PUMP[1], 2, 1); m.solid(PUMP[0] + 1, PUMP[1] - 1)


def boiler(m):
    X, Y = BOILER[0] * 16, BOILER[1] * 16
    m.r(X + 20, Y - 44, 7, 40, LINE); m.r(X + 21, Y - 43, 5, 40, GREY[1]); m.r(X + 21, Y - 43, 1, 40, GREY[0]); m.r(X + 18, Y - 46, 11, 4, LINE); m.r(X + 19, Y - 45, 9, 2, GREY[1])
    m.box(X, Y - 14, 32, 44, RED[2], round=3); m.r(X + 3, Y - 12, 26, 3, RED[1]); m.r(X + 1, Y - 2, 30, 2, GOLD[2]); m.r(X + 1, Y + 14, 30, 2, GOLD[2]); m.r(X + 3, Y - 9, 2, 36, RED[0])
    m.r(X + 5, Y + 17, 14, 11, LINE); m.r(X + 6, Y + 18, 12, 9, GREY[3])
    for i in range(3):
        m.r(X + 7, Y + 19 + i * 3, 10, 1, GREY[1])
    m.d.ellipse((X + 5, Y + 1, X + 15, Y + 11), fill=LINE); m.d.ellipse((X + 6, Y + 2, X + 14, Y + 10), fill=WHITE[0]); m.d.line((X + 10, Y + 6, X + 13, Y + 3), fill=RED[2])
    m.solid(BOILER[0], BOILER[1], 2, 2)


def generator(m):
    X, Y = GENERATOR[0] * 16, GENERATOR[1] * 16
    m.box(X, Y - 22, 48, 38, GREY[1], round=2); m.r(X + 2, Y - 20, 44, 3, GREY[0]); m.r(X + 2, Y + 11, 44, 3, GREY[2])
    m.d.ellipse((X + 5, Y - 15, X + 27, Y + 9), fill=LINE); m.d.ellipse((X + 6, Y - 14, X + 26, Y + 8), fill=GOLD[2]); m.d.ellipse((X + 10, Y - 10, X + 22, Y + 4), fill=GOLD[1]); m.d.ellipse((X + 14, Y - 6, X + 18, Y), fill=LINE)
    for i in range(3):
        m.r(X + 31, Y - 14 + i * 7, 13, 4, LINE); m.r(X + 32, Y - 13 + i * 7, 11, 2, GOLD[1] if i % 2 else BLUE[1])
    m.solid(GENERATOR[0], GENERATOR[1] - 1, 3, 2)
    x, y = BULBS['Generator']
    m.to('low'); m.box(x * 16 + 1, y * 16 - 8, 14, 20, GREY[2]); m.r(x * 16 + 3, y * 16 + 4, 10, 5, GREY[3]); m.r(x * 16 + 7, y * 16 + 1, 2, 7, RED[1]); m.to('mid')


def engine():
    m = Room(W, H)
    tiles(m, GREY)
    m.to('low')                                          # pipes in the floor join the three
    for x, y, w, h in ((80, 134, 116, 5), (132, 72, 5, 66)):
        m.r(x, y, w, h, LINE); m.r(x + 1, y + 1, w - 2, h - 2, BRASS[2]); m.r(x + 1, y + 1, w - 2 if w > h else 1, 1 if w > h else h - 2, BRASS[0])
    tower(m, bricks(RED), GREY[3])
    m.to('mid')
    pump(m); boiler(m); generator(m)
    board(m, 98, 20, 20, 22, WHITE, 3)
    arch(m, UP_R, False); arch(m, UP_L, True)
    for x, y in ((11, 11), (12, 11), (2, 6)):
        crate(m, x * 16, y * 16 - 6); m.solid(x, y)
    rope(m, 5 * 16, 11 * 16); m.solid(5, 11)
    return m


# ------------------------------------------------------------------ the second floor: spilled lamp oil

def oil_grid():
    """the inner cells of the store: (x, y) -> character of OIL"""
    return {(x, y): ch for y, row in OIL.items() for x, ch in enumerate(row) if ch != ' '}


def oil():
    m = Room(W, H)
    planks(m, WALNUT)
    g = oil_grid()
    m.to('low')
    for (x, y), ch in g.items():
        if ch != '.':
            X, Y = x * 16, y * 16
            m.r(X, Y, 16, 16, (152, 104, 40)); m.r(X, Y + 11, 16, 5, (128, 80, 32))
            m.r(X + 2, Y + 3, 7, 1, (248, 216, 128)); m.r(X + 4, Y + 4, 3, 1, (216, 168, 72)); m.r(X + 10, Y + 9, 4, 1, (216, 168, 72))
            for (i, j), box in (((0, -1), (X, Y, 16, 2)), ((0, 1), (X, Y + 14, 16, 2)), ((-1, 0), (X, Y, 2, 16)), ((1, 0), (X + 14, Y, 2, 16))):
                if g.get((x + i, y + j), '.') == '.':
                    m.r(*box, (80, 48, 24))
    tower(m, bricks(GOLD), WALNUT[3])
    arch(m, UP_L, False); arch(m, UP_R, True)
    round_window(m, 136, 30, 8)
    for y in range(m.h):
        for x in range(m.w):
            ch = g.get((x, y))
            if ch is None and m.grid[y][x] == '.':
                m.solid(x, y)
            if ch in ('o', '#') and m.grid[y][x] == '.':
                m.grid[y][x] = 'o'
    for (x, y), ch in sorted(g.items(), key=lambda v: v[0][1]):
        if ch == '#':
            barrel(m, x * 16, y * 16 - 8, (GOLD, OAK, RED)[(x + 2 * y) % 3]); m.solid(x, y)
    return m


def slide(grid, start, goal):
    """the smallest number of moves from start to goal on the oil; None if there is no way or if somebody could get stuck"""
    def go(c, d):
        x, y = c
        while True:
            n = x + d[0], y + d[1]
            if grid.get(n, '#') == '#':
                return x, y
            x, y = n
            if grid[n] == '.':
                return n
    def far(a):
        seen, todo = {a: 0}, [a]
        for c in todo:
            for d in ((0, 1), (0, -1), (1, 0), (-1, 0)):
                n = go(c, d)
                if n not in seen:
                    seen[n] = seen[c] + 1; todo.append(n)
        return seen
    f = far(start)
    if goal not in f or any(goal not in far(c) or start not in far(c) for c in f):
        return None
    return f[goal]


# ------------------------------------------------------------------ the fifth floor: four signal lamps

SIGNAL = dict(Red=RED, Blue=BLUE, Green=LEAF, Gold=GOLD)


def beacon(c, on):
    """16 x 32: its foot fills the lower cell"""
    im = Image.new('RGBA', (16, 32))
    d = ImageDraw.Draw(im)
    if on:
        d.ellipse((0, 1, 15, 18), fill=c[0])
    d.ellipse((1, 23, 14, 31), fill=LINE); d.ellipse((2, 23, 13, 29), fill=GREY[2]); d.ellipse((4, 24, 11, 27), fill=GREY[1])
    d.rectangle((6, 16, 9, 26), fill=LINE); d.rectangle((7, 16, 8, 25), fill=GREY[0])
    d.ellipse((2, 3, 13, 16), fill=LINE); d.ellipse((3, 4, 12, 15), fill=c[1] if on else c[3]); d.ellipse((5, 5, 9, 10), fill=WHITE[0] if on else c[2])
    d.rectangle((5, 1, 10, 3), fill=LINE); d.rectangle((6, 1, 9, 2), fill=BRASS[1])
    return im


def signal():
    m = Room(W, H)
    planks(m, NAVY)
    star(m, 136, 142, 74, GOLD[1], GOLD[2], NAVY[0])
    tower(m, bricks(BLUE), NAVY[3])
    round_window(m, 136, 30, 9); round_window(m, 104, 34, 7); round_window(m, 168, 34, 7)
    arch(m, UP_R, False); arch(m, UP_L, True)
    m.to('mid')
    X, Y = CONSOLE[0] * 16, CONSOLE[1] * 16
    m.box(X - 1, Y - 5, 18, 20, OAK[2], round=2); m.r(X + 1, Y - 3, 14, 9, OAK[0])
    for i, c in enumerate((RED, BLUE, LEAF, GOLD)):
        m.r(X + 3 + i % 2 * 6, Y - 2 + i // 2 * 4, 4, 3, LINE); m.r(X + 4 + i % 2 * 6, Y - 2 + i // 2 * 4, 2, 2, c[1])
    m.r(X + 1, Y + 7, 14, 1, OAK[3]); m.solid(*CONSOLE)
    books(m, 26, 84, 32, 38); m.solid(1, 6, 3, 1)
    crate(m, 13 * 16, 6 * 16 - 6); m.solid(13, 6)
    for x, y in SIGNALS.values():
        m.solid(x, y)
    return m


# ------------------------------------------------------------------ the hall on the ground

def hall():
    m = Room(W, H)
    planks(m, OAK)
    rug(m, 124, 188, 24, 22, RED, GOLD[1])
    star(m, 136, 142, 58, RED[1], RED[2], WALNUT[1])
    tower(m, bricks(BLUE))
    board(m, 121, 20, 30, 24, WHITE, 4)
    round_window(m, 92, 36, 8); round_window(m, 180, 36, 8)
    arch(m, UP_L, False); arch(m, UP_R, True)
    # his place by the stove
    m.box(38, 76, 22, 34, GREY[2], round=2); m.r(40, 78, 18, 3, GREY[1]); m.r(43, 88, 12, 10, LINE); m.r(44, 89, 10, 8, RED[1]); m.r(46, 92, 6, 5, GOLD[1]); m.r(45, 58, 7, 19, LINE); m.r(46, 58, 5, 18, GREY[1]); m.r(46, 58, 1, 18, GREY[0])
    m.solid(2, 5, 2, 2)
    m.box(96, 98, 32, 27, OAK[1], round=2); m.r(98, 100, 28, 13, OAK[0]); m.r(97, 114, 30, 2, OAK[2]); m.r(102, 101, 12, 8, WHITE[0]); m.r(104, 103, 8, 1, BLUE[3]); m.r(104, 105, 6, 1, BLUE[3]); m.r(118, 101, 5, 6, BLUE[2]); m.r(119, 101, 3, 1, WALNUT[3])
    m.solid(6, 7, 2, 1)
    m.box(65, 94, 14, 19, MINT[2], round=2); m.r(67, 96, 10, 9, MINT[1])                                    # the arm chair is behind him
    # on the right: what a harbour needs
    for x, y, c in ((208, 90, WALNUT), (222, 96, WALNUT)):
        m.box(x, y, 14, 22, c[1], round=2); m.r(x + 1, y + 5, 12, 1, GREY[3]); m.r(x + 1, y + 15, 12, 1, GREY[3]); m.d.ellipse((x + 1, y - 2, x + 12, y + 5), fill=LINE); m.d.ellipse((x + 2, y - 1, x + 11, y + 4), fill=c[0])
    m.solid(13, 6); m.solid(14, 6)
    rope(m, 224, 128); m.solid(14, 8)
    m.box(176, 164, 32, 26, WALNUT[1], round=1); m.r(177, 165, 30, 3, WALNUT[0]); m.r(190, 174, 5, 6, GOLD[1])                                                # a chest with the model of a ship
    m.r(180, 157, 24, 6, LINE); m.r(181, 158, 22, 4, RED[1]); m.r(191, 138, 2, 20, LINE)
    m.d.polygon(((193, 140), (203, 155), (193, 155)), fill=WHITE[0], outline=LINE); m.d.polygon(((190, 143), (181, 155), (190, 155)), fill=WHITE[1], outline=LINE)
    m.solid(11, 11, 2, 1)
    plant(m, 64, 160, BLUE); m.solid(4, 10, 1, 2)
    m.to('low'); m.r(128, 208, 16, 16, RED[1]); m.r(130, 210, 12, 9, RED[0]); m.to('mid')
    m.solid(8, 13, 1, 1, 'S')
    return m


# ------------------------------------------------------------------ where the keeper lives

def home():
    m = Room(W, H)
    planks(m, WALNUT)
    rug(m, 104, 116, 64, 56, BLUE, GOLD[1], 'round')
    tower(m, bricks(MINT), WALNUT[3])
    arch(m, UP_L, True); arch(m, UP_R, False)
    m.to('low')                                          # the hat on its hook
    m.r(114, 18, 8, 2, GOLD[2]); m.d.ellipse((106, 32, 130, 40), fill=LINE); m.d.ellipse((107, 33, 129, 38), fill=VIOLET[2]); m.r(110, 21, 16, 14, LINE); m.r(111, 22, 14, 12, VIOLET[2]); m.r(111, 30, 14, 3, GOLD[1]); m.r(112, 23, 2, 7, VIOLET[1])
    m.to('mid')
    # bed
    m.box(26, 96, 30, 48, OAK[2], round=2); m.r(28, 99, 26, 12, WHITE[0]); m.r(30, 101, 22, 7, WHITE[1]); m.r(28, 112, 26, 27, BLUE[2]); m.r(28, 112, 26, 4, BLUE[0]); m.r(28, 124, 26, 2, BLUE[1]); m.r(28, 134, 26, 2, BLUE[1])
    m.solid(2, 7, 1, 2); m.solid(1, 7, 1, 2); m.solid(3, 7, 1, 2)
    # shelves: one has been emptied on the floor
    books(m, 210, 84, 36, 38); m.solid(13, 6, 3, 1)
    m.to('low')
    for x, y, c in ((190, 124, RED), (202, 132, BLUE), (182, 136, GOLD), (214, 128, MINT)):
        m.r(x, y, 9, 7, LINE); m.r(x + 1, y + 1, 7, 5, c[1]); m.r(x + 1, y + 1, 1, 5, c[0]); m.r(x + 3, y + 2, 4, 1, WHITE[0])
    m.to('mid')
    # kitchen
    m.box(192, 150, 48, 27, OAK[1], round=1); m.r(193, 151, 46, 9, WHITE[1]); m.r(193, 160, 46, 1, OAK[3]); m.box(197, 146, 12, 11, GREY[2], round=2); m.r(199, 148, 8, 3, GREY[0]); m.r(216, 152, 10, 6, BLUE[2]); m.r(217, 153, 8, 4, BLUE[0]); m.r(230, 148, 4, 9, RED[1])
    for x in (208, 224):
        m.r(x, 161, 1, 15, OAK[3])
    m.solid(12, 10, 3, 1)
    # the table with the log book
    m.box(120, 128, 32, 27, OAK[1], round=2); m.r(122, 130, 28, 13, OAK[0]); m.r(121, 144, 30, 2, OAK[2]); m.r(127, 131, 17, 11, WHITE[0]); m.r(135, 131, 1, 11, GREY[1])
    for i in range(3):
        m.r(129, 133 + i * 3, 5, 1, GREY[2]); m.r(138, 133 + i * 3, 4, 1, GREY[2])
    m.solid(7, 9, 3, 1)
    m.grid[9][7] = '.' if False else '#'
    plant(m, 80, 180, RED); m.solid(5, 11, 1, 2) if m.grid[12][5] == '.' else m.solid(5, 11)
    return m


def flag(c, up):
    """a cord on the wall, 16 x 32, with its flag"""
    im = Image.new('RGBA', (16, 32))
    d = ImageDraw.Draw(im)
    d.line((3, 1, 3, 28), fill=GREY[3]); d.rectangle((2, 0, 4, 1), fill=GOLD[1]); d.rectangle((2, 27, 5, 29), fill=GOLD[2])
    if up:
        d.polygon(((3, 3), (14, 6), (14, 14), (3, 13)), fill=c[1], outline=LINE); d.line((5, 5, 12, 7), fill=c[0]); d.line((5, 11, 12, 12), fill=c[2])
    else:
        d.polygon(((3, 19), (9, 20), (8, 28), (3, 27)), fill=c[1], outline=LINE); d.line((5, 21, 5, 26), fill=c[2])
    return im


# ------------------------------------------------------------------ the lenses: mirrors turn the light

def prism(m):
    X, Y = SOURCE[0] * 16, SOURCE[1] * 16
    m.box(X - 2, Y - 8, 18, 23, BRASS[2], round=2); m.r(X, Y - 6, 14, 3, BRASS[1]); m.r(X, Y + 10, 14, 3, BRASS[3]); m.d.ellipse((X + 7, Y, X + 18, Y + 12), fill=LINE); m.d.ellipse((X + 8, Y + 1, X + 17, Y + 11), fill=GOLD[0]); m.d.ellipse((X + 11, Y + 3, X + 16, Y + 9), fill=WHITE[0])


def mirror(slash):
    """16 x 24: its foot fills the cell"""
    im = Image.new('RGBA', (16, 24))
    d = ImageDraw.Draw(im)
    d.ellipse((1, 14, 14, 23), fill=LINE); d.ellipse((2, 14, 13, 21), fill=BRASS[2]); d.ellipse((4, 15, 11, 19), fill=BRASS[1])
    a, b = ((1, 18), (14, 3)) if slash else ((1, 3), (14, 18))
    for w, c in ((5, LINE), (3, BLUE[1])):
        d.line((a, b), fill=c, width=w)
    d.line((a, b), fill=WHITE[0])
    d.rectangle((a[0] - 1, a[1] - 1, a[0] + 1, a[1] + 1), fill=BRASS[1]); d.rectangle((b[0] - 1, b[1] - 1, b[0] + 1, b[1] + 1), fill=BRASS[1])
    return im


def beam(vertical):
    im = Image.new('RGBA', (16, 16))
    d = ImageDraw.Draw(im)
    for a, c in ((5, GOLD[1]), (6, GOLD[0]), (7, WHITE[0]), (8, WHITE[0]), (9, GOLD[0]), (10, GOLD[1])):
        d.line((a, 0, a, 15) if vertical else (0, a, 15, a), fill=c)
    return im


def lenses():
    m = Room(W, H)
    tiles(m, SLAB)
    tower(m, bricks(GREY), SLAB[3])
    arch(m, UP_L, False); arch(m, UP_R, True)
    m.to('low')                                          # wheels of the clockwork that turns the lamp
    for cx, cy, r, c in ((112, 32, 11, GOLD), (131, 26, 9, GREY), (150, 34, 11, GOLD), (166, 30, 6, GREY)):
        for i in range(12):
            w = i * math.pi / 6
            m.r(round(cx + (r + 1) * math.cos(w)) - 1, round(cy + (r + 1) * math.sin(w)) - 1, 3, 3, c[3])
        m.d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=c[3]); m.d.ellipse((cx - r + 1, cy - r + 1, cx + r - 1, cy + r - 1), fill=c[1]); m.d.ellipse((cx - r // 2, cy - r // 2, cx + r // 2, cy + r // 2), fill=c[2]); m.d.ellipse((cx - 2, cy - 2, cx + 2, cy + 2), fill=LINE)
    m.to('mid')
    prism(m); m.solid(*SOURCE)
    # spare lenses in the middle and tools
    for x, y in ((112, 118), (176, 126)):
        m.d.ellipse((x, y + 8, x + 15, y + 21), fill=LINE); m.d.ellipse((x + 1, y + 8, x + 14, y + 19), fill=OAK[1]); m.d.ellipse((x + 2, y - 2, x + 13, y + 14), fill=LINE); m.d.ellipse((x + 3, y - 1, x + 12, y + 13), fill=BLUE[1]); m.d.ellipse((x + 5, y + 1, x + 9, y + 7), fill=WHITE[0])
    m.solid(7, 8); m.solid(11, 8)
    m.box(216, 112, 16, 30, OAK[1]); m.r(217, 113, 14, 4, OAK[0]); m.r(218, 120, 12, 6, WALNUT[3]); m.r(220, 121, 3, 4, GREY[0]); m.r(225, 121, 3, 4, RED[1]); m.r(218, 130, 12, 6, WALNUT[3]); m.r(221, 131, 6, 4, BLUE[1]); m.solid(13, 8) if False else m.solid(13, 7, 1, 2)
    for x, y in MIRRORS:
        m.solid(x, y)
    return m


# ------------------------------------------------------------------ the lamp

def open_sea(day):
    """far below: the sea, golden and white as long as the light is too bright"""
    c = (BLUE[1], BLUE[2]) if day else (WHITE[0], GOLD[0])
    return lambda x, y: c[0] if (x % 16, y % 16) in ((3, 4), (4, 4), (5, 4), (11, 12), (12, 12)) else c[1]


def panorama(day):
    """no walls any more: only a railing"""
    sea = open_sea(day)

    def paint(x, y, k, a):
        rail = k - (WALL - 15)
        if rail >= 0 and (rail in (0, 1, 2) or int(a) % 9 < 2 or rail > 12):
            return LINE if rail in (2, 14) or int(a) % 9 == 1 else WHITE[0] if rail == 0 else WHITE[2]
        return sea(x, y)
    return paint


def lamp_picture(m, day):
    X, Y = LAMP[0] * 16, LAMP[1] * 16
    m.d.ellipse((X, Y + 12, X + 47, Y + 31), fill=LINE); m.d.ellipse((X + 1, Y + 11, X + 46, Y + 29), fill=GREY[1]); m.d.ellipse((X + 3, Y + 10, X + 44, Y + 25), fill=GREY[0])
    m.r(X + 8, Y - 2, 32, 20, LINE); m.d.ellipse((X + 8, Y + 11, X + 39, Y + 22), fill=LINE); m.r(X + 9, Y - 2, 30, 19, BRASS[2]); m.d.ellipse((X + 9, Y + 11, X + 38, Y + 21), fill=BRASS[2])
    m.r(X + 11, Y - 2, 4, 20, BRASS[1]); m.r(X + 34, Y - 2, 5, 18, BRASS[3])
    glow = (WHITE[0], GOLD[0], GOLD[1], GOLD[2]) if day else (WHITE[0], WHITE[0], GOLD[0], GOLD[1])
    m.d.ellipse((X + 3, Y - 42, X + 44, Y + 5), fill=LINE); m.d.ellipse((X + 4, Y - 41, X + 43, Y + 4), fill=glow[3])
    for k, c in ((3, 2), (7, 1), (12, 0)):
        m.d.ellipse((X + 4 + k, Y - 41 + k, X + 43 - k, Y + 4 - k), fill=glow[c])
    for j in range(-34, 2, 6):                           # the rings of glass
        h = math.sqrt(max(0, 1 - ((j + 18.5) / 22.5) ** 2)) * 19.5
        m.r(round(X + 24 - h), Y + j, round(2 * h), 1, WHITE[0] if day else GOLD[1])
    if not day:                                          # the crystal in it
        for p in (((24, -36), (31, -18), (24, 0), (17, -18)), ((14, -24), (19, -12), (15, 0), (10, -11)), ((34, -26), (38, -12), (33, 0), (29, -13))):
            q = [(X + a, Y + b) for a, b in p]
            m.d.polygon(q, fill=GOLD[1], outline=GOLD[3]); m.d.line((q[0], q[2]), fill=WHITE[0]); m.d.line((q[0], q[3]), fill=GOLD[0])
    m.r(X + 12, Y - 46, 24, 6, LINE); m.r(X + 13, Y - 45, 22, 4, BRASS[1]); m.r(X + 13, Y - 45, 22, 1, BRASS[0]); m.r(X + 21, Y - 51, 6, 6, LINE); m.r(X + 22, Y - 50, 4, 5, BRASS[1])


def lamp(day):
    m = Room(W, H)
    planks(m, NAVY)
    m.to('low')
    c = (GOLD[0], GOLD[1]) if day else (WHITE[0], GOLD[0])
    star(m, 136, 142, 88, c[0], c[1], GOLD[2])
    tower(m, panorama(day), NAVY[3], open_sea(day))
    lamp_picture(m, day)
    m.solid(*LAMP, 3, 2)
    X, Y = HATCH[0] * 16, HATCH[1] * 16
    m.to('low'); m.r(X - 1, Y - 1, 18, 18, LINE); m.r(X, Y, 16, 16, GREY[3])
    for i in range(4):
        m.r(X + 1, Y + 12 - i * 4, 14, 3, GREY[min(3, i)] if i else GREY[0]); m.r(X + 1, Y + 14 - i * 4, 14, 1, GREY[3])
    m.r(X, Y, 1, 16, BRASS[1]); m.r(X + 15, Y, 1, 16, BRASS[1])
    m.to('mid'); m.solid(*HATCH, 1, 1, 'N')
    m.box(216, 118, 22, 24, OAK[1]); m.r(217, 119, 20, 3, OAK[0]); m.r(219, 124, 16, 6, WALNUT[3]); m.r(221, 125, 5, 4, WHITE[0]); m.r(228, 125, 5, 4, RED[1]); m.solid(13, 8, 2, 1)          # his tools
    return m


# ------------------------------------------------------------------ metatiles

def number(b, m, x, y, add=None):
    """the metatile of a cell; add: a picture that lies on top"""
    box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
    low, mid = m.low.crop(box), m.mid.crop(box)
    high, ch = None, m.grid[y][x]
    if add is not None:
        mid.alpha_composite(add)
    elif ch in '.o' and y + 1 < m.h and m.grid[y + 1][x] == '#' and y >= 2 and mid.getbbox():
        mid, high = None, mid                            # the top of something that stands one cell below
    if high is None:
        low.alpha_composite(mid); mid = None
    return b.cell(low, mid, high, {'N': MB_NORTH_DOOR, 'S': MB_EXIT, 'o': MB_ICE}.get(ch, 0))


def blocks(b, m):
    return [number(b, m, x, y) | (m.grid[y][x] == '#') << 10 | 3 << 12 for y in range(m.h) for x in range(m.w)]


def full(m):
    return Image.alpha_composite(m.low, m.mid)


def build(folder=None):
    out = {}
    BLACK = Image.new('RGBA', (16, 16), (0, 0, 0, 255))
    pictures = {}

    def finish(b, rooms, name, path, edge=BLACK):
        black = b.cell(edge)
        b.build(SEC + path)
        for i, (n, layout, m, bl) in enumerate(rooms):
            register(n, path, layout, 'gTileset_Building', m.w, m.h, bl, [black | 1 << 10] * 4, name)
            pictures[layout] = full(m)

    def new():
        return Builder('data/tilesets/primary/building')

    def swap(b, m, name, c, shut, y0=None):
        """two cells that a script changes: x, y, metatile with the picture, without it"""
        out[name] = []
        for j in (0, 1):
            x, y = c[0], (c[1] if y0 is None else y0) - 1 + j
            out[name].append([x, y, number(b, m, x, y, shut.crop((0, j * 16, 16, j * 16 + 16))), number(b, m, x, y)])

    b, c = new(), cellar()
    finish(b, [('TmLightCellar', 'LAYOUT_TM_LIGHT_CELLAR', c, blocks(b, c))], 'TmLightCellar', 'tm_light_cellar')
    b, h = new(), hall()
    swap(b, h, 'CellarGate', UP_L, bars(h, 0, 0))
    finish(b, [('TmLightHall', 'LAYOUT_TM_LIGHT_HALL', h, blocks(b, h))], 'TmLightHall', 'tm_light_hall')
    b, e = new(), engine()
    for n, (x, y) in BULBS.items():
        at = dict(Pump=(3, 4), Boiler=(6, 3), Generator=(4, 6))[n]
        for on in (0, 1):
            im = Image.new('RGBA', (16, 16)); im.alpha_composite(bulb(on), at)
            out['%s%d' % (n, on)] = [x, y, number(b, e, x, y, im)]
        im = Image.new('RGBA', (16, 16)); im.alpha_composite(bulb(0), at)
        e.to('mid'); e.paste(im, x * 16, y * 16)
    swap(b, e, 'EngineGate', UP_L, bars(e, 0, 0))
    finish(b, [('TmLightEngine', 'LAYOUT_TM_LIGHT_ENGINE', e, blocks(b, e))], 'TmLightEngine', 'tm_light_engine')
    b, o = new(), oil()
    finish(b, [('TmLightOil', 'LAYOUT_TM_LIGHT_OIL', o, blocks(b, o))], 'TmLightOil', 'tm_light_oil')
    b, g = new(), signal()
    for n, (x, y) in SIGNALS.items():
        cells = []
        for on in (0, 1):
            pic = beacon(SIGNAL[n], on)
            up = b.cell(g.low.crop((x * 16, y * 16 - 16, x * 16 + 16, y * 16)), None, pic.crop((0, 0, 16, 16)), 0)
            cells.append([number(b, g, x, y, pic.crop((0, 16, 16, 32))), up])
        out['Signal' + n] = [x, y] + cells[0] + cells[1]
    swap(b, g, 'SignalGate', UP_L, bars(g, 0, 0))
    bl = blocks(b, g)
    for n, (x, y) in SIGNALS.items():                    # they stand there dark
        d0, u0 = out['Signal' + n][2:4]
        bl[y * W + x], bl[y * W - W + x] = d0 | 1 << 10 | 3 << 12, u0 | 3 << 12
        g.to('mid'); g.paste(beacon(SIGNAL[n], 0), x * 16, y * 16 - 16)
    finish(b, [('TmLightSignal', 'LAYOUT_TM_LIGHT_SIGNAL', g, bl)], 'TmLightSignal', 'tm_light_signal')

    # the home of the keeper and the lenses
    b = Builder('data/tilesets/primary/building')
    r, l = home(), lenses()
    swap(b, r, 'HomeGate', UP_L, bars(r, 0, 0))
    for n, x in FLAGS.items():
        col = dict(White=WHITE, Red=RED, Blue=BLUE, Gold=GOLD)[n]
        out['Flag' + n] = [[x, 1 + j] + [number(b, r, x, 1 + j, flag(col, up).crop((0, j * 16, 16, j * 16 + 16))) for up in (0, 1)] for j in (0, 1)]
        r.to('mid'); r.paste(flag(col, 0), x * 16, 16)
    finish(b, [('TmLightHome', 'LAYOUT_TM_LIGHT_HOME', r, blocks(b, r))], 'TmLightHome', 'tm_light_home')
    b = Builder('data/tilesets/primary/building')
    plain = {(x, y): number(b, l, x, y) for y in range(H) for x in range(W)}
    beams, mirrors = [], []
    for i, (x, y) in enumerate(MIRRORS):
        two = []
        for s in (0, 1):
            pic = mirror(s)
            two += [number(b, l, x, y, pic.crop((0, 8, 16, 24)))]
            up = Image.new('RGBA', (16, 16)); up.alpha_composite(pic.crop((0, 0, 16, 8)), (0, 8))
            box = (x * 16, y * 16 - 16, x * 16 + 16, y * 16)
            lit = l.low.crop(box); lit.alpha_composite(beam(True))
            two += [b.cell(l.low.crop(box), None, up, 0), b.cell(lit, None, up, 0)]
        mirrors.append([x, y] + two)
    for (x, y), n in plain.items():
        if l.grid[y][x] == '.' and (x in {a for a, _ in MIRRORS} or y in {a for _, a in MIRRORS}):
            beams.append([x, y, n, number(b, l, x, y, beam(False)), number(b, l, x, y, beam(True))])
    swap(b, l, 'Shutter', UP_R, shutter())
    out['Mirrors'] = mirrors
    bl = blocks(b, l)
    for x, y, d0, u0, v0, d1, u1, v1 in mirrors:                 # what the editor shows; the game puts the right ones
        bl[y * W + x] = d0 | 1 << 10 | 3 << 12
        l.paste(mirror(0), x * 16, y * 16 - 8)
    finish(b, [('TmLightLenses', 'LAYOUT_TM_LIGHT_LENSES', l, bl)], 'TmLightLenses', 'tm_light_lenses')

    n, d = lamp(False), lamp(True)
    for m, name, path in ((n, 'TmLightLamp', 'tm_light_lamp'), (d, 'TmLightLampDay', 'tm_light_lamp_day')):
        b = Builder('data/tilesets/primary/building')
        sea = Image.new('RGBA', (16, 16)); [sea.putpixel((x, y), open_sea(m is d)(x, y) + (255,)) for x in range(16) for y in range(16)]
        finish(b, [(name, 'LAYOUT_' + path.upper(), m, blocks(b, m))], name, path, sea)

    text = json.dumps(out, indent=1) + '\n'
    path = os.path.join(HERE, 'lighthouse.json')
    if not os.path.exists(path) or open(path).read() != text:
        open(path, 'w').write(text)
    text = '// made by dev_scripts/tourmaline/island/lighthouse_rooms.py\n#define LIGHT_SOURCE_X %d\n#define LIGHT_SOURCE_Y %d\n#define LIGHT_GOAL_X %d\n#define LIGHT_GOAL_Y %d\n\n' % (SOURCE + UP_R)
    text += '// the floor of the lenses: x, y, metatile without light, with light from left to right, with light from below to above\nstatic const u16 sBeamCells[][5] =\n{\n' + ''.join('    {%d, %d, 0x%X, 0x%X, 0x%X},\n' % tuple(v) for v in beams) + '};\n\n'
    text += '// x, y, then for \\\\ and for /: metatile, the one above it, the same with light from below to above\nstatic const u16 sMirrors[][8] =\n{\n' + ''.join('    {%d, %d, 0x%X, 0x%X, 0x%X, 0x%X, 0x%X, 0x%X},\n' % tuple(v) for v in mirrors) + '};\n'
    path = 'src/data/tourmaline_lighthouse.h'
    if not os.path.exists(path) or open(path).read() != text:
        open(path, 'w').write(text)
    if folder:
        for k, im in pictures.items():
            im.convert('RGB').resize((im.width * 2, im.height * 2), 0).save('%s/%s.png' % (folder, k))
        for k, m in (('cellar', c), ('hall', h), ('engine', e), ('oil', o), ('signal', g), ('home', r), ('lenses', l), ('lamp', d)):
            print(k); print('\n'.join('%2d %s' % (y, ''.join(row)) for y, row in enumerate(m.grid)))
    return out


if __name__ == '__main__':
    build(*sys.argv[1:])
