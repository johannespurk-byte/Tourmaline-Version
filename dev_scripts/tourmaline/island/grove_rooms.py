"""Tourmaline: the POKeMON CENTER and the POKeMART of MOSSGROVE, built from logs: their rooms (used by make_island.py) and
   what they look like from outside (used by make_world.py)"""
from home_art import *
import island_art as art

STONE = [(224, 224, 216), (184, 184, 184), (144, 144, 152), (96, 96, 112)]


def logs(m, wall=2, wood=OAK):
    """walls of round logs above a floor of planks, with moss in the gaps"""
    shell(m, wood[1], wood[1], lambda x, y: False, wood=[(240, 216, 168), (224, 192, 136), (200, 160, 112), (152, 112, 80)], wall=wall)
    m.to('low')
    W = m.w * 16
    for y in range(0, wall * 16 - 3, 8):
        m.r(0, y, W, 8, WALNUT[1]); m.r(0, y + 1, W, 2, WALNUT[0]); m.r(0, y + 6, W, 1, WALNUT[2]); m.r(0, y + 7, W, 1, WALNUT[3])
        for x in range((y * 5) % 48, W, 48):
            m.r(x, y + 4, 9, 1, WALNUT[2]); m.r(x + 20, y + 7, 6, 1, LEAF[2]); m.r(x + 21, y + 6, 3, 1, LEAF[1])
    y = wall * 16
    m.r(0, y - 3, W, 3, WALNUT[2]); m.r(0, y - 3, W, 1, WALNUT[0]); m.r(0, y - 1, W, 1, WALNUT[3])
    m.to('mid')


def ivy(m, x0, x1, y=0):
    """green leaves along the ceiling"""
    m.to('low')
    for x in range(x0, x1, 4):
        n = 3 + (x * 7 // 4) % 4
        m.r(x, y, 4, n, LEAF[2]); m.r(x, y, 3, max(1, n - 2), LEAF[1])
        if x // 4 % 5 == 2:
            m.r(x + 1, y + n - 1, 2, 2, PINK[1])
    m.to('mid')


def round_window(m, cx, cy, r=10):
    m.to('low')
    m.d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=LINE); m.d.ellipse((cx - r + 1, cy - r + 1, cx + r - 1, cy + r - 1), fill=OAK[0])
    m.d.ellipse((cx - r + 3, cy - r + 3, cx + r - 3, cy + r - 3), fill=BLUE[0])
    m.d.pieslice((cx - r + 3, cy - r + 3, cx + r - 3, cy + r - 3), 10, 170, fill=LEAF[1])
    m.r(cx, cy - r + 3, 1, 2 * r - 5, OAK[2]); m.r(cx - r + 3, cy, 2 * r - 5, 1, OAK[2])
    m.to('mid')


def lantern(m, x, y):
    m.to('low')
    m.r(x + 3, y, 2, 4, LINE); m.r(x + 1, y + 4, 6, 1, LINE); m.r(x, y + 5, 8, 8, LINE); m.r(x + 1, y + 6, 6, 6, GOLD[1]); m.r(x + 2, y + 7, 3, 3, GOLD[0]); m.r(x + 1, y + 13, 6, 1, LINE)
    m.to('mid')


def toadstool(m, x, y, c=RED):
    """a seat, 16x16"""
    m.r(x + 5, y + 8, 6, 7, LINE); m.r(x + 6, y + 8, 4, 6, WHITE[0]); m.r(x + 9, y + 8, 1, 6, WHITE[2])
    m.d.ellipse((x + 1, y + 1, x + 14, y + 11), fill=LINE); m.d.ellipse((x + 2, y + 2, x + 13, y + 10), fill=c[1]); m.r(x + 4, y + 9, 8, 1, c[2]); m.r(x + 5, y + 2, 4, 1, c[0])
    for a, b in ((4, 5), (9, 4), (7, 7)):
        m.r(x + a, y + b, 2, 2, WHITE[0])


