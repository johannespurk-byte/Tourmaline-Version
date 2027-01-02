#!/usr/bin/env python3
"""Tourmaline: the pictures of the new moves' battle animations.

Everything is drawn by code as brightness (0-255) and mapped to 15 shades; the colour comes from one of
the palettes below, so one picture serves every type.
Writes graphics/battle_anims/sprites/tmfx_*.png. Run from the repository root; --sheet FILE previews.
"""
import math, random, sys
from PIL import Image, ImageDraw, ImageChops

Q = 4
OUT = 'graphics/battle_anims/sprites/tmfx_%s.png'
# outline, main colour, light
PALETTES = {
    'NORMAL': ((56, 48, 40), (200, 176, 136), (255, 252, 232)), 'FIGHT': ((72, 8, 0), (224, 80, 32), (255, 232, 176)),
    'FLYING': ((32, 48, 96), (128, 176, 240), (255, 255, 255)), 'POISON': ((40, 0, 56), (168, 64, 200), (248, 208, 255)),
    'ACID': ((16, 48, 0), (136, 208, 32), (248, 255, 184)), 'GROUND': ((64, 32, 0), (208, 152, 72), (255, 240, 184)),
    'ROCK': ((40, 32, 24), (160, 136, 96), (248, 240, 208)), 'BUG': ((32, 48, 0), (160, 192, 40), (248, 255, 176)),
    'GHOST': ((16, 0, 48), (104, 72, 192), (224, 208, 255)), 'STEEL': ((32, 40, 56), (144, 160, 184), (255, 255, 255)),
    'FIRE': ((96, 0, 0), (248, 104, 0), (255, 248, 168)), 'WATER': ((0, 24, 96), (56, 136, 240), (224, 248, 255)),
    'GRASS': ((0, 48, 16), (72, 184, 64), (232, 255, 176)), 'ELECTRIC': ((104, 56, 0), (248, 200, 24), (255, 255, 224)),
    'PSYCHIC': ((88, 0, 56), (248, 80, 152), (255, 224, 240)), 'ICE': ((0, 56, 96), (104, 208, 240), (248, 255, 255)),
    'DRAGON': ((16, 0, 88), (88, 80, 248), (208, 224, 255)), 'DARK': ((8, 8, 16), (80, 64, 88), (216, 192, 224)),
    'FAIRY': ((112, 24, 72), (248, 144, 200), (255, 248, 255)), 'SOUND': ((48, 0, 80), (208, 56, 216), (184, 255, 255)),
    'GOLD': ((88, 40, 0), (240, 176, 40), (255, 255, 208)), 'RED': ((64, 0, 8), (224, 32, 48), (255, 216, 208)),
    'WHITE': ((64, 72, 96), (208, 216, 232), (255, 255, 255)), 'TEAL': ((0, 40, 56), (32, 184, 184), (224, 255, 248)),
}
T = math.tau


def ramp(name):
    a, b, c = PALETTES[name]
    out = []
    for i in range(15):
        t = i / 14
        p, q, u = (a, b, t / .55) if t < .55 else (b, c, (t - .55) / .45)
        out.append(tuple(round(x + (y - x) * u) for x, y in zip(p, q)))
    return out


class Pic:
    def __init__(s, w=64, h=64):
        s.w, s.h = w, h
        s.im = Image.new('L', (w * Q, h * Q), 0)
        s.d = ImageDraw.Draw(s.im)

    def poly(s, pts, v): s.d.polygon([(x * Q, y * Q) for x, y in pts], fill=int(v)); return s
    def line(s, pts, v, w=1): s.d.line([(x * Q, y * Q) for x, y in pts], fill=int(v), width=max(1, int(w * Q)), joint='curve'); return s
    def ell(s, x, y, r, v, ry=None):
        ry = r if ry is None else ry
        s.d.ellipse([(x - r) * Q, (y - ry) * Q, (x + r) * Q, (y + ry) * Q], fill=int(v)); return s
    def ringe(s, x, y, r, v, w=2, ry=None):
        ry = r if ry is None else ry
        s.d.ellipse([(x - r) * Q, (y - ry) * Q, (x + r) * Q, (y + ry) * Q], outline=int(v), width=int(w * Q)); return s
    def arc(s, x, y, r, a, b, v, w=2, ry=None):
        ry = r if ry is None else ry
        s.d.arc([(x - r) * Q, (y - ry) * Q, (x + r) * Q, (y + ry) * Q], a, b, fill=int(v), width=int(w * Q)); return s
    def rect(s, x, y, x2, y2, v, r=0):
        s.d.rounded_rectangle([x * Q, y * Q, x2 * Q, y2 * Q], radius=r * Q, fill=int(v)); return s
    def ball(s, x, y, r, lo=80, hi=255, ry=None, n=9):
        ry = r if ry is None else ry
        for i in range(n):
            k = i / n
            s.ell(x - r * .32 * k, y - ry * .34 * k, r * (1 - k), lo + (hi - lo) * k ** 1.2, ry * (1 - k))
        return s
    def blade(s, base, tip, w, lo=90, hi=240):
        """a double-edged blade, one side lit"""
        dx, dy = tip[0] - base[0], tip[1] - base[1]
        l = math.hypot(dx, dy); px, py = -dy / l * w / 2, dx / l * w / 2
        m = (base[0] + dx * .72, base[1] + dy * .72)
        s.poly([base, (base[0] + px, base[1] + py), (m[0] + px, m[1] + py), tip], lo)
        s.poly([base, (base[0] - px, base[1] - py), (m[0] - px, m[1] - py), tip], hi)
        return s
    def glow(s, f):
        px = s.im.load()
        for y in range(0, s.h * Q):
            for x in range(0, s.w * Q):
                v = f((x + .5) / Q, (y + .5) / Q)
                if v > px[x, y]: px[x, y] = min(255, int(v))
        return s
    def out(s, outline=True, floor=16):
        im = s.im.resize((s.w, s.h), Image.BOX)
        r = im.point(lambda v: 0 if v < floor else max(2, min(15, round(v / 17))))
        if outline:
            m, p = im.point(lambda v: 255 if v >= 60 else 0).load(), r.load()
            for y in range(s.h):
                for x in range(s.w):
                    if not m[x, y]:
                        p[x, y] = int(any(0 <= a < s.w and 0 <= b < s.h and m[a, b] for a, b in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1))))
        return r


