#!/usr/bin/env python3
"""Tourmaline: overworld sprites and trainer pictures for the guest trainers.

Reads the sprite sheets in dev_scripts/tourmaline/guest_src/ and writes 16-colour GBA images:
  graphics/object_events/pics/people/guests/<name>.png   nine 32x32 frames in Gen 3 order
  graphics/trainers/front_pics/<name>.png                64x64 trainer picture
Run from the repository root. Credits for the source sheets are in guest_src/CREDITS.txt.
"""
from collections import deque
from PIL import Image

SRC = 'dev_scripts/tourmaline/guest_src/'
OW_OUT = 'graphics/object_events/pics/people/guests/'
PIC_OUT = 'graphics/trainers/front_pics/'

# Gen 3 frame order: stand down, up, left, then walk down x2, up x2, left x2
ORDER = [('down', 0), ('up', 0), ('left', 0), ('down', 1), ('down', 2), ('up', 1), ('up', 2), ('left', 1), ('left', 2)]


def remove_bg(img, is_bg, seeds=None):
    """Make transparent every pixel reached from the border through background-coloured pixels."""
    img = img.convert('RGBA')
    px = img.load()
    w, h = img.size
    seen = [[False] * h for _ in range(w)]
    q = deque()
    if seeds is None:
        seeds = [(x, y) for x in range(w) for y in (0, h - 1)] + [(x, y) for y in range(h) for x in (0, w - 1)]
    for s in seeds:
        q.append(s)
    while q:
        x, y = q.popleft()
        if x < 0 or y < 0 or x >= w or y >= h or seen[x][y]:
            continue
        seen[x][y] = True
        if px[x, y][3] and not is_bg(px[x, y][:3]):
            continue
        px[x, y] = (0, 0, 0, 0)
        q.extend(((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
    return img


def halve(img, ox=0, oy=0):
    """Undo a 2x enlargement: average the opaque pixels of each 2x2 block."""
    px = img.load()
    w, h = (img.width - ox) // 2, (img.height - oy) // 2
    out = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    op = out.load()
    for x in range(w):
        for y in range(h):
            block = [px[ox + 2 * x + i, oy + 2 * y + j] for i in (0, 1) for j in (0, 1)]
            solid = [p for p in block if p[3] > 127]
            if len(solid) >= 2:
                op[x, y] = tuple(sum(p[k] for p in solid) // len(solid) for k in range(3)) + (255,)
    return out


def scale(img, size):
    out = img.convert('RGBa').resize(size, Image.LANCZOS).convert('RGBA')
    px = out.load()
    for x in range(out.width):
        for y in range(out.height):
            p = px[x, y]
            px[x, y] = p[:3] + (255,) if p[3] > 140 else (0, 0, 0, 0)
    return out


def to_indexed(img, method=Image.Quantize.MEDIANCUT):
    """15 colours plus transparent index 0, shared by the whole image."""
    px = img.load()
    solid = [px[x, y][:3] for y in range(img.height) for x in range(img.width) if px[x, y][3]]
    strip = Image.new('RGB', (len(solid), 1))
    strip.putdata(solid)
    q = strip.quantize(15, method=method, dither=Image.Dither.NONE)
    pal = q.getpalette()[:45]
    idx = list(q.getdata())
    out = Image.new('P', img.size, 0)
    op = out.load()
    i = 0
    for y in range(img.height):
        for x in range(img.width):
            if px[x, y][3]:
                op[x, y] = idx[i] + 1
                i += 1
    out.putpalette([255, 0, 255] + pal + [0, 0, 0] * (15 - len(pal) // 3))
    return out


def sheet(frames, size=32, feet=31):
    """frames: {(dir, n): (cell image, feet row inside the cell)} -> strip of nine frames."""
    out = Image.new('RGBA', (size * len(ORDER), size), (0, 0, 0, 0))
    for i, key in enumerate(ORDER):
        cell, foot = frames[key]
        out.alpha_composite(cell, (i * size + (size - cell.width) // 2, feet - foot)) if feet - foot >= 0 else \
            out.alpha_composite(cell.crop((0, foot - feet, cell.width, cell.height)), (i * size + (size - cell.width) // 2, 0))
    return out


def front(img, w=64, h=64):
    out = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    out.alpha_composite(img, ((w - img.width) // 2, h - img.height))
    return out


def save(img, path, method=Image.Quantize.MEDIANCUT):
    to_indexed(img, method).save(path)
    print('wrote', path)


def grey_bg(p):  # the baked-in grey checkerboard of a screenshot
    return max(p) - min(p) <= 14 and 96 <= p[0] <= 222


# ------------------------------------------------------------ Marnie (screenshot, 2x, JPEG noise)
src = Image.open(SRC + 'marnie.png').convert('RGBA')
b = src.load()
for x in range(src.width):  # frame lines of the screenshot
    for y in range(src.height):
        if x < 4 or y < 4 or x >= src.width - 4 or y >= src.height - 4:
            b[x, y] = (192, 192, 192, 255)
fig = halve(remove_bg(src.crop((31, 62, 131, 226)), grey_bg), 1, 0)
bb = fig.getbbox()
fig = fig.crop(bb)
fig = scale(fig, (round(fig.width * 64 / fig.height), 64))
save(front(fig), PIC_OUT + 'marnie.png')
frames = {}
for d, r in {'down': 0, 'up': 1, 'right': 2, 'left': 3}.items():
    for n, c in ((0, 0), (1, 1), (2, 3)):
        cell = halve(remove_bg(src.crop((145 + 64 * c, 64 * r, 145 + 64 * c + 64, 64 * r + 64)), grey_bg), 0, 0)
        frames[(d, n)] = (cell, 31)
save(sheet(frames), OW_OUT + 'marnie.png')

# ------------------------------------------------------------ Hop (RPG Maker sheet, 32x48 cells)
src = Image.open(SRC + 'hop.png').convert('RGBA')
frames = {}
for d, r in {'down': 0, 'left': 1, 'right': 2, 'up': 3}.items():
    for n, c in ((0, 0), (1, 1), (2, 3)):
        cell = scale(src.crop((32 * c, 48 * r, 32 * c + 32, 48 * r + 48)), (22, 33))
        frames[(d, n)] = (cell, 31)
save(sheet(frames), OW_OUT + 'hop.png')

# ------------------------------------------------------------ Lillie (3x4 sheet, 30x28 cells on a brown grid)
src = Image.open(SRC + 'lillie.png').convert('RGBA')
BROWN = {(188, 144, 88), (153, 87, 53)}
frames = {}
for d, r in {'up': 0, 'down': 1, 'right': 2, 'left': 3}.items():
    for n in range(3):
        cell = remove_bg(src.crop((1 + 31 * n, 1 + 29 * r, 31 + 31 * n, 29 + 29 * r)), lambda p: p in BROWN)
        frames[(d, n)] = (cell, 27)
save(sheet(frames), OW_OUT + 'lillie.png')

# ------------------------------------------------------------ Shelly (sheet by Swizzler121)
src = Image.open(SRC + 'shelly.png').convert('RGBA')
white = lambda p: p == (255, 255, 255)
save(front(remove_bg(src.crop((13, 0, 54, 64)), white)), PIC_OUT + 'shelly.png')
frames = {}
for d, c in {'down': 0, 'left': 1, 'up': 2, 'right': 3}.items():
    cx = (78, 109, 138, 167)[c]
    for n in range(3):
        cell = remove_bg(src.crop((cx - 16, 30 * n, cx + 16, 30 * n + 30)), white)
        frames[(d, n)] = (cell, 21)
save(sheet(frames), OW_OUT + 'shelly.png')

# ------------------------------------------------------------ Diantha (RPG Maker sheet, 64x64 cells, rows down/left/right/up)
src = Image.open(SRC + 'diantha.png').convert('RGBA')
frames = {}
for d, r in {'down': 0, 'left': 1, 'up': 3}.items():
    for n, c in ((0, 0), (1, 1), (2, 3)):
        cell = scale(src.crop((64 * c + 5, 64 * r + 4, 64 * c + 59, 64 * r + 60)), (31, 32))
        frames[(d, n)] = (cell, 31)
save(sheet(frames), OW_OUT + 'diantha.png')

# ------------------------------------------------------------ Leon (3x4 sheet, 22x34 cells on a green grid, rows up/down/left/right)
src = Image.open(SRC + 'leon.png').convert('RGBA')
GREEN = (88, 144, 88)
frames = {}
for d, r in {'up': 0, 'down': 1, 'left': 2}.items():
    for n in range(3):
        cell = src.crop((1 + 23 * n, 3 + 35 * r, 23 + 23 * n, 35 + 35 * r))
        cell = remove_bg(cell, lambda p: p == GREEN, [(x, y) for x in range(cell.width) for y in range(cell.height)])
        frames[(d, n)] = (cell, 31)
save(sheet(frames), OW_OUT + 'leon.png')

# ------------------------------------------------------------ Alder and Mustard (official artwork, scaled down: head to thighs)
for name, crop_h in (('alder', 205), ('mustard', 168)):
    art = Image.open(SRC + name + '_front.png').convert('RGBA')
    art = art.crop((0, 0, art.width, crop_h))
    art = art.crop(art.getbbox())
    k = min(64 / art.width, 64 / art.height)
    save(front(scale(art, (round(art.width * k), round(art.height * k)))), PIC_OUT + name + '.png')

# ------------------------------------------------------------ Zinnia (small sheet on a noisy white background)
src = Image.open(SRC + 'zinnia.png').convert('RGBA')
light = lambda p: min(p) >= 225
art = remove_bg(src.crop((68, 0, 127, 80)), light)
art = art.crop(art.getbbox())
k = min(64 / art.width, 64 / art.height)
save(front(scale(art, (round(art.width * k), round(art.height * k)))), PIC_OUT + 'zinnia.png')
BOXES = {'down': [(3, 2, 18, 22), (24, 3, 39, 22)],
         'up': [(3, 30, 18, 49), (23, 30, 38, 49), (43, 30, 58, 49)],
         'left': [(4, 59, 18, 79), (24, 59, 38, 78), (44, 59, 58, 78)]}
frames = {}
for d, boxes in BOXES.items():
    for n, (x0, y0, x1, y1) in enumerate(boxes):
        cell = remove_bg(src.crop((x0 - 1, y0 - 1, x1 + 2, y1 + 2)), light)
        cell = cell.crop(cell.getbbox())
        frames[(d, n)] = (cell, cell.height - 1)
frames[('down', 2)] = (frames[('down', 1)][0].transpose(Image.FLIP_LEFT_RIGHT), frames[('down', 1)][1])
save(sheet(frames, feet=30), OW_OUT + 'zinnia.png')

# ------------------------------------------------------------ N (sheet by Luckygirl88 and others on white, rows up/down/left/right)
src = Image.open(SRC + 'n.png').convert('RGBA')
white = lambda p: min(p) >= 185 and max(p) - min(p) <= 40   # white with JPEG noise


def despeckle(img):
    """Drop opaque pixels with fewer than two opaque neighbours and very light stray pixels at the edge."""
    px = img.load()
    w, h = img.size
    drop = []
    for x in range(w):
        for y in range(h):
            if not px[x, y][3]:
                continue
            nb = sum(1 for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))
                     if 0 <= x + dx < w and 0 <= y + dy < h and px[x + dx, y + dy][3])
            if nb < 2 or (nb < 4 and min(px[x, y][:3]) >= 170 and max(px[x, y][:3]) - min(px[x, y][:3]) <= 40):
                drop.append((x, y))
    for x, y in drop:
        px[x, y] = (0, 0, 0, 0)
    return img


art = despeckle(remove_bg(src.crop((414, 252, 476, 338)), white))
art = art.crop(art.getbbox())
k = min(64 / art.width, 64 / art.height)
# pixel art: keep the original colours (smooth scaling washes the green hair into the clothes)
save(front(art.resize((round(art.width * k), round(art.height * k)), Image.NEAREST)), PIC_OUT + 'n.png',
     Image.Quantize.MAXCOVERAGE)  # keeps the small green areas (hair) that median cut merges away
XS = [(1, 34), (34, 67), (67, 101)]
YS = {'up': (2, 37), 'down': (37, 72), 'left': (72, 104)}
frames = {}
for d, (y0, y1) in YS.items():
    for n, (x0, x1) in enumerate(XS):
        cell = despeckle(remove_bg(src.crop((x0, y0, x1, y1)), white))
        cell = cell.crop(cell.getbbox())
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=31), OW_OUT + 'n.png')

# ------------------------------------------------------------ Xerosic, Bryony and Celosia (Team Flare scientists)
for name, crop_h in (('xerosic', 200), ('bryony', 190), ('celosia', 190)):   # official artwork, head to thighs
    art = Image.open(SRC + name + '_front.png').convert('RGBA')
    art = art.crop((0, 0, art.width, crop_h))
    art = art.crop(art.getbbox())
    k = min(64 / art.width, 64 / art.height)
    save(front(scale(art, (round(art.width * k), round(art.height * k)))), PIC_OUT + name + '.png')
# Xerosic's overworld sheet: RPG Maker, 32x48 cells drawn at 2x, rows down/left/right/up
src = Image.open(SRC + 'xerosic.png').convert('RGBA')
frames = {}
for d, r in {'down': 0, 'left': 1, 'up': 3}.items():
    for n, c in ((0, 0), (1, 1), (2, 3)):
        cell = halve(src.crop((32 * c, 48 * r, 32 * c + 32, 48 * r + 48)))
        cell = cell.crop(cell.getbbox())
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=30), OW_OUT + 'xerosic.png')

# ------------------------------------------------------------ Aliana (bowing, head to knees) and Mable (sitting, whole figure)
for name, crop_h in (('aliana', 190), ('mable', None)):
    art = Image.open(SRC + name + '_front.png').convert('RGBA')
    if crop_h:
        art = art.crop((0, 0, art.width, crop_h))
    art = art.crop(art.getbbox())
    k = min(64 / art.width, 64 / art.height)
    save(front(scale(art, (round(art.width * k), round(art.height * k)))), PIC_OUT + name + '.png')

# ------------------------------------------------------------ Plumeria (3x4 sheet, 28x32 cells on a green grid, rows up/down/left/right)
src = Image.open(SRC + 'plumeria.png').convert('RGBA')
GREENS = {(34, 177, 76), (19, 100, 44)}
frames = {}
for d, r in {'up': 0, 'down': 1, 'left': 2}.items():
    for n in range(3):
        cell = src.crop((2 + 29 * n, 2 + 33 * r, 30 + 29 * n, 34 + 33 * r))
        cell = remove_bg(cell, lambda p: p in GREENS, [(x, y) for x in range(cell.width) for y in range(cell.height)])
        cell = cell.crop(cell.getbbox())
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=31), OW_OUT + 'plumeria.png')

# ------------------------------------------------------------ Lusamine (3x4 sheet, 26x32 cells on a brown grid, rows up/down/left/right)
src = Image.open(SRC + 'lusamine.png').convert('RGBA')
frames = {}
for d, r in {'up': 0, 'down': 1, 'left': 2}.items():
    for n in range(3):
        cell = src.crop((1 + 27 * n, 1 + 33 * r, 27 + 27 * n, 33 + 33 * r))
        cell = remove_bg(cell, lambda p: p in BROWN, [(x, y) for x in range(cell.width) for y in range(cell.height)])
        cell = cell.crop(cell.getbbox())
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=31), OW_OUT + 'lusamine.png')

# ------------------------------------------------------------ Gladion (sheet drawn at 2x on transparent; per row walk x3 then run x3)
src = Image.open(SRC + 'gladion.png').convert('RGBA')


def halve_best(img):
    """Halve 2x pixel art, picking the pixel grid offset that fits best."""
    px = img.load()

    def misfit(ox, oy):
        return sum(len({px[x, y], px[x + 1, y], px[x, y + 1], px[x + 1, y + 1]}) > 1
                   for x in range(ox, img.width - 1, 2) for y in range(oy, img.height - 1, 2))
    ox, oy = min(((a, b) for a in (0, 1) for b in (0, 1)), key=lambda o: misfit(*o))
    out = halve(img, ox, oy)
    return out.crop(out.getbbox())


g_front = halve_best(src.crop((259, 274, 312, 391)))
save(front(g_front), PIC_OUT + 'gladion.png')
BOXES = {'down': [(0, 18, 31, 61), (33, 18, 64, 61), (66, 18, 97, 61)],
         'up': [(2, 83, 29, 126), (35, 83, 62, 126), (68, 83, 95, 126)],
         'left': [(0, 148, 29, 191), (33, 150, 62, 191), (66, 152, 97, 191)]}
frames = {}
for d, boxes in BOXES.items():
    for n, (x0, y0, x1, y1) in enumerate(boxes):
        cell = halve_best(src.crop((x0, y0 - 2, x1 + 1, y1 + 3)))
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=30), OW_OUT + 'gladion.png')

