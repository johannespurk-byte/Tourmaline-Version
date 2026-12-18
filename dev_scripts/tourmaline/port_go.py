"""Port the character builder and all its sprites from Pokemon Gangster Outbreak into Tourmaline.

Run from the Tourmaline repository root:  python3 port_go.py <path to Gangster Outbreak>
Only adds what Tourmaline does not have yet, so it can be run once on a clean tree.
"""
import os
import re
import shutil
import sys

G = sys.argv[1]
T = '.'


def rd(root, path):
    with open(os.path.join(root, path), encoding='utf-8') as f:
        return f.read()


def wr(path, text):
    with open(os.path.join(T, path), 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)


def insert_before(text, anchor, block, count=1):
    i = text.find(anchor)
    assert i >= 0, 'anchor not found: ' + anchor
    if count == 'last':
        i = text.rfind(anchor)
    return text[:i] + block + text[i:]


def blocks(text, pattern):
    """Return {name: block} for top-level definitions matching pattern (group 1 = name), up to the closing '};'."""
    out = {}
    for m in re.finditer(pattern, text, re.M):
        start = m.start()
        end = text.find('\n};', m.end())
        assert end >= 0
        out[m.group(1)] = text[start:end + 3] + '\n'
    return out


# ------------------------------------------------------------------ whole files
for f in ['src/player_custom.c', 'include/player_custom.h', 'include/constants/player_custom.h',
          'src/data/player_custom_parts.h', 'tools/paperdoll/generate.py', 'tools/paperdoll/spec.py']:
    os.makedirs(os.path.dirname(os.path.join(T, f)), exist_ok=True)
    shutil.copy(os.path.join(G, f), os.path.join(T, f))

# ------------------------------------------------------------------ overworld constants
g_eo, t_eo = rd(G, 'include/constants/event_objects.h'), rd(T, 'include/constants/event_objects.h')
t_names = set(re.findall(r'^\s+(OBJ_EVENT_GFX_[A-Z0-9_]+),', t_eo, re.M))
lines = []
enum_part = g_eo[:g_eo.find('NUM_OBJ_EVENT_GFX')]
for line in enum_part.splitlines():
    m = re.match(r'^\s+(OBJ_EVENT_GFX_[A-Z0-9_]+),', line)
    if m and m.group(1) not in t_names:
        lines.append(line)
    elif re.match(r'^\s+// .*(Gangster|Tribunal|builder|Villain)', line):
        lines.append(line)
new_ow = [re.match(r'^\s+(OBJ_EVENT_GFX_[A-Z0-9_]+)', l).group(1) for l in lines if 'OBJ_EVENT_GFX_' in l]
t_eo = insert_before(t_eo, '    NUM_OBJ_EVENT_GFX,', '    // Tourmaline: ported from Gangster Outbreak\n' + '\n'.join(lines) + '\n\n')
t_tags = set(re.findall(r'#define (OBJ_EVENT_PAL_TAG_[A-Z0-9_]+)', t_eo))
tag_lines = [l for l in g_eo.splitlines() if re.match(r'#define (OBJ_EVENT_PAL_TAG_[A-Z0-9_]+)', l)
             and re.match(r'#define (OBJ_EVENT_PAL_TAG_[A-Z0-9_]+)', l).group(1) not in t_tags]
t_eo = insert_before(t_eo, '#define OBJ_EVENT_PAL_TAG_WHITE', '// Tourmaline: ported from Gangster Outbreak\n' + '\n'.join(tag_lines) + '\n')
wr('include/constants/event_objects.h', t_eo)
print('overworld gfx:', len(new_ow), 'palette tags:', len(tag_lines))

# ------------------------------------------------------------------ overworld graphics
path = 'src/data/object_events/object_event_graphics.h'
g_txt, t_txt = rd(G, path), rd(T, path)
sym = re.compile(r'^const u(?:8|16|32) (g\w+)\[\]')
t_syms = set(m.group(1) for m in map(sym.match, t_txt.splitlines()) if m)
add = [l for l in g_txt.splitlines() if sym.match(l) and sym.match(l).group(1) not in t_syms]
wr(path, t_txt.rstrip('\n') + '\n\n// Tourmaline: ported from Gangster Outbreak\n' + '\n'.join(add) + '\n')
print('overworld pics/palettes:', len(add))

path = 'src/data/object_events/object_event_pic_tables.h'
g_txt, t_txt = rd(G, path), rd(T, path)
pat = r'^static const struct SpriteFrameImage (sPicTable_\w+)\[\]'
gb, tb = blocks(g_txt, pat), blocks(t_txt, pat)
add = [b for n, b in gb.items() if n not in tb]
wr(path, t_txt.rstrip('\n') + '\n\n// Tourmaline: ported from Gangster Outbreak\n' + '\n'.join(add))
print('pic tables:', len(add))

