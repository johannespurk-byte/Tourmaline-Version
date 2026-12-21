#!/usr/bin/env python3
"""Tourmaline: graphics of Team Licht and Team Eternity.

Team Licht wears white and gold, Team Eternity black and violet. The trainer pictures and
overworld sprites are recoloured Team Aqua / Team Magma sprites; the two logos of the battle
transition are drawn here. Run from the repository root. Safe to run again.

Writes
  graphics/trainers/front_pics/{licht,eternity}_*.png
  graphics/object_events/pics/people/team_licht/*.png, team_eternity/*.png
  graphics/battle_transitions/team_licht.png/.bin/.pal, team_eternity.png/.bin/.pal
"""
import colorsys
import math
import os
import struct
from PIL import Image, ImageDraw

FP = 'graphics/trainers/front_pics/'
OW = 'graphics/object_events/pics/people/'
BT = 'graphics/battle_transitions/'

# ------------------------------------------------------------ trainer pictures (palette indices)
WHITE3 = [(250, 248, 240), (222, 214, 190), (170, 150, 110)]
GOLD3 = [(255, 222, 100), (236, 176, 40), (176, 118, 16)]
VIOLET3 = [(196, 120, 250), (140, 70, 210), (80, 30, 130)]
BLACK2 = [(64, 56, 80), (40, 34, 52)]

FRONT = {
    # new file: (source, {index: colour})
    'licht_grunt_m': ('aqua_grunt_m', {5: WHITE3[0], 6: WHITE3[1], 7: WHITE3[2], 9: (255, 252, 240),
                                       12: GOLD3[0], 13: GOLD3[1]}),
    'licht_grunt_f': ('aqua_grunt_f', {5: WHITE3[0], 6: WHITE3[1], 7: WHITE3[2], 9: (255, 252, 240),
                                       10: (150, 100, 30), 12: (250, 214, 120), 13: (214, 160, 60)}),
    'licht_admin_m': ('aqua_admin_m', {5: WHITE3[0], 6: WHITE3[1], 7: WHITE3[2], 9: (255, 252, 240),
                                       10: GOLD3[0], 12: GOLD3[1], 13: GOLD3[2]}),
    'licht_admin_f': ('aqua_admin_f', {5: WHITE3[0], 6: WHITE3[1], 7: WHITE3[2], 9: (255, 252, 240),
                                       10: GOLD3[0], 12: GOLD3[1], 13: GOLD3[2]}),
    'licht_leader': ('aqua_leader_archie', {5: (250, 248, 240), 6: (232, 226, 210), 7: (196, 186, 160),
                                            8: (150, 136, 104), 9: (255, 255, 250),
                                            10: GOLD3[2], 12: GOLD3[0], 13: GOLD3[1]}),
    'eternity_grunt_m': ('magma_grunt_m', {5: BLACK2[0], 6: BLACK2[1], 7: (60, 200, 190), 9: (30, 130, 130),
                                           10: VIOLET3[2], 11: (210, 200, 230), 12: VIOLET3[0], 13: VIOLET3[1]}),
    'eternity_grunt_f': ('magma_grunt_f', {5: BLACK2[0], 6: BLACK2[1], 7: (60, 200, 190), 9: (30, 130, 130),
                                           10: VIOLET3[2], 11: (210, 200, 230), 12: VIOLET3[0], 13: VIOLET3[1]}),
    'eternity_admin': ('magma_admin', {5: BLACK2[0], 6: BLACK2[1], 7: (60, 200, 190), 9: (30, 130, 130),
                                       10: VIOLET3[2], 11: (210, 200, 230), 12: VIOLET3[0], 13: VIOLET3[1]}),
    'eternity_leader': ('magma_leader_maxie', {5: (100, 90, 130), 6: (70, 62, 98), 7: (46, 40, 70), 8: (28, 24, 46),
                                               10: (70, 16, 80), 12: (220, 110, 240), 13: (150, 60, 190)}),
}


def front_pics():
    for new, (src, change) in FRONT.items():
        im = Image.open(FP + src + '.png')
        pal = im.getpalette()[:48]
        for i, c in change.items():
            pal[i * 3:i * 3 + 3] = list(c)
        im.putpalette(pal)
        im.save(FP + new + '.png', bits=4)


# ------------------------------------------------------------ overworld sprites (by colour)
def read_jasc(path):
    lines = open(path).read().replace('\r', '').split('\n')
    return [tuple(int(v) for v in lines[3 + i].split()) for i in range(int(lines[2]))]


def hls(c):
    return colorsys.rgb_to_hls(*(v / 255 for v in c))


def ramp(colors, l):
    """Pick from a dark-to-light ramp by lightness."""
    k = min(len(colors) - 1, int(l * len(colors)))
    return colors[k]


