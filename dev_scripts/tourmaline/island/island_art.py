"""Tourmaline: what stands on the island - houses, trees, the lighthouse, the pier ... (transparent pictures)"""
import math
from PIL import Image, ImageDraw
from home_art import (LINE, OAK, WALNUT, WHITE, PINK, BLUE, MINT, GOLD, RED, GREY, LILAC, LEAF, Room)

WALL = [(248, 240, 216), (240, 224, 184), (208, 184, 152), (160, 136, 120)]


class Pic(Room):
    """a transparent picture of w x h pixels with the painting functions of a room"""
    def __init__(self, w, h):
        self.im = Image.new('RGBA', (w, h))
        self.d = ImageDraw.Draw(self.im)

    def e(self, x, y, w, h, c):
        self.d.ellipse((x, y, x + w - 1, y + h - 1), fill=c)

    def outline(self, c=LINE):
        """a dark line around everything painted so far"""
        a = self.im.getchannel('A').load()
        w, h = self.im.size
        pts = [(x, y) for y in range(h) for x in range(w) if not a[x, y] and any(
            0 <= x + i < w and 0 <= y + j < h and a[x + i, y + j] for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))]
        self.dots(pts, c)


def door_frame(open_=0):
    """16x32: the wall with the door; open_ 0 (closed) to 3"""
    p = Pic(16, 32)
    p.r(0, 0, 16, 32, WALL[0])
    p.r(0, 0, 16, 2, WALL[2])
    p.r(1, 6, 14, 26, LINE)
    p.r(2, 7, 12, 25, WALNUT[2])
    p.r(3, 8, 10, 24, GREY[3] if open_ else WALNUT[1])
    w = (10, 7, 4, 2)[open_]
    p.r(3, 8, w, 24, WALNUT[1]); p.r(3, 8, w, 1, WALNUT[0]); p.r(3, 8, 1, 24, WALNUT[0])
    if open_ < 2:
        p.r(5, 11, w - 4, 7, LINE); p.r(5 + (open_ == 0), 12, w - 6 + (open_ > 0), 5, GOLD[0])
        p.r(5, 22, w - 4, 6, WALNUT[2])
        p.r(3 + w - 2, 20, 1, 2, GOLD[1])
    for x, w in ((0, 1), (15, 1)):
        p.r(x, 26, w, 1, WALL[3]); p.r(x, 27, w, 4, WALL[2])
    p.r(0, 31, 16, 1, LINE)
    return p.im


def window(p, x, y, box):
    p.box(x, y, 14, 13, WHITE[0], round=0)
    p.r(x + 2, y + 2, 10, 9, BLUE[1]); p.r(x + 2, y + 2, 10, 3, BLUE[0])
    p.r(x + 6, y + 2, 2, 9, WHITE[0]); p.r(x + 2, y + 6, 10, 1, WHITE[0])
    p.r(x - 1, y + 12, 16, 5, LINE); p.r(x, y + 13, 14, 3, WALNUT[1])
    for i in range(7):
        p.r(x + i * 2, y + 10 + i % 2, 2, 2, (LEAF[1], box[1], LEAF[1], GOLD[1])[i % 4])


