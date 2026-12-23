# Tourmaline: Toxic Terrain and Magma Terrain backgrounds, recoloured from the psychic terrain layout.
import shutil
from PIL import Image
D = 'graphics/battle_anims/backgrounds/'
SRC = 'new_psychic_terrain'
PALS = {
    'toxic_terrain': [(237, 28, 36), (190, 255, 110), (84, 26, 112), (160, 240, 90), (140, 80, 180),
                      (118, 44, 156), (98, 34, 132), (58, 18, 82), (70, 210, 70), (130, 255, 60),
                      (34, 10, 50), (210, 255, 140)],
    'magma_terrain': [(237, 28, 36), (255, 232, 130), (150, 32, 16), (255, 200, 80), (240, 112, 40),
                      (220, 72, 22), (182, 46, 16), (104, 16, 10), (255, 124, 24), (255, 172, 30),
                      (62, 8, 6), (255, 248, 190)],
}
src = Image.open(D + SRC + '.png')
for name, pal in PALS.items():
    im = src.copy()
    flat = []
    for c in pal + [(0, 0, 0)] * (16 - len(pal)):
        flat += list(c)
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(D + name + '.png')
    with open(D + name + '.pal', 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for c in pal + [(0, 0, 0)] * (16 - len(pal)):
            f.write('%d %d %d\n' % c)
    shutil.copy(D + SRC + '.bin', D + name + '.bin')
    print('made', name)
