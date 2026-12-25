"""Tourmaline: the rooms of the player's house on the island, painted pixel by pixel.
Each room is a set of layers (low: floor and wall, mid: furniture, high: what covers the player)
and a grid with one letter per metatile (see make_island.py for the letters)."""
import math
from PIL import Image, ImageDraw

LINE = (72, 56, 72)
# ramps from light to dark
OAK = [(240, 200, 136), (216, 168, 104), (184, 136, 80), (144, 96, 56)]
WALNUT = [(208, 152, 104), (176, 120, 80), (144, 88, 56), (104, 64, 48)]
WHITE = [(248, 248, 248), (224, 224, 232), (192, 192, 208), (144, 144, 168)]
PINK = [(248, 216, 224), (248, 176, 192), (224, 136, 160), (176, 96, 128)]
BLUE = [(208, 232, 248), (152, 200, 240), (104, 160, 216), (72, 112, 176)]
MINT = [(208, 240, 216), (160, 216, 184), (112, 176, 144), (72, 128, 112)]
GOLD = [(248, 240, 176), (248, 216, 112), (224, 168, 64), (168, 112, 48)]
RED = [(248, 168, 144), (232, 112, 104), (192, 72, 80), (136, 48, 72)]
GREY = [(200, 200, 216), (152, 152, 176), (104, 104, 136), (64, 64, 96)]
LILAC = [(232, 216, 248), (200, 176, 232), (160, 136, 208), (112, 88, 160)]
LEAF = [(176, 232, 120), (112, 192, 80), (64, 144, 72), (40, 96, 64)]


class Room:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.low = Image.new('RGBA', (w * 16, h * 16), (0, 0, 0, 255))
        self.mid = Image.new('RGBA', (w * 16, h * 16))
        self.high = Image.new('RGBA', (w * 16, h * 16))
        self.grid = [['.'] * w for _ in range(h)]
        self.to('mid')

    def to(self, layer):
        self.im = getattr(self, layer)
        self.d = ImageDraw.Draw(self.im)

    def r(self, x, y, w, h, c):
        if w > 0 and h > 0:
            self.d.rectangle((x, y, x + w - 1, y + h - 1), fill=c)

    def box(self, x, y, w, h, c, line=LINE, round=1):
        """an outlined box with corners cut off"""
        self.r(x + round, y, w - 2 * round, h, line)
        self.r(x, y + round, w, h - 2 * round, line)
        self.r(x + 1, y + 1, w - 2, h - 2, c)
        if round > 1:
            self.dots([(x + 1, y + 1), (x + w - 2, y + 1), (x + 1, y + h - 2), (x + w - 2, y + h - 2)], line)

    def dots(self, pts, c):
        self.d.point(pts, fill=c)

    def paste(self, im, x, y):
        self.im.alpha_composite(im, (x, y))

    def solid(self, x, y, w=1, h=1, ch='#'):
        for j in range(y, y + h):
            for i in range(x, x + w):
                self.grid[j][i] = ch


def sprite(path, box):
    src = Image.open(path)
    pal, out = src.getpalette(), Image.new('RGBA', src.size)
    for y in range(src.height):
        for x in range(src.width):
            v = src.getpixel((x, y))
            if v:
                out.putpixel((x, y), tuple(c & 0xF8 for c in pal[v * 3:v * 3 + 3]) + (255,))
    return out.crop(box)


def icon(name):
    out = sprite('graphics/pokemon/%s/icon.png' % name, (0, 0, 32, 32))
    return out.crop(out.getbbox())


def doll(name, size=16):
    return sprite('graphics/object_events/pics/dolls/%s.png' % name, (0, 0, size, size))


# ------------------------------------------------------------------ floor and walls

def shell(m, paper, paper2, pattern, wood=OAK, wall=2):
    """wooden floor, wallpaper with a pattern, skirting board, shadow below the wall"""
    m.to('low')
    W, H = m.w * 16, m.h * 16
    m.r(0, 0, W, H, wood[1])
    for y in range(wall * 16, H, 8):       # planks, 8 pixels high
        row = (y - wall * 16) // 8
        m.r(0, y, W, 1, wood[0])
        m.r(0, y + 7, W, 1, wood[2])
        for x in range(-64 + (row * 24) % 64, W, 64):
            m.r(x, y, 1, 7, wood[2])                     # joint
            m.r(x + 1, y + 1, 1, 6, wood[0])
            m.r(x + 14, y + 3, 9, 1, wood[2])            # grain
            m.r(x + 38, y + 5, 12, 1, wood[0])
    m.r(0, 0, W, wall * 16, paper)
    for y in range(4, wall * 16 - 8):
        for x in range(W):
            if pattern(x, y):
                m.dots([(x, y)], paper2)
    m.r(0, 0, W, 3, WHITE[1])
    m.r(0, 3, W, 1, WHITE[3])
    y = wall * 16
    m.r(0, y - 6, W, 5, WHITE[0])
    m.r(0, y - 7, W, 1, WHITE[3])
    m.r(0, y - 1, W, 1, WHITE[2])
    m.r(0, y, W, 3, wood[3])
    m.r(0, y + 3, W, 1, wood[2])
    m.solid(0, 0, m.w, wall)
    m.to('mid')