def house(w, roof, box=PINK, chimney=True, gable=False):
    """w cells wide, 5 cells high; the door is at cell w//2 (the middle for an odd w)"""
    W = w * 16
    p = Pic(W, 80)
    # walls
    p.r(3, 40, W - 6, 40, LINE); p.r(4, 40, W - 8, 39, WALL[0]); p.r(4, 48, W - 8, 2, WALL[2])
    p.r(4, 75, W - 8, 4, WALL[2]); p.r(4, 74, W - 8, 1, WALL[3])
    for x in (4, W - 8):
        p.r(x, 48, 4, 31, WALNUT[1]); p.r(x, 48, 1, 31, WALNUT[0]); p.r(x + 3, 48, 1, 31, WALNUT[2])
    d = w // 2
    for c in range(w):
        if c != d and (c - d) % 2 == (0 if w > 5 and abs(c - d) > 1 else 1) and 0 < c < w - 1:
            window(p, c * 16 + 1, 54, box)
    p.im.paste(door_frame(), (d * 16, 48))
    if chimney:
        p.box(W - 30, 1, 12, 20, RED[1], round=0); p.r(W - 32, 0, 16, 4, LINE); p.r(W - 31, 1, 14, 2, WHITE[1])
        p.r(W - 21, 5, 2, 14, RED[2]); p.r(W - 28, 8, 4, 1, RED[2]); p.r(W - 26, 12, 4, 1, RED[2])
    # roof
    for y in range(6, 50):
        k = (y - 6) * 2 // 5
        a, b = max(0, 15 - k), W - max(0, 15 - k)
        p.r(a, y, b - a, 1, LINE)
        p.r(a + 1, y, b - a - 2, 1, roof[1])
        row = (y - 8) // 6
        if y >= 8:
            for x in range(a + 1, b - 1):
                i = (x + (row % 2) * 4) % 8
                j = (y - 8) % 6
                if j == 5 or (j == 4 and i in (0, 7)):
                    p.dots([(x, y)], roof[2])
                elif j == 0 and 2 <= i <= 5:
                    p.dots([(x, y)], roof[0])
                elif i == 0 and j < 4:
                    p.dots([(x, y)], roof[2])
    p.r(15, 6, W - 30, 1, LINE); p.r(14, 7, W - 28, 3, roof[0]); p.r(14, 10, W - 28, 1, roof[3])
    p.r(0, 46, W, 4, LINE); p.r(1, 46, W - 2, 3, roof[2]); p.r(1, 46, W - 2, 1, roof[0])
    if gable:                                             # a bay with a round window above the door
        cx = d * 16 + 8
        for y in range(16, 46):
            n = min(24, (y - 16) + 2)
            p.r(cx - n, y, 2 * n, 1, LINE); p.r(cx - n + 1, y, 2 * n - 2, 1, roof[1]); p.r(cx - n + 1, y, 2, 1, roof[0]); p.r(cx + n - 3, y, 2, 1, roof[2])
            if y >= 22:
                q = min(18, y - 21)
                p.r(cx - q, y, 2 * q, 1, WALL[0])
        p.r(cx - 24, 45, 48, 1, LINE); p.r(cx - 18, 43, 36, 1, WALL[2])
        p.e(cx - 7, 28, 14, 14, LINE); p.e(cx - 6, 29, 12, 12, WHITE[0]); p.e(cx - 4, 31, 8, 8, BLUE[1]); p.r(cx - 1, 31, 2, 8, WHITE[0]); p.r(cx - 4, 34, 8, 2, WHITE[0])
    return p.im


def tree(c=LEAF, fruit=None, dark=None):
    """2 x 3 cells"""
    dark = dark or c[3]
    p = Pic(32, 48)
    p.e(6, 40, 20, 7, LEAF[2])
    p.r(13, 32, 6, 12, WALNUT[2]); p.r(13, 32, 2, 12, WALNUT[1]); p.r(11, 42, 10, 2, WALNUT[2])
    for x, y, w, h in ((3, 12, 26, 24), (1, 17, 14, 14), (17, 17, 14, 14), (7, 4, 18, 18)):
        p.e(x, y, w, h, c[2])
    for x, y, w, h in ((5, 11, 12, 11), (15, 10, 12, 11), (9, 4, 14, 11), (2, 18, 10, 8), (19, 18, 10, 8), (10, 20, 12, 9)):
        p.e(x, y, w, h, c[1]); p.d.arc((x, y, x + w - 1, y + h - 1), 20, 150, fill=c[2])
    for x, y, w in ((11, 5, 6), (7, 12, 5), (18, 11, 5), (4, 19, 4), (21, 19, 4), (13, 21, 5)):
        p.r(x, y + 1, w, 2, c[0])
    p.d.arc((3, 14, 28, 36), 20, 160, fill=c[3])
    if fruit:
        for x, y in ((8, 17), (22, 16), (15, 11), (12, 27), (23, 25), (5, 24)):
            p.r(x, y, 3, 3, fruit[2]); p.r(x, y, 2, 2, fruit[1])
    p.outline(dark)
    return p.im


