// Die Raid-Nester. Hier steht nur, wo sie sind. Was darin wartet, würfelt src/tourmaline/raid_nests.c
// jeden Tag neu: Pokémon, Art des Raids, Sterne, Beute. Ein Wunschbrocken füllt ein leeres Nest sofort.
// Ein neues Nest: eine Zeile hier, eine Nummer in include/constants/tourmaline_raids.h.
#define NEST(...)                                                                                              \
{                                                                                                              \
    NAME("Raid Nest", "Raid-Nest"),                                                                            \
    .places = { { __VA_ARGS__ } },                                                                             \
    .neededFlag = FLAG_SYS_POKEMON_GET,                                                                        \
    .respawnDays = 1,                                                                                          \
    .species = SPECIES_DITTO, /* never seen: raid_nests.c puts another one in its place */                     \
    .levelMode = BOSS_LEVEL_PARTY,                                                                             \
    .stars = 1,                                                                                                \
    OFFER_TEXT("Raid energy is pouring out of the nest!\nA Pokémon is waiting inside.\pDo you want to jump in?", \
               "Aus dem Nest strömt Raid-Energie!\nDarin wartet ein Pokémon.\pWillst du hineinspringen?"),        \
}
[RAID_NEST_TRAIL] = NEST(MAP_CORALIA_ISLE_TRAIL, 62, 20), // im Osten des INSELPFADS
[RAID_NEST_COAST] = NEST(MAP_CORALIA_ISLE_COAST, 31, 22), // Wiese am LEUCHTTURMWEG
[RAID_NEST_SOUTH_BEACH] = NEST(MAP_CORALIA_ISLE_SOUTH_BEACH, 41, 1), // oben in der Mitte des Südstrands
[RAID_NEST_WEST_BEACH] = NEST(MAP_CORALIA_ISLE_WEST_BEACH, 23, 23), // am Ostrand des Weststrands
[RAID_NEST_MOSSGROVE] = NEST(MAP_MOSSGROVE, 28, 16), // im Nordosten von MOOSHAIN
[RAID_NEST_PALMERA] = NEST(MAP_PALMERA, 37, 13), // am Nordufer von PALMERA
[RAID_NEST_PALMERA_BAY] = NEST(MAP_PALMERA_BEACH, 36, 35), // Bucht im Südosten des PALMERA-STRANDS
[RAID_NEST_PALMERA_DUNES] = NEST(MAP_PALMERA_BEACH, 19, 22), // zwischen den Dünen am PALMERA-STRAND
// auf dem FROSTHORN warten vor allem Pokémon, denen kalt nichts ausmacht (sFrost in raid_nests.c)
[RAID_NEST_FROSTHORN] = NEST(MAP_FROSTHORN, 53, 35), // im Osten des HANGS
[RAID_NEST_SNOWFIELD] = NEST(MAP_FROSTHORN_SNOWFIELD, 41, 9), // im Norden des SCHNEEFELDS
[RAID_NEST_SUMMIT] = NEST(MAP_FROSTHORN_SUMMIT, 28, 3), // ganz oben auf dem GIPFEL