def licht(c):
    r, g, b = c
    if b > r + 30 and b >= g:                        # the blue clothes turn white and cream
        return ramp([(150, 132, 96), (200, 188, 156), (236, 230, 212), (252, 250, 244)], hls(c)[1] * 1.15)
    if r > g + 70 and r > b + 20:                    # red accents turn gold
        return ramp(GOLD3[::-1], hls(c)[1] * 1.3)
    return c


def eternity(c):
    r, g, b = c
    if r > g + 70 and r > b + 20:                    # the red hoods turn violet
        return ramp(VIOLET3[::-1], hls(c)[1] * 1.4)
    h, l, s = hls(c)
    if s < 0.18 and 0.2 < l < 0.8:                   # grey trousers turn almost black
        return ramp([(30, 26, 42), (48, 42, 64), (72, 64, 92)], l)
    if b > r + 30 and b >= g:                        # blue details turn teal
        return ramp([(24, 100, 104), (44, 160, 160), (100, 220, 210)], l * 1.2)
    return c


OVERWORLD = {
    'team_licht/grunt_m.png': ('team_aqua/aqua_member_m.png', 'npc_4', licht),
    'team_licht/grunt_f.png': ('team_aqua/aqua_member_f.png', 'npc_4', licht),
    'team_licht/leader.png': ('steven.png', 'npc_4', None),
    'team_eternity/grunt_m.png': ('team_magma/magma_member_m.png', 'npc_2', eternity),
    'team_eternity/grunt_f.png': ('team_magma/magma_member_f.png', 'npc_2', eternity),
    'team_eternity/leader.png': ('team_magma/maxie.png', 'npc_2', eternity),
}


def overworld():
    for new, (src, palname, fn) in OVERWORLD.items():
        im = Image.open(OW + src)
        base = read_jasc('graphics/object_events/palettes/%s.pal' % palname)
        if fn is None:
            # the Licht leader: Steven in a white suit with gold details
            def f(c):
                r, g, b = c
                h, l, sat = hls(c)
                if sum(c) < 40 or (0.02 < h < 0.12 and l > 0.5 and sat > 0.4):
                    return c                          # outline and skin stay
                if r > g + 70 and r > b + 20:
                    return ramp(GOLD3[::-1], l * 1.3)
                return ramp([(150, 132, 96), (200, 188, 156), (236, 230, 212), (252, 250, 244)], l * 1.25)
        else:
            f = fn
        pal = [base[0]] + [f(c) for c in base[1:16]]
        out = im.copy()
        out.putpalette([v for c in pal for v in c])
        os.makedirs(os.path.dirname(OW + new), exist_ok=True)
        out.save(OW + new, bits=4)


# ------------------------------------------------------------ logos
def write_jasc(path, colors):
    out = ['JASC-PAL', '0100', str(len(colors))] + [f'{r} {g} {b}' for r, g, b in colors]
    open(path, 'w', newline='\r\n').write('\n'.join(out) + '\n')


LICHT_PAL = [(0, 0, 0), (56, 34, 0), (150, 92, 12), (230, 170, 30), (255, 220, 90), (255, 248, 214), (255, 255, 255)] + [(0, 0, 0)] * 9
ETERNITY_PAL = [(0, 0, 0), (14, 8, 26), (60, 20, 100), (120, 50, 190), (186, 96, 240), (236, 196, 255), (255, 255, 255)] + [(0, 0, 0)] * 9


def logo_licht():
    W, H, cx, cy = 240, 160, 120, 80
    img = Image.new('P', (W, H), 0)
    d = ImageDraw.Draw(img)
    rays = 12
    for k in range(rays):
        a = 2 * math.pi * k / rays - math.pi / 2
        long_ = k % 2 == 0
        rr = 74 if long_ else 58
        half = 0.16 if long_ else 0.13
        tip = (cx + rr * math.cos(a), cy + rr * math.sin(a))
        l = (cx + 34 * math.cos(a - half), cy + 34 * math.sin(a - half))
        r = (cx + 34 * math.cos(a + half), cy + 34 * math.sin(a + half))
        d.polygon([l, tip, r], fill=3 if long_ else 2, outline=1)
        # light edge on one side of each ray
        mid = (cx + 36 * math.cos(a), cy + 36 * math.sin(a))
        d.line([mid, tip], fill=4 if long_ else 3)
    d.ellipse([cx - 40, cy - 40, cx + 40, cy + 40], fill=1)
    d.ellipse([cx - 38, cy - 38, cx + 38, cy + 38], fill=4)
    d.ellipse([cx - 31, cy - 31, cx + 31, cy + 31], fill=1)
    d.ellipse([cx - 29, cy - 29, cx + 29, cy + 29], fill=2)
    # an eight-pointed star in the middle
    pts = []
    for k in range(16):
        a = 2 * math.pi * k / 16 - math.pi / 2
        rr = 24 if k % 2 == 0 else 9
        pts.append((cx + rr * math.cos(a), cy + rr * math.sin(a)))
    d.polygon(pts, fill=5, outline=1)
    d.ellipse([cx - 5, cy - 5, cx + 5, cy + 5], fill=6)
    return img


