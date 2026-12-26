"""Tourmaline: what the game knows about its POKeMON and moves, read from the C sources (used by make_trainers.py).
   load() gives (species, moves); the result is kept in build/tourmaline_gamedata.json until a source changes."""
import glob
import json
import os
import re
import subprocess

CACHE = 'build/tourmaline_gamedata.json'
FLAGS = '-iquote include -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DEMERALD=1 -std=gnu17 -w'.split()


def pre(path):
    return subprocess.run(['arm-none-eabi-gcc', '-E', '-P', *FLAGS, path], check=True, capture_output=True, text=True).stdout


def ternary(text):
    """the preprocessor leaves a ? b : c behind; returns the branch that counts"""
    text = text.strip()
    while text.startswith('(') and text.endswith(')') and balanced(text[1:-1]):
        text = text[1:-1].strip()
    d = 0
    for i, c in enumerate(text):
        d += (c == '(') - (c == ')')
        if c == '?' and d == 0:
            cond, rest, n, e = text[:i].strip(), text[i + 1:], 0, 0
            for j, k in enumerate(rest):
                e += (k == '(') - (k == ')')
                n += (k == '?' and e == 0)
                if k == ':' and e == 0:
                    if n == 0:
                        m = re.fullmatch(r'[\d\s()<>=!&|]+', cond)
                        return ternary(rest[:j] if m and eval(cond.replace('&&', ' and ').replace('||', ' or ')) else rest[j + 1:])
                    n -= 1
    return text


def balanced(text):
    d = 0
    for c in text:
        d += (c == '(') - (c == ')')
        if d < 0:
            return False
    return d == 0


def num(text):
    m = re.match(r'-?\d+', ternary(text))
    return int(m.group(0)) if m else 0


def field(body, name, default='0'):
    m = re.search(r'\.%s = (.+?),\s*(?=\n|\.|$)' % name, body)
    return m.group(1) if m else default


def choose(text):
    m = re.search(r'[A-Z]\w+', ternary(text))
    return m.group(0) if m else ''


def entries(text, table, prefix):
    i = re.search(table, text).start()
    end = text.index('\n};', i)
    parts = re.split(r'\n\s*\[(%s\w+)\] =\s*\n?' % prefix, text[i:end])
    return zip(parts[1::2], parts[2::2])


