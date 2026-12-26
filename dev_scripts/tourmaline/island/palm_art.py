"""Tourmaline: what stands in PALMERA, the village by the sea: huts thatched with palm leaves, the school, the GYM ... (transparent pictures)"""
import math
from home_art import BLUE, GOLD, GREY, LEAF, LINE, MINT, OAK, PINK, RED, WALNUT, WHITE
from island_art import Pic, WALL, door_frame
from grove_rooms import pokeball

STRAW = (GOLD[0], OAK[0], OAK[1], OAK[2])


def thatch(p, x0, x1, top, bottom, cut):
    """a roof of dried palm leaves between two columns; cut: how much narrower it is at the top"""
    for y in range(top, bottom):
        k = max(0, round(cut * (1 - (y - top) / (bottom - top)) ** 1.3))
        a, b = x0 + k, x1 - k
        p.r(a, y, b - a, 1, LINE)
        for x in range(a + 1, b - 1):
            row, j = divmod(y - top, 8)                   # the same every 16 pixels, that saves tiles
            v = (x % 16 * 7 + row % 2 * 5) % 13
            c = STRAW[1] if j < 6 else STRAW[2]
            if v in (0, 6) and j > 1:
                c = STRAW[2] if j < 6 else STRAW[3]
            elif v in (3, 9) and j < 5:
                c = STRAW[0]
            if j == 7 and v % 3:
                c = STRAW[3]
            p.dots([(x, y)], c)
    for x in range(x0, x1, 16):                           # the fringe
        for a, w, h in ((0, 5, 5), (4, 4, 3), (7, 5, 6), (11, 5, 4)):
            p.r(x + a, bottom - 1, w, h + 1, LINE); p.r(x + a + 1, bottom - 1, w - 2, h, STRAW[2]); p.r(x + a + 1, bottom - 1, 1, h, STRAW[1])


def leaf(p, x, y, side):
    """a palm leaf on the ridge"""
    for t in range(16):
        u = t / 15
        h = max(1, round(4 * math.sin(math.pi * (.2 + .75 * u))))
        a, b = round(x + side * 15 * u), round(y - 5 * math.sin(u * 2.2) + 5 * u * u)
        p.r(a, b, 1, h, LEAF[1]); p.r(a, b + h - 1, 1, 1, LEAF[2]); p.r(a, b, 1, 1, LEAF[0])


def shutters(p, x, y, c):
    """an open window without glass, with two coloured shutters"""
    p.r(x - 1, y, 18, 14, LINE); p.r(x + 4, y + 1, 8, 12, BLUE[3]); p.r(x + 4, y + 1, 8, 2, LINE)
    p.r(x + 5, y + 8, 6, 5, LEAF[1]); p.dots([(x + 6, y + 8), (x + 9, y + 9)], RED[1])
    for a in (x, x + 12):
        p.r(a, y + 1, 4, 12, c[1]); p.r(a, y + 1, 4, 1, c[0])
        for j in (3, 6, 9):
            p.r(a, y + 1 + j, 4, 1, c[2])