def logo_eternity():
    W, H, cx, cy = 240, 160, 120, 80
    img = Image.new('P', (W, H), 0)
    d = ImageDraw.Draw(img)
    # a broken ring
    d.ellipse([cx - 76, cy - 76, cx + 76, cy + 76], fill=1)
    d.ellipse([cx - 73, cy - 73, cx + 73, cy + 73], fill=2)
    d.ellipse([cx - 66, cy - 66, cx + 66, cy + 66], fill=1)
    d.ellipse([cx - 63, cy - 63, cx + 63, cy + 63], fill=0)
    for a in (math.pi / 4, 3 * math.pi / 4, 5 * math.pi / 4, 7 * math.pi / 4):
        x, y = cx + 70 * math.cos(a), cy + 70 * math.sin(a)
        d.ellipse([x - 7, y - 7, x + 7, y + 7], fill=0)
    # the infinity sign
    pts = []
    for k in range(720):
        t = 2 * math.pi * k / 720
        den = 1 + math.sin(t) ** 2
        pts.append((cx + 92 * math.cos(t) / den, cy + 92 * math.sin(t) * math.cos(t) / den))
    for r, col in ((11, 1), (9, 3)):
        for x, y in pts:
            d.ellipse([x - r, y - r, x + r, y + r], fill=col)
    for x, y in pts:                                   # a light stripe on the upper side
        d.ellipse([x - 2, y - 5, x + 2, y - 3], fill=4)
    for x, y in pts[::90]:
        d.ellipse([x - 1, y - 5, x + 1, y - 3], fill=5)
    # a star where the sign crosses
    d.polygon([(cx, cy - 13), (cx + 4, cy - 4), (cx + 13, cy), (cx + 4, cy + 4),
               (cx, cy + 13), (cx - 4, cy + 4), (cx - 13, cy), (cx - 4, cy - 4)], fill=6, outline=1)
    return img


def save_logo(img, pal, name):
    W, H = img.size
    px = img.load()
    tiles, index, tmap = [tuple([0] * 64)], {tuple([0] * 64): 0}, []
    for ty in range(32):
        for tx in range(32):
            if tx < W // 8 and ty < H // 8:
                t = tuple(px[tx * 8 + x, ty * 8 + y] for y in range(8) for x in range(8))
            else:
                t = tuple([0] * 64)
            if t not in index:
                index[t] = len(tiles)
                tiles.append(t)
            tmap.append(index[t])
    cols = 16
    sheet = Image.new('P', (cols * 8, ((len(tiles) + cols - 1) // cols) * 8), 0)
    sp = sheet.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                sp[(i % cols) * 8 + x, (i // cols) * 8 + y] = t[y * 8 + x]
    sheet.putpalette([v for c in pal for v in c])
    sheet.save(BT + name + '.png', bits=4)
    open(BT + name + '.bin', 'wb').write(struct.pack('<1024H', *[(15 << 12) | t for t in tmap]))
    write_jasc(BT + name + '.pal', pal)
    print(name, len(tiles), 'tiles')


def preview(path):
    out = Image.new('RGB', (240 * 2 + 192 * 5, 192 * 2), (90, 90, 110))
    for k, (name, pal) in enumerate((('team_licht', LICHT_PAL), ('team_eternity', ETERNITY_PAL))):
        im = (logo_licht() if k == 0 else logo_eternity()).convert('RGB')
        im.putpalette if False else None
        lg = (logo_licht() if k == 0 else logo_eternity())
        lg.putpalette([v for c in pal for v in c])
        out.paste(lg.convert('RGB'), (k * 240, 0))
    names = list(FRONT)
    for i, n in enumerate(names):
        im = Image.open(FP + n + '.png').convert('RGB').resize((96, 96), Image.NEAREST)
        out.paste(im, (480 + (i % 10) * 96, (i // 10) * 96))
    for i, n in enumerate(OVERWORLD):
        im = Image.open(OW + n).convert('RGB')
        im = im.resize((im.width * 3, im.height * 3), Image.NEAREST)
        out.paste(im.crop((0, 0, min(im.width, 288), 96)), (480 + (i % 3) * 300, 192 + (i // 3) * 96))
    out.save(path)


if __name__ == '__main__':
    import sys
    front_pics()
    overworld()
    save_logo(logo_licht(), LICHT_PAL, 'team_licht')
    save_logo(logo_eternity(), ETERNITY_PAL, 'team_eternity')
    if len(sys.argv) > 1:
        preview(sys.argv[1])
