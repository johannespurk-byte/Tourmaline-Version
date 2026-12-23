# Tourmaline: gives the vanilla environments (plain, grass, water, cave, ...)
# and the team / Elite Four rooms their new backgrounds from
# make_battle_bgs_v2.py. The entry animations stay the vanilla ones.
import re

NEW = [  # theme dir, C suffix, environment
    ('plain', 'TmPlain', 'PLAIN'), ('grass', 'TmGrass', 'GRASS'), ('long_grass', 'TmLongGrass', 'LONG_GRASS'),
    ('sand', 'TmSand', 'SAND'), ('water', 'TmWater', 'WATER'), ('pond', 'TmPond', 'POND'),
    ('mountain', 'TmMountain', 'MOUNTAIN'), ('cave', 'TmCave', 'CAVE'), ('building', 'TmBuilding', 'BUILDING'),
    ('underwater', 'TmUnderwater', 'UNDERWATER'), ('magma', 'TmMagma', 'MAGMA'), ('aqua', 'TmAqua', 'AQUA'),
    ('sidney', 'TmSidney', 'SIDNEY'), ('phoebe', 'TmPhoebe', 'PHOEBE'), ('glacia', 'TmGlacia', 'GLACIA'),
    ('drake', 'TmDrake', 'DRAKE'), ('champion', 'TmChampion', 'CHAMPION'),
]

def edit(path, fn):
    s = open(path).read()
    n = fn(s)
    assert n != s, path
    open(path, 'w').write(n)

def gfx(s):
    out = '\n// Tourmaline battle backgrounds, version 2\n'
    for d, c, _ in NEW:
        assert c + '[]' not in s
        out += ('const u32 gBattleEnvironmentTiles_%s[] = INCGFX_U32("graphics/battle_environment/tm/%s/tiles.png", ".4bpp.smol");\n'
                'const u16 gBattleEnvironmentPalette_%s[] = INCGFX_U16("graphics/battle_environment/tm/%s/palette.pal", ".gbapal");\n'
                'const u32 gBattleEnvironmentTilemap_%s[] = INCGFX_U32("graphics/battle_environment/tm/%s/map.bin", ".smolTM");\n') % (c, d, c, d, c, d)
    return s.rstrip('\n') + '\n' + out
edit('src/data/graphics/battle_environment.h', gfx)

def gfx_h(s):
    out = ''.join('extern const u32 gBattleEnvironmentTiles_%s[];\nextern const u16 gBattleEnvironmentPalette_%s[];\nextern const u32 gBattleEnvironmentTilemap_%s[];\n' % (c, c, c) for _, c, _ in NEW)
    key = 'extern const u32 gBattleEnvironmentTiles_TallGrass[];\n'
    assert s.count(key) == 1
    return s.replace(key, key + out)
edit('include/graphics.h', gfx_h)

def table(s):
    for _, c, e in NEW:
        key = '    [BATTLE_ENVIRONMENT_%s] =\n    {\n' % e
        a = s.index(key)
        b = s.index('    },\n', a)
        body = s[a:b]
        body = re.sub(r'\.background = ENVIRONMENT_BACKGROUND\(\w+\)', '.background = ENVIRONMENT_BACKGROUND(%s)' % c, body)
        body = re.sub(r'\.palette = gBattleEnvironmentPalette_\w+', '.palette = gBattleEnvironmentPalette_%s' % c, body)
        assert c in body, e
        s = s[:a] + body + s[b:]
    return s
edit('src/data/battle_environment.h', table)
