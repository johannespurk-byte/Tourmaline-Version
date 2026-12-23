"""Graphics for the short intro that plays once a save file exists (run from the repository root).

Writes:
  graphics/tourmaline_intro/meadow.png / meadow.bin / meadow.pal   BG1: hills with grass and flowers
  graphics/tourmaline_intro/sky_morning.pal                         a bright morning sky for sky.png
"""
import os
import random
import sys
from PIL import Image

sys.path.insert(0, os.path.dirname(__file__))
from gfxlib import make_tilemap, write_jasc, gba, indexed, bayer  # noqa: E402

OUT = 'graphics/tourmaline_intro/'

MEADOW = [(0, 0, 0), (40, 112, 64), (80, 176, 88), (136, 212, 104), (112, 192, 136), (160, 220, 160),
          (248, 144, 192), (248, 224, 96), (255, 255, 255), (64, 144, 80), (200, 240, 168)]
MORNING = [(0, 0, 0), (96, 168, 240), (112, 180, 244), (128, 192, 248), (152, 204, 248), (176, 216, 248),
           (200, 228, 248), (224, 236, 240), (248, 240, 224), (236, 244, 255), (248, 248, 255),
           (232, 240, 255), (255, 255, 255)]


def hill(x, base, amp, period, phase):
    import math
    return base - amp * (0.5 + 0.5 * math.sin((x / period + phase) * 2 * math.pi))


def build():
    W, H = 240, 160
    img = indexed((W, H), MEADOW)
    p = img.load()
    rnd = random.Random(3)
    for x in range(W):
        back = int(hill(x, 128, 14, 150, 0.15))
        front = int(hill(x, 146, 10, 110, 0.6))
        for y in range(back, H):
            p[x, y] = 5 if y < back + 2 else 4
        for y in range(front, H):
            if y < front + 1:
                c = 9
            elif y < front + 3:
                c = 3
            else:
                c = 2 if bayer(x, y) > (y - front) / 40 else 9
            p[x, y] = c
    # tufts and flowers on the front hill
    for x in range(2, W - 2, 3):
        front = int(hill(x, 146, 10, 110, 0.6))
        if rnd.random() < 0.5:
            p[x, front - 1] = 3
        if rnd.random() < 0.18:
            fy = front + rnd.randrange(3, 12)
            col = rnd.choice((6, 7, 8))
            if fy + 1 < H:
                p[x, fy] = col
                p[x - 1, fy] = col if rnd.random() < 0.5 else p[x - 1, fy]
                p[x, fy + 1] = 1
    for x in range(4, W - 4, 7):
        back = int(hill(x, 128, 14, 150, 0.15))
        if rnd.random() < 0.3:
            p[x, back + 3] = 10
    return img


if __name__ == '__main__':
    img = build()
    sheet, tmap, n = make_tilemap(img, 2, max_tiles=511)
    print('meadow tiles:', n)
    sheet.save(OUT + 'meadow.png')
    open(OUT + 'meadow.bin', 'wb').write(tmap)
    write_jasc(OUT + 'meadow.pal', [gba(c) for c in MEADOW])
    write_jasc(OUT + 'sky_morning.pal', [gba(c) for c in MORNING])
    if len(sys.argv) > 1:
        img.convert('RGB').resize((480, 320), Image.NEAREST).save(sys.argv[1] + '/meadow.png')
