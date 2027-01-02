#!/usr/bin/env python3
"""Tourmaline: the 32x32 icons of the start menu, drawn large and made small.
   python3 dev_scripts/tourmaline/make_menu_icons.py  ->  graphics/tourmaline_ui/icons.png (one below the other, in the order of ITEM_ in src/tourmaline_start_menu.c)"""
import numpy as np
from PIL import Image, ImageDraw

S = 8
OUT = 'graphics/tourmaline_ui/icons.png'
INK = (22, 16, 40)


class Pen:
    def __init__(self):
        self.im = Image.new('RGBA', (32 * S, 32 * S))
        self.d = ImageDraw.Draw(self.im)

    def box(self, x0, y0, x1, y1, c, r=0., ink=0):
        b = [v * S for v in (x0, y0, x1, y1)]
        self.d.rounded_rectangle(b, r * S, fill=c, outline=INK if ink else None, width=int(ink * S))

    def disc(self, x, y, r, c, ink=0):
        self.d.ellipse([(x - r) * S, (y - r) * S, (x + r) * S, (y + r) * S], fill=c, outline=INK if ink else None, width=int(ink * S))

    def poly(self, pts, c, ink=0):
        q = [(x * S, y * S) for x, y in pts]
        self.d.polygon(q, fill=c)
        if ink:
            self.d.line(q + q[:2], fill=INK, width=int(ink * S), joint='curve')

    def line(self, pts, c, w=1.):
        self.d.line([(x * S, y * S) for x, y in pts], fill=c, width=int(w * S), joint='curve')


RED, RED2, CREAM, WHITE, GREY = (232, 60, 76), (164, 30, 60), (255, 238, 206), (255, 255, 255), (150, 152, 184)
GOLD, GOLD2, GREEN, GREEN2, BLUE, BROWN = (255, 206, 84), (204, 138, 44), (76, 220, 160), (28, 140, 116), (104, 196, 255), (176, 110, 64)
PINK = (255, 128, 176)


def dex(p):
    p.box(5, 3, 27, 29, RED, 3, 1.2); p.box(6.2, 21, 25.8, 27.8, RED2, 2)
    p.disc(11, 8.6, 3.2, WHITE, 1); p.disc(11, 8.6, 1.9, BLUE)
    p.disc(17.5, 7, 1.1, GOLD); p.disc(21, 7, 1.1, GREEN)
    p.box(8.5, 13.5, 23.5, 22.5, INK, 1); p.box(9.7, 14.7, 22.3, 21.3, GREEN)
    p.line(((11, 19), (14, 16.5), (17, 18.5), (20.8, 16)), WHITE, 1)


def radar(p):
    p.disc(16, 16, 12.6, GREEN2, 1.3); p.disc(16, 16, 8.4, GREEN); p.disc(16, 16, 5, GREEN2)
    p.poly(((16, 16), (27, 11), (26, 21)), (190, 255, 220)); p.disc(16, 16, 1.8, WHITE); p.disc(10.5, 10.5, 1.6, GOLD)


def ball(p):
    p.disc(16, 16, 12.8, WHITE, 1.3)
    p.d.pieslice([4.5 * S, 4.5 * S, 27.5 * S, 27.5 * S], 180, 360, fill=RED)
    p.d.pieslice([4.5 * S, 4.5 * S, 27.5 * S, 27.5 * S], 8, 172, fill=WHITE)
    p.d.pieslice([8 * S, 7 * S, 16 * S, 15 * S], 150, 290, fill=PINK)
    p.box(4, 14.6, 28, 17.4, INK); p.disc(16, 16, 4.4, INK); p.disc(16, 16, 2.9, WHITE)


def bag(p):
    p.box(11, 2.5, 21, 11, (0, 0, 0, 0), 4, 1.6)
    p.box(5, 8, 27, 29, BROWN, 5, 1.3); p.box(6.3, 9.3, 25.7, 17, (218, 150, 88), 4)
    p.box(9, 18.5, 23, 26.5, (140, 78, 52), 2, 1); p.box(13.6, 15, 18.4, 21, GOLD, 1, 1)


def nav(p):
    p.box(7, 3, 25, 29, BLUE, 4, 1.3); p.box(9.5, 6, 22.5, 17, INK, 1); p.box(10.5, 7, 21.5, 16, (226, 250, 255))
    p.poly(((16, 8), (18.5, 14.5), (16, 13), (13.5, 14.5)), RED); p.disc(12, 22, 2, WHITE, .8); p.disc(20, 22, 2, GOLD, .8)


