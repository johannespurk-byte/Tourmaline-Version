#!/usr/bin/env python3
"""Tourmaline: makes all battle, encounter and victory songs equally loud. Renders every song, measures it and writes its -V number to
   volumes.json (songs.py reads it) and to midi.cfg.   python3 dev_scripts/tourmaline/music/level.py [songs ... | world]"""
import json
import os
import re
import sys
from multiprocessing import Pool

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
CFG = 'sound/songs/midi/midi.cfg'
GOAL = .145
WORLD = .105      # places, houses, riding: a little quieter than a battle


def measure(song):
    from render import render
    try:
        mix, _, _ = render(song, 60)
    except Exception as e:
        return song, None, repr(e)
    # the loud half counts: a quiet beginning does not make a song louder
    n = len(mix) // 30
    parts = sorted(float((mix[i * n:(i + 1) * n] ** 2).mean()) for i in range(30))[12:]
    return song, float(np.sqrt(np.mean(parts))), float(abs(mix).max())


def main():
    cfg = open(CFG).read()
    from place_themes import PLACES
    world = {s.get('name', 'mus_tm_' + n) for n, s in PLACES.items() if not s.get('loud')} | {'mus_poke_center', 'mus_poke_mart', 'mus_gym'}
    have = re.findall(r'^\tsong (\w+)', open('sound/song_table.inc').read(), re.M)
    songs = sorted(world | {'mus_title', 'mus_tm_raid_lobby'}) if sys.argv[1:] == ['world'] else sys.argv[1:] or [s for s in have if re.match(r'mus_(tm_vs|tm_enc|tm_victory|vs_|encounter_|victory_|caught$)', s) and re.search(r'^%s\.mid:' % s, cfg, re.M)]
    p = HERE + '/volumes.json'
    vol = json.load(open(p)) if os.path.exists(p) else {}
    with Pool(4) as pool:
        for song, rms, peak in pool.imap(measure, songs):
            if rms is None:
                print(song, 'cannot be rendered:', peak)
                continue
            old = int(re.search(r'^%s\.mid:.*-V(\d+)' % song, cfg, re.M)[1])
            goal = WORLD if song in world else GOAL
            new = max(36, min(120, round(old * (goal / max(rms, .01)) ** .85)))
            vol[song] = new
            cfg = re.sub(r'(?m)^(%s\.mid:.*-V)\d+' % song, lambda m: m[1] + '%03d' % new, cfg)
            if abs(new - old) > 12:
                print('%-32s %.3f  V %d -> %d' % (song, rms, old, new))
    json.dump(vol, open(p, 'w'), indent=0, sort_keys=True)
    open(CFG, 'w').write(cfg)


if __name__ == '__main__':
    main()
