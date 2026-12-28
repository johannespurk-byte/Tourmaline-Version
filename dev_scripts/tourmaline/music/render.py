#!/usr/bin/env python3
"""Tourmaline: renders songs to audio files, with the instruments of the game (a small model of the GBA sound driver).
   python3 dev_scripts/tourmaline/music/render.py OUTDIR [-s SECONDS] [-w] mus_tm_vs_trainer mus_level_up ...
   Writes OUTDIR/<song>.mp3 (needs ffmpeg; -w = .wav) and prints loudness, peak and the most voices at once."""
import os
import re
import struct
import subprocess
import sys
import wave
import numpy as np

RATE = 26758
FPS = 59.7275
VG = 'sound/voicegroups/'
_samples, _groups, _splits = {}, {}, {}


def sample(name):
    if name not in _samples:
        d = open('sound/direct_sound_samples/%s.wav' % name, 'rb').read()
        i, rate, loop, pitch, end, data = 12, 13379, None, None, None, b''
        while i < len(d) - 8:
            t, l = d[i:i + 4], struct.unpack('<I', d[i + 4:i + 8])[0]
            b = d[i + 8:i + 8 + l]
            if t == b'fmt ':
                rate = struct.unpack('<I', b[4:8])[0]
            elif t == b'smpl':
                if struct.unpack('<I', b[28:32])[0]:
                    loop = struct.unpack('<II', b[44:52])
            elif t == b'agbp':
                pitch = struct.unpack('<I', b)[0] / 1024
            elif t == b'data':
                data = b
            i += 8 + l + (l & 1)
        _samples[name] = ((np.frombuffer(data, np.uint8).astype(np.float32) - 128) / 128, pitch or rate, loop)
    return _samples[name]


def group(name):
    """the 128 voices of a voice group: lists of the words of their lines"""
    if name not in _groups:
        text = None
        for d in ('', 'drumsets/', 'keysplits/'):
            for f in sorted(os.listdir(VG + d)):
                if f.endswith('.inc'):
                    t = open(VG + d + f).read()
                    if re.search(r'^voice_group %s\b' % re.escape(name), t, re.M):
                        text = t
        lines = text.split('voice_group ' + name, 1)[1].split('\n')
        first = int(lines[0].split(',')[1]) if ',' in lines[0] else 0
        out = [None] * first
        for l in lines[1:]:
            if l.startswith('voice_group'):
                break
            l = l.split('@')[0].strip()
            if l:
                a = l.split(None, 1)
                out.append([a[0]] + [x.strip() for x in a[1].split(',')])
        _groups[name] = out
    return _groups[name]


def split(name):
    if not _splits:
        for m in re.finditer(r'keysplit (\w+)(?:, (\d+))?\n((?:\s+split .*\n)+)', open('sound/keysplit_tables.inc').read()):
            tab, k = {}, int(m[2] or 0)
            for v, e in re.findall(r'split (\d+), (\d+)', m[3]):
                for n in range(k, int(e) + 1):
                    tab[n] = int(v)
                k = int(e) + 1
            _splits['keysplit_' + m[1]] = tab
    return _splits[name]


def adsr_ds(a, d, s, r, n_on, n):
    """envelope of a sampled voice, one value per frame"""
    v, st, out = 0, 'a', []
    for f in range(n):
        if f >= n_on and st != 'r':
            st = 'r'
        if st == 'a':
            v += a
            if v >= 255:
                v, st = 255, 'd'
        elif st == 'd':
            v = v * d // 256
            if v <= s:
                v, st = s, 's'
        elif st == 'r':
            v = v * r // 256
        out.append(v / 255)
        if st in 'rds' and v == 0:
            out += [0] * (n - len(out))
            break
    return np.array(out[:n], np.float32)


def adsr_psg(a, d, s, r, n_on, n):
    v, st, out, c = 0.0 if a else 15.0, 'a' if a else 'd', [], 0
    for f in range(n):
        if f >= n_on and st != 'r':
            st = 'r'
        if st == 'a':
            v += 15 / (a * 1.0)
            if v >= 15:
                v, st = 15, 'd'
        elif st == 'd':
            v -= 1 / d if d else 15
            if v <= s:
                v, st = s, 's'
        elif st == 'r':
            v = max(0, v - (1 / r if r else 15))
        out.append(max(0, v) / 15)
    return np.array(out, np.float32)


def noise_table():
    r, out = 0x7FFF, []
    for _ in range(32767):
        b = r & 1
        r >>= 1
        if b:
            r ^= 0x6000
        out.append(1 if b else -1)
    return np.array(out, np.float32)


NOISE = noise_table()


