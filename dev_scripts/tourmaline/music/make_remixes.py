#!/usr/bin/env python3
"""Tourmaline: remixes of the music of Emerald. The tunes stay as they are (music/emerald/ holds the untouched files);
   new are the drums, the bass, a guitar or synthesiser that follows the bass, and a second voice for the melody.
   After the loop of the original comes a second round made for the remix: a quiet part with broken chords, a drum roll, and the
   DROP: another groove, the melody in two voices, new chords and (in battles) a whole tone higher. Then it starts again.
   Every remix gets a voice group of its own (remix_...): the instruments of the original plus the new ones."""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..'))
from render import parse  # noqa: E402
import forms  # noqa: E402,F401  (more grooves, riffs and basses)
from arranger import BASSES, GROOVES, RIFFS, KICK, SNARE, HAT, OHAT, CRASH  # noqa: E402
from songs import register  # noqa: E402

FILLER = 'voice_square_1 60, 0, 0, 2, 0, 0, 15, 0'
DS = '\tvoice_directsound 60, 0, DirectSoundWaveData_%s, %s'
NEW = {'power': DS % ('tm_i_power', '255, 253, 200, 150'), 'chug': DS % ('tm_i_chug', '255, 0, 255, 120'), 'saw': DS % ('tm_i_saw', '255, 251, 190, 130'),
       'brass': DS % ('tm_i_brass', '200, 251, 200, 140'), 'epiano': DS % ('sd90_classical_detuned_ep1_high', '255, 252, 60, 165')}


def more_voices():
    """every instrument of the battle themes can play in a remix, too"""
    from arranger import P
    v = [l for l in open('sound/voicegroups/tourmaline_v5.inc').read().split('\n')[1:] if 'voice_' in l]
    for n, k in P.items():
        if n not in NEW and n not in ('drums', 'bass', 'noise') and k < len(v):
            NEW[n] = v[k].rstrip()