def stump_table(m, x, y, w=32, h=30):
    m.r(x + 2, y + 10, w - 4, h - 12, LINE); m.d.ellipse((x + 2, y + h - 12, x + w - 3, y + h - 1), fill=LINE)
    m.r(x + 3, y + 10, w - 6, h - 14, WALNUT[1]); m.d.ellipse((x + 3, y + h - 12, x + w - 4, y + h - 2), fill=WALNUT[1])
    for a in range(6, w - 6, 5):
        m.r(x + a, y + 14, 1, h - 18, WALNUT[2])
    m.d.ellipse((x, y, x + w - 1, y + 19), fill=LINE); m.d.ellipse((x + 1, y + 1, x + w - 2, y + 18), fill=OAK[1])
    m.d.ellipse((x + 4, y + 3, x + w - 5, y + 16), fill=OAK[0]); m.d.arc((x + 7, y + 5, x + w - 8, y + 14), 0, 360, fill=OAK[2]); m.d.arc((x + 11, y + 7, x + w - 12, y + 12), 0, 360, fill=OAK[2])


def fireplace(m, x, y):
    """32 x 46"""
    m.box(x + 5, y, 22, 14, STONE[1], round=0)
    m.box(x, y + 12, 32, 34, STONE[1], round=2)
    for j, r in enumerate(range(y + 2, y + 44, 6)):
        a, b = (x + 6, x + 26) if r < y + 12 else (x + 1, x + 31)
        for i in range(a + (j % 2) * 4, b - 5, 9):
            m.r(i, r, 7, 4, STONE[0]); m.r(i, r + 4, 8, 1, STONE[2])
    m.box(x - 1, y + 14, 34, 5, WALNUT[1]); m.r(x, y + 15, 32, 1, WALNUT[0])
    m.d.ellipse((x + 5, y + 23, x + 26, y + 40), fill=LINE); m.r(x + 5, y + 32, 22, 12, LINE)
    m.d.ellipse((x + 10, y + 28, x + 21, y + 43), fill=RED[1]); m.d.ellipse((x + 12, y + 32, x + 19, y + 43), fill=GOLD[2]); m.d.ellipse((x + 14, y + 36, x + 18, y + 43), fill=GOLD[0])
    m.r(x + 8, y + 41, 16, 2, WALNUT[1]); m.r(x + 3, y + 44, 26, 1, STONE[3])
    m.r(x + 5, y + 9, 5, 5, LINE); m.r(x + 6, y + 10, 3, 3, BLUE[1]); m.r(x + 6, y + 7, 3, 3, LEAF[1]); m.r(x + 22, y + 10, 3, 4, WHITE[0]); m.r(x + 23, y + 8, 1, 2, GOLD[1])


def bar(m, x, y, w, front=RED):
    """a counter 18 pixels high: a board of light wood on a front of little logs"""
    m.box(x, y, w, 8, OAK[0], round=1); m.r(x + 1, y + 5, w - 2, 2, OAK[1])
    m.r(x, y + 7, w, 11, LINE); m.r(x + 1, y + 8, w - 2, 9, WALNUT[1])
    for i in range(x + 1, x + w - 1, 6):
        m.r(i, y + 8, 1, 9, WALNUT[0]); m.r(i + 5, y + 8, 1, 9, WALNUT[2])
    m.r(x + 1, y + 11, w - 2, 3, front[1]); m.r(x + 1, y + 11, w - 2, 1, front[0])


