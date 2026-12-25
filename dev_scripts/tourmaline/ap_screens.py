#!/usr/bin/env python3
"""Tourmaline: turns the screen dumps of autopilot scenarios 14/15 ("AP scr ..." lines in the mGBA
log) into PNG pictures. Renders text backgrounds (mode 0), regular and affine sprites, priorities
and alpha blending; enough for menus and scenes, not a full GBA renderer.
  python3 dev_scripts/tourmaline/ap_screens.py LOG OUTDIR [SCALE]
"""
import os, re, sys
from PIL import Image


def parse(log):
    shots, cur = [], None
    for line in open(log, errors='replace'):
        if 'AP shot' in line:
            vals = re.findall(r'0x([0-9a-f]+)', line.split('AP shot', 1)[1])
            cur = {'frame': int(vals[0], 16), 'step': int(vals[1], 16), 'io': bytearray(), 'pal': bytearray(),
                   'oam': bytearray(), 'vram': bytearray()}
            shots.append(cur)
        elif 'AP scr ' in line and cur is not None:
            m = re.search(r'AP scr (\w+) ([0-9a-f]+) ([0-9a-f]*)', line)
            if m:
                cur[m.group(1)] += bytes.fromhex(m.group(3))
    return shots


def u16(b, o):
    return b[o] | (b[o + 1] << 8)


def rgb(c):
    return ((c & 31) << 3, ((c >> 5) & 31) << 3, ((c >> 10) & 31) << 3)