def card(p):
    p.box(2.5, 7, 29.5, 26, PINK, 2.5, 1.3); p.box(3.8, 8.3, 28.2, 11.6, (196, 64, 128), 1)
    p.box(5.5, 13.5, 13.5, 23, WHITE, 1, .8); p.disc(9.5, 16.8, 2, BROWN); p.d.pieslice([6.4 * S, 18.6 * S, 12.6 * S, 26 * S], 180, 360, fill=GREEN2)
    for i, w in enumerate((10, 8, 10)):
        p.box(16, 14.4 + i * 3.1, 16 + w, 15.9 + i * 3.1, WHITE)


def book(p):
    p.box(5, 3.5, 26, 28.5, (70, 110, 220), 2.5, 1.3); p.box(7, 25, 25, 27.4, CREAM, .5); p.box(5.8, 4.5, 9, 27.5, (44, 66, 158), 1)
    p.poly(((17.5, 8), (23, 13), (17.5, 20.5), (12, 13)), GREEN, .9); p.poly(((17.5, 8), (20, 13), (17.5, 20.5), (15, 13)), (200, 255, 226))


def gear(p):
    for a in range(8):
        t = a * np.pi / 4
        c, s = np.cos(t), np.sin(t)
        p.poly([(16 + c * r - s * w, 16 + s * r + c * w) for r, w in ((8, -3), (13.6, -2.2), (13.6, 2.2), (8, 3))], GREY, 1.2)
    p.disc(16, 16, 10, GREY, 1.2); p.disc(16, 16, 8.4, (190, 194, 220)); p.disc(16, 16, 4.6, INK); p.disc(16, 16, 3, GOLD)


def key(p):
    p.line(((13, 19), (27, 5)), INK, 5); p.line(((22, 10), (26.4, 14.4)), INK, 5); p.line(((18.6, 13.4), (22, 16.8)), INK, 5)
    p.disc(10.5, 21.5, 8, GOLD, 1.3); p.line(((14, 18), (26.4, 5.6)), GOLD, 2.6); p.line(((22.5, 10.5), (25.8, 13.8)), GOLD, 2.6); p.line(((19, 14), (21.5, 16.5)), GOLD2, 2.6)
    p.disc(10.5, 21.5, 3.6, INK); p.disc(10.5, 21.5, 2.4, GOLD2)


def bug(p):
    for y in (12, 17, 22):
        p.line(((5, y - 2), (16, y), (27, y - 2)), INK, 1.8)
    p.disc(16, 9, 5, GREEN2, 1.2); p.d.ellipse([8 * S, 10 * S, 24 * S, 29 * S], fill=GREEN, outline=INK, width=10); p.line(((16, 11), (16, 28)), INK, 1.2)
    p.disc(12.4, 17, 1.6, GREEN2); p.disc(19.6, 17, 1.6, GREEN2); p.disc(12.6, 23, 1.5, GREEN2); p.disc(19.4, 23, 1.5, GREEN2)


def quest(p):
    p.box(6, 5, 26, 27, CREAM, 1, 1.3); p.box(3.5, 2.8, 28.5, 7.4, (230, 192, 132), 2.2, 1.2); p.box(3.5, 24.6, 28.5, 29.2, (230, 192, 132), 2.2, 1.2)
    for i, c in enumerate((GREEN2, GREEN2, RED)):
        p.box(9, 10 + i * 4.4, 11.6, 12.6 + i * 4.4, c); p.box(13.4, 10.6 + i * 4.4, 23, 12 + i * 4.4, GREY)


def main():
    icons = []
    for f in (dex, radar, ball, bag, nav, card, book, gear, key, bug, quest):
        p = Pen(); f(p)
        a = np.asarray(p.im).astype(float)
        al = a[..., 3:] / 255
        a = (a[..., :3] * al).reshape(32, S, 32, S, 3).mean((1, 3)); al = al.reshape(32, S, 32, S).mean((1, 3))
        icons.append((a / np.maximum(al, .01)[..., None], al > .45))
    px = np.concatenate([i[m] for i, m in icons])
    q = Image.fromarray(px.astype('uint8')[None]).quantize(15, method=Image.Quantize.MEDIANCUT, kmeans=12)
    pal = np.array(q.getpalette()[:45]).reshape(15, 3)
    out = np.zeros((32 * len(icons), 32), 'uint8')
    for k, (i, m) in enumerate(icons):
        near = ((i[:, :, None] - pal) ** 2).sum(-1).argmin(-1) + 1
        out[k * 32:k * 32 + 32] = np.where(m, near, 0)
    im = Image.fromarray(out, 'P')
    im.putpalette([255, 0, 255] + [int(v) // 8 * 8 for v in pal.flatten()])
    im.save(OUT, bits=4)


if __name__ == '__main__':
    main()