# ------------------------------------------------------------ Faba (RPG Maker, 64x64 cells drawn at 2x, rows down/left/right/up)
src = Image.open(SRC + 'faba.png').convert('RGBA')
frames = {}
for d, r in {'down': 0, 'left': 1, 'up': 3}.items():
    for n, c in ((0, 0), (1, 1), (2, 3)):
        cell = halve_best(src.crop((64 * c, 64 * r, 64 * c + 64, 64 * r + 64)))
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=30), OW_OUT + 'faba.png')

# ------------------------------------------------------------ Ultra Recon Squad: Dulse, Zossie, Soliera and Phyco (official artwork, head to thighs)
for name, frac in (('dulse', 0.62), ('zossie', 0.62), ('soliera', 0.55), ('phyco', 0.6)):
    art = Image.open(SRC + name + '_front.png').convert('RGBA')
    art = art.crop(art.getbbox())
    art = art.crop((0, 0, art.width, round(art.height * frac)))
    art = art.crop(art.getbbox())
    k = min(64 / art.width, 64 / art.height)
    save(front(scale(art, (round(art.width * k), round(art.height * k)))), PIC_OUT + name + '.png')

# ------------------------------------------------------------ battle pictures for guests that only have an overworld sprite:
# the front-facing standing frame at twice its size, so they keep the pixel look of their sprite
def ow_front(name):
    sheet_img = Image.open(OW_OUT + name + '.png')
    pal = sheet_img.getpalette()
    frame = sheet_img.crop((0, 0, 32, 32))
    rgba = Image.new('RGBA', frame.size, (0, 0, 0, 0))
    fp, rp = frame.load(), rgba.load()
    for x in range(32):
        for y in range(32):
            v = fp[x, y]
            if v:
                rp[x, y] = tuple(pal[3 * v:3 * v + 3]) + (255,)
    rgba = rgba.crop(rgba.getbbox())
    k = max(1, min(64 // rgba.width, 64 // rgba.height))
    save(front(rgba.resize((rgba.width * k, rgba.height * k), Image.NEAREST)), PIC_OUT + name + '.png')


for name in ('hop', 'lillie', 'diantha', 'leon', 'plumeria', 'lusamine', 'faba'):
    ow_front(name)


# ------------------------------------------------------------ Courtney (sheet with 1x sprites in a cross, on green)
def near(c, d=30):
    return lambda p: max(abs(p[i] - c[i]) for i in range(3)) <= d


def cut(src, box, is_bg, margin=2):
    x0, y0, x1, y1 = box
    cell = remove_bg(src.crop((x0 - margin, y0 - margin, x1 + margin, y1 + margin)), is_bg)
    return cell.crop(cell.getbbox())


src = Image.open(SRC + 'courtney.png').convert('RGBA')
green = near((0, 128, 0), 8)
art = cut(src, (157, 77, 191, 146), green)
save(front(art.crop((0, 0, art.width, 64))), PIC_OUT + 'courtney.png')
BOXES = {'up': [(117, 141, 140, 166), (117, 112, 140, 139), (117, 82, 140, 109)],
         'down': [(117, 171, 140, 196), (117, 198, 140, 225), (117, 228, 140, 255)],
         'left': [(97, 156, 112, 181), (75, 155, 90, 181), (54, 155, 69, 181)]}
frames = {}
for d, boxes in BOXES.items():
    for n, box in enumerate(boxes):
        cell = cut(src, box, green)
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=30), OW_OUT + 'courtney.png')

