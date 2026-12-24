// Tourmaline: alle Raids. Jeder steht in seiner eigenen Datei in raids/.
// Anleitung: LIESMICH.txt in diesem Ordner.
#include "boss_macros.h"

static const struct RaidBoss sRaids[RAID_COUNT] =
{
    // Stufe 1 bis 3
    #include "raids/audino.h"
    #include "raids/vespiquen.h"
    #include "raids/lapras.h"
    #include "raids/snorlax.h"
    // Stufe 4 und 5
    #include "raids/absol.h"
    #include "raids/charizard.h"
    #include "raids/dragonite.h"
    #include "raids/fenrigore.h"
    // Stufe 6 und 7
    #include "raids/groudon.h"
    #include "raids/kyogre.h"
    #include "raids/crescendrake.h"
    #include "raids/mewtwo.h"
};
