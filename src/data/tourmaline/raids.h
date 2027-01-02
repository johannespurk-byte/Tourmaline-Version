// Tourmaline: alle Raids. Jeder steht in seiner eigenen Datei in raids/.
// Anleitung: LIESMICH.txt in diesem Ordner. Leere Vorlage: raids/VORLAGE.txt
#include "boss_macros.h"

static const struct RaidBoss sRaids[RAID_COUNT] =
{
    // die vier Raids der Insel: zwei ohne Orden, zwei ab dem 1. Orden
    #include "raids/ralts.h"
    #include "raids/staryu.h"
    #include "raids/vespiquen.h"
    #include "raids/lairon.h"
    // das FROSTHORN: zwei ab dem 1. Orden, das Mamutel ab dem 2.
    #include "raids/beartic.h"
    #include "raids/abomasnow.h"
    #include "raids/mamoswine.h"
    // das Festland
    #include "raids/audino.h"
    #include "raids/lapras.h"
    #include "raids/snorlax.h"
    #include "raids/absol.h"
    #include "raids/charizard.h"
    #include "raids/dragonite.h"
    #include "raids/fenrigore.h"
    #include "raids/groudon.h"
    #include "raids/kyogre.h"
    #include "raids/crescendrake.h"
    #include "raids/mewtwo.h"
    // die Nester: jeden Tag ein anderes Pokémon
    #include "raids/nests.h"
};
