#!/usr/bin/env python3
"""Tourmaline: raid types in the raid list: docs, types for the old raids, three new example raids."""
import sys

D = 'src/data/tourmaline_raids.h'
C = 'include/constants/tourmaline_raids.h'
d = open(D, encoding='utf-8').read()
c = open(C, encoding='utf-8').read()
if 'RAID_TYPE_' in d:
    sys.exit('already done')


def sub(text, old, new):
    if text.count(old) != 1:
        sys.exit(f'expected 1 match:\n{old}')
    return text.replace(old, new)


d = sub(d, '''// Der Boss:
//   .name / .nameDE   Name des Raids (englisch / deutsch), z. B. im Angebot der Raid-Führerin''',
'''// Die Raid-Art (.raidType):
//   RAID_TYPE_NORMAL   (Standard) Kein Tera, kein Dynamax. Der Boss kann in einer Phase mega-entwickeln.
//   RAID_TYPE_MEGA     Mega-Raid: Der Boss mega-entwickelt sich in einer Phase (.megaEvolve).
//                      Der Spieler darf Mega-Entwicklung und Z-Attacken benutzen.
//   RAID_TYPE_TERA     Tera-Raid: Der Boss ist von Anfang an terakristallisiert (.teraType), und jede
//                      Phase kann seinen Tera-Typ ändern. Der Spieler darf terakristallisieren, auch
//                      ohne geladene Tera-Kugel. Keine Mega-Entwicklung, kein Dynamax.
//   RAID_TYPE_DYNAMAX  Dynamax-Raid: Der Boss ist den ganzen Kampf dynamaximiert (mit .gigantamax =
//                      TRUE gigadynamaximiert, wenn es die Form gibt). Der Spieler darf dynamaximieren,
//                      auch ohne Dynamax-Band. Keine Mega-Entwicklung, kein Tera.
//   Von sich aus benutzt der Boss nie Mega, Z, Dynamax oder Tera: Das kommt nur vom Raid.
//   .teraType          Tera-Raid: Tera-Typ zu Beginn (TYPE_FIRE, TYPE_STELLAR, ...). Ohne: sein eigener.
//   .gigantamax        Dynamax-Raid: TRUE = Gigadynamax statt Dynamax.
//   .blockPlayerGimmicks  Was der Spieler in diesem Raid NICHT darf, auch wenn die Raid-Art es erlaubt:
//                      RAID_GIMMICK_MEGA | RAID_GIMMICK_Z | RAID_GIMMICK_ULTRA_BURST
//                      | RAID_GIMMICK_DYNAMAX | RAID_GIMMICK_TERA, oder RAID_GIMMICK_ALL für alles.
//   Im Raid färben sich Textbox und Menüs in der Farbe der Raid-Art (Mega lila, Tera türkis,
//   Dynamax rot, Normal orange), und der Kampfbeginn nennt die Raid-Art.
//
// Der Boss:
//   .name / .nameDE   Name des Raids (englisch / deutsch), z. B. im Angebot der Raid-Führerin''')
d = sub(d, '''//   .message / .messageDE   Eigener Text beim Phasenwechsel. Ohne: ein Standardtext.''',
'''//   .species       Der Boss verwandelt sich in diese Art, z. B. SPECIES_GROUDON_PRIMAL (Proto-Groudon).
//                  Seine KP bleiben, Werte, Typen und Fähigkeit kommen von der neuen Art.
//                  Wird er gefangen, ist er wieder die Art vom Kampfbeginn.
//   .teraType      Tera-Raid: sein neuer Tera-Typ, z. B. TYPE_WATER
//   .heldItem      Er trägt ab jetzt dieses Item (z. B. einen Mega-Stein vor .megaEvolve)
//   .message / .messageDE   Eigener Text beim Phasenwechsel. Ohne: ein Standardtext.''')
d = sub(d, '''//   Wie eine Phase, nur gleich zu Kampfbeginn, z. B. für Wetter, Barriere oder einen Status
//   beim Spieler. .hpThreshold und .healPercent zählen hier nicht.''',
'''//   Wie eine Phase, nur gleich zu Kampfbeginn, z. B. für Wetter, Barriere oder einen Status
//   beim Spieler. .hpThreshold und .healPercent zählen hier nicht.
//   Bei Tera- und Dynamax-Raids gibt es den Auftakt immer (dann verwandelt sich der Boss).
//
// Die Reihenfolge in einer Phase: Text, neue Art, Dynamax/Tera, Heilung, Item, Mega-Entwicklung,
// Fähigkeit, Werte, Attacken, Barriere, Wetter, Feld, Status und Werte beim Spieler.''')
d = sub(d, '''        .species = SPECIES_AUDINO,
''', '''        .species = SPECIES_AUDINO,
        .raidType = RAID_TYPE_MEGA,
''')
d = sub(d, '''        .species = SPECIES_ABSOL,
''', '''        .species = SPECIES_ABSOL,
        .raidType = RAID_TYPE_MEGA,
''')
EXAMPLES = '''
    // Vorlage: ein Raid, in dem der Boss die Art wechselt. Groudon wird zu Proto-Groudon.
    [RAID_PRIMAL_GROUDON] =
    {
        .name = COMPOUND_STRING("Primal Groudon Raid"),
        .nameDE = COMPOUND_STRING("Proto-Groudon-Raid"),
        .species = SPECIES_GROUDON,
        .raidType = RAID_TYPE_NORMAL,
        .level = 70,
        .nature = NATURE_ADAMANT,
        .ivs = { 31, 31, 31, 31, 31, 31 },
        .moves = { MOVE_PRECIPICE_BLADES, MOVE_FIRE_PUNCH, MOVE_STONE_EDGE, MOVE_BULK_UP },
        .hpPercent = 250,
        .numPhases = 2,
        .phases =
        {
            {
                .hpThreshold = 0,
                .healPercent = 100,
                .species = SPECIES_GROUDON_PRIMAL,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .weather = RAID_WEATHER_SUN,
                .message = COMPOUND_STRING("The ground shakes!\\n{B_OPPONENT_MON1_NAME} reverts to its primal form!"),
                .messageDE = COMPOUND_STRING("Die Erde bebt!\\n{B_OPPONENT_MON1_NAME} kehrt zum Ursprung zurück!"),
            },
            {
                .hpThreshold = 30,
                .boosts = { [STAT_ATK] = 1, [STAT_DEF] = 1 },
                .moves = { MOVE_NONE, MOVE_HEAT_CRASH, MOVE_NONE, MOVE_NONE },
                .shield = 30,
            },
        },
        .rewards =
        {
            GIFT_ITEM(ITEM_RED_ORB, 1),
            GIFT_ITEM(ITEM_RARE_CANDY, 10),
        },
        .catchMode = RAID_CATCH_RANDOM,
    },

    // Vorlage: Tera-Raid. Dragoran wechselt mit jeder Phase den Tera-Typ.
    [RAID_TERA_DRAGONITE] =
    {
        .name = COMPOUND_STRING("Tera Dragonite Raid"),
        .nameDE = COMPOUND_STRING("Tera-Dragoran-Raid"),
        .species = SPECIES_DRAGONITE,
        .raidType = RAID_TYPE_TERA,
        .teraType = TYPE_NORMAL,
        .level = 60,
        .nature = NATURE_ADAMANT,
        .abilityNum = 2,
        .moves = { MOVE_EXTREME_SPEED, MOVE_DRAGON_DANCE, MOVE_EARTHQUAKE, MOVE_FIRE_PUNCH },
        .hpPercent = 300,
        .numPhases = 2,
        .phases =
        {
            {
                .hpThreshold = 50,
                .teraType = TYPE_FLYING,
                .moves = { MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_BRAVE_BIRD },
                .shield = 40,
            },
            {
                .hpThreshold = 0,
                .healPercent = 40,
                .teraType = TYPE_STELLAR,
                .shield = RAID_SHIELD_OFF,
                .boosts = { [STAT_ATK] = 1, [STAT_SPEED] = 1 },
            },
        },
        .rewards =
        {
            GIFT_ITEM(ITEM_RARE_CANDY, 5),
            GIFT_MONEY(20000),
        },
        .repeatable = TRUE,
    },

    // Vorlage: Dynamax-Raid. Glurak ist den ganzen Kampf über dynamaximiert, der Spieler darf auch.
    [RAID_DYNAMAX_CHARIZARD] =
    {
        .name = COMPOUND_STRING("Dynamax Charizard Raid"),
        .nameDE = COMPOUND_STRING("Dynamax-Glurak-Raid"),
        .species = SPECIES_CHARIZARD,
        .raidType = RAID_TYPE_DYNAMAX,
        .gigantamax = FALSE,
        .level = 55,
        .nature = NATURE_TIMID,
        .moves = { MOVE_FLAMETHROWER, MOVE_AIR_SLASH, MOVE_DRAGON_PULSE, MOVE_SOLAR_BEAM },
        .hpPercent = 200,
        .blockPlayerGimmicks = 0,
        .numPhases = 1,
        .phases =
        {
            {
                .hpThreshold = 0,
                .healPercent = 60,
                .weather = RAID_WEATHER_SUN,
                .boosts = { [STAT_SPATK] = 1 },
            },
        },
        .rewards =
        {
            GIFT_ITEM(ITEM_RARE_CANDY, 5),
            GIFT_MONEY(15000),
        },
        .repeatable = TRUE,
    },
};'''
assert d.rstrip().endswith('};')
d = d.rstrip()[:-2].rstrip() + '\n' + EXAMPLES + '\n'
c = sub(c, '''#define RAID_MEGA_ABSOL       1
#define RAID_COUNT            2''', '''#define RAID_MEGA_ABSOL       1
#define RAID_PRIMAL_GROUDON   2
#define RAID_TERA_DRAGONITE   3
#define RAID_DYNAMAX_CHARIZARD 4
#define RAID_COUNT            5''')
open(D, 'w', encoding='utf-8').write(d)
open(C, 'w', encoding='utf-8').write(c)
print('ok')