def polar(c, r, a): return (c[0] + r * math.cos(a), c[1] + r * math.sin(a))
def star(c, n, R, r, rot=0): return [polar(c, R if i % 2 == 0 else r, rot + i * T / (2 * n)) for i in range(2 * n)]
C = (32, 32)


# ------------------------------------------------------------ 64x64, all point to the right
def lance():
    p = Pic()
    p.rect(2, 30, 38, 34, 130, 1).rect(2, 30, 38, 31.5, 210)
    p.poly([(34, 23), (40, 32), (34, 41), (30, 32)], 170).poly([(34, 23), (40, 32), (30, 32)], 230)
    p.poly([(38, 26), (63, 32), (38, 32)], 250).poly([(38, 38), (63, 32), (38, 32)], 130)
    for x in (6, 12, 18): p.line([(x, 29.5), (x + 3, 34.5)], 60, 1)
    return p.out()

def drill():
    p = Pic()
    p.poly([(6, 14), (62, 32), (6, 50)], 150)
    for i in range(6):
        x = 6 + i * 9.3; h = 18 * (1 - (x - 6) / 56); h2 = 18 * (1 - (x + 1) / 56)
        p.poly([(x, 32 - h), (x + 5, 32 - max(0, h - 1.6)), (x + 9, 32 + max(0, h2 - 1)), (x + 3, 32 + h)], 245 if i % 2 == 0 else 200)
        p.line([(x + 5, 32 - h + 1.6), (x + 9, 32 + max(0, h2 - 1))], 70, 1.2)
    p.ell(6, 32, 4, 90, 18)
    return p.out()

def ring():
    return Pic().glow(lambda x, y: 255 * max(0, 1 - abs(math.hypot(x - 32, y - 32) - 27) / 4.2) ** .8).out(False, 40)

def shock():
    """a thick shock wave, denser on the outside"""
    def f(x, y):
        r = math.hypot(x - 32, y - 32)
        return 0 if r > 31.5 else 255 * (r / 31.5) ** 5 if r > 14 else 0
    return Pic().glow(f).out(False, 34)

def wave():
    """sound waves that travel to the right"""
    p = Pic()
    for r, v, w, a in ((46, 255, 5, 38), (34, 200, 4, 36), (23, 140, 3, 32)):
        p.arc(12, 32, r, -a, a, v, w)
    return p.out()

def beam():
    def f(x, y):
        h = 10 + 1.6 * math.sin(x / 64 * T * 2) + 1.0 * math.sin(x / 64 * T * 5 + 1)
        u = abs(y - 32) / h
        return 0 if u > 1 else 255 * (1 - u) ** .6
    return Pic().glow(f).out(False, 40)

def pillar():
    def f(x, y):
        h = 23 + 2.5 * math.sin(y / 64 * T * 2) + 1.5 * math.sin(y / 64 * T * 5 + 1)
        u = abs(x - 32) / h
        return 0 if u > 1 else 255 * (1 - u) ** .7
    return Pic().glow(f).out(False, 40)

def bolt():
    p = Pic()
    p.poly([(36, 0), (22, 24), (33, 24), (18, 46), (29, 46), (20, 64), (46, 38), (34, 38), (50, 16), (38, 16), (47, 0)], 170)
    p.poly([(39, 0), (28, 22), (38, 21), (25, 44), (33, 43), (24, 60), (41, 40), (30, 40), (46, 18), (34, 19), (44, 0)], 255)
    return p.out()

def cloud():
    p = Pic()
    pts = [(20, 38, 13), (32, 28, 16), (45, 36, 14), (30, 42, 13), (42, 45, 11), (14, 44, 8), (52, 45, 8)]
    for x, y, r in pts: p.ell(x, y, r, 110)
    for x, y, r in pts: p.ball(x - 1, y - 2, r * .86, 130, 250, n=7)
    return p.out()

def vortex():
    p = Pic()
    for i in range(9):
        y = 5 + i * 6.6; r = 29 - i * 3; x = 32 + 4 * math.sin(i * 1.1)
        p.ell(x, y, r, 90 + 8 * i, 4.6)
        p.arc(x, y, r, 200, 340, 60, 1.3, 4.6)
        p.arc(x, y, r, 15, 165, 245, 2.2, 4.4)
    return p.out()

def surge():
    """a breaking wave that rolls to the right"""
    p = Pic()
    p.poly([(0, 62), (0, 50), (10, 40), (20, 24), (32, 12), (46, 8), (57, 13), (61, 23), (54, 20), (46, 22), (43, 32), (47, 44), (56, 54), (63, 62)], 140)
    for k, v in ((0, 175), (6, 205), (12, 240)):
        p.line([(4 + k, 60), (14 + k * .8, 42), (24 + k * .7, 26 + k * .3), (35 + k * .4, 16 + k * .4), (47, 13 + k * .3)], v, 2)
    for x, y, r in ((57, 14, 4), (61, 22, 3), (50, 9, 4), (42, 9, 3.4), (55, 56, 4), (47, 50, 3), (61, 60, 3), (34, 13, 3)): p.ell(x, y, r, 255)
    return p.out()