def voice(line, key, dur, vel, bend=None):
    """-> samples, pan of the instrument (None = pan of the track). dur in seconds"""
    kind, rest = line[0], line[1:]
    if kind == 'voice_keysplit_all':
        g = group(rest[0].replace('voicegroup_', ''))
        return voice(g[key], None, dur, vel) if key < len(g) and g[key] else (None, None)
    if kind == 'voice_keysplit':
        return voice(group(rest[0].replace('voicegroup_', ''))[split(rest[1])[key]], key, dur, vel, bend)
    n_on = max(1, int(dur * FPS))
    if kind.startswith('voice_directsound'):
        base, pan, name = int(rest[0]), int(rest[1]), rest[2].replace('DirectSoundWaveData_', '')
        a, d, s, r = map(int, rest[3:7])
        data, pitch, loop = sample(name)
        k = base if key is None else key
        f = pitch if 'no_resample' in kind else pitch * 2 ** ((k - 60) / 12)
        n = n_on + (int(np.log(1 / 255) / np.log(max(r, 1) / 256)) + 2 if r < 256 else 60)
        n = min(n, n_on + 200)
        env = adsr_ds(a, d, s, r, n_on, n)
        N = int(n / FPS * RATE)
        pos = np.arange(N) * f / RATE
        L = len(data)
        if loop:
            ls, le = loop[0], min(loop[1] + 1, L)
            pos = np.where(pos >= le, ls + (pos - ls) % (le - ls), pos)
        else:
            pos = pos[pos < L - 1]
        w = np.interp(pos, np.arange(L), data)
        g = 1.0
    else:
        base = int(rest[0])
        k = base if key is None else key
        a, d, s, r = map(int, rest[-4:])
        n = n_on + (r * 15 + 2 if r else 1)
        env = adsr_psg(a, d, s, r, n_on, n)
        N = int(n / FPS * RATE)
        hz = 440 * 2 ** ((k - 69) / 12)
        ph = np.arange(N) * hz / RATE
        if 'square' in kind:
            duty = [.125, .25, .5, .75][int(rest[-5]) & 3]
            w = np.where(ph % 1 < duty, 1.0, -1.0) - (2 * duty - 1)
            # soften the edges: no aliasing in the preview
            w = np.convolve(w, [.25, .5, .25], 'same')
        elif 'wave' in kind:
            m = re.search(r'Data_(\d+)', ' '.join(rest))
            b = open('sound/programmable_wave_samples/%02d.pcm' % int(m[1]), 'rb').read()
            t = np.array([x for c in b for x in (c >> 4, c & 15)], np.float32) / 7.5 - 1
            w = np.interp(ph % 1 * 32, np.arange(33), np.append(t, t[0]))
        else:
            step = 2 ** ((k - 60) / 12) * 4096 * 2 / RATE
            w = NOISE[(np.arange(N) * step * 2).astype(int) % 32767]
        g, pan = .30, 0
    N = len(w)
    e = np.interp(np.arange(N) / RATE * FPS, np.arange(len(env)), env)
    return (w * e * g * vel).astype(np.float32), (pan & 127 if pan >= 128 else pan or None)


def parse(p):
    d = open(p, 'rb').read()
    n, tpq = struct.unpack('>HH', d[10:14])
    o = 14
    ev = []
    for tr in range(n):
        L = struct.unpack('>I', d[o + 4:o + 8])[0]
        b = d[o + 8:o + 8 + L]
        o += 8 + L
        i = t = run = 0

        def vl(i):
            v = 0
            while True:
                c = b[i]
                i += 1
                v = v << 7 | c & 127
                if c < 128:
                    return v, i
        while i < len(b):
            dt, i = vl(i)
            t += dt
            s = b[i]
            if s == 255:
                l, j = vl(i + 2)
                ev.append((t, 0, tr, 'm', b[i + 1], b[j:j + l]))
                i = j + l
            elif s in (240, 247):
                l, j = vl(i + 1)
                i = j + l
            else:
                if s >= 128:
                    run, i = s, i + 1
                k = run >> 4
                if k in (12, 13):
                    ev.append((t, 1, tr, k, b[i], 0))
                    i += 1
                else:
                    ev.append((t, 2 if k == 8 or k == 9 and b[i + 1] == 0 else 1 if k != 9 else 3, tr, k, b[i], b[i + 1]))
                    i += 2
    return tpq, sorted(ev, key=lambda e: e[:2])


def cfg(song):
    l = re.search(r'^%s\.mid:(.*)$' % song, open('sound/songs/midi/midi.cfg').read(), re.M)[1]
    return re.search(r'-G_?(\w+)', l)[1], int(re.search(r'-V(\d+)', l)[1])


