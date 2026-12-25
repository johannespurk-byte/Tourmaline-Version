"""Tourmaline: what stands on the beaches, at the coast and in the village in the woods (transparent pictures)"""
import math
from home_art import LINE, OAK, WALNUT, WHITE, PINK, BLUE, MINT, GOLD, RED, GREY, LILAC, LEAF
from island_art import Pic, WALL, house, door_frame, window


def surfboard(c):
    """1 x 2 cells, stuck in the sand"""
    p = Pic(16, 32)
    p.e(3, 25, 11, 5, OAK[2])
    p.e(4, 1, 8, 28, c[1]); p.e(5, 2, 3, 22, c[0]); p.r(7, 3, 2, 24, WHITE[0]); p.r(5, 12, 6, 3, GOLD[1])
    p.d.rectangle((0, 27, 15, 31), fill=(0, 0, 0, 0)); p.r(3, 26, 10, 2, OAK[2])
    p.outline(c[3])
    return p.im


def net():
    """5 x 2 cells: a volleyball net"""
    p = Pic(80, 32)
    for x in (2, 75):
        p.r(x, 2, 3, 27, LINE); p.r(x + 1, 3, 1, 25, WALNUT[0]); p.e(x - 2, 27, 7, 4, OAK[2])
    p.r(5, 4, 70, 2, WHITE[0]); p.r(5, 14, 70, 1, WHITE[1])
    for x in range(8, 75, 4):
        p.r(x, 6, 1, 8, WHITE[2])
    for y in (8, 11):
        p.r(5, y, 70, 1, WHITE[2])
    return p.im


def lounger(c):
    """2 x 1 cells"""
    p = Pic(32, 16)
    p.r(2, 5, 28, 8, LINE); p.r(3, 6, 26, 6, c[1]); p.r(3, 6, 26, 1, c[0]); p.r(3, 1, 7, 11, LINE); p.r(4, 2, 5, 9, WHITE[0]); p.r(4, 8, 5, 2, WHITE[2])
    for x in range(13, 28, 5):
        p.r(x, 6, 2, 6, WHITE[0])
    for x in (5, 25):
        p.r(x, 13, 2, 3, WALNUT[2])
    return p.im


def stand():
    """4 x 3 cells: the ice cream and lemonade stand"""
    p = Pic(64, 48)
    p.r(5, 14, 54, 32, LINE); p.r(6, 15, 52, 30, WHITE[0])
    p.r(8, 16, 48, 14, BLUE[3]); p.r(8, 16, 48, 4, WALNUT[3])
    p.r(12, 22, 4, 8, RED[1]); p.r(12, 22, 1, 8, RED[0]); p.r(19, 24, 4, 6, GOLD[1]); p.r(26, 22, 4, 8, MINT[1]); p.r(33, 24, 4, 6, PINK[1])
    p.e(44, 21, 7, 6, PINK[0]); p.r(45, 26, 5, 4, OAK[1])
    p.r(3, 30, 58, 5, LINE); p.r(4, 31, 56, 3, WALNUT[0])
    for x in range(6, 58, 6):
        p.r(x, 35, 3, 10, BLUE[1])
    p.r(22, 36, 20, 8, LINE); p.r(23, 37, 18, 6, GOLD[0]); p.r(26, 39, 12, 1, WALNUT[2]); p.r(28, 41, 8, 1, WALNUT[2])
    p.r(1, 2, 62, 13, LINE)
    for k, x in enumerate(range(2, 62, 6)):
        c = RED if k % 2 else WHITE
        p.r(x, 3, 6, 9, c[1] if k % 2 else c[0]); p.e(x, 8, 6, 7, c[1] if k % 2 else c[0])
    p.r(2, 3, 60, 1, WHITE[0])
    return p.im


def watchtower():
    """2 x 3 cells: the chair of the lifeguard"""
    p = Pic(32, 48)
    p.e(2, 42, 28, 5, OAK[2])
    for x in (5, 24):
        p.r(x, 16, 3, 29, LINE); p.r(x + 1, 16, 1, 28, WHITE[0])
    for y in (28, 36):
        p.r(8, y, 16, 3, LINE); p.r(8, y + 1, 16, 1, WHITE[1])
    p.r(3, 14, 26, 5, LINE); p.r(4, 15, 24, 3, WHITE[0]); p.r(6, 5, 20, 10, LINE); p.r(7, 6, 18, 8, RED[1]); p.r(7, 6, 18, 2, RED[0])
    p.r(14, 7, 4, 6, WHITE[0]); p.r(13, 8, 6, 3, WHITE[0]); p.r(26, 0, 1, 15, LINE); p.r(19, 0, 7, 4, GOLD[1])
    return p.im


