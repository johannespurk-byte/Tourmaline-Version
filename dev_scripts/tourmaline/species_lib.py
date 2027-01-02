# Tourmaline: read and change species, learnset and move data of pokeemerald-expansion.
import glob
import re

SPECIES_GLOB = 'src/data/pokemon/species_info/gen_*_families.h'
NEW_MONS = ['src/data/pokemon/species_info/tourmaline_starters.h', 'src/data/pokemon/species_info/tourmaline_new_mons.h']
# their level-up and TM lists (used with Data(new=True))
NEW_LISTS = ['src/data/pokemon/tourmaline_starters_data.h', 'src/data/pokemon/tourmaline_new_mons_data.h']
LEVELUP = 'src/data/pokemon/level_up_learnsets/gen_9.h'
TEACHABLE = 'src/data/pokemon/teachable_learnsets.h'
MOVES = 'src/data/moves_info.h'

STATS = ['baseHP', 'baseAttack', 'baseDefense', 'baseSpeed', 'baseSpAttack', 'baseSpDefense']
FLAGS = ['isLegendary', 'isMythical', 'isRestrictedLegendary', 'isSubLegendary', 'isUltraBeast', 'isParadox',
         'isTotem', 'isMegaEvolution', 'isPrimalReversion', 'isUltraBurst', 'isTeraForm', 'isGigantamax']

# values of the macros in the species files; for '#if P_UPDATED_X >= GEN_N ... #else ...' the first one
MACROS = {}
DEFINE_RE = re.compile(r'^\s*#define (\w+) (.+)$', re.M)

BLOCK_RE = re.compile(r'^    \[SPECIES_(\w+)\] =\n    \{\n.*?^    \},\n', re.S | re.M)


def value(expr):
    """The value of a field: for 'P_UPDATED_X >= GEN_6 ? 90 : 85' the updated one."""
    expr = expr.strip()
    if '?' in expr:
        expr = expr.split('?', 1)[1].split(':', 1)[0]
    try:
        return int(expr.strip())
    except ValueError:
        return None


def paren_end(s, i):
    depth = 0
    for j in range(i, len(s)):
        if s[j] == '(':
            depth += 1
        elif s[j] == ')':
            depth -= 1
            if depth == 0:
                return j
    raise ValueError('unbalanced')


class Species:
    def __init__(self, name, path, text):
        self.name = name
        self.path = path
        self.text = text
        self.orig = text

    def stat(self, field):
        m = re.search(r'\.%s\s*=\s*([^,\n]+),' % field, self.text)
        if not m:
            return None
        expr = m.group(1).strip()
        if expr in MACROS:
            expr = MACROS[expr]
        return value(expr.strip('()'))

    @property
    def stats(self):
        return [self.stat(f) for f in STATS]

    def set_stats(self, values):
        for f, v in zip(STATS, values):
            self.text, n = re.subn(r'(\.%s\s*=\s*)[^,\n]+,' % f, lambda m: m.group(1) + str(v) + ',', self.text)
            assert n >= 1, (self.name, f)

    def _field(self, name):
        m = re.search(r'\.%s = (\w+),' % name, self.text)
        return MACROS.get(m.group(1)) if m else None

    @property
    def types(self):
        m = (re.search(r'\.types = MON_TYPES\(([^)]*)\)', self.text) or re.search(r'MON_TYPES\(([^)]*)\)', self._field('types') or '')
             or re.search(r'\{\s*([^}]*)\}', self._field('types') or ''))
        if not m:
            return None
        out = []
        for t in m.group(1).split(','):
            t = t.strip()
            if not t.startswith('TYPE_'):   # a macro like RALTS_FAMILY_TYPE2
                x = re.search(r'TYPE_\w+', MACROS.get(t, ''))
                t = x.group(0) if x else t
            out.append(t)
        return out

    def set_types(self, types):
        new = 'MON_TYPES(%s)' % ', '.join(types)
        self.text, n = re.subn(r'MON_TYPES\([^)]*\)', new, self.text)
        if n == 0:
            self.text, n = re.subn(r'\.types = \w+,', '.types = %s,' % new, self.text)
        assert n >= 1, self.name

    @property
    def abilities(self):
        m = re.search(r'\.abilities = \{\s*([^}]*)\}', self.text) or re.search(r'\{\s*([^}]*)\}', self._field('abilities') or '')
        if not m:
            return None
        return [a.strip() for a in m.group(1).split(',') if a.strip()]

    def set_abilities(self, abilities):
        new = '.abilities = { %s }' % ', '.join(abilities)
        self.text, n = re.subn(r'\.abilities = (\{[^}]*\}|\w+)', new, self.text)
        assert n >= 1, self.name

    def flag(self, f):
        return re.search(r'\.%s\s*=\s*TRUE' % f, self.text) is not None

    @property
    def special(self):
        return any(self.flag(f) for f in FLAGS)

    @property
    def evolutions(self):
        i = self.text.find('.evolutions = EVOLUTION(')
        if i < 0:
            return []
        j = paren_end(self.text, self.text.index('(', i))
        return re.findall(r'\{(EVO_\w+),\s*([^,]+),\s*SPECIES_(\w+)', self.text[i:j])

    def evo_text(self):
        i = self.text.find('.evolutions = EVOLUTION(')
        if i < 0:
            return None
        j = paren_end(self.text, self.text.index('(', i))
        return i, j + 1

    @property
    def levelup(self):
        m = re.search(r'\.levelUpLearnset = (s\w+LevelUpLearnset)', self.text)
        return m.group(1) if m else None

    @property
    def teachable(self):
        m = re.search(r'\.teachableLearnset = (s\w+TeachableLearnset)', self.text)
        return m.group(1) if m else None