def exit_mat(m, x, c, n=2):
    """the way out at the lower edge: a doormat n cells wide"""
    y = (m.h - 1) * 16
    m.to('low')
    m.box(x * 16 + 2, y + 2, n * 16 - 4, 12, c[1], round=2)
    m.r(x * 16 + 5, y + 5, n * 16 - 10, 6, c[0])
    for i in range(n * 16 // 4 - 3):
        m.r(x * 16 + 7 + i * 4, y + 7, 2, 2, c[2])
    m.to('mid')
    m.solid(x, m.h - 1, n, 1, 'S')


def rug(m, x, y, w, h, c, trim, kind='rect'):
    m.to('low')
    if kind == 'round':
        for k, col in ((0, c[3]), (1, trim), (4, c[2]), (6, c[1])):
            m.d.ellipse((x + k, y + k, x + w - 1 - k, y + h - 1 - k), fill=col)
        m.d.ellipse((x + 14, y + 12, x + w - 15, y + h - 13), fill=c[0])
        m.d.ellipse((x + 17, y + 15, x + w - 18, y + h - 16), fill=c[1])
    else:
        m.box(x, y, w, h, c[2], line=c[3], round=2)
        m.r(x + 3, y + 3, w - 6, h - 6, trim)
        m.r(x + 5, y + 5, w - 10, h - 10, c[1])
        for n, j in enumerate(range(y + 10, y + h - 9, 8)):
            for i in range(x + 10 + n % 2 * 4, x + w - 9, 8):
                m.dots([(i, j - 1), (i - 1, j), (i + 1, j), (i, j + 1)], c[0])
        for i in range(x + 2, x + w - 2, 3):             # fringe
            m.r(i, y - 1, 1, 1, trim)
            m.r(i, y + h, 1, 1, trim)
    m.to('mid')


# ------------------------------------------------------------------ on the wall

def window(m, x, y, w, curtain):
    """w pixels wide, 20 high, with curtains and a view of the sea"""
    m.to('low')
    m.box(x, y, w, 20, WHITE[0])
    m.r(x + 2, y + 2, w - 4, 15, BLUE[3])
    m.r(x + 3, y + 3, w - 6, 13, BLUE[1])
    m.r(x + 3, y + 3, w - 6, 5, BLUE[0])
    m.r(x + 3, y + 12, w - 6, 4, BLUE[2])
    for i in range(x + 5, x + w - 6, 7):
        m.r(i, y + 13, 3, 1, WHITE[0])
    m.r(x + w // 2 - 1, y + 2, 2, 15, WHITE[0])
    m.r(x + 6, y + 5, 5, 2, WHITE[0])
    m.r(x + 7, y + 4, 3, 1, WHITE[0])
    for s in (0, 1):
        for k in range(17):
            n = 7 if k < 8 else 7 - (k - 8) // 3
            for i in range(n):
                px = x + 1 + i if s == 0 else x + w - 2 - i
                m.dots([(px, y + 1 + k)], curtain[2] if i % 3 == 2 or i == n - 1 else curtain[1])
    m.r(x - 1, y - 2, w + 2, 1, LINE)
    m.r(x - 1, y - 1, w + 2, 3, curtain[0])
    m.r(x - 1, y + 2, w + 2, 1, curtain[3])
    m.to('mid')


def frame(m, x, y, w, h, paint, fr=GOLD):
    m.to('low')
    m.r(x + 1, y + h, w, 1, WHITE[3])
    m.box(x, y, w, h, fr[2])
    m.r(x + 1, y + 1, w - 2, 1, fr[0])
    m.r(x + 1, y + 1, 1, h - 2, fr[1])
    p = Room(1, 1)
    p.low = Image.new('RGBA', (w - 4, h - 4))
    p.to('low')
    paint(p, w - 4, h - 4)
    m.im.paste(p.low, (x + 2, y + 2))
    m.to('mid')


def pic_mareep(p, w, h):
    p.r(0, 0, w, h, BLUE[1])
    p.r(3, 3, 6, 2, WHITE[0]); p.r(5, 2, 3, 1, WHITE[0]); p.r(w - 8, 5, 6, 2, WHITE[0])
    p.d.ellipse((-6, 11, 22, 40), fill=LEAF[0])
    p.d.ellipse((14, 9, w + 8, 44), fill=LEAF[1])
    mon = icon('mareep')
    p.paste(mon, (w - mon.width) // 2, h - mon.height)
    for i, (x, y) in enumerate(((2, 13), (5, 17), (2, 18), (w - 4, 11), (w - 3, 16), (w - 7, 18))):
        p.dots([(x, y - 1), (x - 1, y), (x + 1, y), (x, y + 1)], (WHITE[0], RED[1])[i % 2])
        p.dots([(x, y)], GOLD[1])


def pic_gastly(p, w, h):
    night, night2, moon = (56, 48, 96), (72, 64, 120), (248, 240, 176)
    p.r(0, 0, w, h, night)
    p.r(0, 11, w, h - 11, night2)
    p.d.ellipse((w - 10, 1, w - 3, 8), fill=moon)
    p.d.ellipse((w - 8, 0, w - 1, 6), fill=night)
    p.dots([(4, 3), (9, 6), (2, 9)], moon)
    p.d.ellipse((-8, 15, w + 8, 40), fill=LEAF[3])
    for x, y in ((1, 11), (w - 9, 11)):                  # graves
        p.r(x + 1, y, 6, 8, GREY[1]); p.r(x, y + 1, 8, 7, GREY[1]); p.r(x + 6, y + 1, 2, 7, GREY[2])
        p.r(x + 3, y + 2, 1, 4, night2); p.r(x + 2, y + 3, 3, 1, night2)
    mon = icon('gastly')
    p.paste(mon, (w - mon.width) // 2, 0)


def pic_pidgey(p, w, h):
    p.r(0, 0, w, h, (248, 200, 152))
    p.r(0, 0, w, 6, (240, 168, 152))
    p.d.ellipse((1, 3, 10, 12), fill=GOLD[0])
    p.r(w - 8, 4, 5, 1, WHITE[0])
    for y in range(14, h):                               # the roof
        k = min(8, (y - 14) * 3)
        p.r(8 - k, y, w - 16 + 2 * k, 1, RED[1])
    p.r(8, 14, w - 16, 1, RED[0])
    for y in range(16, h, 2):
        for x in range((y % 4), w, 5):
            p.r(x, y, 3, 1, RED[2])
    p.r(w - 8, 7, 5, 8, RED[2]); p.r(w - 9, 6, 7, 2, RED[3])
    mon = icon('pidgey')
    p.paste(mon, (w - mon.width) // 2 - 2, max(0, 16 - mon.height))


def clock(m, x, y):
    m.to('low')
    m.d.ellipse((x, y, x + 13, y + 13), fill=LINE)
    m.d.ellipse((x + 1, y + 1, x + 12, y + 12), fill=GOLD[2])
    m.d.ellipse((x + 3, y + 3, x + 10, y + 10), fill=WHITE[0])
    m.r(x + 6, y + 4, 1, 4, LINE)
    m.dots([(x + 5, y + 6), (x + 4, y + 5)], LINE)       # ten o'clock
    m.to('mid')


def wall_door(m, cx, wood=WALNUT):
    """a wooden door in the upper wall, one cell wide"""
    x = cx * 16
    m.to('low')
    m.r(x - 2, 2, 20, 30, LINE)
    m.r(x - 1, 3, 18, 29, WHITE[0])
    m.r(x + 1, 5, 14, 27, LINE)
    m.r(x + 2, 6, 12, 26, wood[1])
    m.r(x + 2, 6, 12, 1, wood[0]); m.r(x + 2, 6, 1, 26, wood[0]); m.r(x + 13, 6, 1, 26, wood[2])
    for yy, hh in ((9, 8), (20, 9)):
        m.r(x + 4, yy, 8, hh, wood[3]); m.r(x + 5, yy + 1, 7, hh - 1, wood[0]); m.r(x + 5, yy + 1, 6, hh - 2, wood[2])
    m.r(x + 11, 18, 2, 2, GOLD[1]); m.r(x + 11, 19, 2, 1, GOLD[2])
    m.to('mid')
    m.solid(cx, 1, 1, 1, 'N')


# ------------------------------------------------------------------ furniture

def plant(m, x, y, pot=RED):
    m.box(x + 3, y + 19, 10, 11, pot[1]); m.r(x + 2, y + 18, 12, 3, LINE); m.r(x + 3, y + 19, 10, 1, pot[0])
    m.r(x + 10, y + 22, 2, 7, pot[2])
    for ax, ay, w, h in ((1, 8, 8, 6), (7, 8, 8, 6), (3, 1, 6, 9), (7, 1, 6, 9), (0, 13, 7, 5), (9, 13, 7, 5), (4, 9, 8, 9)):
        m.d.ellipse((x + ax, y + ay, x + ax + w - 1, y + ay + h - 1), fill=LEAF[3])
    for ax, ay, w, h in ((2, 9, 6, 4), (8, 9, 6, 4), (4, 2, 4, 7), (8, 2, 4, 7), (1, 14, 5, 3), (10, 14, 5, 3), (5, 10, 6, 7)):
        m.d.ellipse((x + ax, y + ay, x + ax + w - 1, y + ay + h - 1), fill=LEAF[2])
    for ax, ay, w in ((3, 9, 4), (9, 9, 4), (5, 3, 2), (9, 3, 2), (2, 14, 3), (11, 14, 3), (6, 11, 3), (5, 5, 2), (9, 6, 2)):
        m.r(x + ax, y + ay, w, 1, LEAF[1])
    m.dots([(x + 5, y + 2), (x + 10, y + 2), (x + 3, y + 8), (x + 12, y + 8), (x + 7, y + 10)], LEAF[0])


def bed(m, x, y, w, h, c, wood=WALNUT, pillows=1, spots='star'):
    m.box(x, y, w, 14, wood[1], round=2); m.r(x + 2, y + 1, w - 4, 2, wood[0]); m.r(x + 2, y + 10, w - 4, 3, wood[2])
    m.box(x + 1, y + 10, w - 2, h - 12, WHITE[0])
    pw = (w - 6 - (pillows - 1) * 2) // pillows
    for i in range(pillows):
        px = x + 3 + i * (pw + 2)
        m.box(px, y + 9, pw, 11, WHITE[0], line=WHITE[3], round=2); m.r(px + 2, y + 16, pw - 4, 2, WHITE[1])
    m.r(x + 2, y + 22, w - 4, h - 26, c[1])
    m.r(x + 2, y + 21, w - 4, 1, c[3]); m.r(x + 2, y + 22, w - 4, 4, c[0]); m.r(x + 2, y + 26, w - 4, 1, c[2])
    m.r(x + w - 5, y + 27, 3, h - 31, c[2]); m.r(x + 2, y + h - 6, w - 4, 2, c[2])
    for n, j in enumerate(range(y + 31, y + h - 8, 7)):
        for i in range(x + 7 + n % 2 * 4, x + w - 7, 9):
            if spots == 'star':
                m.dots([(i, j - 1), (i - 1, j), (i, j), (i + 1, j), (i, j + 1)], GOLD[0])
            else:
                m.dots([(i - 1, j - 1), (i + 1, j - 1), (i - 1, j), (i, j), (i + 1, j), (i, j + 1)], WHITE[0])
    m.box(x, y + h - 6, w, 6, wood[1]); m.r(x + 1, y + h - 5, w - 2, 1, wood[0]); m.r(x + 1, y + h - 2, w - 2, 1, wood[2])


BOOKS = [RED, BLUE, MINT, GOLD]


def shelf(m, x, y, w, rows=3, wood=WALNUT, seed=0):
    m.box(x, y, w, 5 + rows * 11, wood[1]); m.r(x + 1, y + 1, w - 2, 2, wood[0])
    for r in range(rows):
        yy = y + 4 + r * 11
        m.r(x + 2, yy, w - 4, 9, wood[3])
        i, k = x + 3, seed + r * 5
        while i < x + w - 4:
            bw, bh = 2 + (k * 7) % 2, 6 + (k * 5) % 3
            c = BOOKS[(k * 3 + k // 4) % 4]
            if (k * 11) % 9 != 4:
                bw = min(bw, x + w - 3 - i)
                m.r(i, yy + 9 - bh, bw, bh, c[1]); m.r(i, yy + 9 - bh, 1, bh, c[0])
            i += bw; k += 1
        m.r(x + 1, yy + 9, w - 2, 1, wood[0]); m.r(x + 1, yy + 10, w - 2, 1, wood[2])


def drawers(m, x, y, w, h, top=5, cols=2, rows=2, wood=WALNUT):
    m.box(x, y, w, h, wood[1]); m.r(x + 1, y + 1, w - 2, top, wood[0]); m.r(x + 1, y + top + 1, w - 2, 1, wood[3])
    cw, rh = (w - 3) // cols, (h - top - 3) // rows
    for r in range(rows):
        for c in range(cols):
            a, b = x + 2 + c * cw, y + top + 3 + r * rh
            m.r(a, b, cw - 1, rh - 1, wood[2]); m.r(a, b, cw - 2, 1, wood[0]); m.r(a + 1, b + 1, cw - 3, rh - 3, wood[1])
            m.r(a + cw // 2 - 1, b + rh // 2 - 1, 2, 2, GOLD[1])


def tv(m, x, y, w=28, h=20):
    m.box(x, y, w, h, GREY[3], round=2)
    m.r(x + 2, y + 2, w - 4, h - 5, BLUE[3]); m.r(x + 3, y + 3, w - 6, h - 7, BLUE[2])
    for k in range(5):
        m.r(x + 5 + k, y + h - 6 - k * 2, 3, 2, BLUE[1])
    m.r(x + 3, y + 3, w - 8, 1, BLUE[0]); m.dots([(x + w - 4, y + h - 2)], RED[1])
    m.r(x + w // 2 - 4, y + h, 8, 2, LINE)


def console(m, x, y):
    m.box(x, y, 14, 7, WHITE[1]); m.r(x + 1, y + 1, 12, 2, WHITE[0]); m.r(x + 3, y + 4, 5, 1, GREY[3]); m.dots([(x + 11, y + 4)], LEAF[1])


def gamepad(m, x, y):
    m.r(x + 1, y, 8, 5, LINE); m.r(x, y + 1, 10, 4, LINE); m.r(x + 1, y + 1, 8, 3, GREY[0]); m.dots([(x + 3, y + 2)], LINE)
    m.dots([(x + 7, y + 1)], RED[1]); m.dots([(x + 6, y + 2)], BLUE[2])


def desk(m, x, y, w, wood=OAK):
    m.box(x, y, w, 9, wood[0]); m.r(x + 1, y + 7, w - 2, 1, wood[1])
    m.box(x + 1, y + 8, w - 2, 16, wood[1], round=0); m.r(x + 13, y + 9, w - 26, 14, wood[3])
    for yy in (10, 16):
        for a in (3, w - 12):
            m.r(x + a, y + yy, 9, 5, wood[2]); m.r(x + a, y + yy, 8, 4, wood[0]); m.r(x + a + 3, y + yy + 1, 3, 2, wood[3])


def computer(m, x, y):
    m.box(x, y, 20, 15, WHITE[1], round=2); m.r(x + 2, y + 2, 16, 10, GREY[3]); m.r(x + 3, y + 3, 14, 8, BLUE[2])
    m.r(x + 4, y + 4, 8, 1, WHITE[0]); m.r(x + 4, y + 6, 10, 1, BLUE[0]); m.r(x + 4, y + 8, 6, 1, WHITE[0])
    m.r(x + 7, y + 15, 6, 2, LINE); m.box(x + 1, y + 17, 18, 5, WHITE[0]); m.r(x + 3, y + 19, 14, 1, WHITE[3])


def stool(m, x, y, c=PINK):
    m.r(x + 3, y + 8, 2, 6, LINE); m.r(x + 11, y + 8, 2, 6, LINE)
    m.box(x + 1, y + 2, 14, 9, c[1], round=2); m.r(x + 3, y + 3, 10, 3, c[0]); m.r(x + 2, y + 8, 12, 2, c[2])


def chair(m, x, y, side, c=MINT, wood=WALNUT):
    """seen from the side; side = 'L': stands left of the table, its back is on the left"""
    f = (lambda a, w: x + a) if side == 'L' else (lambda a, w: x + 16 - a - w)
    m.r(f(1, 4), y - 6, 4, 20, LINE); m.r(f(2, 2), y - 5, 2, 18, wood[1]); m.r(f(2, 1), y - 5, 1, 18, wood[0])
    m.r(f(4, 11), y + 5, 11, 7, LINE); m.r(f(4, 10), y + 6, 10, 3, c[1]); m.r(f(5, 7), y + 6, 7, 1, c[0]); m.r(f(4, 10), y + 9, 10, 2, c[2])
    m.r(f(12, 3), y + 11, 3, 4, LINE); m.r(f(13, 1), y + 11, 1, 3, wood[1])


def table(m, x, y, w, h, cloth=PINK, wood=WALNUT):
    for a in (3, w - 8):
        m.r(x + a, y + h - 7, 5, 9, LINE); m.r(x + a + 1, y + h - 6, 3, 7, wood[2])
    m.box(x, y, w, h - 3, wood[1], round=2); m.r(x + 2, y + 1, w - 4, 1, wood[0]); m.r(x + 1, y + h - 7, w - 2, 3, wood[3])
    m.r(x + 5, y + 2, w - 10, h - 9, WHITE[2]); m.r(x + 6, y + 2, w - 12, h - 10, WHITE[0])
    for j in range(y + 2, y + h - 8):
        for i in range(x + 6, x + w - 6):
            a, b = (i - x) // 4 % 2, (j - y) // 4 % 2
            if a + b:
                m.dots([(i, j)], cloth[1] if a and b else cloth[0])


def mug(m, x, y, c):
    m.r(x, y, 5, 5, LINE); m.r(x + 1, y + 1, 3, 3, c[1]); m.r(x + 1, y, 3, 1, WALNUT[3]); m.r(x + 5, y + 1, 1, 2, LINE)


def plate(m, x, y, food):
    m.d.ellipse((x, y, x + 10, y + 7), fill=WHITE[3]); m.d.ellipse((x, y, x + 10, y + 6), fill=WHITE[0])
    if food == 'egg':
        m.r(x + 3, y + 2, 5, 3, WHITE[1]); m.r(x + 5, y + 2, 2, 2, GOLD[1])
    else:
        m.r(x + 3, y + 1, 5, 4, GOLD[2]); m.r(x + 3, y + 1, 5, 2, GOLD[1]); m.dots([(x + 5, y + 1)], RED[1])


def flowers(m, x, y):
    m.r(x + 2, y + 7, 6, 7, LINE); m.r(x + 3, y + 8, 4, 5, BLUE[1]); m.r(x + 3, y + 8, 1, 5, BLUE[0])
    m.r(x + 2, y + 5, 6, 3, LEAF[2])
    for a, b, c in ((1, 2, PINK), (5, 0, GOLD), (8, 3, PINK), (4, 4, GOLD)):
        m.r(x + a - 1, y + b, 3, 1, c[1]); m.r(x + a, y + b - 1, 1, 3, c[1]); m.dots([(x + a, y + b)], WHITE[0])


def counter(m, x, y, w, wood=MINT):
    """a kitchen unit against the wall (y = top of the worktop)"""
    m.box(x, y, w, 9, WHITE[0], round=0); m.r(x + 1, y + 6, w - 2, 2, WHITE[2])
    m.box(x, y + 8, w, 16, wood[1], round=0)
    n = max(1, w // 16)
    for i in range(n):
        a, cw = x + 2 + i * (w - 3) // n, (w - 3) // n - 1
        m.r(a, y + 10, cw, 12, wood[2]); m.r(a, y + 10, cw - 1, 11, wood[0]); m.r(a + 1, y + 11, cw - 2, 10, wood[1])
        m.r(a + (cw - 3 if i % 2 == 0 else 1), y + 14, 1, 4, WHITE[0])
    m.r(x + 1, y + 23, w - 2, 1, wood[3])


def sink(m, x, y):
    m.r(x + 1, y + 1, 14, 6, WHITE[3]); m.r(x + 2, y + 2, 12, 4, BLUE[0]); m.r(x + 2, y + 2, 12, 1, WHITE[2])
    m.r(x + 7, y - 5, 2, 7, LINE); m.r(x + 7, y - 6, 5, 2, LINE); m.r(x + 8, y - 5, 1, 5, WHITE[1]); m.r(x + 11, y - 4, 1, 2, LINE)


def stove(m, x, y):
    m.box(x, y, 16, 9, GREY[2], round=0)
    m.d.ellipse((x + 2, y + 1, x + 7, y + 6), fill=GREY[3]); m.d.ellipse((x + 9, y + 1, x + 14, y + 6), fill=GREY[3])
    m.box(x, y + 8, 16, 16, WHITE[1], round=0); m.r(x + 2, y + 10, 12, 2, WHITE[2])
    m.dots([(x + 4, y + 10), (x + 7, y + 10), (x + 10, y + 10)], RED[1])
    m.r(x + 3, y + 14, 10, 7, LINE); m.r(x + 4, y + 15, 8, 5, GREY[3]); m.r(x + 5, y + 16, 3, 1, GREY[1])


def pot(m, x, y, c=RED):
    m.r(x, y + 1, 12, 2, LINE); m.r(x + 1, y, 10, 8, LINE); m.r(x + 2, y + 3, 8, 4, c[1]); m.r(x + 2, y + 3, 2, 4, c[0])
    m.r(x + 2, y + 1, 8, 1, c[0]); m.r(x + 5, y - 1, 2, 1, LINE)


def fridge(m, x, y):
    m.box(x, y, 20, 42, WHITE[0], round=2); m.r(x + 16, y + 2, 3, 38, WHITE[2]); m.r(x + 1, y + 14, 18, 1, WHITE[3]); m.r(x + 1, y + 39, 18, 2, WHITE[3])
    m.r(x + 3, y + 7, 1, 5, GREY[2]); m.r(x + 3, y + 18, 1, 8, GREY[2])
    m.r(x + 8, y + 4, 4, 4, GOLD[1]); m.r(x + 9, y + 19, 5, 6, BLUE[1]); m.r(x + 10, y + 20, 3, 3, WHITE[0]); m.dots([(x + 11, y + 18)], RED[1])


def cabinet(m, x, y, w, wood=MINT):
    m.box(x, y, w, 15, wood[1]); m.r(x + 1, y + 1, w - 2, 1, wood[0]); m.r(x + 1, y + 13, w - 2, 1, wood[3])
    n = w // 16
    for i in range(n):
        a, cw = x + 2 + i * (w - 3) // n, (w - 3) // n - 1
        m.r(a, y + 3, cw, 9, wood[2]); m.r(a + 1, y + 4, cw - 2, 7, wood[0]); m.r(a + (cw - 3 if i % 2 == 0 else 2), y + 8, 1, 2, WHITE[0])


def sofa(m, x, y, w, c=BLUE):
    """from the front, 28 high"""
    m.box(x + 3, y, w - 6, 16, c[1], round=2); m.r(x + 5, y + 1, w - 10, 3, c[0])
    for a in (0, w - 8):
        m.box(x + a, y + 7, 8, 19, c[1], round=2); m.r(x + a + 2, y + 8, 4, 3, c[0])
    m.r(x + 8, y + 14, w - 16, 11, LINE); m.r(x + 8, y + 15, w - 16, 5, c[0]); m.r(x + 8, y + 20, w - 16, 4, c[2]); m.r(x + w // 2, y + 5, 1, 15, c[2])
    m.r(x + 3, y + 26, 3, 2, LINE); m.r(x + w - 6, y + 26, 3, 2, LINE)


def cushion(m, x, y, c):
    m.box(x, y, 10, 9, c[1], line=c[3], round=2); m.r(x + 2, y + 1, 5, 2, c[0])


def wardrobe(m, x, y, wood=WALNUT):
    m.box(x, y, 32, 38, wood[1], round=2); m.r(x + 2, y + 1, 28, 3, wood[0]); m.r(x + 1, y + 4, 30, 1, wood[3])
    for a in (3, 17):
        m.r(x + a, y + 7, 12, 27, wood[2]); m.r(x + a, y + 7, 11, 26, wood[0]); m.r(x + a + 1, y + 8, 10, 25, wood[1])
        m.r(x + a + 2, y + 10, 8, 9, wood[2]); m.r(x + a + 2, y + 22, 8, 9, wood[2])
    m.r(x + 13, y + 19, 2, 4, GOLD[1]); m.r(x + 17, y + 19, 2, 4, GOLD[1]); m.r(x + 2, y + 35, 28, 2, wood[3])


def vanity(m, x, y, wood=WALNUT):
    m.d.ellipse((x + 6, y, x + 25, y + 21), fill=LINE); m.d.ellipse((x + 7, y + 1, x + 24, y + 20), fill=GOLD[1])
    m.d.ellipse((x + 9, y + 3, x + 22, y + 18), fill=BLUE[1])
    for k in range(5):
        m.r(x + 12 + k, y + 13 - k * 2, 3, 2, BLUE[0])
    drawers(m, x, y + 17, 32, 18, top=6, cols=2, rows=1, wood=wood)
    m.r(x + 4, y + 15, 3, 6, PINK[2]); m.r(x + 4, y + 14, 3, 1, GOLD[1]); m.r(x + 26, y + 16, 4, 4, PINK[1]); m.r(x + 27, y + 14, 2, 2, GOLD[1])


def lamp(m, x, y, c=GOLD):
    m.r(x + 3, y + 9, 4, 6, LINE); m.r(x + 4, y + 9, 2, 5, WALNUT[0]); m.r(x + 1, y + 14, 8, 2, LINE)
    m.r(x + 2, y - 1, 6, 1, LINE)
    for k in range(9):
        w = 6 + k // 2
        m.r(x + 5 - w // 2 - 1, y + k, w + 2, 1, LINE); m.r(x + 5 - w // 2, y + k, w, 1, c[1]); m.r(x + 5 - w // 2, y + k, 2, 1, c[0])


def garland(m, x0, x1, y):
    """little lamps on a string along the wall"""
    m.to('low')
    for x in range(x0, x1):
        k = (x - x0) % 24
        yy = y + round(3 * math.sin(k / 24 * math.pi))
        m.dots([(x, yy)], GREY[2])
        if k in (4, 12, 20):
            c = (PINK, GOLD, BLUE)[(x - x0) // 8 % 3]
            m.r(x - 1, yy + 1, 3, 3, c[1]); m.dots([(x, yy + 2)], WHITE[0])
    m.to('mid')


# ------------------------------------------------------------------ the rooms

def kids_room():
    m = Room(12, 10)
    shell(m, (176, 216, 232), (216, 240, 248),
          lambda x, y: (x % 24, y % 16) in ((6, 6), (5, 7), (6, 7), (7, 7), (6, 8)) or ((x + 12) % 24, (y + 8) % 16) == (6, 7))
    garland(m, 4, 188, 5)
    window(m, 80, 8, 36, PINK)
    rug(m, 52, 66, 92, 62, LILAC, WHITE[0], 'round')
    bed(m, 10, 38, 28, 42, BLUE); m.solid(0, 2, 3, 3)
    blanket = m.mid.crop((12, 59, 36, 78))               # covers the player who sleeps at cell 1, 3
    m.high.paste(blanket, (12, 59)); m.mid.paste((0, 0, 0, 0), (12, 59, 36, 78))
    drawers(m, 40, 26, 16, 22, top=5, cols=1, rows=2); lamp(m, 43, 14); m.solid(3, 2)
    desk(m, 130, 26, 44); computer(m, 142, 9); m.r(134, 27, 5, 4, RED[1]); m.r(134, 27, 5, 1, WHITE[0]); m.solid(8, 2, 3, 1)
    m.grid[2][9] = 'P'
    stool(m, 144, 50)
    shelf(m, 176, 60, 16, 4, seed=3); m.paste(doll('togepi_doll'), 176, 46); m.solid(11, 3, 1, 4)
    drawers(m, 4, 118, 40, 18, top=6, cols=2, rows=1, wood=OAK); tv(m, 10, 100); m.solid(0, 7, 3, 2)
    m.paste(doll('big_snorlax_doll', 32), 158, 114); m.solid(10, 7, 2, 2)
    m.paste(doll('pikachu_doll'), 48, 64); m.solid(3, 4)
    m.paste(doll('swablu_doll'), 144, 128); m.solid(9, 8)
    exit_mat(m, 5, RED)
    return m


def hallway():
    m = Room(18, 7)
    shell(m, (248, 232, 200), (240, 216, 176), lambda x, y: x % 8 in (0, 1))
    rug(m, 24, 50, 240, 30, RED, GOLD[1])
    wall_door(m, 2); wall_door(m, 15)
    for x, p in ((64, pic_mareep), (128, pic_gastly), (192, pic_pidgey)):
        frame(m, x, 1, 32, 24, p)
    plant(m, 0, 30, BLUE); m.solid(0, 2, 1, 2)
    plant(m, 272, 30, BLUE); m.solid(17, 2, 1, 2)
    drawers(m, 0, 92, 30, 18, top=6, cols=2, rows=1, wood=OAK); flowers(m, 8, 81); m.solid(0, 5, 2, 2)
    m.box(262, 92, 24, 18, WALNUT[1]); m.r(264, 94, 20, 6, WALNUT[3]); m.r(263, 101, 22, 1, WALNUT[0]); m.r(264, 103, 20, 5, WALNUT[3])
    for x, y, c in ((265, 96, RED), (274, 96, BLUE), (265, 104, GOLD), (274, 104, MINT)):   # shoes
        m.r(x, y, 7, 4, c[1]); m.r(x, y, 3, 2, c[0])
    m.solid(16, 5, 2, 2)
    exit_mat(m, 8, MINT)
    return m


def living_room():
    m = Room(17, 12)
    shell(m, (248, 240, 200), (248, 208, 152),
          lambda x, y: (x % 16, y % 12) in ((4, 5), (3, 6), (5, 6), (4, 7), (12, 11), (11, 0), (13, 0), (12, 1)))
    wall_door(m, 8)
    # the kitchen
    cabinet(m, 32, 5, 32); window(m, 72, 6, 32, MINT)
    fridge(m, 2, 7)
    counter(m, 24, 26, 24); counter(m, 64, 26, 48); stove(m, 48, 26); sink(m, 80, 26); pot(m, 50, 19)
    m.r(100, 23, 8, 7, LINE); m.r(101, 24, 6, 5, RED[1]); m.r(101, 24, 2, 5, RED[0])
    m.r(28, 22, 5, 9, LINE); m.r(29, 23, 3, 7, LEAF[1]); m.r(35, 24, 5, 7, LINE); m.r(36, 25, 3, 5, GOLD[1])
    m.solid(0, 2, 7, 2); m.solid(3, 3, 4, 1, '.'); m.solid(1, 3, 2, 1, '.')
    # breakfast table
    rug(m, 34, 78, 108, 62, GOLD, WHITE[0])
    table(m, 64, 86, 48, 40); flowers(m, 83, 88); plate(m, 69, 92, 'egg'); plate(m, 96, 92, 'cake'); mug(m, 72, 103, BLUE); mug(m, 99, 103, RED)
    m.solid(4, 5, 3, 3)
    chair(m, 48, 98, 'L'); chair(m, 112, 98, 'R')
    # sofa corner
    rug(m, 182, 66, 84, 76, BLUE, WHITE[0])
    shelf(m, 154, 10, 32, 3, seed=1); m.solid(9, 2, 3, 1)
    drawers(m, 194, 28, 56, 20, top=7, cols=3, rows=1, wood=OAK); tv(m, 204, 9, 36, 22); m.solid(12, 2, 4, 1)
    plant(m, 256, 18, RED); m.solid(16, 2)
    clock(m, 112, 7)
    m.box(200, 86, 48, 20, OAK[1], round=2); m.r(202, 87, 44, 10, OAK[0]); m.r(201, 101, 46, 3, OAK[3])
    mug(m, 208, 89, MINT); m.r(226, 89, 12, 6, WHITE[0]); m.r(228, 90, 8, 1, WHITE[3]); m.r(228, 92, 6, 1, WHITE[3])
    m.solid(12, 5, 4, 2)
    sofa(m, 192, 116, 64, PINK); cushion(m, 202, 120, GOLD); cushion(m, 236, 120, BLUE); m.solid(12, 7, 4, 2)
    plant(m, 0, 160, BLUE); m.solid(0, 10, 1, 2)
    plant(m, 256, 160, BLUE); m.solid(16, 10, 1, 2)
    exit_mat(m, 7, RED)
    return m


def parents_room():
    m = Room(14, 10)
    hearts = ((0, 0), (2, 0), (0, 1), (1, 1), (2, 1), (1, 2))
    shell(m, (240, 208, 208), (248, 232, 224),
          lambda x, y: (x % 16 - 4, y % 14 - 5) in hearts or ((x + 8) % 16 - 4, (y + 7) % 14 - 5) in hearts)
    window(m, 22, 7, 36, GOLD); window(m, 104, 7, 36, GOLD)
    rug(m, 58, 62, 72, 42, PINK, WHITE[0])
    bed(m, 68, 24, 52, 54, RED, pillows=2, spots='heart'); m.solid(4, 2, 4, 2); m.solid(4, 4, 4, 1)
    for x in (50, 122):
        drawers(m, x, 28, 16, 20, top=5, cols=1, rows=2); lamp(m, x + 3, 17, PINK)
    m.solid(3, 2); m.solid(8, 2)
    wardrobe(m, 156, 8); vanity(m, 190, 12); m.solid(9, 2, 5, 1)
    plant(m, 2, 18, BLUE); m.solid(0, 2)
    # television with the game console
    rug(m, 144, 94, 76, 52, BLUE, WHITE[0])
    drawers(m, 152, 78, 60, 18, top=8, cols=3, rows=1, wood=OAK); tv(m, 158, 58, 34, 22); console(m, 195, 76); m.solid(9, 4, 5, 2)
    gamepad(m, 172, 112); cushion(m, 162, 124, PINK); cushion(m, 192, 124, GOLD)
    shelf(m, 0, 88, 30, 3, seed=6); m.paste(doll('marill_doll'), 8, 74); m.solid(0, 5, 2, 3)
    exit_mat(m, 6, RED)
    return m


def lab_room():
    """the laboratory of PROF. ZEDER: books, machines, a map of the stars and the table with the three POKe BALLS. Nobody may
       stand in the way of the scene: rows 3 to 10 of columns 3 to 9 stay free (except for the table)"""
    m = Room(13, 11)
    tiles = [(240, 240, 248), (224, 232, 240), (200, 208, 224), (152, 160, 184)]
    shell(m, (200, 232, 224), (216, 240, 232), lambda x, y: x % 16 in (0, 1), wood=tiles)
    m.to('low')
    for y in range(32, m.h * 16, 16):                    # big tiles, light and dark
        for x in range(0, m.w * 16, 16):
            m.r(x, y, 16, 16, tiles[1] if (x + y) // 16 % 2 else (232, 240, 240)); m.r(x, y, 16, 1, tiles[0]); m.r(x, y + 15, 16, 1, tiles[2]); m.r(x + 15, y, 1, 16, tiles[2])
    m.r(0, 32, m.w * 16, 3, tiles[3]); m.r(0, 21, m.w * 16, 5, WALNUT[1]); m.r(0, 21, m.w * 16, 1, WALNUT[0])          # a wooden rail
    m.d.ellipse((50, 78, 157, 149), fill=MINT[3]); m.d.ellipse((52, 80, 155, 147), fill=WHITE[0]); m.d.ellipse((55, 83, 152, 144), fill=MINT[2]); m.d.ellipse((58, 86, 149, 141), fill=MINT[1])
    m.d.ellipse((76, 90, 131, 137), fill=MINT[0])        # the carpet with the cedar
    for y, n in ((95, 2), (98, 5), (101, 8), (104, 5), (107, 9), (110, 13), (113, 8), (116, 13), (119, 17)):
        m.r(104 - n, y, 2 * n, 3, MINT[2])
    m.r(102, 122, 4, 8, WALNUT[1])
    m.to('mid')
    window(m, 92, 5, 24, MINT)
    frame(m, 60, 2, 28, 22, pic_isle); frame(m, 120, 2, 28, 22, pic_cedar)
    garland(m, 50, 158, 1)
    shelf(m, 0, 3, 48, 4, seed=2); m.solid(0, 2, 3, 1)
    m.box(158, 3, 50, 45, GREY[1], round=2); m.r(160, 5, 46, 3, GREY[0]); m.r(159, 44, 48, 3, GREY[2])       # the big machine with a map of the night sky
    m.r(162, 10, 28, 20, LINE); m.r(163, 11, 26, 18, BLUE[3])
    for x, y in ((166, 14), (171, 18), (177, 15), (182, 20), (185, 25), (168, 25), (175, 23)):
        m.r(x, y, 2, 2, WHITE[0])
    for x, y in ((169, 16), (174, 17), (180, 18), (184, 23)):
        m.r(x, y, 2, 1, BLUE[1])
    m.d.ellipse((179, 11, 187, 17), fill=GOLD[1])
    for i in range(12):
        m.r(193 + i % 3 * 4, 11 + i // 3 * 5, 3, 3, (RED, GOLD, LEAF, BLUE)[(i * 5 + i // 3) % 4][1])
    m.r(162, 33, 42, 8, GREY[3])
    for x in range(164, 202, 4):
        m.r(x, 35, 2, 4, LEAF[1] if x % 3 else GOLD[1])
    m.solid(10, 2, 3, 1)
    # the table: every ball lies on a cushion of its own colour
    m.box(64, 58, 80, 19, WHITE[1], round=2); m.r(66, 59, 76, 10, WHITE[0]); m.r(65, 71, 78, 2, MINT[1]); m.r(65, 73, 78, 3, MINT[2])
    for x in (68, 136):
        m.r(x, 76, 4, 4, LINE)
    for x, c in ((80, LEAF), (96, RED), (112, BLUE)):
        m.box(x + 1, 66, 14, 9, c[1], line=c[3], round=2); m.r(x + 3, 67, 9, 1, c[0]); m.r(x + 3, 72, 10, 1, c[2])
    m.solid(4, 4, 5, 1)
    m.box(0, 82, 48, 44, WHITE[1], round=2); m.r(3, 85, 42, 30, LINE); m.r(4, 86, 40, 28, BLUE[0])   # a little forest behind glass
    m.r(4, 107, 40, 7, WALNUT[2]); m.r(4, 107, 40, 2, LEAF[2]); m.d.ellipse((18, 109, 31, 113), fill=BLUE[1])
    for x, h in ((7, 13), (17, 17), (28, 12), (36, 16)):
        m.d.ellipse((x - 3, 107 - h, x + 8, 110 - h // 2), fill=LEAF[2]); m.d.ellipse((x - 2, 107 - h, x + 4, 106 - h // 2), fill=LEAF[1]); m.r(x + 2, 109 - h // 2, 2, h // 2 - 1, WALNUT[1])
    m.r(7, 88, 2, 12, WHITE[0]); m.r(10, 88, 1, 8, WHITE[0]); m.r(3, 118, 42, 5, MINT[2]); m.r(3, 118, 42, 1, MINT[0]); m.solid(0, 6, 3, 2)
    for x, c in ((2, LILAC), (18, MINT)):                # two glass tubes with something bubbling in them
        m.box(x, 136, 14, 5, GREY[1]); m.r(x + 1, 141, 12, 20, LINE); m.r(x + 2, 141, 10, 19, c[1]); m.r(x + 3, 142, 2, 16, c[0]); m.box(x - 1, 160, 16, 14, GREY[1]); m.r(x + 1, 163, 12, 3, GREY[3])
        for a, b in ((8, 145), (6, 150), (9, 154), (7, 157)):
            m.r(x + a, b, 2, 2, WHITE[0])
        m.r(x + 3, 164, 2, 1, LEAF[0]); m.r(x + 7, 164, 2, 1, RED[1])
    m.solid(0, 9, 2, 2)
    desk(m, 162, 86, 44); computer(m, 166, 70); m.r(190, 88, 11, 5, WHITE[1]); m.r(191, 89, 8, 1, WHITE[3]); lamp(m, 194, 72); m.solid(10, 5, 3, 2)
    m.box(192, 136, 16, 38, WALNUT[1], round=1); m.r(193, 137, 14, 2, WALNUT[0]); m.r(194, 150, 12, 1, WALNUT[3]); m.r(194, 162, 12, 1, WALNUT[3])      # a cabinet with a globe
    m.d.ellipse((193, 124, 206, 137), fill=LINE); m.d.ellipse((194, 125, 205, 136), fill=BLUE[1]); m.r(197, 127, 5, 4, LEAF[1]); m.r(200, 132, 3, 2, LEAF[1]); m.r(195, 128, 1, 4, BLUE[0])
    for y, c in ((153, RED), (165, BLUE)):
        m.r(195, y, 4, 8, c[1]); m.r(200, y + 2, 3, 6, GOLD[1]); m.r(204, y + 1, 2, 7, MINT[1])
    m.solid(12, 9, 1, 2)
    exit_mat(m, 6, MINT)
    return m


def pic_isle(p, w, h):
    p.r(0, 0, w, h, BLUE[1]); p.d.ellipse((2, 2, w - 4, h - 3), fill=GOLD[1]); p.d.ellipse((4, 3, w - 6, h - 6), fill=LEAF[1])
    p.r(9, 6, 5, 4, LEAF[2]); p.r(w - 8, 9, 3, 1, RED[2]); p.r(w - 7, 8, 1, 3, RED[2])


def pic_cedar(p, w, h):
    p.r(0, 0, w, h, WHITE[0])
    for y, n in ((2, 1), (4, 3), (6, 2), (8, 5), (10, 3), (12, 7)):
        p.r(w // 2 - n, y, 2 * n, 2, LEAF[2])
    p.r(w // 2 - 1, 14, 2, 3, WALNUT[2])


ROOMS = dict(lab=lab_room, kids=kids_room, hall=hallway, living=living_room, parents=parents_room)
if __name__ == '__main__':
    import sys
    for n, f in ROOMS.items():
        m = f()
        im = m.low.copy()
        im.alpha_composite(m.mid)
        im.alpha_composite(m.high)
        im.convert('RGB').resize((im.width * 3, im.height * 3), 0).save('%s/room_%s.png' % (sys.argv[1], n))
