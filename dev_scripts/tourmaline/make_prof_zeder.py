#!/usr/bin/env python3
"""Tourmaline: sprites for PROF. ZEDER (English: PROF. CEDAR), the professor of the Eternia region.

Starts from the old professor's sprites and gives him silver hair and beard, glasses, a cedar-green
shirt with a cedar-leaf pin, long trousers and boots.
  graphics/tourmaline_birch/zeder.png                     the picture in the professor speech
  graphics/object_events/pics/people/prof_zeder.png       the overworld sprite (palette NPC 3)
With --preview FILE an enlarged preview is written as well. Run from the repository root.
"""
import sys
from PIL import Image

# ---------------------------------------------------------------- the speech picture
pic = Image.open('graphics/birch_speech/birch.png')
pal = [tuple(pic.getpalette()[i * 3:i * 3 + 3]) for i in range(16)]
px = pic.load()
W, H = pic.size

NEW = dict(enumerate(pal))
NEW.update({
    6: (40, 96, 64),     # shirt: cedar green
    7: (216, 216, 224),  # hair: silver
    8: (160, 160, 176),  # hair: silver shade
    13: (88, 88, 104),   # hair: dark
    11: (96, 88, 112),   # trousers
    12: (64, 56, 80),    # trousers shade, boots
})

for y in range(H):
    for x in range(W):
        c = px[x, y]
        if y <= 17:
            if c == 4 and y >= 6:          # eyebrows and beard edges turn silver too
                px[x, y] = 8
        elif y >= 38:
            if y <= 51:                     # the shorts become trousers
                if c == 8:
                    px[x, y] = 12
                elif c == 13:
                    px[x, y] = 12
            elif y <= 57:                   # legs: trousers down to the boots
                if c in (1, 2):
                    px[x, y] = 11
                elif c in (3, 4, 8):
                    px[x, y] = 12
            else:                           # boots
                if c in (1, 2, 3, 4, 6, 8):
                    px[x, y] = 12
                elif c == 5:
                    px[x, y] = 11

# glasses: two frames around the eyes and a bridge
def frame(x0, y0, x1, y1):
    for x in range(x0, x1 + 1):
        for y in (y0, y1):
            px[x, y] = 13
    for y in range(y0, y1 + 1):
        for x in (x0, x1):
            px[x, y] = 13
frame(28, 8, 31, 11)
frame(34, 8, 37, 11)
px[32, 9] = px[33, 9] = 13

# cedar-leaf pin on the coat
LEAF = ['.6.', '666', '6a6', '.6.', '.a.']
for dy, row in enumerate(LEAF):
    for dx, ch in enumerate(row):
        if ch != '.':
            px[41 + dx, 21 + dy] = int(ch, 16)

out = Image.new('P', pic.size)
out.putpalette(sum((list(NEW[i]) for i in range(16)), []))
out.putdata(list(pic.getdata()))
out.info['transparency'] = 0
out.save('graphics/tourmaline_birch/zeder.png', transparency=0)

# ---------------------------------------------------------------- the overworld sprite
ow = Image.open('graphics/object_events/pics/people/prof_birch.png')
opx = ow.load()
# red-brown hair -> silver greys of the shared palette (rows 11-18 are the head)
for f in range(ow.width // 16):
    for y in range(11, 19):
        for x in range(16 * f, 16 * f + 16):
            c = opx[x, y]
            if c == 11:
                opx[x, y] = 5
            elif c == 12:
                opx[x, y] = 6
            elif c == 13 and y <= 16:
                opx[x, y] = 7
ow.save('graphics/object_events/pics/people/prof_zeder.png', transparency=0)

if '--preview' in sys.argv:
    def show(im, z):
        rgb = im.convert('RGBA')
        bg = Image.new('RGBA', im.size, (255, 255, 255, 255))
        bg.alpha_composite(rgb)
        return bg.convert('RGB').resize((im.width * z, im.height * z), Image.NEAREST)
    a = show(pic, 6)
    o = Image.open('graphics/birch_speech/birch.png')
    b = show(o, 6)
    c = show(Image.open('graphics/object_events/pics/people/prof_zeder.png'), 6)
    sh = Image.new('RGB', (a.width * 2 + 10, a.height + c.height + 10), (200, 200, 200))
    sh.paste(b, (0, 0))
    sh.paste(show(Image.open('graphics/tourmaline_birch/zeder.png'), 6), (a.width + 10, 0))
    sh.paste(c, (0, a.height + 10))
    sh.save(sys.argv[sys.argv.index('--preview') + 1])
print('ok')