class Data:
    def __init__(self, new=False):
        self.files = {}
        self.species = {}
        for path in sorted(glob.glob(SPECIES_GLOB)) + (NEW_MONS if new else []):
            s = open(path, encoding='utf-8').read()
            self.files[path] = s
            for m in DEFINE_RE.finditer(s):
                MACROS.setdefault(m.group(1), m.group(2).strip())
            for m in BLOCK_RE.finditer(s):
                self.species[m.group(1)] = Species(m.group(1), path, m.group(0))
        self.prevo = {}
        for sp in self.species.values():
            for _, _, target in sp.evolutions:
                self.prevo.setdefault(target, sp.name)
        self.levelup_text = open(LEVELUP, encoding='utf-8').read()
        self.levelup = {}
        for m in re.finditer(r'static const struct LevelUpMove (s\w+LevelUpLearnset)\[\] = \{(.*?)\n\};', self.levelup_text, re.S):
            self.levelup[m.group(1)] = [(int(a), b) for a, b in re.findall(r'LEVEL_UP_MOVE\(\s*(\d+),\s*(MOVE_\w+)\)', m.group(2))]
        self.levelup_add = {}
        tt = open(TEACHABLE, encoding='utf-8').read()
        self.list_file = {k: LEVELUP for k in self.levelup}
        if new:
            for path in NEW_LISTS:
                x = open(path, encoding='utf-8').read()
                tt += x
                for m in re.finditer(r'static const struct LevelUpMove (s\w+LevelUpLearnset)\[\] = \{(.*?)\n\};', x, re.S):
                    self.levelup[m.group(1)] = [(int(a), b) for a, b in re.findall(r'LEVEL_UP_MOVE\(\s*(\d+),\s*(MOVE_\w+)\)', m.group(2))]
                    self.list_file[m.group(1)] = path
        self.teach = {m.group(1): set(re.findall(r'MOVE_\w+', m.group(2)))
                      for m in re.finditer(r'static const u16 (s\w+TeachableLearnset)\[\] = \{(.*?)\};', tt, re.S)}
        self.moves = {}
        mt = open(MOVES, encoding='utf-8').read()
        for m in re.finditer(r'^    \[MOVE_(\w+)\] =\n    \{\n(.*?)^    \},\n', mt, re.S | re.M):
            body = m.group(2)

            def f(name, default=None):
                x = re.search(r'\.%s\s*=\s*([^,\n]+),' % name, body)
                return x.group(1).strip() if x else default
            power = value(f('power', '0')) or 0
            acc = value(f('accuracy', '0')) or 0
            cat = f('category', '')
            if '?' in cat:
                cat = cat.split('?', 1)[1].split(':', 1)[0].strip()
            typ = f('type', '')
            if '?' in typ:
                typ = typ.split('?', 1)[1].split(':', 1)[0].strip()
            self.moves['MOVE_' + m.group(1)] = dict(power=power, acc=acc, cat=cat, type=typ, effect=f('effect', ''))

    # ------------------------------------------------------------ queries
    def final(self, name, seen=None):
        sp = self.species[name]
        evos = [t for _, _, t in sp.evolutions if t in self.species]
        if not evos or (seen and name in seen):
            return name
        return self.final(evos[0], (seen or set()) | {name})

    def root(self, name):
        seen = set()
        while name in self.prevo and name not in seen:
            seen.add(name)
            name = self.prevo[name]
        return name

    def learns(self, sp):
        moves = set(m for _, m in self.levelup.get(sp.levelup, []))
        moves |= set(m for _, m in self.levelup_add.get(sp.levelup, []))
        moves |= self.teach.get(sp.teachable, set())
        return moves

    def add_levelup(self, sp, level, move):
        lst = sp.levelup
        if not lst or lst not in self.levelup or move not in self.moves:
            return False
        if move in set(m for _, m in self.levelup[lst]) | set(m for _, m in self.levelup_add.get(lst, [])):
            return False
        self.levelup_add.setdefault(lst, []).append((level, move))
        return True

    # ------------------------------------------------------------ write back
    def save(self):
        for sp in self.species.values():
            if sp.text != sp.orig:
                s = self.files[sp.path]
                assert s.count(sp.orig) == 1, sp.name
                self.files[sp.path] = s.replace(sp.orig, sp.text)
        for path, s in self.files.items():
            open(path, 'w', encoding='utf-8').write(s)
        s = self.levelup_text
        for lst, adds in self.levelup_add.items():
            m = re.search(r'static const struct LevelUpMove %s\[\] = \{(.*?)\n    LEVEL_UP_END\n\};' % lst, s, re.S)
            assert m, lst
            add = ''.join('\n    LEVEL_UP_MOVE(%2d, %s),' % (level, move) for level, move in sorted(adds))
            s = s[:m.end(1)] + add + s[m.end(1):]
        open(LEVELUP, 'w', encoding='utf-8').write(s)