def driftwood():
    """2 x 1 cells"""
    p = Pic(32, 16)
    p.e(1, 10, 30, 5, OAK[2]); p.r(3, 6, 25, 6, WALNUT[0]); p.r(3, 6, 25, 1, OAK[1]); p.r(3, 10, 25, 2, WALNUT[1]); p.e(25, 5, 6, 8, OAK[1]); p.e(27, 7, 2, 4, WALNUT[1])
    p.r(9, 2, 2, 5, WALNUT[0]); p.r(7, 1, 2, 2, WALNUT[0]); p.r(12, 8, 7, 1, WALNUT[2])
    p.outline(WALNUT[3])
    return p.im


def tidepool():
    """3 x 2 cells: a pool the tide has left between the rocks"""
    p = Pic(48, 32)
    p.e(2, 3, 44, 27, GREY[2]); p.e(4, 4, 40, 23, GREY[1]); p.e(8, 8, 32, 16, BLUE[2]); p.e(9, 9, 30, 13, BLUE[1]); p.d.arc((13, 10, 30, 17), 190, 330, fill=WHITE[0])
    for x, y, w in ((3, 15, 8), (36, 5, 8), (30, 20, 10), (9, 3, 7)):
        p.e(x, y, w, w - 1, GREY[0]); p.d.arc((x, y, x + w - 1, y + w - 2), 20, 160, fill=GREY[2])
    for x, y, c in ((16, 16, RED), (27, 14, PINK)):
        p.r(x, y + 1, 5, 1, c[1]); p.r(x + 2, y - 1, 1, 5, c[1]); p.r(x + 1, y, 3, 3, c[1]); p.dots([(x + 2, y + 1)], c[0])
    p.r(21, 19, 3, 2, LEAF[1]); p.r(22, 17, 1, 3, LEAF[1])
    p.outline(GREY[3])
    return p.im