# ------------------------------------------------------------ Mars (RPG Maker, 64x64 cells drawn at 2x, rows down/left/right/up)
src = Image.open(SRC + 'mars.png').convert('RGBA')
frames = {}
for d, r in {'down': 0, 'left': 1, 'up': 3}.items():
    for n, c in ((0, 0), (1, 1), (2, 3)):
        cell = halve_best(src.crop((64 * c, 64 * r, 64 * c + 64, 64 * r + 64)))
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=30), OW_OUT + 'mars.png')

# ------------------------------------------------------------ Cynthia (RPG Maker sheet, 32x48 cells, rows down/left/right/up)
src = Image.open(SRC + 'cynthia.png').convert('RGBA')
frames = {}
for d, r in {'down': 0, 'left': 1, 'up': 3}.items():
    for n, c in ((0, 0), (1, 1), (2, 3)):
        cell = src.crop((32 * c, 48 * r, 32 * c + 32, 48 * r + 48))
        cell = cell.crop(cell.getbbox())   # 40 pixels tall: shrink without blurring the face
        cell = cell.resize((round(cell.width * 32 / cell.height), 32), Image.NEAREST)
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=31), OW_OUT + 'cynthia.png')
art = src.crop((32, 0, 64, 48))   # battle picture: a standing frame at twice its size, head to waist
art = art.crop(art.getbbox())
art = art.resize((art.width * 2, art.height * 2), Image.NEAREST)
save(front(art.crop((0, 0, art.width, 64))), PIC_OUT + 'cynthia.png')