def render(s):
    io, pal, oam, vram = s['io'], s['pal'], s['oam'], s['vram']
    reg = lambda off: u16(io, off)
    dispcnt = reg(0)
    colors = [rgb(u16(pal, i * 2)) for i in range(512)]
    W, H = 240, 160
    # per pixel: list of (priority, layer order, colour, layer id, semi-transparent obj)
    layers = [[[] for _ in range(W)] for _ in range(H)]
    for bg in range(4):
        if not dispcnt & (0x100 << bg):
            continue
        cnt = reg(8 + bg * 2)
        prio = cnt & 3
        cbase = ((cnt >> 2) & 3) * 0x4000
        bpp8 = cnt & 0x80
        sbase = ((cnt >> 8) & 31) * 0x800
        size = cnt >> 14
        mw, mh = (32, 64, 32, 64)[size], (32, 32, 64, 64)[size]
        if (dispcnt & 7) == 1 and bg == 3 or (dispcnt & 7) == 2 and bg < 2:
            continue
        if bg >= 2 and (dispcnt & 7) in (1, 2): # affine: one byte per tile, always 256 colours
            s16 = lambda v: v - 0x10000 if v & 0x8000 else v
            o = 0x20 + (bg - 2) * 16
            pa, pb_, pc, pd = [s16(reg(o + k * 2)) for k in range(4)]
            if pa == pb_ == pc == pd == 0:
                pa = pd = 256
            rx, ry = [(reg(o + k) | reg(o + k + 2) << 16) & 0xFFFFFFF for k in (8, 12)]
            rx, ry = [v - (1 << 28) if v & (1 << 27) else v for v in (rx, ry)]
            n = 128 << size
            for y in range(H):
                for x in range(W):
                    tx, ty = (rx + pa * x + pb_ * y) >> 8, (ry + pc * x + pd * y) >> 8
                    if cnt & 0x2000:
                        tx, ty = tx % n, ty % n
                    elif not (0 <= tx < n and 0 <= ty < n):
                        continue
                    a = cbase + vram[sbase + (ty // 8) * (n // 8) + tx // 8] * 64 + (ty % 8) * 8 + tx % 8
                    c = vram[a] if a < len(vram) else 0
                    if c:
                        layers[y][x].append((prio, 1 + bg, colors[c], bg, False))
            continue
        hofs, vofs = reg(0x10 + bg * 4) & 511, reg(0x12 + bg * 4) & 511
        for y in range(H):
            ty = (y + vofs) % (mh * 8)
            for x in range(W):
                tx = (x + hofs) % (mw * 8)
                bx, by = tx // 8, ty // 8
                block = (bx // 32) + (by // 32) * (mw // 32)
                e = u16(vram, sbase + block * 0x800 + ((by % 32) * 32 + (bx % 32)) * 2)
                tile, hf, vf, pb = e & 1023, e & 0x400, e & 0x800, e >> 12
                px, py = tx % 8, ty % 8
                if hf: px = 7 - px
                if vf: py = 7 - py
                if bpp8:
                    a = cbase + tile * 64 + py * 8 + px
                    c = vram[a] if a < len(vram) else 0
                    col = c
                else:
                    a = cbase + tile * 32 + py * 4 + px // 2
                    c = vram[a] if a < len(vram) else 0
                    c = (c >> 4) if px & 1 else (c & 15)
                    col = pb * 16 + c
                if c:
                    layers[y][x].append((prio, 1 + bg, colors[col], bg, False))
    objwin = [[False] * W for _ in range(H)]
    if dispcnt & 0x1000:
        one_d = dispcnt & 0x40
        for i in range(128):  # a lower number is drawn on top
            a0, a1, a2 = u16(oam, i * 8), u16(oam, i * 8 + 2), u16(oam, i * 8 + 4)
            affine = a0 & 0x100
            if not affine and a0 & 0x200:
                continue
            shape, sz = a0 >> 14, a1 >> 14
            w, h = [[(8, 8), (16, 16), (32, 32), (64, 64)], [(16, 8), (32, 8), (32, 16), (64, 32)],
                    [(8, 16), (8, 32), (16, 32), (32, 64)], [(8, 8)] * 4][shape][sz]
            y0, x0 = a0 & 255, a1 & 511
            if y0 >= 160: y0 -= 256
            if x0 >= 240: x0 -= 512
            mode = (a0 >> 10) & 3
            bpp8 = a0 & 0x2000
            tile, prio, pb = a2 & 1023, (a2 >> 10) & 3, a2 >> 12
            bw, bh = (w * 2, h * 2) if affine and a0 & 0x200 else (w, h)
            if affine:
                g = (a1 >> 9) & 31
                pa, pb_, pc, pd = [int.from_bytes(bytes(oam[(g * 4 + k) * 8 + 6:(g * 4 + k) * 8 + 8]), 'little', signed=True) for k in range(4)]
            for yy in range(bh):
                sy = y0 + yy
                if not 0 <= sy < H:
                    continue
                for xx in range(bw):
                    sx = x0 + xx
                    if not 0 <= sx < W:
                        continue
                    if affine:
                        dx, dy = xx - bw // 2, yy - bh // 2
                        tx = ((pa * dx + pb_ * dy) >> 8) + w // 2
                        ty = ((pc * dx + pd * dy) >> 8) + h // 2
                        if not (0 <= tx < w and 0 <= ty < h):
                            continue
                    else:
                        tx, ty = xx, yy
                        if a1 & 0x1000: tx = w - 1 - tx
                        if a1 & 0x2000: ty = h - 1 - ty
                    tcol, trow = tx // 8, ty // 8
                    if bpp8:
                        t = tile + (trow * (w // 8) * 2 + tcol * 2 if one_d else trow * 32 + tcol * 2)
                        c = vram[0x10000 + (t * 32 + (ty % 8) * 8 + tx % 8) % 0x8000]
                        col = 256 + c
                    else:
                        t = tile + (trow * (w // 8) + tcol if one_d else trow * 32 + tcol)
                        b = vram[0x10000 + (t * 32 + (ty % 8) * 4 + (tx % 8) // 2) % 0x8000]
                        c = (b >> 4) if tx & 1 else (b & 15)
                        col = 256 + pb * 16 + c
                    if c and mode == 2:
                        objwin[sy][sx] = True
                    elif c:
                        layers[sy][sx].append((prio, 0, colors[col], 4, mode == 1))
    bldcnt, alpha, bldy = reg(0x50), reg(0x52), reg(0x54) & 31
    eva, evb = min(16, alpha & 31), min(16, (alpha >> 8) & 31)
    bmode = (bldcnt >> 6) & 3
    img = Image.new('RGB', (W, H))
    px = img.load()
    back = colors[0]
    # windows: what each pixel may show (bits 0-4: the layers, bit 5: colour effects)
    wins = dispcnt & 0xE000
    winin, winout = reg(0x48), reg(0x4A)

    def inside(n, x, y):
        h, v = reg(0x40 + n * 2), reg(0x44 + n * 2)
        x1, x2, y1, y2 = h >> 8, h & 255, v >> 8, v & 255
        ix = x1 <= x < x2 if x1 <= x2 else (x >= x1 or x < x2)
        iy = y1 <= y < y2 if y1 <= y2 else (y >= y1 or y < y2)
        return ix and iy

    for y in range(H):
        for x in range(W):
            show = 63
            if wins:
                if dispcnt & 0x2000 and inside(0, x, y): show = winin & 63
                elif dispcnt & 0x4000 and inside(1, x, y): show = (winin >> 8) & 63
                elif dispcnt & 0x8000 and objwin[y][x]: show = (winout >> 8) & 63
                else: show = winout & 63
            st = sorted((e for e in layers[y][x] if show & (1 << e[3])), key=lambda e: (e[0], e[1]))
            top = st[0] if st else (9, 9, back, 5, False)
            below = st[1] if len(st) > 1 else (9, 9, back, 5, False)
            c = top[2]
            first = top[4] or bldcnt & (1 << top[3])
            if ((bmode == 1 and show & 32) or top[4]) and first and bldcnt & (0x100 << below[3]):
                c = tuple(min(255, (a * eva + b * evb) // 16) for a, b in zip(top[2], below[2]))
            elif bmode == 2 and show & 32 and bldcnt & (1 << top[3]):
                c = tuple(a + (255 - a) * bldy // 16 for a in c)
            elif bmode == 3 and show & 32 and bldcnt & (1 << top[3]):
                c = tuple(a - a * bldy // 16 for a in c)
            px[x, y] = c
    return img


def main():
    log, out = sys.argv[1], sys.argv[2]
    scale = int(sys.argv[3]) if len(sys.argv) > 3 else 2
    os.makedirs(out, exist_ok=True)
    shots = parse(log)
    for i, s in enumerate(shots):
        if len(s['vram']) < 0x18000:
            continue
        img = render(s).resize((240 * scale, 160 * scale), Image.NEAREST)
        img.save(os.path.join(out, 'shot%02d.png' % i))
    print(len(shots), 'pictures')


if __name__ == '__main__':
    main()