def hut(w=5, c=BLUE, sign=None):
    """w cells wide, 5 cells high, the door is in the middle; it stands on short posts"""
    W = w * 16
    p = Pic(W, 80)
    d = w // 2
    p.r(5, 40, W - 10, 38, LINE); p.r(6, 40, W - 12, 34, WALL[0])
    for x in range(6, W - 6, 4):                          # bamboo
        p.r(x, 40, 1, 34, WALL[1]); p.r(x + 3, 40, 1, 34, WALL[2])
        p.r(x, 54 + x // 4 % 3 * 6, 4, 1, WALL[2])
    p.r(3, 73, W - 6, 6, LINE); p.r(4, 74, W - 8, 4, WALNUT[1]); p.r(4, 74, W - 8, 1, WALNUT[0])
    for x in (4, W - 9):
        p.r(x, 44, 5, 32, LINE); p.r(x + 1, 44, 3, 31, WALNUT[1]); p.r(x + 1, 44, 1, 31, WALNUT[0])
    for k in range(w):
        if 0 < k < w - 1 and abs(k - d) % 2 == 1:
            shutters(p, k * 16 + (-3 if k < d else 3), 55, c)
    p.im.paste(door_frame(), (d * 16, 48))
    thatch(p, 0, W, 8, 46, 20)
    p.r(19, 5, W - 38, 5, LINE); p.r(20, 6, W - 40, 3, c[1]); p.r(20, 6, W - 40, 1, c[0])
    for s, x in ((-1, 22), (1, W - 23)):
        leaf(p, x, 6, s)
    if sign:
        sign(p, W // 2)
    return p.im


def center():
    def sign(p, x):
        pokeball(p, x, 27, 11)
        p.r(x - 20, 40, 40, 9, LINE); p.r(x - 19, 41, 38, 7, WHITE[0])
        p.r(x - 1, 42, 2, 5, RED[1]); p.r(x - 3, 43, 6, 3, RED[1]); p.r(x - 16, 44, 9, 1, RED[1]); p.r(x + 7, 44, 9, 1, RED[1])
    return hut(5, RED, sign)


def mart():
    def sign(p, x):
        p.box(x - 16, 15, 33, 27, OAK[0], round=2); p.r(x - 14, 38, 29, 2, OAK[1])
        p.r(x - 10, 24, 21, 13, LINE); p.r(x - 9, 25, 19, 11, BLUE[1]); p.r(x - 9, 25, 19, 2, BLUE[0]); p.r(x - 5, 18, 11, 7, LINE); p.r(x - 3, 20, 7, 5, OAK[0])
        pokeball(p, x, 31, 4, BLUE)
    return hut(5, BLUE, sign)


FONT = dict(A='0110100111111001', R='1110100111101001', E='1111111010001111', N='1001110110111001')


def school():
    """7 cells wide; a bell hangs under the roof"""
    def sign(p, x):
        p.box(x - 17, 17, 35, 25, LEAF[3], round=2); p.r(x - 15, 19, 31, 1, LEAF[2])
        p.r(x - 11, 24, 10, 1, WHITE[0]); p.r(x - 11, 28, 14, 1, WHITE[0]); p.r(x - 11, 32, 7, 1, WHITE[0]); p.r(x - 11, 38, 6, 2, WHITE[0]); p.r(x + 5, 38, 4, 2, RED[1])
        p.e(x + 5, 22, 9, 9, GOLD[1]); p.r(x + 7, 25, 5, 3, GOLD[0])
    im = hut(7, MINT, sign)
    p = Pic(*im.size)
    p.im.alpha_composite(im)
    p.r(48 + 2, 60, 12, 3, LINE); p.r(48 + 2, 61, 12, 1, GOLD[1])      # the bar in front of the door: still closed
    return p.im


def arena():
    """8 x 6 cells: the GYM of PALMERA, with shells and waves; the gate is closed"""
    p = Pic(128, 96)
    p.r(2, 36, 124, 59, LINE); p.r(3, 37, 122, 57, WALL[0]); p.r(3, 88, 122, 6, WALL[2])
    for y in range(40, 88, 8):
        p.r(3, y, 122, 1, WALL[1])
        for x in range(8 + y // 8 % 2 * 8, 124, 16):
            p.r(x, y, 1, 8, WALL[1])
    for x in range(3, 125):                               # a painted wave
        y = 78 + round(2 * math.sin(x / 5))
        p.r(x, y, 1, 88 - y, BLUE[1]); p.r(x, y, 1, 1, WHITE[0]); p.r(x, y + 5, 1, 1, BLUE[2])
    for x in (3, 26, 97, 120):
        p.r(x, 37, 5, 58, LINE); p.r(x + 1, 37, 3, 57, WALNUT[1]); p.r(x + 1, 37, 1, 57, WALNUT[0])
        for y in range(44, 92, 10):
            p.r(x + 1, y, 3, 1, WALNUT[2])
    for x in (11, 104):
        p.e(x, 51, 13, 13, LINE); p.e(x + 1, 52, 11, 11, BLUE[1]); p.r(x + 6, 52, 1, 11, WHITE[0]); p.r(x + 1, 57, 11, 1, WHITE[0])
    p.r(46, 54, 36, 41, LINE); p.r(48, 56, 32, 39, BLUE[3])
    for x in (49, 65):
        p.r(x, 57, 14, 38, BLUE[2]); p.r(x, 57, 14, 1, BLUE[0]); p.r(x + 2, 60, 10, 12, BLUE[3]); p.r(x + 2, 76, 10, 14, BLUE[3])
    p.r(60, 72, 8, 10, LINE); p.r(61, 75, 6, 6, GOLD[1]); p.r(62, 73, 4, 2, GOLD[0]); p.r(63, 77, 2, 2, LINE)
    p.r(42, 92, 44, 4, GREY[2]); p.r(42, 92, 44, 1, WHITE[0])
    thatch(p, 0, 128, 4, 36, 16)
    p.r(15, 1, 98, 5, LINE); p.r(16, 2, 96, 3, BLUE[1]); p.r(16, 2, 96, 1, BLUE[0])
    for s, x in ((-1, 18), (1, 109)):
        leaf(p, x, 3, s)
    p.r(38, 14, 52, 26, LINE); p.r(39, 15, 50, 24, WHITE[0]); p.r(39, 36, 50, 3, WHITE[2])
    for i, c in enumerate('ARENA'):
        for k, v in enumerate(FONT[c]):
            if v == '1':
                p.r(42 + i * 9 + k % 4 * 2, 20 + k // 4 * 3, 2, 3, BLUE[3])
    return p.im


def torch():
    """1 x 2 cells: a burning torch of bamboo"""
    p = Pic(16, 32)
    p.r(7, 10, 2, 20, WALNUT[1]); p.r(7, 10, 1, 20, WALNUT[0]); p.r(7, 18, 2, 1, WALNUT[3]); p.r(7, 24, 2, 1, WALNUT[3])
    p.r(5, 8, 6, 5, WALNUT[2]); p.r(5, 8, 6, 1, WALNUT[0]); p.e(5, 1, 6, 8, RED[1]); p.e(6, 3, 4, 6, GOLD[1]); p.r(7, 5, 2, 3, GOLD[0])
    p.outline()
    return p.im


def barrier(w):
    """a road that is still closed: w cells wide, with red and white stripes"""
    p = Pic(w * 16, 16)
    for x in (3, w * 16 - 7):
        p.r(x, 2, 4, 13, WALNUT[1]); p.r(x, 2, 1, 13, WALNUT[0])
    p.r(1, 4, w * 16 - 2, 6, WHITE[0]); p.r(1, 9, w * 16 - 2, 1, WHITE[2])
    for x in range(1, w * 16 - 2):
        for y in range(4, 10):
            if (x + y) // 6 % 2:
                p.dots([(x, y)], RED[1] if y < 9 else RED[2])
    p.outline()
    return p.im


def barrier_east():
    """the same across a road that leads to the side: 1 x 2 cells"""
    p = Pic(16, 32)
    p.r(5, 2, 6, 26, WHITE[0]); p.r(10, 2, 1, 26, WHITE[2])
    for y in range(2, 28):
        for x in range(5, 11):
            if (x + y) // 6 % 2:
                p.dots([(x, y)], RED[1] if x < 10 else RED[2])
    for y in (3, 20):
        p.r(4, y, 3, 11, WALNUT[1]); p.r(4, y, 1, 11, WALNUT[0]); p.r(4, y, 3, 1, WALNUT[0])
    p.outline()
    return p.im


def hammock(c=RED):
    """3 x 1 cells, between two posts"""
    p = Pic(48, 16)
    for x in (2, 43):
        p.r(x, 1, 3, 14, WALNUT[1]); p.r(x, 1, 1, 14, WALNUT[0])
    for x in range(5, 43):
        y = 3 + round(7 * math.sin(math.pi * (x - 5) / 38))
        p.r(x, y, 1, 4, c[1] if x // 4 % 2 else WHITE[0]); p.r(x, y + 3, 1, 1, c[2] if x // 4 % 2 else WHITE[2])
    p.outline()
    return p.im


def canoe():
    """3 x 2 cells"""
    p = Pic(48, 32)
    for i, (y, c) in enumerate(((10, WALNUT[0]), (11, WALNUT[2]))):
        p.e(2, y, 44, 12 - i, c)
    p.e(5, 11, 38, 6, WALNUT[3]); p.r(17, 11, 3, 6, WALNUT[0]); p.r(29, 11, 3, 6, WALNUT[0])
    for x in range(8, 42, 6):
        p.r(x, 19, 3, 2, GOLD[1])
    p.outline()
    return p.im