# ------------------------------------------------------------ Saturn (sheet by Backburner26: 3x4 frames, rows down/up/right/left, and a battle sprite)
src = Image.open(SRC + 'saturn.png').convert('RGBA')
mint = near((211, 242, 185), 40)
art = despeckle(cut(src, (240, 24, 288, 104), mint))
art = art.crop(art.getbbox())
save(front(art.crop((0, 0, art.width, 64))), PIC_OUT + 'saturn.png')
frames = {}
for d, r in {'down': 0, 'up': 1, 'left': 3}.items():
    for n, (x0, x1) in enumerate(((13, 39), (40, 67), (69, 96))):
        y0, y1 = ((0, 36), (36, 70), (70, 103), (103, 138))[r]
        cell = despeckle(remove_bg(src.crop((x0, y0, x1, y1)), mint))
        cell = cell.crop(cell.getbbox())
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=30), OW_OUT + 'saturn.png')

# ------------------------------------------------------------ Barry (3x4 frames on orange panels, rows down/up/left/right, and a battle sprite)
src = Image.open(SRC + 'barry.png').convert('RGBA')
orange = lambda p: near((255, 166, 106), 40)(p) or near((255, 127, 38), 40)(p)
art = despeckle(cut(src, (22, 46, 67, 119), orange, 3))
art = art.crop(art.getbbox())
save(front(art.crop((0, 0, art.width, 64))), PIC_OUT + 'barry.png')
frames = {}
for d, r in {'down': 0, 'up': 1, 'left': 2}.items():
    for n, (x0, x1) in enumerate(((79, 104), (104, 130), (130, 156))):
        y0, y1 = ((4, 40), (40, 75), (75, 110), (110, 145))[r]
        cell = despeckle(remove_bg(src.crop((x0, y0, x1, y1)), orange))
        cell = cell.crop(cell.getbbox())
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=30), OW_OUT + 'barry.png')

