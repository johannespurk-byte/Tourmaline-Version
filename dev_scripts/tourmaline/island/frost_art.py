"""Tourmaline: the FROSTHORN, painted: snow and rock, cliffs, stairs, ice, trees in the snow and everything that stands in FIRNHEIM"""
import math
import random
from PIL import Image
from home_art import LINE, OAK, WALNUT, WHITE, PINK, BLUE, MINT, GOLD, RED, GREY, LILAC, LEAF
from island_art import Pic, house, sign, bench, lamppost, fence
import beach_art as beach
import trial_art

SNOW = [(248, 248, 248), (232, 240, 248), (200, 216, 240), (160, 184, 224)]
ICE = [(224, 248, 248), (176, 224, 248), (128, 192, 232), (88, 144, 200)]
ROCK = [(208, 184, 160), (176, 144, 120), (136, 104, 96), (88, 64, 72)]
COLD = [(184, 192, 216), (144, 152, 184), (104, 112, 152), (64, 72, 112)]         # the rock above the snow line
DIRT = [(224, 200, 160), (208, 176, 136), (184, 152, 112), (152, 120, 88)]
FIR = [(120, 184, 136), (72, 144, 112), (40, 104, 96), (32, 64, 80)]


def noise(seed, n, c, im, colors, size=(1, 2)):
    rnd = random.Random(seed)
    for _ in range(n):
        x, y, w = rnd.randrange(16), rnd.randrange(16), rnd.choice(size)
        for i in range(w):
            im.putpixel(((x + i) % 16, y), colors[rnd.randrange(len(colors))] + (255,))
    return im


def plain(c):
    return Image.new('RGBA', (16, 16), c + (255,))


def snow(k=0):
    """three of them: smooth, with small waves, with glitter"""
    p = Pic(16, 16)
    p.r(0, 0, 16, 16, SNOW[1])
    if k == 1:
        for x, y, w in ((2, 4, 6), (3, 5, 4), (9, 11, 5), (10, 12, 3)):
            p.r(x, y, w, 1, SNOW[2] if y % 2 else SNOW[0])
    elif k == 2:
        for x, y in ((3, 3), (12, 6), (7, 12)):
            p.r(x, y, 1, 1, SNOW[0]); p.r(x - 1, y + 1, 3, 1, SNOW[0]); p.r(x, y + 2, 1, 1, SNOW[2])
    return p.im


def trodden():
    """a path that many boots have pressed down"""
    p = Pic(16, 16)
    p.r(0, 0, 16, 16, SNOW[2])
    for x, y, w in ((1, 2, 3), (9, 1, 4), (5, 6, 3), (12, 8, 3), (2, 10, 4), (8, 13, 3)):
        p.r(x, y, w, 2, SNOW[3]); p.r(x, y + 2, w, 1, SNOW[1])
    return p.im


def gravel():
    p = Pic(16, 16)
    p.r(0, 0, 16, 16, DIRT[1])
    for x, y, w, c in ((2, 3, 3, 2), (10, 1, 2, 0), (6, 8, 2, 2), (13, 10, 2, 2), (1, 12, 2, 0), (9, 13, 3, 2)):
        p.r(x, y, w, 2, DIRT[c]); p.r(x, y + 2, w, 1, DIRT[3] if c == 2 else DIRT[2])
    return p.im


def ice(k=0):
    p = Pic(16, 16)
    p.r(0, 0, 16, 16, ICE[1])
    if k == 0:
        for i in range(6):
            p.r(3 + i, 8 - i, 1, 1, ICE[0]); p.r(5 + i, 9 - i, 1, 1, ICE[0])
        p.r(11, 12, 2, 1, ICE[0]); p.r(13, 11, 1, 1, ICE[0])
    else:
        for x, y in ((2, 2), (3, 3), (4, 3), (5, 4), (6, 5), (6, 6), (7, 7), (9, 7), (10, 6), (11, 6), (8, 9), (8, 10), (9, 11)):
            p.r(x, y, 1, 1, ICE[2]); p.r(x, y + 1, 1, 1, ICE[0])
    return p.im