path = 'src/data/object_events/object_event_graphics_info.h'
g_txt, t_txt = rd(G, path), rd(T, path)
pat = r'^const struct ObjectEventGraphicsInfo (gObjectEventGraphicsInfo_\w+) ='
gb, tb = blocks(g_txt, pat), blocks(t_txt, pat)
add = []
for n, b in gb.items():
    if n in tb:
        continue
    # 1.18 replaced .compressed with .compressionMode
    b = b.replace('    .inanimate = FALSE,\n    .compressed = FALSE,\n    .tracks', '    .inanimate = FALSE,\n    .tracks')
    b = b.replace('    .inanimate = TRUE,\n    .compressed = FALSE,\n    .tracks', '    .inanimate = TRUE,\n    .tracks')
    b = re.sub(r'(    \.tracks = \w+,\n)', r'\1    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,\n', b)
    assert '.compressed' not in b, n
    add.append(b)
new_info = [n for n in gb if n not in tb]
wr(path, t_txt.rstrip('\n') + '\n\n// Tourmaline: ported from Gangster Outbreak\n' + '\n'.join(add))
print('graphics infos:', len(add))

path = 'src/data/object_events/object_event_graphics_info_pointers.h'
g_txt, t_txt = rd(G, path), rd(T, path)
externs = ''.join('extern const struct ObjectEventGraphicsInfo %s;\n' % n for n in new_info)
externs += 'extern struct ObjectEventGraphicsInfo gPlayerCustomGraphicsInfo[];\n\n'
t_txt = insert_before(t_txt, 'const struct ObjectEventGraphicsInfo *const gObjectEventGraphicsInfoPointers', externs)
entries = [l for l in g_txt.splitlines() if re.match(r'\s+\[(OBJ_EVENT_GFX_\w+)\]', l)
           and re.match(r'\s+\[(OBJ_EVENT_GFX_\w+)\]', l).group(1) in new_ow]
assert len(entries) == len(new_ow), (len(entries), len(new_ow))
arr = t_txt.find('gObjectEventGraphicsInfoPointers[NUM_OBJ_EVENT_GFX]')
end = t_txt.find('\n};', arr)
t_txt = t_txt[:end] + '\n' + '\n'.join(entries) + t_txt[end:]
wr(path, t_txt)

path = 'src/event_object_movement.c'
g_txt, t_txt = rd(G, path), rd(T, path)
pal = re.compile(r'^\s+\{(\w+),\s+(OBJ_EVENT_PAL_TAG_\w+)\},')


def pal_list(txt):
    s = txt.find('sObjectEventSpritePalettes[] = {')
    return txt[s:txt.find('\n};', s)]


t_pal_tags = set(m.group(2) for m in map(pal.match, pal_list(t_txt).splitlines()) if m)
add = [l for l in pal_list(g_txt).splitlines() if pal.match(l) and pal.match(l).group(2) not in t_pal_tags]
s = t_txt.find('sObjectEventSpritePalettes[] = {')
anchor = t_txt.find('\n', t_txt.find('{gObjectEventPal_Brendan,', s))
t_txt = t_txt[:t_txt.rfind('\n', 0, anchor)] + '\n' + '\n'.join(add) + t_txt[t_txt.rfind('\n', 0, anchor):]
t_txt = t_txt.replace('#include "global.h"\n', '#include "global.h"\n#include "player_custom.h"\n', 1)
old = '''    if (graphicsId >= NUM_OBJ_EVENT_GFX)
        graphicsId = OBJ_EVENT_GFX_NINJA_BOY;
'''
assert old in t_txt
t_txt = t_txt.replace(old, old + '''
    if (PlayerCustom_IsCustomGraphicsId(graphicsId))
        PlayerCustom_EnsureComposed(); // the builder's graphics info is assembled in EWRAM
''', 1)
wr(path, t_txt)
print('sprite palettes:', len(add))

# ------------------------------------------------------------------ trainer pics
g_tc, t_tc = rd(G, 'include/constants/trainers.h'), rd(T, 'include/constants/trainers.h')


def pic_enum(txt):
    s = txt.find('enum __attribute__((packed)) TrainerPicID')
    return txt[s:txt.find('TRAINER_PIC_COUNT', s)]


t_pics = set(re.findall(r'(TRAINER_PIC_\w+)', pic_enum(t_tc)))
lines = []
for line in pic_enum(g_tc).splitlines():
    m = re.match(r'^\s+(TRAINER_PIC_\w+),', line)
    if m and m.group(1) not in t_pics:
        lines.append(line)
