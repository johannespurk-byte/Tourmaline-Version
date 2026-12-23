#!/usr/bin/env python3
"""Tourmaline: Castform's Sandy, Stormy, Aurora and Eclipse forms. Run from the repository root."""
import re, sys

files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]
def sub(p, old, new, count=1):
    n = load(p).count(old)
    if n != count:
        sys.exit(f'{p}: expected {count} match, found {n}:\n{old[:200]}')
    files[p] = files[p].replace(old, new)

SP = 'include/constants/species.h'
if 'SPECIES_CASTFORM_SANDY' in load(SP):
    sys.exit('already patched')

# name, folder, type, stats (HP, Atk, Def, Spe, SpA, SpD), second ability, colour, item, english text, german text
FORMS = [
    ('Sandy', 'sandy', 'TYPE_ROCK', (80, 70, 90, 70, 90, 75), 'ABILITY_SAND_FORCE', 'BODY_COLOR_BROWN', 'ITEM_SMOOTH_ROCK',
     ('This is Castform\'s form in a sandstorm.\\n"\n            "It spins the sand into a whirlwind around\\n"\n            "its body. Its skin is as hard as\\n"\n            "sandstone and warm to the touch.'),
     ('Diese Form nimmt es im Sandsturm an. Es\\n"\n        "wirbelt den Sand um seinen Körper. Seine\\n"\n        "Haut ist hart wie Sandstein.')),
    ('Stormy', 'stormy', 'TYPE_ELECTRIC', (75, 70, 65, 100, 95, 70), 'ABILITY_MOTOR_DRIVE', 'BODY_COLOR_PURPLE', 'ITEM_DAMP_ROCK',
     ('This is Castform\'s form in a thunderstorm.\\n"\n            "Lightning flickers inside its dark body.\\n"\n            "Touching it makes your hair stand on\\n"\n            "end for hours.'),
     ('Diese Form nimmt es im Gewitter an. In\\n"\n        "seinem dunklen Körper zucken Blitze. Wer\\n"\n        "es berührt, steht unter Strom.')),
    ('Aurora', 'aurora', 'TYPE_FAIRY', (80, 65, 70, 80, 90, 90), 'ABILITY_HEALER', 'BODY_COLOR_PINK', 'ITEM_ICY_ROCK',
     ('This is Castform\'s form under an aurora.\\n"\n            "A ribbon of shimmering light winds around\\n"\n            "it. People say seeing it brings a\\n"\n            "year of good luck.'),
     ('Diese Form nimmt es unter Polarlicht an.\\n"\n        "Ein schimmerndes Lichtband umgibt es. Es\\n"\n        "soll ein Jahr lang Glück bringen.')),
    ('Eclipse', 'eclipse', 'TYPE_GHOST', (75, 70, 70, 90, 100, 70), 'ABILITY_CURSED_BODY', 'BODY_COLOR_BLACK', 'ITEM_HEAT_ROCK',
     ('This is Castform\'s form in an eclipse.\\n"\n            "Its face turns as dark as the hidden sun,\\n"\n            "and only a golden rim of light still\\n"\n            "glows around it.'),
     ('Diese Form nimmt es bei Finsternis an. Sein\\n"\n        "Gesicht wird dunkel wie die verdeckte\\n"\n        "Sonne, nur ein goldener Rand leuchtet.')),
]
WEATHER_FLAG = {'Sandy': 'B_WEATHER_SANDSTORM', 'Stormy': 'B_WEATHER_TM_THUNDERSTORM',
                'Aurora': 'B_WEATHER_TM_AURORA', 'Eclipse': 'B_WEATHER_TM_ECLIPSE'}

# species ids
sub(SP, '    // Add any custom species between here and SPECIES_CUSTOM_END\n',
    '    // Add any custom species between here and SPECIES_CUSTOM_END\n' +
    ''.join(f'    SPECIES_CASTFORM_{n.upper()} = {1573 + i},\n' for i, (n, *_ ) in enumerate(FORMS)))

# graphics: copy every Snowy line in the Castform block
G = 'src/data/graphics/pokemon.h'
g = load(G)
a = g.index('gMonFrontPic_CastformNormal')
a = g.rfind('#if P_FAMILY_CASTFORM', 0, a)
b = g.index('#endif //P_FAMILY_CASTFORM', a)
blk = g[a:b]
out = []
for line in blk.splitlines(True):
    out.append(line)
    if 'CastformSnowy' in line:
        for n, f, *_ in FORMS:
            out.append(line.replace('CastformSnowy', 'Castform' + n).replace('castform/snowy/', f'castform/{f}/'))
files[G] = g[:a] + ''.join(out) + g[b:]

F = 'src/data/object_events/object_event_pic_tables_followers.h'
old = 'static const struct SpriteFrameImage sPicTable_CastformSnowy[] = {\n    overworld_ascending_frames(gObjectEventPic_CastformSnowy, 4, 4),\n};\n'
sub(F, old, old + ''.join(f'static const struct SpriteFrameImage sPicTable_Castform{n}[] = {{\n    overworld_ascending_frames(gObjectEventPic_Castform{n}, 4, 4),\n}};\n' for n, *_ in FORMS))

