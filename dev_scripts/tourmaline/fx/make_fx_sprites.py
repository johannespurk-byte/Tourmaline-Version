#!/usr/bin/env python3
"""Tourmaline: battle animation sprites for Phoenix Ash and the totem battles.

Everything is drawn as brightness and mapped to a 15-step ramp: a fire ramp for the phoenix, a
grey ramp for the totem (the game tints it with the aura colour of each totem).
Writes graphics/battle_anims/sprites/tm_*.png. Run from the repository root; --sheet FILE previews.
"""
import math, random, sys
from PIL import Image, ImageDraw, ImageFilter

Q = 4
OUT = 'graphics/battle_anims/sprites/tm_%s.png'
FIRE = [(80, 0, 16), (112, 8, 8), (144, 16, 0), (176, 32, 0), (208, 48, 0), (232, 72, 0), (248, 96, 0), (248, 128, 8),
        (248, 152, 24), (248, 176, 40), (248, 200, 64), (248, 216, 104), (248, 232, 144), (248, 240, 192), (248, 248, 240)]
GREY = [(i * 17,) * 3 for i in range(1, 16)]


def canvas(w, h):
    im = Image.new('L', (w * Q, h * Q), 0)
    return im, ImageDraw.Draw(im)


def poly(d, pts, v, ox=0, oy=0):
    d.polygon([((x + ox) * Q, (y + oy) * Q) for x, y in pts], fill=v)