new_pics = [re.match(r'^\s+(TRAINER_PIC_\w+)', l).group(1) for l in lines]
t_tc = insert_before(t_tc, '    TRAINER_PIC_COUNT,', '    // Tourmaline: ported from Gangster Outbreak (player characters, villains, character builder)\n'
                     + '\n'.join(lines) + '\n\n')
wr('include/constants/trainers.h', t_tc)
print('trainer pics:', len(new_pics))

path = 'src/data/graphics/trainers.h'
g_txt, t_txt = rd(G, path), rd(T, path)
sym = re.compile(r'^const u(?:8|16|32) (gTrainer\w+)\[\]')
t_syms = set(m.group(1) for m in map(sym.match, t_txt.splitlines()) if m)
add = [l for l in g_txt.splitlines() if sym.match(l) and sym.match(l).group(1) not in t_syms]
t_txt = insert_before(t_txt, 'const u32 gTrainerFrontPic_None[]', '// Tourmaline: ported from Gangster Outbreak\n' + '\n'.join(add) + '\n\n')
print('trainer pic data:', len(add))

g_info = g_txt[g_txt.find('const struct TrainerPicInfo gTrainerPicInfo'):]
entries = []
for n in new_pics:
    if n == 'TRAINER_PIC_PLAYER_CUSTOM':
        continue
    m = re.search(r'^    \[' + n + r'\] =(.*?)(?=^    \[TRAINER_PIC_|^#undef|^};)', g_info, re.M | re.S)
    assert m, n
    entries.append(m.group(0).rstrip() + '\n')
macro = re.search(r'^#define PLAYER_CHAR_PIC.*?\n(?:.*\\\n)*.*\n', g_info, re.M).group(0)
t_txt = insert_before(t_txt, 'const struct TrainerPicInfo gTrainerPicInfo',
                      'extern struct TrainerFrontPicInfo gPlayerCustomFrontPicInfo;\nextern struct TrainerBackPicInfo gPlayerCustomBackPicInfo;\n\n')
s = t_txt.find('const struct TrainerPicInfo gTrainerPicInfo')
end = t_txt.find('\n};', s)
t_txt = (t_txt[:end] + '\n\n    // Tourmaline: ported from Gangster Outbreak\n'
         + '    [TRAINER_PIC_PLAYER_CUSTOM] = {.frontPic = &gPlayerCustomFrontPicInfo, .backPic = &gPlayerCustomBackPicInfo},\n'
         + macro + ''.join(entries) + '#undef PLAYER_CHAR_PIC' + t_txt[end:])
wr(path, t_txt)

# ------------------------------------------------------------------ hooks
def patch(path, pairs):
    txt = rd(T, path)
    for old, new in pairs:
        assert txt.count(old) == 1, (path, old)
        txt = txt.replace(old, new)
    wr(path, txt)


patch('include/global.h', [('    /*0x90*/ u8 filler_90[0x8];\n', '''    /*0x90*/ u8 playerLookHead;   // character builder from Gangster Outbreak (see player_custom.c)
    /*0x91*/ u8 playerLookOutfit;
    /*0x92*/ u8 playerLookHair;
    /*0x93*/ u8 playerLookSkin;
    /*0x94*/ u8 playerLookHat;
    /*0x95*/ u8 playerLookTop;
    /*0x96*/ u8 playerLookBottom;
    /*0x97*/ u8 playerLookEnabled;
''')])

patch('src/field_player_avatar.c', [
    ('#include "global.h"\n', '#include "global.h"\n#include "player_custom.h"\n'),
    ('''    if (IS_FRLG)
        return GetPlayerAvatarGraphicsIdByStateIdAndGender(state, gender);
''', '''    if (IS_FRLG)
        return sPlayerAvatarGfxIds[state][gender]; // not the custom-built player look
'''),
    ('''u16 GetPlayerAvatarGraphicsIdByStateIdAndGender(u8 state, enum Gender gender)
{
''', '''u16 GetPlayerAvatarGraphicsIdByStateIdAndGender(u8 state, enum Gender gender)
{
    if (PlayerCustom_IsEnabled())
        return PlayerCustom_GetGraphicsId(state);
'''),
    ('''enum Gender GetPlayerAvatarGenderByGraphicsId(u16 gfxId)
{
''', '''enum Gender GetPlayerAvatarGenderByGraphicsId(u16 gfxId)
{
    if (PlayerCustom_IsCustomGraphicsId(gfxId))
        return PlayerCustom_GetGender();
'''),
])
txt = rd(T, 'src/field_player_avatar.c')
old = '''    u8 i;

    for (i = 0; i < ARRAY_COUNT(sPlayerAvatarGfxToStateFlag[0]); i++)
    {
        if (sPlayerAvatarGfxToStateFlag[gender][i].graphicsId == graphicsId)'''