def claw():
    p = Pic()
    for i in range(3):
        x = 8 + i * 17
        L = [(x + 12 - 14 * t + 7 * math.sin(t * math.pi) + 4, 4 + 56 * t) for t in [k / 14 for k in range(15)]]
        w = [4.6 * math.sin(math.pi * (.04 + .92 * k / 14)) for k in range(15)]
        p.poly([(a - q, b) for (a, b), q in zip(L, w)] + [(a + q, b) for (a, b), q in zip(L[::-1], w[::-1])], 170)
        p.poly([(a - q * .5, b) for (a, b), q in zip(L, w)] + [(a + q * .4, b) for (a, b), q in zip(L[::-1], w[::-1])], 255)
    return p.out()

def slash():
    o = [polar((20, 32), 40, -1.05 + 2.1 * i / 20) for i in range(21)]
    i1 = [polar((8, 32), 44, -.82 + 1.64 * i / 20) for i in range(21)]
    i2 = [polar((13, 32), 43, -.86 + 1.72 * i / 20) for i in range(21)]
    return Pic().poly(o + i1[::-1], 190).poly(o + i2[::-1], 255).out()

def jaw():
    """the upper jaw; turned by half a circle it is the lower one"""
    p = Pic()
    p.poly([(4, 30), (6, 14), (18, 5), (46, 5), (58, 14), (60, 30)], 120).poly([(9, 24), (11, 15), (20, 9), (44, 9), (53, 15), (55, 24)], 160)
    for i, l in enumerate((30, 17, 14, 14, 17, 30)):
        x = 4 + i * 9.5; w = 8.6
        p.poly([(x, 26), (x + w, 26), (x + w / 2, 27 + l)], 200).poly([(x, 26), (x + w * .5, 26), (x + w / 2, 27 + l)], 255)
    return p.out()

def fist():
    p = Pic()
    p.rect(4, 24, 20, 48, 120, 4).rect(6, 26, 20, 36, 160, 3).rect(16, 14, 54, 54, 150, 9)
    for i in range(4): p.rect(36, 13 + i * 10.4, 60, 23 + i * 10.4, 215 - i * 14, 5); p.line([(38, 23.4 + i * 10.4), (58, 23.4 + i * 10.4)], 60, 1)
    p.rect(18, 17, 40, 30, 225, 5).rect(22, 36, 46, 47, 245, 5).line([(24, 47.5), (45, 47.5)], 60, 1)
    return p.out()

def foot():
    p = Pic()
    p.poly([(18, 0), (40, 0), (41, 30), (56, 40), (61, 48), (60, 54), (16, 54), (13, 44), (18, 32)], 165)
    p.poly([(20, 0), (32, 0), (33, 32), (20, 44), (17, 42), (21, 30)], 225)
    p.rect(12, 53, 62, 60, 90, 2)
    for i in range(3): p.line([(36 + i * 5, 34 + i * 3), (31 + i * 5, 41 + i * 2)], 250, 1.6)
    return p.out()

def drum():
    p = Pic()
    p.rect(6, 20, 58, 50, 130).ell(32, 50, 26, 130, 9)
    for i in range(7): p.line([(6 + i * 8.7, 22 + 7 * math.sin(math.pi * i / 6)), (10 + i * 7.4 if i % 2 else 6 + i * 8.7, 48 + 8 * math.sin(math.pi * i / 6))], 235, 1.6)
    p.arc(32, 50, 26, 0, 180, 220, 2.5, 9)
    p.ell(32, 20, 26, 200, 11).ell(32, 19, 22, 250, 8.4).ell(32, 19, 8, 215, 3)
    return p.out()

def speaker():
    p = Pic()
    p.rect(9, 2, 55, 62, 90, 4).rect(11, 4, 53, 60, 120, 3)
    p.ell(32, 16, 8, 60).ell(32, 16, 6, 190).ell(31, 15, 3, 250)
    p.ell(32, 42, 17, 55).ell(32, 42, 14.5, 170).ell(32, 42, 11, 130).ell(32, 42, 6, 215).ell(30.5, 40, 2.4, 255)
    for x, y in ((14, 7), (50, 7), (14, 57), (50, 57)): p.ell(x, y, 1.5, 240)
    return p.out()

def guitar():
    p = Pic()
    p.poly([(26, 28), (56, 2), (60, 6), (32, 36)], 120).line([(29, 32), (58, 4)], 240, 1.2)
    p.poly([(53, 0), (63, 0), (63, 10), (57, 8)], 200)
    p.poly([(24, 24), (36, 40), (31, 58), (24, 48), (4, 62), (16, 41), (4, 32), (19, 34)], 170)
    p.poly([(24, 26), (33, 39), (29, 52), (23, 45), (9, 56), (18, 41), (9, 34), (20, 36)], 230)
    p.line([(20, 44), (27, 38)], 60, 3)
    return p.out()

def mic():
    p = Pic()
    p.poly([(24, 34), (32, 42), (10, 62), (4, 56)], 110).poly([(24, 34), (27, 37), (7, 59), (4, 56)], 180)
    p.poly([(23, 30), (35, 42), (30, 46), (19, 34)], 210).ball(42, 22, 17, 110, 250)
    for k in range(-2, 3):
        h = math.sqrt(17 ** 2 - (k * 6) ** 2) * .7
        p.line([(42 + k * 4 - h, 22 - k * 4 - h), (42 + k * 4 + h, 22 - k * 4 + h)], 90, .7).line([(42 + k * 4 + h, 22 + k * 4 - h), (42 + k * 4 - h, 22 + k * 4 + h)], 90, .7)
    return p.out()

