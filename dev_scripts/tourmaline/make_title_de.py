#!/usr/bin/env python3
"""The German name on the title screen: TURMALIN, put together from the letters of TOURMALINE.
Run from the repository root after make_title_gfx.py."""
from PIL import Image

G = 'graphics/title_screen/'
im = Image.open(G + 'tourmaline_version.png')
TOP = 5  # the first row of the letters: here none of them touch each other
bg = im.getpixel((0, 0))
row = [im.getpixel((x, TOP)) != bg for x in range(im.width)]
starts = [x for x in range(im.width) if row[x] and not row[x - 1]]
STEMS = 'TOUuRMmALINnE'  # U, M and N have two stems up there
assert len(starts) == len(STEMS), starts
starts = dict(zip(STEMS, starts))


def ink(x0, x1):
    part = im.crop((x0, 0, x1, im.height))
    cols = [x for x in range(part.width) if any(part.getpixel((x, y)) != bg for y in range(part.height))]
    return part.crop((cols[0], 0, cols[-1] + 1, im.height))


# T, then everything from the U to the N as it is
parts = [ink(starts['T'], starts['T'] + 17), ink(starts['U'], starts['E'])]
# the O touched the T: only the shadow of the bar belongs into its last column
shadow = im.getpixel((starts['T'] + 1, TOP + 6))
for y in range(im.height):
    parts[0].putpixel((16, y), shadow if TOP + 2 <= y <= TOP + 6 else bg)
GAP = 2
width = sum(p.width for p in parts) + GAP
out = Image.new('P', im.size, bg)
out.putpalette(im.getpalette())
x = (im.width - width) // 2
for p in parts:
    out.paste(p, (x, 0))
    x += p.width + GAP
out.save(G + 'tourmaline_version_de.png')
print('TURMALIN: %d pixels wide' % width)