def finish(im, gain=1.0, floor=20):
    s = im.resize((im.width // Q, im.height // Q), Image.BOX)
    return s.point(lambda v: 0 if v < floor else max(1, min(15, round(v * gain / 255 * 15))))


def leaf(x, y, ang, l, w, n=12):
    a = math.radians(ang); dx, dy = math.sin(a), -math.cos(a); px, py = -dy, dx
    L, R = [], []
    for i in range(n + 1):
        t = i / n; k = w / 2 * math.sin(math.pi * t ** .8)
        L.append((x + dx * l * t + px * k, y + dy * l * t + py * k)); R.append((x + dx * l * t - px * k, y + dy * l * t - py * k))
    return L + R[::-1]


def wing():
    """The left wing of the phoenix; its root is at the right edge, near the bottom."""
    im, d = canvas(64, 64)
    root = (61, 50)
    for layer, (n, l0, l1, w, v0, v1) in enumerate(((9, 58, 40, 11, 70, 120), (8, 42, 28, 9, 120, 175), (6, 28, 18, 8, 180, 235))):
        for i in range(n):
            t = i / (n - 1)
            a = -8 - 92 * t
            l = l0 + (l1 - l0) * t
            for s in range(5):                               # each feather gets brighter towards its shaft
                k = 1 - s * .17
                c = v0 + (v1 - v0) * (s / 4)
                poly(d, leaf(root[0] - 2 * t, root[1] - 3 * t, a, l * (1 - s * .03), w * k), int(c))
    for s in range(6):
        r = 9 - s * 1.4
        d.ellipse([(root[0] - r) * Q, (root[1] - 6 - r) * Q, (root[0] + r) * Q, (root[1] - 6 + r) * Q], fill=190 + 12 * s)
    return finish(im, 1.05)


def feather():
    out = Image.new('L', (16, 64), 0)
    for f, (ang, w) in enumerate(((-40, 7), (-15, 5), (15, 5), (40, 7))):
        im, d = canvas(16, 16)
        a = math.radians(ang)
        x, y = 8 - math.sin(a) * 7, 8 + math.cos(a) * 7
        for s in range(4):
            poly(d, leaf(x, y, ang, 14 - s, w * (1 - .22 * s)), 90 + 50 * s)
        d.line([x * Q, y * Q, (x + math.sin(a) * 12) * Q, (y - math.cos(a) * 12) * Q], fill=255, width=3)
        out.paste(finish(im), (0, 16 * f))
    return out


def ember():
    out = Image.new('L', (8, 32), 0)
    for f, (r, v) in enumerate(((3.2, 255), (2.6, 215), (2.0, 160), (1.3, 95))):
        im, d = canvas(8, 8)
        for s in range(4):
            q = r * (1 - s * .24)
            d.ellipse([(4 - q) * Q, (4 - q) * Q, (4 + q) * Q, (4 + q) * Q], fill=int(v * (.45 + .18 * s)))
        out.paste(finish(im), (0, 8 * f))
    return out


def pillar():
    """A column of fire or light, stretched by the game."""
    im, d = canvas(64, 64)
    rnd = random.Random(4)
    ph = [(rnd.uniform(0, 6.3), rnd.uniform(.5, 2.2)) for _ in range(5)]
    px = im.load()
    for y in range(64 * Q):
        wob = sum(math.sin(y / Q / 64 * 6.283 * round(k * 2 + 1) + p) for p, k in ph) * 1.4
        for x in range(64 * Q):
            foot = max(0, (y / Q - 54) / 10)                        # it ends in a round foot on the ground
            u = abs(x / Q - 32 + wob * .5) / max(.1, (25 + wob) * math.sqrt(1 - foot * foot))
            if u < 1:
                px[x, y] = int(255 * (1 - u) ** .75)
    return finish(im, 1.1, 30)


def ring(glyphs):
    im, d = canvas(64, 64)
    c = 32
    for r, w, v in ((31, 1.2, 120), (29.4, 1.8, 235), (25.5, 1.0, 150)):
        d.ellipse([(c - r) * Q, (c - r) * Q, (c + r) * Q, (c + r) * Q], outline=v, width=int(w * Q))
    if glyphs:
        for i in range(12):
            a = i / 12 * math.tau; x, y = c + 27.4 * math.cos(a), c + 27.4 * math.sin(a)
            if i % 3 == 0:
                poly(d, [(x + 3.4 * math.cos(a + k * math.tau / 4), y + 3.4 * math.sin(a + k * math.tau / 4)) for k in range(4)], 255)
            else:
                d.line([(c + 25 * math.cos(a)) * Q, (c + 25 * math.sin(a)) * Q, (c + 30 * math.cos(a)) * Q, (c + 30 * math.sin(a)) * Q], fill=210, width=5)
        d.ellipse([(c - 17) * Q, (c - 17) * Q, (c + 17) * Q, (c + 17) * Q], outline=110, width=4)
        for k in range(2):                                   # two squares: an eight-pointed sun
            pts = [((c + 17 * math.cos(math.tau * (i / 4 + k / 8))) * Q, (c + 17 * math.sin(math.tau * (i / 4 + k / 8))) * Q) for i in range(4)]
            d.line(pts + pts[:1], fill=130, width=4)
        d.ellipse([(c - 5) * Q, (c - 5) * Q, (c + 5) * Q, (c + 5) * Q], outline=170, width=5)
    return finish(im, 1.15, 26)


def rune():
    R = [
        [[(4, 2), (12, 8), (4, 14)], [(4, 8), (8, 8)], [(12, 2), (12, 4)]],
        [[(8, 2), (8, 14)], [(3, 5), (8, 9), (13, 5)], [(4, 13), (12, 13)]],
        [[(3, 3), (13, 3), (13, 9), (6, 9), (6, 13), (13, 13)], [(3, 3), (3, 7)]],
        [[(8, 1.5), (14, 8), (8, 14.5), (2, 8), (8, 1.5)], [(8, 6), (8, 10)]],
    ]
    out = Image.new('L', (16, 64), 0)
    for f, lines in enumerate(R):
        im, d = canvas(16, 16)
        for v, w in ((95, 16), (170, 11), (255, 6)):
            for l in lines:
                d.line([(x * Q, y * Q) for x, y in l], fill=v, width=w, joint='curve')
        out.paste(finish(im, 1.1, 30), (0, 16 * f))
    return out


def face(open_):
    """A carved totem mask: horns, brow, eyes that light up, a beak nose, a wide mouth of teeth."""
    im, d = canvas(64, 64)
    def both(pts, v):
        poly(d, pts, v); poly(d, [(64 - x, y) for x, y in pts], v)
    # side wings of the pole, three steps each
    for k, (y, l) in enumerate(((19, 20), (26, 17), (33, 13))):
        both([(17, y), (17 - l * .78, y - 6), (17 - l * .85, y - 1), (17, y + 7)], 70 + 14 * k)
        both([(17, y + 2), (17 - l * .7, y - 3.4), (17 - l * .74, y - 1.4), (17, y + 5)], 125)
    # horns
    both([(21, 14), (13, 9), (10, 1), (17, 5), (26, 10)], 120); both([(20, 12), (14.6, 8), (12, 3.4), (17, 6.4), (24, 10.6)], 190)
    # the head
    poly(d, [(17, 13), (32, 8), (47, 13), (50, 24), (49, 44), (43, 57), (32, 61), (21, 57), (15, 44), (14, 24)], 58)
    poly(d, [(19, 15), (32, 10.6), (45, 15), (47.6, 25), (46.8, 43), (41.4, 55), (32, 58.6), (22.6, 55), (17.2, 43), (16.4, 25)], 98)
    # forehead jewel
    poly(d, [(32, 11), (37, 17), (32, 23), (27, 17)], 60); poly(d, [(32, 13), (35.4, 17), (32, 21), (28.6, 17)], 250 if open_ else 160)
    # brows, cheeks
    both([(17.4, 22), (30, 27.6), (30, 31), (16.6, 26)], 185)
    both([(18, 38), (23, 41), (21, 48), (18.4, 45)], 165); both([(20, 50), (24, 51), (25, 55), (22.6, 54)], 165)
    # eyes
    if open_:
        both([(18.6, 28), (29.4, 32.4), (27, 36.6), (20, 35)], 30); both([(19.6, 29.4), (28.4, 33), (26.4, 35.8), (20.8, 34.4)], 255)
    else:
        both([(18.6, 30), (29.4, 33.6), (27, 35), (20, 33.4)], 30)
    # the nose, a carved beak
    poly(d, [(30.4, 27), (33.6, 27), (37, 41), (32, 44.6), (27, 41)], 205); poly(d, [(32, 27), (33.6, 27), (37, 41), (32, 44.6)], 140)
    # the mouth
    h = 3.2 if open_ else 0
    poly(d, [(22.6, 46.4), (41.4, 46.4), (39.6, 51.4 + h), (32, 53.4 + h), (24.4, 51.4 + h)], 24)
    for i in range(5):
        x = 24.4 + i * 3.3
        poly(d, [(x, 46.4), (x + 3, 46.4), (x + 1.5, 49.6)], 245)
        if open_ and 0 < i < 4:
            poly(d, [(x + .2, 54.6), (x + 2.8, 54.6), (x + 1.5, 51)], 225)
    return finish(im, 1.05)


def shard():
    out = Image.new('L', (16, 64), 0)
    for f in range(4):
        rnd = random.Random(f + 3); im, d = canvas(16, 16)
        pts = []
        for i in range(5):
            a = i / 5 * math.tau + rnd.uniform(-.35, .35); r = rnd.uniform(4, 7.6); pts.append((8 + r * math.cos(a), 8 + r * math.sin(a)))
        poly(d, pts, 120); poly(d, [(8 + (x - 8) * .72, 8 + (y - 8) * .72) for x, y in pts], 205)
        poly(d, [pts[0], pts[1], (8, 8)], 255)
        out.paste(finish(im), (0, 16 * f))
    return out


def raid_hex():
    """The barrier of a raid boss: a big hexagon made of small ones."""
    im, d = canvas(64, 64)
    def hexa(x, y, r):
        return [((x + r * math.cos(math.tau * (i + .5) / 6)) * Q, (y + r * math.sin(math.tau * (i + .5) / 6)) * Q) for i in range(6)]
    def line(pts, v, w):
        d.line(pts + pts[:2], fill=v, width=int(w * Q), joint='curve')
    r = 7.2
    for row in range(-3, 4):
        for col in range(-3, 4):
            x, y = 32 + (col + (row % 2) / 2) * r * 1.732, 32 + row * r * 1.5
            if max(abs((x - 32) * .5 + (y - 32) * .866), abs((x - 32) * .5 - (y - 32) * .866), abs(x - 32)) < 22:
                d.polygon(hexa(x, y, r * .72), fill=int(52 + 60 * max(0, 1 - math.hypot(x - 24, y - 22) / 26)))
                line(hexa(x, y, r * .9), 128, .7)
    for q, v, w in ((30.6, 120, 1), (29, 240, 2), (26, 150, .8)):
        line(hexa(32, 32, q), v, w)
    for i in range(6):
        a = math.tau * (i + .5) / 6; x, y = 32 + 28.4 * math.cos(a), 32 + 28.4 * math.sin(a)
        poly(d, [(x + 3 * math.cos(k * math.tau / 4), y + 3 * math.sin(k * math.tau / 4)) for k in range(4)], 255)
    return finish(im, 1.15, 26)


def raid_orb():
    """A ball of energy with swirls."""
    im, d = canvas(64, 64)
    px = im.load()
    for y in range(64 * Q):
        for x in range(64 * Q):
            dx, dy = x / Q - 32, y / Q - 32
            r = math.hypot(dx, dy) / 31
            if r < 1:
                sw = .5 + .5 * math.sin(math.atan2(dy, dx) * 3 + r * 9)
                rim = max(0, 1 - abs(r - .86) / .12)
                v = max(0, 1 - r / .55) * 1.25 + .3 * (1 - r) + sw * .5 * (1 - abs(r - .55) * 1.8) + rim * .55
                px[x, y] = int(255 * max(0, min(1, v)))
    return finish(im, 1.05, 34)


def raid_gem():
    out = Image.new('L', (16, 64), 0)
    for f, ang in enumerate((0, 42, 90, 138)):
        im, d = canvas(16, 16)
        a = math.radians(ang); c, s = math.cos(a), math.sin(a)
        def t(p): return [(8 + x * c - y * s, 8 + x * s + y * c) for x, y in p]
        poly(d, t([(0, -7.6), (3.4, -3), (3.4, 3), (0, 7.6), (-3.4, 3), (-3.4, -3)]), 110)
        poly(d, t([(0, -6.6), (0, 6.6), (-2.6, 2.6), (-2.6, -2.6)]), 235)
        poly(d, t([(0, -6.6), (2.6, -2.6), (2.6, 2.6), (0, 6.6)]), 165)
        poly(d, t([(-.8, -4), (.7, -4.6), (.7, 1)]), 255)
        out.paste(finish(im, 1.05), (0, 16 * f))
    return out


def raid_star():
    out = Image.new('L', (16, 64), 0)
    for f, ang in enumerate((0, 18, 36, 54)):
        im, d = canvas(16, 16)
        for r, v in ((7.6, 100), (6.6, 200), (4.4, 255)):
            poly(d, [(8 + (r if k % 2 == 0 else r * .46) * math.sin(math.tau * k / 10 + math.radians(ang)),
                      8 - (r if k % 2 == 0 else r * .46) * math.cos(math.tau * k / 10 + math.radians(ang))) for k in range(10)], v)
        out.paste(finish(im), (0, 16 * f))
    return out


def save(name, im, ramp):
    p = Image.new('P', im.size); p.putdata(list(im.getdata()))
    f = [v for c in [(0, 0, 0)] + ramp for v in c]
    p.putpalette(f + [0] * (768 - len(f)))
    p.save(OUT % name, bits=4)
    return p


def main():
    tf = Image.new('L', (64, 128), 0); tf.paste(face(False), (0, 0)); tf.paste(face(True), (0, 64))
    L = [('phoenix_wing', wing(), FIRE), ('phoenix_feather', feather(), FIRE), ('phoenix_ember', ember(), FIRE), ('phoenix_pillar', pillar(), FIRE),
         ('phoenix_ring', ring(False), FIRE), ('totem_face', tf, GREY), ('totem_rune', rune(), GREY), ('totem_ring', ring(True), GREY),
         ('totem_pillar', pillar(), GREY), ('totem_shard', shard(), GREY),
         ('raid_hex', raid_hex(), GREY), ('raid_orb', raid_orb(), GREY), ('raid_gem', raid_gem(), GREY), ('raid_star', raid_star(), GREY)]
    ims = [save(*q) for q in L]
    if '--sheet' in sys.argv:
        s = Image.new('RGB', (sum(i.width + 4 for i in ims) * 3, 400), (40, 60, 60)); x = 0
        for i in ims:
            r = i.convert('RGB'); m = i.point(lambda v: 255 if v else 0).convert('L') if False else Image.new('L', i.size); m.putdata([255 if v else 0 for v in i.getdata()])
            s.paste(r.resize((i.width * 3, i.height * 3), 0), (x, 4), m.resize((i.width * 3, i.height * 3), 0)); x += (i.width + 4) * 3
        s.save(sys.argv[sys.argv.index('--sheet') + 1])


main()
