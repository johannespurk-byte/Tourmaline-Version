#!/usr/bin/env python3
"""Tourmaline: writes all battle and encounter themes: the tunes of themes.py in the styles of styles.py. Run from the main folder of the game."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from arranger import write_voices  # noqa: E402
from forms import Song  # noqa: E402
from styles import style  # noqa: E402
import themes  # noqa: E402


def main():
    from songs import register
    only = sys.argv[1:]
    write_voices()
    guests, enc = themes.guests()
    names = []
    from make_remixes import SONGS as REMIXES     # the villains and the rivals play remixes of the main games
    remixed = {n[3:] for n in REMIXES if n.startswith('tm_')}
    for name, spec in {**themes.THEMES, **guests}.items():
        if 'vs_' + name in remixed:
            continue
        names.append('mus_tm_vs_' + name)
        if not only or name in only:
            t = Song(names[-1], style(name, spec))
            t.build()
            if only:
                q = lambda c: ' '.join('%d%s' % x for p in c for x in (p if p[0] != p[1] else p[:1]))
                print(name, '| A', q(t.chords[0]), '| B', q(t.chords[1]))
    for name, spec in {**{n: dict(themes.THEMES[n], **s) for n, s in themes.ENCOUNTERS.items()}, **enc}.items():
        if 'enc_' + name in remixed:
            continue
        names.append('mus_tm_enc_' + name)
        if not only or name in only:
            Song(names[-1], style(name, spec)).encounter()
    register(names, '-E -R50 -G_tourmaline_v5 -V068')
    print(len(names), 'battle and encounter themes')


if __name__ == '__main__':
    main()
