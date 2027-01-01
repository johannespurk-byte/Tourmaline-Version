"""Tourmaline: which wild POKeMON live where (called by make_maps.py; writes src/data/wild_encounters.json).
   Every place has its own inhabitants, and at night others than by day. Two rules:
     what stands in the grass fits to the place, and no common POKeMON of one place is common in the next one as well
     the forms of ETERNIA are not rare: this is their home
   LAND: twelve places with 20 20 10 10 10 10 5 5 4 4 1 1 per cent. SURF: 60 30 5 4 1.
   ROD: old rod 70 30, good rod 60 20 20, super rod 40 40 15 4 1.
   The level in brackets hardly matters: in the game it follows the strongest POKeMON of the player.
   NIGHT stands for the evening as well. No night = the same as by day."""
import json

FILE = 'src/data/wild_encounters.json'

SEA = dict(level=(12, 20), surf='TENTACOOL WINGULL MANTYKE WAILMER_ETERNIA LAPRAS',
           rod='MAGIKARP KRABBY / STARYU SPHEAL_ETERNIA REMORAID / CHINCHOU CORSOLA LUVDISC FEEBAS LAPRAS')
SOUTH_SEA = dict(level=(15, 22), surf='TENTACOOL FINNEON MAREANIE WAILMER_ETERNIA LAPRAS',
                 rod='MAGIKARP FINNEON / CORPHISH SHELLDER HORSEA / CARVANHA CLAUNCHER SKRELP MAREANIE DRATINI')

PLACES = {
    # meadows and the edge of the forest: what everybody finds on the first path
    'CORALIA_ISLE_TRAIL': ('CoraliaIsle_Trail', (5, 8), dict(
        day='FLETCHLING BUNEARY SHROOMISH SEEDOT COMBEE CATERPIE_ETERNIA MACHOP PICHU ARON_ETERNIA VULPIX EEVEE MUNCHLAX',
        night='HOOTHOOT ODDISH SHROOMISH SPINARAK GASTLY_ETERNIA CATERPIE_ETERNIA MACHOP CLEFFA HOUNDOUR VULPIX EEVEE MUNCHLAX'),
        dict(level=(8, 16), surf='PSYDUCK MARILL LOTAD WOOPER DRATINI', rod='MAGIKARP GOLDEEN / POLIWAG GOLDEEN WOOPER / POLIWHIRL SEAKING HORSEA FEEBAS DRATINI')),
    # the coast: wind, rocks and grass for sheep; at night everything comes that loves the light of the tower
    'CORALIA_ISLE_COAST': ('CoraliaIsle_Coast', (4, 7), dict(
        day='WINGULL SWABLU_ETERNIA SKITTY MAREEP ROLYCOLY_ETERNIA KRABBY GROWLITHE AZURILL HELIOPTILE TOGEPI RIOLU CASTFORM',
        night='SHINX MAREEP_ETERNIA VOLBEAT ILLUMISE ROLYCOLY_ETERNIA KRABBY GROWLITHE ELECTRIKE LITWICK CLEFAIRY RIOLU CASTFORM'), SEA),
    'CORALIA_ISLE_WEST_BEACH': ('CoraliaIsle_WestBeach', None, {}, SEA),
    'CORALIA_ISLE_SOUTH_BEACH': ('CoraliaIsle_SouthBeach', None, {}, SEA),
    # flowers and beetles by day, mushrooms and ghosts at night
    'MOSSGROVE_TRIAL_WOODS': ('Mossgrove_TrialWoods', (9, 12), dict(
        day='BUDEW_ETERNIA COTTONEE PETILIL HOPPIP SEWADDLE CUTIEFLY DEERLING FLABEBE FOMANTIS RALTS TANGELA HERACROSS',
        night='MORELULL PARAS FOONGUS NINCADA JOLTIK PHANTUMP VENIPEDE MISDREAVUS SKORUPI_ETERNIA RALTS TANGELA LARVESTA'), None),
    # the dunes of the mainland
    'PALMERA_BEACH': ('Palmera_Beach', (14, 18), dict(
        day='SANDYGAST PIKIPEK CRABRAWLER EXEGGCUTE BOUNSWEET SANDILE CARVANHA_ETERNIA COMFEY ORICORIO SNIVY_ETERNIA TROPIUS GIBLE',
        night='SALANDIT SANDYGAST SANDILE SLOWPOKE STARYU CRABRAWLER CARVANHA_ETERNIA ELEKID SABLEYE CHIMCHAR_ETERNIA BELDUM_ETERNIA GIBLE'), SOUTH_SEA),
    'PALMERA': ('Palmera', None, {}, SOUTH_SEA),
}


def write():
    d = json.load(open(FILE, encoding='utf-8'))
    group = next(g for g in d['wild_encounter_groups'] if g['label'] == 'gWildMonHeaders')
    size = {f['type']: len(f['encounter_rates']) for f in group['fields']}

    def mons(kind, names, level, rate):
        names = names.replace('/', ' ').split()
        assert len(names) == size[kind], (kind, names)
        return {kind: dict(encounter_rate=rate, mons=[dict(min_level=level[0], max_level=level[1], species='SPECIES_' + n) for n in names])}

    group['encounters'] = []
    for m, (label, level, land, water) in PLACES.items():
        for times, key in ((('',), 'day'), (('_Evening', '_Night'), 'night')):
            for time in times:
                e = dict(map='MAP_' + m, base_label='g' + label + time)
                if key in land:
                    e.update(mons('land_mons', land[key], level, 15))
                if water and not time:
                    e.update(mons('water_mons', water['surf'], water['level'], 4))
                    e.update(mons('fishing_mons', water['rod'], water['level'], 30))
                if len(e) > 2:
                    group['encounters'].append(e)
    open(FILE, 'w', encoding='utf-8').write(json.dumps(d, indent=2, ensure_ascii=False) + '\n')


if __name__ == '__main__':
    write()
