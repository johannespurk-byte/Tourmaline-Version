# Tourmaline: German names that the PokeAPI tables do not have (items of this hack and a few newer ones).
# Keys are the game's constants; make_german_names.py prefers these over the PokeAPI names.
_STONES = {  # the Mega Stones made from the G-Max forms: German species name + "nit", like Gluraknit
    'VENUSAURITE_Z': 'Bisaflornit Z', 'BLASTOISINITE_Z': 'Turtoknit Z', 'CHARIZARDITE_Z': 'Gluraknit Z',
    'GENGARITE_Z': 'Gengarnit Z', 'BUTTERFREENITE': 'Smettbonit', 'PIKACHUNITE': 'Pikachunit',
    'MEOWTHITE': 'Mauzinit', 'MACHAMPITE': 'Machomeinit', 'KINGLERITE': 'Kinglernit', 'LAPRASITE': 'Laprasnit',
    'EEVITE': 'Evolinit', 'SNORLAXITE': 'Relaxonit', 'GARBODORITE': 'Deponitoxnit', 'MELMETALITE': 'Melmetalnit',
    'RILLABOOMITE': 'Gortromnit', 'CINDERACITE': 'Liberlonit', 'INTELEONITE': 'Intelleonit',
    'CORVIKNIGHTITE': 'Krarmornit', 'ORBEETLITE': 'Maritellitnit', 'DREDNAWITE': 'Kamalmnit',
    'COALOSSALITE': 'Montecarbonit', 'FLAPPLITE': 'Drapfelnit', 'APPLETUNITE': 'Schlapfelnit',
    'SANDACONDITE': 'Sanacondanit', 'TOXTRICITITE_X': 'Riffexnit X', 'TOXTRICITITE_Y': 'Riffexnit Y',
    'CENTISKORCHITE': 'Infernopodnit', 'HATTERENITE': 'Silembrimnit', 'GRIMMSNARLITE': 'Olangaarnit',
    'ALCREMITE': 'Pokusannit', 'COPPERAJITE': 'Patinarajanit', 'DURALUDITE': 'Duraludonnit', 'URSHIFITE': 'Wulaosunit',
}
HAND_NAMES = {'ITEM_' + k: v for k, v in _STONES.items()}
HAND_NAMES.update({
    'ITEM_INFINITY_HP_UP': 'Unendlich-KP-Plus',
    'ITEM_INFINITY_PROTEIN': 'Unendlich-Protein',
    'ITEM_INFINITY_IRON': 'Unendlich-Eisen',
    'ITEM_INFINITY_CARBOS': 'Unendlich-Carbon',
    'ITEM_INFINITY_CALCIUM': 'Unendlich-Kalzium',
    'ITEM_INFINITY_ZINC': 'Unendlich-Zink',
    'ITEM_BERSERK_GENE': 'Wutgen',
    'ITEM_STELLAR_TERA_SHARD': 'Stellar-Tera-Stück',
    'ITEM_JUBILIFE_MUFFIN': 'Jubeldorf-Muffin',
    'ITEM_REMEDY': 'Heilmittel',
    'ITEM_FINE_REMEDY': 'Gutes Heilmittel',
    'ITEM_SUPERB_REMEDY': 'Top-Heilmittel',
    'ITEM_AUX_EVASION': 'Ausweich-Elixier',
    'ITEM_AUX_GUARD': 'Schutz-Elixier',
    'ITEM_AUX_POWER': 'Kraft-Elixier',
    'ITEM_AUX_POWERGUARD': 'Kraftschutz-Elixier',
    'ITEM_CHOICE_DUMPLING': 'Wahl-Knödel',
    'ITEM_SWAP_SNACK': 'Tausch-Snack',
    'ITEM_TWICE_SPICED_RADISH': 'Doppelwürz-Rettich',
    'ITEM_POKESHI_DOLL': 'Pokéshi-Puppe',
})