# ------------------------------------------------------------ Lucian (battle sprite with its animation frames; the first frame, head to thighs)
src = Image.open(SRC + 'lucian.png').convert('RGBA')
art = despeckle(cut(src, (10, 8, 38, 92), lambda p: min(p) >= 235))
art = art.crop(art.getbbox())
save(front(art.crop((0, 0, art.width, 64))), PIC_OUT + 'lucian.png')

# ------------------------------------------------------------ official artwork, head to thighs: Flint, Shauntal, Marshal, the scientist in the white coat, Wally (ORAS), Caitlin, a knight (3D model), a seer, Siebold, a punk girl (3D model), a researcher with glasses, Olivia, Kahili, a masked man, Karen
for name, frac in (('flint', 0.6), ('shauntal', 0.55), ('marshal', 0.62), ('grey_coat', 0.6), ('wally_oras', 0.6), ('caitlin', 0.6), ('knight', 0.6), ('seer', 0.5), ('siebold', 0.55), ('punk', 0.6), ('glasses', 0.55), ('olivia', 0.55), ('kahili', 0.55), ('masked', 0.55), ('karen', 0.5)):
    side = {'caitlin': 0.3, 'knight': 0.3, 'seer': 0.15, 'punk': 0.3}.get(name, 0)   # wide cape / T-pose: only the middle
    art = Image.open(SRC + name + '_front.png').convert('RGBA')
    art = art.crop(art.getbbox())
    art = art.crop((round(art.width * side), 0, round(art.width * (1 - side)), round(art.height * frac)))
    art = art.crop(art.getbbox())
    k = min(64 / art.width, 64 / art.height)
    save(front(scale(art, (round(art.width * k), round(art.height * k)))), PIC_OUT + name + '.png')