def fork():
    p = Pic()
    p.rect(2, 29, 24, 35, 150, 3).rect(2, 29, 24, 31.5, 225, 1).arc(34, 32, 13, 90, 270, 190, 5)
    p.rect(33, 19, 62, 24.5, 200, 2).rect(33, 39.5, 62, 45, 160, 2).rect(33, 19, 62, 21, 255, 1).rect(33, 39.5, 62, 41.5, 230, 1)
    return p.out()

def horn():
    p = Pic()
    p.poly([(16, 27), (44, 12), (56, 4), (56, 60), (44, 52), (16, 37)], 160).poly([(16, 27), (44, 12), (56, 4), (56, 22), (16, 30)], 235)
    p.ell(56, 32, 6, 80, 28).ell(57, 32, 3.4, 66, 22).rect(2, 25, 18, 39, 200, 4).rect(6, 39, 13, 54, 130, 2)
    return p.out()

def gong():
    p = Pic()
    p.ball(32, 32, 30, 110, 210).ringe(32, 32, 30, 230, 3).ringe(32, 32, 20, 100, 1.4).ball(32, 32, 9, 170, 255)
    for i in range(8): p.ell(*polar(C, 25, i * T / 8), 1.6, 250)
    return p.out()

def bell():
    p = Pic()
    p.ell(32, 7, 5, 190).ell(32, 7, 2.4, 0).ball(32, 56, 6, 130, 250)
    p.poly([(25, 11), (39, 11), (46, 22), (49, 40), (58, 52), (6, 52), (15, 40), (18, 22)], 160)
    p.poly([(26, 12), (32, 12), (28, 24), (26, 40), (20, 51), (9, 51), (17, 41), (20, 23)], 245)
    p.rect(5, 50, 59, 55, 215, 2).line([(17, 38), (48, 38)], 90, 1.4)
    return p.out()

def cymbal():
    p = Pic()
    p.poly([(26, 2), (32, 2), (44, 14), (47, 32), (44, 50), (32, 62), (26, 62)], 150).ell(27, 32, 9, 215, 30).ell(25, 32, 6, 170, 23).ell(24, 32, 3, 235, 12)
    p.rect(45, 27, 52, 37, 230, 3)
    return p.out()

def anvil():
    p = Pic()
    p.poly([(2, 12), (60, 12), (60, 24), (46, 28), (42, 40), (54, 50), (56, 58), (12, 58), (14, 50), (26, 40), (22, 28), (8, 22)], 140)
    p.poly([(2, 12), (60, 12), (60, 16), (6, 17)], 250).poly([(24, 28), (32, 28), (32, 42), (20, 52), (15, 52), (28, 40)], 205)
    return p.out()

def boulder():
    p = Pic()
    b = [(14, 8), (34, 3), (52, 10), (61, 28), (57, 48), (42, 60), (20, 60), (5, 46), (3, 26)]
    p.poly(b, 120).poly([(14, 8), (34, 3), (38, 20), (18, 30), (3, 26)], 220).poly([(34, 3), (52, 10), (61, 28), (38, 20)], 180)
    p.poly([(18, 30), (38, 20), (44, 42), (20, 60), (5, 46), (3, 26)], 160).line([(18, 30), (24, 44), (20, 60)], 80, 1.4).line([(38, 20), (44, 42), (57, 48)], 80, 1.4).line([(24, 44), (44, 42)], 90, 1)
    return p.out()

def gear():
    p = Pic()
    for i in range(8):
        a = i * T / 8
        p.poly([polar(C, 22, a - .24), polar(C, 31, a - .17), polar(C, 31, a + .17), polar(C, 22, a + .24)], 170)
    p.ball(32, 32, 25, 120, 235).ell(32, 32, 14, 100).ell(32, 32, 12, 200).ell(32, 32, 7, 70).ell(32, 32, 5.5, 0)
    return p.out()

def shield():
    p = Pic()
    p.poly([(32, 2), (56, 10), (55, 36), (46, 52), (32, 62), (18, 52), (9, 36), (8, 10)], 130)
    p.poly([(32, 7), (51, 13), (50, 35), (43, 49), (32, 57), (21, 49), (14, 35), (13, 13)], 180).poly([(32, 7), (32, 57), (21, 49), (14, 35), (13, 13)], 235)
    return p.poly(star(C, 4, 12, 4), 255).out()

def panel():
    """a pane of light: a wall of six-cornered cells"""
    p = Pic()
    p.rect(6, 2, 58, 62, 90, 5).rect(8, 4, 56, 60, 140, 4)
    for j in range(-1, 5):
        for i in range(-1, 4):
            c = (12 + i * 18 + (j % 2) * 9, 9 + j * 15.5); h = [polar(c, 8.6, k * T / 6 + T / 12) for k in range(6)]
            h = [(min(56, max(8, x)), min(60, max(4, y))) for x, y in h]
            if 4 < c[0] < 60: p.poly(h, 165 + 22 * ((i * 2 + j) % 3)).line(h + h[:1], 235, 1)
    return p.line([(14, 34), (34, 8)], 255, 3).line([(22, 36), (38, 16)], 255, 1.4).rect(6, 2, 58, 4, 245, 1).rect(6, 60, 58, 62, 200, 1).out()

def mirror():
    p = Pic()
    p.rect(29, 44, 35, 63, 110, 2).rect(30, 46, 32, 62, 200)
    p.ell(32, 25, 21, 110, 25).ell(32, 25, 18.5, 190, 22.5).ell(32, 25, 15.5, 90, 19.5).ell(32, 25, 14, 215, 18)
    for x in (24, 30): p.line([(x, 34), (x + 11, 13)], 255, 2.4 if x == 24 else 1.2)
    return p.poly(star((32, 4), 4, 6, 2), 255).out()

