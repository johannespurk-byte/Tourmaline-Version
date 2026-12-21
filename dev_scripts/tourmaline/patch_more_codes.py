#!/usr/bin/env python3
"""Tourmaline: room for 1280 secret codes and 1024 raids (was 1024 and 512).

The new bits come after the old ones at the end of SaveBlock1, so existing save files keep
their redeemed codes and won raids. Run from the repository root.
"""
import re
import sys

def sub(path, old, new):
    s = open(path, encoding='utf-8').read()
    if s.count(old) != 1:
        sys.exit('%s: %r found %d times' % (path, old[:60], s.count(old)))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))

g = open('include/global.h', encoding='utf-8').read()
g = re.sub(r'#define TOURMALINE_MAX_SECRET_CODES \d+', '#define TOURMALINE_MAX_SECRET_CODES 1280', g)
g = re.sub(r'#define TOURMALINE_MAX_RAIDS        \d+', '#define TOURMALINE_MAX_RAIDS        1024', g)
g = g.replace('''// Tourmaline: how many secret codes and raids the save has room for (one bit each)
''', '''// Tourmaline: how many secret codes and raids the save has room for (one bit each). The first
// 1024 codes and 512 raids are in the first arrays, the rest after them, where older saves
// had nothing.
#define TOURMALINE_FIRST_SECRET_CODES 1024
#define TOURMALINE_FIRST_RAIDS        512
''')
g = g.replace('''    u8 tourmalineCodeBits[TOURMALINE_MAX_SECRET_CODES / 8];
    u8 tourmalineRaidBits[TOURMALINE_MAX_RAIDS / 8];
''', '''    u8 tourmalineCodeBits[TOURMALINE_FIRST_SECRET_CODES / 8];
    u8 tourmalineRaidBits[TOURMALINE_FIRST_RAIDS / 8];
    u8 tourmalineCodeBits2[(TOURMALINE_MAX_SECRET_CODES - TOURMALINE_FIRST_SECRET_CODES) / 8];
    u8 tourmalineRaidBits2[(TOURMALINE_MAX_RAIDS - TOURMALINE_FIRST_RAIDS) / 8];
''')
assert 'tourmalineRaidBits2' in g and 'TOURMALINE_FIRST_RAIDS        512' in g
open('include/global.h', 'w', encoding='utf-8').write(g)

sub('src/tourmaline_secret_codes.c',
    '    return (gSaveBlock1Ptr->tourmalineCodeBits[id / 8] >> (id % 8)) & 1;',
    '''    if (id >= TOURMALINE_FIRST_SECRET_CODES)
    {
        id -= TOURMALINE_FIRST_SECRET_CODES;
        return (gSaveBlock1Ptr->tourmalineCodeBits2[id / 8] >> (id % 8)) & 1;
    }
    return (gSaveBlock1Ptr->tourmalineCodeBits[id / 8] >> (id % 8)) & 1;''')
sub('src/tourmaline_secret_codes.c',
    '    gSaveBlock1Ptr->tourmalineCodeBits[id / 8] |= 1 << (id % 8);',
    '''    if (id >= TOURMALINE_FIRST_SECRET_CODES)
    {
        id -= TOURMALINE_FIRST_SECRET_CODES;
        gSaveBlock1Ptr->tourmalineCodeBits2[id / 8] |= 1 << (id % 8);
        return;
    }
    gSaveBlock1Ptr->tourmalineCodeBits[id / 8] |= 1 << (id % 8);''')
sub('src/tourmaline_raid.c',
    '    return (gSaveBlock1Ptr->tourmalineRaidBits[id / 8] >> (id % 8)) & 1;',
    '''    if (id >= TOURMALINE_FIRST_RAIDS)
    {
        id -= TOURMALINE_FIRST_RAIDS;
        return (gSaveBlock1Ptr->tourmalineRaidBits2[id / 8] >> (id % 8)) & 1;
    }
    return (gSaveBlock1Ptr->tourmalineRaidBits[id / 8] >> (id % 8)) & 1;''')
sub('src/tourmaline_raid.c',
    '    gSaveBlock1Ptr->tourmalineRaidBits[id / 8] |= 1 << (id % 8);',
    '''    if (id >= TOURMALINE_FIRST_RAIDS)
    {
        id -= TOURMALINE_FIRST_RAIDS;
        gSaveBlock1Ptr->tourmalineRaidBits2[id / 8] |= 1 << (id % 8);
        return;
    }
    gSaveBlock1Ptr->tourmalineRaidBits[id / 8] |= 1 << (id % 8);''')
print('ok')
