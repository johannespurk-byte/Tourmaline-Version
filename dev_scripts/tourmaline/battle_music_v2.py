def ensure_chord(name):
    """Add a chord like 'G#m', 'Bb7' or 'C' to CHORDS if it is not there yet."""
    if name in CHORDS:
        return
    m = re.match(r'^([A-G][#b]?)(maj7|m7|m|7)?$', name)
    if not m:
        raise SystemExit('unknown chord ' + name)
    root, q = m.group(1), m.group(2) or ''
    names = ['C', 'Db', 'D', 'Eb', 'E', 'F', 'Gb', 'G', 'Ab', 'A', 'Bb', 'B'] if 'b' in root else \
            ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B']
    r = pc(root)
    iv = {'': [4, 7], 'm': [3, 7], '7': [4, 7, 10], 'm7': [3, 7, 10], 'maj7': [4, 7, 11]}[q]
    CHORDS[name] = [root] + [names[(r + i) % 12] for i in iv]


def split_chord(chord):
    if '|' in chord:
        a, b = chord.split('|')
        return [(0, 2, a), (2, 2, b)]
    return [(0, 4, chord)]


def drum_bar(drm, t, style, intensity=0):
    """One bar of drums in 'style'. intensity 1 adds a little more (the second A part)."""
    E, S = 12, 6
    for beat in range(4):
        b0 = t + beat * TPQ
        if style == 'rock':
            drm.note(b0, KICK if beat % 2 == 0 else SNARE, E, 106 if beat % 2 == 0 else 96)
            drm.note(b0, HIHAT, S, 46)
            drm.note(b0 + E, HIHAT, S, 58)
            if beat == 2:
                drm.note(b0 + E, KICK, S, 84)
        elif style == 'drive':
            drm.note(b0, KICK, E, 108 if beat % 2 == 0 else 92)
            if beat % 2 == 1:
                drm.note(b0, SNARE, E, 100)
            for k in range(4):
                drm.note(b0 + k * S, HIHAT, S - 1, 56 if k % 2 == 0 else 40)
        elif style == 'epic':  # half time, big snare on 3, toms on 4
            if beat == 0:
                drm.note(b0, KICK, E, 112)
                drm.note(b0 + E + S, KICK, S, 90)
            if beat == 1:
                drm.note(b0 + E, KICK, S, 96)
            if beat == 2:
                drm.note(b0, SNARE, E, 110)
                drm.note(b0, CLAP, E, 80)
            if beat == 3:
                for k, n in enumerate(TOMS[2:6]):
                    drm.note(b0 + k * S, n, S, 78 + k * 6)
            drm.note(b0 + E, HIHAT, S, 48)
        elif style == 'march':  # military snare
            if beat % 2 == 0:
                drm.note(b0, KICK, E, 104)
            drm.note(b0, ORCH_SNARE, S, 92)
            drm.note(b0 + E, ORCH_SNARE, S, 66)
            drm.note(b0 + E + S, ORCH_SNARE, S, 58)
            if beat == 3:
                for k in range(4):
                    drm.note(b0 + k * S, SNARE, S, 70 + k * 8)
        elif style == 'break':  # syncopated breakbeat
            if beat == 0:
                drm.note(b0, KICK, E, 110)
                drm.note(b0 + E + S, KICK, S, 88)
            if beat == 2:
                drm.note(b0 + S, KICK, S, 96)
            if beat % 2 == 1:
                drm.note(b0, SNARE, E, 104)
            if beat == 3:
                drm.note(b0 + 3 * S, SNARE, S, 52)
                drm.note(b0 + E, OPEN_HIHAT, E, 54)
            for k in range(4):
                if not (beat == 3 and k == 2):
                    drm.note(b0 + k * S, HIHAT, S - 1, 52 if k % 2 == 0 else 34)
        elif style == 'tribal':  # toms and claps
            low, mid, high = TOMS[5], TOMS[3], TOMS[1]
            if beat == 0:
                drm.note(b0, KICK, E, 110)
                drm.note(b0, low, E, 100)
                drm.note(b0 + E, low, S, 80)
            elif beat == 1:
                drm.note(b0, mid, E, 92)
                drm.note(b0 + E, mid, S, 74)
                drm.note(b0, CLAP, E, 70)
            elif beat == 2:
                drm.note(b0, KICK, E, 104)
                drm.note(b0, low, E, 98)
                drm.note(b0 + S, low, S, 70)
                drm.note(b0 + E, mid, S, 76)
            else:
                drm.note(b0, high, S, 88)
                drm.note(b0 + S, high, S, 72)
                drm.note(b0 + E, mid, S, 84)
                drm.note(b0 + E + S, low, S, 90)
                drm.note(b0, CLAP, E, 70)
        elif style == 'shuffle':  # swung hats and tambourine
            drm.note(b0, KICK if beat % 2 == 0 else SNARE, E, 102 if beat % 2 == 0 else 92)
            drm.note(b0, HIHAT, S, 50)
            drm.note(b0 + 16, HIHAT, S, 40)
            drm.note(b0 + 16, TAMB, S, 44)
        else:  # 'blast': double kick in sixteenths
            for k in range(4):
                drm.note(b0 + k * S, KICK, S - 1, 84 if k % 2 == 0 else 70)
            if beat % 2 == 1:
                drm.note(b0, SNARE, E, 106)
            drm.note(b0, HIHAT, S, 50)
            drm.note(b0 + E, HIHAT, S, 40)
        if intensity and beat in (1, 3) and style not in ('blast', 'march'):
            drm.note(b0 + E + S, KICK, S, 76)


