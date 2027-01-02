#!/usr/bin/env python3
"""Tourmaline: paints the map of ETERNIA (town map, POKéNAV, POKéDEX, flying and the crossing by boat). Run from the repository root:
     python3 dev_scripts/tourmaline/island/make_region_map.py [preview.png]
   One cell of the map is 8 x 8 pixels; cell (0, 0) of SECTIONS lies at (8, 16) on the screen. Writes the pictures, the layout for region_map.c
   and the places in region_map_sections.json. The rest of the mainland is only an outline so far: change LAND and SECTIONS to go on."""
import json
import math
import sys
from PIL import Image

OUT = 'graphics/pokenav/region_map/map_eternia'
W, H = 28, 15
SECTIONS = {'MAPSEC_FROSTHORN': (1, 0), 'MAPSEC_FROSTHORN_SNOW': (2, 0), 'MAPSEC_FIRNHEIM': (3, 0), 'MAPSEC_CORALIA_TRAIL': (1, 1), 'MAPSEC_MOSSGROVE': (2, 1), 'MAPSEC_BLOSSOM_WOODS': (3, 1), 'MAPSEC_CORALIA_BEACH': (0, 2), 'MAPSEC_CORALIA_ISLE': (1, 2), 'MAPSEC_CORALIA_COAST': (2, 2),
            'MAPSEC_PALMERA_BEACH': (5, 4), 'MAPSEC_PALMERA': (6, 4)}
NAMES = {'MAPSEC_FROSTHORN': 'FROSTHORN', 'MAPSEC_FROSTHORN_SNOW': '{TM_DE}SNOWFIELD$SCHNEEFELD', 'MAPSEC_FIRNHEIM': 'FIRNHEIM', 'MAPSEC_PALMERA_BEACH': '{TM_DE}PALMERA BEACH$PALMERA-STRAND', 'MAPSEC_PALMERA': 'PALMERA'}
TOWNS = {'MAPSEC_CORALIA_ISLE': 0, 'MAPSEC_MOSSGROVE': 1, 'MAPSEC_FIRNHEIM': 1, 'MAPSEC_PALMERA': 1}     # 1: with a GYM
COL = dict(sea=(152, 192, 248), sea2=(168, 208, 255), foam=(200, 224, 255), sand=(248, 216, 136), sand2=(232, 184, 88), dark=(0, 112, 0), g1=(48, 168, 24), g2=(96, 208, 40), g3=(152, 232, 80), rock=(168, 128, 80), rock2=(200, 160, 104), snow=(240, 240, 248), ice=(208, 224, 248),
           line=(56, 48, 72), red=(232, 64, 40), red2=(152, 24, 32), blue=(64, 120, 216), blue2=(24, 64, 144), white=(255, 255, 255), lake=(88, 152, 232), path=(240, 184, 64))


def noise(x, y):
    """repeats every 64 x 40 pixels, that saves tiles"""
    a, b = x * math.tau / 64, y * math.tau / 40
    return math.sin(a + 2 * math.sin(b)) + .7 * math.sin(2 * a - b + 1) + .6 * math.sin(3 * b + a) + .4 * math.sin(4 * a + 2 * b)


