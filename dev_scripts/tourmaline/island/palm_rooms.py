#!/usr/bin/env python3
"""Tourmaline: what the huts of PALMERA look like inside: three rooms, each used by three houses. Run from the repository root:
     python3 dev_scripts/tourmaline/island/palm_rooms.py [folder for previews]"""
import sys
import make_island
from home_art import *
from grove_rooms import goods, pokeball, barrel


def bamboo(m, wall=2):
    shell(m, OAK[0], OAK[0], lambda x, y: False, wood=[(248, 224, 168), (232, 200, 136), (208, 168, 112), (160, 120, 80)], wall=wall)
    m.to('low')
    W = m.w * 16
    for x in range(0, W, 8):
        m.r(x, 0, 8, wall * 16 - 3, OAK[0]); m.r(x, 0, 1, wall * 16 - 3, WHITE[0]); m.r(x + 6, 0, 1, wall * 16 - 3, OAK[1]); m.r(x + 7, 0, 1, wall * 16 - 3, OAK[2])
        m.r(x, 8 + x // 8 % 2 * 10, 7, 1, OAK[1])
    for x in range(0, W, 8):                             # the thatch hangs in
        m.r(x, 0, 8, 3, OAK[2]); m.r(x + 1, 3, 2, 2, OAK[2]); m.r(x + 5, 3, 1, 1, OAK[2])
    y = wall * 16
    m.r(0, y - 3, W, 3, WALNUT[1]); m.r(0, y - 3, W, 1, WALNUT[0]); m.r(0, y - 1, W, 1, WALNUT[3])
    m.to('mid')


def sea_window(m, x, y, c):
    m.to('low')
    m.r(x, y, 28, 18, LINE); m.r(x + 6, y + 1, 16, 16, BLUE[0]); m.r(x + 6, y + 9, 16, 8, BLUE[2]); m.r(x + 8, y + 11, 5, 1, WHITE[0]); m.r(x + 15, y + 14, 4, 1, WHITE[0]); m.r(x + 16, y + 3, 4, 4, GOLD[0])
    for a in (x + 1, x + 23):
        m.r(a, y + 1, 4, 16, c[1]); m.r(a, y + 1, 4, 1, c[0])
        for j in (4, 8, 12):
            m.r(a, y + j, 4, 1, c[2])
    m.to('mid')


def net(m, x, y):
    """a fishing net with shells on the wall, 32 x 22"""
    m.to('low')
    for i in range(0, 32, 4):
        d = min(i, 28 - i) // 3
        for j in range(0, 12 + d, 2):
            m.dots([(x + i + j // 2 % 4, y + j), (x + i + 3 - j // 2 % 4, y + j)], WALNUT[2])
    m.r(x, y, 32, 1, WALNUT[1]); m.r(x + 8, y + 9, 4, 4, RED[1]); m.r(x + 20, y + 6, 4, 4, GOLD[1]); m.r(x + 21, y + 6, 1, 1, WHITE[0]); m.r(x + 9, y + 9, 1, 1, WHITE[0])
    m.to('mid')


def hammock(m, x, y, c):
    """48 x 30, between two posts"""
    for a in (x, x + 43):
        m.r(a, y, 5, 30, LINE); m.r(a + 1, y + 1, 3, 28, WALNUT[1]); m.r(a + 1, y + 1, 1, 28, WALNUT[0])
    for i in range(38):
        h = round(11 * (1 - ((i - 18.5) / 18.5) ** 2))
        m.r(x + 5 + i, y + 7 + h, 1, 8, LINE); m.r(x + 5 + i, y + 8 + h, 1, 6, c[1] if i // 4 % 2 else WHITE[0]); m.r(x + 5 + i, y + 13 + h, 1, 1, c[2] if i // 4 % 2 else WHITE[2])


def mat(m, x, y, w, h, c):
    """a woven mat"""
    m.to('low')
    m.r(x, y, w, h, OAK[2]); m.r(x + 1, y + 1, w - 2, h - 2, OAK[0])
    for j in range(y + 3, y + h - 3, 4):
        m.r(x + 1, j, w - 2, 1, OAK[1])
    m.r(x + 1, y + 3, w - 2, 2, c[1]); m.r(x + 1, y + h - 5, w - 2, 2, c[1])
    m.to('mid')


def surfboard(m, x, y, c):
    m.d.ellipse((x, y, x + 9, y + 38), fill=LINE); m.d.ellipse((x + 1, y + 1, x + 8, y + 37), fill=c[1]); m.r(x + 4, y + 2, 2, 35, WHITE[0]); m.r(x + 2, y + 14, 6, 3, c[2])


def family():
    m = Room(10, 8)
    bamboo(m)
    sea_window(m, 34, 7, BLUE); sea_window(m, 98, 7, BLUE); clock(m, 74, 8)
    counter(m, 0, 20, 32); m.solid(0, 2, 2, 1)
    hammock(m, 112, 34, RED); m.solid(7, 3, 3, 1); m.solid(7, 2); m.solid(9, 2)
    mat(m, 40, 58, 64, 44, MINT); table(m, 56, 64, 32, 28, WHITE); plate(m, 60, 67, 'cake'); mug(m, 76, 70, BLUE); m.solid(3, 4, 3, 1); m.solid(3, 5, 3, 1)
    plant(m, 144, 96, BLUE); m.solid(9, 6, 1, 2); plant(m, 0, 96, RED); m.solid(0, 6, 1, 2)
    exit_mat(m, 3, BLUE)
    return m


def fishers():
    m = Room(10, 8)
    bamboo(m)
    net(m, 14, 6); sea_window(m, 66, 7, MINT); net(m, 114, 6)
    barrel(m, 0, 28, BLUE); barrel(m, 16, 28, GOLD); m.solid(0, 2, 2, 1)
    goods(m, 112, 20, 48, ('box', 'berry', 'potion')); m.solid(7, 2, 3, 1); m.solid(7, 3, 3, 1)
    mat(m, 48, 60, 64, 36, BLUE)
    hammock(m, 0, 66, BLUE); m.solid(0, 5, 3, 1); m.solid(0, 4); m.solid(2, 4)
    barrel(m, 144, 100, RED); m.solid(9, 6, 1, 2)
    exit_mat(m, 3, MINT)
    return m


def surfers():
    m = Room(10, 8)
    bamboo(m)
    sea_window(m, 66, 7, PINK); garland(m, 0, 60, 4)
    surfboard(m, 6, 8, RED); surfboard(m, 20, 8, MINT); surfboard(m, 34, 8, BLUE); m.solid(0, 2, 3, 1)
    m.box(112, 8, 32, 16, LEAF[3], round=1); m.r(116, 11, 14, 1, WHITE[0]); m.r(116, 15, 20, 1, WHITE[0]); m.r(116, 19, 9, 1, WHITE[0])
    sofa(m, 48, 62, 48, PINK); m.solid(3, 4, 3, 2)
    plant(m, 144, 28, BLUE); m.solid(9, 2, 1, 2)
    tv(m, 112, 22); m.solid(7, 2, 2, 1)
    mat(m, 112, 72, 40, 40, PINK); m.d.ellipse((120, 80, 143, 102), fill=RED[2]); m.d.ellipse((120, 79, 143, 100), fill=RED[1]); m.r(126, 82, 6, 2, RED[0])   # a beanbag
    m.solid(7, 5, 2, 1)
    plant(m, 0, 96, RED); m.solid(0, 6, 1, 2)
    exit_mat(m, 3, PINK)
    return m


ROOMS.update(palm1=family, palm2=fishers, palm3=surfers)


if __name__ == '__main__':
    for i in (1, 2, 3):
        make_island.build_room('palm%d' % i, 'TmPalmHut%d' % i, 'tm_palm_hut%d' % i, 'LAYOUT_TM_PALM_HUT%d' % i)
        if len(sys.argv) > 1:
            m = ROOMS['palm%d' % i]()
            im = m.low.convert('RGBA') if hasattr(m, 'low') else None
            for k in ('mid', 'top'):
                if im and hasattr(m, k):
                    im.alpha_composite(getattr(m, k))
            im and im.resize((im.width * 3, im.height * 3), 0).save('%s/palm%d.png' % (sys.argv[1], i))
