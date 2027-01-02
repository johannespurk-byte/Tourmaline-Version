#!/usr/bin/env python3
"""Tourmaline: paints all battle backgrounds.

    python3 dev_scripts/tourmaline/battle_bgs/paint.py [name,name ...] [--sheet picture.png]

The pictures are described in scenes.py, the brushes are in kit.py. Every
background gets two palettes of 15 colours, and every tile takes the better
one. The third palette belongs to the animation that opens the battle.
Writes graphics/battle_environment/tm/<name>/{tiles.png,map.bin,palette.pal}.
"""
import os
import re
import struct
import sys
from multiprocessing import Pool

import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import kit                                      # noqa: E402
import scenes                                   # noqa: E402

ROOT = os.path.abspath(os.path.join(HERE, '../../..'))
SRC = os.path.join(ROOT, 'graphics/battle_environment')
BAYER = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]])
WEIGHT = np.array([3.0, 4.0, 2.0])


def gba(c):
    return np.clip(np.floor((c + 4) / 8) * 8, 0, 248)


def kmeans(px, n, rng, rounds=14):
    """n colours for these pixels. Rare but bright colours count too."""
    px = px[rng.permutation(len(px))[:6000]].astype(float)
    cen = [px[0]]
    d = ((px - cen[0]) ** 2 * WEIGHT).sum(1)
    for _ in range(n - 1):
        i = np.argmax(d ** 0.9 * rng.uniform(0.5, 1, len(d)))
        cen.append(px[i])
        d = np.minimum(d, ((px - px[i]) ** 2 * WEIGHT).sum(1))
    cen = np.array(cen)
    for _ in range(rounds):
        dist = ((px[:, None] - cen[None]) ** 2 * WEIGHT).sum(2)
        k = dist.argmin(1)
        for j in range(n):
            if (k == j).any():
                cen[j] = px[k == j].mean(0)
    return gba(cen)


def error(px, pal):
    d = ((px[:, :, None] - pal[None, None]) ** 2 * WEIGHT).sum(3)
    return d.min(2).sum(1)


def palettes(pics, rng):
    """two palettes, and which one each place of 8x8 pixels takes"""
    tiles = np.concatenate([p.reshape(14, 8, 32, 8, 3).transpose(0, 2, 1, 3, 4).reshape(-1, 64, 3) for p in pics])
    rows = np.tile(np.repeat(np.arange(14), 32), len(pics))
    pick = (rows >= 6).astype(int)
    for _ in range(7):
        pals = [kmeans(tiles[pick == k].reshape(-1, 3), 15, rng) if (pick == k).any() else np.zeros((15, 3)) for k in (0, 1)]
        e = np.stack([error(tiles, p) for p in pals])
        new = e.argmin(0)
        if (new == pick).all() or not 20 < new.sum() < len(new) - 20:
            break
        pick = new
    pals = [kmeans(tiles[pick == k].reshape(-1, 3), 15, rng, 24) for k in (0, 1)]
    pals = [p[np.argsort(p @ np.array([2, 4, 1]))] for p in pals]
    return pals, [pick[i * 448:(i + 1) * 448].reshape(14, 32) for i in range(len(pics))]


def reduce(pic, pals, pick, strength):
    """colour numbers, with a fine ordered pattern between two near colours"""
    which = np.repeat(np.repeat(pick, 8, 0), 8, 1)
    bay = (np.tile(BAYER, (28, 64)) + 0.5) / 16
    out = np.zeros((112, 256), int)
    for k in (0, 1):
        pal = pals[k]
        d = ((pic[:, :, None] - pal[None, None]) ** 2 * WEIGHT).sum(3)
        i1 = d.argmin(2)
        p1 = pal[i1]
        want = pic * 2 - p1
        i2 = ((want[:, :, None] - pal[None, None]) ** 2 * WEIGHT).sum(3).argmin(2)
        dv = pal[i2] - p1
        dd = (dv ** 2).sum(2)
        ratio = np.where(dd > 0, ((pic - p1) * dv).sum(2) / np.maximum(dd, 1), 0)
        ratio = np.clip(ratio, 0, 0.5) * strength
        ratio[(ratio < 0.14) | (dd > 62 ** 2 * 3)] = 0
        out = np.where(which == k, np.where(bay < ratio, i2, i1) + 1, out)
    return out


def paint(name):
    sc = scenes.ALL[name]
    c = kit.Canvas(sc['seed'])
    sc['paint'](c)
    base = np.array(c.a)
    for cx, cy, rx, ry in ((175.5, 63.5, 63, 15), (64, 116, 60, 15)):
        kit.platform(c, cx, cy, rx, ry, sc['plat'])
    if sc.get('over'):
        sc['over'](c)
    c.grade(**sc.get('grade', {}))
    full = c.small() * 255
    c.a = base
    if sc.get('over'):
        sc['over'](c)
    c.grade(**sc.get('grade', {}))
    return full, c.small() * 255