def paint():
    im = Image.new('RGB', (240, 160))
    px = im.load()
    for y in range(160):
        for x in range(240):
            px[x, y] = COL['sea2' if y % 2 else 'sea']
    ox, oy = 8, 16                                       # cell (0, 0)

    def land(d, x, y):
        """d: how far inside the land, in pixels"""
        if d < -1.5:
            return
        if d < 0:
            px[x, y] = COL['foam']
        elif d < 1:
            px[x, y] = COL['dark']
        else:
            v = noise(x, y)
            px[x, y] = COL['dark' if v < -1.5 and d > 5 else 'g1' if v < -.2 else 'g2' if v < 1.1 else 'g3']
    for y in range(160):
        for x in range(240):
            u, v = (x - ox) / 8, (y - oy) / 8
            isle = 1 - math.hypot((u - 1.9) / 2.15, (v - 2) / 1.25)
            isle = max(isle, 1 - math.hypot((u - 2.5) / 2.0, (v - .8) / 1.15))       # the mountain in the north
            land(isle * 12 + .8 * math.sin(x * .9) * math.cos(y * .7), x, y)
            # the mainland: its north western corner is PALMERA; the coast goes on to the east and to the south
            wob = .35 * math.sin(u * 1.3) + .22 * math.sin(u * 2.9 + 1) + .25 * math.sin(v * 1.7 + 2)
            north = v - 4 - (0 if u < 7.4 else .9 * min(1, (u - 7.4) / 1.2)) - wob * (.35 if u < 7.6 else 1) - .9 * math.exp(-((u - 17) / 1.6) ** 2)
            west = u - 5 - wob * .4 - (.8 * math.sin((v - 5) * .8) if v > 5 else 0)
            east = 26.2 - u + wob - .12 * (v - 9) ** 2 * .6
            south = 13.9 - v + wob + 1.6 * math.sin(u * .45)* .6
            land(min(north, west, east, south) * 8, x, y)
    # mountains in the east and a lake, so that there is something to look forward to
    for cx, cy in ((20.5, 8.5), (21.6, 9.2), (22.4, 8.3), (19.6, 9.6), (21, 10.2)):
        for t in range(9):
            for i in range(-t, t + 1):
                x, y = round(ox + cx * 8 + i), round(oy + cy * 8 + t - 4)
                px[x, y] = COL['snow' if t < 3 else 'rock2' if i < 0 else 'rock'] if abs(i) < t else COL['line']
    # the FROSTHORN: snow on everything in the north, and three peaks above it
    grass = {COL[c]: n for c, n in (('g1', 'ice'), ('g2', 'snow'), ('g3', 'snow'))}
    for y in range(160):
        for x in range(8, 48):
            if y - oy < 7 + math.sin(x * .8) and px[x, y] in grass:
                px[x, y] = COL[grass[px[x, y]]]
    for cx, top, size in ((13, 9, 6), (33, 9, 6), (22, 4, 11)):
        for t in range(size):
            for i in range(-t, t + 1):
                x, y = ox + cx + i, top + t
                px[x, y] = COL['line'] if abs(i) == t else COL[('snow' if i < 0 else 'ice') if t < size * .55 + (i % 3 == 0) else 'rock2' if i < 0 else 'rock']
    for y in range(160):
        for x in range(240):
            d = math.hypot((x - ox - 13 * 8) / 11, (y - oy - 9 * 8) / 7) + .1 * math.sin(x * .8)
            if d < 1:
                px[x, y] = COL['lake' if d < .82 else 'sand']
    # the beaches and the ways between the places
    def cell(n):
        x, y = SECTIONS[n]
        return ox + x * 8, oy + y * 8
    for n in ('MAPSEC_CORALIA_BEACH', 'MAPSEC_PALMERA_BEACH'):
        x, y = cell(n)
        for j in range(8):
            for i in range(8):
                if px[x + i, y + j] not in (COL['sea'], COL['sea2'], COL['foam']):
                    px[x + i, y + j] = COL['sand' if (i * 3 + j * 5) % 7 else 'sand2']
    for a, b in (('MAPSEC_CORALIA_TRAIL', 'MAPSEC_FROSTHORN'), ('MAPSEC_FROSTHORN', 'MAPSEC_FIRNHEIM'), ('MAPSEC_CORALIA_ISLE', 'MAPSEC_CORALIA_TRAIL'), ('MAPSEC_CORALIA_TRAIL', 'MAPSEC_BLOSSOM_WOODS'), ('MAPSEC_CORALIA_BEACH', 'MAPSEC_CORALIA_COAST'), ('MAPSEC_PALMERA_BEACH', 'MAPSEC_PALMERA')):
        (x1, y1), (x2, y2) = cell(a), cell(b)
        for y in range(min(y1, y2) + 3, max(y1, y2) + 5):
            for x in range(min(x1, x2) + 3, max(x1, x2) + 5):
                px[x, y] = COL['path']
    for n, gym in TOWNS.items():
        x, y = cell(n)
        c, d = ('red', 'red2') if gym else ('blue', 'blue2')
        for j, r in enumerate(('..####..', '.#wwoo#.', '#wwooom#', '#wooomm#', '#ooommm#', '#oommmm#', '.#mmmm#.', '..####..')):
            for i, k in enumerate(r):
                if k != '.':
                    px[x + i, y + j] = COL[{'#': 'line', 'w': 'white', 'o': c, 'm': d}[k]]
    x, y = cell('MAPSEC_CORALIA_COAST')                  # the lighthouse
    for j, r in enumerate(('.##..', '#yy#.', '#rr#.', '#ww#.', '#rr#.', '####.')):
        for i, k in enumerate(r):
            if k != '.':
                px[x + 3 + i, y + j + 1] = COL[{'#': 'line', 'w': 'white', 'r': 'red', 'y': 'sand'}[k]]
    return im