_CLIFF = {}


def _cliff(cold):
    """64 x 32 pixels of a wall of rock: blocks that lean against each other. It repeats"""
    if cold in _CLIFF:
        return _CLIFF[cold]
    c = COLD if cold else ROCK
    rnd = random.Random(5)
    seeds = [(rnd.randrange(64), 4 + round(y + rnd.uniform(-3, 3))) for y in (2, 11, 20, 28) for _ in range(6 if y % 2 else 7)]
    def own(x, y):
        return min(range(len(seeds)), key=lambda i: min(abs(x - seeds[i][0] + k) for k in (-64, 0, 64)) ** 2 + (1.25 * (y - seeds[i][1])) ** 2)
    grid = [[own(x, y) for x in range(64)] for y in range(33)]
    p = Pic(64, 32)
    for y in range(32):
        for x in range(64):
            g = grid[y][x]
            if grid[y][(x + 1) % 64] != g or grid[y + 1][x] != g:
                k = 3
            elif grid[y - 1][x] != g or grid[y][(x - 1) % 64] != g:
                k = 0
            elif grid[min(32, y + 2)][x] != g or grid[y][(x + 2) % 64] != g:
                k = 2
            else:
                k = 1
            p.r(x, y, 1, 1, c[k])
    for x in range(64):
        if cold:                                         # a lid of snow with a dripping edge
            d = (4, 5, 6, 6, 5, 4, 3, 3, 4, 6, 8, 7, 5, 4, 4, 3)[x % 32 // 2]
            p.r(x, 0, 1, d, SNOW[0]); p.r(x, d, 1, 1, SNOW[3])
        else:
            d = (2, 3, 3, 4, 3, 2, 2, 3)[x % 16 // 2]
            p.r(x, 0, 1, d, LEAF[1]); p.r(x, d, 1, 1, LEAF[3])
        p.r(x, 30, 1, 2, c[3])
    _CLIFF[cold] = p.im
    return p.im


def face(row, left, right, cold, v=0):
    """one cell of a wall of rock. row 0: the upper half, 1: the foot. left, right: where it ends; v: which part of the wall"""
    c = COLD if cold else ROCK
    p = Pic(16, 16)
    p.im.paste(_cliff(cold).crop((v * 16, row * 16, v * 16 + 16, row * 16 + 16)))
    for on, x in ((left, 0), (right, 13)):
        if on:
            p.r(0 if not x else 15, 0, 1, 16, c[3])
            p.r(1 if not x else 13, 5 if not row else 0, 2, 16, c[0 if not x else 2])
            if row == 1:                                          # rounded at the foot
                for i in range(3):
                    p.im.putpixel((i if not x else 15 - i, 15), (0, 0, 0, 0))
                    p.im.putpixel((0 if not x else 15, 15 - i), (0, 0, 0, 0))
    return p.im


def conifer(cold):
    """2 x 3 cells: a fir; the uppermost cell reaches over whatever is behind it"""
    p = Pic(32, 48)
    p.r(14, 40, 5, 6, WALNUT[2]); p.r(14, 40, 2, 6, WALNUT[1])
    f = [(144, 208, 136), (88, 160, 104), (48, 120, 88), (32, 80, 80)] if not cold else FIR
    for top, bottom, w in ((26, 43, 15), (16, 33, 12), (8, 23, 9), (2, 13, 6)):
        for y in range(top, bottom):
            t = (y - top) / (bottom - top)
            n = max(1, round(w * (.25 + .75 * t)))
            for x in range(16 - n, 16 + n):
                u = (x - 16 + n) / (2 * n)
                if y > bottom - 3 and (x + top) % 4 == (0 if y == bottom - 2 else 1):
                    continue                                       # the branches end in points
                k = 1 if u < .45 else 2
                if y >= bottom - 3 or u > .82:
                    k = 3
                elif (x * 3 + y * 5) % 11 == 0:
                    k = max(0, k - 1)
                p.r(x, y, 1, 1, f[k])
                if cold:                                           # snow lies on the left side of every branch
                    e = t * 1.25 + abs(u - .36) * .9 + ((x + top) % 5) * .05
                    if e < .78:
                        p.r(x, y, 1, 1, SNOW[0] if u < .5 else SNOW[1])
                    elif e < .9:
                        p.r(x, y, 1, 1, SNOW[3])
    p.outline((32, 56, 72))
    return p.im


def rim(n, w, e, nw, ne, cold):
    """the edge of a high place where it falls off to the north or to a side (transparent)"""
    c = COLD if cold else ROCK
    p = Pic(16, 16)
    if w:
        p.r(0, 0, 4, 16, c[1]); p.r(0, 0, 1, 16, c[3]); p.r(4, 0, 1, 16, c[3])
        for y in (2, 7, 13):
            p.r(1, y, 2, 3, c[0]); p.r(1, y + 3, 3, 1, c[2])
    if e:
        p.r(12, 0, 4, 16, c[1]); p.r(15, 0, 1, 16, c[3]); p.r(11, 0, 1, 16, c[3])
        for y in (2, 7, 13):
            p.r(12, y, 2, 3, c[0]); p.r(12, y + 3, 3, 1, c[2])
    if n:
        p.r(0, 0, 16, 4, c[1]); p.r(0, 0, 16, 1, c[3]); p.r(0, 4, 16, 1, c[3])
        for x in (1, 6, 11):
            p.r(x, 1, 3, 1, c[0]); p.r(x + 3, 1, 1, 3, c[2])
        if w:
            p.r(0, 1, 1, 15, c[3]); p.im.putpixel((0, 0), (0, 0, 0, 0))
        if e:
            p.r(15, 1, 1, 15, c[3]); p.im.putpixel((15, 0), (0, 0, 0, 0))
    if nw and not (n or w):
        p.r(0, 0, 4, 4, c[1]); p.r(4, 0, 1, 5, c[3]); p.r(0, 4, 5, 1, c[3])
    if ne and not (n or e):
        p.r(12, 0, 4, 4, c[1]); p.r(11, 0, 1, 5, c[3]); p.r(11, 4, 5, 1, c[3])
    return p.im


def stairs(cold, side=None):
    """steps of wood in the rock; side: -1 the left end, 1 the right end"""
    c = COLD if cold else ROCK
    p = Pic(16, 16)
    for y in range(0, 16, 4):
        p.r(0, y, 16, 2, OAK[1]); p.r(0, y, 16, 1, SNOW[0] if cold else OAK[0]); p.r(0, y + 2, 16, 1, OAK[3]); p.r(0, y + 3, 16, 1, c[2])
    for s, x in ((-1, 0), (1, 13)):
        if side == s:
            p.r(x, 0, 3, 16, WALNUT[1]); p.r(x, 0, 1, 16, WALNUT[3] if s < 0 else WALNUT[0]); p.r(x + 2, 0, 1, 16, WALNUT[3])
    return p.im


def frosty(im, amount=1.0, fir=True):
    """a green picture in winter: what was light is snow now, what was dark is a fir"""
    out = im.copy()
    for y in range(im.height):
        for x in range(im.width):
            r, g, b, a = im.getpixel((x, y))
            if a and g > r and g > b - 24 and not (abs(r - g) < 14 and abs(g - b) < 14):
                v = (r + 2 * g + b) / 4
                c = SNOW[0] if v > 170 * amount else SNOW[2] if v > 140 * amount else FIR[1] if v > 112 * amount else FIR[2] if v > 78 * amount else FIR[3]
                out.putpixel((x, y), c + (a,))
    return out


def snowcap(im, depth=5, until=1.0, seed=1):
    """snow on everything that is open to the sky: the uppermost pixels of every column, with a dripping edge"""
    out, w, h = im.copy(), im.width, im.height
    a = im.getchannel('A').load()
    top = []
    for x in range(w):
        top.append(next((y for y in range(h) if a[x, y]), None))
    for x in range(w):
        if top[x] is None or top[x] > h * until:
            continue
        d = depth + (0, 1, 2, 2, 1, 0, 0, 1)[(x + seed) % 8]
        for k in range(d):
            y = top[x] + k
            if y < h and a[x, y]:
                out.putpixel((x, y), (LINE if k == 0 and depth > 3 else SNOW[0] if k < d - 2 else SNOW[1] if k < d - 1 else SNOW[3]) + (255,))
    return out


def chalet(w, roof, box=RED, lights=True, mark=None):
    """a house with a heavy roof of snow and icicles; w cells wide, 5 high, the door in the middle"""
    im = house(w, roof, box)
    p = Pic(w * 16, 80)
    p.im = im
    from PIL import ImageDraw
    p.d = ImageDraw.Draw(p.im)
    W = w * 16
    for y in range(8, 40):                                         # snow on the upper part of the roof
        k = (y - 6) * 2 // 5
        a, b = max(0, 15 - k), W - max(0, 15 - k)
        for x in range(a + 1, b - 1):
            edge = 27 + round(3 * math.sin(x * .42) + 2 * math.sin(x * .17 + 1))
            if y < edge:
                p.r(x, y, 1, 1, SNOW[0] if y < edge - 5 else SNOW[1])
            elif y < edge + 2:
                p.r(x, y, 1, 1, SNOW[3])
    for x in range(1, W - 1):                                      # a cushion on the gutter, icicles below it
        if (x // 5) % 4 != 3:
            p.r(x, 44, 1, 3, SNOW[0]); p.r(x, 46, 1, 1, SNOW[2])
    for x in range(6, W - 6, 9):
        if abs(x - W // 2) > 10:
            p.r(x, 50, 2, 3, ICE[0]); p.r(x, 53, 1, 2 + x % 3, ICE[1])
    if lights:                                                     # coloured lights along the eaves
        for i, x in enumerate(range(3, W - 3, 7)):
            if abs(x - W // 2) > 10:
                p.r(x, 48 + i % 2, 2, 2, (GOLD[1], RED[1], ICE[2], MINT[1])[i % 4])
    if mark:
        mark(p, W // 2)
    p.r(2, 78, W // 2 - 12, 2, SNOW[1]); p.r(W // 2 + 10, 78, W // 2 - 12, 2, SNOW[1])
    return p.im


def _ball(p, cx):
    p.e(cx - 9, 24, 18, 18, LINE); p.e(cx - 8, 25, 16, 16, RED[1]); p.r(cx - 8, 33, 16, 8, WHITE[0])
    p.r(cx - 8, 32, 16, 2, LINE); p.e(cx - 3, 30, 6, 6, LINE); p.e(cx - 2, 31, 4, 4, WHITE[0])
    for x, y in ((cx - 8, 40), (cx - 7, 41), (cx + 7, 40), (cx + 6, 41), (cx - 8, 39), (cx + 7, 39)):
        p.r(x, y, 1, 1, LINE)


def _mart(p, cx):
    p.box(cx - 15, 26, 30, 13, BLUE[2], round=1)
    for i, rows in enumerate(('#...#,##.##,#.#.#,#...#,#...#', '.#.,#.#,###,#.#,#.#', '##.,#.#,##.,#.#,#.#', '###,.#.,.#.,.#.,.#.')):
        for y, r in enumerate(rows.split(',')):
            for x, c in enumerate(r):
                if c == '#':
                    p.r(cx - 12 + (0, 7, 12, 17)[i] + x, 30 + y, 1, 1, WHITE[0])


def center():
    return chalet(5, RED, RED, mark=_ball)


def mart():
    return chalet(5, BLUE, GOLD, mark=_mart)


def bathhouse():
    """7 cells: the hot spring of FIRNHEIM. Steam comes out of its roof"""
    def mark(p, cx):
        for i, x in enumerate((cx - 9, cx - 1, cx + 7)):           # the sign: three clouds of steam over a tub
            for y in range(8):
                p.r(x + round(math.sin(y * .9 + i)), 24 + y, 2, 1, WHITE[0])
        p.box(cx - 13, 33, 26, 8, OAK[1], round=1)
    return chalet(7, LILAC, PINK, mark=mark)


def arena():
    """8 x 6 cells: the GYM of FIRNHEIM, a hall for skating under the northern lights. The door is in the middle, 2 cells wide"""
    p = Pic(128, 96)
    p.r(3, 44, 122, 52, LINE); p.r(4, 44, 120, 51, COLD[1]); p.r(4, 90, 120, 5, COLD[2])
    for x in range(4, 124, 15):
        p.r(x, 50, 1, 40, COLD[2]); p.r(x + 1, 50, 1, 40, COLD[0])
    for y in range(4, 52):                                         # a round roof
        q = math.sqrt(max(0, 1 - ((52 - y) / 48) ** 2))
        a = round(64 - 64 * q)
        p.r(a, y, 128 - 2 * a, 1, LINE)
        if 128 - 2 * a > 4:
            p.r(a + 1, y, 126 - 2 * a, 1, ICE[2] if y > 30 else ICE[1])
    for x in range(8, 124, 14):                                    # its ribs
        for y in range(6, 50):
            q = math.sqrt(max(0, 1 - ((52 - y) / 48) ** 2))
            u = round(64 + (x - 64) * q)
            p.r(u, y, 1, 1, ICE[3])
    for x in range(10, 118):                                       # the northern lights on the roof
        y = 26 + round(5 * math.sin(x * .09) + 2 * math.sin(x * .23))
        for k, c in enumerate((MINT[0], MINT[1], MINT[2], LILAC[2], LILAC[1])):
            p.r(x, y + 2 * k, 1, 2, c)
    for x in range(20, 108):
        e = 9 + round(2 * math.sin(x * .3)) + round(abs(x - 64) / 7)
        for y in range(5, e + 4):
            q = math.sqrt(max(0, 1 - ((52 - y) / 48) ** 2))
            if abs(x - 64) < 62 * q:
                p.r(x, y, 1, 1, SNOW[0] if y < e + 2 else SNOW[2])
    p.r(0, 49, 128, 4, LINE); p.r(1, 50, 126, 2, SNOW[0])
    for x in (16, 96):                                             # high windows
        p.box(x, 58, 16, 24, WHITE[0], round=1); p.r(x + 2, 60, 12, 20, BLUE[3]); p.r(x + 2, 66, 12, 3, MINT[1]); p.r(x + 2, 69, 12, 2, LILAC[1]); p.r(x + 7, 60, 2, 20, WHITE[0])
    p.box(44, 56, 40, 40, COLD[3], round=0); p.r(46, 58, 36, 4, GOLD[1]); p.r(46, 61, 36, 1, GOLD[2])
    p.r(48, 64, 32, 32, LINE); p.r(49, 65, 30, 31, BLUE[3]); p.r(63, 65, 2, 31, LINE)
    for x in (52, 68):
        p.r(x, 69, 8, 14, ICE[1]); p.r(x, 69, 8, 2, ICE[0])
    p.r(61, 80, 1, 5, GOLD[1]); p.r(66, 80, 1, 5, GOLD[1])
    for k, w in enumerate((8, 7, 6, 5, 10, 7, 5, 3, 2)):
        p.r(62 - w // 2 + (4 - k) // 2 + 2, 40 + k, w, 1, GOLD[1] if k % 2 else GOLD[0])
    p.outline(LINE)
    return p.im


def crystal(w=1, c=ICE):
    """1 x 2 (w = 1) or 2 x 2 cells: ice that has grown out of the ground"""
    p = Pic(16 * w, 32)
    spikes = ((3, 12, 6), (8, 2, 6), (12, 16, 4)) if w == 1 else ((2, 14, 7), (8, 4, 9), (17, 0, 9), (24, 12, 7))
    for x, y, n in spikes:
        for j in range(y, 30):
            k = min(n, (j - y) // 2 + 1)
            p.r(x + (n - k) // 2, j, k, 1, c[1]); p.r(x + (n - k) // 2, j, max(1, k // 3), 1, c[0]); p.r(x + (n - k) // 2 + k - max(1, k // 3), j, max(1, k // 3), 1, c[2])
    p.r(1, 28, 16 * w - 2, 3, SNOW[0]); p.r(2, 30, 16 * w - 4, 1, SNOW[2])
    p.outline(c[3])
    return p.im


def boulder(cold):
    """1 x 1"""
    c = COLD if cold else ROCK
    p = Pic(16, 16)
    p.e(1, 3, 14, 12, c[2]); p.e(1, 2, 13, 10, c[1]); p.e(3, 3, 7, 5, c[0]); p.r(6, 9, 5, 1, c[3]); p.r(10, 6, 1, 3, c[3])
    if cold:
        p.e(3, 1, 10, 5, SNOW[0]); p.r(4, 5, 7, 1, SNOW[2])
    p.outline(c[3])
    return p.im


def snowman():
    """1 x 2"""
    p = Pic(16, 32)
    p.e(1, 16, 14, 14, SNOW[1]); p.e(2, 16, 9, 9, SNOW[0]); p.e(3, 6, 10, 11, SNOW[1]); p.e(4, 6, 6, 7, SNOW[0])
    p.r(3, 2, 10, 2, LINE); p.r(5, 0, 6, 5, GREY[3]); p.r(5, 3, 6, 1, RED[1]); p.r(2, 5, 12, 1, LINE)
    p.r(5, 9, 1, 2, LINE); p.r(9, 9, 1, 2, LINE); p.r(7, 11, 4, 1, GOLD[2]); p.r(4, 15, 8, 2, RED[1]); p.r(10, 16, 2, 5, RED[2])
    p.r(7, 20, 1, 1, LINE); p.r(7, 24, 1, 1, LINE)
    p.outline(COLD[2])
    return p.im


def sled():
    """2 x 1"""
    p = Pic(32, 16)
    p.r(3, 5, 25, 2, OAK[1]); p.r(3, 5, 25, 1, OAK[0]); p.r(3, 8, 25, 2, OAK[1]); p.r(3, 9, 25, 1, OAK[3])
    for x in (7, 22):
        p.r(x, 9, 2, 4, WALNUT[2])
    p.r(2, 12, 28, 2, RED[2]); p.r(28, 8, 2, 5, RED[2]); p.r(12, 3, 8, 3, RED[1]); p.r(12, 3, 8, 1, RED[0])
    p.outline(LINE)
    return p.im


def logpile():
    """2 x 1"""
    p = Pic(32, 16)
    for y, xs in ((9, (1, 8, 15, 22)), (4, (4, 11, 18))):
        for x in xs:
            p.e(x, y, 7, 6, WALNUT[2]); p.e(x + 1, y + 1, 5, 4, OAK[1]); p.r(x + 3, y + 2, 1, 1, OAK[3])
    p.r(4, 2, 21, 3, SNOW[0]); p.r(5, 5, 4, 1, SNOW[1]); p.r(14, 5, 6, 1, SNOW[1]); p.r(1, 9, 3, 1, SNOW[0]); p.r(25, 9, 4, 1, SNOW[0])
    p.outline(LINE)
    return p.im


def spring():
    """4 x 3 cells: the hot spring behind the bath house"""
    p = Pic(64, 48)
    p.e(1, 4, 62, 42, COLD[2]); p.e(2, 3, 60, 40, COLD[1]); p.e(6, 7, 52, 32, MINT[3]); p.e(7, 9, 50, 29, MINT[2]); p.e(12, 11, 34, 16, MINT[1])
    for i in range(14):                                            # stones around it
        a = i * math.tau / 14
        x, y = round(28 + 28 * math.cos(a)), round(19 + 18 * math.sin(a))
        p.e(x, y, 9, 8, COLD[2]); p.e(x, y, 8, 6, COLD[0] if i % 2 else COLD[1]); p.r(x + 2, y, 4, 2, SNOW[0])
    for x, y, h in ((18, 12, 9), (31, 8, 11), (42, 14, 9)):
        for k in range(h):
            p.r(x + round(1.6 * math.sin(k * .8)), y + k, 2, 1, WHITE[0])
    p.outline(COLD[3])
    return p.im


def altar():
    """5 x 3 cells: the throne of ice where the totem appears"""
    p = Pic(80, 48)
    p.r(2, 26, 76, 20, ICE[2]); p.r(2, 26, 76, 3, ICE[0]); p.r(2, 42, 76, 4, ICE[3]); p.r(8, 18, 64, 12, ICE[1]); p.r(8, 18, 64, 2, ICE[0])
    for x in range(10, 76, 11):
        p.r(x, 31, 1, 11, ICE[3]); p.r(x + 1, 31, 1, 11, ICE[1])
    for x, y, n in ((9, 6, 8), (20, 0, 9), (51, 0, 9), (63, 6, 8)):
        for j in range(y, 24):
            k = min(n, (j - y) // 2 + 1)
            p.r(x + (n - k) // 2, j, k, 1, ICE[1]); p.r(x + (n - k) // 2, j, max(1, k // 3), 1, ICE[0]); p.r(x + (n + k) // 2 - 1, j, 1, 1, ICE[3])
    p.e(31, 14, 18, 8, ICE[3]); p.e(33, 15, 14, 5, LILAC[2])
    for x, w in ((3, 12), (30, 8), (58, 16)):
        p.r(x, 25, w, 3, SNOW[0])
    p.outline(COLD[3])
    return p.im


def brazier(lit=False):
    """1 x 2 cells: a bowl for the fire on a pillar of ice"""
    p = Pic(16, 32)
    p.r(5, 18, 6, 11, ICE[2]); p.r(5, 18, 2, 11, ICE[0]); p.r(3, 27, 10, 4, ICE[3]); p.r(3, 27, 10, 1, ICE[1])
    p.r(2, 14, 12, 3, COLD[3]); p.r(3, 17, 10, 2, COLD[2]); p.r(2, 14, 12, 1, COLD[0])
    if lit:
        for x, y, w, h, c in ((4, 5, 8, 10, RED[1]), (5, 3, 5, 11, GOLD[2]), (6, 7, 4, 7, GOLD[1]), (7, 10, 2, 4, GOLD[0]), (7, 1, 2, 4, RED[1])):
            p.e(x, y, w, h, c)
    else:
        p.r(4, 12, 8, 2, SNOW[0]); p.r(6, 11, 4, 1, SNOW[0])
    p.outline(LINE)
    return p.im


def tunnel(cold=False):
    """6 x 4 cells: a gate of beams in the rock, the way in is at column 2 and 3"""
    c = COLD if cold else ROCK
    p = Pic(96, 64)
    for x in range(96):                                            # the rock
        t = 8 + round(5 * math.sin(x * .13 + 1) + 3 * math.sin(x * .31)) + max(0, 10 - min(x, 95 - x)) * 2
        p.r(x, t, 1, 64 - t, c[1])
    for x, y, w, h in ((4, 30, 12, 10), (16, 16, 14, 9), (34, 10, 16, 8), (56, 14, 14, 9), (72, 24, 14, 11), (6, 46, 14, 10), (74, 44, 15, 11), (22, 30, 9, 9), (66, 36, 8, 8)):
        p.r(x, y, w, h, c[0]); p.r(x, y + h, w, 2, c[2]); p.r(x + w, y, 1, h + 2, c[3])
    p.r(0, 60, 96, 4, c[2])
    p.r(28, 26, 40, 38, LINE); p.r(33, 32, 30, 32, (40, 32, 56)); p.r(37, 38, 22, 26, (24, 16, 40))
    for x in (29, 63):
        p.r(x, 28, 4, 36, WALNUT[1]); p.r(x, 28, 1, 36, WALNUT[0]); p.r(x + 3, 28, 1, 36, WALNUT[3])
    p.r(26, 25, 44, 6, WALNUT[1]); p.r(26, 25, 44, 1, WALNUT[0]); p.r(26, 30, 44, 1, WALNUT[3])
    p.box(39, 17, 18, 9, OAK[1], round=0); p.r(42, 20, 12, 1, OAK[3]); p.r(42, 22, 9, 1, OAK[3])
    p.e(57, 33, 5, 6, GOLD[1])
    p.outline(c[3])
    return snowcap(p.im, 5) if cold else p.im


def tunnel_mouth():
    """2 x 2 cells: only the gate, for a cliff of the isle that is already there. The same on both sides, that saves tiles"""
    p = Pic(32, 32)
    p.r(3, 6, 26, 26, LINE)
    for x in (2, 27):
        p.r(x, 4, 3, 28, WALNUT[1]); p.r(x + 1, 4, 1, 28, WALNUT[0])
    p.r(0, 1, 32, 5, WALNUT[1]); p.r(0, 1, 32, 1, WALNUT[0]); p.r(0, 5, 32, 1, LINE)
    return p.im


def flagpole(c=RED):
    """1 x 2: prayer flags on a stick, they show the way in the snow"""
    p = Pic(16, 32)
    p.r(7, 2, 2, 28, WALNUT[1]); p.r(8, 2, 1, 28, WALNUT[3]); p.r(3, 28, 10, 3, SNOW[0])
    for y, k in ((3, c), (9, GOLD), (15, BLUE)):
        p.r(9, y, 6, 4, k[1]); p.r(9, y + 4, 5, 1, k[2])
    p.outline(LINE)
    return p.im


def drift():
    """1 x 1: a heap of snow"""
    p = Pic(16, 16)
    p.e(0, 5, 16, 11, SNOW[2]); p.e(1, 4, 13, 9, SNOW[0]); p.e(8, 7, 7, 6, SNOW[1])
    p.outline(SNOW[3])
    return p.im


def hole():
    """1 x 1: a fishing hole in the ice"""
    p = Pic(16, 16)
    p.e(1, 3, 14, 11, ICE[0]); p.e(3, 5, 10, 8, BLUE[3]); p.e(4, 7, 8, 5, BLUE[2])
    return p.im


def machine():
    """3 x 3 cells: the sun catcher of TEAM LICHT: a dish of mirrors on a tripod"""
    p = Pic(48, 48)
    p.r(22, 24, 4, 20, GREY[2]); p.r(22, 24, 1, 20, GREY[0])
    for x in range(14):
        p.r(20 - x, 30 + x, 3, 2, GREY[2]); p.r(25 + x, 30 + x, 3, 2, GREY[3])
    p.e(4, 2, 40, 28, GREY[3]); p.e(6, 3, 36, 24, GOLD[2]); p.e(9, 5, 30, 19, GOLD[1]); p.e(15, 8, 18, 11, GOLD[0]); p.e(20, 11, 8, 5, WHITE[0])
    for x, y in ((12, 7), (34, 7), (12, 20), (34, 20)):
        p.r(x, y, 3, 2, WHITE[0])
    p.box(14, 38, 20, 9, WHITE[1]); p.r(17, 41, 3, 3, RED[1]); p.r(22, 41, 3, 3, GOLD[1]); p.r(27, 41, 3, 3, MINT[1])
    p.outline(LINE)
    return p.im