def clock():
    p = Pic()
    p.ball(32, 32, 30, 90, 190).ell(32, 32, 25, 245)
    for i in range(12): p.line([polar(C, 23, i * T / 12), polar(C, 23 - (6 if i % 3 == 0 else 3), i * T / 12)], 70, 2 if i % 3 == 0 else 1.2)
    return p.line([C, polar(C, 18, -T / 4)], 60, 2.4).line([C, polar(C, 12, T / 12)], 60, 3).ell(32, 32, 3, 120).out()

def card():
    p = Pic()
    p.rect(12, 3, 52, 61, 110, 5).rect(14, 5, 50, 59, 245, 4).rect(17, 8, 47, 56, 170, 3)
    return p.poly(star(C, 4, 16, 6), 255).ringe(32, 32, 17, 90, 1.4).poly(star((20, 12), 4, 4, 2), 80).poly(star((44, 52), 4, 4, 2), 80).out()

def cup():
    p = Pic()
    p.ringe(50, 34, 9, 170, 4)
    p.poly([(10, 24), (50, 24), (46, 50), (38, 57), (22, 57), (14, 50)], 180).poly([(13, 28), (26, 28), (26, 56), (22, 56), (16, 49)], 240)
    p.ell(30, 24, 20, 250, 6).ell(30, 24.5, 17, 110, 4)
    return p.ell(30, 59, 22, 150, 3.4).out()

def sigil():
    p = Pic()
    p.ringe(32, 32, 31, 230, 1.8).ringe(32, 32, 26, 150, 1)
    for k in range(2):
        t = [polar(C, 25, k * T / 6 + i * T / 3 - T / 4) for i in range(3)]; p.line(t + t[:1], 220, 1.5)
    p.ringe(32, 32, 9, 255, 1.6)
    for i in range(12): p.ell(*polar(C, 28.5, i * T / 12), 1.2, 255)
    return p.out(False, 50)

def hand():
    p = Pic()
    for x, y, a, l in ((14, 34, -2.05, 24), (23, 28, -1.75, 27), (33, 27, -1.5, 27), (43, 30, -1.2, 25), (48, 46, -.45, 18)):
        t = polar((x, y), l * .75, a)
        p.line([(x, y), t], 160, 8.5).ell(*t, 3.8, 160)
        q = polar(t, 7, a); n = a + T / 4
        p.poly([polar(t, 3.6, n), polar(t, -3.6, n), q], 245)
        p.line([polar((x, y), 2, n + math.pi), polar(t, 2, n + math.pi)], 215, 2.4)
    p.ell(31, 42, 19, 160, 16).ell(28, 39, 13, 205, 10).poly([(18, 50), (44, 50), (40, 64), (22, 64)], 120)
    return p.out()

def eye():
    p = Pic()
    e = [(32 + 30 * math.cos(a), 32 + (19 if math.sin(a) < 0 else 17) * math.sin(a) * abs(math.sin(a)) ** .3) for a in [i * T / 40 for i in range(40)]]
    p.poly(e, 235).ell(32, 32, 14, 110).ell(32, 32, 11.5, 170).ell(32, 32, 5, 60, 10).ell(27, 27, 3.2, 255)
    p.line(e[20:] + e[:1], 90, 2.5)
    return p.out()

def skull():
    p = Pic()
    p.ball(32, 27, 24, 140, 250, 22).rect(19, 40, 45, 58, 190, 4).ell(22, 30, 7, 62, 8).ell(42, 30, 7, 62, 8).poly([(32, 36), (28, 44), (36, 44)], 62)
    for i in range(4): p.line([(23.5 + i * 5.7, 48), (23.5 + i * 5.7, 58)], 62, 1.3)
    p.line([(10, 18), (27, 24)], 90, 2.4).line([(54, 18), (37, 24)], 90, 2.4).ell(23, 31, 2, 255).ell(41, 31, 2, 255)
    return p.out()

def dragon():
    p = Pic()
    p.poly([(2, 20), (16, 16), (6, 4), (28, 13), (40, 16), (60, 25), (62, 33), (40, 34), (30, 38), (18, 48), (4, 52)], 165)
    p.poly([(16, 16), (6, 4), (28, 13), (40, 16), (60, 25), (40, 24), (24, 22)], 235)
    p.poly([(24, 41), (38, 38), (56, 43), (50, 50), (34, 52), (16, 58), (6, 54), (18, 48)], 130)
    for i in range(4): p.poly([(38 + i * 6, 33.5), (43 + i * 6, 33.5), (41 + i * 6, 40)], 255)
    for i in range(3): p.poly([(37 + i * 6, 42), (41 + i * 6, 43), (39 + i * 6, 36)], 240)
    p.poly([(28, 22), (38, 24), (30, 28)], 255).ell(56, 28, 1.4, 62)
    for i in range(3): p.line([(4, 24 + i * 9), (15, 22 + i * 9)], 215, 1.4)
    return p.out()

def shark():
    p = Pic()
    p.poly([(0, 26), (14, 20), (18, 4), (32, 17), (50, 21), (63, 32), (48, 37), (34, 40), (44, 46), (28, 48), (12, 46), (0, 42)], 150)
    p.poly([(0, 26), (14, 20), (18, 4), (32, 17), (50, 21), (63, 32), (40, 28), (16, 28)], 220)
    p.poly([(34, 40), (48, 37), (58, 34), (50, 42), (44, 46)], 62)
    for i in range(4): p.poly([(37 + i * 5, 39.5 - i), (41 + i * 5, 38.5 - i), (39.5 + i * 5, 44 - i)], 255)
    p.ell(44, 27, 2, 65)
    for i in range(3): p.line([(24 + i * 4, 30), (22 + i * 4, 40)], 80, 1.2)
    return p.out()

