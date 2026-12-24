"""Tourmaline: registers the sounds of make_sfx.py (songs.h, song table, samples, voice group).
Also moves the bard's PH_* numbers behind the totem theme again (they pointed one song too early)."""
import re, sys
sys.path.insert(0, 'dev_scripts/tourmaline/fx')
from make_sfx import NAMES
def edit(p, f):
    s = open(p).read(); n = f(s); assert n != s, p; open(p, 'w').write(n)
def songs(s):
    a = s.index('#define PH_TRAP_BLEND')
    tail = re.sub(r'^(#define PH_\w+\s+)(\d+)$', lambda m: m[1] + str(int(m[2]) + 1), s[a:], flags=re.M)
    last = int(re.search(r'PH_NURSE_SOLO\s+(\d+)', tail)[1])
    add = '\n// Tourmaline: long sound effects (dev_scripts/tourmaline/fx/make_sfx.py)\n' + ''.join('#define %-27s %d\n' % ('SE_TM_' + n.upper(), last + 1 + i) for i, n in enumerate(NAMES))
    l = re.search(r'^#define PH_NURSE_SOLO.*\n', tail, re.M)
    return s[:a] + tail[:l.end()] + add + tail[l.end():]
edit('include/constants/songs.h', songs)
k = '\tsong ph_nurse_solo, MUSIC_PLAYER_SE2, 2\n'
edit('sound/song_table.inc', lambda s: s.replace(k, k + ''.join('\tsong se_tm_%s, MUSIC_PLAYER_SE1, 1\n' % n for n in NAMES)))
edit('sound/direct_sound_data.inc', lambda s: ''.join('\t.align 2\nDirectSoundWaveData_tm_fx_%s::\n\t.if TESTING == FALSE\n\t.incbin "sound/direct_sound_samples/tm_fx_%s.bin"\n\t.endif\n\n' % (n, n) for n in NAMES) + s)
edit('sound/voice_groups.inc', lambda s: s.rstrip('\n') + '\n.include "sound/voicegroups/tourmaline_fx.inc"\n')