# species info: copy the Snowy entry
S = 'src/data/pokemon/species_info/gen_3_families.h'
s = load(S)
a = s.index('    [SPECIES_CASTFORM_SNOWY] =\n')
b = s.index('    },\n', s.index('.formChangeTable = sCastformFormChangeTable', a)) + len('    },\n')
snowy = s[a:b]
new = ''
for n, f, typ, st, ab2, col, item, en, de in FORMS:
    e = snowy.replace('CASTFORM_SNOWY', 'CASTFORM_' + n.upper()).replace('CastformSnowy', 'Castform' + n)
    for key, val in zip(('baseHP', 'baseAttack', 'baseDefense', 'baseSpeed', 'baseSpAttack', 'baseSpDefense'), st):
        e = re.sub(r'(\.%s\s*=\s*)\d+' % key, lambda m: m.group(1) + str(val), e, count=1)
    e = e.replace('.types = MON_TYPES(TYPE_ICE)', f'.types = MON_TYPES({typ})')
    e = e.replace('ABILITY_FROST_HEART', ab2)
    e = e.replace('.bodyColor = BODY_COLOR_WHITE', f'.bodyColor = {col}')
    e = e.replace('.itemRare = ITEM_MYSTIC_WATER', f'.itemRare = {item}')
    e = re.sub(r'\.description = COMPOUND_STRING\(\n.*?\),\n', lambda m: '.description = COMPOUND_STRING(\n            "%s"),\n' % en, e, count=1, flags=re.S)
    new += e
files[S] = s[:b] + new + s[b:]

# form tables
FS = 'src/data/pokemon/form_species_tables.h'
sub(FS, '    SPECIES_CASTFORM_SNOWY,\n    FORM_SPECIES_END,', '    SPECIES_CASTFORM_SNOWY,\n' + ''.join(f'    SPECIES_CASTFORM_{n.upper()},\n' for n, *_ in FORMS) + '    FORM_SPECIES_END,')
FC = 'src/data/pokemon/form_change_tables.h'
sub(FC, '    {FORM_CHANGE_OVERWORLD_WEATHER, SPECIES_CASTFORM_SNOWY,  WEATHER_SNOW},\n',
    '    {FORM_CHANGE_OVERWORLD_WEATHER, SPECIES_CASTFORM_SNOWY,  WEATHER_SNOW},\n    {FORM_CHANGE_OVERWORLD_WEATHER, SPECIES_CASTFORM_SANDY,  WEATHER_SANDSTORM},\n')
mask = '~(B_WEATHER_SUN | B_WEATHER_RAIN | B_WEATHER_ICY_ANY)'
newmask = '~(B_WEATHER_SUN | B_WEATHER_RAIN | B_WEATHER_ICY_ANY | B_WEATHER_SANDSTORM | B_WEATHER_TM_ANY)'
for tail in (', ABILITY_FORECAST},', '},'):
    old = f'    {{FORM_CHANGE_BATTLE_WEATHER,    SPECIES_CASTFORM_SNOWY, B_WEATHER_ICY_ANY{tail}\n'
    sub(FC, old, old + ''.join(f'    {{FORM_CHANGE_BATTLE_WEATHER,    SPECIES_CASTFORM_{n.upper()}, {WEATHER_FLAG[n]}{tail}\n' for n, *_ in FORMS))
    sub(FC, f'SPECIES_CASTFORM_NORMAL, {mask}{tail}', f'SPECIES_CASTFORM_NORMAL, {newmask}{tail}')

# Forecast: the forms do the type change now
U = 'src/battle_util.c'
s = load(U)
a = s.index('            if (gLastUsedAbility == ABILITY_FORECAST && !effect) // Tourmaline\n')
b = s.index('            break;\n', a)
files[U] = s[:a] + s[b:]

# names and descriptions
N = 'src/tourmaline_names_de.c'
sub(N, '    [SPECIES_CASTFORM_SNOWY] = COMPOUND_STRING("Formeo"),\n',
    '    [SPECIES_CASTFORM_SNOWY] = COMPOUND_STRING("Formeo"),\n' + ''.join(f'    [SPECIES_CASTFORM_{n.upper()}] = COMPOUND_STRING("Formeo"),\n' for n, *_ in FORMS))
D = 'src/tourmaline_descs_de.c'
old = ('    [SPECIES_CASTFORM_SNOWY] = COMPOUND_STRING(\n        "Diese Form nimmt es bei Hagel an. Im\\n"\n'
       '        "Gefrierfach verwandelte es sich nicht.\\n"\n        "Seine Haut ist glatt wie Eis."),\n')
sub(D, old, old + ''.join(f'    [SPECIES_CASTFORM_{n.upper()}] = COMPOUND_STRING(\n        "{de}"),\n' for n, f, typ, st, ab2, col, item, en, de in FORMS))

for p, t in files.items():
    open(p, 'w', encoding='utf-8').write(t)
print('patched', len(files), 'files')
