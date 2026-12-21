#!/usr/bin/env python3
"""Tourmaline: a dark battle interface in the colours of the game.

The message box gets the dark blue and mint frame of the field text box, the action menu,
the move list and the PP box get a dark fill with pink edges and light text, and the PP
numbers keep their warning colours on the dark ground. Run from the repository root.
"""

D = 'graphics/battle_interface/'
FILL = (32, 28, 58)       # the dark blue of every box
SHADOW = (10, 8, 22)      # the shadow of light text
TEXT = (244, 244, 252)

def write_pal(path, colors):
    assert len(colors) == 16
    with open(path, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for r, g, b in colors:
            f.write('%d %d %d\n' % (r, g, b))

def read_pal(path):
    lines = open(path).read().split()
    vals = list(map(int, lines[3:]))
    return [tuple(vals[i:i + 3]) for i in range(0, len(vals), 3)]

# palette 0: the message box and the "What will ... do?" box
p0 = read_pal(D + 'textbox_0.pal')
p0[1] = TEXT              # text
p0[6] = SHADOW            # text shadow
p0[9] = (12, 10, 24)      # outer outline
p0[10] = (96, 88, 140)    # inner line
p0[11] = (30, 70, 80)     # frame, darkest
p0[12] = (60, 160, 150)   # frame, middle
p0[13] = (82, 214, 189)   # frame, bright mint
p0[14] = (40, 110, 110)   # frame, dark
p0[15] = FILL             # fill
write_pal(D + 'textbox_0.pal', p0)

# palette 1: the frames of the action menu, the moves and the PP box
p1 = read_pal(D + 'textbox_1.pal')
p1[1] = (12, 10, 24)      # outline
p1[2] = (150, 60, 130)    # edge, dark pink
p1[3] = (222, 96, 176)    # edge, pink
p1[4] = (12, 10, 24)      # dark corner
p1[5] = FILL              # fill, the same as the text windows
p1[6] = (80, 70, 120)
p1[7] = (48, 42, 82)      # inner light line
p1[9] = (70, 62, 110)
p1[10] = (240, 150, 210)  # edge highlight
write_pal(D + 'textbox_1.pal', p1)

# palette 5: the text in those boxes
t = read_pal(D + 'text.pal')
t[13] = TEXT
t[14] = FILL
t[15] = SHADOW
write_pal(D + 'text.pal', t)

# the PP number: full, half, a quarter, none (text, shadow)
pp = read_pal(D + 'text_pp.pal')
pp[0:8] = [(255, 224, 64), (70, 56, 10),
           (255, 150, 40), (80, 40, 8),
           (255, 70, 60), (80, 16, 16),
           TEXT, SHADOW]
write_pal(D + 'text_pp.pal', pp)
print('ok')

# the frame option loads its colours into palette 1 after the textbox; in battle the dark
# colours of the textbox win, so the menus look the same with every frame
p = 'src/battle_bg.c'
s = open(p, encoding='utf-8').read()
old = '''    LoadUserWindowBorderGfx(2, 0x22, BG_PLTT_ID(1));
    LoadPalette(gBattleWindowTextPalette, BG_PLTT_ID(5), PLTT_SIZE_4BPP);
'''
new = '''    LoadUserWindowBorderGfx(2, 0x22, BG_PLTT_ID(1));
    LoadPalette(gBattleTextboxPalette + 16, BG_PLTT_ID(1), PLTT_SIZE_4BPP); // Tourmaline: the dark menu frames
    LoadPalette(gBattleWindowTextPalette, BG_PLTT_ID(5), PLTT_SIZE_4BPP);
'''
if new not in s:
    assert s.count(old) == 1
    open(p, 'w', encoding='utf-8').write(s.replace(old, new))
print('battle_bg ok')

# the cursor (tiles 1 and 2, palette 0): a mint arrow on the dark fill instead of a dark
# arrow on a white square
from PIL import Image
path = D + 'textbox.png'
im = Image.open(path)
px = im.load()
remap = {1: 15, 9: 13, 7: 12}
if px[8, 0] == 1:  # not done yet
    for t in (1, 2):
        for y in range(8):
            for x in range(8):
                c = px[t * 8 + x, y]
                px[t * 8 + x, y] = remap.get(c, c)
    im.save(path)
print('cursor ok')

# the backdrop (colour 0 of palette 0) shows between the boxes: the same dark blue
p0 = read_pal(D + 'textbox_0.pal')
p0[0] = FILL
write_pal(D + 'textbox_0.pal', p0)
