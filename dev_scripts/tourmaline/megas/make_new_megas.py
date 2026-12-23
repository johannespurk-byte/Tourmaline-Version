#!/usr/bin/env python3
"""Tourmaline: sprites for the new Mega forms (Calyrex Ice and Shadow, Exploud, Yveltal, Xerneas,
Flygon, Vivillon, Gogoat, Volcanion, Eternatus, Lunatone, Solrock, Ho-Oh, Lugia, Groudon, Kyogre,
Regigigas, Primal Rayquaza, Zoroark, Hisuian Zoroark, Luxray, Galvantula, Tropius,
Furret and Flamigo). --only A,B builds only the named ones.

Each Mega starts from the base form's sprites and gets its own colours, hand-drawn
additions from mega_art.py (ghost wings, ice crystals, speaker cones, a halo ring,
blossoms) and a glowing one-pixel Mega aura around its new outline. Writes graphics/pokemon/<mon>/<form>/ and, with
--preview DIR, an enlarged side-by-side preview. Run from the repository root.
"""
import colorsys, os, shutil, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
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


# second batch: Flygon, Vivillon, Gogoat, Volcanion, Eternatus, Lunatone, Solrock, Ho-Oh, Lugia,
# Groudon, Kyogre, Regigigas and Primal Rayquaza
MEGAS += [
    # Dragon/Bug: emerald body, crimson aura, bug antennae and a second pair of wings
    ('FlygonMega', 'flygon', 'anim_front', 'flygon/mega',
     [(60, 170, 150, 1.1, 0.95, 0.2)], [(60, 170, 45, 1.0, 1.0, 0.2)], (232, 56, 72), (248, 200, 64)),
    # Bug/Flying: violet wings with scales in many colours
    ('VivillonMega', 'vivillon/meadow', 'anim_front', 'vivillon/mega',
     [(280, 360, 265, 1.0, 1.0, 0.2), (0, 20, 250, 1.0, 0.9, 0.2)], [(0, 360, 200, 1.0, 1.0, 0.2)], (248, 200, 64), (120, 232, 248)),
    # Grass/Ground: deep green mane, leaves and a blossom on the horns
    ('GogoatMega', 'gogoat', 'anim_front', 'gogoat/mega',
     [(90, 170, 120, 1.1, 0.9, 0.2)], [(90, 170, 60, 1.0, 1.0, 0.2)], (120, 224, 96), (248, 200, 96)),
    # Fire/Water: darker red, bright water rings, steam clouds
    ('VolcanionMega', 'volcanion', 'anim_front', 'volcanion/mega',
     [(0, 30, 355, 1.1, 0.9, 0.25), (170, 210, 190, 1.2, 1.05, 0.2)], [(0, 30, 30, 1.0, 1.0, 0.25)], (200, 232, 248), (248, 168, 64)),
    # Dragon/Poison: magenta body, toxic green core and poison bubbles
    ('EternatusMega', 'eternatus', 'front', 'eternatus/mega',
     [(230, 300, 285, 1.1, 1.0, 0.2), (330, 20, 110, 1.0, 1.1, 0.3)], [(330, 20, 300, 1.0, 1.0, 0.3)], (128, 232, 64), (248, 96, 200)),
    # Rock/Ghost: the moon turns dark violet, ghost lights around it
    ('LunatoneMega', 'lunatone', 'anim_front', 'lunatone/mega',
     [(25, 70, 265, 1.4, 0.75, 0.1)], [(25, 70, 200, 1.4, 0.75, 0.1)], (168, 120, 248), (120, 232, 248)),
    # Rock/Fire: red-hot body, golden rays and a ring of flame behind it
    ('SolrockMega', 'solrock', 'anim_front', 'solrock/mega',
     [(5, 35, 355, 1.15, 0.95, 0.3), (38, 65, 45, 1.1, 1.1, 0.25)], [(5, 35, 280, 1.0, 1.0, 0.3)], (248, 168, 40), (200, 120, 248)),
    # Fire/Fairy: the green wing tips turn fairy pink, a golden halo between the wings
    ('HoOhMega', 'ho_oh', 'anim_front', 'ho_oh/mega',
     [(70, 170, 325, 1.0, 1.05, 0.2)], [(70, 170, 200, 1.0, 1.0, 0.2)], (248, 168, 216), (248, 232, 120)),
    # Psychic/Water: violet fins and floating psychic orbs
    ('LugiaMega', 'lugia', 'anim_front', 'lugia/mega',
     [(195, 255, 290, 1.15, 1.0, 0.25)], [(195, 255, 330, 1.0, 1.0, 0.25)], (200, 120, 248), (120, 200, 248)),
    # Ground/Fire: glowing orange body and magma cracks on the belly
    ('GroudonMega', 'groudon', 'anim_front', 'groudon/mega',
     [(340, 25, 15, 1.1, 1.1, 0.3)], [(340, 25, 45, 1.0, 1.0, 0.3)], (248, 200, 48), (248, 96, 40)),
    # Water/Ice: icy blue body, pale lines, snow crystals
    ('KyogreMega', 'kyogre', 'anim_front', 'kyogre/mega',
     [(200, 245, 192, 0.7, 1.25, 0.25), (340, 25, 190, 0.6, 1.3, 0.3)], [(200, 245, 240, 0.6, 1.2, 0.2)], (200, 240, 248), (248, 248, 248)),
    # Primal Dragon/Electric: jade body, glowing cyan rings, golden fins, lightning
    ('RayquazaPrimal', 'rayquaza', 'anim_front', 'rayquaza/primal',
     [(90, 175, 158, 1.1, 0.95, 0.2), (40, 75, 185, 1.0, 1.15, 0.3), (330, 25, 45, 1.0, 1.1, 0.3)],
     [(0, 360, 280, 1.0, 1.0, 0.2)], (120, 232, 248), (248, 232, 96)),
    # Grass/Normal: the golden parts turn mossy green, leaves on its shoulders
    ('RegigigasMega', 'regigigas', 'anim_front', 'regigigas/mega',
     [(28, 60, 95, 1.0, 0.9, 0.25)], [(28, 60, 60, 1.0, 1.0, 0.25)], (112, 216, 96), (248, 232, 120)),
]