def build():
    text = pre('src/pokemon.c')
    levelup = {n: [(int(l), m[5:]) for m, l in re.findall(r'\.move = (MOVE_\w+), \.level = (\d+)', b)]
               for n, b in re.findall(r'\b(s\w+LevelUpLearnset)\[\] = \{(.*?)\};', text, re.S)}
    teach = {n: re.findall(r'MOVE_(\w+)', b.replace('MOVE_UNAVAILABLE', '')) for n, b in re.findall(r'\b(s\w+(?:TeachableLearnset|EggMoveLearnset))\[\] = \{(.*?)\};', text, re.S)}
    learnables = json.load(open('src/data/pokemon/all_learnables.json'))
    forms = {n: [(t, i) for t, i in re.findall(r'MEGA_EVOLUTION_ITEM,\s*SPECIES_(\w+),\s*ITEM_(\w+)', b) if '_MEGA' in t]
             for n, b in re.findall(r'\b(s\w+FormChangeTable)\[\] =\s*\{(.*?)\n?\};', text, re.S)}
    species = {}
    for name, b in entries(text, r'const struct SpeciesInfo gSpeciesInfo\[\] =', 'SPECIES_'):
        n = name[8:]
        if '.speciesName' not in b or '.types = ' not in b:
            continue
        lv = re.search(r'\.levelUpLearnset = (\w+)', b)
        t = re.search(r'\.teachableLearnset = (\w+)', b)
        e = re.search(r'\.eggMoveLearnset = (\w+)', b)
        types = list(dict.fromkeys(re.findall(r'TYPE_(\w+)', re.search(r'\.types = \{(.*?)\}', b).group(1))))
        ab = [choose(x)[8:] for x in re.search(r'\.abilities = \{(.*?)\}', b).group(1).split(',')]
        evo = []
        m = re.search(r'\.evolutions = (?:\(const struct Evolution\[\]\) )?\{(.*?)\n\s*\.\w+ =|\.evolutions = (.*)', b, re.S)
        if '.evolutions = ' in b:
            chunk = b[b.index('.evolutions = '):]
            chunk = chunk[:chunk.find('EVOLUTIONS_END')]
            evo = [(k, p.strip(), s) for k, p, s in re.findall(r'\{\s*(EVO_\w+), ([^,]+), SPECIES_(\w+)', chunk)]
        species[n] = dict(name=re.search(r'\.speciesName = _\("(.*?)"\)', b).group(1), types=types, abilities=[a for a in ab if a and a != 'NONE'],
                          stats=[num(field(b, 'base' + s)) for s in ('HP', 'Attack', 'Defense', 'SpAttack', 'SpDefense', 'Speed')],
                          level=levelup.get(lv.group(1), []) if lv else [], teach=sorted(set((teach.get(t.group(1), []) if t else []) + learn(learnables, n))),
                          egg=teach.get(e.group(1), []) if e else [], evo=evo, gender=field(b, 'genderRatio'),
                          mega=forms.get((re.search(r'\.formChangeTable = (\w+)', b) or [0, ''])[1], []),
                          flags=re.findall(r'\.(is\w+) = (?:TRUE|1)', b))
    text = pre('src/move.c')
    moves = {}
    for name, b in entries(text, r'gMovesInfo\[[^\]]*\] =', 'MOVE_'):
        moves[name[5:]] = dict(name=(re.search(r'\.name = COMPOUND_STRING\("(.*?)"\)', b) or [0, ''])[1], power=num(field(b, 'power')), type=choose(field(b, 'type'))[5:],
                               cat=choose(field(b, 'category'))[16:], acc=num(field(b, 'accuracy')), effect=choose(field(b, 'effect'))[7:], prio=num(field(b, 'priority')),
                               strikes=num(field(b, 'strikeCount', '1')), side=re.findall(r'MOVE_EFFECT_(\w+)', b), selfHit=bool(re.search(r'\.self = (TRUE|1)', b)), pp=num(field(b, 'pp')),
                               flags=re.findall(r'\.(\w+Move|makesContact|explosion|multiHit|alwaysCriticalHit) = (?:TRUE|1)', b))
    # a form without own lists takes those of its species
    names = dict(re.findall(r'\bSPECIES_(\w+)\s*=\s*SPECIES_(\w+)', open('include/constants/species.h').read()) + re.findall(r'#define SPECIES_(\w+)\s+SPECIES_(\w+)', open('include/constants/species.h').read()))
    return dict(species=species, moves=moves, alias={a: b for a, b in names.items() if a not in species and b in species})


def learn(learnables, n):
    return [m[5:] for m in learnables.get(n, [])]


def load():
    src = ['include/config/pokemon.h', 'include/config/battle.h', 'src/data/pokemon/all_learnables.json', 'src/data/moves_info.h', __file__] + glob.glob('src/data/pokemon/**/*.h', recursive=True)
    if not os.path.exists(CACHE) or os.path.getmtime(CACHE) < max(map(os.path.getmtime, src)):
        os.makedirs('build', exist_ok=True)
        json.dump(build(), open(CACHE, 'w'))
    d = json.load(open(CACHE))
    return d['species'], d['moves'], d['alias']


if __name__ == '__main__':
    s, m, a = load()
    print('names for forms:', a)
    print(len(s), 'species', len(m), 'moves')
    for n in ('LEAVANNY', 'STAGLADE', 'MAREEP_ETERNIA', 'ZIGZAGOON'):
        print(n, {k: (v if k not in ('teach', 'level') else (len(v), v[-3:])) for k, v in s[n].items()})
    for n in ('LEAF_BLADE', 'SWORDS_DANCE', 'ICE_PUNCH', 'EXPLOSION', 'BITE', 'SILK_SNARE'):
        print(n, m[n])
    print('no level list:', [n for n in s if not s[n]['level']][:60])
    print('no power, not status:', [n for n in m if m[n]['cat'] != 'STATUS' and not m[n]['power']][:80])
