// Tourmaline: alle Totems. Jedes steht in seiner eigenen Datei in totems/.
// Anleitung: LIESMICH.txt in diesem Ordner. Leere Vorlage: totems/VORLAGE.txt
#include "boss_macros.h"

static const struct TotemBattle sTotems[TOTEM_COUNT] =
{
    #include "totems/gengar.h"
    #include "totems/tropius.h"
    #include "totems/camerupt.h"
    #include "totems/kingdra.h"
    #include "totems/ampharos.h"
    #include "totems/froslass.h"
    #include "totems/lilligant.h"
    #include "totems/nightmare.h"
    #include "totems/anchor.h"
    #include "totems/tide.h"
    #include "totems/glalie.h"
};
