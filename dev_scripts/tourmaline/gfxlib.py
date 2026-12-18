"""Small helpers to build GBA graphics for Tourmaline from Python (Pillow).

Used by make_title_gfx.py and make_intro_gfx.py. All images are indexed;
index 0 is always the transparent color.
"""
import struct
from PIL import Image


def scale3x(src):
    """AdvMAME3x / Scale3x pixel art upscaling of an indexed image."""
    w, h = src.size
    p = src.load()

    def g(x, y):
        x = min(max(x, 0), w - 1)
        y = min(max(y, 0), h - 1)
        return p[x, y]

    out = Image.new('P', (w * 3, h * 3))
    out.putpalette(src.getpalette())
    o = out.load()
    for y in range(h):
        for x in range(w):
            A, B, C = g(x - 1, y - 1), g(x, y - 1), g(x + 1, y - 1)
            D, E, F = g(x - 1, y), g(x, y), g(x + 1, y)
            G, H, I = g(x - 1, y + 1), g(x, y + 1), g(x + 1, y + 1)
            e = [E] * 9
            if B != H and D != F:
                e[0] = D if D == B else E
                e[1] = B if (D == B and E != C) or (B == F and E != A) else E
                e[2] = F if B == F else E
                e[3] = D if (D == B and E != G) or (D == H and E != A) else E
                e[5] = F if (B == F and E != I) or (H == F and E != C) else E
                e[6] = D if D == H else E
                e[7] = H if (D == H and E != I) or (H == F and E != G) else E
                e[8] = F if H == F else E
            for i in range(9):
                o[x * 3 + i % 3, y * 3 + i // 3] = e[i]
    return out


def _tile(img, tx, ty):
    p = img.load()
    return tuple(p[tx * 8 + x, ty * 8 + y] for y in range(8) for x in range(8))


def _hflip(t):
    return tuple(t[y * 8 + (7 - x)] for y in range(8) for x in range(8))


def _vflip(t):
    return tuple(t[(7 - y) * 8 + x] for y in range(8) for x in range(8))


def make_tilemap(img, palnum, map_w=32, map_h=32, max_tiles=None):
    """Cut an indexed image (multiple of 8) into deduplicated 4bpp tiles.

    Returns (tilesheet image 128px wide, tilemap bytes for a map_w x map_h BG,
    number of tiles). Tile 0 is a blank tile.
    """
    cols, rows = img.width // 8, img.height // 8
    tiles = [tuple([0] * 64)]
    lookup = {tiles[0]: (0, 0, 0)}
    entries = [0] * (map_w * map_h)
    for ty in range(rows):
        for tx in range(cols):
            t = _tile(img, tx, ty)
            if t in lookup:
                idx, hf, vf = lookup[t]
            else:
                idx, hf, vf = len(tiles), 0, 0
                tiles.append(t)
                lookup[t] = (idx, 0, 0)
                lookup.setdefault(_hflip(t), (idx, 1, 0))
                lookup.setdefault(_vflip(t), (idx, 0, 1))
                lookup.setdefault(_vflip(_hflip(t)), (idx, 1, 1))
            if tx < map_w and ty < map_h:
                entries[ty * map_w + tx] = idx | (hf << 10) | (vf << 11) | (palnum << 12)
    if max_tiles is not None and len(tiles) > max_tiles:
        raise SystemExit('too many tiles: %d > %d' % (len(tiles), max_tiles))
    per_row = 16
    sheet = Image.new('P', (per_row * 8, ((len(tiles) + per_row - 1) // per_row) * 8))
    sheet.putpalette(img.getpalette()[:48] + [0] * (768 - 48))
    sp = sheet.load()
    for i, t in enumerate(tiles):
        bx, by = (i % per_row) * 8, (i // per_row) * 8
        for j, c in enumerate(t):
            sp[bx + j % 8, by + j // 8] = c
    return sheet, struct.pack('<%dH' % len(entries), *entries), len(tiles)


def write_jasc(path, colors):
    colors = list(colors) + [(0, 0, 0)] * (16 - len(colors))
    with open(path, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for r, g, b in colors[:16]:
            f.write('%d %d %d\n' % (r, g, b))


def gba(c):
    """Round an RGB color to what the GBA can show (5 bits per channel)."""
    return tuple((v >> 3) << 3 for v in c)


def indexed(size, colors):
    img = Image.new('P', size, 0)
    pal = []
    for c in colors:
        pal += list(gba(c))
    img.putpalette(pal + [0] * (768 - len(pal)))
    return img


def bayer(x, y):
    """4x4 ordered dither threshold in [0, 1)."""
    m = (0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5)
    return (m[(y & 3) * 4 + (x & 3)] + 0.5) / 16
