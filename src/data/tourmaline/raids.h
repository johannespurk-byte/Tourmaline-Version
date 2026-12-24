// Tourmaline: alle Raids. Jeder steht in seiner eigenen Datei in raids/.
// Anleitung: LIESMICH.txt in diesem Ordner. Leere Vorlage: raids/VORLAGE.txt
#include "boss_macros.h"

static const struct RaidBoss sRaids[RAID_COUNT] =
{
    #include "raids/audino.h"
    #include "raids/vespiquen.h"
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
};
