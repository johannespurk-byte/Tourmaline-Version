#!/usr/bin/env python3
"""Draws the battle interface of Tourmaline: health boxes, bars, status pills, the text panel, the
little buttons at the edge and the ability popup. Run it from the main folder, then make.

The buttons of the action and the move menu are not pictures, src/tourmaline/battle_menu.c draws them.
"""
import struct
from PIL import Image

D = 'graphics/battle_interface/'

# ---------------------------------------------------------------------------------- colours
# the health boxes. 12-15 get the colour of the status of battler 0-3 in the game
BOX = [(0, 0, 0), (250, 250, 255), (22, 27, 48), (8, 10, 22), (52, 62, 100), (72, 226, 214), (28, 112, 132), (12, 15, 30),
       (132, 236, 255), (255, 104, 124), (255, 150, 176), (92, 190, 255), (0, 0, 255), (0, 255, 0), (255, 0, 0), (255, 255, 0)]
SLAB, TRACK, CYAN, CYAN_D, DARK, CORAL = 2, 4, 5, 6, 7, 9
# the bars and the balls of the ball tray
BAR = [(0, 0, 0), (200, 240, 255), (255, 255, 255), (196, 204, 226), (120, 128, 160), (46, 54, 90), (8, 10, 22), (255, 176, 190),
       (255, 84, 112), (206, 40, 84), (136, 255, 190), (44, 214, 138), (255, 230, 110), (246, 168, 40), (255, 128, 110), (226, 46, 74)]
# text panel: 0 = free, 1 = text, 6 = shadow of the text, 15 = the panel
PANEL = [(22, 27, 48), (250, 250, 255), (255, 92, 92), (82, 98, 156), (106, 139, 189), (255, 255, 255), (5, 6, 15), (213, 215, 228),
         (44, 54, 92), (72, 226, 214), (88, 176, 236), (120, 132, 244), (176, 104, 232), (232, 96, 176), (30, 37, 64), (22, 27, 48)]
# small menus (yes/no, level up): 5 = cursor
MENU = [(0, 0, 0), (12, 15, 30), (28, 112, 132), (72, 226, 214), (12, 15, 30), (22, 27, 48), (80, 70, 120), (44, 54, 92),
        (90, 82, 82), (72, 226, 214), (132, 236, 255), (52, 62, 100), (240, 240, 248), (72, 226, 214), (28, 112, 132), (22, 27, 48)]
# the popups and the buttons at the edge. 7 = name, 9 = ability, 1 = shadow
POP = [(1, 177, 91), (8, 10, 22), (22, 27, 48), (40, 49, 84), (8, 10, 22), (72, 226, 214), (190, 200, 224), (250, 250, 255),
       (255, 224, 96), (255, 226, 120), (120, 132, 168), (52, 62, 100), (28, 112, 132), (214, 220, 236), (132, 140, 160), (132, 236, 255)]


def image(w, h, pal, fill=0):
    im = Image.new('P', (w, h), fill)
    im.putpalette([c for p in pal for c in p])
    return im


def save(im, name):
    im.save(D + name + '.png', bits=4)


def jasc(name, pal):
    open(D + name, 'w', newline='').write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % p for p in pal))


# 3x5 letters for the pills

GLYPH = {
    'A': ('010', '101', '111', '101', '101'), 'B': ('110', '101', '110', '101', '110'), 'D': ('110', '101', '101', '101', '110'),
    'E': ('111', '100', '110', '100', '111'), 'F': ('111', '100', '110', '100', '100'), 'G': ('011', '100', '101', '101', '011'),
    'I': ('111', '010', '010', '010', '111'), 'L': ('100', '100', '100', '100', '111'), 'N': ('1001', '1101', '1011', '1001', '1001'),
    'O': ('111', '101', '101', '101', '111'), 'P': ('110', '101', '110', '100', '100'), 'R': ('110', '101', '110', '101', '101'),
    'S': ('011', '100', '010', '001', '110'), 'T': ('111', '010', '010', '010', '010'), 'Z': ('111', '001', '010', '100', '111'),
    'M': ('10001', '11011', '10101', '10001', '10001'), 'V': ('101', '101', '101', '101', '010'), 'U': ('101', '101', '101', '101', '111'),
}


def word(im, x, y, text, color, shadow=None):
    for ch in text:
        g = GLYPH[ch]
        for v, row in enumerate(g):
            for u, bit in enumerate(row):
                if bit == '1':
                    if shadow is not None and im.getpixel((x + u, y + v + 1)) != color:
                        im.putpixel((x + u, y + v + 1), shadow)
                    im.putpixel((x + u, y + v), color)
        x += len(g[0]) + 1
    return x


def width(text):
    return sum(len(GLYPH[c][0]) + 1 for c in text) - 1


