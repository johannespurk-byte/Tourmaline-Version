"""Tourmaline: what stands in the BLOSSOM WOODS, where the first totem trial takes place (transparent pictures)"""
from home_art import LINE, OAK, WALNUT, WHITE, PINK, BLUE, GOLD, RED, GREY, LEAF
from island_art import Pic


def pole():
    """1 x 2 cells: a carved totem pole with a wreath of leaves"""
    p = Pic(16, 32)
    p.r(3, 5, 10, 26, WALNUT[1]); p.r(3, 5, 2, 26, WALNUT[0]); p.r(11, 5, 2, 26, WALNUT[2])
    p.r(3, 16, 10, 1, WALNUT[3]); p.r(2, 28, 12, 3, WALNUT[2])
    for y, c in ((8, GOLD), (19, RED)):                    # two faces
        p.r(4, y, 3, 3, WHITE[0]); p.r(9, y, 3, 3, WHITE[0]); p.r(5, y + 1, 1, 2, LINE); p.r(10, y + 1, 1, 2, LINE)
        p.r(7, y + 2, 2, 2, c[1]); p.r(5, y + 5, 6, 2, LINE); p.r(6, y + 5, 4, 1, WHITE[0])
    p.r(0, 9, 3, 3, c[1]); p.r(13, 9, 3, 3, c[1])           # small wings
    p.e(2, 1, 12, 7, LEAF[2]); p.e(3, 1, 6, 4, LEAF[1]); p.r(7, 0, 3, 3, PINK[1]); p.r(8, 1, 1, 1, GOLD[0])
    p.outline(LINE)
    return p.im


def altar():
    """3 x 2 cells: a mossy altar of stone with a bowl"""
    p = Pic(48, 32)
    p.r(2, 14, 44, 16, GREY[1]); p.r(2, 26, 44, 4, GREY[2]); p.r(5, 10, 38, 8, GREY[0]); p.r(2, 13, 44, 3, GREY[0])
    for x in (12, 24, 36):
        p.r(x, 17, 1, 9, GREY[2])
    for x, w in ((2, 8), (15, 5), (31, 9)):                # moss
        p.r(x, 13, w, 3, LEAF[1]); p.r(x + 1, 16, w - 3, 2, LEAF[2])
    p.e(14, 3, 20, 13, WALNUT[2]); p.e(15, 3, 18, 7, WALNUT[0]); p.e(17, 4, 14, 5, LEAF[0]); p.r(20, 5, 3, 2, WHITE[0])
    p.r(22, 20, 4, 4, PINK[1]); p.r(20, 21, 8, 2, PINK[1]); p.r(23, 21, 2, 2, GOLD[0])   # a carved blossom
    p.outline(LINE)
    return p.im


def lily():
    """a big white flower that catches the dew"""
    p = Pic(16, 16)
    p.r(7, 9, 2, 6, LEAF[2]); p.e(1, 10, 6, 4, LEAF[1]); p.e(9, 10, 6, 4, LEAF[1])
    for x, y in ((2, 3), (9, 3), (4, 0), (7, 0), (5, 5)):
        p.e(x, y, 6, 6, WHITE[0])
    p.e(6, 4, 4, 4, GOLD[1]); p.r(4, 7, 2, 1, WHITE[2]); p.r(10, 7, 2, 1, WHITE[2])
    p.outline(LEAF[3])
    return p.im