def firewood():
    """2 x 2 cells: a ring of stones with logs, burnt black in the middle"""
    p = Pic(32, 32)
    p.e(3, 8, 26, 20, OAK[2]); p.e(7, 11, 18, 13, WALNUT[3])
    for a in range(10):
        x, y = 16 + 11 * math.cos(a * math.pi / 5), 18 + 8 * math.sin(a * math.pi / 5)
        p.e(round(x) - 3, round(y) - 2, 6, 5, GREY[2]); p.e(round(x) - 3, round(y) - 2, 5, 3, GREY[0])
    for k in range(12):
        p.r(10 + k, 13 + k // 2, 2, 3, WALNUT[1]); p.r(21 - k, 13 + k // 2, 2, 3, WALNUT[0])
    p.r(10, 13, 2, 3, OAK[0]); p.r(21, 13, 2, 3, OAK[0])
    return p.im


def log_seat():
    """2 x 1 cells"""
    p = Pic(32, 16)
    p.r(3, 4, 26, 10, WALNUT[1]); p.r(3, 4, 26, 3, WALNUT[0]); p.r(3, 12, 26, 2, WALNUT[2]); p.e(1, 4, 6, 10, OAK[1]); p.e(2, 6, 4, 6, OAK[0]); p.dots([(3, 8), (4, 9)], WALNUT[1])
    p.r(12, 8, 6, 1, WALNUT[2]); p.r(21, 10, 5, 1, WALNUT[2])
    p.outline(WALNUT[3])
    return p.im


def bottle():
    p = Pic(16, 16)
    p.e(2, 11, 12, 3, OAK[2]); p.r(4, 6, 7, 5, MINT[1]); p.r(4, 6, 7, 1, MINT[0]); p.r(11, 7, 2, 3, MINT[1]); p.r(13, 7, 1, 3, WALNUT[1]); p.r(5, 7, 4, 3, WHITE[0])
    p.outline(MINT[3])
    return p.im


def boat():
    """3 x 2 cells: an old rowing boat pulled onto the sand"""
    p = Pic(48, 32)
    p.e(2, 22, 44, 8, OAK[2])
    p.e(2, 6, 44, 22, WALNUT[1]); p.e(5, 8, 38, 14, WALNUT[3]); p.e(6, 10, 36, 12, WALNUT[2])
    p.d.arc((2, 6, 45, 27), 0, 180, fill=WHITE[0]); p.d.arc((2, 5, 45, 26), 10, 170, fill=BLUE[1]); p.d.arc((2, 4, 45, 25), 10, 170, fill=BLUE[2])
    for x in (14, 29):
        p.r(x, 9, 5, 12, OAK[1]); p.r(x, 9, 5, 1, OAK[0])
    p.outline(LINE)
    return p.im


def footprints():
    p = Pic(16, 16)
    for x, y in ((3, 2), (9, 6), (4, 10)):
        p.r(x, y, 2, 3, OAK[2]); p.dots([(x, y + 4)], OAK[2])
    return p.im


# ------------------------------------------------------------------ the village in the woods

def old_tree():
    """6 x 7 cells: the huge old tree in the middle of the village"""
    p = Pic(96, 112)
    p.e(12, 92, 72, 18, LEAF[2])
    for y in range(60, 104):
        n = 12 + max(0, y - 88) ** 2 // 14
        p.r(48 - n, y, 2 * n, 1, WALNUT[2]); p.r(48 - n + 2, y, n, 1, WALNUT[1]); p.r(48 - n + 3, y, 3, 1, WALNUT[0])
        if y % 5 == 0:
            p.r(46, y, 7, 1, WALNUT[3])
    p.e(41, 78, 14, 18, LINE); p.e(43, 80, 10, 15, WALNUT[3])
    for x, y, w, h in ((4, 26, 44, 42), (48, 26, 44, 42), (16, 4, 64, 52), (10, 40, 36, 32), (50, 40, 36, 32), (26, 44, 44, 32)):
        p.e(x, y, w, h, LEAF[2])
    for x, y, w, h in ((8, 27, 22, 17), (30, 22, 24, 18), (58, 25, 24, 18), (20, 6, 24, 18), (44, 5, 26, 18), (12, 44, 22, 16), (36, 42, 24, 18), (62, 44, 22, 16), (28, 58, 18, 12), (52, 58, 18, 12)):
        p.e(x, y, w, h, LEAF[1]); p.d.arc((x, y, x + w - 1, y + h - 1), 20, 150, fill=LEAF[3])
        p.r(x + 5, y + 2, w // 3, 2, LEAF[0])
    for x, y, c in ((18, 34, RED), (70, 36, GOLD), (40, 14, GOLD), (60, 12, RED), (26, 52, GOLD), (74, 52, RED), (47, 34, RED), (50, 52, GOLD)):
        p.r(x, y, 3, 3, c[2]); p.r(x, y, 2, 2, c[1])
    p.outline(LEAF[3])
    return p.im


def herb_shop():
    """5 x 5 cells"""
    p = Pic(80, 80)
    p.im.alpha_composite(house(5, LEAF, GOLD, chimney=False))
    p.e(29, 22, 22, 20, LINE); p.e(30, 23, 20, 18, WHITE[0])
    p.e(33, 27, 8, 10, LEAF[1]); p.e(39, 27, 8, 10, LEAF[1]); p.r(39, 26, 2, 13, LEAF[2]); p.r(35, 30, 3, 1, LEAF[0]); p.r(42, 30, 3, 1, LEAF[0])
    for x in (6, 66):
        p.r(x, 70, 8, 8, LINE); p.r(x + 1, 71, 6, 6, RED[1]); p.e(x - 1, 63, 10, 9, LEAF[1]); p.dots([(x + 2, 65), (x + 6, 67)], GOLD[0])
    return p.im


def arena(locked=False):
    """8 x 6 cells: the gym; its door has a padlock until the first totem trial has been passed"""
    p = Pic(128, 96)
    p.r(2, 30, 124, 65, LINE); p.r(3, 31, 122, 63, GREY[0]); p.r(3, 88, 122, 6, GREY[2])
    for y in range(36, 88, 9):
        p.r(3, y, 122, 1, GREY[1])
        for x in range(8 + y % 2 * 8, 124, 16):
            p.r(x, y, 1, 9, GREY[1])
    for x in (3, 26, 97, 120):
        p.r(x, 31, 5, 63, LINE); p.r(x + 1, 31, 3, 63, WHITE[1]); p.r(x + 1, 31, 1, 63, WHITE[0])
    for x in (11, 104):
        p.r(x, 50, 13, 22, LINE); p.r(x + 1, 51, 11, 20, LEAF[2]); p.r(x + 1, 51, 11, 6, LEAF[1]); p.r(x + 6, 51, 1, 20, LINE); p.r(x + 1, 60, 11, 1, LINE)
    p.r(46, 54, 36, 41, LINE); p.r(48, 56, 32, 39, WALNUT[2])
    for x in (49, 65):
        p.r(x, 57, 14, 38, WALNUT[1]); p.r(x, 57, 14, 1, WALNUT[0]); p.r(x + 2, 60, 10, 12, WALNUT[2]); p.r(x + 2, 76, 10, 14, WALNUT[2])
    if locked:
        p.r(60, 72, 8, 10, LINE); p.r(61, 75, 6, 6, GOLD[1]); p.r(62, 73, 4, 2, GOLD[0]); p.r(63, 77, 2, 2, LINE)
    else:                                                # both wings stand open
        p.r(54, 56, 20, 39, LINE); p.r(55, 57, 18, 38, WALNUT[3]); p.r(55, 57, 18, 4, LINE)
        p.r(58, 82, 12, 13, WALNUT[2]); p.r(60, 82, 8, 13, WALNUT[1])
        p.r(51, 74, 2, 4, GOLD[1]); p.r(75, 74, 2, 4, GOLD[1])
    p.r(42, 92, 44, 4, GREY[2]); p.r(42, 92, 44, 1, WHITE[0])
    for y in range(4, 34):
        k = max(0, 12 - (y - 4))
        p.r(k, y, 128 - 2 * k, 1, LINE); p.r(k + 1, y, 126 - 2 * k, 1, LEAF[1] if (y - 4) % 6 < 4 else LEAF[2])
    p.r(12, 5, 104, 2, LEAF[0]); p.r(0, 31, 128, 4, LINE); p.r(1, 32, 126, 2, LEAF[3])
    p.r(38, 14, 52, 26, LINE); p.r(39, 15, 50, 24, WHITE[0]); p.r(39, 36, 50, 3, WHITE[2])
    font = {'A': '0110100111111001', 'R': '1110100111101001', 'E': '1111111010001111', 'N': '1001110110111001'}
    for i, c in enumerate('ARENA'):
        for k, v in enumerate(font[c]):
            if v == '1':
                p.r(42 + i * 9 + k % 4 * 2, 20 + k // 4 * 3, 2, 3, RED[2])
    return p.im


def mushrooms(c):
    p = Pic(16, 16)
    for x, y, w in ((2, 6, 7), (9, 9, 5), (8, 2, 5)):
        p.r(x + w // 2 - 1, y + 2, 2, 4, WHITE[0]); p.e(x, y - 1, w, 4, c[1]); p.dots([(x + 1, y), (x + w - 3, y)], WHITE[0])
    p.outline(WALNUT[3])
    return p.im


def stump():
    p = Pic(16, 16)
    p.r(2, 5, 12, 9, WALNUT[1]); p.r(2, 5, 3, 9, WALNUT[0]); p.r(11, 6, 3, 8, WALNUT[2]); p.e(2, 1, 12, 8, OAK[1]); p.e(4, 2, 8, 5, OAK[0]); p.d.arc((5, 3, 10, 6), 0, 360, fill=WALNUT[1])
    p.outline(WALNUT[3])
    return p.im


def well():
    """2 x 2 cells"""
    p = Pic(32, 32)
    p.r(5, 9, 2, 14, WALNUT[2]); p.r(25, 9, 2, 14, WALNUT[2])
    for y in range(9):
        p.r(12 - y - 1, 1 + y, 2 * y + 10, 1, WALNUT[1] if y % 3 else WALNUT[2])
    p.r(15, 9, 1, 8, OAK[0]); p.e(3, 17, 26, 13, GREY[2]); p.e(3, 15, 26, 10, GREY[0]); p.e(7, 17, 18, 6, BLUE[2]); p.r(12, 14, 7, 5, WALNUT[1])
    for x in range(5, 27, 6):
        p.r(x, 26, 1, 3, GREY[3])
    p.outline(LINE)
    return p.im


def lab():
    """7 x 5 cells: the laboratory of the village. Its walls are those of the big house; the roof is flat, with a dome"""
    p = Pic(112, 80)
    walls = house(7, RED, PINK, chimney=False)
    p.im.paste(walls.crop((0, 48, 112, 80)), (0, 48))
    p.r(0, 32, 112, 18, LINE); p.r(1, 33, 110, 13, WHITE[0]); p.r(1, 38, 110, 2, MINT[2]); p.r(1, 44, 110, 2, WHITE[2])
    p.r(0, 46, 112, 4, LINE); p.r(1, 46, 110, 3, MINT[2]); p.r(1, 46, 110, 1, MINT[0])
    p.r(8, 24, 96, 9, LINE); p.r(9, 25, 94, 7, MINT[1]); p.r(9, 25, 94, 1, MINT[0]); p.r(9, 31, 94, 1, MINT[2])
    p.e(32, 4, 48, 56, LINE); p.e(33, 5, 46, 54, WHITE[0])       # the dome
    p.r(32, 32, 48, 28, LINE); p.r(33, 32, 46, 14, WHITE[0]); p.r(33, 44, 46, 2, WHITE[2]); p.r(32, 46, 48, 3, MINT[2]); p.r(32, 46, 48, 1, MINT[0]); p.r(32, 49, 48, 1, LINE)
    p.im.paste(walls.crop((32, 50, 80, 80)), (32, 50))
    p.r(55, 0, 2, 6, LINE)
    p.e(44, 14, 24, 24, LINE); p.e(45, 15, 22, 22, MINT[0])       # the leaf of a cedar
    for y, n in ((18, 1), (20, 3), (22, 2), (24, 5), (26, 3), (28, 7), (30, 5)):
        p.r(56 - n, y, 2 * n, 2, LEAF[2])
    p.r(55, 32, 2, 3, WALNUT[2])
    return p.im