# ---------------------------------------------------------------------------- health boxes
def box_player(h, top, bottom, height, exp):
    """A slab that grows out of the right edge of the screen. Its left edge is slanted."""
    im = image(128, height, BOX)
    for y in range(top, bottom + 1):
        left = 13 - (y - top) * 9 // (bottom - top)
        for x in range(left, 128):
            k = x - left
            c = DARK if k == 0 else CYAN if k < 3 else CYAN_D if k == 3 else SLAB
            if y == top:
                c = DARK
            elif y == top + 1 and k > 3:
                c = TRACK
            elif y == bottom:
                c = DARK
            elif y == bottom - 1 and k > 3:
                c = CYAN_D
            im.putpixel((x, y), c)
    return im


def box_foe(top, bottom, height):
    """The same from the left edge, in the colour of the foes."""
    im = image(128, height, BOX)
    for y in range(top, bottom + 1):
        right = 104 - (y - top) * 9 // (bottom - top)
        for x in range(0, right + 1):
            k = right - x
            c = DARK if k == 0 else CORAL if k < 3 else DARK if k == 3 else SLAB
            if y == top:
                c = DARK
            elif y == top + 1 and k > 3:
                c = TRACK
            elif y == bottom:
                c = DARK
            elif y == bottom - 1 and k > 3:
                c = TRACK
            im.putpixel((x, y), c)
    return im


def cap(im, x, y):
    """The right end of a bar: the bar itself is a sprite in front of the box"""
    for v in range(2, 6):
        im.putpixel((x, y + v), DARK)
    return im


def tile(im, x, y):
    return im.crop((x, y, x + 8, y + 8))


def boxes():
    p = box_player(40, 3, 39, 64, True)
    cap(p, 96, 16)
    for x in (31, 96):  # the ends of the EXP bar
        for v in (2, 3, 4):
            p.putpixel((x, 32 + v), DARK)
    save(p, 'healthbox_singles_player')
    save(cap(box_foe(3, 26, 32), 88, 16), 'healthbox_singles_opponent')
    large = box_foe(3, 33, 64)
    save(cap(large, 88, 16), 'healthbox_singles_opponent_large')
    pd, od = box_player(25, 3, 26, 32, False), box_foe(3, 26, 32)
    save(tile(pd, 96, 16), 'healthbox_doubles_player_frameend')
    save(tile(od, 88, 16), 'healthbox_doubles_opponent_frameend')
    cap(pd, 96, 16), cap(od, 88, 16)
    save(tile(pd, 96, 16), 'healthbox_doubles_player_frameend_bar')
    save(tile(od, 88, 16), 'healthbox_doubles_opponent_frameend_bar')
    save(pd, 'healthbox_doubles_player')
    save(od, 'healthbox_doubles_opponent')
    save(box_player(40, 3, 36, 64, False), 'healthbox_safari')


HEART = ('.66.66.', '6786876', '6888886', '6888896', '.68896.', '..696..', '...6...')


def hp_tile(im, x, filled, light, dark):
    for u in range(8):
        on = u < filled
        for y, (a, b) in enumerate(((0, 0), (6, 6), (light, 5), (light, 5), (dark, 5), (dark, 5), (6, 6), (0, 0))):
            im.putpixel((x + u, y), a if on else b)


def bars():
    im = image(96, 8, BAR)
    for y, row in enumerate(HEART):
        for x, c in enumerate(row):
            if c != '.':
                im.putpixel((14 + x, y), int(c, 16))
    for y in range(2, 6):
        im.putpixel((23, y), 6)
    for i in range(9):
        hp_tile(im, 24 + i * 8, i, 10, 11)
    save(im, 'hpbar')
    im = image(144, 8, BAR)
    for i in range(9):
        hp_tile(im, i * 8, i, 12, 13)
        hp_tile(im, 72 + i * 8, i, 14, 15)
    save(im, 'hpbar_anim')
    im = image(8, 8, BAR)
    for y in range(2, 6):
        im.putpixel((7, y), 6)
    save(im, 'misc_frameend')
    im = image(72, 8, BOX)
    for i in range(9):
        for u in range(8):
            fill = (8, 11) if u < i else (TRACK, TRACK)
            for y, c in enumerate((SLAB, DARK, *fill, DARK, SLAB, CYAN_D, DARK)):
                im.putpixel((i * 8 + u, y), c)
    save(im, 'expbar')
    im = image(88, 8, BOX, SLAB)
    for x in range(24):
        for y in range(8):
            im.putpixel((x, y), 0)
    save(im, 'misc')


# status pills. Colour 12 is exchanged for the one of the battler in the game
PILLS = (('PSN', 'GIF'), ('PAR', 'PAR'), ('SLP', 'SLF'), ('FRZ', 'GFR'), ('BRN', 'BRT'), ('FRB', 'FRB'), ('DAZ', 'BEN'))