# third batch: Zoroark, Hisuian Zoroark, Luxray, Galvantula, Tropius, Furret and Flamigo
MEGAS += [
    # Ghost: the red mane turns ghostly violet, ghost lights around it
    ('ZoroarkMega', 'zoroark', 'anim_front', 'zoroark/mega',
     [(330, 25, 275, 1.0, 1.0, 0.25)], [(0, 360, 185, 1.0, 1.0, 0.25)], (176, 120, 232), (120, 232, 248)),
    # Ghost/Dark: the red hair turns deep magenta, dark ghost lights
    ('ZoroarkHisuiMega', 'zoroark/hisui', 'front', 'zoroark/hisui_mega',
     [(330, 30, 295, 1.05, 0.85, 0.25)], [(0, 360, 200, 1.0, 1.0, 0.25)], (232, 96, 200), (120, 232, 248)),
    # Dark/Electric: the blue fur turns deep night blue, lightning
    ('LuxrayMega', 'luxray', 'anim_front', 'luxray/mega',
     [(190, 250, 232, 1.2, 0.72, 0.2)], [(190, 250, 280, 1.0, 1.0, 0.2)], (248, 224, 64), (200, 120, 248)),
    # Electric/Bug: brighter yellow and blue, a web in the corners
    ('GalvantulaMega', 'galvantula', 'anim_front', 'galvantula/mega',
     [(40, 65, 52, 1.1, 1.1, 0.25), (190, 250, 205, 1.1, 1.1, 0.2)], [(40, 65, 120, 1.0, 1.0, 0.25)], (120, 232, 248), (248, 232, 96)),
    # Grass/Dragon: the brown body turns dragon teal
    ('TropiusMega', 'tropius', 'anim_front', 'tropius/mega',
     [(12, 38, 168, 0.9, 0.95, 0.2)], [(12, 38, 205, 1.0, 1.0, 0.2)], (128, 232, 96), (248, 200, 96)),
    # Normal/Fighting: red-brown stripes and fighting flames
    ('FurretMega', 'furret', 'anim_front', 'furret/mega',
     [(15, 36, 6, 1.2, 0.85, 0.4)], [(15, 36, 340, 1.0, 1.0, 0.25)], (248, 136, 40), (248, 200, 64)),
    # Fighting/Flying: deeper red-pink feathers, wind arcs
    ('FlamigoMega', 'flamigo', 'front', 'flamigo/mega',
     [(315, 12, 348, 1.2, 0.95, 0.2)], [(315, 12, 200, 1.0, 1.0, 0.2)], (248, 96, 48), (120, 232, 248)),
]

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

from mega_art import ART, COLORS

def dist(a, b):
    return sum((x - y) ** 2 for x, y in zip(a, b))