def main():
    im = paint()
    if len(sys.argv) > 1:
        im.resize((960, 640), 0).save(sys.argv[1])
    cols = sorted(set(im.getdata()))
    assert len(cols) <= 47, len(cols)
    index = {c: 113 + i for i, c in enumerate(cols)}     # palettes 7 to 9 of the background
    tiles, cells = [bytes(64)], {}
    for ty in range(20):
        for tx in range(30):
            t = bytes(index[im.getpixel((tx * 8 + i % 8, ty * 8 + i // 8))] for i in range(64))
            if t not in tiles:
                tiles.append(t)
            cells[tx, ty] = tiles.index(t)
    print('ETERNIA: %d tiles, %d colours' % (len(tiles), len(cols)))
    assert len(tiles) <= 256
    rows = -(-len(tiles) // 16)
    out = Image.new('P', (128, rows * 8))
    pal = [(0, 0, 0)] * 256
    for c, i in index.items():
        pal[i] = c
    out.putpalette([v for c in pal for v in c])
    for n, t in enumerate(tiles):
        for i, v in enumerate(t):
            out.putpixel((n % 16 * 8 + i % 8, n // 16 * 8 + i // 8), v)
    out.save(OUT + '.png')
    open(OUT + '.pal', 'w', newline='').write('JASC-PAL\r\n0100\r\n48\r\n' + ''.join('%d %d %d\r\n' % c for c in pal[112:160]))
    sea = [cells[29, y] for y in range(4)]
    get = lambda x, y: cells.get((x, y), cells[29, 1])
    open(OUT + '.bin', 'wb').write(bytes(get(x, y) for y in range(64) for x in range(64)))
    open(OUT + '_dex.bin', 'wb').write(b''.join(get(x, y).to_bytes(2, 'little') for y in range(32) for x in range(32)))
    grid = [['MAPSEC_NONE'] * W for _ in range(H)]
    for n, (x, y) in SECTIONS.items():
        grid[y][x] = n
    open('src/data/region_map/region_map_layout_eternia.h', 'w').write('// made by dev_scripts/tourmaline/island/make_region_map.py\nstatic const mapsec_u16_t sRegionMapSections_Eternia[MAP_HEIGHT][MAP_WIDTH] = {\n' + ''.join('    {%s},\n' % ', '.join(r) for r in grid) + '};\n')
    f = 'src/data/region_map/region_map_sections.json'
    d = json.load(open(f))
    for n, (x, y) in SECTIONS.items():
        e = next((s for s in d['map_sections'] if s['id'] == n), None)
        if e is None:
            e = dict(id=n, name=NAMES[n], x=x, y=y, width=1, height=1)
            d['map_sections'].append(e)
        e.update(x=x, y=y)
    open(f, 'w', encoding='utf-8').write(json.dumps(d, indent=2, ensure_ascii=False) + '\n')


main()
