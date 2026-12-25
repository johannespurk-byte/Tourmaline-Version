"""Shared helpers for the German descriptions: parse game texts, measure text in pixels."""
import os
import re

CHARCODE = {}
for line in open('charmap.txt', encoding='utf-8'):
    m = re.match(r"^'(.)'\s*=\s*([0-9A-Fa-f]{2})\s*$", line.rstrip())
    if m and m.group(1) not in CHARCODE:
        CHARCODE[m.group(1)] = int(m.group(2), 16)
CHARCODE[' '] = 0

_src = open('src/fonts.c', encoding='utf-8').read()
def _widths(name):
    m = re.search(r'gFont' + name + r'LatinGlyphWidths\[\]\s*=\s*\{(.*?)\};', _src, re.S)
    return [int(x) for x in re.findall(r'\d+', re.sub(r'//[^\n]*', '', m.group(1)))]


FONT_WIDTHS = {'normal': _widths('Normal'), 'narrow': _widths('Narrow'), 'narrower': _widths('Narrower')}
WIDTHS = FONT_WIDTHS['normal']

SPECIES_FILES = sorted('src/data/pokemon/species_info/' + f for f in os.listdir('src/data/pokemon/species_info')
                       if f.startswith('gen_'))
KINDS = {
    'move': (['src/data/moves_info.h'], 'MOVE_'),
    'item': (['src/data/items.h'], 'ITEM_'),
    'ability': (['src/data/abilities.h'], 'ABILITY_'),
    'species': (SPECIES_FILES, 'SPECIES_'),
}


def text_width(s, font='normal'):
    widths = FONT_WIDTHS[font]
    w = 0
    for ch in s:
        code = CHARCODE.get(ch)
        w += widths[code] if code is not None and code < len(widths) else 6
    return w


def c_unescape(parts):
    s = ''.join(parts)
    return s.replace('\\n', '\n').replace('\\"', '"').replace('\\\\', '\\')


def game_descs(path, prefix):
    """(constant, description) for each entry; the description with real newlines."""
    text = open(path, encoding='utf-8').read()
    out, seen = [], set()
    heads = list(re.finditer(r'\[(' + prefix + r'\w+)\]\s*=\s*\{', text))
    for i, m in enumerate(heads):
        end = heads[i + 1].start() if i + 1 < len(heads) else len(text)
        body = text[m.end():end]
        f = re.search(r'\.description\s*=\s*COMPOUND_STRING\(((?:\s*"(?:[^"\\]|\\.)*")+)\s*\)', body)
        if not f: # the text depends on the configuration (#if) or has a macro inside
            f = re.search(r'\.description\s*=\s*COMPOUND_STRING\((.*?)(?=\n\s*\.\w+\s*=)', body, re.S)
        if f and m.group(1) not in seen:
            seen.add(m.group(1))
            out.append((m.group(1), c_unescape(re.findall(r'"((?:[^"\\]|\\.)*)"', f.group(1)))))
    return out