BASS = DS % ('tm_i_bass', '255, 250, 190, 120')
# What a song may say (all in SONGS; a kind gives the defaults):
#   chords  power / chug / saw / epiano, None = nothing     who follows the bass
#   second  brass / saw, None = nothing                     who doubles the melody
#   groove  a name from GROOVES in arranger.py              drums of the first round
#   drop    the same, for the second round                  riff: a name from RIFFS in arranger.py for the chords there
#   lift    semitones the drop is higher (0 = same key)     breaks: bars of the quiet part at most (0 = none)
#   lead    who plays the melody in the second round (any name from P in arranger.py), without it the instrument of the original
#   bass    a name from BASSES in arranger.py / forms.py: the bass of the second round is written anew over the chords
#   kit     other drums for the whole remix: {SNARE: 39} claps instead of the snare
#   instruments  the voice group of the original (sound/voicegroups/), only needed for songs that are not from Emerald
#   tempo   1.05 = 5 % faster                               vol: loudness of the song, at most 127
#   of      the name of the original, when the remix has another name (the villains and the rivals: one original, several remixes)
ROCK = dict(chords='power', second='brass', groove='drive', drop='gallop', riff='stabs', lift=2, breaks=8, vol=66)
DANCE = dict(chords='saw', second='saw', groove='dance', drop='dnb', riff='off', lift=2, breaks=8, vol=66)
SOFT = dict(chords='epiano', second=None, groove='funk', drop='dance', riff='off', lift=0, breaks=4, vol=74)
CLAPS, WOOD = {SNARE: 39}, {HAT: 54}
SONGS = {
    # every one in a style of its own, and the melody changes hands in the second round
    'vs_wild': dict(ROCK, groove='break', drop='samba', riff='clave', bass='jump', lead='flute', chords='epiano', second='brass', lift=2, tempo=1.02),
    'vs_trainer': dict(ROCK, groove='surf', drop='ska', riff='skank', bass='walk', lead='trumpet', chords='overdrive', second='brass', lift=2),
    'vs_rival': dict(ROCK, groove='punk', drop='metal', riff='sync', bass='pulse', lead='overdrive', second='brass', lift=3, tempo=1.04),
    'vs_gym_leader': dict(ROCK, groove='stomp', drop='drive', riff='push', bass='stomp', lead='brass', second='trumpet', lift=2, kit=CLAPS),
    'vs_elite_four': dict(ROCK, groove='gallop', drop='half', riff='long', bass='pulse', lead='church', second='choir', lift=1),
    'vs_champion': dict(ROCK, groove='drive', drop='rush', riff='gallop', bass='run', lead='strings', chords='piano', second='trumpet', lift=2),
    'vs_aqua_magma': dict(ROCK, groove='garage', drop='latin', riff='clave', bass='latin', lead='accordion', chords='power', second='brass', lift=1),
    'vs_aqua_magma_leader': dict(ROCK, groove='broken', drop='stomp', riff='stomp', bass='stomp', lead='horn', chords='chug', second='tuba', lift=1),
    'vs_frontier_brain': dict(ROCK, groove='funk', drop='garage', riff='late', bass='funk', lead='piano', chords='epiano', second='trumpet', lift=2),
    'vs_kyogre_groudon': dict(ROCK, groove='tribal', drop='blast', riff='long', bass='gallop', lead='choir', second='horn', lift=1),
    'vs_rayquaza': dict(ROCK, groove='metal', drop='dnb', riff='sixt', bass='pulse', lead='koto', chords='chug', second='shaku', lift=3, tempo=1.03),
    'vs_regi': dict(DANCE, groove='motor', drop='electro', riff='tresillo', bass='acid', lead='sqs', second='gamelan', lift=0),
    'vs_mew': dict(DANCE, groove='house', drop='break', riff='off', bass='house', lead='glock', second='voice', lift=3),
    'encounter_aqua': dict(ROCK, groove='garage', drop='ska', riff='skank', bass='walk', lead='accordion', chords='epiano', second='tuba', lift=0),
    'encounter_brendan': dict(ROCK, groove='drive', drop='punk', riff='eighth', bass='drive', lead='overdrive', second='trumpet', lift=2),
    'encounter_may': dict(DANCE, groove='house', drop='garage', riff='clave', bass='jump', lead='whistle', chords='epiano', second='flute', lift=2, kit=CLAPS),
    'encounter_champion': dict(ROCK, groove='bolero', drop='drive', riff='push', bass='octave', lead='strings', chords='piano', second='horn', lift=2),
    'encounter_cool': dict(ROCK, groove='funk', drop='electro', riff='late', bass='funk', lead='sqs', chords='overdrive', second='trumpet', lift=2),
    'encounter_elite_four': dict(ROCK, groove='half', drop='gallop', riff='long', bass='long', lead='church', second='choir', lift=1),
    'encounter_female': dict(SOFT, groove='garage', drop='house', riff='off', lead='oboe', bass='octave'),
    'encounter_girl': dict(SOFT, groove='samba', drop='dance', riff='clave', chords='nylon', lead='xylo', bass='jump', lift=2, kit=WOOD),
    'encounter_hiker': dict(ROCK, groove='stomp', drop='march', riff='stomp', bass='stomp', chords='chug', lead='tuba', second='accordion', lift=0),
    'encounter_intense': dict(ROCK, groove='gallop', drop='blast', riff='tremolo', bass='gallop', lead='overdrive', second='brass', lift=3),
    'encounter_interviewer': dict(DANCE, groove='dance', drop='funk', riff='chop', bass='walk', chords='piano', lead='trumpet', second='sq50', lift=2),
    'encounter_magma': dict(ROCK, groove='latin', drop='metal', riff='gallop', bass='latin', chords='power', lead='horn', second='brass', lift=1),
    'encounter_male': dict(ROCK, groove='surf', drop='punk', riff='eighth', bass='drive', chords='overdrive', lead='trumpet', second='brass', lift=2),
    'encounter_rich': dict(SOFT, groove='soft', drop='ska', riff='chop', bass='walk', chords='piano', lead='harp'),
    'encounter_suspicious': dict(SOFT, groove='tick', drop='trap', riff='late', bass='sub', chords='pizz', lead='sqs', lift=0),
    'encounter_swimmer': dict(DANCE, groove='samba', drop='latin', riff='skank', bass='latin', chords='nylon', lead='whistle', second='flute', lift=2, kit=WOOD),
    'encounter_twins': dict(SOFT, groove='ska', drop='house', riff='skank', bass='octave', chords='pizz', lead='glock', lift=2),
    'victory_wild': dict(ROCK, groove='surf', drop='samba', riff='clave', bass='jump', chords='epiano', lead='flute', second='brass', lift=2),
    'victory_trainer': dict(ROCK, groove='drive', drop='ska', riff='skank', bass='walk', chords='organ', lead='trumpet', second='brass', lift=2),
    'victory_gym_leader': dict(ROCK, groove='stomp', drop='punk', riff='push', bass='drive', lead='overdrive', second='trumpet', lift=2, kit=CLAPS),
    'victory_league': dict(ROCK, groove='march', drop='gallop', riff='long', bass='gallop', lead='strings', chords='power', second='choir', lift=2),
    'victory_aqua_magma': dict(ROCK, groove='funk', drop='latin', riff='clave', bass='funk', chords='nylon', lead='accordion', second='brass', lift=0),
    'caught': dict(ROCK, groove='drive', drop='house', riff='off', bass='octave', chords='epiano', lead='glock', second='brass', lift=2),
    # ---------------------------------------------------------------- the villains: the themes of the teams from the main games
    # TEAM LICHT: the theme of TEAM AQUA and TEAM MAGMA in cold white light, synthesisers and a choir
    'tm_vs_licht': dict(ROCK, of='vs_aqua_magma', groove='house', drop='dnb', riff='off', bass='acid', lead='saw', chords='saw', second='choir', lift=3, breaks=8, tempo=1.03),
    'tm_vs_licht_admin': dict(ROCK, of='vs_aqua_magma', groove='metal', drop='half', riff='long', bass='pulse', lead='church', chords='power', second='choir', lift=5, breaks=8, tempo=1.06),
    'tm_vs_licht_boss': dict(ROCK, of='vs_aqua_magma_leader', groove='gallop', drop='blast', riff='tremolo', bass='gallop', lead='choir', chords='power', second='church', lift=3, breaks=8, tempo=1.05),
    'tm_enc_licht': dict(DANCE, of='encounter_magma', groove='house', drop='electro', riff='off', bass='acid', chords='saw', lead='sqs', second='choir', lift=3),
    # TEAM ETERNITY: the theme of TEAM ROCKET, slow and black, then twice as fast
    'tm_vs_eternity': dict(ROCK, of='rg_rocket_hideout', groove='trap', drop='metal', riff='chop', bass='pulse', lead='overdrive', chords='chug', second='brass', lift=1, breaks=8, tempo=1.3),
    'tm_vs_eternity_admin': dict(ROCK, of='rg_rocket_hideout', groove='electro', drop='dnb', riff='sixt', bass='acid', lead='sqs', chords='saw', second='strings', lift=3, breaks=8, tempo=1.38),
    'tm_vs_eternity_boss': dict(ROCK, of='rg_vs_gym_leader', groove='metal', drop='blast', riff='gallop', bass='pulse', lead='church', chords='power', second='choir', lift=1, breaks=8),
    'tm_enc_eternity': dict(ROCK, of='rg_encounter_rocket', groove='trap', drop='stomp', riff='stomp', bass='sub', chords='chug', lead='tuba', second='strings', lift=0),
    # the teams of HOENN and KANTO themselves
    'tm_vs_aqua': dict(ROCK, of='vs_aqua_magma', groove='surf', drop='latin', riff='clave', bass='latin', lead='accordion', chords='nylon', second='brass', lift=0, breaks=8),
    'tm_vs_aqua_admin': dict(ROCK, of='vs_aqua_magma', groove='garage', drop='ska', riff='skank', bass='walk', lead='horn', chords='overdrive', second='accordion', lift=2, breaks=8, tempo=1.04),
    'tm_vs_aqua_boss': dict(ROCK, of='vs_aqua_magma_leader', groove='tribal', drop='gallop', riff='long', bass='gallop', lead='horn', chords='power', second='strings', lift=0, breaks=8),
    'tm_vs_magma': dict(ROCK, of='vs_aqua_magma', groove='punk', drop='metal', riff='gallop', bass='pulse', lead='overdrive', chords='power', second='brass', lift=1, breaks=8, tempo=1.04),
    'tm_vs_magma_admin': dict(ROCK, of='vs_aqua_magma', groove='stomp', drop='rush', riff='sync', bass='stomp', lead='brass', chords='chug', second='tuba', lift=4, breaks=8, tempo=1.02),
    'tm_vs_magma_boss': dict(ROCK, of='vs_aqua_magma_leader', groove='metal', drop='stomp', riff='stabs', bass='pulse', lead='overdrive', chords='power', second='church', lift=2, breaks=8, tempo=1.03),
    'tm_vs_rocket': dict(ROCK, of='rg_rocket_hideout', groove='funk', drop='punk', riff='late', bass='funk', lead='trumpet', chords='power', second='brass', lift=2, breaks=8, tempo=1.34),
    'tm_vs_rocket_admin': dict(ROCK, of='rg_rocket_hideout', groove='break', drop='garage', riff='sync', bass='synco', lead='saw', chords='epiano', second='trumpet', lift=4, breaks=8, tempo=1.36),
    'tm_vs_rocket_boss': dict(ROCK, of='rg_vs_gym_leader', groove='stomp', drop='half', riff='push', bass='stomp', lead='brass', chords='chug', second='church', lift=3, breaks=8, tempo=.97),
    # ---------------------------------------------------------------- the rivals: the rival themes of the main games
    # CORVIN: the last battle against the rival of KANTO, proud and exact
    'tm_vs_corvin': dict(ROCK, of='rg_vs_champion', groove='drive', drop='metal', riff='gallop', bass='run', lead='brass', chords='power', second='strings', lift=2, breaks=8),
    # LINNEA: the rival of HOENN with open arms, flute and trumpet
    'tm_vs_linnea': dict(ROCK, of='vs_rival', groove='surf', drop='house', riff='off', bass='octave', lead='flute', chords='epiano', second='trumpet', lift=3, breaks=8, kit=CLAPS),
    'tm_vs_rival': dict(ROCK, of='vs_rival', groove='break', drop='rush', riff='tresillo', bass='jump', lead='trumpet', chords='overdrive', second='saw', lift=1, breaks=8, tempo=1.02),
    'tm_vs_wally': dict(ROCK, of='vs_rival', groove='half', drop='gallop', riff='sync', bass='walk', lead='strings', chords='piano', second='horn', lift=4, breaks=8, tempo=.98),
    'tm_enc_corvin': dict(ROCK, of='rg_encounter_rival', groove='punk', drop='metal', riff='eighth', bass='drive', lead='brass', chords='power', second='trumpet', lift=2),
    'tm_enc_linnea': dict(DANCE, of='encounter_may', groove='surf', drop='house', riff='off', bass='octave', lead='flute', chords='epiano', second='trumpet', lift=3, kit=CLAPS),
    # the three that everybody knows from HOENN. The gym: a stadium, hands and feet, the trumpet takes over
    'gym': dict(ROCK, groove='stomp', drop='garage', riff='push', bass='synco', chords='organ', lead='trumpet', second='brass', lift=2, kit=CLAPS, tempo=1.04, vol=66),
    # the Pokémon Center: a lazy Sunday with an electric piano, then sunshine
    'poke_center': dict(SOFT, groove='garage', drop='house', riff='clave', bass='walk', chords='epiano', lead='glock', second='flute', lift=2, breaks=8, kit=WOOD, vol=74),
    # the Mart: disco between the shelves
    'poke_mart': dict(DANCE, groove='dance', drop='ska', riff='skank', bass='funk', chords='piano', lead='trumpet', second='xylo', lift=2, breaks=4, kit=CLAPS, tempo=1.03, vol=70),
}