def pokeball(m, cx, cy, r, c=RED):
    m.d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=LINE); m.d.pieslice((cx - r + 1, cy - r + 1, cx + r - 1, cy + r - 1), 180, 360, fill=c[1])
    m.d.pieslice((cx - r + 1, cy - r + 1, cx + r - 1, cy + r - 1), 0, 180, fill=WHITE[0])
    m.r(cx - r, cy - r // 8, 2 * r + 1, max(1, r // 4), LINE); q = max(1, r // 3)
    m.d.ellipse((cx - q, cy - q, cx + q, cy + q), fill=LINE); m.d.ellipse((cx - q + 1 + (r > 9), cy - q + 1 + (r > 9), cx + q - 1 - (r > 9), cy + q - 1 - (r > 9)), fill=WHITE[0])


def center_room():
    """The nurse, the counter and the machine have to be where they are in every POKeMON CENTER: the balls and the
       picture on the screen are sprites that the healing effect puts there."""
    m = Room(14, 10)
    logs(m)
    ivy(m, 0, m.w * 16)
    m.to('low')                                          # the rug: moss with a POKe BALL
    m.d.ellipse((66, 84, 157, 143), fill=LEAF[3]); m.d.ellipse((67, 85, 156, 142), fill=LEAF[1]); m.d.ellipse((71, 88, 152, 139), fill=LEAF[2]); m.d.ellipse((74, 91, 149, 136), fill=LEAF[1])
    pokeball(m, 112, 113, 19)
    m.to('mid')
    # behind the counter
    m.box(78, 12, 36, 34, STONE[1], round=2); m.r(80, 14, 32, 2, STONE[0]); m.box(84, 24, 22, 20, GREY[3], round=2); m.r(86, 26, 18, 16, GREY[2])   # the machine
    m.r(80, 40, 3, 3, LEAF[1]); m.r(109, 18, 3, 3, RED[1]); m.r(109, 23, 3, 3, GOLD[1]); m.r(109, 28, 3, 3, LEAF[1])
    m.to('low'); m.box(110, 6, 28, 20, GREY[2], round=2); m.r(112, 8, 24, 16, LINE); m.r(113, 9, 22, 14, GREY[3]); m.to('mid')                          # the screen
    m.box(130, 26, 26, 20, WALNUT[1]); m.r(131, 27, 24, 2, WALNUT[0])                                                                                  # medicine
    for i, c in enumerate((RED, BLUE, GOLD, LEAF, PINK)):
        m.r(132 + i * 5, 31, 3, 5, c[1]); m.r(132 + i * 5, 30, 3, 1, WHITE[0]); m.r(132 + (4 - i) * 5, 39, 3, 4, c[1])
    m.r(131, 36, 24, 1, WALNUT[3])
    m.r(64, 28, 14, 24, LINE); m.r(65, 28, 12, 22, OAK[1]); m.r(65, 28, 12, 1, OAK[0])                                                                 # the sides of the counter
    m.r(156, 28, 5, 24, LINE); m.r(157, 28, 3, 22, OAK[1])
    bar(m, 64, 45, 97)
    m.box(101, 46, 22, 5, WHITE[0]); m.r(103, 48, 18, 1, PINK[1])
    pokeball(m, 72, 44, 5); pokeball(m, 153, 44, 5)
    m.solid(4, 2, 3, 1); m.solid(8, 2, 2, 1); m.solid(4, 3, 6, 1); m.solid(7, 3, 1, 1, 'C')
    # around it
    fireplace(m, 14, 2); m.solid(1, 2, 2, 1); plant(m, 48, 16, RED); m.solid(3, 2, 1, 1)
    m.box(161, 10, 19, 24, WALNUT[1], round=1); m.r(162, 11, 17, 2, WALNUT[0]); m.r(163, 14, 15, 11, LINE); m.r(164, 15, 13, 9, BLUE[2]); m.r(165, 16, 8, 1, WHITE[0]); m.r(165, 18, 10, 1, BLUE[0]); m.r(165, 20, 6, 1, WHITE[0])
    m.r(162, 27, 17, 4, WHITE[1]); m.r(164, 28, 13, 1, GREY[2])                                                                                        # the PC
    wall_door(m, 12); lantern(m, 182, 9); lantern(m, 212, 9)
    # where the travellers sit
    stump_table(m, 22, 96); m.solid(1, 6, 3, 2); m.r(28, 100, 6, 5, LINE); m.r(29, 101, 4, 3, BLUE[1]); m.r(38, 103, 9, 5, WHITE[0]); m.r(40, 104, 5, 2, RED[1])
    toadstool(m, 0, 98); m.solid(0, 6)
    m.box(176, 98, 46, 28, WALNUT[1], round=2); m.r(178, 100, 42, 12, WALNUT[3])                                                                         # a planter with berries
    for i, c in enumerate((RED, BLUE, PINK, GOLD)):
        x = 180 + i * 10
        m.d.ellipse((x - 2, 90, x + 8, 104), fill=LEAF[3]); m.d.ellipse((x - 1, 91, x + 7, 102), fill=LEAF[1]); m.r(x + 1, 94, 3, 3, c[1]); m.r(x + 4, 98, 3, 3, c[1]); m.r(x + 1, 94, 1, 1, c[0])
    for i in range(178, 220, 7):
        m.r(i, 114, 1, 10, WALNUT[2])
    m.solid(11, 6, 3, 2)
    plant(m, 0, 128, RED); m.solid(0, 8, 1, 2); plant(m, 208, 128, RED); m.solid(13, 8, 1, 2)
    exit_mat(m, 6, RED)
    return m


def goods(m, x, y, w, kinds, wood=WALNUT):
    """a shelf 38 high; every board with goods of one kind"""
    m.box(x, y, w, 38, wood[1], round=1); m.r(x + 1, y + 1, w - 2, 2, wood[0])
    for r, k in enumerate(kinds):
        yy = y + 4 + r * 11
        m.r(x + 2, yy, w - 4, 9, wood[3])
        for n, i in enumerate(range(x + 3, x + w - 8, 8)):
            if k == 'ball':
                c = (RED, BLUE, LEAF)[n % 3]
                m.r(i + 1, yy + 2, 5, 7, LINE); m.r(i, yy + 3, 7, 5, LINE); m.r(i + 1, yy + 3, 5, 2, c[1]); m.r(i + 1, yy + 6, 5, 2, WHITE[0]); m.r(i + 3, yy + 5, 1, 1, WHITE[0])
            elif k == 'potion':
                c = (LILAC, GOLD, PINK)[n % 3]
                m.r(i + 1, yy + 3, 5, 6, c[2]); m.r(i + 1, yy + 3, 2, 5, c[0]); m.r(i + 2, yy + 1, 3, 2, WHITE[0])
            elif k == 'berry':
                c = (RED, GOLD, BLUE)[n % 3]
                m.r(i, yy + 5, 7, 4, OAK[1]); m.r(i, yy + 6, 7, 1, OAK[2]); m.r(i + 1, yy + 2, 5, 3, c[1]); m.r(i + 1, yy + 2, 1, 1, c[0])
            else:
                c = (MINT, RED, BLUE)[n % 3]
                m.r(i, yy + 2, 7, 7, c[2]); m.r(i, yy + 2, 7, 2, c[0]); m.r(i + 2, yy + 5, 3, 2, WHITE[0])
        m.r(x + 1, yy + 9, w - 2, 1, wood[0]); m.r(x + 1, yy + 10, w - 2, 1, wood[2])
    m.r(x + 1, y + 36, w - 2, 1, wood[3])


def barrel(m, x, y, c):
    m.box(x + 1, y + 4, 14, 19, WALNUT[1], round=2); m.r(x + 2, y + 9, 12, 1, GREY[3]); m.r(x + 2, y + 18, 12, 1, GREY[3]); m.r(x + 5, y + 10, 1, 8, WALNUT[2]); m.r(x + 10, y + 10, 1, 8, WALNUT[2])
    m.d.ellipse((x + 1, y, x + 14, y + 8), fill=LINE); m.d.ellipse((x + 2, y + 1, x + 13, y + 7), fill=c[2])
    for a, b in ((3, 3), (7, 1), (10, 3), (6, 4)):
        m.r(x + a, y + b, 3, 3, c[1]); m.r(x + a, y + b, 1, 1, c[0])


def mart_room():
    m = Room(12, 9)
    logs(m)
    ivy(m, 0, m.w * 16)
    rug(m, 100, 104, 72, 30, BLUE, GOLD[1])
    # the counter around the clerk
    m.r(32, 40, 16, 34, LINE); m.r(33, 40, 14, 32, OAK[0]); m.r(43, 40, 4, 32, OAK[1]); m.r(33, 72, 14, 1, OAK[2])
    bar(m, 0, 66, 48, BLUE)
    m.box(34, 28, 13, 13, GREY[1], round=1); m.r(36, 30, 9, 5, LINE); m.r(37, 31, 7, 3, LEAF[0]); m.r(36, 37, 9, 2, WHITE[0])
    m.box(35, 58, 9, 6, BLUE[1]); m.r(36, 59, 7, 1, BLUE[0]); m.r(4, 66, 12, 5, WHITE[0]); m.r(6, 68, 8, 1, GREY[2]); pokeball(m, 25, 67, 4)
    m.solid(2, 2, 1, 1); m.solid(2, 3, 1, 1, 'C'); m.solid(0, 4, 3, 1)
    m.solid(2, 4, 1, 1)
    # along the wall
    round_window(m, 20, 17); lantern(m, 38, 8); lantern(m, 62, 8); clock(m, 78, 9)
    goods(m, 96, 9, 48, ('ball', 'potion', 'box')); goods(m, 144, 9, 48, ('potion', 'ball', 'berry')); m.solid(6, 2, 6, 1)
    # in the middle and on the right
    goods(m, 96, 58, 48, ('berry', 'box', 'potion'), OAK); m.solid(6, 4, 3, 2)
    barrel(m, 176, 56, RED); barrel(m, 176, 76, GOLD); barrel(m, 176, 96, BLUE); m.solid(11, 4, 1, 3)
    plant(m, 0, 112, BLUE); m.solid(0, 7, 1, 2)
    m.box(174, 121, 18, 20, OAK[1]); m.r(175, 122, 16, 2, OAK[0]); m.r(176, 126, 14, 1, OAK[2]); m.r(176, 133, 14, 1, OAK[2]); m.r(182, 123, 2, 17, OAK[2]); m.solid(11, 8)
    exit_mat(m, 3, BLUE)
    return m


ROOMS.update(center=center_room, mart=mart_room)


# ------------------------------------------------------------------ from outside

def cabin(roof, sign):
    """5 x 5 cells, the door is in the middle: a house of logs with a mossy roof and a big sign"""
    p = art.Pic(80, 80)
    p.im.alpha_composite(art.house(5, roof, roof, chimney=False))
    for y in range(49, 79, 6):                           # logs instead of plaster
        for x, w in ((4, 28), (48, 28)):
            p.r(x, y, w, 6, WALNUT[1]); p.r(x, y, w, 1, WALNUT[0]); p.r(x, y + 5, w, 1, WALNUT[2])
    for x in (4, 72):
        for y in range(49, 79, 6):
            p.r(x, y, 4, 5, OAK[1]); p.r(x + 1, y + 1, 2, 3, OAK[2])
    p.r(4, 78, 28, 1, WALNUT[2]); p.r(48, 78, 28, 1, WALNUT[2])
    for x in (13, 53):
        art.window(p, x, 54, roof)
    for x, y, w in ((3, 38, 14), (10, 20, 9), (60, 30, 13), (66, 42, 12), (20, 42, 8), (52, 11, 10)):   # moss
        p.r(x + 1, y, w - 2, 4, LEAF[2]); p.r(x, y + 1, w, 2, LEAF[2]); p.r(x + 1, y, w - 4, 2, LEAF[1])
    sign(p)
    return p.im


def center_house():
    def sign(p):
        pokeball(p, 40, 31, 13)
        p.r(20, 45, 40, 9, LINE); p.r(21, 46, 38, 7, WHITE[0])
        p.r(39, 47, 2, 5, RED[1]); p.r(37, 48, 6, 3, RED[1]); p.r(24, 49, 9, 1, RED[1]); p.r(47, 49, 9, 1, RED[1])
    return cabin(RED, sign)


def mart_house():
    def sign(p):
        p.box(24, 17, 33, 27, OAK[0], round=2); p.r(26, 40, 29, 2, OAK[1])
        p.r(30, 26, 21, 13, LINE); p.r(31, 27, 19, 11, BLUE[1]); p.r(31, 27, 19, 2, BLUE[0]); p.r(35, 20, 11, 7, LINE); p.r(37, 22, 7, 5, OAK[0])   # a shopping bag
        pokeball(p, 40, 33, 4, BLUE)
    return cabin(BLUE, sign)
