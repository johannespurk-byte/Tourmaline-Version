#!/usr/bin/env python3
"""Tourmaline: build the German dialogue from dev_scripts/tourmaline/dialogue_de/*.txt.

Each line there is   Label = German text
with \\p for a new text box and, rarely, \\n to force a line break; the script wraps the text to
the width of the message box itself (\\n for the first break in a box, \\l after that). Every
translated label gets "tm_de <index>" right after its definition in the English script files,
and data/text_de/dialogue_de.inc gets the German texts. Lines starting with # are comments.

  python3 dev_scripts/tourmaline/make_german_dialogue.py          build
  python3 dev_scripts/tourmaline/make_german_dialogue.py dump F.. print "Label = English" for files
Run from the repository root.
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from desc_common import CHARCODE, text_width as _tw
from speakers import mark_english, mark_german
text_width = lambda s: _tw(s, "normal")

SCRIPT_FILES = sorted(glob.glob('data/maps/*/scripts.inc') + glob.glob('data/scripts/*.inc') + glob.glob('data/text/*.inc')) + ['data/event_scripts.s']
OUT = 'data/text_de/dialogue_de.inc'
WIDTH = 208   # pixels of a message box line
# rough widths of placeholders
PLACEHOLDER_W = {'PLAYER': 42, 'RIVAL': 42, 'STR_VAR_1': 60, 'STR_VAR_2': 60, 'STR_VAR_3': 60,
                 'KUN': 0, 'VERSION': 48, 'AQUA': 30, 'MAGMA': 36, 'ARCHIE': 36, 'MAXIE': 30,
                 'KYOGRE': 36, 'GROUDON': 42, 'EVIL_TEAM': 36, 'EVIL_LEADER': 36, 'EVIL_LEGENDARY': 42}
LABEL_RE = re.compile(r'^([A-Za-z_][A-Za-z0-9_]*)::?\s*$')


def flatten(lines):
    s = ''.join(lines)
    s = s.replace('\\n', ' ').replace('\\l', ' ')
    s = re.sub(r' +', ' ', s)
    if s.endswith('$'):
        s = s[:-1]
    return s


def english_texts(path):
    """label -> English text of the .string block right after it"""
    out = {}
    lines = open(path, encoding='utf-8').read().split('\n')
    for i, line in enumerate(lines):
        m = LABEL_RE.match(line)
        if not m:
            continue
        j = i + 1
        while j < len(lines) and lines[j].strip().startswith('tm_de '):
            j += 1
        parts = []
        while j < len(lines):
            sm = re.match(r'^\s*\.string\s+"(.*)"\s*$', lines[j])
            if not sm:
                break
            parts.append(sm.group(1))
            j += 1
        if parts:
            out[m.group(1)] = flatten(parts)
    return out


def token_width(tok):
    tok = re.sub(r'\{TM_NAME\}[^:]*: ?', '', tok)   # shown in the name box
    w = 0
    for part in re.split(r'(\{[^}]*\})', tok):
        if part.startswith('{'):
            w += PLACEHOLDER_W.get(part[1:-1].split(' ')[0], 0)
        else:
            w += text_width(part)
    return w


def check_chars(label, text):
    plain = re.sub(r'\{[^}]*\}', '', text).replace('\\p', '').replace('\\n', '')
    bad = sorted(set(c for c in plain if c not in CHARCODE and c != ' '))
    if bad:
        sys.exit('%s: characters the game cannot show: %r' % (label, bad))


CALL_WIDTH = 191   # beside the ringing PokéNav
_calls = None


def is_call(label):
    global _calls
    if _calls is None:
        _calls = set()
        for path in SCRIPT_FILES:
            s = open(path, encoding='utf-8').read()
            _calls.update(re.findall(r'^\s*pokenavcall\s+(\w+)', s, re.M))
            if path.endswith('text/match_call.inc'):
                _calls.update(re.findall(r'^(\w+)::?\s*$', s, re.M))
    return label in _calls or label.startswith('MatchCall_')


def wrap(label, text):
    """German text with \\p (and maybe \\n) -> list of .string lines"""
    check_chars(label, text)
    width = CALL_WIDTH if is_call(label) else WIDTH
    boxes = [b.strip() for b in text.split('\\p')]
    out = []
    for bi, box in enumerate(boxes):
        lines = []
        for forced in box.split('\\n'):
            cur = ''
            for word in forced.split():
                nxt = (cur + ' ' + word) if cur else word
                if token_width(nxt + ' ') - token_width(' ') <= width or not cur:
                    cur = nxt
                else:
                    lines.append(cur)
                    cur = word
            lines.append(cur)
        for li, line in enumerate(lines):
            last_line = li == len(lines) - 1
            if not last_line:
                end = '\\n' if li == 0 else '\\l'
            elif bi < len(boxes) - 1:
                end = '\\p'
            else:
                end = '$'
            out.append(line + end)
    return out


def read_translations():
    tr = {}
    for p in sorted(glob.glob(os.path.join(HERE, 'dialogue_de', '*.txt'))):
        for n, line in enumerate(open(p, encoding='utf-8'), 1):
            line = line.rstrip('\n')
            if not line.strip() or line.startswith('#'):
                continue
            if ' = ' not in line:
                sys.exit('%s:%d: no " = "' % (p, n))
            label, text = line.split(' = ', 1)
            tr[label.strip()] = text.strip()
    return tr


def build():
    tr = read_translations()
    labels = sorted(tr)
    index = {l: i for i, l in enumerate(labels)}
    defined = set()
    for path in SCRIPT_FILES:
        s = open(path, encoding='utf-8').read()
        lines = [l for l in s.split('\n') if not l.strip().startswith('tm_de ')]
        mark_english(lines, LABEL_RE)
        out = []
        for line in lines:
            out.append(line)
            m = LABEL_RE.match(line)
            if m and m.group(1) in tr:
                out.append('\ttm_de %d' % index[m.group(1)])
                defined.add(m.group(1))
        new = '\n'.join(out)
        if new != s:
            open(path, 'w', encoding='utf-8').write(new)
    missing = sorted(set(tr) - defined)
    if missing:
        sys.exit('labels not found: ' + ', '.join(missing[:20]))
    body = ['@ Tourmaline: German dialogue, made by dev_scripts/tourmaline/make_german_dialogue.py', '',
            '\t.align 2', 'gTourmalineDialogueDeCount::', '\t.4byte %d' % len(labels), 'gTourmalineDialogueDe::']
    body += ['\t.4byte %s_DE' % l for l in labels] or ['\t.4byte 0']
    body.append('')
    for label in labels:
        body.append('%s_DE:' % label)
        body += ['\t.string "%s"' % l for l in wrap(label, mark_german(tr[label]))]
        body.append('')
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    open(OUT, 'w', encoding='utf-8').write('\n'.join(body))
    print('German texts:', len(tr))


if len(sys.argv) > 1 and sys.argv[1] == 'dump':
    done = read_translations()
    seen = set()
    for path in sys.argv[2:]:
        for label, text in english_texts(path).items():
            if label not in done and text not in seen:
                print('%s = %s' % (label, text))
            seen.add(text)
else:
    build()