def notes(song):
    """-> list of (start s, length s, track, program, key, velocity, volume, pan), loop start, loop end (s)"""
    tpq, ev = parse('sound/songs/midi/%s.mid' % song)
    t0 = last = 0
    spq = .5
    st, on, out, loop = {}, {}, [], [None, None]
    for t, _, tr, k, a, b in ev:
        now = t0 + (t - last) * spq / tpq
        t0, last = now, t
        s = st.setdefault(tr, dict(p=0, v=127, pan=64, x=127))
        if k == 'm':
            if a == 81:
                spq = int.from_bytes(b, 'big') / 1e6
            elif a in (1, 6, 7) and b in (b'[', b']'):
                loop[b == b']'] = now
        elif k == 12:
            s['p'] = a
        elif k == 11 and a in (7, 10, 11):
            s[{7: 'v', 10: 'pan', 11: 'x'}[a]] = b
        elif k == 9 and b:
            on[tr, a] = (now, s['p'], b, s['v'], s['pan'])
        elif k in (8, 9) and (tr, a) in on:
            n = on.pop((tr, a))
            out.append((n[0], now - n[0], tr, n[1], a, n[2], n[3], n[4]))
    return out, loop


def render(song, seconds=None, track=None):
    vg, vol = cfg(song)
    ns, loop = notes(song)
    if track is not None:
        ns = [n for n in ns if n[2] == track]
    if seconds and loop[1] and seconds > loop[1]:
        step, k = loop[1] - loop[0], 1
        add = []
        while loop[1] + (k - 1) * step < seconds:
            add += [(n[0] + k * step,) + n[1:] for n in ns if n[0] >= loop[0]]
            k += 1
        ns += add
    if seconds:
        ns = [n for n in ns if n[0] < seconds]
    end = max(n[0] + n[1] for n in ns) + 1.5
    mix = np.zeros((int(end * RATE) + RATE * 4, 2), np.float32)
    g = group(vg)
    live, missing = [], set()
    for s, d, tr, prog, key, vel, v, pan in ns:
        w, p = voice(g[prog], key, d, vel / 127 * v / 127 * vol / 127)
        if w is None:
            missing.add((prog, key))
            continue
        p = pan if p is None else p
        i = int(s * RATE)
        w = w[:len(mix) - i]
        mix[i:i + len(w), 0] += w * min(1, (127 - p) / 64)
        mix[i:i + len(w), 1] += w * min(1, p / 64)
        if g[prog][0] in ('voice_directsound', 'voice_keysplit', 'voice_keysplit_all', 'voice_directsound_no_resample'):
            live += [(s, 1), (s + len(w) / RATE, -1)]
    # the reverb of the driver: a faint echo, about 7 frames late
    k = int(RATE * 7 / FPS)
    for _ in range(1):
        mix[k:] += mix[:-k] * .12
    n = most = 0
    for _, x in sorted(live):
        n += x
        most = max(most, n)
    mix = mix[:int((seconds or end) * RATE)] * .5
    if missing:
        print('  %s: no instrument for %s' % (song, sorted(missing)))
    return mix, most, loop


def main():
    a = sys.argv[1:]
    out = a.pop(0)
    sec, wav = None, '-w' in a
    if '-s' in a:
        i = a.index('-s')
        sec = float(a[i + 1])
        del a[i:i + 2]
    os.makedirs(out, exist_ok=True)
    solo = '-t' in a
    for song in [x for x in a if x not in ('-w', '-t')]:
        if solo:  # how loud every track is on its own
            tr = sorted({n[2] for n in notes(song)[0]})
            print(song, ' '.join('%d:%.3f' % (k, np.sqrt((render(song, sec, k)[0] ** 2).mean())) for k in tr))
            continue
        mix, most, loop = render(song, sec)
        rms = np.sqrt((mix ** 2).mean())
        print('%-32s %5.1f s  rms %.3f  peak %.2f  voices %d  loop %s' % (song, len(mix) / RATE, rms, abs(mix).max(), most,
              '%.1f-%.1f' % tuple(loop) if loop[1] else '-'))
        if sec:
            f = np.minimum(1, np.arange(len(mix), 0, -1) / (RATE * 3))[:, None]
            mix = mix * f
        mix = mix * min(2.5, .95 / max(1e-6, abs(mix).max()))
        p = '%s/%s.wav' % (out, song)
        with wave.open(p, 'wb') as f:
            f.setnchannels(2)
            f.setsampwidth(2)
            f.setframerate(RATE)
            f.writeframes((np.clip(mix, -1, 1) * 32767).astype('<i2').tobytes())
        if not wav:
            subprocess.run(['ffmpeg', '-y', '-loglevel', 'error', '-i', p, '-b:a', '128k', p[:-4] + '.mp3'], check=True)
            os.remove(p)


if __name__ == '__main__':
    main()