def write(name):
    sc = scenes.ALL[name]
    full, base = paint(name)
    rng = np.random.RandomState(sc['seed'])
    pals, picks = palettes([full, base], rng)
    nums = [reduce(p, pals, k, sc.get('dither', 0.95)) for p, k in zip((full, base), picks)]
    tiles, seen = [bytes(64)], {bytes(64): (0, 0, 0)}

    def add(t):
        b = t.astype(np.uint8).tobytes()
        if b not in seen:
            i = len(tiles)
            tiles.append(b)
            for hf in (0, 1):
                for vf in (0, 1):
                    u = t[:, ::-1] if hf else t
                    u = u[::-1] if vf else u
                    seen.setdefault(u.astype(np.uint8).tobytes(), (i, hf, vf))
        return seen[b]
    m = [0] * 2048
    lost = []
    rgb = [np.where((np.repeat(np.repeat(k, 8, 0), 8, 1) == 0)[..., None], pals[0][n - 1], pals[1][n - 1]) for n, k in zip(nums, picks)]
    for blk in (0, 1):
        for ty in range(14):
            for tx in range(32):
                t = nums[blk][ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
                if blk and t.astype(np.uint8).tobytes() not in seen:
                    lost.append((ty, tx))
                    continue
                i, hf, vf = add(t)
                m[blk * 1024 + ty * 32 + tx] = i | hf << 10 | vf << 11 | (2 + int(picks[blk][ty, tx])) << 12
    # The second map only slides by at the start of a battle. Where there is no
    # room for its own tiles it takes the one that looks most like it.
    def loss(p, ty, tx, bp, by, bx):
        return ((rgb[p][ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8].mean((0, 1)) - rgb[bp][by * 8:by * 8 + 8, bx * 8:bx * 8 + 8].mean((0, 1))) ** 2).sum()
    near = []
    for ty, tx in lost:
        best = min(((loss(1, ty, tx, 0, y, x), y, x) for y in range(max(0, ty - 1), min(14, ty + 2)) for x in range(32)
                    if (nums[0][y * 8:y * 8 + 8, x * 8:x * 8 + 8] == nums[1][y * 8:y * 8 + 8, x * 8:x * 8 + 8]).all()), default=(1e9, ty, tx))
        near.append((best, ty, tx))
    for n, (best, ty, tx) in enumerate(sorted(near, reverse=True)):
        if len(tiles) < 512:
            i, hf, vf = add(nums[1][ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8])
            m[1024 + ty * 32 + tx] = i | hf << 10 | vf << 11 | (2 + int(picks[1][ty, tx])) << 12
        else:
            m[1024 + ty * 32 + tx] = m[best[1] * 32 + best[2]]
    for blk in (0, 1):  # behind the menus the ground goes on: the same tiles, upside down
        for ty in range(14, 20):
            for tx in range(32):
                m[blk * 1024 + ty * 32 + tx] = m[blk * 1024 + (27 - ty) * 32 + tx] ^ 1 << 11
    for blk in (0, 1):
        for ty in (30, 31):
            m[blk * 1024 + ty * 32:blk * 1024 + ty * 32 + 32] = m[blk * 1024:blk * 1024 + 32]
    return name, tiles, m, pals, nums[0], picks[0]


def opening(name):
    """the folder of the animation that opens the battle there: its palette is the third one"""
    text = open(os.path.join(ROOT, 'src/data/battle_environment.h')).read()
    theme = 'Tm' + ''.join(w.capitalize() for w in name.split('_'))
    part = text[:text.index('ENVIRONMENT_BACKGROUND(%s)' % theme)]
    entry = re.findall(r'ENVIRONMENT_ENTRY\((\w+)\)', part)[-1]
    return re.sub(r'(?<!^)([A-Z])', r'_\1', entry).lower()


def save(name, tiles, m, pals):
    if len(tiles) > 512:
        sys.exit('%s: %d tiles are too many' % (name, len(tiles)))
    d = os.path.join(SRC, 'tm', name)
    os.makedirs(d, exist_ok=True)
    lines = open(os.path.join(SRC, opening(name), 'palette.pal')).read().split('\n')
    entry = [tuple(int(v) for v in s.split()) for s in lines[3 + 32:3 + 48]]
    sets = [[tuple(int(v) for v in p[0])] + [tuple(int(v) for v in c) for c in p] for p in pals]
    pal = sets[0] + sets[1] + entry
    with open(os.path.join(d, 'palette.pal'), 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n%d\n' % len(pal) + ''.join('%d %d %d\n' % c for c in pal))
    n = (len(tiles) + 15) // 16
    a = np.zeros((n * 8, 128), np.uint8)
    for i, t in enumerate(tiles):
        a[i // 16 * 8:i // 16 * 8 + 8, i % 16 * 8:i % 16 * 8 + 8] = np.frombuffer(t, np.uint8).reshape(8, 8)
    im = Image.fromarray(a).convert('P')
    im.putpalette([v for c in sets[0] for v in c])
    im.putdata(a.reshape(-1).tolist())
    im.save(os.path.join(d, 'tiles.png'))
    with open(os.path.join(d, 'map.bin'), 'wb') as f:
        f.write(struct.pack('<2048H', *m))


def main():
    args = sys.argv[1:]
    sheet = None
    if '--sheet' in args:
        i = args.index('--sheet')
        sheet = args[i + 1]
        del args[i:i + 2]
    names = args[0].split(',') if args else list(scenes.ALL)
    shots = []
    with Pool(4) as pool:
        for name, tiles, m, pals, num, pick in pool.imap(write, names):
            save(name, tiles, m, pals)
            which = np.repeat(np.repeat(pick, 8, 0), 8, 1)
            rgb = np.where(which[..., None] == 0, pals[0][num - 1], pals[1][num - 1])[:, :240]
            shots.append(Image.fromarray(rgb.astype(np.uint8)))
    print('%d backgrounds painted' % len(shots))
    if sheet:
        cols = min(3, len(shots))
        out = Image.new('RGB', (cols * 244, -(-len(shots) // cols) * 116), (30, 30, 30))
        for i, im in enumerate(shots):
            out.paste(im, (i % cols * 244 + 2, i // cols * 116 + 2))
        out.resize((out.width * 2, out.height * 2), Image.NEAREST).save(sheet)


if __name__ == '__main__':
    main()