def varlen(v):
    out = [v & 127]
    while v > 127:
        v >>= 7
        out.append(v & 127 | 128)
    return bytes(reversed(out))


def original_cfg(song):
    """voice group and options as they were"""
    import subprocess
    t = subprocess.run(['git', 'show', '8aecb8af:sound/songs/midi/midi.cfg'], capture_output=True, text=True).stdout
    l = re.search(r'^mus_%s\.mid:(.*)$' % song, t, re.M)[1]
    return re.search(r'-G_?(\w+)', l)[1], int(re.search(r'-V(\d+)', l)[1])


def part_of_waltz(add, tr, have, x, q, S, base):
    """second and third beat of a waltz: soft snare and hat, no bass drum"""
    if q % 4 == 0:
        add(tr, x, HAT, S, base * .6)
        if (x, SNARE) not in have:
            add(tr, x, SNARE, S, base * .6)
    return True


def chords_of(notes, a, b, step):
    """what sounds in every step -> [(root, third)], found from the bass and everything above it"""
    out = []
    for s in range(a, b, step):
        w = [0.0] * 12
        for n in notes:
            d = min(n[1], s + step) - max(n[0], s)
            if d > 0:
                w[n[4] % 12] += d * (1.5 if n[4] < 48 else 1.0)
        low = [n for n in notes if n[0] < s + step and n[1] > s]
        if not low:
            out.append(out[-1] if out else (9, 3))
            continue
        bass = min(low, key=lambda n: (n[4], n[0]))[4] % 12

        def fit(r, third):
            return (w[r] * 1.2 + w[(r + third) % 12] + w[(r + 7) % 12] - .7 * w[(r + 7 - third) % 12]
                    - .5 * (w[(r + 1) % 12] + w[(r + 6) % 12]) + (.35 * step if r == bass else 0))
        out.append(max(((r, q) for r in range(12) for q in (3, 4)), key=lambda c: fit(*c)))
    return out


