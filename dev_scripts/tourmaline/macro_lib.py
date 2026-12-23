"""Tourmaline: read and patch species data that sits in a shared #define
(e.g. VIVILLON_MISC_INFO used by all 20 Vivillon patterns)."""
import re

STAT_FIELDS = ['baseHP', 'baseAttack', 'baseDefense', 'baseSpeed', 'baseSpAttack', 'baseSpDefense']


def macro_span(text, name):
    m = re.search(r'^#define %s\(' % re.escape(name), text, re.M)
    if not m:
        raise KeyError(name)
    end = m.start()
    while True:
        nl = text.index('\n', end)
        if not text[end:nl].rstrip().endswith('\\'):
            return m.start(), nl
        end = nl + 1


def read_macro(text, name):
    a, b = macro_span(text, name)
    body = text[a:b]
    stats = []
    for f in STAT_FIELDS:
        m = re.search(r'\.%s\s*=\s*(\d+)' % f, body)
        stats.append(int(m.group(1)) if m else None)
    m = re.search(r'\.abilities\s*=\s*\{([^}]*)\}', body)
    abil = [x.strip() for x in m.group(1).split(',') if x.strip()] if m else []
    m = re.search(r'\.types\s*=\s*MON_TYPES\(([^)]*)\)', body)
    types = [x.strip() for x in m.group(1).split(',')] if m else []
    return stats, types, abil


def patch_macro(text, name, stats=None, abil=None):
    a, b = macro_span(text, name)
    body = text[a:b]
    if stats:
        for f, v in zip(STAT_FIELDS, stats):
            body, n = re.subn(r'(\.%s\s*=\s*)\d+' % f, lambda m: m.group(1) + str(v), body)
            if n != 1:
                raise ValueError('%s: %s found %d times' % (name, f, n))
    if abil:
        body, n = re.subn(r'\.abilities\s*=\s*\{[^}]*\}',
                          '.abilities = { %s }' % ', '.join('ABILITY_' + x for x in abil), body)
        if n != 1:
            raise ValueError('%s: abilities found %d times' % (name, n))
    return text[:a] + body + text[b:]