def bass_part(bass, t, beats, r, fifth, third, style):
    E, S = 12, 6
    if style == 'eighth':
        pat = [r, r, r + 12, r, fifth, r, r + 12, r]
        for k in range(beats * 2):
            bass.note(t + k * E, pat[k % 8], E - 2, 88 if k % 2 == 0 else 72)
    elif style == 'gallop':
        for k in range(beats):
            for off, d, n in ((0, E, r), (E, S, r), (E + S, S, r + 12)):
                bass.note(t + k * TPQ + off, n, d - 1, 90 if off == 0 else 70)
    elif style == 'sixteenth':
        pat = [r, r, r + 12, r, r, fifth, r, r + 12]
        for k in range(beats * 4):
            bass.note(t + k * S, pat[k % 8], S - 1, 86 if k % 4 == 0 else 68)
    elif style == 'octave':
        for k in range(beats * 2):
            bass.note(t + k * E, r + (12 if k % 2 else 0), E - 2, 92 if k % 2 == 0 else 76)
    elif style == 'syncop':  # 3 + 3 + 2 eighths
        if beats == 4:
            for off, d, n, v in ((0, 3, r, 96), (3, 3, r + 12, 84), (6, 1, fifth, 80), (7, 1, r + 12, 74)):
                bass.note(t + off * E, n, d * E - 2, v)
        else:
            bass.note(t, r, 3 * E - 2, 96)
            bass.note(t + 3 * E, r + 12, E - 2, 80)
    else:  # 'walking': quarter notes through the chord
        pat = [r, third, fifth, r + 12]
        for k in range(beats):
            bass.note(t + k * TPQ, pat[k % 4], TPQ - 3, 90 if k == 0 else 78)


def arp_part(arp, t, beats, r, ct, style):
    S = 6
    if style == 'none':
        return
    if style == 'pulse':
        for k in range(beats * 2):
            arp.note(t + k * 12, ct[-1] + 12, 10, 64 if k % 2 == 0 else 50)
        return
    up = [r + 24] + [n + 12 for n in ct]
    seq = {'up': up, 'down': list(reversed(up)), 'updown': up + list(reversed(up))[1:-1]}[style]
    for k in range(beats * 4):
        arp.note(t + k * S, seq[k % len(seq)], S - 1, 66 if k % 4 == 0 else 52)


def stab_part(stab, t, beats, ct, style):
    E = 12
    if style == 'offbeat':
        for k in range(beats):
            stab.note(t + k * TPQ + E, ct[0], E - 3, 82)
            stab.note(t + k * TPQ + E, ct[1], E - 3, 74)
    elif style == 'push':
        for off in (0, 3 * E):
            if off < beats * TPQ:
                stab.note(t + off, ct[0], E, 88)
                stab.note(t + off, ct[1], E, 80)
    elif style == 'charleston':
        for half in range(0, beats, 2):
            for off in (0, 3 * E):
                stab.note(t + half * TPQ + off, ct[0], E - 2, 90)
                stab.note(t + half * TPQ + off, ct[1], E - 2, 82)
    elif style == 'hits':
        stab.note(t, ct[0], 2 * E, 96)
        stab.note(t, ct[1], 2 * E, 88)
        if beats == 4:
            stab.note(t + 7 * E, ct[0], E, 84)
            stab.note(t + 7 * E, ct[1], E, 76)