def merge_slot(images, pal, keep_out):
    used = set()
    for im in images:
        used |= set(im.getdata())
    for i in range(15, 0, -1):
        if i not in used and i not in keep_out:
            return i, images
    cand = sorted(used - {0} - set(keep_out))
    _, keep, drop = min((dist(pal[i], pal[j]), i, j) for i in cand for j in cand if i < j)
    images = [im.point(lambda p: keep if p == drop else p) for im in images]
    return drop, images

def stamp(im, art, x0, y0, cmap, oy=0, under=False):
    px = im.load()
    orig = im.copy().load()
    for y, row in enumerate(art):
        for x, ch in enumerate(row):
            if ch == '.':
                continue
            X, Y = x0 + x, y0 + y
            if 0 <= X < 64 and 0 <= Y < 64:
                if under and orig[X, Y + oy] != 0:
                    continue
                px[X, Y + oy] = cmap[ch]

def build(name, base, front, new, rules, srules, aura, saura, preview):
    B = 'graphics/pokemon/%s/' % base
    N = 'graphics/pokemon/%s/' % new
    pal, spal = read_pal(B + 'normal.pal'), read_pal(B + 'shiny.pal')
    f, b = Image.open(B + front + '.png'), Image.open(B + 'back.png')
    pal_n, pal_s = recolor(pal, rules), recolor(spal, srules)
    art = ART[name]
    chars = sorted({c for fr in art['front'] for st in fr for r in st[0] for c in r} | {c for st in art['back'] for r in st[0] for c in r})
    chars = [c for c in chars if c != '.']
    imgs = [f, b]
    reserved = []
    # outline colour: the darkest colour of the sprite
    outline = min(range(1, 16), key=lambda i: sum(pal_n[i]))
    cmap = {'#': outline}
    reserved.append(outline)
    # aura slot first
    aidx, imgs = merge_slot(imgs, pal_n, reserved); reserved.append(aidx)
    for c in chars:
        if c == '#':
            continue
        want = COLORS[c]
        near = min(range(1, 16), key=lambda i: dist(pal_n[i], want))
        if dist(pal_n[near], want) <= 24 * 24 and near != aidx:
            cmap[c] = near
            reserved.append(near)
            continue
        idx, imgs = merge_slot(imgs, pal_n, reserved)
        reserved.append(idx)
        pal_n[idx] = want
        # shiny: same addition colour, hue taken from what the shiny base does is out of scope
        pal_s[idx] = want
        cmap[c] = idx
    f, b = imgs
    f, b = f.copy(), b.copy()
    for k, frame in enumerate(art['front']):
        for st in frame:
            stamp(f, st[0], st[1], st[2], cmap, oy=64 * k, under=len(st) > 3)
    for st in art['back']:
        stamp(b, st[0], st[1], st[2], cmap, under=len(st) > 3)
    pal_n[aidx], pal_s[aidx] = aura, saura
    f, b = add_aura(f, aidx), add_aura(b, aidx)
    for im in (f, b):
        im.putpalette(sum((list(c) for c in pal_n), []))
    if preview is None:
        os.makedirs(N, exist_ok=True)
        f.save(N + front + '.png', transparency=0)
        b.save(N + 'back.png', transparency=0)
        write_pal(N + 'normal.pal', pal_n)
        write_pal(N + 'shiny.pal', pal_s)
        shutil.copyfile(B + 'icon.png', N + 'icon.png')
    return f, b, pal_n, pal_s, Image.open(B + front + '.png'), pal

def show(im, p, fr=0):
    c = im.crop((0, fr * 64, 64, 64 + fr * 64))
    out = Image.new('RGB', (64, 64), (255, 255, 255))
    px = c.load()
    for y in range(64):
        for x in range(64):
            if px[x, y]:
                out.putpixel((x, y), tuple(p[px[x, y]]))
    return out

def main():
    preview = sys.argv[sys.argv.index('--preview') + 1] if '--preview' in sys.argv else None
    rows = []
    only = sys.argv[sys.argv.index('--only') + 1].split(',') if '--only' in sys.argv else None
    for m in MEGAS:
        if only and m[0] not in only:
            continue
        f, b, pn, ps, of, op = build(*m, preview)
        frames = f.height // 64
        row = [show(of, op, 0)] + [show(f, pn, k) for k in range(frames)] + [show(f, ps, 0), show(b, pn)]
        rows.append(row)
    if preview:
        W = max(len(r) for r in rows)
        sh = Image.new('RGB', (W * 66, len(rows) * 66), (180, 180, 180))
        for y, r in enumerate(rows):
            for x, c in enumerate(r):
                sh.paste(c, (x * 66, y * 66))
        sh.resize((sh.width * 3, sh.height * 3), Image.NEAREST).save(preview)
    print('ok')


main()