def flower():
    p = Pic()
    for k, (r, l, v) in enumerate(((17, 14, 150), (13, 11, 205))):
        for i in range(7):
            a = (i + k * .5) * T / 7; c = polar(C, r, a); q = polar(C, r + l, a); n = a + T / 4
            p.poly([C, polar(c, 8 - k * 2, n), polar(q, 2, n), polar(q, -2, n), polar(c, -8 + k * 2, n)], v)
            p.line([C, polar(C, r + l - 4, a)], v + 40, 1.4)
    return p.ball(32, 32, 8, 170, 255).out()

def crystal():
    p = Pic()
    def c(x, y, w, h, lean):
        p.poly([(x - w, y), (x - w + lean, y - h * .72), (x + lean, y - h), (x + lean, y)], 245)
        p.poly([(x + w, y), (x + w + lean, y - h * .72), (x + lean, y - h), (x + lean, y)], 130)
        p.poly([(x + lean, y), (x + lean, y - h), (x + w * .5 + lean, y - h * .84), (x + w * .4, y)], 190)
    c(15, 62, 8, 36, -6); c(49, 62, 8, 40, 6); c(32, 63, 12, 60, 0); c(23, 63, 6, 26, -2); c(42, 63, 6, 24, 2)
    return p.out()

def spike():
    p = Pic()
    for x, w, h, l in ((14, 9, 34, -4), (50, 9, 38, 4), (32, 13, 61, 0)):
        p.poly([(x - w, 63), (x + l, 63 - h), (x, 63)], 230).poly([(x + w, 63), (x + l, 63 - h), (x, 63)], 130)
        for k in range(3): p.line([(x - w * .7 + k * 2, 58 - k * h * .25), (x + w * .2, 54 - k * h * .25)], 95, 1)
    return p.out()

def moon():
    p = Pic()
    p.ball(32, 32, 29, 150, 255)
    return p.ell(44, 22, 26, 0).out()

def bigstar():
    p = Pic()
    s = star(C, 5, 31, 13, -T / 4)
    p.poly(s, 170)
    for i in range(0, 10, 2): p.poly([C, s[i], s[(i + 1) % 10]], 250)
    return p.out()

def sun():
    return Pic().poly(star(C, 12, 31, 19), 170).poly(star(C, 12, 27, 18, T / 24), 210).ball(32, 32, 17, 190, 255).out()

def wing():
    p = Pic()
    for i in range(8):
        t = i / 7; a = -2.75 + 1.45 * t; l = 58 - 26 * t; r = (56, 56); q = polar(r, l, a); n = a + T / 4; m = polar(r, l * .6, a)
        p.poly([r, polar(m, 5.6, n), q, polar(m, -5.6, n)], 130 + 12 * i).line([r, polar(r, l - 3, a)], 250, 1.2)
    return p.ell(53, 52, 8, 235).out()

def web():
    p = Pic()
    for i in range(8): p.line([C, polar(C, 31, i * T / 8 + .2)], 220, 1.1)
    for r in (8, 15, 22, 29):
        for i in range(8):
            a, b = i * T / 8 + .2, (i + 1) * T / 8 + .2
            p.line([polar(C, r, a), polar(C, r * .86, (a + b) / 2), polar(C, r, b)], 200 + r, 1.1)
    return p.out(False, 50)

def cocoon():
    p = Pic()
    p.ball(32, 33, 21, 140, 240, 30)
    for i in range(8): p.arc(32, -6 + i * 9, 26, 40, 140, 95, 1.3, 12); p.arc(32, -3 + i * 9, 26, 40, 140, 250, 1.3, 12)
    p.im = ImageChops.multiply(p.im, Pic().ell(32, 33, 21, 255, 30).im)
    return p.out()

def impact():
    s = [polar(C, (31 if i % 4 == 0 else 24) if i % 2 == 0 else 13, i * T / 24) for i in range(24)]
    k = lambda f: [(32 + (x - 32) * f, 32 + (y - 32) * f) for x, y in s]
    return Pic().poly(s, 150).poly(k(.72), 215).poly(k(.44), 255).out()

def cross():
    """a four-pointed flash"""
    def f(x, y):
        a, b = abs(x - 32), abs(y - 32)
        return max(0, 612 * (1 - (a / 31) ** .5 - (b / 31) ** .5)) if a < 31 and b < 31 else 0
    return Pic().glow(f).out(False, 40)

def mute():
    p = Pic()
    p.poly([(6, 24), (17, 24), (33, 9), (33, 55), (17, 40), (6, 40)], 200).poly([(6, 24), (17, 24), (33, 9), (33, 20), (17, 31), (6, 31)], 250)
    return p.line([(42, 23), (59, 41)], 255, 5).line([(59, 23), (42, 41)], 255, 5).out()

def phones():
    p = Pic()
    p.arc(32, 32, 25, 180, 360, 200, 6, 27).arc(32, 32, 24, 185, 355, 250, 2, 26)
    for x, k in ((9, 1), (55, -1)): p.rect(x - 7, 29, x + 7, 53, 150, 5).rect(x - 5 + 3 * k, 32, x + 3 + 2 * k, 50, 235, 3)
    return p.out()

def baton():
    return Pic().poly([(20, 30.2), (63, 31.2), (63, 32.8), (20, 33.8)], 250).ball(12, 32, 10, 110, 230, 6).out()

def disc():
    p = Pic()
    p.ell(32, 32, 30, 75)
    for r in (27, 23, 19, 15): p.ringe(32, 32, r, 105, .8)
    for a in (-60, 120): p.d.pieslice([4 * Q, 4 * Q, 60 * Q, 60 * Q], a, a + 24, fill=165)
    return p.ell(32, 32, 11, 235).ell(32, 32, 8, 200).ell(32, 32, 2, 62).out()

def sword():
    p = Pic()
    return p.blade((18, 32), (63, 32), 9, 150, 250).rect(14, 22, 19, 42, 200, 2).rect(2, 29.4, 15, 34.6, 120, 2).ball(4, 32, 3.2, 150, 250).out()