def harmony_line(trk, t, text, chord_at, unit, vel, transpose):
    """A second voice under a melody: for each note the nearest chord tone a third or more below."""
    for tok in text.split():
        n, d = tok.split(':')
        dur = int(float(d) * unit)
        if n != 'r':
            p = midi_note(n) + transpose
            tones = [pc(x) for x in CHORDS[chord_at(t)]]
            h = p - 3
            while h % 12 not in tones:
                h -= 1
            trk.note(t, h, max(1, int(dur * 0.85)), vel)
        t += dur


def compose_battle(path, spec):
    BAR, E, S = 96, 12, 6
    intro, loop_a = spec['intro'], spec['chords']
    loop_b = spec['b_chords']
    ni, na, nb = len(intro), len(loop_a), len(loop_b)
    chords = intro + loop_a + loop_b + loop_a
    for c in chords:
        for _, _, part in split_chord(c):
            ensure_chord(part)
    nbars = len(chords)
    a_start, b_start, a2_start = ni + 1, ni + na + 1, ni + na + nb + 1
    lt = spec.get('lead_transpose', 0)

    lead = Track(0, spec['lead'], spec.get('lead_vol', 96), 64, 'lead')
    cnt = Track(1, spec.get('counter_prog', 'horn'), 74, 44, 'counter')
    pad = Track(2, 'strings', 64, 84, 'strings')
    stab = Track(3, spec.get('stab', 'horn'), 70, 52, 'stabs')
    drm = Track(4, 'drums', 84, 64, 'drums')
    tim = Track(5, 'timp', 96, 64, 'timpani')
    bass = Track(6, 'wave', 74, 64, 'bass')
    arp = Track(7, spec.get('arp', 'sq1'), 30 if spec.get('arp', 'sq1') == 'sq1' else 72, 30, 'arpeggio')
    dbl = Track(8, spec.get('double', 'sq2'), 34 if spec.get('double', 'sq2') == 'sq2' else 64, 96, 'double')
    ext = Track(9, spec.get('extra', 'choir'), 60, 70, 'extra')
    tracks = [lead, cnt, pad, stab, drm, tim, bass, arp, dbl, ext]

    def bt(b, beat=0.0):
        return int((b - 1) * BAR + beat * TPQ)

    def section(b):
        if b < a_start:
            return 'intro'
        if b < b_start:
            return 'A'
        if b < a2_start:
            return 'B'
        return 'A2'

    def chord_at(t):
        b = t // BAR + 1
        beat = (t % BAR) / TPQ
        for off, beats, c in split_chord(chords[b - 1]):
            if off <= beat < off + beats:
                return c
        return split_chord(chords[b - 1])[-1][2]

    # --- melody
    dbl_tr = spec.get('double_transpose', 12)
    for i, m in enumerate(spec['intro_mel']):
        lead.line(bt(1 + i), m, E, 112, transpose=lt, gate=0.85)
        dbl.line(bt(1 + i), m, E, 72, transpose=lt + dbl_tr, gate=0.6)
    for i, m in enumerate(spec['mel']):
        lead.line(bt(a_start + i), m, E, 100, transpose=lt, gate=0.9)
        if (i // 4) in spec.get('double_phrases', (1, 3)):
            dbl.line(bt(a_start + i), m, E, 64, transpose=lt + dbl_tr, gate=0.6)
    if spec.get('b_lead'):
        lead.program(bt(b_start), spec['b_lead'])
        lead.program(bt(a2_start), spec['lead'])
    for i, m in enumerate(spec['b_mel']):
        lead.line(bt(b_start + i), m, E, 104, transpose=lt + spec.get('b_transpose', 0), gate=0.92)
        if i >= nb // 2:
            dbl.line(bt(b_start + i), m, E, 60, transpose=lt + spec.get('b_transpose', 0) + dbl_tr, gate=0.6)
    # the second A: the melody with everything, a harmony voice under it
    for i, m in enumerate(spec['mel']):
        lead.line(bt(a2_start + i), m, E, 108, transpose=lt, gate=0.9)
        dbl.line(bt(a2_start + i), m, E, 68, transpose=lt + dbl_tr, gate=0.6)
        harmony_line(cnt, bt(a2_start + i), m, chord_at, E, 74, lt)

    bass_style, arp_style = spec['bass'], spec.get('arp_style', 'up')
    for b, chord in enumerate(chords, start=1):
        sec = section(b)
        phrase = (b - a_start) // 4 if sec == 'A' else (b - a2_start) // 4 if sec == 'A2' else -1
        for beat, beats, c in split_chord(chord):
            t = bt(b, beat)
            r = tone(CHORDS[c][0], midi_note(spec.get('bass_top', 'B2')))
            ct = chord_tones(c, midi_note(spec.get('pad_low', 'G3')), 3)
            third = tone(CHORDS[c][1], r + 11)
            third = third if third > r else third + 12
            fifth = tone(CHORDS[c][2], r + 11)
            fifth = fifth if fifth > r else fifth + 12
            # strings hold two chord tones
            pad.note(t, ct[0], beats * TPQ - 2, 70)
            pad.note(t, ct[1], beats * TPQ - 2, 62)
            # counter voice: held chord tone in A (an octave up in the 2nd half) and B
            if sec == 'A' and spec.get('counter', True):
                cnt.note(t, ct[2] + (12 if phrase >= 2 else 0), beats * TPQ - 4, 70)
            elif sec == 'B' and spec.get('counter', True):
                cnt.note(t, ct[2], beats * TPQ - 4, 66)
            # brass stabs (not in the quiet start of B)
            if not (sec == 'B' and b - b_start < 2):
                stab_part(stab, t, beats, ct, spec.get('stabs', 'offbeat'))
            # bass
            if sec == 'B' and b - b_start < 2:
                bass.note(t, r, beats * TPQ - 4, 92)  # held in the breakdown
            else:
                bass_part(bass, t, beats, r, fifth, third, spec.get('b_bass', bass_style) if sec == 'B' else bass_style)
            # arpeggio
            arp_part(arp, t, beats, r, ct, spec.get('b_arp_style', arp_style) if sec == 'B' else arp_style)
            # choir (or bells) holds the chord: in A in the phrases the spec names, always in B and the 2nd A
            if (sec == 'A' and phrase in spec.get('extra_phrases', ())) or sec in ('B', 'A2'):
                ext.note(t, chord_tones(c, midi_note('B3'), 1)[0], beats * TPQ - 2, 72)
                ext.note(t, chord_tones(c, midi_note('E4'), 1)[0], beats * TPQ - 2, 66)

        t = bt(b)
        root = tone(CHORDS[split_chord(chord)[0][2]][0], midi_note('B2'))
        style = spec['drums'] if sec != 'B' else spec.get('b_drums', spec['drums'])
        # timpani
        if sec == 'intro' or style == 'epic' or sec == 'A2' or (b - a_start) % 4 == 0:
            tim.note(t, root, TPQ, 108)
            if style == 'epic' or sec in ('intro', 'A2'):
                tim.note(t + 2 * TPQ, root, TPQ, 92)
        if b in (b_start - 1, a2_start - 1):  # timpani roll into B and into the second A
            for k in range(8):
                tim.note(bt(b, 2) + k * S, root, S, 70 + k * 5)

        if sec == 'intro':
            if b == ni:  # snare roll into the loop
                for k in range(16):
                    drm.note(t + k * S, SNARE, S, 60 + k * 3)
            else:
                drm.note(t, CRASH if b == 1 else KICK, 2 * TPQ, 104)
            continue

        # drums: B starts with two quiet bars and a build-up
        if sec == 'B' and b - b_start < 2:
            drm.note(t, KICK, E, 100)
            drm.note(t + 2 * TPQ, KICK, E, 80)
            for beat in range(4):
                drm.note(t + beat * TPQ, HIHAT, S, 40)
            if b - b_start == 1:
                for k in range(8):
                    drm.note(bt(b, 2) + k * S, SNARE, S, 50 + k * 7)
        else:
            drum_bar(drm, t, style, intensity=1 if sec == 'A2' else 0)
        start = {'A': a_start, 'B': b_start, 'A2': a2_start}[sec]
        pos = (b - start) % 8
        if pos == 0 or (sec == 'A2' and pos == 4) or (sec == 'B' and b - b_start == 2):
            drm.note(t, CRASH, 2 * TPQ, 108)
        if pos == 7 or b in (b_start - 1, a2_start - 1, nbars):  # fill into the next phrase
            for k, n in enumerate([SNARE, SNARE, TOMS[0], TOMS[1], TOMS[2], TOMS[3], TOMS[4], TOMS[5]]):
                drm.note(bt(b, 2) + k * S, n, S, 84 + k * 4)
        if spec.get('bells') and pos in (0, 4) and sec != 'B':
            for k, n in enumerate(chord_tones(split_chord(chord)[0][2], midi_note('G5'), 3)):
                ext.note(t + k * 4, n, TPQ, 70 - k * 6)

    tempo = [tempo_ev(0, spec['bpm']), timesig_ev(0, 4, 2),
             (bt(a_start), b'\xff\x06\x01['), (bt(nbars + 1), b'\xff\x06\x01]')]
    write_midi(path, tracks, tempo)