ow_front('mars')

# ------------------------------------------------------------ Hugh (sheet on white: 3x4 walking frames, rows down/right/up/left, and a battle sprite)
src = remove_bg(Image.open(SRC + 'hugh.png'), lambda p: min(p) >= 235)


def figures(img, region):
    """Bounding boxes of the separate figures inside region, by rows of similar height."""
    x0, y0, x1, y1 = region
    px = img.load()
    cols = [x for x in range(x0, x1) if any(px[x, y][3] for y in range(y0, y1))]
    rows = [y for y in range(y0, y1) if any(px[x, y][3] for x in range(x0, x1))]

    def runs(v):
        out, start = [], v[0]
        for a, b in zip(v, v[1:] + [None]):
            if b != a + 1:
                out.append((start, a + 1))
                start = b
        return out
    return runs(cols), runs(rows)


xs, ys = figures(src, (0, 0, 85, src.height))
frames = {}
for d, r in {'down': 0, 'up': 2, 'left': 3}.items():
    for n, c in ((0, 1), (1, 0), (2, 2)):
        cell = src.crop((xs[c][0], ys[r][0], xs[c][1], ys[r][1]))
        cell = cell.crop(cell.getbbox())
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=30), OW_OUT + 'hugh.png')
art = src.crop((190, 0, src.width, src.height))
art = art.crop(art.getbbox())
save(front(art.crop((0, 0, art.width, 64))), PIC_OUT + 'hugh.png')