def pill(im, x, y, text, body):
    for v in range(8):
        for u in range(21):
            edge = (u in (0, 20)) + (v in (0, 7))
            if edge == 2:
                continue
            im.putpixel((x + u, y + v), body)
    word(im, x + (21 - width(text)) // 2, y + 1, text, 1, 3)


def status():
    for lang, suffix in ((0, ''), (1, '_de')):
        im = image(24, 56, BOX, SLAB)
        for i, names in enumerate(PILLS):
            pill(im, 1, i * 8, names[lang], 12)
        save(im, 'status' + suffix)


def tray():
    """The ball tray at the start of a trainer battle"""
    im = image(128, 8, BOX)
    for x in range(104):
        for y, c in ((4, 8), (5, CYAN), (6, CYAN_D)):
            if x > 40 or (x > 24 and (x + y) % 2) or (x > 8 and (x + y) % 4 == 0):
                im.putpixel((x, y), c)
    save(im, 'ball_status_bar')
    old = Image.open(D + 'ball_display.png')
    old.putpalette([c for p in BAR for c in p])
    save(old, 'ball_display')
    old = Image.open(D + 'ball_caught_indicator.png')
    old.putpalette([c for p in BAR for c in p])
    save(old, 'ball_caught_indicator')


# ------------------------------------------------------------------------------ text panel
def panel():
    t = image(128, 128, PANEL)

    def put(n, rows):
        for y, row in enumerate(rows):
            for x, c in enumerate(row):
                t.putpixel((n % 16 * 8 + x, n // 16 * 8 + y), c)

    S = 15
    line = lambda c: [[5 if c == 9 else c] * 8]
    # 0 = free, 1 and 2 = the cursor of the small menus
    arrow = [[5] * 8 for _ in range(16)]
    for y in range(9):
        k = min(y, 8 - y)
        for x in range(k + 2):
            arrow[3 + y][1 + x] = 3 if x < k + 1 else 2
    put(1, arrow[:8]), put(2, arrow[8:])
    # 3-11: the top edge, from turquoise over blue to violet
    for i, c in enumerate((9, 9, 10, 10, 11, 11, 12, 12, 13)):
        nxt = (9, 9, 10, 10, 11, 11, 12, 12, 13)[min(i + 1, 8)]
        rows = [[6] * 8, [c if c == nxt or (x + y) % 2 == 0 or x < 4 else nxt for x in range(8) for y in (0,)],
                [c if c == nxt or x < 4 or x % 2 else nxt for x in range(8)], [6] * 8, [14] * 8, [S] * 8, [S] * 8, [S] * 8]
        put(3 + i, rows)
    put(12, [[S] * 8] * 8)                                              # the panel
    put(13, [[S] * 8] * 5 + [[14] * 8, [6] * 8, [6] * 8])               # its bottom
    # 0x12-0x1A: a small menu, in the colours of MENU
    B, L, W = 1, 3, 5
    tl = [[0] * 8, [0, 0] + [B] * 6, [0, B, B] + [L] * 5] + [[0, B, L] + [W] * 5] * 5
    tl[3] = [0, B, L, W, W, W, W, W]
    top = [[0] * 8, [B] * 8, [L] * 8] + [[W] * 8] * 5
    left = [[0, B, L] + [W] * 5] * 8
    flip = lambda r: [list(reversed(q)) for q in r]
    bl = [[0, B, 2] + [W] * 5] * 5 + [[0, B, B] + [2] * 5, [0, 0] + [B] * 6, [0] * 8]
    bottom = [[W] * 8] * 5 + [[2] * 8, [B] * 8, [0] * 8]
    for base in (0x12, 0x22):
        for i, r in enumerate((tl, top, flip(tl), left, [[W] * 8] * 8, flip(left), bl, bottom, flip(bl))):
            put(base + i, r)
    save(t, 'textbox')
    jasc('textbox_0.pal', PANEL), jasc('textbox_1.pal', MENU)

    m = [[0] * 32 for _ in range(64)]

    def slab(y0, w):
        for x in range(w):
            m[y0][x] = 3 + min(8, x * 9 // 30)
            for y in range(1, 5):
                m[y0 + y][x] = 12
            m[y0 + 5][x] = 13

    slab(14, 32), slab(34, 32), slab(54, 32)
    open(D + 'textbox_map.bin', 'wb').write(struct.pack('<2048H', *[v for r in m for v in r]))


# --------------------------------------------------------------------- popups and edge buttons
def popup():
    im = image(128, 32, POP)
    for y in range(26):
        for x in range(104):
            if x in (0, 103) and y in (0, 25):
                continue
            edge = x in (0, 103) or y in (0, 25)
            c = 4 if edge else 3 if y < 13 else 2
            if y == 13 and not edge:
                c = 12
            if x in (1, 2, 101, 102) and not edge:
                c = 5
            im.putpixel((x, y), c)
    save(im, 'ability_pop_up')
    jasc('ability_pop_up.pal', POP)


def key(im, x, y, letter):
    for v in range(8):
        for u in range(13):
            if (u in (0, 12)) + (v in (0, 7)) < 2:
                im.putpixel((x + u, y + v), 7 if v < 7 else 10)
    word(im, x + 5, y + 1, letter, 1)


def slab_button(w, h, right, height):
    """A button that grows out of the left (or right) edge of the screen"""
    im = image(w, height, POP)
    for y in range(h):
        for x in range(w - 1 if not right else w):
            u = x if not right else w - 1 - x
            e = w - 3 - u
            if e < 0 or (e == 0 and y in (0, h - 1)):
                continue
            c = 4 if y in (0, h - 1) or e == 0 else 5 if e == 1 else 3 if y < 12 else 2
            im.putpixel((x, y), c)
    return im


def buttons():
    for side, right in (('l', False), ('r', False)):  # both stand at the left edge
        im = slab_button(32, 27, right, 32)
        dx = 1 if right else 0
        key(im, 8 + dx, 3, 'L' if side == 'l' else 'R')
        word(im, 6 + dx, 15, 'INFO', 7, 1)
        save(im, 'move_info_window_' + side)
        im = slab_button(32, 27, right, 32)  # the status of the whole battle (src/battle_info.c)
        key(im, 8 + dx, 3, 'L' if side == 'l' else 'R')
        word(im, 2 + dx, 15, 'STATUS', 7, 1)
        save(im, 'battle_status_window_' + side)
        im = slab_button(24, 32, right, 32)
        full = image(32, 32, POP)
        full.paste(im, (0, 0))
        key(full, 4, 3, 'L' if side == 'l' else 'R')
        save(full, 'last_used_ball_' + side)
        im = slab_button(24, 48, right, 48)
        full = image(32, 64, POP)
        full.paste(im, (0, 8))
        key(full, 4, 19, 'L' if side == 'l' else 'R')
        for v in range(4):  # the arrows: colour 13 lights up while choosing
            for u in range(-v, v + 1):
                full.putpixel((10 + u, 11 + v), 13)
                full.putpixel((10 + u, 52 - v), 13)
        save(full, 'last_used_ball_' + side + '_cycle')


def triggers():
    """Mega, Z and so on: the symbol stays, the slanted plate behind it becomes a dark slab"""
    light, dark, edge, slab = (123, 151, 135), (77, 105, 97), (72, 226, 214), (22, 27, 48)
    for name in ('mega', 'z_move', 'dynamax', 'tera', 'burst'):
        old = Image.open(D + name + '_trigger.png')
        pal = [tuple(old.getpalette()[i:i + 3]) for i in range(0, 48, 3)]
        if light not in pal:
            continue  # done before
        a, b = pal.index(light), pal.index(dark)
        pal[a], pal[b] = edge, slab
        im = image(32, 64, pal)
        for top in (0, 32):
            for y in range(23):
                left = 7 - y // 4
                for x in range(left, 32):
                    chosen = top and (y in (1, 21) or x - left < 3)
                    c = b if y in (0, 22) or x == left else a if x - left < 3 or chosen else b
                    im.putpixel((x, top + y), c)
            for y in range(30):
                for x in range(32):
                    c = old.getpixel((x, top + y))
                    if c not in (0, a, b) and y + 1 < 32:
                        im.putpixel((x, top + y + 1), c)
        save(im, name + '_trigger')


def banner():
    im = Image.open(D + 'level_up_banner.png')
    pal = [im.getpalette()[i:i + 3] for i in range(0, 48, 3)]
    for i, c in {2: (8, 10, 22), 3: (8, 10, 22), 4: (22, 27, 48), 5: (28, 112, 132), 6: (40, 49, 84), 7: (40, 49, 84),
                 8: (28, 112, 132), 9: (72, 226, 214), 13: (8, 10, 22), 15: (8, 10, 22)}.items():
        pal[i] = list(c)
    im.putpalette(sum(pal, []))
    save(im, 'level_up_banner')


def weather():
    im = Image.open(D + 'weather_indicators.png')
    pal = im.getpalette()[:48]
    pal += [0] * (48 - len(pal))
    for i, c in {1: (250, 250, 255), 2: (200, 212, 236), 3: (132, 236, 255), 4: (72, 130, 190), 5: (22, 27, 48), 6: (72, 226, 214)}.items():
        pal[i * 3:i * 3 + 3] = c
    im.putpalette(pal)
    save(im, 'weather_indicators')


if __name__ == '__main__':
    boxes(), bars(), status(), tray(), panel(), popup(), buttons(), triggers(), banner(), weather()
    print('battle interface drawn')
