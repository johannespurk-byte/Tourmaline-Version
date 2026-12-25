#!/usr/bin/env python3
"""Tourmaline: fits the German descriptions (src/tourmaline_descs_de.c) into their windows again after a change of the fonts.
Only texts with a line that has become too wide are wrapped anew, if need be in a narrower font. Run from the root of the repository."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from desc_common import text_width as plain_width

P = 'src/tourmaline_descs_de.c'
SPACE = {'MOVE': (2, 144), 'ITEM': (3, 109), 'ABILITY': (1, 144), 'SPECIES': (4, 222)}   # as in make_german_descs.py
FONTS = ['normal', 'narrow', 'narrower']
CODE = {'normal': '', 'narrow': '{FONT_NARROW}', 'narrower': '{FONT_NARROWER}'}


SPACE_THIN = '{ZWS}'   # two pixels wide in the narrowest font


def text_width(s, font):
    return plain_width(s.replace(SPACE_THIN, ''), font) + 2 * s.count(SPACE_THIN)


def wrap(words, font, width, space=' '):
    lines, cur = [], ''
    for w in words:
        nxt = (cur + space + w) if cur else w
        if text_width(nxt, font) <= width + 1 or not cur:   # the last column of a letter is empty
            cur = nxt
        else:
            lines.append(cur)
            cur = w
    return lines + [cur]


def fits(lines, font, n, width):
    return len(lines) <= n and all(text_width(l, font) <= width + 1 for l in lines)


count, bad = 0, []


def fit(m):
    global count
    kind, pieces = m.group(2), re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(3))
    text = ''.join(pieces)
    n, width = SPACE[kind]
    font = next((f for f in FONTS[1:] if text.startswith(CODE[f])), 'normal')
    body = text[len(CODE[font]):]
    if SPACE_THIN not in body and '{' in body:
        return m.group(0)
    lines = body.split('\\n')
    n = max(n, len(lines))
    if fits(lines, font, n, width):
        return m.group(0)
    for f, space in [(f, ' ') for f in FONTS[FONTS.index(font):]] + [('narrower', SPACE_THIN)]:
        new = wrap(body.replace('\\n', ' ').replace(SPACE_THIN, ' ').split(), f, width, space)
        if fits(new, f, n, width):
            count += 1
            new[0] = CODE[f] + new[0]
            return m.group(1) + ''.join('\n        "%s%s"' % (l, '\\n' if k < len(new) - 1 else '') for k, l in enumerate(new)) + m.group(4)
    bad.append((m.group(1).split(']')[0].strip(), max(text_width(l, font) for l in lines), width, body))
    return m.group(0)


s = open(P, encoding='utf-8').read()
new = re.sub(r'(\[(MOVE|ITEM|ABILITY|SPECIES)_\w+\]\s*=\s*COMPOUND_STRING\()((?:\s*"(?:[^"\\]|\\.)*")+)(\s*\))', fit, s)
# the one line for abilities is cut off in the summary anyway where it is too long: only counted
print(len(re.findall(r'\[(?:MOVE|ITEM|ABILITY|SPECIES)_\w+\]', s)), 'texts,', count, 'fitted,', len(bad), 'too long')
for b in bad:
    if not b[0].startswith('[ABILITY'):
        print(*b)
open(P, 'w', encoding='utf-8').write(new)
