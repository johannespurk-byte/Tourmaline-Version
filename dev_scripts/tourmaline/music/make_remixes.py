#!/usr/bin/env python3
"""Tourmaline: remixes of the music of Emerald. The tunes stay as they are (music/emerald/ holds the untouched files);
   new are the drums, the bass, a guitar or synthesiser that follows the bass, and a second voice for the melody.
   Every remix gets a voice group of its own (remix_...): the instruments of the original plus the new ones."""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..'))
from render import parse  # noqa: E402
from arranger import GROOVES, KICK, SNARE, HAT, OHAT, CRASH  # noqa: E402
from songs import register  # noqa: E402

FILLER = 'voice_square_1 60, 0, 0, 2, 0, 0, 15, 0'
DS = '\tvoice_directsound 60, 0, DirectSoundWaveData_%s, %s'
NEW = {'power': DS % ('tm_i_power', '255, 253, 200, 150'), 'chug': DS % ('tm_i_chug', '255, 0, 255, 120'), 'saw': DS % ('tm_i_saw', '255, 251, 190, 130'),
       'brass': DS % ('tm_i_brass', '200, 251, 200, 140'), 'epiano': DS % ('sd90_classical_detuned_ep1_high', '255, 252, 60, 165')}
BASS = DS % ('tm_i_bass', '255, 250, 190, 120')
# song -> (kind, groove, tempo in %, second voice, volume)
ROCK = dict(chords='power', second='brass', groove='drive', vol=66)
DANCE = dict(chords='saw', second='saw', groove='dance', vol=66)
SOFT = dict(chords='epiano', second=None, groove='funk', vol=74)
SONGS = {
    'vs_wild': ROCK, 'vs_trainer': ROCK, 'vs_rival': dict(ROCK, groove='punk'), 'vs_gym_leader': ROCK, 'vs_elite_four': dict(ROCK, groove='gallop'),
    'vs_champion': ROCK, 'vs_aqua_magma': dict(ROCK, groove='rush'), 'vs_aqua_magma_leader': dict(ROCK, groove='gallop'),
    'vs_frontier_brain': dict(ROCK, groove='drive'), 'vs_kyogre_groudon': dict(ROCK, groove='gallop'), 'vs_rayquaza': dict(ROCK, groove='metal'),
    'vs_regi': dict(DANCE, groove='dance'), 'vs_mew': DANCE,
    'encounter_aqua': dict(ROCK, groove='funk'), 'encounter_brendan': dict(ROCK, groove='drive'), 'encounter_may': dict(DANCE, groove='drive'), 'encounter_champion': ROCK, 'encounter_cool': dict(ROCK, groove='drive'),
    'encounter_elite_four': dict(ROCK, groove='half'), 'encounter_female': SOFT, 'encounter_girl': dict(SOFT, groove='dance'), 'encounter_hiker': dict(ROCK, groove='march', chords='chug'),
    'encounter_intense': dict(ROCK, groove='gallop'), 'encounter_interviewer': dict(DANCE, groove='funk'), 'encounter_magma': dict(ROCK, groove='metal'),
    'encounter_male': dict(ROCK, groove='punk'), 'encounter_rich': dict(SOFT, groove='soft'), 'encounter_suspicious': dict(SOFT, groove='half', chords='chug'),
    'encounter_swimmer': dict(DANCE, groove='dance', chords='epiano'), 'encounter_twins': dict(SOFT, groove='dance'),
    'victory_wild': dict(ROCK, groove='drive'), 'victory_trainer': dict(ROCK, groove='drive'), 'victory_gym_leader': dict(ROCK, groove='drive'),
    'victory_league': ROCK, 'victory_aqua_magma': dict(ROCK, groove='funk'), 'caught': dict(ROCK, groove='drive'),
    'gym': dict(ROCK, groove='march', chords='chug', second=None), 'poke_center': dict(SOFT, groove='soft'), 'poke_mart': dict(SOFT, groove='dance'),
    'sailing': dict(SOFT, groove='dance'), 'surf': dict(SOFT, groove='none'), 'cycling': dict(ROCK, groove='punk'),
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


def remix(song, o):
    tpq, ev = parse('%s/emerald/mus_%s.mid' % (HERE, song))
    vg, _ = original_cfg(song)
    lines = [l.rstrip() for l in open('sound/voicegroups/%s.inc' % vg).read().split('\n')[1:] if 'voice_' in l]
    lines += ['\t' + FILLER] * (128 - len(lines))
    used = {e[4] for e in ev if e[3] == 12}
    free = [i for i in range(127, 0, -1) if FILLER in lines[i] and i not in used]
    slot = {}
    for n in ('power', 'chug', 'saw', 'brass', 'epiano'):
        slot[n] = free.pop()
        lines[slot[n]] = NEW[n]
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
            for q in range(16):
                x = b + q * S
                if not playing or x < start or x >= end:
                    continue
                fill = i % 8 == 7 and q >= 12
                if fill:
                    add(drum_tr, x, (SNARE, SNARE, 47, 43)[q - 12], S, base * (.8 + .1 * (q - 12)))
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
    # ---- the guitar (or synthesiser) plays what the bass plays, two octaves of power chords
    if o['chords'] and room > 0:
        room -= 1
        out += [(0, 1, ch, 11, 7, {'power': 62, 'chug': 84, 'saw': 58, 'epiano': 76}[o['chords']]), (0, 1, ch, 11, 10, 92), (0, 1, ch, 11, 33, 20), (0, 1, ch, 12, slot[o['chords']], 0)]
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
                add(ch, n[0] + (2 * S if l >= tpq and o['chords'] == 'epiano' else 0), key + 12, 2 * S - 1, 92)
                add(ch, n[0] + (2 * S if l >= tpq and o['chords'] == 'epiano' else 0), key + 19, 2 * S - 1, 80)
        ch += 1
    # ---- a second voice: the melody an octave lower (or higher, if it is deep)
    if o['second'] and room > 0 and mel_tr is not None:
        out += [(0, 1, ch, 11, 7, 74), (0, 1, ch, 11, 10, 40), (0, 1, ch, 11, 33, 25), (0, 1, ch, 12, slot[o['second']], 0)]
        tune = of(mel_tr)
        up = -12 if sum(n[4] for n in tune) / len(tune) > 66 else 12
        for n in tune:
            if not is_psg(n[3]) and 'timpani' not in lines[n[3]] and 'glocken' not in lines[n[3]]:
                add(ch, n[0], n[4] + up, n[1] - n[0], n[5] * .8)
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
    register(['mus_' + song], '-E -R50 -G_remix_%s -V%03d%s' % (song, o['vol'], ' -P1' if song.startswith('vs_') else ''))


def main():
    only = sys.argv[1:]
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
