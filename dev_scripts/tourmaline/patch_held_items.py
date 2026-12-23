# Tourmaline: wild Pokémon without held items now carry battle items.
# itemCommon (50 %): the item that boosts their main type.
# itemRare (5 %): a competitive item that fits their role (fully evolved),
# or an Eviolite (Pokémon that can still evolve).
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from species_lib import Data

TYPE_ITEM = {
    'NORMAL': 'SILK_SCARF', 'FIRE': 'CHARCOAL', 'WATER': 'MYSTIC_WATER', 'GRASS': 'MIRACLE_SEED',
    'ELECTRIC': 'MAGNET', 'ICE': 'NEVER_MELT_ICE', 'FIGHTING': 'BLACK_BELT', 'POISON': 'POISON_BARB',
    'GROUND': 'SOFT_SAND', 'FLYING': 'SHARP_BEAK', 'PSYCHIC': 'TWISTED_SPOON', 'BUG': 'SILVER_POWDER',
    'ROCK': 'HARD_STONE', 'GHOST': 'SPELL_TAG', 'DRAGON': 'DRAGON_FANG', 'DARK': 'BLACK_GLASSES',
    'STEEL': 'METAL_COAT', 'FAIRY': 'FAIRY_FEATHER', 'SOUND': 'THROAT_SPRAY',
}
items = open('include/constants/items.h').read()
for k, v in list(TYPE_ITEM.items()):
    if 'ITEM_' + v not in items:
        TYPE_ITEM[k] = 'SILK_SCARF'


def rare(stats, evolves):
    if evolves:
        return 'EVIOLITE'
    hp, atk, de, spe, spa, spd = stats
    if (hp + de + spd) / 3 > max(atk, spa) * 1.15:
        return 'LEFTOVERS' if hp >= max(de, spd) else ('ROCKY_HELMET' if de >= spd else 'ASSAULT_VEST')
    if atk >= spa:
        return 'CHOICE_SCARF' if spe >= 100 and atk < 110 else ('CHOICE_BAND' if spe < 70 else 'LIFE_ORB')
    return 'CHOICE_SPECS' if spe < 90 else 'LIFE_ORB'


d = Data()
n = 0
for name, sp in d.species.items():
    if sp.special or name.endswith('_GMAX') or '.itemCommon' in sp.text or '.itemRare' in sp.text:
        continue
    st, types = sp.stats, sp.types
    if None in st or not types or '.genderRatio' not in sp.text:
        continue
    common = TYPE_ITEM.get(types[0][5:], 'SILK_SCARF')
    r = rare(st, bool(sp.evolutions))
    add = '        .itemCommon = ITEM_%s,\n        .itemRare = ITEM_%s,\n' % (common, r)
    i = sp.text.index('        .genderRatio')
    sp.text = sp.text[:i] + add + sp.text[i:]
    n += 1
d.save()
print('held items for', n, 'species')
