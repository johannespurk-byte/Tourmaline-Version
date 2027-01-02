"""Tourmaline: writes maps, scripts and the German texts of CORALIA ISLE (used by make_maps.py and routes.py)"""
import json
import os
import re
import struct
import textwrap

M = 'data/maps/'
ROOM, HALL, KITCHEN, PARENTS = 'CoraliaIsle_Home_Room', 'CoraliaIsle_Home_Hall', 'CoraliaIsle_Home_Kitchen', 'CoraliaIsle_Home_ParentsRoom'
ISLE, H1, H2, H3 = 'CoraliaIsle', 'CoraliaIsle_House1', 'CoraliaIsle_House2', 'CoraliaIsle_House3'
IDS = {ISLE: 'MAP_CORALIA_ISLE', ROOM: 'MAP_CORALIA_ISLE_HOME_ROOM', HALL: 'MAP_CORALIA_ISLE_HOME_HALL', KITCHEN: 'MAP_CORALIA_ISLE_HOME_KITCHEN',
       PARENTS: 'MAP_CORALIA_ISLE_HOME_PARENTS_ROOM', H1: 'MAP_CORALIA_ISLE_HOUSE1', H2: 'MAP_CORALIA_ISLE_HOUSE2', H3: 'MAP_CORALIA_ISLE_HOUSE3'}
MUSIC = 'MUS_TM_CORALIA'
HOME_MUSIC = 'MUS_TM_CORALIA_HOME'


def hoenn_people():
    # the FireRed people are not in this game: someone with their graphics would crash it
    text = open('src/data/object_events/object_event_graphics_info_pointers.h', encoding='utf-8').read()
    text = re.sub(r'(?s)#if IS_FRLG.*?#endif // IS_FRLG', '', text)
    return set(re.findall(r'\[OBJ_EVENT_GFX_(\w+)\]', text))


HOENN_PEOPLE = hoenn_people()


def obj(gfx, x, y, move, script, flag='0', local=None, rx=0, ry=0, item='0', z=3):
    assert '(' in gfx or gfx in HOENN_PEOPLE or gfx.startswith('VAR_'), 'no graphics for %s' % gfx
    o = {'local_id': local} if local else {}
    o.update(graphics_id=gfx if '(' in gfx else 'OBJ_EVENT_GFX_' + gfx, x=x, y=y, elevation=z, movement_type='MOVEMENT_TYPE_' + move, movement_range_x=rx,
             movement_range_y=ry, trainer_type='TRAINER_TYPE_NONE', trainer_sight_or_berry_tree_id=item, script=script, flag=flag)
    return o


def ball(x, y, item, flag):
    return obj('ITEM_BALL', x, y, 'FACE_DOWN', 'Common_EventScript_FindItem', flag, item=item)


def warp(x, y, dest, n):
    return dict(x=x, y=y, elevation=0, dest_map=IDS[dest], dest_warp_id=str(n))


def sign(x, y, script, z=0):
    return dict(type='sign', x=x, y=y, elevation=z, player_facing_dir='BG_EVENT_PLAYER_FACING_ANY', script=script)


def hidden(x, y, item, flag):
    return dict(type='hidden_item', x=x, y=y, elevation=3, item=item, flag=flag)


def write_map(name, layout, warps, objects=(), signs=(), outdoor=False, music=HOME_MUSIC, section='MAPSEC_CORALIA_ISLE', kind='TOWN', connections=None, coords=(), weather='SUNNY'):
    d = dict(id=IDS[name], name=name, layout=layout, music=music, region='REGION_HOENN', region_map_section=section, requires_flash=False,
             weather='WEATHER_' + weather if outdoor else 'WEATHER_NONE', map_type='MAP_TYPE_' + kind if outdoor else 'MAP_TYPE_INDOOR', allow_cycling=outdoor,
             allow_escaping=False, allow_running=True, show_map_name=outdoor, battle_scene='MAP_BATTLE_SCENE_NORMAL', connections=connections,
             object_events=list(objects), warp_events=list(warps), coord_events=list(coords), bg_events=list(signs))
    os.makedirs(M + name, exist_ok=True)
    open(M + name + '/map.json', 'w').write(json.dumps(d, indent=2) + '\n')


DE = []


def write_scripts(name, code, texts):
    out = code.strip('\n').replace('@@', name) + '\n'
    for label, en, de in texts:
        label = name + '_Text_' + label
        out += '\n%s:\n' % label
        boxes = en.split('\\p')
        for i, b in enumerate(boxes):
            lines = textwrap.wrap(b, 35)
            for j, l in enumerate(lines):
                end = ('$' if i == len(boxes) - 1 else '\\p') if j == len(lines) - 1 else '\\n' if j == 0 else '\\l'
                out += '\t.string "%s%s"\n' % (l, end)
        DE.append('%s = %s' % (label, de))
    open(M + name + '/scripts.inc', 'w', encoding='utf-8').write(out)