# ------------------------------------------------------------ Mustard's overworld sprite (RPG Maker, 64x64 cells at 2x on black, rows down/left/right/up)
src = Image.open(SRC + 'mustard.png').convert('RGBA')
frames = {}
for d, r in {'down': 0, 'left': 1, 'up': 3}.items():
    for n, c in ((0, 0), (1, 1), (2, 3)):
        cell = remove_bg(src.crop((64 * c, 64 * r, 64 * c + 64, 64 * r + 64)), lambda p: max(p) <= 24)
        cell = halve_best(cell)
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=30), OW_OUT + 'mustard.png')

# ------------------------------------------------------------ Acerola (3x4 sheet, 27x34 cells on a noisy green grid, rows up/down/left/right)
src = Image.open(SRC + 'acerola.png').convert('RGBA')
greenish = lambda p: p[1] > p[0] + 25 and p[1] > p[2] + 25
XS = [(1, 27), (28, 54), (55, 81)]
YS = {'up': (1, 34), 'down': (35, 68), 'left': (69, 102)}
frames = {}
for d, (y0, y1) in YS.items():
    for n, (x0, x1) in enumerate(XS):
        cell = src.crop((x0, y0, x1, y1))
        cell = despeckle(remove_bg(cell, greenish, [(x, y) for x in range(cell.width) for y in range(cell.height)]))
        cell = cell.crop(cell.getbbox())
        frames[(d, n)] = (cell, cell.height - 1)
save(sheet(frames, feet=30), OW_OUT + 'acerola.png')
ow_front('acerola')
