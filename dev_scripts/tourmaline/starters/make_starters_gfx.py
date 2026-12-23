#!/usr/bin/env python3
"""Tourmaline: writes the graphics of the nine new starters and their three Megas.

Front (two frames), back, palettes (normal and shiny), menu icon, follower sprite and
footprint, all drawn from the designs in starters_art.py. Run from the repository root:
    python3 dev_scripts/tourmaline/starters/make_starters_gfx.py [--preview FILE]
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image
from sprite_lib import Figure, to_image, blank, paste
from starters_art import FORMS
from render_forms import front_grid, back_grid, ow_frames, icon_frames

DIRS = {
    'LOTLING': 'lotling', 'LOTARI': 'lotari', 'MANDALOTUS': 'mandalotus', 'MANDALOTUS_MEGA': 'mandalotus/mega',
    'EMBERKIT': 'emberkit', 'CINDERLYNX': 'cinderlynx', 'FROSTBLAZE': 'frostblaze', 'FROSTBLAZE_MEGA': 'frostblaze/mega',
    'FINNIP': 'finnip', 'REEFLANCE': 'reeflance', 'TOXIRION': 'toxirion', 'TOXIRION_MEGA': 'toxirion/mega',
}
OW_HEIGHT = {'LOTLING': 21, 'LOTARI': 27, 'MANDALOTUS': 30, 'EMBERKIT': 20, 'CINDERLYNX': 26, 'FROSTBLAZE': 30,
             'FINNIP': 18, 'REEFLANCE': 27, 'TOXIRION': 30}
ICON_HEIGHT = {'LOTLING': 22, 'LOTARI': 26, 'MANDALOTUS': 29, 'EMBERKIT': 22, 'CINDERLYNX': 26, 'FROSTBLAZE': 29,
               'FINNIP': 20, 'REEFLANCE': 27, 'TOXIRION': 29}
PAW = ['................', '................', '.....##..##.....', '.....##..##.....', '..##........##..', '..##.##..##.##..',
       '.....######.....', '....########....', '....########....', '.....######.....', '................',
       '................', '................', '................', '................', '................']
FIN = ['................', '................', '.......##.......', '......####......', '.....##..##.....', '....##....##....',
       '...##......##...', '................', '.......##.......', '......####......', '.....##..##.....', '....##....##....',
       '...##......##...', '................', '................', '................']


def write_pal(path, pal):
    with open(path, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % tuple(c) for c in pal))


def read_pal(path):
    v = open(path).read().split()[3:]
    return [tuple(map(int, v[i * 3:i * 3 + 3])) for i in range(16)]


def icon_image(frames, pal):
    pals = [read_pal('graphics/pokemon/icon_palettes/pal%d.pal' % i) for i in range(6)]
    used = sorted({c for g in frames for row in g for c in row if c})
    def cost(ip):
        return sum(min(sum((a - b) ** 2 for a, b in zip(pal[c], ip[j])) for j in range(1, 16)) for c in used)
    best = min(range(6), key=lambda i: cost(pals[i]))
    ip = pals[best]
    remap = {0: 0}
    for c in used:
        remap[c] = min(range(1, 16), key=lambda j: sum((a - b) ** 2 for a, b in zip(pal[c], ip[j])))
    g = blank(32, 64)
    for k, fr in enumerate(frames):
        paste(g, [[remap[c] for c in row] for row in fr], 0, 32 * k)
    return to_image(g, ip), best


def build(key, out_root='graphics/pokemon', preview=None):
    fn, pal, shiny, mats = FORMS[key]
    fig = Figure(mats)
    f0, f1 = front_grid(fig, fn(0)), front_grid(fig, fn(1))
    back = back_grid(fig, fn(0))
    info = {}
    if preview is not None:
        preview.append((key, f0, f1, back, pal, shiny))
    d = os.path.join(out_root, DIRS[key])
    os.makedirs(d, exist_ok=True)
    anim = blank(64, 128)
    paste(anim, f0, 0, 0)
    paste(anim, f1, 0, 64)
    to_image(anim, pal).save(os.path.join(d, 'anim_front.png'))
    to_image(back, pal).save(os.path.join(d, 'back.png'))
    write_pal(os.path.join(d, 'normal.pal'), pal)
    write_pal(os.path.join(d, 'shiny.pal'), shiny)
    fig32 = Figure(mats, 32, 32)
    base = key.replace('_MEGA', '')
    ih = ICON_HEIGHT.get(base, 29)
    icon, ipal = icon_image(icon_frames(fig32, fn(0), ih if key == base else 30), pal)
    icon.save(os.path.join(d, 'icon.png'))
    info['icon_pal'] = ipal
    if key in OW_HEIGHT:
        frames = ow_frames(fig32, fn(0), fn(1), OW_HEIGHT[key])
        ow = blank(192, 32)
        for k, fr in enumerate(frames):
            paste(ow, fr, 32 * k, 0)
        to_image(ow, pal).save(os.path.join(d, 'overworld.png'))
        write_pal(os.path.join(d, 'overworld_normal.pal'), pal)
        write_pal(os.path.join(d, 'overworld_shiny.pal'), shiny)
        rows = FIN if base in ('FINNIP', 'REEFLANCE', 'TOXIRION') else PAW
        fp = Image.new('P', (16, 16))
        fp.putdata([1 if ch == '#' else 0 for r in rows for ch in r])
        fp.putpalette([255, 255, 255, 98, 98, 98])
        fp.save(os.path.join(d, 'footprint.png'), bits=1)
    # sizes for the species data: the box of the visible pixels, in steps of 8
    def box(g):
        ys = [y for y, row in enumerate(g) if any(row)]
        xs = [x for x in range(64) if any(row[x] for row in g)]
        return min(xs), min(ys), max(xs), max(ys)
    x0, y0, x1, y1 = box(f0)
    info['front_size'] = (min(64, ((x1 - x0) // 8 + 1) * 8), min(64, ((y1 - y0) // 8 + 1) * 8))
    info['front_y'] = 63 - max(box(f0)[3], box(f1)[3])
    bx0, by0, bx1, by1 = box(back)
    info['back_size'] = (min(64, ((bx1 - bx0) // 8 + 1) * 8), min(64, ((by1 - by0) // 8 + 1) * 8))
    info['back_y'] = 63 - by1
    return info


def main():
    prev = [] if '--preview' in sys.argv else None
    infos = {}
    for key in FORMS:
        infos[key] = build(key, preview=prev)
    import json
    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'gfx_info.json'), 'w') as f:
        json.dump(infos, f, indent=1, sort_keys=True)
    print('graphics written for', len(infos), 'forms')
    if prev is not None:
        Z = 3
        out = Image.new('RGB', ((64 * 4 + 32 * 6 + 40) * Z, 64 * len(prev) * Z), (255, 255, 255))
        for r, (key, f0, f1, back, pal, sh) in enumerate(prev):
            x = 0
            for g, pl in ((f0, pal), (f1, pal), (f0, sh), (back, pal)):
                out.paste(to_image(g, pl).convert('RGB').resize((64 * Z, 64 * Z), Image.NEAREST), (x, r * 64 * Z))
                x += 64 * Z + 6
            d = os.path.join('graphics/pokemon', DIRS[key])
            if os.path.exists(os.path.join(d, 'overworld.png')):
                ow = Image.open(os.path.join(d, 'overworld.png')).convert('RGB').resize((192 * Z, 32 * Z), Image.NEAREST)
                out.paste(ow, (x, r * 64 * Z))
            ic = Image.open(os.path.join(d, 'icon.png')).convert('RGB').resize((32 * Z, 64 * Z), Image.NEAREST)
            out.paste(ic, (x + 192 * Z + 10, r * 64 * Z))
        out.save(sys.argv[sys.argv.index('--preview') + 1])


if __name__ == '__main__':
    main()
