# Tourmaline intro music, second version (run from repo root):
# - the story theme (mus_intro) gets a more epic arrangement: Calyrex's theme on the horn,
#   the choir through Eternatus' rise and the battle, heavier drums
# - a new short, cheerful theme for the intro that plays once a save file exists (mus_tm_intro_cute)
# All melodies are original.
import re

MM = 'dev_scripts/tourmaline/make_music.py'


def sub(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    n = s.count(old)
    if n != count:
        raise SystemExit('%s: expected %d match(es), found %d for:\n%s' % (path, count, n, old[:200]))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))


EPIC = '''
    # ---------------------------------------------------------------- Tourmaline v2: a more epic arrangement
    # Calyrex's theme on the horn: the King of Bountiful Harvest in the golden age (bars 9-12) ...
    hrn.cc(bt(9), 7, 88)
    calyrex = ['F4:3 A4:1 C5:2 A4:2', 'Bb4:3 A4:1 G4:2 C5:2', 'A4:3 F4:1 D4:2 F4:2', 'G4:2 Bb4:2 A4:2 E4:2']
    for i, m in enumerate(calyrex):
        hrn.line(bt(9 + i), m, E, 84 + i * 4, gate=0.96)
    hrn.cc(bt(15), 7, 96)
    # ... and again when he gives the heroes the crystal's power (bars 37-38)
    hrn.cc(bt(37), 7, 104)
    hrn.line(bt(37), calyrex[0], E, 108, gate=0.96)
    hrn.line(bt(38), calyrex[1], E, 114, gate=0.96)
    # the choir sings while Eternatus rises (bars 15-18)
    bel.program(bt(15), 'choir')
    bel.cc(bt(15), 7, 92)
    for b, line in ((15, 'F4:8'), (16, 'F4:4 E4:4'), (17, 'F4:8'), (18, 'F4:4 E4:4')):
        bel.line(bt(b), line, E, 84 + (b - 15) * 8, gate=0.97)
    # ... and through the whole battle, one chord tone per half bar
    bel.program(bt(25), 'choir')
    bel.cc(bt(25), 7, 104)
    for b in range(25, 35):
        for h in range(2):
            c = H[b][h]
            bel.note(bt(b, h * 2), chord_tones(c, midi_note('D4'), 1)[0], 2 * TPQ - 2, 92 + (b >= 31) * 12)
    bel.note(bt(35), midi_note('Eb4'), BAR - 4, 118)
    # heavier drums: tom fills into every second bar of the battle
    for b in (28, 32):
        for k, n in enumerate(TOMS):
            drm.note(bt(b, 3) + k * 4, n, 4, 96 + k * 4)
    for b in (25, 26):
        for beat in (1, 2, 3):
            drm.note(bt(b, beat), KICK, E, 96)
            drm.note(bt(b, beat + 0.5), ORCH_SNARE, S, 80)
    # the strings swell into the final strike
    strh.ramp(bt(40), bt(41, 1), 96, 127, steps=8)
'''

sub(MM, '''    tempo = [tempo_ev(0, 120), timesig_ev(0, 4, 2)]
    write_midi('sound/songs/midi/mus_intro.mid', tracks, tempo)''',
    EPIC + '''
    tempo = [tempo_ev(0, 120), timesig_ev(0, 4, 2)]
    write_midi('sound/songs/midi/mus_intro.mid', tracks, tempo)''')

