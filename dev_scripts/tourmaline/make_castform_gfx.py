#!/usr/bin/env python3
"""Tourmaline: graphics for the four new Castform forms (Sandy, Stormy, Aurora, Eclipse).

Each form reuses the shape of an existing form and gets its own hand-made palette:
  sandy   - the snowy shape: a whirlwind of sand around a sandstone body
  stormy  - the rainy shape: a dark storm drop with lightning-yellow glints on a thundercloud
  aurora  - the snowy shape: a green aurora ribbon around a glowing magenta body
  eclipse - the sunny shape: a black moon face with a violet corona and a golden rim
Shiny palettes, overworld palettes and the icon are derived from these.
Run from the repository root; writes graphics/pokemon/castform/<form>/.
"""
import colorsys, os, shutil, sys
from PIL import Image

R = 'graphics/pokemon/castform/'

def read_pal(p):
    L = open(p).read().split('\n')[3:19]
    return [tuple(int(x) for x in l.split()) for l in L if l.strip()]

def write_pal(p, cols):
    with open(p, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for c in cols:
            f.write('%d %d %d\n' % tuple(max(0, min(255, int(v))) for v in c))

# index -> colour, for the palette of the base shape (index 0 stays transparent)
FORMS = {
    'sandy': ('snowy', {
        1: (74, 48, 24), 12: (122, 86, 44), 9: (194, 148, 80), 8: (226, 188, 118), 11: (248, 228, 174),
        10: (92, 52, 34), 2: (152, 90, 48), 3: (192, 126, 66), 6: (236, 184, 116),
        4: (206, 84, 96), 5: (246, 156, 160), 7: (176, 150, 116), 13: (82, 70, 56),
    }),
    'aurora': ('snowy', {
        1: (18, 66, 84), 12: (34, 116, 128), 9: (58, 196, 162), 8: (124, 240, 186), 11: (214, 255, 236),
        10: (96, 34, 112), 2: (168, 66, 178), 3: (214, 112, 214), 6: (255, 196, 246),
        4: (116, 28, 92), 5: (250, 142, 204), 7: (150, 190, 236), 13: (50, 70, 96),
    }),
    'stormy': ('rainy', {
        1: (30, 26, 58), 10: (48, 42, 92), 2: (64, 54, 128), 3: (92, 78, 168), 4: (128, 110, 208),
        9: (104, 92, 164), 7: (160, 140, 222), 8: (250, 222, 86), 6: (255, 250, 170),
        5: (234, 150, 200), 11: (116, 116, 138), 12: (76, 76, 96), 13: (40, 40, 54),
    }),
    'eclipse': ('sunny', {
        1: (28, 14, 40), 10: (48, 28, 70), 2: (40, 30, 62), 3: (66, 50, 100),
        8: (124, 72, 176), 9: (72, 40, 114), 4: (176, 126, 228),
        7: (226, 160, 52), 6: (255, 222, 110), 5: (204, 92, 160),
        11: (92, 82, 124), 12: (144, 134, 176), 13: (40, 36, 58),
    }),
}

def hsv_shift(c, dh=0.0, ds=1.0, dv=1.0):
    h, s, v = colorsys.rgb_to_hsv(*(x / 255 for x in c))
    r, g, b = colorsys.hsv_to_rgb((h + dh) % 1.0, min(1, s * ds), min(1, v * dv))
    return (r * 255, g * 255, b * 255)

SHINY = {
    'sandy': lambda c: hsv_shift(c, 0.0, 0.35, 1.12),     # pale silver sand
    'aurora': lambda c: hsv_shift(c, 0.5),                # pink ribbon, green body
    'stormy': lambda c: hsv_shift(c, 0.38),               # crimson storm
    'eclipse': lambda c: hsv_shift(c, 0.26, 1.1, 1.05),   # blood-red corona
}
KEEP = (0, 14, 15)  # transparent, white, black

def nearest(c, pal, skip0=True):
    best, bi = None, 0
    for i, p in enumerate(pal):
        if skip0 and i == 0:
            continue
        d = sum((a - b) ** 2 for a, b in zip(c, p))
        if best is None or d < best:
            best, bi = d, i
    return bi

def build(form):
    base, table = FORMS[form]
    src = R + base + '/'
    dst = R + form + '/'
    os.makedirs(dst, exist_ok=True)
    bpal = read_pal(src + 'normal.pal')
    npal = [table.get(i, bpal[i]) for i in range(16)]
    spal = [npal[i] if i in KEEP else SHINY[form](npal[i]) for i in range(16)]
    for name in ('anim_front.png', 'back.png', 'front_gba.png', 'back_gba.png', 'overworld.png', 'icon.png'):
        shutil.copy(src + name, dst + name)
    write_pal(dst + 'normal.pal', npal)
    write_pal(dst + 'shiny.pal', spal)
    # GBA-style pics: same remap through their own palette
    for gp, out in (('normal_gba.pal', npal), ('shiny_gba.pal', spal)):
        g = read_pal(src + gp)
        write_pal(dst + gp, [g[0]] + [out[nearest(c, bpal)] for c in g[1:]])
    # overworld palettes: every colour goes to the nearest base colour's new colour
    for op, out in (('overworld_normal.pal', npal), ('overworld_shiny.pal', spal)):
        o = read_pal(src + op)
        write_pal(dst + op, [o[0]] + [out[nearest(c, bpal)] for c in o[1:]])
    # the PNG's own palette as well, so the files look right in an image viewer
    for name in ('anim_front.png', 'back.png'):
        im = Image.open(dst + name)
        flat = [int(v) for c in npal for v in c]
        im.putpalette(flat + [0] * (768 - len(flat)))
        im.save(dst + name)
    # icon: recolour, then fit to the icon palette that matches best
    icon = Image.open(src + 'icon.png')
    ipal = icon.getpalette()[:48]
    ipal = [tuple(ipal[i:i + 3]) for i in range(0, 48, 3)]
    icon_pals = [read_pal('graphics/pokemon/icon_palettes/pal%d.pal' % k) for k in range(3)]
    px = list(icon.getdata())
    want = {}
    for i in set(px):
        if i == 0:
            continue
        want[i] = npal[nearest(ipal[i], bpal)] if ipal[i] not in ((0, 0, 0), (255, 255, 255), (65, 65, 65)) else ipal[i]
    best = None
    for k, ip in enumerate(icon_pals):
        err = sum(min(sum((a - b) ** 2 for a, b in zip(w, p)) for p in ip[1:]) * px.count(i) for i, w in want.items())
        if best is None or err < best[0]:
            best = (err, k)
    k = best[1]
    ip = icon_pals[k]
    m = {0: 0}
    for i, w in want.items():
        m[i] = nearest(w, ip)
    out = Image.new('P', icon.size)
    out.putdata([m[p] for p in px])
    flat = [v for c in ip for v in c]
    out.putpalette(flat + [0] * (768 - len(flat)))
    out.save(dst + 'icon.png')
    return k

if __name__ == '__main__':
    res = {f: build(f) for f in FORMS}
    print('icon palettes:', res)