assert txt.count(old) == 1
txt = txt.replace(old, '''    u8 i;

    if (PlayerCustom_IsCustomGraphicsId(graphicsId))
        return PlayerCustom_GetAvatarFlag(graphicsId);

    for (i = 0; i < ARRAY_COUNT(sPlayerAvatarGfxToStateFlag[0]); i++)
    {
        if (sPlayerAvatarGfxToStateFlag[gender][i].graphicsId == graphicsId)''')
old = '''    u8 flags = gPlayerAvatar.flags;

    for (i = 0;'''
assert txt.count(old) == 1
txt = txt.replace(old, '''    u8 flags = gPlayerAvatar.flags;

    if (PlayerCustom_IsEnabled())
    {
        if (flags & (PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE))
            return OBJ_EVENT_GFX_PLAYER_CUSTOM_BIKE;
        if (flags & (PLAYER_AVATAR_FLAG_SURFING | PLAYER_AVATAR_FLAG_UNDERWATER))
            return OBJ_EVENT_GFX_PLAYER_CUSTOM_SURF;
        if (flags & PLAYER_AVATAR_FLAG_ON_FOOT)
            return OBJ_EVENT_GFX_PLAYER_CUSTOM_NORMAL;
        return 0;
    }

    for (i = 0;''')
wr('src/field_player_avatar.c', txt)

patch('src/pokemon.c', [
    ('#include "global.h"\n', '#include "global.h"\n#include "player_custom.h"\n'),
    ('''enum TrainerPicID PlayerGenderToFrontTrainerPicId(enum Gender playerGender)
{
''', '''enum TrainerPicID PlayerGenderToFrontTrainerPicId(enum Gender playerGender)
{
    if (PlayerCustom_UsesCustomPic(playerGender))
        return TRAINER_PIC_PLAYER_CUSTOM;
'''),
])
patch('src/trainer.c', [
    ('#include "global.h"\n', '#include "global.h"\n#include "player_custom.h"\n'),
    ('''enum TrainerPicID GetPlayerTrainerPic(enum Gender gender, enum GameVersion version)
{
''', '''enum TrainerPicID GetPlayerTrainerPic(enum Gender gender, enum GameVersion version)
{
    if (version == GAME_VERSION && PlayerCustom_UsesCustomPic(gender))
        return TRAINER_PIC_PLAYER_CUSTOM;

'''),
])

txt = rd(T, 'src/trainer_card.c')
txt = txt.replace('#include "global.h"\n', '#include "global.h"\n#include "player_custom.h"\n', 1)
m = re.search(r'\n    else\n    \{\n        CreateTrainerCardTrainerPicSprite\(FacilityClassToPicIndex\(sTrainerPicFacilityClass', txt)
assert m
txt = txt[:m.start()] + '''
    else if (!sData->isLink && PlayerCustom_UsesCustomPic(sData->trainerCard.gender))
    {
        CreateTrainerCardTrainerPicSprite(TRAINER_PIC_PLAYER_CUSTOM,
                    TRUE,
                    sTrainerPicOffset[sData->isHoenn][sData->trainerCard.gender][0],
                    sTrainerPicOffset[sData->isHoenn][sData->trainerCard.gender][1],
                    8,
                    WIN_TRAINER_PIC);
    }''' + txt[m.start():]
wr('src/trainer_card.c', txt)

# ------------------------------------------------------------------ graphics files
src_files = ['src/data/object_events/object_event_graphics.h', 'src/data/graphics/trainers.h', 'src/data/player_custom_parts.h']
missing = set()
for f in src_files:
    for p in re.findall(r'"(graphics/[^"]+)"', rd(T, f)):
        base = re.sub(r'\.(4bpp|8bpp|gbapal|smol|smolTM|lz|1bpp)(\..*)?$', '', p)
        for ext in ('', '.png', '.pal'):
            cand = base if ext == '' else re.sub(r'\.(png|pal)$', '', base) + ext
            if os.path.exists(os.path.join(G, cand)) and not os.path.exists(os.path.join(T, cand)):
                missing.add(cand)
for p in sorted(missing):
    os.makedirs(os.path.dirname(os.path.join(T, p)), exist_ok=True)
    shutil.copy(os.path.join(G, p), os.path.join(T, p))
print('graphics files copied:', len(missing))