def second_round(o, out, tpq, bar, marks, who, lines, drums, slot):
    """Everything between the loop marks once more, arranged anew. who: the tracks of melody, second voice, bass, chords, drums"""
    a, b = marks
    L, S = b - a, tpq // 4
    steps, bars = bar // S, L // bar
    mel, sec, bass, chd, drm = (who.get(k) for k in ('melody', 'second', 'bass', 'chords', 'drums'))
    # events -> notes
    notes, rest, on = [], [], {}
    for e in sorted(out, key=lambda e: e[:2]):
        t, _, tr, k, x, y = e
        if k == 9 and y:
            if (tr, x) in on:
                notes.append((on[tr, x][0], t, tr, x, on[tr, x][1]))
            on[tr, x] = (t, y)
        elif k in (8, 9):
            if (tr, x) in on:
                s, v = on.pop((tr, x))
                notes.append((s, t, tr, x, v))
        elif not (k == 'm' and y == b']'):
            rest.append(e)
    prog = {}
    byprog = []
    changes = sorted((e for e in rest if e[3] == 12), key=lambda e: e[0])
    for n in sorted(notes):
        while changes and changes[0][0] <= n[0]:
            c = changes.pop(0)
            prog[c[2]] = c[4]
        byprog.append(n + (prog.get(n[2], 0),))
    res = [e for e in rest if e[0] < b or e[3] == 'm' and e[0] <= b and e[5] != b']']
    res.append((b + L, 9, min(e[2] for e in rest if e[3] == 'm' and e[5] == b'['), 'm', 6, b']'))

    def put(tr, s, key, d, v, p=None):
        if p is not None:
            res.append((s, 1, tr, 12, p, 0))
        res.append((s, 3, tr, 9, max(1, min(127, key)), max(1, min(127, int(v)))))
        res.append((min(s + max(1, d), b + L), 2, tr, 8, max(1, min(127, key)), 0))
    for n in byprog:
        if n[0] < b:
            put(n[2], n[0], n[3], min(n[1], b) - n[0], n[4])
    # the loop starts with the instruments it had the first time
    for tr in {n[2] for n in notes}:
        p = [e for e in rest if e[3] == 12 and e[2] == tr and e[0] <= a]
        if p:
            res.append((a, 1, tr, 12, max(p, key=lambda e: e[0])[4], 0))
    c_drop = a + (min(o['breaks'], bars // 4 // 2 * 2) if L >= 32 * tpq else 0) * bar
    res += [(e[0] + L,) + e[1:] for e in rest if e[3] != 'm' and a <= e[0] < b and not (e[3] == 12 and (e[2] in (chd, sec) or e[2] == bass and o.get('bass') or e[2] == mel and o.get('lead') and e[0] >= c_drop))]
    # ---- the parts of the round
    quiet = min(o['breaks'], bars // 4 // 2 * 2) if L >= 32 * tpq else 0
    roll = 2 if quiet >= 4 else 1 if quiet else 0
    c0, c1 = a + quiet * bar, a + (bars - 1) * bar if bars > 4 else b
    noisy = {n[5] for n in byprog if 'noise' in lines[n[5]]} | set(drums)
    sound = [n for n in byprog if n[5] not in noisy and a <= n[0] < b and n[2] not in (chd, sec)]
    half = bar // 2 if steps == 16 else bar
    chords = chords_of([(n[0], n[1], 0, 0, n[3]) for n in sound], a, b, half)

    def chord(t):
        return chords[min(len(chords) - 1, (t - a) // half)]
    for s, e, tr, key, v, p in byprog:
        if not a <= s < b or tr in (chd, sec):
            continue
        d = min(e, b) - s
        if s < c0:  # quiet: melody and bass, no drums; the others far away
            if tr == drm or p in noisy or tr == bass:
                continue
            put(tr, s + L, key, d, v * (.95 if tr == mel else .6))
        elif tr == drm or p in noisy:
            if tr != drm:
                put(tr, s + L, key, d, v)
            elif key == CRASH or key not in (KICK, SNARE, HAT, OHAT, 38, 40, 47, 43):
                put(tr, s + L, key, d, v)
        else:
            if tr == bass and o.get('bass'):
                continue
            k = key + o['lift']
            if tr == mel and o.get('lead'):
                k += {'glock': 12, 'whistle': 12, 'tuba': -12}.get(o['lead'], 0) if 50 < k < 84 else 0
            put(tr, s + L, k, d, v)
    if o.get('lead'):
        res.append((c0 + L, 1, mel, 12, slot[o['lead']], 0))
    if o.get('bass'):
        pat = BASSES[o['bass']]
        res.append((a + L, 1, bass, 12, slot['tmbass'], 0))
        for t in range(c0, b, bar):
            for q in range(steps):
                if pat[q] == '.' or t + bar >= b and q >= steps // 2 and bars > 4:
                    continue
                r, third = chord(t + q * S)
                low = 33 + (r + o['lift'] - 33) % 12
                n = next((i for i in range(1, steps - q) if pat[q + i] != '.'), steps - q)
                step = {'R': 0, 'r': 0, 'O': 12, '5': 7, '3': third, '7': 10, 'a': 7}[pat[q]]
                put(bass, t + q * S + L, low + step, int(n * S * .85), 92 if pat[q] == 'r' else 112)
    # ---- quiet part: long bass notes, broken chords, hats, then the roll
    for t in range(a, c0, half):
        r, third = chord(t)
        put(bass, t + L, 36 + r if r >= 4 else 48 + r, half - S // 2, 88)
        if chd is not None:
            tones = (0, 7, 12, 12 + third, 19, 12 + third, 12, 7)
            for i in range(half // (S * 2)):
                put(chd, t + L + i * S * 2, 48 + r % 12 + tones[i * 8 // (half // (S * 2)) % 8], S * 2 - 1, 84 + 10 * (i % 4 == 0), slot['epiano'])
    if drm is not None and o['groove'] != 'none':
        for t in range(a + (quiet // 2) * bar, c0 - roll * bar, tpq):
            put(drm, t + L, HAT, S, 52)
            put(drm, t + L + tpq // 2, HAT, S, 38)
        n = roll * steps
        for i in range(n):
            if i % (4 if i < n // 2 else 2 if i < n * 3 // 4 else 1) == 0:
                put(drm, c0 - roll * bar + i * S + L, SNARE, S, 45 + 62 * i / n)
        # ---- the drop
        k, s, h, oh = GROOVES[o['drop']]
        for i, t in enumerate(range(c0, b, bar)):
            stop = bars > 4 and t + bar >= b  # the last bar: half of it, then a run over the toms
            if i % 8 == 0:
                put(drm, t + L, CRASH, 8 * S, 98)
            for q in range(steps):
                x = t + q * S + L
                if stop and q >= steps // 2:
                    put(drm, x, (SNARE, SNARE, 50, 50, 47, 47, 43, 43)[(q - steps // 2) % 8], S, 84 + 4 * (q - steps // 2))
                    continue
                if i % 4 == 3 and q >= steps - 2 and not stop:
                    put(drm, x, SNARE, S, 92)
                    continue
                if steps == 12 and q % 4:
                    continue
                if steps == 12:
                    put(drm, x, KICK if q == 0 else SNARE, S, 100 if q == 0 else 62)
                    continue
                for part, key, f in ((k, KICK, 1.1), (s, SNARE, 1.05), (h, HAT, .55), (oh, OHAT, .55)):
                    v = {'X': 1, 'x': .85, 'o': .45}.get(part[q])
                    if v:
                        put(drm, x, key, S, 94 * f * v)
    # ---- new chords under the drop
    if chd is not None:
        riff = RIFFS[o['riff']]
        hard = o['chords'] in ('power', 'chug')
        for t in range(c0, b, bar):
            for q in range(steps):
                if riff[q] == '.' or t + bar >= b and q >= steps // 2 and bars > 4:
                    continue
                r, third = chord(t + q * S)
                n = next((i for i in range(1, steps - q) if riff[q + i] != '.'), steps - q)
                x = t + q * S + L
                if hard:
                    loud = riff[q] == 'X'
                    put(chd, x, 41 + (r + o['lift'] - 41) % 12, (min(n, 4) if loud else 1) * S - 1, 104 if loud else 88, slot['power' if loud else 'chug'])
                else:
                    for add in (0, third, 7):
                        put(chd, x, 60 + (r + o['lift'] - 60) % 12 + add, 2 * S - 1, 74, slot[o['chords']])
    # ---- and a real second voice: the next note of the chord below the melody
    if sec is not None:
        voice = slot[o['second']] if o['second'] else None
        for s, e, tr, key, v, p in byprog:
            if tr == mel and c0 <= s < b and p not in noisy:
                r, third = chord(s)
                low = next((key - i for i in range(3, 10) if (key - i - r) % 12 in (0, third, 7)), key - 12)
                while low + o['lift'] < 40:
                    low += 12
                put(sec, s + L, low + o['lift'], min(e, b) - s, v * .8, voice)
    return res


def remix(song, o):
    source = o.get('of', song)
    tpq, ev = parse('%s/emerald/mus_%s.mid' % (HERE, source))
    vg = o.get('instruments') or original_cfg(source)[0]
    lines = [l.rstrip() for l in open('sound/voicegroups/%s.inc' % vg).read().split('\n')[1:] if 'voice_' in l]
    lines += ['\t' + FILLER] * (128 - len(lines))
    used = {e[4] for e in ev if e[3] == 12}
    free = [i for i in range(127, 0, -1) if FILLER in lines[i] and i not in used]
    slot = {}
    for n in sorted({'power', 'chug', 'epiano', o['chords'], o['second'], o.get('lead')} - {None}):
        slot[n] = free.pop()
        lines[slot[n]] = NEW[n]
    slot['tmbass'] = free.pop()
    lines[slot['tmbass']] = BASS
    drums = [i for i, l in enumerate(lines) if 'drumset' in l]
    for i in drums:
        lines[i] = '\tvoice_keysplit_all voicegroup_tm_drumset'
    # the notes: (start, end, track, program, key, velocity)
    notes, on, prog = [], {}, {}
    for t, _, tr, k, a, b in ev:
        if k == 12:
            prog[tr] = a
        elif k == 9 and b:
            on[tr, a] = (t, prog.get(tr, 0), b)
        elif k in (8, 9) and (tr, a) in on:
            s, p, v = on.pop((tr, a))
            notes.append((s, t, tr, p, a, v))
    notes.sort()
    end = max(n[1] for n in notes)
    marks = [e[0] for e in ev if e[3] == 'm' and e[5] in (b'[', b']')]
    if len(marks) == 2:
        end = marks[1]
    trs = sorted({n[2] for n in notes})

    def of(tr):
        return [n for n in notes if n[2] == tr]

    def is_psg(p):
        return not any(x in lines[p] for x in ('directsound', 'keysplit'))
    melodic = [t for t in trs if not all(n[3] in drums for n in of(t))]
    drum_tr = next((t for t in trs if any(n[3] in drums for n in of(t))), None)
    low = [t for t in melodic if len(of(t)) > 8 and not all('noise' in lines[n[3]] for n in of(t))]
    bass_tr = min(low, key=lambda t: sum(n[4] for n in of(t)) / len(of(t)) + (0 if any(x in lines[of(t)[0][3]] for x in ('bass', 'tuba')) else 24))
    for p in {n[3] for n in of(bass_tr)}:
        if 'directsound' in lines[p] and 'bass' in lines[p]:
            lines[p] = BASS
    tuneful = [t for t in low if t != bass_tr and any(not is_psg(n[3]) for n in of(t)) and 'timpani' not in lines[of(t)[0][3]]]
    mel_tr = max(tuneful, key=lambda t: sum((n[1] - n[0]) * (n[4] - 40) for n in of(t))) if tuneful else None
    room = 10 - len(trs)
    # too full: the plain noise tracks make room, the new drums do their work
    kill = set()
    for t in trs:
        if room - (o['chords'] is not None) - (o['second'] is not None) < 0 and t != drum_tr and all('noise' in lines[n[3]] or FILLER in lines[n[3]] for n in of(t)):
            kill.add(t)
            room += 1
    if drum_tr is None and room > 0:
        drum_tr, room = max(e[2] for e in ev) + 1, room - 1
        drums = [free.pop()]
        lines[drums[0]] = '\tvoice_keysplit_all voicegroup_tm_drumset'
        ev += [(0, 1, drum_tr, 12, drums[0], 0), (0, 1, drum_tr, 11, 7, 96), (0, 1, drum_tr, 11, 10, 64)]
    out = [e for e in ev if e[2] not in kill]

    def add(tr, t, key, dur, v, p=None):
        if p is not None:
            out.append((t, 1, tr, 12, p, 0))
        out.append((t, 3, tr, 9, key, max(1, min(127, int(v)))))
        out.append((t + max(1, dur), 2, tr, 8, key, 0))
    S = tpq // 4
    bar = tpq * 4
    for e in sorted((e for e in ev if e[3] == 'm' and e[4] == 88), key=lambda e: e[0]):
        if e[0] <= (marks[0] if marks else 0) + tpq * 4 and e[5][0] == 3:
            bar = tpq * 3  # a waltz
    steps = bar // S
    first = marks[0] % bar if marks else 0
    # ---- drums: a groove under everything where the bass plays, more in every fourth bar
    bass = of(bass_tr)
    if drum_tr is not None and o['groove'] != 'none':
        have = {(n[0], n[4]) for n in of(drum_tr)}
        base = 92 if drum_tr in trs else 100
        k, s, h, oh = GROOVES[o['groove']]
        start = bass[0][0] // S * S
        i = 0
        t = start - (start - first) % bar if start > first else first
        while t < end:
            b = t
            playing = any(n[0] < b + bar and n[1] > b for n in bass)
            for q in range(steps):
                x = b + q * S
                if not playing or x < start or x >= end:
                    continue
                fill = i % 8 == 7 and q >= steps - 4
                if fill:
                    add(drum_tr, x, (SNARE, SNARE, 47, 43)[q - steps + 4], S, base * (.8 + .1 * (q - steps + 4)))
                    continue
                if steps == 12 and q >= 4 and part_of_waltz(add, drum_tr, have, x, q, S, base):
                    continue
                for part, key, f in ((k, KICK, 1.1), (s, SNARE, 1.05), (h, HAT, .55), (oh, OHAT, .6)):
                    v = {'X': 1, 'x': .85, 'o': .45}.get(part[q])
                    if v and not any((x + d, key) in have for d in (-1, 0, 1)):
                        add(drum_tr, x, key, S, base * f * v)
            if playing and i % 8 == 0 and (b, CRASH) not in have and b >= start:
                add(drum_tr, b, CRASH, 8 * S, base * .95)
            t += bar
            i += 1
    ch = max(e[2] for e in ev) + 1
    who = dict(melody=mel_tr, bass=bass_tr, drums=drum_tr)
    # ---- the guitar (or synthesiser) plays what the bass plays, two octaves of power chords
    if o['chords'] and room > 0:
        room -= 1
        who['chords'] = ch
        out += [(0, 1, ch, 11, 7, {'power': 62, 'chug': 84, 'saw': 58, 'overdrive': 62}.get(o['chords'], 84)), (0, 1, ch, 11, 10, 92), (0, 1, ch, 11, 33, 0), (0, 1, ch, 12, slot[o['chords']], 0)]
        last = -99
        for n in bass:
            if n[0] - last < S * 2 - 1:
                continue
            last = n[0]
            key = 41 + (n[4] - 41) % 12
            beat = (n[0] - first) % bar
            l = n[1] - n[0]
            if o['chords'] == 'power':
                loud = l >= tpq or beat % (3 * tpq // 2) == 0 or beat == 0
                add(ch, n[0], key, max(l, 2 * S) - 1 if loud else 2 * S - 1, 104 if loud else 92, slot['power'] if loud else slot['chug'])
            elif o['chords'] == 'chug':
                add(ch, n[0], key, 2 * S - 1, 100 if beat % tpq == 0 else 84)
            else:
                # root and fifth between the beats
                add(ch, n[0] + (2 * S if l >= tpq and o['chords'] != 'saw' else 0), key + 12, 2 * S - 1, 92)
                add(ch, n[0] + (2 * S if l >= tpq and o['chords'] != 'saw' else 0), key + 19, 2 * S - 1, 80)
        ch += 1
    # ---- a second voice: the melody an octave lower (or higher, if it is deep)
    if o['second'] and room > 0 and mel_tr is not None:
        who['second'] = ch
        out += [(0, 1, ch, 11, 7, 74), (0, 1, ch, 11, 10, 40), (0, 1, ch, 11, 33, 0), (0, 1, ch, 12, slot[o['second']], 0)]
        tune = of(mel_tr)
        up = -12 if sum(n[4] for n in tune) / len(tune) > 66 else 12
        for n in tune:
            if not is_psg(n[3]) and 'timpani' not in lines[n[3]] and 'glocken' not in lines[n[3]]:
                key = n[4] + up
                while key < 40:     # a horn has no lower notes
                    key += 12
                add(ch, n[0], key, n[1] - n[0], n[5] * .8)
    if len(marks) == 2:
        out = second_round(o, out, tpq, bar, marks, who, lines, drums, slot)
    kit = {**({35: 36, 80: 54, 81: 46, 82: 54} if source.startswith('rg_') else {}), **o.get('kit', {})}    # the drums of KANTO lie on other keys
    if kit and drum_tr is not None:
        out = [e[:4] + (kit.get(e[4], e[4]),) + e[5:] if e[2] == drum_tr and e[3] in (8, 9) else e for e in out]
    # ---- write
    chans = {}
    for e in sorted(out, key=lambda e: e[:2]):
        chans.setdefault(e[2], []).append(e)
    # the original bass is quieter now that it has more to say
    trk = b''
    for c, (tr, es) in enumerate(sorted(chans.items())):
        d, last = b'', 0
        for t, _, _, k, a, b in es:
            if k == 'm':
                if a in (0x2F,):
                    continue
                if a == 81:
                    b = int(int.from_bytes(b, 'big') / o.get('tempo', 1.0)).to_bytes(3, 'big')
                m = bytes([255, a]) + varlen(len(b)) + b
            else:
                m = bytes([k << 4 | c & 15, a]) + (b'' if k in (12, 13) else bytes([b]))
            d += varlen(t - last) + m
            last = t
        d += b'\0\xff\x2f\0'
        trk += b'MTrk' + struct.pack('>I', len(d)) + d
    open('sound/songs/midi/mus_%s.mid' % song, 'wb').write(b'MThd' + struct.pack('>IHHH', 6, 1, len(chans), tpq) + trk)
    open('sound/voicegroups/remix_%s.inc' % song, 'w').write('voice_group remix_%s\n' % song + '\n'.join(lines[:128]) + '\n')
    register(['mus_' + song], '-E -R50 -G_remix_%s -V%03d%s' % (song, o['vol'], ' -P1' if song.startswith(('vs_', 'tm_vs_')) else ''))


def main():
    only = sys.argv[1:]
    more_voices()
    for song, o in SONGS.items():
        if not only or song in only:
            remix(song, o)
    p = 'sound/voice_groups.inc'
    t = open(p).read().rstrip('\n')
    for song in SONGS:
        l = '.include "sound/voicegroups/remix_%s.inc"' % song
        if l not in t:
            t += '\n' + l
    open(p, 'w').write(t + '\n')
    print(len(SONGS), 'remixes')


if __name__ == '__main__':
    main()
