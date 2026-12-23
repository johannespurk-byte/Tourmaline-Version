#!/usr/bin/env python3
"""Tourmaline: sprites for the new Mega forms (Calyrex Ice and Shadow, Exploud, Yveltal, Xerneas).

Each Mega starts from the base form's sprites and gets its own colours plus a glowing
one-pixel Mega aura around its outline. Writes graphics/pokemon/<mon>/<form>/ and, with
--preview DIR, an enlarged side-by-side preview. Run from the repository root.
"""
import colorsys, os, shutil, sys
from PIL import Image

def read_pal(p):
    v = open(p).read().split()
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(16)]

def write_pal(p, pal):
    with open(p, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in pal))

def hsv(c):
    return colorsys.rgb_to_hsv(*(x / 255 for x in c))

def rgb(h, s, v):
    return tuple(min(248, max(0, round(x * 255 / 8) * 8)) for x in colorsys.hsv_to_rgb(h % 1, min(1, s), min(1, v)))

def recolor(pal, rules):
    """rules: list of (hue_from, hue_to, new_hue, sat_mul, val_mul, min_sat); hue in degrees."""
    out = list(pal)
    for i, c in enumerate(pal[1:], 1):
        h, s, v = hsv(c)
        for a, b, nh, sm, vm, ms in rules:
            deg = h * 360
            if (a <= deg <= b if a <= b else (deg >= a or deg <= b)) and s >= ms:
                out[i] = rgb(nh / 360 if nh is not None else h, s * sm, v * vm)
                break
    return out

# name, base dir, front file, new dir, normal rules, shiny rules, aura normal, aura shiny
MEGAS = [
    # Ghost/Fairy: the dark horse turns violet-black, the blue flames and eyes glow pink
    ('CalyrexShadowMega', 'calyrex/shadow', 'front', 'calyrex/shadow_mega',
     [(180, 280, 320, 1.1, 1.05, 0.15)], [(0, 360, 300, 1.0, 1.0, 0.25)], (248, 120, 200), (176, 248, 248)),
    # Ice/Fighting: icy white-blue body, the blue parts become deep ice blue, a red battle aura
    ('CalyrexIceMega', 'calyrex/ice', 'front', 'calyrex/ice_mega',
     [(195, 260, 205, 1.25, 1.0, 0.15)], [(195, 260, 45, 1.0, 1.0, 0.15)], (232, 64, 40), (248, 200, 64)),
    # Normal/Sound: the yellow speakers turn Sound-teal, a teal sound aura
    ('ExploudMega', 'exploud', 'anim_front', 'exploud/mega',
     [(30, 70, 172, 1.0, 1.0, 0.2), (250, 340, 270, 1.15, 0.95, 0.15)], [(30, 70, 300, 1.0, 1.0, 0.2)], (72, 224, 200), (248, 168, 216)),
    # Dark/Flying: deeper crimson wings, a blood-red aura
    ('YveltalMega', 'yveltal', 'anim_front', 'yveltal/mega',
     [(330, 30, 350, 1.15, 0.9, 0.2)], [(330, 30, 280, 1.0, 1.0, 0.2)], (200, 24, 56), (160, 72, 232)),
    # Fairy/Grass: the blue body turns forest green, a leaf-green aura
    ('XerneasMega', 'xerneas/active', 'anim_front', 'xerneas/mega',
     [(180, 260, 140, 1.1, 1.0, 0.15)], [(180, 260, 100, 1.0, 1.0, 0.15)], (112, 232, 96), (248, 200, 232)),
]

def free_index(images, pal):
    used = set()
    for im in images:
        used |= set(im.getdata())
    for i in range(15, 0, -1):
        if i not in used:
            return i, images
    # merge the two most similar colours so one slot becomes free
    cand = sorted(used - {0})
    best = min(((sum((a - b) ** 2 for a, b in zip(pal[i], pal[j])), i, j) for i in cand for j in cand if i < j))
    _, keep, drop = best
    images = [im.point(lambda p: keep if p == drop else p) for im in images]
    for im in images:
        im.putpalette(sum((list(c) for c in pal), []))
    return drop, images

def add_aura(im, idx):
    w, h = im.size
    src = im.load()
    out = im.copy()
    dst = out.load()
    for y in range(h):
        for x in range(w):
            if src[x, y] != 0:
                continue
            fy = y % 64
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nx, ny = x + dx, y + dy
                if 0 <= nx < w and 0 <= ny < h and (ny // 64) == (y // 64) and src[nx, ny] != 0:
                    dst[x, y] = idx
                    break
    return out

def main():
    preview = sys.argv[sys.argv.index('--preview') + 1] if '--preview' in sys.argv else None
    rows = []
    for name, base, front, new, rules, srules, aura, saura in MEGAS:
        B = 'graphics/pokemon/%s/' % base
        N = 'graphics/pokemon/%s/' % new
        os.makedirs(N, exist_ok=True)
        pal, spal = read_pal(B + 'normal.pal'), read_pal(B + 'shiny.pal')
        f, b = Image.open(B + front + '.png'), Image.open(B + 'back.png')
        idx, (f, b) = free_index([f, b], pal)
        npal, nspal = recolor(pal, rules), recolor(spal, srules)
        npal[idx], nspal[idx] = aura, saura
        f, b = add_aura(f, idx), add_aura(b, idx)
        for im in (f, b):
            im.putpalette(sum((list(c) for c in npal), []))
        f.save(N + front + '.png', transparency=0)
        b.save(N + 'back.png', transparency=0)
        write_pal(N + 'normal.pal', npal)
        write_pal(N + 'shiny.pal', nspal)
        shutil.copyfile(B + 'icon.png', N + 'icon.png')
        if preview:
            def show(im, p):
                im = im.crop((0, 0, 64, 64)).convert('P')
                im.putpalette(sum((list(c) for c in p), []))
                return im.convert('RGB')
            ob = Image.open(B + front + '.png')
            rows.append([show(ob, pal), show(f, npal), show(f, nspal), show(b, npal)])
    if preview:
        sheet = Image.new('RGB', (4 * 64, len(rows) * 64), (255, 255, 255))
        for r, row in enumerate(rows):
            for c, im in enumerate(row):
                bg = Image.new('RGB', (64, 64), (230, 230, 230))
                sheet.paste(im, (c * 64, r * 64))
        sheet.resize((sheet.width * 3, sheet.height * 3), Image.NEAREST).save(preview)
    print('ok')

main()