CUTE = '''

# ================================================================== SHORT INTRO
# The intro once a save file exists: no text, cute Pokémon gather around the TOURMALINE.
# 120 BPM like the story intro, so one bar = 120 frames in src/tourmaline_intro.c:
#   bar 1  the crystal floats down            bars 2-5  Pichu, Togepi, Eevee and Swablu arrive
#   bars 6-8  everyone hops to the music       bar 9     the crystal shines, fade to the title screen
def compose_cute():
    BAR, E, S = 96, 12, 6
    gl = Track(0, 'glock', 100, 64, 'melody')
    pz = Track(1, 'pizz', 84, 44, 'pizzicato')
    hp = Track(2, 'harp', 78, 84, 'harp')
    bs = Track(3, 'fretless', 96, 64, 'bass')
    fl = Track(4, 'flute', 80, 70, 'flute')
    xy = Track(5, 'xylo', 92, 56, 'hops')
    sq = Track(6, 'sq2', 34, 80, 'sparkles')
    dr = Track(7, 'drums', 70, 64, 'drums')
    tracks = [gl, pz, hp, bs, fl, xy, sq, dr]

    def bt(b, beat=0.0):
        return int((b - 1) * BAR + beat * TPQ)
    H = {1: ('C', 'C'), 2: ('C', 'G'), 3: ('Am', 'F'), 4: ('G', 'G'), 5: ('C', 'C'),
         6: ('F', 'G'), 7: ('Em', 'Am'), 8: ('F', 'G'), 9: ('C', 'C')}
    for c in set(sum(H.values(), ())):
        ensure_chord(c)

    # bar 1: the crystal floats down - sparkles and a glockenspiel glissando
    for k, n in enumerate(['C6', 'E6', 'G6', 'C7', 'E7', 'G7']):
        sq.note(bt(1) + k * 8, midi_note(n), 8, 60 + k * 4)
    for k, n in enumerate(['G6', 'E6', 'D6', 'C6', 'G5', 'E5', 'D5', 'C5']):
        gl.note(bt(1, 2) + k * S, midi_note(n), S, 70 + k * 3)

    melody = {2: 'G5:1 E5:1 G5:1 C6:1 B5:2 G5:2', 3: 'A5:1 C6:1 E6:2 F5:1 A5:1 C6:2',
              4: 'D6:2 B5:1 G5:1 A5:1 B5:1 D6:2', 5: 'C6:2 E6:2 D6:1 C6:1 G5:2',
              6: 'A5:1 F5:1 A5:1 C6:1 B5:1 D6:1 G5:2', 7: 'E5:1 G5:1 B5:2 C6:1 E6:1 A5:2',
              8: 'F5:1 A5:1 C6:1 F6:1 D6:1 B5:1 G5:1 B5:1', 9: 'C6:4 r:4'}
    for b, m in melody.items():
        gl.line(bt(b), m, E, 96 + (b >= 6) * 10, gate=0.85)
    for k, n in enumerate(['C6', 'E6', 'G6', 'C7']):
        gl.note(bt(9, 2) + k * S, midi_note(n), S, 90 + k * 6)
    gl.note(bt(9, 3), midi_note('E7'), 2 * TPQ, 110)

    for b in range(2, 10):
        for h in range(2):
            c = H[b][h]
            r = tone(CHORDS[c][0], midi_note('C3'))
            fifth = chord_tones(c, r + 1, 2)[1] if b < 9 else r
            bs.note(bt(b, h * 2), r, TPQ - 4, 96)
            bs.note(bt(b, h * 2 + 1), fifth if h == 0 else r + 12, TPQ - 6, 80)
            if b < 9:
                for k, n in enumerate(chord_tones(c, midi_note('E4'), 3)):
                    pz.note(bt(b, h * 2 + 1), n, E, 76 - k * 4)
    pz.note(bt(9), midi_note('C4'), TPQ, 90)
    pz.note(bt(9), midi_note('G4'), TPQ, 86)

    def arp(b, vel):
        for h in range(2):
            c = H[b][h]
            r = tone(CHORDS[c][0], midi_note('C4'))
            ns = [r] + chord_tones(c, r, 3)
            for k in range(4):
                hp.note(bt(b, h * 2) + k * E, ns[k], E + 6, vel - k * 3)
    for b in range(5, 9):
        arp(b, 74)
    hp.note(bt(9), midi_note('C4'), 4 * TPQ, 84)
    hp.note(bt(9), midi_note('E5'), 4 * TPQ, 80)

    for b, m in ((6, 'C5:4 D5:4'), (7, 'B4:4 C5:4'), (8, 'A4:4 B4:4'), (9, 'C5:8')):
        fl.line(bt(b), m, E, 84, gate=0.95)

    # every hop of the Pokémon is a xylophone note
    for b in range(2, 6):
        for beat in range(4):
            c = H[b][beat // 2]
            ns = chord_tones(c, midi_note('C5'), 3)
            xy.note(bt(b, beat), ns[beat % 3] + 12, E, 90)
    for b in (6, 7, 8):
        for beat in range(4):
            c = H[b][beat // 2]
            xy.note(bt(b, beat + 0.5), chord_tones(c, midi_note('G5'), 1)[0], S, 64)

    for b in range(2, 9):
        for beat in range(4):
            dr.note(bt(b, beat), 36 if beat % 2 == 0 else 39, E, 78 if beat % 2 == 0 else 64)
            if b >= 5:
                dr.note(bt(b, beat + 0.5), 54, S, 52)
    for k in range(8):
        dr.note(bt(8, 2) + k * S, 54, S, 50 + k * 6)
    dr.note(bt(9), 57, 4 * TPQ, 84)
    dr.note(bt(9), 36, E, 84)
    for t in (bt(9, 1), bt(9, 3)):
        sq.note(t, midi_note('C7'), E, 64)

    tempo = [tempo_ev(0, 120), timesig_ev(0, 4, 2)]
    write_midi('sound/songs/midi/mus_tm_intro_cute.mid', tracks, tempo)
'''