def palm():
    """2 x 3 cells"""
    p = Pic(32, 48)
    p.e(8, 41, 18, 5, OAK[2])
    for k in range(28):
        x = 14 + round(3 * math.sin(k / 28 * 2.2))
        p.r(x, 16 + k, 4 + k // 14, 1, WALNUT[1] if k % 5 else WALNUT[3]); p.r(x, 16 + k, 1, 1, WALNUT[0])
    fronds = [(-14, 8), (14, 8), (-12, 0), (13, 0), (-6, -8), (7, -8), (-8, 13), (8, 13)]
    for s, col in ((1, LEAF[2]), (0, LEAF[1])):
        for fx, fy in fronds:
            for t in range(24):
                u = t / 23
                x = 16 + fx * u
                y = 13 + fy * u + 9 * u * u - 6 * u
                h = max(1, round(5 * math.sin(math.pi * (0.15 + 0.8 * u)))) - (0 if s else 2)
                if h > 0:
                    p.r(round(x), round(y) - h // 2 + s, 2, h, col)
    for x, y in ((13, 15), (17, 16), (15, 18)):
        p.e(x - 1, y - 1, 5, 5, WALNUT[3]); p.r(x, y, 2, 2, WALNUT[1])
    for fx, fy in fronds[:4]:
        p.r(16 + fx // 2 - 1, 12 + fy // 2 - 1, 3, 1, LEAF[0])
    p.outline(LEAF[3])
    return p.im


def bush(flower=None):
    p = Pic(16, 16)
    p.e(1, 3, 14, 12, LEAF[2]); p.e(2, 3, 7, 7, LEAF[1]); p.e(7, 4, 7, 6, LEAF[1]); p.r(4, 4, 3, 1, LEAF[0]); p.r(9, 5, 3, 1, LEAF[0])
    if flower:
        for x, y in ((4, 7), (10, 6), (7, 11), (12, 10), (3, 11)):
            p.r(x - 1, y, 3, 1, flower[1]); p.r(x, y - 1, 1, 3, flower[1]); p.dots([(x, y)], GOLD[0])
    p.outline(LEAF[3])
    return p.im


def flowerbed(c, seed=0):
    p = Pic(16, 16)
    for i, (x, y) in enumerate(((3, 4), (11, 3), (7, 8), (13, 11), (3, 12))):
        x, y = (x + seed * 3) % 12 + 2, (y + seed * 5) % 10 + 3
        p.r(x, y + 1, 1, 3, LEAF[2]); p.dots([(x + 1, y + 3)], LEAF[2])
        p.r(x - 1, y, 3, 1, c[1]); p.r(x, y - 1, 1, 3, c[1]); p.dots([(x, y - 1)], c[0]); p.dots([(x, y)], GOLD[1] if c is not GOLD else WALNUT[1])
    return p.im


def fence(n):
    """a white picket fence, n cells wide"""
    p = Pic(16 * n, 16)
    p.r(0, 6, 16 * n, 2, WHITE[1]); p.r(0, 11, 16 * n, 2, WHITE[1]); p.r(0, 8, 16 * n, 1, WHITE[3]); p.r(0, 13, 16 * n, 1, WHITE[3])
    for x in range(1, 16 * n, 4):
        p.r(x, 3, 2, 12, WHITE[0]); p.dots([(x, 3)], WHITE[3]); p.r(x + 2, 4, 1, 11, WHITE[3])
    return p.im


def umbrella(c):
    """2 x 2 cells: parasol with a towel in its shade"""
    p = Pic(32, 32)
    p.r(18, 20, 9, 11, WHITE[0]); p.r(18, 22, 9, 2, c[1]); p.r(18, 26, 9, 2, c[1]); p.r(18, 30, 9, 1, WHITE[3])
    p.r(14, 14, 2, 17, WALNUT[2]); p.r(14, 14, 1, 17, WALNUT[1]); p.e(10, 29, 10, 3, OAK[2])
    q = Pic(32, 32)
    q.e(1, 1, 29, 27, c[1])
    for i in range(32):
        for j in range(32):
            if q.im.getpixel((i, j))[3]:
                a = math.atan2(j - 14, (i - 15.5) * 1.3)
                if int((a + math.pi) / (math.pi / 4)) % 2:
                    q.dots([(i, j)], WHITE[0])
    q.d.rectangle((0, 16, 31, 31), fill=(0, 0, 0, 0))
    q.r(14, 0, 3, 2, WALNUT[2])
    q.outline(c[3])
    p.im.alpha_composite(q.im)
    return p.im


def lighthouse():
    """3 x 7 cells"""
    p = Pic(48, 112)
    p.e(2, 98, 44, 14, GREY[1]); p.e(5, 97, 38, 11, GREY[0])
    for y in range(34, 104):
        half = 11 + (y - 34) // 9
        c = (RED, WHITE)[(y - 34) // 14 % 2]
        p.r(24 - half, y, 2 * half, 1, LINE); p.r(25 - half, y, 2 * half - 2, 1, c[1] if c is RED else c[0])
        p.r(25 - half, y, 3, 1, c[0]); p.r(24 + half - 5, y, 4, 1, c[2])
    for y in (48, 76):
        p.r(20, y, 8, 10, LINE); p.r(21, y + 1, 6, 8, BLUE[3]); p.r(21, y + 1, 6, 3, BLUE[1])
    p.r(17, 90, 14, 14, LINE); p.r(18, 91, 12, 13, WALNUT[1]); p.r(18, 91, 12, 1, WALNUT[0]); p.r(27, 97, 1, 2, GOLD[1])
    p.r(10, 30, 28, 5, LINE); p.r(11, 31, 26, 3, WHITE[1])
    for x in range(11, 37, 4):
        p.r(x, 25, 1, 6, LINE)
    p.r(10, 24, 28, 1, LINE)
    p.r(15, 14, 18, 16, LINE); p.r(16, 15, 16, 15, GOLD[0]); p.r(19, 17, 10, 11, GOLD[1]); p.r(22, 19, 4, 7, WHITE[0]); p.r(16, 15, 1, 15, WHITE[0])
    for k in range(11):
        n = 2 + k
        p.r(24 - n, 4 + k, 2 * n, 1, LINE)
        if n > 1:
            p.r(25 - n, 4 + k, 2 * n - 2, 1, RED[1]); p.r(25 - n, 4 + k, max(1, n // 2), 1, RED[0])
    p.r(23, 0, 2, 4, LINE)
    return p.im


def fountain():
    """3 x 3 cells"""
    p = Pic(48, 48)
    p.e(1, 14, 46, 33, LINE); p.e(2, 14, 44, 31, WHITE[2]); p.e(2, 13, 44, 28, WHITE[0]); p.e(5, 15, 38, 23, WHITE[3]); p.e(6, 17, 36, 21, BLUE[1])
    p.d.arc((10, 20, 37, 34), 20, 160, fill=WHITE[0]); p.d.arc((14, 21, 33, 30), 200, 340, fill=BLUE[0])
    p.r(20, 14, 8, 16, LINE); p.r(21, 14, 6, 15, WHITE[1]); p.r(21, 14, 2, 15, WHITE[0])
    p.e(12, 7, 24, 11, LINE); p.e(13, 7, 22, 9, WHITE[1]); p.e(15, 8, 18, 6, BLUE[1])
    p.r(23, 1, 2, 9, BLUE[0])
    for x, y in ((21, 1), (26, 1), (19, 3), (28, 3), (18, 6), (29, 6), (14, 15), (33, 15), (13, 19), (34, 19), (14, 23), (33, 23)):
        p.r(x, y, 1, 3, BLUE[0]); p.dots([(x, y)], WHITE[0])
    return p.im


def lamppost():
    p = Pic(16, 32)
    p.r(7, 11, 3, 19, LINE); p.r(8, 11, 1, 18, GREY[1]); p.r(5, 28, 7, 3, LINE); p.r(6, 29, 5, 1, GREY[1])
    p.r(4, 3, 9, 9, LINE); p.r(5, 4, 7, 7, GOLD[1]); p.r(6, 5, 3, 5, WHITE[0]); p.r(3, 2, 11, 2, LINE); p.r(6, 0, 5, 2, LINE); p.r(6, 1, 5, 1, GREY[2])
    return p.im


def bench():
    p = Pic(32, 16)
    p.r(2, 1, 28, 14, LINE); p.r(3, 2, 26, 3, OAK[1]); p.r(3, 2, 26, 1, OAK[0]); p.r(3, 6, 26, 2, OAK[2]); p.r(3, 9, 26, 3, OAK[1]); p.r(3, 9, 26, 1, OAK[0])
    for x in (3, 26):
        p.r(x, 13, 3, 2, WALNUT[2])
    p.d.rectangle((6, 13, 25, 15), fill=(0, 0, 0, 0))
    return p.im


def mailbox():
    p = Pic(16, 16)
    p.r(7, 9, 3, 7, LINE); p.r(8, 9, 1, 6, WALNUT[1]); p.box(2, 2, 13, 9, RED[1], round=2); p.r(4, 3, 9, 2, RED[0]); p.r(4, 6, 6, 1, LINE); p.r(12, 1, 2, 4, GOLD[1])
    return p.im


def sign():
    p = Pic(16, 16)
    p.r(6, 10, 4, 6, LINE); p.r(7, 10, 2, 5, WALNUT[1]); p.box(1, 1, 14, 10, OAK[1], round=2); p.r(3, 2, 10, 1, OAK[0]); p.r(3, 4, 10, 1, WALNUT[2]); p.r(3, 6, 7, 1, WALNUT[2]); p.r(2, 9, 12, 1, OAK[2])
    return p.im


def shells(kind):
    p = Pic(16, 16)
    if kind == 0:                                         # a starfish and a shell
        for k in range(5):
            a = k * 2 * math.pi / 5 - math.pi / 2
            for t in range(4):
                p.dots([(round(5 + t * math.cos(a)), round(6 + t * math.sin(a)))], RED[1])
        p.r(4, 5, 3, 3, RED[1]); p.dots([(5, 6)], RED[0])
        p.r(10, 10, 4, 3, PINK[1]); p.r(11, 9, 2, 1, PINK[0]); p.dots([(11, 11), (12, 12)], PINK[2])
    else:
        p.r(4, 9, 4, 3, WHITE[0]); p.r(5, 8, 2, 1, WHITE[0]); p.dots([(5, 10), (6, 11)], WHITE[3])
        p.r(11, 4, 3, 2, PINK[1]); p.dots([(12, 3)], PINK[2])
    return p.im


def sandcastle():
    p = Pic(32, 32)
    p.e(1, 20, 30, 11, OAK[1])
    for x, y, w in ((4, 11, 8), (20, 11, 8), (11, 5, 10)):
        p.r(x, y, w, 26 - y, OAK[2]); p.r(x + 1, y + 1, w - 2, 25 - y, OAK[0]); p.r(x + w - 3, y + 1, 2, 25 - y, OAK[1])
        for i in range(x, x + w, 4):
            p.r(i, y - 2, 2, 2, OAK[2])
    p.r(14, 18, 4, 8, WALNUT[3]); p.r(15, 0, 1, 4, WALNUT[3]); p.r(16, 0, 5, 3, RED[1])
    p.r(24, 24, 5, 5, BLUE[2]); p.r(24, 24, 5, 1, BLUE[0])
    p.outline(WALNUT[2])
    return p.im


def pier(w, h):
    """planks over the water, w x h cells, posts at the sides"""
    p = Pic(w * 16, h * 16)
    W = w * 16
    for y in range(0, h * 16, 8):
        p.r(2, y, W - 4, 8, OAK[1]); p.r(2, y, W - 4, 1, OAK[0]); p.r(2, y + 7, W - 4, 1, WALNUT[2])
        p.r(5 + y * 3 % 16, y + 3, 6, 1, OAK[2]); p.r(4, y + 4, 1, 1, WALNUT[3]); p.r(W - 5, y + 4, 1, 1, WALNUT[3])
    p.r(1, 0, 1, h * 16, LINE); p.r(W - 2, 0, 1, h * 16, LINE)
    for y in range(8, h * 16, 32):
        for x in (0, W - 6):
            p.r(x, y - 6, 6, 12, LINE); p.r(x + 1, y - 5, 4, 10, WALNUT[1]); p.r(x + 1, y - 5, 4, 2, WHITE[0]); p.r(x + 1, y - 3, 1, 8, WALNUT[0])
    p.r(1, h * 16 - 1, W - 2, 1, LINE)
    return p.im