def orb():
    def f(x, y):
        r = math.hypot(x - 32, y - 32) / 27
        return 0 if r > 1 else 255 * (1 - r ** 2.4) ** .75 + 20
    return Pic().glow(f).out(False, 26)

def quake():
    """a crack in the ground with chunks thrown up"""
    p = Pic()
    p.poly([(0, 56), (12, 50), (22, 54), (32, 47), (43, 54), (54, 49), (64, 56), (52, 60), (40, 58), (30, 62), (18, 59), (8, 61)], 70)
    for x, y, r in ((10, 38, 6), (24, 26, 8), (40, 20, 7), (53, 36, 6.5), (33, 40, 5)):
        b = [polar((x, y), r * (1 if i % 2 else .8), i * T / 7 + x) for i in range(7)]
        p.poly(b, 140).poly([(x + (a - x) * .6 - 1, y + (c - y) * .6 - 1) for a, c in b], 220)
    return p.out()

def staff():
    """five lines of music, bent like a wave"""
    p = Pic()
    for i in range(5):
        p.line([(x, 20 + i * 6 + 5 * math.sin(x / 64 * T)) for x in range(0, 65, 2)], 190, 1.2)
    for x, k in ((12, 2), (30, 0), (48, 3)):
        y = 20 + k * 6 + 5 * math.sin(x / 64 * T); p.ell(x, y, 4, 255, 3).line([(x + 3.4, y), (x + 3.4, y - 15)], 255, 1.6)
    return p.out(False, 50)


# ------------------------------------------------------------ four small pictures each
def four(fn, n=16):
    im = Image.new('L', (n, 4 * n), 0)
    for i in range(4): im.paste(fn(i), (0, n * i))
    return im

O = (8, 8)
def P(): return Pic(16, 16)

def notes():
    def f(i):
        p = P()
        if i == 0: p.ell(5, 12, 3.6, 220, 2.8).rect(7, 2, 8.7, 12, 220).poly([(8, 2), (13, 6), (12.5, 9), (8, 5.5)], 255)
        if i == 1: p.ell(3.8, 12.5, 2.8, 220, 2.2).ell(11.8, 11, 2.8, 220, 2.2).rect(5, 3.5, 6.5, 12.5, 220).rect(13, 2, 14.5, 11, 220).poly([(5, 3), (14.5, 1), (14.5, 4.4), (5, 6.4)], 255)
        if i == 2: p.ell(6, 12, 3.6, 220, 2.8).rect(8, 1.5, 9.8, 12, 240)
        if i == 3: p.arc(8, 5, 3.3, 160, 60, 255, 1.7).arc(7.6, 10, 3.8, 250, 130, 230, 1.7).line([(8.8, 1.2), (7, 15)], 240, 1.4)
        return p.out()
    return four(f)

def shards():
    def f(i):
        k = 1 - .08 * i; a = i * .8; q = [polar(O, r * k, a + j * T / 4) for j, r in enumerate((7, 4, 6.5, 3.4))]
        return P().poly(q, 150).poly([O, q[0], q[1]], 255).poly([O, q[2], q[1]], 215).out()
    return four(f)

def leaves():
    def f(i):
        a = -.9 + i * .75; q, r, m, n = polar(O, 7.4, a), polar(O, -7.4, a), polar(O, -1.5, a), a + T / 4
        return P().poly([r, polar(m, 4.2, n), q], 230).poly([r, polar(m, -4.2, n), q], 155).line([r, q], 90, .9).out()
    return four(f)

def petals():
    def f(i):
        a = i * 1.35; n = a + T / 4; w = 4.6 if i % 2 == 0 else 3
        e = lambda s: [polar(polar(O, -6 + 12 * t, a), s * w * math.sin(math.pi * t ** .7), n) for t in [k / 8 for k in range(9)]]
        return P().poly(e(1) + e(-1)[::-1], 200).poly(e(1) + [O], 250).out()
    return four(f)

def flakes():
    def f(i):
        p = P(); R = (7.4, 6.2, 5, 3.4)[i]
        for k in range(6):
            a = k * T / 6 + i * .26; p.line([O, polar(O, R, a)], 255, 1.3)
            if i < 3: p.line([polar(O, R * .95, a - .38), polar(O, R * .55, a), polar(O, R * .95, a + .38)], 215, 1)
        return p.out(False, 60)
    return four(f)

def drops():
    def f(i):
        r = (4.4, 3.6, 2.9, 2.1)[i]
        return P().poly([(8, 8 - r * 1.7), (8 + r * .92, 9 - r * .1), (8 - r * .92, 9 - r * .1)], 170).ball(8, 10, r, 150, 255).out()
    return four(f)

def stars():
    def f(i):
        R, n, k = (7.6, 6, 7.6, 4.6)[i], 5 if i < 2 else 4, .46 if i < 2 else .28; a = -T / 4 + (.3 if i == 1 else 0)
        return P().poly(star(O, n, R, R * k, a), 200).poly(star(O, n, R * .62, R * k * .6, a), 255).out()
    return four(f)

def feathers():
    def f(i):
        a = -1.2 + i * .8; n = a + T / 4; q, r = polar(O, 7.4, a), polar(O, -7.2, a)
        s = lambda k: [polar(O, -3.6, a), polar(polar(O, -2.6, a), 3.2 * k, n), polar(polar(O, 4, a), 2.4 * k, n), q]
        return P().poly(s(1), 235).poly(s(-1), 175).line([r, q], 255, .9).out()
    return four(f)