sub(MM, '''

# ================================================================== PROFESSOR''', CUTE + '''

# ================================================================== PROFESSOR''')
sub(MM, '''    compose_intro()
    compose_prof()''', '''    compose_intro()
    compose_cute()
    compose_prof()''')
sub(MM, '''  sound/songs/midi/mus_intro.mid        intro theme: the story of Eternatus, Zacian and Zamazenta''',
    '''  sound/songs/midi/mus_intro.mid        intro theme: the story of Eternatus, Calyrex, Zacian and Zamazenta
  sound/songs/midi/mus_tm_intro_cute.mid  the short intro once a save file exists''')

# ---------------------------------------------------------------- register the new song
text = open('include/constants/songs.h', encoding='utf-8').read()
assert 'MUS_TM_INTRO_CUTE' not in text
text = text.replace('#define MUS_TM_ENC_LILLIE           643 // Tourmaline: encounter theme, Lillie\n',
                    '#define MUS_TM_ENC_LILLIE           643 // Tourmaline: encounter theme, Lillie\n'
                    '#define MUS_TM_INTRO_CUTE           644 // Tourmaline: the short intro once a save file exists\n')
text = re.sub(r'#define END_MUS(\s+)643', r'#define END_MUS\g<1>644', text)
text = re.sub(r'(#define PH_\w+\s+)(\d+)', lambda m: m.group(1) + str(int(m.group(2)) + 1), text)
open('include/constants/songs.h', 'w', encoding='utf-8').write(text)
sub('sound/song_table.inc', '\tsong mus_tm_enc_lillie, MUSIC_PLAYER_BGM, 0\n',
    '\tsong mus_tm_enc_lillie, MUSIC_PLAYER_BGM, 0\n\tsong mus_tm_intro_cute, MUSIC_PLAYER_BGM, 0\n')
sub('sound/songs/midi/midi.cfg', 'mus_tm_enc_lillie.mid:         -E -R50 -G_tourmaline_battle -V090\n',
    'mus_tm_enc_lillie.mid:         -E -R50 -G_tourmaline_battle -V090\n'
    'mus_tm_intro_cute.mid:         -E -R50 -G_tourmaline -V090\n')
print('intro music patched')