def rocks():
    def f(i):
        R = (7.4, 6.2, 5, 3.6)[i]
        return P().poly([polar(O, R * (1 if k % 2 else .78), k * T / 7 + i) for k in range(7)], 130).poly([polar((7.4, 7.2), R * .62 * (1 if k % 2 else .8), k * T / 7 + i) for k in range(7)], 225).out()
    return four(f)

def sparks():
    def f(i):
        a = i * T / 8 + .2; n = a + T / 4
        L = [polar(polar(O, -7 + 14 * k / 5, a), 0 if k in (0, 5) else (3.2 if k % 2 else -3.2), n) for k in range(6)]
        return P().line(L, 170, 2.6).line(L, 255, 1.2).out()
    return four(f)

def hearts():
    def f(i):
        R = (7, 5.8, 4.6, 3.4)[i] * .061
        h = [(8 + R * 16 * math.sin(a) ** 3, 7.6 - R * (13 * math.cos(a) - 5 * math.cos(2 * a) - 2 * math.cos(3 * a) - math.cos(4 * a))) for a in [k * T / 40 for k in range(40)]]
        return P().poly(h, 190).ell(8 - R * 7, 7.4 - R * 6, R * 4.6, 255).out()
    return four(f)

def flames():
    def f(i):
        p = P(); s = (-1.6, .8, 1.8, -.6)[i]; h = (15, 13.5, 14.5, 12)[i]; b = 15.4
        for k, v in ((1, 110), (.74, 175), (.46, 255)):
            w = 5.6 * k; H = h * k
            p.poly([(8 - w * .7, b), (8 - w, b - H * .32), (8 - w * .45 + s * .4, b - H * .66), (8 + s, b - H), (8 + w * .55 + s * .4, b - H * .56), (8 + w, b - H * .28), (8 + w * .7, b)], v)
        return p.out(False, 40)
    return four(f)

def bubbles():
    def f(i):
        p = P()
        if i == 3:
            for k in range(8): p.line([polar(O, 4.4, k * T / 8), polar(O, 7, k * T / 8)], 255, 1.3)
            return p.out(False, 50)
        R = (7, 5.4, 3.8)[i]
        return p.ell(8, 8, R, 95).ringe(8, 8, R, 215, 1.2).ell(8 - R * .36, 8 - R * .4, R * .27, 255).out(False, 40)
    return four(f)

def puffs():
    def f(i):
        R = (7.6, 6.6, 5.2, 3.6)[i]
        return P().ball(8 - R * .36, 9, R * .62, 120, 225).ball(8 + R * .38, 9, R * .58, 120, 215).ball(8, 6.6, R * .62, 140, 255).out(False, 40)
    return four(f)

def glyphs():
    R = ([(8, 2, 8, 14), (8, 4, 13, 7), (8, 9, 13, 12)], [(4, 3, 12, 3), (12, 3, 4, 13), (4, 13, 12, 13), (6, 8, 10, 8)], [(3, 13, 8, 2), (8, 2, 13, 13), (5, 9, 11, 9)], [(4, 2, 4, 14), (4, 8, 12, 2), (4, 8, 12, 14)])
    def f(i):
        p = P()
        for a, b, c, d in R[i]: p.line([(a, b), (c, d)], 255, 1.9)
        return p.out()
    return four(f)

def bars():
    """a bar of an equalizer, four heights"""
    def f(i):
        p = P()
        for k in range(i + 1): p.rect(2, 13 - k * 4, 14, 15.4 - k * 4, 150 + k * 34)
        return p.out(False, 50)
    return four(f)

def dots(): return four(lambda i: Pic(8, 8).ball(4, 4, (3.6, 2.9, 2.1, 1.3)[i], 130, 255).out(False, 40), 8)

BIG = [lance, drill, ring, shock, wave, beam, pillar, bolt, cloud, vortex, surge, claw, slash, jaw, fist, foot, drum, speaker, guitar, mic, fork, horn, gong,
       bell, cymbal, anvil, boulder, gear, shield, sigil, hand, eye, skull, dragon, shark, flower, crystal, spike, moon, bigstar, sun, wing, web, cocoon,
       impact, cross, mute, phones, baton, disc, sword, orb, quake, staff, panel, mirror, clock, card, cup]
SMALL = [notes, shards, leaves, petals, flakes, drops, stars, feathers, rocks, sparks, hearts, flames, bubbles, puffs, glyphs, bars, dots]


def paint(im, pal):
    q = Image.new('P', im.size); q.putdata(list(im.getdata()))
    q.putpalette([v for c in [(0, 128, 0)] + ramp(pal) for v in c] + [0] * 720)
    return q


if __name__ == '__main__':
    if '--sheet' in sys.argv:
        pal = list(PALETTES)
        sheet = Image.new('RGB', (11 * 100, 7 * 100), (96, 112, 128))
        for i, f in enumerate(BIG + SMALL):
            im = paint(f(), pal[i % len(pal)])
            if im.height > im.width:
                s = im.width; g = Image.new('P', (2 * s, 2 * s)); g.putpalette(im.getpalette())
                for k in range(4): g.paste(im.crop((0, s * k, s, s * k + s)), (k % 2 * s, k // 2 * s))
                im = g
            z = 96 // im.width if im.width < 48 else 1
            im = im.resize((im.width * z, im.height * z), 0)
            m = Image.new('L', im.size); m.putdata([255 if v else 0 for v in im.getdata()])
            sheet.paste(im.convert('RGB'), (i % 11 * 100 + 2, i // 11 * 100 + 2), m)
        sheet.save(sys.argv[sys.argv.index('--sheet') + 1])
    else:
        for f in BIG + SMALL: paint(f(), 'WHITE').save(OUT % f.__name__, bits=4)
        for n in PALETTES: paint(Image.new('L', (8, 8), 1), n).save(OUT % ('pal_' + n.lower()), bits=4)
        print(len(BIG), len(SMALL), len(PALETTES))
