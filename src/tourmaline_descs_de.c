// Tourmaline: German descriptions, made by dev_scripts/tourmaline/make_german_descs.py
// from the PokeAPI flavor texts. Do not edit by hand.
#include "global.h"
#include "constants/species.h"
#include "constants/moves.h"
#include "constants/items.h"
#include "constants/abilities.h"
#include "tourmaline_names.h"

const u8 *const gTourmalineMoveDescsDe[MOVES_COUNT_ALL] =
{
    [MOVE_POUND] = COMPOUND_STRING(
        "Trifft das Ziel mit einem\n"
        "kräftigen, schweren Hieb."),
    [MOVE_KARATE_CHOP] = COMPOUND_STRING(
        "Ein Handkantenschlag, der\n"
        "immer ein Volltreffer ist."),
    [MOVE_DOUBLE_SLAP] = COMPOUND_STRING(
        "{FONT_NARROWER}Ohrfeigt das Ziel zweimal\n"
        "hintereinander mit beiden Händen."),
    [MOVE_COMET_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROW}Ein kometenschneller Stahlhieb.\n"
        "Hohe Volltrefferquote."),
    [MOVE_MEGA_PUNCH] = COMPOUND_STRING(
        "Ein unglaublich kräftiger\n"
        "Hieb."),
    [MOVE_PAY_DAY] = COMPOUND_STRING(
        "{FONT_NARROWER}Das{ZWS}Ziel{ZWS}wird{ZWS}mit{ZWS}Münzen{ZWS}beworfen.{ZWS}Das\n"
        "Geld{ZWS}wird{ZWS}nach{ZWS}dem{ZWS}Kampf{ZWS}aufgesammelt."),
    [MOVE_FIRE_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein feuriger Schlag, der dem Ziel\n"
        "eventuell Verbrennungen zufügt."),
    [MOVE_THUNDER_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROW}Ein elektrischer Schlag, der\n"
        "das Ziel eventuell paralysiert."),
    [MOVE_SCRATCH] = COMPOUND_STRING(
        "Das Ziel wird mit scharfen\n"
        "Klauen zerkratzt."),
    [MOVE_VISE_GRIP] = COMPOUND_STRING(
        "Packt das Ziel fest. Hohe\n"
        "Volltrefferquote."),
    [MOVE_GUILLOTINE] = COMPOUND_STRING(
        "{FONT_NARROW}Kräftige Scheren-Attacke.\n"
        "Führt beim Ziel sofort zum K.O."),
    [MOVE_SWORDS_DANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein wilder Kampftanz, der die\n"
        "Offensivkraft des Anwenders erhöht."),
    [MOVE_CUT] = COMPOUND_STRING(
        "{FONT_NARROW}Schneidet mit stählerner\n"
        "Klinge. Immer ein Volltreffer."),
    [MOVE_GUST] = COMPOUND_STRING(
        "{FONT_NARROWER}Trifft das Ziel mit einem Windstoß, den\n"
        "es mit seinen Flügeln erzeugt."),
    [MOVE_WING_ATTACK] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift das Ziel mit\n"
        "prächtigen, ausgebreiteten Flügeln an."),
    [MOVE_WHIRLWIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Der{ZWS}Anwender{ZWS}erzeugt{ZWS}starken{ZWS}Wind,{ZWS}der\n"
        "getroffene{ZWS}Gegner{ZWS}weit{ZWS}zurückwirft."),
    [MOVE_FLY] = COMPOUND_STRING(
        "Steigt in Runde 1 empor und\n"
        "trifft das Ziel in Runde 2."),
    [MOVE_SLAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Schlag mit einem langen Schweif, einer\n"
        "Ranke oder Ähnlichem."),
    [MOVE_VINE_WHIP] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift das Ziel mit einer\n"
        "peitschenartigen, langen Ranke an."),
    [MOVE_STOMP] = COMPOUND_STRING(
        "{FONT_NARROW}Stampfen mit dem Fuß. Das Ziel\n"
        "schreckt eventuell zurück."),
    [MOVE_DOUBLE_KICK] = COMPOUND_STRING(
        "Der Anwender tritt in einer\n"
        "Runde zweimal schnell zu."),
    [MOVE_MEGA_KICK] = COMPOUND_STRING(
        "{FONT_NARROW}Das Ziel wird mit einem extrem\n"
        "heftigen Tritt angegriffen."),
    [MOVE_JUMP_KICK] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Angreifer hüpft hoch und tritt zu.\n"
        "Bei Misserfolg schadet er sich selbst."),
    [MOVE_ROLLING_KICK] = COMPOUND_STRING(
        "Heftiger Tritt aus einer\n"
        "schnellen Drehbewegung."),
    [MOVE_SAND_ATTACK] = COMPOUND_STRING(
        "{FONT_NARROW}Schleudert Sand auf das Ziel\n"
        "und senkt seine Initiative."),
    [MOVE_HEADBUTT] = COMPOUND_STRING(
        "{FONT_NARROWER}Rammt das Ziel mit einer Kopfnuss. Ziel\n"
        "schreckt eventuell zurück."),
    [MOVE_HORN_ATTACK] = COMPOUND_STRING(
        "Spießt das Ziel mit einem\n"
        "spitzen Horn auf."),
    [MOVE_FURY_ATTACK] = COMPOUND_STRING(
        "{FONT_NARROWER}Spießt das Ziel zwei- bis fünfmal mit\n"
        "spitzem Horn oder Schnabel auf."),
    [MOVE_HORN_DRILL] = COMPOUND_STRING(
        "{FONT_NARROW}K.O.-Attacke, bei der ein Horn\n"
        "als Bohrer eingesetzt wird."),
    [MOVE_TACKLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift an, indem er das\n"
        "Ziel mit vollem Körpereinsatz rammt."),
    [MOVE_BODY_SLAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Trifft das Ziel mit vollem Körpereinsatz\n"
        "und paralysiert es eventuell."),
    [MOVE_TAKE_DOWN] = COMPOUND_STRING(
        "{FONT_NARROWER}Der{ZWS}Anwender{ZWS}rammt{ZWS}das{ZWS}Ziel{ZWS}mit{ZWS}großer\n"
        "Wucht.{ZWS}Dabei{ZWS}erleidet{ZWS}er{ZWS}selbst{ZWS}Schaden."),
    [MOVE_THRASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Attacke über zwei bis drei Runden, die\n"
        "den Anwender danach verwirrt."),
    [MOVE_DOUBLE_EDGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Lebensgefährlicher Angriff, bei dem\n"
        "sich der Anwender selbst verletzt."),
    [MOVE_TAIL_WHIP] = COMPOUND_STRING(
        "{FONT_NARROW}Peitscht beide Gegner mit dem\n"
        "Schweif und senkt ihre Vert."),
    [MOVE_POISON_STING] = COMPOUND_STRING(
        "{FONT_NARROW}Angriff mit Giftstachel. Das\n"
        "Ziel wird eventuell vergiftet."),
    [MOVE_TWINEEDLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Stacheln treffen das Ziel zweimal. Das\n"
        "Ziel wird eventuell vergiftet."),
    [MOVE_PIN_MISSILE] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender feuert fünfmal\n"
        "hintereinander spitze Nadeln ab."),
    [MOVE_LEER] = COMPOUND_STRING(
        "Ein stechender Blick, der\n"
        "trifft und die Vert. senkt."),
    [MOVE_BITE] = COMPOUND_STRING(
        "Beißt zu und lässt das Ziel\n"
        "eventuell zurückschrecken."),
    [MOVE_GROWL] = COMPOUND_STRING(
        "{FONT_NARROW}Ein süßer Schrei trifft beide\n"
        "Gegner und senkt ihren Angriff."),
    [MOVE_ROAR] = COMPOUND_STRING(
        "{FONT_NARROW}Verjagt das Ziel und ersetzt es\n"
        "durch ein anderes Pokémon."),
    [MOVE_SING] = COMPOUND_STRING(
        "Ein Lied, das das Ziel in\n"
        "tiefen Schlaf versetzt."),
    [MOVE_SUPERSONIC] = COMPOUND_STRING(
        "{FONT_NARROW}Ausstoß bizarrer Schallwellen.\n"
        "Das Ziel wird verwirrt."),
    [MOVE_SONIC_BOOM] = COMPOUND_STRING(
        "Ein Überschallknall trifft\n"
        "das Ziel. Trifft immer."),
    [MOVE_DISABLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Die zuletzt eingesetzte Attacke des\n"
        "Zieles wird für vier Runden blockiert."),
    [MOVE_EMBER] = COMPOUND_STRING(
        "{FONT_NARROWER}Schwache Feuer-Attacke, durch die das\n"
        "Ziel eventuell Verbrennungen erleidet."),
    [MOVE_FLAMETHROWER] = COMPOUND_STRING(
        "{FONT_NARROWER}Starke Feuer-Attacke, durch die das\n"
        "Ziel eventuell Verbrennungen erleidet."),
    [MOVE_MIST] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Nebel schützt dein Team vor\n"
        "Statusverschlechterungen."),
    [MOVE_WATER_GUN] = COMPOUND_STRING(
        "{FONT_NARROW}Spritzt Wasser und greift\n"
        "zuerst an. Eine Puls-Attacke."),
    [MOVE_HYDRO_PUMP] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender feuert eine große Menge\n"
        "Wasser mit Hochdruck auf das Ziel."),
    [MOVE_PSYBEAM] = COMPOUND_STRING(
        "Feuert einen Strahl ab, der\n"
        "das Ziel verwirren kann."),
    [MOVE_BUBBLE_BEAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Versprüht Blasen, die eventuell den\n"
        "Initiative-Wert des Zieles senken."),
    [MOVE_AURORA_BEAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Regenbogenfarbener Strahl, der evtl.\n"
        "den Angriffs-Wert des Zieles senkt."),
    [MOVE_PECK] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift das Ziel mit einem\n"
        "äußerst spitzen Schnabel oder Horn an."),
    [MOVE_DRILL_PECK] = COMPOUND_STRING(
        "{FONT_NARROW}Korkenzieherangriff, bei dem\n"
        "der Schnabel als Bohrer dient."),
    [MOVE_SUBMISSION] = COMPOUND_STRING(
        "{FONT_NARROWER}Harte Körperattacke, bei der sich der\n"
        "Anwender selbst leicht verletzt."),
    [MOVE_COUNTER] = COMPOUND_STRING(
        "{FONT_NARROW}Kontert physischen Treffer mit\n"
        "doppelter Kraft."),
    [MOVE_SEISMIC_TOSS] = COMPOUND_STRING(
        "Richtet Schaden gemäß\n"
        "Level des Angreifers an."),
    [MOVE_STRENGTH] = COMPOUND_STRING(
        "Das Ziel wird extrem stark\n"
        "getroffen."),
    [MOVE_ABSORB] = COMPOUND_STRING(
        "Attacke, die die Hälfte des\n"
        "Schadens absorbiert."),
    [MOVE_MEGA_DRAIN] = COMPOUND_STRING(
        "Attacke, die die Hälfte des\n"
        "Schadens absorbiert."),
    [MOVE_LEECH_SEED] = COMPOUND_STRING(
        "{FONT_NARROWER}Gegner wird bepflanzt u. verliert jede\n"
        "Runde KP, die wiederum den Anw. heilen."),
    [MOVE_RAZOR_LEAF] = COMPOUND_STRING(
        "{FONT_NARROWER}Greift gegnerische Pokémon mithilfe\n"
        "von Blättern an. Hohe Volltrefferquote."),
    [MOVE_SOLAR_BEAM] = COMPOUND_STRING(
        "{FONT_NARROW}Absorbiert Licht in Runde 1. In\n"
        "Runde 2 erfolgt der Angriff."),
    [MOVE_POISON_POWDER] = COMPOUND_STRING(
        "Verstreut giftigen Puder,\n"
        "der das Ziel vergiftet."),
    [MOVE_STUN_SPORE] = COMPOUND_STRING(
        "Verstreut lähmenden Puder,\n"
        "der das Ziel paralysiert."),
    [MOVE_SLEEP_POWDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}verstreut{ZWS}jede{ZWS}Menge{ZWS}Schlafpuder,\n"
        "der{ZWS}getroffene{ZWS}Gegner{ZWS}schläfrig{ZWS}macht."),
    [MOVE_PETAL_DANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Angriff mit Blütenblättern. Danach\n"
        "fixiert sich der Anw. auf diese Att.."),
    [MOVE_STRING_SHOT] = COMPOUND_STRING(
        "Klebrige Seide trifft beide\n"
        "Gegner und senkt ihre Init."),
    [MOVE_DRAGON_RAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Entlädt Wut in einer Druckwelle. Ziel\n"
        "schreckt evtl. zurück."),
    [MOVE_THUNDER_SHOCK] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Elektro-Attacke, die das\n"
        "Ziel eventuell paralysiert."),
    [MOVE_THUNDERBOLT] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine starke Elektro-Attacke, die das\n"
        "Ziel eventuell paralysiert."),
    [MOVE_THUNDER_WAVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}sendet{ZWS}einen{ZWS}schwachen{ZWS}Stromstoß\n"
        "aus,{ZWS}der{ZWS}getroffene{ZWS}Gegner{ZWS}paralysiert."),
    [MOVE_THUNDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine verheerende Elektro-Attacke, die\n"
        "das Ziel eventuell paralysiert."),
    [MOVE_ROCK_THROW] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender hebt einen Steinbrocken\n"
        "auf und wirft ihn auf das Ziel."),
    [MOVE_EARTHQUAKE] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift mit einem\n"
        "mächtigen Beben alles im Umkreis an."),
    [MOVE_FISSURE] = COMPOUND_STRING(
        "{FONT_NARROWER}Sofort-K.O., wenn erfolgreich. Gegner\n"
        "wird in Gebirgsspalte geworfen."),
    [MOVE_DIG] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. gräbt sich ein u. verschwindet.\n"
        "Nach kurzer Zeit greift er das Ziel an."),
    [MOVE_TOXIC] = COMPOUND_STRING(
        "Vergiftet den Gegner mit\n"
        "einem potenten Toxin."),
    [MOVE_CONFUSION] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird von schwacher\n"
        "telekinetischer Energie getroffen."),
    [MOVE_PSYCHIC] = COMPOUND_STRING(
        "{FONT_NARROWER}Starke Psycho-Att., die evtl. die\n"
        "Spez.-Vert. des Zieles senkt."),
    [MOVE_HYPNOSIS] = COMPOUND_STRING(
        "Hypnose-Attacke, die das\n"
        "Ziel in Schlaf versetzt."),
    [MOVE_MEDITATE] = COMPOUND_STRING(
        "Sammelt sich und erhöht\n"
        "Angriff und Spez.-Vert."),
    [MOVE_AGILITY] = COMPOUND_STRING(
        "{FONT_NARROWER}Entspannt den Körper, um den\n"
        "Initiative-Wert stark zu erhöhen."),
    [MOVE_QUICK_ATTACK] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender stürzt sich\n"
        "extrem schnell auf das Ziel."),
    [MOVE_RAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht Angriff des Anwenders bei\n"
        "jedem gegnerischen Treffer."),
    [MOVE_NIGHT_SHADE] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel sieht eine Illusion. Richtet\n"
        "Schaden gemäß dem Level des Anw. an."),
    [MOVE_MIMIC] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. kopiert die zuletzt ausgeführte\n"
        "Att. des Zieles u. greift damit an."),
    [MOVE_SCREECH] = COMPOUND_STRING(
        "{FONT_NARROWER}Stößt einen Schrei aus, um die Vert.\n"
        "des Zieles stark zu senken."),
    [MOVE_DOUBLE_TEAM] = COMPOUND_STRING(
        "{FONT_NARROW}Schnelle Doppelgänger erhöhen\n"
        "Vert. und Initiative."),
    [MOVE_RECOVER] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender erneuert seine\n"
        "Zellen und regeneriert KP."),
    [MOVE_HARDEN] = COMPOUND_STRING(
        "Rammt mit hartem Körper\n"
        "und erhöht die eigene Vert."),
    [MOVE_MINIMIZE] = COMPOUND_STRING(
        "{FONT_NARROW}Schrumpft und erhöht die Init.\n"
        "stark. Anfällig für Stampfer."),
    [MOVE_SMOKESCREEN] = COMPOUND_STRING(
        "{FONT_NARROW}Dichter Rauch senkt Spez.-Angr.\n"
        "und Init. beider Gegner."),
    [MOVE_CONFUSE_RAY] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. erzeugt unheimliche Lichter, die\n"
        "getroffene Gegner verwirren."),
    [MOVE_WITHDRAW] = COMPOUND_STRING(
        "{FONT_NARROWER}Zieht sich in den Panzer zurück. Erhöht\n"
        "Vert. und Spez.-Vert."),
    [MOVE_DEFENSE_CURL] = COMPOUND_STRING(
        "{FONT_NARROW}Rollt sich ein. Erhöht Vert. und\n"
        "Spez.-Vert. Hilft Walzer."),
    [MOVE_BARRIER] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzeugt eine Barriere, die den\n"
        "Verteidigungs-Wert stark erhöht."),
    [MOVE_LIGHT_SCREEN] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzeugt Lichtwand und senkt Schaden\n"
        "durch Spezial-Angriffe für fünf Runden."),
    [MOVE_HAZE] = COMPOUND_STRING(
        "{FONT_NARROWER}Alle Statusveränderungen der\n"
        "Kampfteilnehmer werden annulliert."),
    [MOVE_REFLECT] = COMPOUND_STRING(
        "{FONT_NARROWER}Lichtwand, die fünf Rd. den Schaden von\n"
        "physischen gegn. Treffern reduziert."),
    [MOVE_FOCUS_ENERGY] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender atmet ein und bündelt Kraft.\n"
        "Die Volltrefferquote steigt dadurch."),
    [MOVE_BIDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erträgt zwei Rd. Angriffe u. schlägt\n"
        "dann mit doppelter Effektivität zurück."),
    [MOVE_METRONOME] = COMPOUND_STRING(
        "{FONT_NARROWER}Bewegt Finger, um das Gehirn zu\n"
        "stimulieren. Wählt zufällig eine Att. aus."),
    [MOVE_MIRROR_MOVE] = COMPOUND_STRING(
        "Kopiert die letzte Attacke\n"
        "des Zieles und greift es an."),
    [MOVE_SELF_DESTRUCT] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}greift{ZWS}mit{ZWS}einer{ZWS}Explosion{ZWS}alles{ZWS}im\n"
        "Umkreis{ZWS}an{ZWS}u.{ZWS}wird{ZWS}danach{ZWS}kampfunfähig."),
    [MOVE_EGG_BOMB] = COMPOUND_STRING(
        "{FONT_NARROW}Ein großes Ei wird auf das Ziel\n"
        "abgefeuert, um ihm zu schaden."),
    [MOVE_LICK] = COMPOUND_STRING(
        "{FONT_NARROWER}Leck-Attacke mit langer Zunge. Das Ziel\n"
        "wird eventuell paralysiert."),
    [MOVE_SMOG] = COMPOUND_STRING(
        "{FONT_NARROW}Angriff mit Gas. Das Ziel kann\n"
        "eventuell vergiftet werden."),
    [MOVE_SLUDGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Wirft Schlamm auf das Ziel. Dieses wird\n"
        "eventuell vergiftet."),
    [MOVE_BONE_CLUB] = COMPOUND_STRING(
        "{FONT_NARROWER}Schlägt das Ziel mit einer Keule und\n"
        "lässt es eventuell zurückschrecken."),
    [MOVE_FIRE_BLAST] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuersbrunst, die das Ziel versengt und\n"
        "ihm eventuell Verbrennungen zufügt."),
    [MOVE_WATERFALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine mächtige Attacke, durch die das\n"
        "Ziel eventuell zurückschreckt."),
    [MOVE_SWIFT] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender feuert sternförmiges\n"
        "Licht auf das Ziel."),
    [MOVE_SKULL_BASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender erhöht in Runde 1 seine\n"
        "Verteidigung und greift in Runde 2 an."),
    [MOVE_SPIKE_CANNON] = COMPOUND_STRING(
        "{FONT_NARROWER}Spitze Nadeln treffen das Ziel zwei- bis\n"
        "fünfmal hintereinander."),
    [MOVE_CONSTRICT] = COMPOUND_STRING(
        "{FONT_NARROW}Umschlingt das Ziel, verletzt\n"
        "es und senkt seine Init."),
    [MOVE_AMNESIA] = COMPOUND_STRING(
        "{FONT_NARROWER}Gedächtnisverlust, der die\n"
        "Spezial-Verteidigung stark erhöht."),
    [MOVE_KINESIS] = COMPOUND_STRING(
        "{FONT_NARROW}Verbiegt einen Löffel und senkt\n"
        "Angriff und Vert. des Ziels."),
    [MOVE_SOFT_BOILED] = COMPOUND_STRING(
        "{FONT_NARROW}KP des Anwenders werden um 50\n"
        "% der maximalen KP aufgefüllt."),
    [MOVE_HIGH_JUMP_KICK] = COMPOUND_STRING(
        "{FONT_NARROWER}Sprungtritt mit Knie. Bei Misserfolg\n"
        "verletzt sich der Anwender selbst."),
    [MOVE_GLARE] = COMPOUND_STRING(
        "Schüchtert Ziel ein, sodass\n"
        "dieses paralysiert wird."),
    [MOVE_DREAM_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Schaden an schlafendem Gegner wird\n"
        "halb Anwender gutgeschrieben."),
    [MOVE_BARRAGE] = COMPOUND_STRING(
        "{FONT_NARROW}Wirft zwei- bis fünfmal runde\n"
        "Gegenstände auf das Ziel."),
    [MOVE_LEECH_LIFE] = COMPOUND_STRING(
        "{FONT_NARROWER}Die Hälfte des zugefügten Schadens\n"
        "wird dem Anwender gutgeschrieben."),
    [MOVE_LOVELY_KISS] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender zwingt dem Ziel einen Kuss\n"
        "auf, der Schlaf verursacht."),
    [MOVE_SKY_ATTACK] = COMPOUND_STRING(
        "Angriff über 2 Runden mit\n"
        "hoher Volltrefferquote."),
    [MOVE_TRANSFORM] = COMPOUND_STRING(
        "Anwender verwandelt sich\n"
        "in ein Abbild des Gegners."),
    [MOVE_BUBBLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit Blasen. Initiative-Wert des\n"
        "Zieles wird eventuell gesenkt."),
    [MOVE_DIZZY_PUNCH] = COMPOUND_STRING(
        "Rhythmische Schläge, die\n"
        "das Ziel verwirren können."),
    [MOVE_SPORE] = COMPOUND_STRING(
        "{FONT_NARROW}Erzeugt eine Sporenwolke, die\n"
        "das Ziel in Schlaf versetzt."),
    [MOVE_FLASH] = COMPOUND_STRING(
        "{FONT_NARROW}Ein greller Blitz senkt Angriff\n"
        "und Spez.-Angr. des Ziels."),
    [MOVE_PSYWAVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Heiße{ZWS}Energiewelle{ZWS}mit{ZWS}unterschiedlicher\n"
        "Intensität{ZWS}wird{ZWS}erzeugt."),
    [MOVE_SPLASH] = COMPOUND_STRING(
        "Platscht wild herum, trifft\n"
        "und erhöht die eigene Init."),
    [MOVE_ACID_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Verflüssigt Körperzellen des Anwenders.\n"
        "Erhöht den Verteidigungs-Wert stark."),
    [MOVE_CRABHAMMER] = COMPOUND_STRING(
        "Schlägt mit Schere zu. Hohe\n"
        "Volltrefferquote."),
    [MOVE_EXPLOSION] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. explodiert, richtet bei allen PKMN\n"
        "großen Schaden an u. wird besiegt."),
    [MOVE_FURY_SWIPES] = COMPOUND_STRING(
        "{FONT_NARROWER}Beharkt das Ziel zwei- bis fünfmal mit\n"
        "scharfen Klauen oder Sicheln."),
    [MOVE_BONEMERANG] = COMPOUND_STRING(
        "Ein Bumerang aus Knochen,\n"
        "der zweimal trifft."),
    [MOVE_REST] = COMPOUND_STRING(
        "{FONT_NARROWER}Die{ZWS}KP{ZWS}des{ZWS}Anwenders{ZWS}werden{ZWS}aufgefüllt.\n"
        "Dafür{ZWS}wird{ZWS}er{ZWS}allerdings{ZWS}schläfrig."),
    [MOVE_ROCK_SLIDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Schleudert riesige Felsen auf gegn.\n"
        "PKMN, die evtl. zurückschrecken."),
    [MOVE_HYPER_FANG] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit scharfen Reißzähnen. Ziel\n"
        "schreckt eventuell zurück."),
    [MOVE_SHARPEN] = COMPOUND_STRING(
        "{FONT_NARROW}Schlitzt mit scharfen Kanten\n"
        "und erhöht den Angriff."),
    [MOVE_TRI_ATTACK] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuert Strahlen ab. Verursacht evtl.\n"
        "Paralyse, Verbrennung oder Einfrieren."),
    [MOVE_SUPER_FANG] = COMPOUND_STRING(
        "{FONT_NARROWER}Greift mit scharfen Reißzähnen an. KP\n"
        "des Zieles werden halbiert."),
    [MOVE_SLASH] = COMPOUND_STRING(
        "{FONT_NARROW}Hieb mit Klauen oder Ähnlichem.\n"
        "Hohe Volltrefferquote."),
    [MOVE_SUBSTITUTE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. setzt eine kleine Menge an KP ein,\n"
        "um einen Doppelgänger zu erzeugen."),
    [MOVE_STRUGGLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff nur bei verbrauchten AP.\n"
        "Anwender verletzt sich selbst leicht."),
    [MOVE_SKETCH] = COMPOUND_STRING(
        "Kopiert stets die letzte\n"
        "gegn. Attacke."),
    [MOVE_TRIPLE_KICK] = COMPOUND_STRING(
        "{FONT_NARROWER}Tritt Gegner 3-mal nacheinander. Die\n"
        "Härte der Tritte nimmt zu."),
    [MOVE_THIEF] = COMPOUND_STRING(
        "{FONT_NARROWER}Gegnerisches Item kann gestohlen\n"
        "werden, wenn Anwender kein Item hält."),
    [MOVE_SPIDER_WEB] = COMPOUND_STRING(
        "Wickelt das Ziel ein. Flucht\n"
        "oder Tausch unmöglich."),
    [MOVE_MIND_READER] = COMPOUND_STRING(
        "{FONT_NARROWER}Ahnt{ZWS}gegn.{ZWS}Aktion{ZWS}voraus,{ZWS}um{ZWS}zu\n"
        "gewährleisten,{ZWS}dass{ZWS}nächste{ZWS}Att.{ZWS}trifft."),
    [MOVE_NIGHTMARE] = COMPOUND_STRING(
        "{FONT_NARROW}Dem schlafenden Gegner wird in\n"
        "jeder Runde Schaden zugefügt."),
    [MOVE_FLAME_WHEEL] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuer-Attacke, die beim Ziel eventuell\n"
        "Verbrennungen verursacht."),
    [MOVE_SNORE] = COMPOUND_STRING(
        "{FONT_NARROW}Attacke nur im Schlaf möglich.\n"
        "Ziel schreckt eventuell zurück."),
    [MOVE_CURSE] = COMPOUND_STRING(
        "{FONT_NARROWER}Att., deren Wirkung davon abhängt, ob\n"
        "der Anw. ein Geister-PKMN ist."),
    [MOVE_FLAIL] = COMPOUND_STRING(
        "{FONT_NARROW}Attacke richtet mehr Schaden\n"
        "an, wenn eigene KP niedrig sind."),
    [MOVE_CONVERSION_2] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender ändert Typ und wird gegen\n"
        "letzten Angriffstyp resistent."),
    [MOVE_AEROBLAST] = COMPOUND_STRING(
        "{FONT_NARROW}Erzeugt Luftstrudel gegen das\n"
        "Ziel. Hohe Volltrefferquote."),
    [MOVE_REVERSAL] = COMPOUND_STRING(
        "{FONT_NARROW}Richtet mehr Schaden an, wenn\n"
        "eigene KP niedrig sind."),
    [MOVE_PROTECT] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. verstärkt seine Abwehr u. wird so\n"
        "vor jeder Att. geschützt."),
    [MOVE_MACH_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender greift mit einem\n"
        "extrem schnellen Hieb an."),
    [MOVE_SCARY_FACE] = COMPOUND_STRING(
        "{FONT_NARROWER}Jagt dem Ziel mit einer Grimasse Angst\n"
        "ein. Dessen Initiative-Wert sinkt stark."),
    [MOVE_FEINT_ATTACK] = COMPOUND_STRING(
        "{FONT_NARROWER}Zieht Gegner heran und entwaffnet ihn.\n"
        "Ein Treffer ist gewiss."),
    [MOVE_SWEET_KISS] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender küsst das Ziel, das durch\n"
        "diese Niedlichkeit verwirrt wird."),
    [MOVE_BELLY_DRUM] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. maximiert den Angriffs-Wert auf\n"
        "Kosten der Hälfte seiner maximalen KP."),
    [MOVE_SLUDGE_BOMB] = COMPOUND_STRING(
        "{FONT_NARROWER}Wirft Schlamm auf das Ziel. Dieses wird\n"
        "eventuell vergiftet."),
    [MOVE_MUD_SLAP] = COMPOUND_STRING(
        "{FONT_NARROW}Schleudert Schlamm ins Gesicht\n"
        "und senkt die Initiative."),
    [MOVE_OCTAZOOKA] = COMPOUND_STRING(
        "Verschießt klebrige Tinte.\n"
        "Senkt evtl. die Initiative."),
    [MOVE_SPIKES] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. legt Stacheln um das Ziel aus,\n"
        "durch die es wiederholt Schaden nimmt."),
    [MOVE_ZAP_CANNON] = COMPOUND_STRING(
        "{FONT_NARROWER}Kanonenähnlicher Elektro-Schuss, der\n"
        "schadet und paralysiert."),
    [MOVE_FORESIGHT] = COMPOUND_STRING(
        "Durchschaut das Ziel und\n"
        "greift an. Trifft immer."),
    [MOVE_DESTINY_BOND] = COMPOUND_STRING(
        "{FONT_NARROW}Wird der Anwender besiegt, gilt\n"
        "das auch für den Gegner."),
    [MOVE_PERISH_SONG] = COMPOUND_STRING(
        "{FONT_NARROWER}Wer diese Musik hört, wird nach drei\n"
        "Runden besiegt. Rettung durch Tausch."),
    [MOVE_ICY_WIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Eis-Att., die gegn. PKMN Schaden zufügt\n"
        "u. ihren Init.-Wert senkt."),
    [MOVE_DETECT] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. verstärkt seine Abwehr u. wird so\n"
        "vor jeder Att. geschützt."),
    [MOVE_BONE_RUSH] = COMPOUND_STRING(
        "{FONT_NARROWER}Greift Ziel zwei- bis fünfmal in Folge\n"
        "mit einem harten Knochen an."),
    [MOVE_LOCK_ON] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. visiert das Ziel an u. trifft in der\n"
        "nächsten Runde garantiert."),
    [MOVE_OUTRAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. gerät in Rage u. greift an. Nach\n"
        "Einsatz der Att. ist er verwirrt."),
    [MOVE_SANDSTORM] = COMPOUND_STRING(
        "{FONT_NARROWER}Sandsturm für fünf Runden. Kein Effekt\n"
        "bei Gestein, Boden und Stahl."),
    [MOVE_GIGA_DRAIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Starke Attacke! Absorbiert die Hälfte\n"
        "des angerichteten Schadens."),
    [MOVE_ENDURE] = COMPOUND_STRING(
        "{FONT_NARROWER}1 KP bleibt nach gegn. Att. stets übrig.\n"
        "Misserfolg bei Wiederholung möglich."),
    [MOVE_CHARM] = COMPOUND_STRING(
        "{FONT_NARROW}Betört das Ziel und reduziert\n"
        "dessen Angriffs-Wert stark."),
    [MOVE_ROLLOUT] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift an, indem er wie\n"
        "ein Fels auf das Ziel zurollt."),
    [MOVE_FALSE_SWIPE] = COMPOUND_STRING(
        "Ein Angriff, der dem Ziel\n"
        "zumindest 1 KP lässt."),
    [MOVE_SWAGGER] = COMPOUND_STRING(
        "{FONT_NARROW}Verwirrt das Ziel und erhöht\n"
        "dessen Angriffs-Wert stark."),
    [MOVE_MILK_DRINK] = COMPOUND_STRING(
        "{FONT_NARROW}KP des Anwenders werden um 50\n"
        "% der maximalen KP aufgefüllt."),
    [MOVE_SPARK] = COMPOUND_STRING(
        "Eine Elektro-Attacke, die\n"
        "das Ziel paralysieren kann."),
    [MOVE_FURY_CUTTER] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine{ZWS}Attacke{ZWS}mit{ZWS}Scheren{ZWS}oder{ZWS}Klauen,\n"
        "deren{ZWS}Härte{ZWS}bei{ZWS}jedem{ZWS}Treffer{ZWS}zunimmt."),
    [MOVE_STEEL_WING] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. greift mit harten Flügeln an. Seine\n"
        "Vert. wird evtl. erhöht."),
    [MOVE_MEAN_LOOK] = COMPOUND_STRING(
        "Böser Blick, der die Flucht\n"
        "des Zieles vereitelt."),
    [MOVE_ATTRACT] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff auf Anwender vom anderen\n"
        "Geschlecht wird unwahrscheinlich."),
    [MOVE_SLEEP_TALK] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender setzt per Zufall eine ihm\n"
        "bekannte Attacke im Schlaf ein."),
    [MOVE_HEAL_BELL] = COMPOUND_STRING(
        "{FONT_NARROW}Läutet beruhigend und heilt\n"
        "alle Statusprobleme im Team."),
    [MOVE_RETURN] = COMPOUND_STRING(
        "{FONT_NARROWER}Die Attacke wird stärker, je mehr der\n"
        "Anwender seinen Trainer mag."),
    [MOVE_PRESENT] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Bombe als Geschenk. Kann auch KP\n"
        "des Zieles wiederherstellen."),
    [MOVE_FRUSTRATION] = COMPOUND_STRING(
        "{FONT_NARROWER}Die Attacke wird stärker, je weniger\n"
        "der Anwender seinen Trainer mag."),
    [MOVE_SAFEGUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Team des Anwenders ist fünf Runden\n"
        "lang vor Statusproblemen geschützt."),
    [MOVE_PAIN_SPLIT] = COMPOUND_STRING(
        "{FONT_NARROW}Addiert KP von Anwender und\n"
        "Ziel. Teilt sie gerecht auf."),
    [MOVE_SACRED_FIRE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mystische Feuer-Attacke, durch die das\n"
        "Ziel eventuell Verbrennungen erleidet."),
    [MOVE_MAGNITUDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erdbebenartiger Angriff von zufälliger\n"
        "Stärke gegen alle stehenden Gegner."),
    [MOVE_DYNAMIC_PUNCH] = COMPOUND_STRING(
        "Kräftiger Schlag, der das\n"
        "Ziel bei Erfolg verwirrt."),
    [MOVE_MEGAHORN] = COMPOUND_STRING(
        "{FONT_NARROW}Brutaler Ramm-Angriff mit\n"
        "spitzem, beeindruckendem Horn."),
    [MOVE_DRAGON_BREATH] = COMPOUND_STRING(
        "{FONT_NARROWER}Fegt{ZWS}das{ZWS}Ziel{ZWS}mit{ZWS}zerstörerisch{ZWS}heißem\n"
        "Atem{ZWS}weg.{ZWS}Paralysiert{ZWS}das{ZWS}Ziel{ZWS}eventuell."),
    [MOVE_BATON_PASS] = COMPOUND_STRING(
        "{FONT_NARROWER}Tauscht das eigene Pokémon aus. Alle\n"
        "Statusveränderungen bleiben bestehen."),
    [MOVE_PURSUIT] = COMPOUND_STRING(
        "{FONT_NARROWER}Die Attacke richtet beim Ziel doppelten\n"
        "Schaden an, falls es ausgetauscht wird."),
    [MOVE_RAPID_SPIN] = COMPOUND_STRING(
        "Trifft den Gegner durch\n"
        "Drehen mit max. Tempo."),
    [MOVE_SWEET_SCENT] = COMPOUND_STRING(
        "Süßer Duft senkt Vert. und\n"
        "Spez.-Vert. beider Gegner."),
    [MOVE_IRON_TAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Att. mit hartem Eisenschweif. Senkt\n"
        "evtl. den Vert.s-Wert des Zieles."),
    [MOVE_METAL_CLAW] = COMPOUND_STRING(
        "{FONT_NARROWER}Klauen-Attacke, die eventuell den\n"
        "Angriffs-Wert des Anwenders erhöht."),
    [MOVE_VITAL_THROW] = COMPOUND_STRING(
        "{FONT_NARROW}Anwender greift als Zweiter an,\n"
        "dafür aber Treffergarantie."),
    [MOVE_MORNING_SUN] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender badet in angenehmem\n"
        "Sonnenlicht und regeneriert KP."),
    [MOVE_SYNTHESIS] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. erzeugt durch Fotosynthese\n"
        "Nährstoffe u. regeneriert KP."),
    [MOVE_MOONLIGHT] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender badet in sanftem\n"
        "Mondlicht und regeneriert KP."),
    [MOVE_HIDDEN_POWER] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Typ dieser Attacke ändert sich je\n"
        "nachdem, welches Pokémon sie einsetzt."),
    [MOVE_CROSS_CHOP] = COMPOUND_STRING(
        "{FONT_NARROWER}Doppelter Hieb mit den Unterarmen.\n"
        "Hohe Volltrefferquote."),
    [MOVE_TWISTER] = COMPOUND_STRING(
        "Trifft das Ziel mit einem\n"
        "heftigen Wirbelsturm."),
    [MOVE_RAIN_DANCE] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht Stärke von\n"
        "WASSER-Attacken 5 Runden lang."),
    [MOVE_SUNNY_DAY] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht Stärke von\n"
        "FEUER-Attacken 5 Runden lang."),
    [MOVE_MIRROR_COAT] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontert die Spezial-Attacke des\n"
        "Gegners mit doppeltem Schaden."),
    [MOVE_PSYCH_UP] = COMPOUND_STRING(
        "{FONT_NARROWER}Selbsthypnose des Anw. zur Kopie der\n"
        "Statusveränderungen des Gegners."),
    [MOVE_EXTREME_SPEED] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift an, indem er\n"
        "extrem schnell auf das Ziel zustürmt."),
    [MOVE_ANCIENT_POWER] = COMPOUND_STRING(
        "{FONT_NARROW}Angriff mit antiker Kraft, der\n"
        "alle Statuswerte erhöhen kann."),
    [MOVE_SHADOW_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Bewirft das Ziel mit einem gruseligen\n"
        "Ball u. senkt evtl. dessen Spez.-Vert.."),
    [MOVE_FUTURE_SIGHT] = COMPOUND_STRING(
        "{FONT_NARROWER}Zwei Runden, nachdem Seher eingesetzt\n"
        "wurde, erfolgt der Angriff."),
    [MOVE_ROCK_SMASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. greift mit einem Hieb an u. senkt\n"
        "evtl. die Vert. getroffener Gegner."),
    [MOVE_BEAT_UP] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Team nimmt aktiv am Kampf teil. Je\n"
        "mehr Pokémon, desto stärker."),
    [MOVE_FAKE_OUT] = COMPOUND_STRING(
        "{FONT_NARROWER}Attacke trifft zuerst. Gegner schreckt\n"
        "zurück. Gelingt nur in der 1. Runde."),
    [MOVE_SPIT_UP] = COMPOUND_STRING(
        "{FONT_NARROWER}Entlädt die Kraft, die während des\n"
        "Einsatzes von Horter gesammelt wurde."),
    [MOVE_SWALLOW] = COMPOUND_STRING(
        "Absorbiert die gehortete\n"
        "Kraft, um KP aufzufüllen."),
    [MOVE_HEAT_WAVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ziele werden von Sturm aus heißer Luft\n"
        "getroffen u. verbrennen sich evtl.."),
    [MOVE_TORMENT] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzürnt das Ziel, um wiederholten\n"
        "Einsatz derselben Att. zu verhindern."),
    [MOVE_FLATTER] = COMPOUND_STRING(
        "{FONT_NARROWER}Schmeichelt dem Ziel. Verwirrt es,\n"
        "erhöht aber dessen Spezial-Angriff."),
    [MOVE_WILL_O_WISP] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. feuert unheimliche Flammen ab, die\n"
        "beim Ziel Verbrennungen verursachen."),
    [MOVE_MEMENTO] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. ist besiegt u. senkt den gegn.\n"
        "Angriffs-Wert u. Spez.-Angr. stark."),
    [MOVE_FACADE] = COMPOUND_STRING(
        "{FONT_NARROWER}Doppelte Stärke nach Verbrennung,\n"
        "Paralyse oder Vergiftung."),
    [MOVE_FOCUS_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff, der zuletzt erfolgt. Der\n"
        "Anwender schreckt evtl. zurück."),
    [MOVE_SMELLING_SALTS] = COMPOUND_STRING(
        "{FONT_NARROWER}Doppelt wirksam gegen paralysierte\n"
        "Gegner, heilt sie aber auch davon."),
    [MOVE_FOLLOW_ME] = COMPOUND_STRING(
        "{FONT_NARROWER}Zieht Aufmerksamkeit auf sich. Gegner\n"
        "greifen nur den Anwender an."),
    [MOVE_NATURE_POWER] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit der Kraft der Natur. Die\n"
        "Wirkung dieser Att. ist ortsabhängig."),
    [MOVE_CHARGE] = COMPOUND_STRING(
        "{FONT_NARROW}Lädt Energie für den kommenden\n"
        "ELEKTRO-Angriff auf."),
    [MOVE_HELPING_HAND] = COMPOUND_STRING(
        "{FONT_NARROW}Anwender steigert die Stärke\n"
        "der Attacke eines Mitstreiters."),
    [MOVE_TRICK] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender überrumpelt das Ziel und\n"
        "tauscht mit ihm die getragenen Items."),
    [MOVE_ROLE_PLAY] = COMPOUND_STRING(
        "Ahmt das Ziel nach und\n"
        "kopiert seine Fähigkeit."),
    [MOVE_WISH] = COMPOUND_STRING(
        "Ein Wunsch, der KP auffüllt.\n"
        "Die Erfüllung braucht Zeit."),
    [MOVE_ASSIST] = COMPOUND_STRING(
        "{FONT_NARROW}Greift zufällig mit einer\n"
        "Attacke eines Mitstreiters an."),
    [MOVE_INGRAIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Verwurzelung füllt jede Runde KP auf.\n"
        "Austausch und Flucht sind unmöglich."),
    [MOVE_SUPERPOWER] = COMPOUND_STRING(
        "{FONT_NARROWER}Starke Att., die jedoch auch den\n"
        "Angriff u. die Vert. des Anw. senkt."),
    [MOVE_MAGIC_COAT] = COMPOUND_STRING(
        "{FONT_NARROW}Alle Status-Attacken wie\n"
        "Egelsamen werden reflektiert."),
    [MOVE_RECYCLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Recycling eines getragenen Items, das\n"
        "zuvor im Kampf verwendet wurde."),
    [MOVE_REVENGE] = COMPOUND_STRING(
        "Attacke wird stärker, wenn\n"
        "Anwender Schaden nimmt."),
    [MOVE_BRICK_BREAK] = COMPOUND_STRING(
        "Durchbricht Barrieren wie\n"
        "Lichtschild und Reflektor."),
    [MOVE_YAWN] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender gähnt und das Ziel schläft in\n"
        "der nächsten Runde ein."),
    [MOVE_ENDEAVOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Wird stärker, wenn KP des Anwenders\n"
        "geringer als KP des Gegners sind."),
    [MOVE_ERUPTION] = COMPOUND_STRING(
        "{FONT_NARROWER}Je höher die KP des Benutzers sind,\n"
        "desto mehr Schaden wird angerichtet."),
    [MOVE_SKILL_SWAP] = COMPOUND_STRING(
        "{FONT_NARROW}Anwender tauscht seine\n"
        "Fähigkeit mit der des Zieles."),
    [MOVE_IMPRISON] = COMPOUND_STRING(
        "{FONT_NARROWER}Hindert Gegner am Einsatz von Att., die\n"
        "der Anw. selbst auch kennt."),
    [MOVE_REFRESH] = COMPOUND_STRING(
        "{FONT_NARROW}Selbstheilung bei Vergiftung,\n"
        "Paralyse und Verbrennung."),
    [MOVE_GRUDGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Wird der Anwender besiegt, werden AP\n"
        "der Finalattacke gelöscht."),
    [MOVE_SNATCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Raubt den Effekt heilender oder Werte\n"
        "verändernder Attacken des Zieles."),
    [MOVE_SECRET_POWER] = COMPOUND_STRING(
        "Die Wirkung dieser Attacke\n"
        "ist ortsabhängig."),
    [MOVE_DIVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender taucht in Runde 1 ab und\n"
        "greift in Runde 2 aus der Tiefe an."),
    [MOVE_ARM_THRUST] = COMPOUND_STRING(
        "{FONT_NARROWER}Schläge mit geradem Arm, die das Ziel\n"
        "zwei- bis fünfmal treffen."),
    [MOVE_CAMOUFLAGE] = COMPOUND_STRING(
        "Die Elementklasse des\n"
        "Pokémon hängt vom Ort ab."),
    [MOVE_LUSTER_PURGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit einem grellen Licht, der die\n"
        "Spez.-Vert. des Zieles evtl. senkt."),
    [MOVE_MIST_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff{ZWS}mit{ZWS}einer{ZWS}Nebelwolke{ZWS}aus{ZWS}Daunen.\n"
        "Senkt{ZWS}evtl.{ZWS}den{ZWS}Spez.-Angr.{ZWS}des{ZWS}Zieles."),
    [MOVE_FEATHER_DANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Hüllt das Ziel in Daunen und senkt\n"
        "dessen Angriffs-Wert stark."),
    [MOVE_TEETER_DANCE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Wackeltanz, der alle\n"
        "Pokémon im Umkreis verwirrt."),
    [MOVE_BLAZE_KICK] = COMPOUND_STRING(
        "{FONT_NARROWER}Getroffene Gegner erleiden eventuell\n"
        "Verbrennungen. Hohe Volltrefferquote."),
    [MOVE_ICE_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Attacke, die fünf Runden dauert. Die\n"
        "Härte nimmt von Mal zu Mal zu."),
    [MOVE_NEEDLE_ARM] = COMPOUND_STRING(
        "{FONT_NARROW}Angriff mit dornigen Armen. Das\n"
        "Ziel schreckt eventuell zurück."),
    [MOVE_SLACK_OFF] = COMPOUND_STRING(
        "{FONT_NARROWER}Durch Müßiggang werden KP des Anw.\n"
        "um 50 % der maximalen KP aufgefüllt."),
    [MOVE_HYPER_VOICE] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift das Ziel mit laut\n"
        "widerhallenden Schallwellen an."),
    [MOVE_POISON_FANG] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit giftigen Reißzähnen. Das\n"
        "Ziel wird eventuell schwer vergiftet."),
    [MOVE_CRUSH_CLAW] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit scharfen Klauen. Senkt\n"
        "eventuell den Verteidigungs-Wert."),
    [MOVE_METEOR_MASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit einem harten, schnellen\n"
        "Schlag. Erhöht eventuell Angriffs-Wert."),
    [MOVE_ASTONISH] = COMPOUND_STRING(
        "Anwender greift mit einem\n"
        "Schrei an."),
    [MOVE_WEATHER_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Typ u. Stärke der Att. sind vom Wetter\n"
        "zum Zeitpunkt der Anwendung abhängig."),
    [MOVE_AROMATHERAPY] = COMPOUND_STRING(
        "{FONT_NARROW}Heilt alle Statusprobleme des\n"
        "Teams mit beruhigendem Duft."),
    [MOVE_FAKE_TEARS] = COMPOUND_STRING(
        "{FONT_NARROWER}Täuscht Weinen vor, um die Spez.-Vert.\n"
        "des Zieles stark zu senken."),
    [MOVE_AIR_CUTTER] = COMPOUND_STRING(
        "{FONT_NARROWER}Greift das Ziel mit rasierklingenartigem\n"
        "Wind an. Hohe Volltrefferquote."),
    [MOVE_OVERHEAT] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit voller Kraft, der den SP.\n"
        "ANG. d. Anwenders deutlich senkt."),
    [MOVE_ODOR_SLEUTH] = COMPOUND_STRING(
        "Wittert das Ziel und greift\n"
        "an. Trifft immer."),
    [MOVE_ROCK_TOMB] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit Felsen. Bei Erfolg wird der\n"
        "Initiative-Wert des Zieles gesenkt."),
    [MOVE_SILVER_WIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit Silberstaub. Evtl. werden\n"
        "alle Werte des Anw. erhöht."),
    [MOVE_METAL_SOUND] = COMPOUND_STRING(
        "{FONT_NARROWER}Stößt einen spitzen Schrei aus, der die\n"
        "Spez.-Vert. des Zieles stark senkt."),
    [MOVE_GRASS_WHISTLE] = COMPOUND_STRING(
        "{FONT_NARROW}Versetzt das Ziel durch eine\n"
        "schöne Melodie in Tiefschlaf."),
    [MOVE_TICKLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Bringt das Ziel zum Lachen u. senkt\n"
        "dadurch dessen Angriff u. Vert.."),
    [MOVE_COSMIC_POWER] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht Vert. u. Spez.-Vert.\n"
        "durch eine mystische Kraft."),
    [MOVE_WATER_SPOUT] = COMPOUND_STRING(
        "{FONT_NARROWER}Wasser-Attacke, die wirkungsvoller ist,\n"
        "wenn KP des Anwenders hoch sind."),
    [MOVE_SIGNAL_BEAM] = COMPOUND_STRING(
        "Strahlenattacke, die das\n"
        "Ziel eventuell verwirrt."),
    [MOVE_SHADOW_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}verbirgt{ZWS}sich{ZWS}im{ZWS}Schatten{ZWS}u.{ZWS}greift\n"
        "mit{ZWS}einem{ZWS}schnellen{ZWS}Faustschlag{ZWS}an."),
    [MOVE_EXTRASENSORY] = COMPOUND_STRING(
        "Besonderer Angriff mit\n"
        "einer unsichtbaren Kraft."),
    [MOVE_SKY_UPPERCUT] = COMPOUND_STRING(
        "Kinnhaken, der das Ziel gen\n"
        "Himmel schickt."),
    [MOVE_MUDDY_WATER] = COMPOUND_STRING(
        "{FONT_NARROW}Greift mit schlammigem Wasser\n"
        "an. Senkt evtl. die Init."),
    [MOVE_BULLET_SEED] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. feuert fünfmal hintereinander mit\n"
        "großer Wucht Samen ab."),
    [MOVE_AERIAL_ACE] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender irritiert das Ziel mit\n"
        "schnellen Bewegungen und greift an."),
    [MOVE_ICICLE_SPEAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift an, indem er fünf\n"
        "spitze Eiszapfen auf einmal abschießt."),
    [MOVE_IRON_DEFENSE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. macht seine Haut stahlhart u.\n"
        "erhöht so für einige Zeit seine Vert.."),
    [MOVE_BLOCK] = COMPOUND_STRING(
        "Anwender versperrt den\n"
        "Fluchtweg des Zieles."),
    [MOVE_HOWL] = COMPOUND_STRING(
        "{FONT_NARROW}Heult und erhöht Angriff und\n"
        "Vert. von sich und Partner."),
    [MOVE_DRAGON_CLAW] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift das Ziel mit\n"
        "riesigen, scharfen Klauen an."),
    [MOVE_BULK_UP] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. spannt seine Muskeln an, um den\n"
        "Angriff u. die Vert. zu erhöhen."),
    [MOVE_BOUNCE] = COMPOUND_STRING(
        "Springt hoch u. landet in\n"
        "nächstem Zug. Evtl. Para."),
    [MOVE_MUD_SHOT] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit Lehm, der den\n"
        "Initiative-Wert des Zieles senkt."),
    [MOVE_POISON_TAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit hoher Volltrefferquote. Der\n"
        "Gegner wird evtl. vergiftet."),
    [MOVE_COVET] = COMPOUND_STRING(
        "{FONT_NARROWER}Bittet charmant um das getragene\n"
        "Item des Zieles und stiehlt es dann."),
    [MOVE_VOLT_TACKLE] = COMPOUND_STRING(
        "{FONT_NARROW}Angriff mit Elektro-Tackle. Der\n"
        "Anwender verletzt sich dabei."),
    [MOVE_MAGICAL_LEAF] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender verstreut geheimnisvolle\n"
        "Blätter, die das Ziel verfolgen."),
    [MOVE_CALM_MIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht Spez.-Angr. u. Spez.-Vert. durch\n"
        "Konzentration."),
    [MOVE_LEAF_BLADE] = COMPOUND_STRING(
        "{FONT_NARROW}Hieb mit scharfkantigem Blatt.\n"
        "Hohe Volltrefferquote."),
    [MOVE_DRAGON_DANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein mystischer Tanz, der den Angriffs-\n"
        "und Initiative-Wert erhöht."),
    [MOVE_ROCK_BLAST] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender feuert fünfmal\n"
        "hintereinander harte Felsen ab."),
    [MOVE_SHOCK_WAVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit schnellem Elektro-Schlag.\n"
        "Ausweichen nicht möglich."),
    [MOVE_WATER_PULSE] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit Wasserwelle, die das Ziel\n"
        "eventuell verwirren kann."),
    [MOVE_DOOM_DESIRE] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit gebündeltem Licht erfolgt\n"
        "zwei Runden nach Attackeneinsatz."),
    [MOVE_PSYCHO_BOOST] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff{ZWS}mit{ZWS}voller{ZWS}Kraft.{ZWS}Der{ZWS}Rückstoß\n"
        "der{ZWS}Att.{ZWS}senkt{ZWS}den{ZWS}Spez.-Angr.{ZWS}des{ZWS}Anw.."),
    [MOVE_ROOST] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender landet und ruht sich aus. Die\n"
        "KP des Anwenders werden aufgefüllt."),
    [MOVE_GRAVITY] = COMPOUND_STRING(
        "Verstärkt die Schwerkraft.\n"
        "Schweben wirkt nicht mehr."),
    [MOVE_MIRACLE_EYE] = COMPOUND_STRING(
        "Ein psychischer Blick, der\n"
        "verletzt. Trifft immer."),
    [MOVE_WAKE_UP_SLAP] = COMPOUND_STRING(
        "Stark gegen schlafende\n"
        "Ziele, weckt sie aber auf."),
    [MOVE_HAMMER_ARM] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender trifft mit einem starken\n"
        "Hieb. Senkt Initiative des Anwenders."),
    [MOVE_GYRO_BALL] = COMPOUND_STRING(
        "Schnelle Drehung. Stärker\n"
        "gegen schnellere Ziele."),
    [MOVE_HEALING_WISH] = COMPOUND_STRING(
        "{FONT_NARROW}Anwender wird besiegt. Heilt\n"
        "das nächste Pokémon voll."),
    [MOVE_BRINE] = COMPOUND_STRING(
        "Doppelter Schaden, wenn\n"
        "das Ziel max. halbe KP hat."),
    [MOVE_NATURAL_GIFT] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. zieht aus seiner derzeitigen Beere\n"
        "Kraft. Att. hängt von der Beere ab."),
    [MOVE_FEINT] = COMPOUND_STRING(
        "{FONT_NARROW}Trifft auch geschützte Ziele\n"
        "und hebt den Schutz auf."),
    [MOVE_PLUCK] = COMPOUND_STRING(
        "Frisst die Beere des Ziels\n"
        "und erhält ihren Effekt."),
    [MOVE_ACUPRESSURE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender übt Druck auf Stresspunkte\n"
        "aus und erhöht einen Statuswert stark."),
    [MOVE_METAL_BURST] = COMPOUND_STRING(
        "Schlägt stark zurück gegen\n"
        "den letzten Angreifer."),
    [MOVE_U_TURN] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift an und eilt danach\n"
        "an die Seite seines Trainers zurück."),
    [MOVE_CLOSE_COMBAT] = COMPOUND_STRING(
        "Nahkampf. Senkt Vert. und\n"
        "Spez.-Vert. des Anwenders."),
    [MOVE_PAYBACK] = COMPOUND_STRING(
        "Stärker, wenn der Anwender\n"
        "als Letzter handelt."),
    [MOVE_ASSURANCE] = COMPOUND_STRING(
        "{FONT_NARROW}Stärker, wenn das Ziel in der\n"
        "Runde schon Schaden nahm."),
    [MOVE_EMBARGO] = COMPOUND_STRING(
        "{FONT_NARROW}Verhindert, dass auf das Ziel\n"
        "Items verwendet werden."),
    [MOVE_FLING] = COMPOUND_STRING(
        "Wirft das getragene Item.\n"
        "Effekt hängt vom Item ab."),
    [MOVE_PSYCHO_SHIFT] = COMPOUND_STRING(
        "{FONT_NARROW}Überträgt eigene\n"
        "Statusprobleme auf das Ziel."),
    [MOVE_TRUMP_CARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Je weniger AP diese Attacke hat, desto\n"
        "höher fällt ihre Stärke aus."),
    [MOVE_HEAL_BLOCK] = COMPOUND_STRING(
        "Gegner können sich 5\n"
        "Runden lang nicht heilen."),
    [MOVE_WRING_OUT] = COMPOUND_STRING(
        "Je mehr KP das Ziel hat,\n"
        "desto stärker die Attacke."),
    [MOVE_POWER_TRICK] = COMPOUND_STRING(
        "{FONT_NARROW}Tauscht den eigenen Angriff mit\n"
        "der Verteidigung."),
    [MOVE_GASTRO_ACID] = COMPOUND_STRING(
        "Magensäfte unterdrücken\n"
        "die Fähigkeit des Ziels."),
    [MOVE_LUCKY_CHANT] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}singt{ZWS}eine{ZWS}Beschwörungsformel,{ZWS}die\n"
        "Volltreffer{ZWS}gegen{ZWS}sein{ZWS}Team{ZWS}verhindert."),
    [MOVE_ME_FIRST] = COMPOUND_STRING(
        "Führt die Attacke des Ziels\n"
        "zuerst und stärker aus."),
    [MOVE_COPYCAT] = COMPOUND_STRING(
        "Ahmt die zuletzt\n"
        "eingesetzte Attacke nach."),
    [MOVE_POWER_SWAP] = COMPOUND_STRING(
        "{FONT_NARROW}Tauscht Angriffs- und\n"
        "Spez.-Angr.-Werte mit dem Ziel."),
    [MOVE_GUARD_SWAP] = COMPOUND_STRING(
        "{FONT_NARROW}Tauscht Vert.- und\n"
        "Spez.-Vert.-Werte mit dem Ziel."),
    [MOVE_PUNISHMENT] = COMPOUND_STRING(
        "Stärker, je mehr das Ziel\n"
        "seine Werte erhöht hat."),
    [MOVE_LAST_RESORT] = COMPOUND_STRING(
        "{FONT_NARROW}Erst einsetzbar, wenn alle\n"
        "anderen Attacken genutzt sind."),
    [MOVE_WORRY_SEED] = COMPOUND_STRING(
        "{FONT_NARROWER}Ziel wird bepflanzt. Wandelt Fähigkeit in\n"
        "Insomnia um. Verhindert so Schlaf."),
    [MOVE_SUCKER_PUNCH] = COMPOUND_STRING(
        "Greift zuerst an, wenn das\n"
        "Ziel angreifen will."),
    [MOVE_TOXIC_SPIKES] = COMPOUND_STRING(
        "{FONT_NARROW}Giftstacheln vergiften Gegner,\n"
        "die eingewechselt werden."),
    [MOVE_HEART_SWAP] = COMPOUND_STRING(
        "{FONT_NARROWER}Tauscht alle Statusveränderungen mit\n"
        "dem Ziel."),
    [MOVE_AQUA_RING] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. umgibt sich mit einem Schleier aus\n"
        "Wasser u. regeneriert nach u. nach KP."),
    [MOVE_MAGNET_RISE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. schwebt für fünf Rd. durch\n"
        "elektrisch erzeugten Magnetismus."),
    [MOVE_FLARE_BLITZ] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}hüllt{ZWS}sich{ZWS}in{ZWS}Flammen{ZWS}u.{ZWS}stürmt{ZWS}auf\n"
        "Gegner.{ZWS}Anw.{ZWS}nimmt{ZWS}dabei{ZWS}auch{ZWS}Schaden."),
    [MOVE_FORCE_PALM] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird mit einer Schockwelle\n"
        "angegriffen, die es evtl. paralysiert."),
    [MOVE_AURA_SPHERE] = COMPOUND_STRING(
        "Eine Aura-Kugel, der man\n"
        "nicht ausweichen kann."),
    [MOVE_ROCK_POLISH] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. reduziert so gut wie möglich den\n"
        "Luftwiderstand. Steigert Init. enorm."),
    [MOVE_POISON_JAB] = COMPOUND_STRING(
        "Ein Giftstich, der das Ziel\n"
        "evtl. vergiftet."),
    [MOVE_DARK_PULSE] = COMPOUND_STRING(
        "Finstere Aura. Ziel\n"
        "schreckt evtl. zurück."),
    [MOVE_NIGHT_SLASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. schneidet das Ziel bei der ersten\n"
        "Gelegenheit. Hohe Volltreffer-Rate."),
    [MOVE_AQUA_TAIL] = COMPOUND_STRING(
        "Schwingt den Schweif wie\n"
        "eine Welle."),
    [MOVE_SEED_BOMB] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}lässt{ZWS}eine{ZWS}Menge{ZWS}Samen{ZWS}mit{ZWS}harter\n"
        "Schale{ZWS}von{ZWS}oben{ZWS}auf{ZWS}das{ZWS}Ziel{ZWS}fallen."),
    [MOVE_AIR_SLASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird mit einer Luftklinge\n"
        "angegriffen. Ziel schreckt evtl. zurück."),
    [MOVE_X_SCISSOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. kreuzt seine Sicheln oder Klauen\n"
        "wie eine Schere u. schlitzt das Ziel auf."),
    [MOVE_BUG_BUZZ] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. schlägt mit Flügeln u. erzeugt\n"
        "Schockwelle. Senkt gegn. Spez.-Vert.."),
    [MOVE_DRAGON_PULSE] = COMPOUND_STRING(
        "Eine Schockwelle aus dem\n"
        "Maul trifft das Ziel."),
    [MOVE_DRAGON_RUSH] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. führt einen gefährlichen Angriff\n"
        "aus. Das Ziel schreckt evtl. zurück."),
    [MOVE_POWER_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. attackiert mit einem Lichtstrahl,\n"
        "der funkelt, als sei er aus Juwelen."),
    [MOVE_DRAIN_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROW}Entzieht dem Ziel KP und füllt\n"
        "die des Anwenders auf."),
    [MOVE_VACUUM_WAVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erstschlag-Att., bei der ein Faustwirbel\n"
        "eine Vakuumwelle auf das Ziel sendet."),
    [MOVE_FOCUS_BLAST] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. erhöht seinen mentalen Fokus u.\n"
        "greift dann an. Senkt gegn. Spez.-Vert.."),
    [MOVE_ENERGY_BALL] = COMPOUND_STRING(
        "Kraft der Natur. Senkt\n"
        "evtl. die Spez.-Vert."),
    [MOVE_BRAVE_BIRD] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. greift aus niedriger Höhe an. Er\n"
        "erleidet bei dieser Att. selbst Schaden."),
    [MOVE_EARTH_POWER] = COMPOUND_STRING(
        "Der Boden bricht auf. Senkt\n"
        "evtl. die Spez.-Vert."),
    [MOVE_SWITCHEROO] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender tauscht in Windeseile sein\n"
        "getragenes Item mit dem des Zieles."),
    [MOVE_NASTY_PLOT] = COMPOUND_STRING(
        "Schmiedet finstere Pläne.\n"
        "Spez.-Angr. steigt stark."),
    [MOVE_BULLET_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. schlägt mit Hieben auf das Ziel ein,\n"
        "die so schnell u. hart sind wie Patronen."),
    [MOVE_AVALANCHE] = COMPOUND_STRING(
        "Stärker, wenn der Anwender\n"
        "zuvor getroffen wurde."),
    [MOVE_ICE_SHARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. erzeugt im Nu Eisklumpen, die er\n"
        "dann blitzschnell auf das Ziel feuert."),
    [MOVE_SHADOW_CLAW] = COMPOUND_STRING(
        "{FONT_NARROWER}Greift das Ziel mit einer scharfen Klaue\n"
        "aus Schatten an. Hohe Volltrefferquote."),
    [MOVE_THUNDER_FANG] = COMPOUND_STRING(
        "Ziel schreckt evtl. zurück\n"
        "oder wird paralysiert."),
    [MOVE_FIRE_FANG] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. beißt mit flammenden Reißzähnen\n"
        "zu. Ziel erleidet evtl. Verbrennungen."),
    [MOVE_SHADOW_SNEAK] = COMPOUND_STRING(
        "{FONT_NARROWER}Der{ZWS}Anwender{ZWS}erweitert{ZWS}seinen{ZWS}Schatten\n"
        "und{ZWS}greift{ZWS}das{ZWS}Ziel{ZWS}von{ZWS}hinten{ZWS}an."),
    [MOVE_MUD_BOMB] = COMPOUND_STRING(
        "{FONT_NARROW}Wirft einen Schlammklumpen.\n"
        "Senkt evtl. die Initiative."),
    [MOVE_PSYCHO_CUT] = COMPOUND_STRING(
        "Psycho-Klingen. Hohe\n"
        "Volltrefferquote."),
    [MOVE_ZEN_HEADBUTT] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}konzentriert{ZWS}seinen{ZWS}Willen{ZWS}u.{ZWS}rammt\n"
        "das{ZWS}Ziel.{ZWS}Dieses{ZWS}schreckt{ZWS}evtl.{ZWS}zurück."),
    [MOVE_MIRROR_SHOT] = COMPOUND_STRING(
        "{FONT_NARROW}Sendet einen Energieblitz aus.\n"
        "Senkt evtl. die Spez.-Vert."),
    [MOVE_FLASH_CANNON] = COMPOUND_STRING(
        "Gebündeltes Licht. Senkt\n"
        "evtl. die Spez.-Vert."),
    [MOVE_ROCK_CLIMB] = COMPOUND_STRING(
        "{FONT_NARROW}Klettert hoch und kracht auf\n"
        "das Ziel. Verwirrt es evtl."),
    [MOVE_DEFOG] = COMPOUND_STRING(
        "Entfernt Hindernisse und\n"
        "senkt den Fluchtwert."),
    [MOVE_TRICK_ROOM] = COMPOUND_STRING(
        "{FONT_NARROW}Langsamere Pokémon handeln 5\n"
        "Runden lang zuerst."),
    [MOVE_DRACO_METEOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Kometen werden heraufbeschworen.\n"
        "Senkt die Offensivkraft des Anwenders."),
    [MOVE_DISCHARGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}greift{ZWS}die{ZWS}PKMN{ZWS}in{ZWS}seiner{ZWS}Umgebung\n"
        "mit{ZWS}Elektrizität{ZWS}an.{ZWS}Paralysiert{ZWS}evtl.."),
    [MOVE_LAVA_PLUME] = COMPOUND_STRING(
        "Rote Flammen treffen alle.\n"
        "Evtl. Verbrennung."),
    [MOVE_LEAF_STORM] = COMPOUND_STRING(
        "Blättersturm. Senkt den\n"
        "eigenen Spez.-Angr. stark."),
    [MOVE_POWER_WHIP] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender wirbelt Ranken oder\n"
        "Tentakel peitschenartig gegen das Ziel."),
    [MOVE_CROSS_POISON] = COMPOUND_STRING(
        "{FONT_NARROW}Giftiger Hieb. Hohe\n"
        "Volltrefferquote, evtl. Gift."),
    [MOVE_GUNK_SHOT] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender schießt mit Müll auf das Ziel.\n"
        "Vergiftet dieses eventuell."),
    [MOVE_IRON_HEAD] = COMPOUND_STRING(
        "{FONT_NARROW}Ziel wird durch stahlharten\n"
        "Kopf des Anwenders getroffen."),
    [MOVE_MAGNET_BOMB] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}greift{ZWS}an,{ZWS}indem{ZWS}er{ZWS}eine{ZWS}Stahlbombe\n"
        "abschießt,{ZWS}die{ZWS}am{ZWS}Ziel{ZWS}haften{ZWS}bleibt."),
    [MOVE_STONE_EDGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. durchbohrt das Ziel mit scharfen\n"
        "Steinen. Hohe Volltreffer-Rate."),
    [MOVE_CAPTIVATE] = COMPOUND_STRING(
        "Senkt Spez.-Angr. des\n"
        "anderen Geschlechts stark."),
    [MOVE_STEALTH_ROCK] = COMPOUND_STRING(
        "{FONT_NARROWER}Falle{ZWS}mit{ZWS}schwebenden{ZWS}Steinen.{ZWS}In{ZWS}Kampf\n"
        "eingreifende{ZWS}Gegner{ZWS}nehmen{ZWS}Schaden."),
    [MOVE_GRASS_KNOT] = COMPOUND_STRING(
        "Fallstrick. Stärker gegen\n"
        "schwere Ziele."),
    [MOVE_CHATTER] = COMPOUND_STRING(
        "Attacke mit Schallwellen.\n"
        "Verwirrt das Ziel."),
    [MOVE_JUDGMENT] = COMPOUND_STRING(
        "Der Typ hängt von der\n"
        "getragenen Tafel ab."),
    [MOVE_BUG_BITE] = COMPOUND_STRING(
        "Frisst die Beere des Ziels\n"
        "und erhält ihren Effekt."),
    [MOVE_CHARGE_BEAM] = COMPOUND_STRING(
        "Elektrischer Strahl. Erhöht\n"
        "evtl. den Spez.-Angr."),
    [MOVE_WOOD_HAMMER] = COMPOUND_STRING(
        "Wirft sich gegen das Ziel.\n"
        "Anwender nimmt Schaden."),
    [MOVE_AQUA_JET] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender stürzt sich\n"
        "extrem schnell auf das Ziel."),
    [MOVE_ATTACK_ORDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender ruft seine Untergebenen zum\n"
        "Angriff. Hat eine hohe Volltrefferquote."),
    [MOVE_DEFEND_ORDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Untergebene{ZWS}bilden{ZWS}einen{ZWS}lebenden{ZWS}Schild\n"
        "um{ZWS}den{ZWS}Anw..{ZWS}Erhöht{ZWS}Vert.{ZWS}u.{ZWS}Spez.-Vert.."),
    [MOVE_HEAL_ORDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Untergebene{ZWS}heilen{ZWS}den{ZWS}Anw..{ZWS}KP{ZWS}des{ZWS}Anw.\n"
        "werden{ZWS}mit{ZWS}50{ZWS}%{ZWS}der{ZWS}max.{ZWS}KP{ZWS}aufgefüllt."),
    [MOVE_HEAD_SMASH] = COMPOUND_STRING(
        "{FONT_NARROW}Lebensgefährlicher Kopfstoß.\n"
        "Anwender nimmt viel Schaden."),
    [MOVE_DOUBLE_HIT] = COMPOUND_STRING(
        "Schlägt mit Schweif o. Ä.\n"
        "zweimal zu."),
    [MOVE_SPACIAL_REND] = COMPOUND_STRING(
        "{FONT_NARROWER}Schwere, raumgreifende Attacke. Hohe\n"
        "Volltrefferquote."),
    [MOVE_LUNAR_DANCE] = COMPOUND_STRING(
        "{FONT_NARROW}Anwender wird besiegt. Heilt\n"
        "das Nächste voll, auch AP."),
    [MOVE_CRUSH_GRIP] = COMPOUND_STRING(
        "Je mehr KP das Ziel hat,\n"
        "desto stärker die Attacke."),
    [MOVE_DARK_VOID] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird in eine Welt der Dunkelheit\n"
        "gezogen und in Schlaf versetzt."),
    [MOVE_SEED_FLARE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender erzeugt eine Schockwelle, die\n"
        "auch Spezial-Verteidigung senkt."),
    [MOVE_OMINOUS_WIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel treffen abscheuliche Winde.\n"
        "Erhöht evtl. alle Werte des Anw.."),
    [MOVE_SHADOW_FORCE] = COMPOUND_STRING(
        "Verschwindet und trifft in\n"
        "der nächsten Runde."),
    [MOVE_HONE_CLAWS] = COMPOUND_STRING(
        "{FONT_NARROWER}Wetzt seine Klauen, um sie zu schärfen.\n"
        "Erhöht Angriff u. Genauigk. des Anw.."),
    [MOVE_WIDE_GUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Schützt eine Runde lang vor Angriffen,\n"
        "die alle PKMN auf deiner Seite treffen."),
    [MOVE_GUARD_SPLIT] = COMPOUND_STRING(
        "Teilt Vert. und Spez.-Vert.\n"
        "gerecht mit dem Ziel."),
    [MOVE_POWER_SPLIT] = COMPOUND_STRING(
        "{FONT_NARROW}Teilt Angriff und Spez.-Angr.\n"
        "gerecht mit dem Ziel."),
    [MOVE_WONDER_ROOM] = COMPOUND_STRING(
        "{FONT_NARROWER}Tauscht 5 Runden Vert./Sp.-Vert.\n"
        "Zusatzeffekte doppelt so oft."),
    [MOVE_PSYSHOCK] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}erzeugt{ZWS}eine{ZWS}seltsame{ZWS}Energiewelle,\n"
        "die{ZWS}dem{ZWS}Ziel{ZWS}physischen{ZWS}Schaden{ZWS}zufügt."),
    [MOVE_VENOSHOCK] = COMPOUND_STRING(
        "Doppelter Schaden gegen\n"
        "vergiftete Ziele."),
    [MOVE_AUTOTOMIZE] = COMPOUND_STRING(
        "Wirft Gewicht ab. Erhöht\n"
        "die Initiative stark."),
    [MOVE_RAGE_POWDER] = COMPOUND_STRING(
        "Wutpulver lockt alle\n"
        "Angriffe auf den Anwender."),
    [MOVE_TELEKINESIS] = COMPOUND_STRING(
        "{FONT_NARROW}Lässt das Ziel 3 Runden\n"
        "schweben. Leichter zu treffen."),
    [MOVE_MAGIC_ROOM] = COMPOUND_STRING(
        "{FONT_NARROW}5 Runden wirken keine Items und\n"
        "Status-Attacken treffen immer."),
    [MOVE_SMACK_DOWN] = COMPOUND_STRING(
        "Wirft einen Stein und holt\n"
        "das Ziel auf den Boden."),
    [MOVE_STORM_THROW] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}greift{ZWS}das{ZWS}Ziel{ZWS}mit{ZWS}einem{ZWS}wuchtigen\n"
        "Schlag{ZWS}an.{ZWS}Volltreffergarantie."),
    [MOVE_FLAME_BURST] = COMPOUND_STRING(
        "Explodierende Flamme, die\n"
        "auch Nachbarn trifft."),
    [MOVE_SLUDGE_WAVE] = COMPOUND_STRING(
        "Eine Schlammwelle trifft\n"
        "alle. Evtl. Vergiftung."),
    [MOVE_QUIVER_DANCE] = COMPOUND_STRING(
        "Tanz. Erhöht Spez.-Angr.,\n"
        "Spez.-Vert. und Init."),
    [MOVE_HEAVY_SLAM] = COMPOUND_STRING(
        "Stärker, je schwerer der\n"
        "Anwender als das Ziel ist."),
    [MOVE_SYNCHRONOISE] = COMPOUND_STRING(
        "{FONT_NARROW}Trifft alle Pokémon, die den Typ\n"
        "des Anwenders teilen."),
    [MOVE_ELECTRO_BALL] = COMPOUND_STRING(
        "Elektro-Kugel. Stärker\n"
        "gegen langsamere Ziele."),
    [MOVE_SOAK] = COMPOUND_STRING(
        "Bespritzt das Ziel und\n"
        "macht es zum Wasser-Typ."),
    [MOVE_FLAME_CHARGE] = COMPOUND_STRING(
        "Angriff in Flammen gehüllt.\n"
        "Erhöht die Initiative."),
    [MOVE_COIL] = COMPOUND_STRING(
        "{FONT_NARROW}Rollt sich ein. Erhöht Angriff,\n"
        "Vert. und Genauigkeit."),
    [MOVE_LOW_SWEEP] = COMPOUND_STRING(
        "Tritt gegen die Beine.\n"
        "Senkt die Initiative."),
    [MOVE_ACID_SPRAY] = COMPOUND_STRING(
        "Ätzende Säure. Senkt die\n"
        "Spez.-Vert. stark."),
    [MOVE_FOUL_PLAY] = COMPOUND_STRING(
        "Je höher der Angriff des\n"
        "Ziels, desto mehr Schaden."),
    [MOVE_SIMPLE_BEAM] = COMPOUND_STRING(
        "Ändert die Fähigkeit des\n"
        "Ziels in Wankelmut."),
    [MOVE_ENTRAINMENT] = COMPOUND_STRING(
        "Das Ziel übernimmt die\n"
        "Fähigkeit des Anwenders."),
    [MOVE_AFTER_YOU] = COMPOUND_STRING(
        "Lässt das Ziel direkt als\n"
        "Nächstes handeln."),
    [MOVE_ROUND] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit Gesang. Singt der Anwender\n"
        "mit allen im Kanon, steigt die Stärke."),
    [MOVE_ECHOED_VOICE] = COMPOUND_STRING(
        "Wird mit jeder Runde in\n"
        "Folge stärker."),
    [MOVE_CHIP_AWAY] = COMPOUND_STRING(
        "{FONT_NARROW}Ignoriert die\n"
        "Statusveränderungen des Ziels."),
    [MOVE_CLEAR_SMOG] = COMPOUND_STRING(
        "Weißer Dunst hebt alle\n"
        "Statusveränderungen auf."),
    [MOVE_STORED_POWER] = COMPOUND_STRING(
        "Stärker, je mehr eigene\n"
        "Werte erhöht wurden."),
    [MOVE_QUICK_GUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Schützt Anwender und Mitstreiter vor\n"
        "Erstschlag-Attacken."),
    [MOVE_ALLY_SWITCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Wundersame Kräfte teleportieren den\n"
        "Anw. an den Platz eines Mitstreiters."),
    [MOVE_SCALD] = COMPOUND_STRING(
        "Kochendes Wasser.\n"
        "Verbrennt das Ziel evtl."),
    [MOVE_SHELL_SMASH] = COMPOUND_STRING(
        "Erhöht Angriff und Init.\n"
        "stark, senkt die Vert."),
    [MOVE_HEAL_PULSE] = COMPOUND_STRING(
        "Heilt beim Ziel bis zur\n"
        "Hälfte seiner max. KP."),
    [MOVE_HEX] = COMPOUND_STRING(
        "Doppelter Schaden bei\n"
        "Zielen mit Statusproblem."),
    [MOVE_SKY_DROP] = COMPOUND_STRING(
        "Trägt das Ziel in den\n"
        "Himmel und lässt es fallen."),
    [MOVE_SHIFT_GEAR] = COMPOUND_STRING(
        "Dreht die Zahnräder. Erhöht\n"
        "Angriff und Initiative."),
    [MOVE_CIRCLE_THROW] = COMPOUND_STRING(
        "Wirft das Ziel weg. Es wird\n"
        "ausgewechselt."),
    [MOVE_QUASH] = COMPOUND_STRING(
        "Unterdrückt das Ziel,\n"
        "sodass es zuletzt handelt."),
    [MOVE_ACROBATICS] = COMPOUND_STRING(
        "{FONT_NARROW}Doppelter Schaden, wenn der\n"
        "Anwender kein Item trägt."),
    [MOVE_REFLECT_TYPE] = COMPOUND_STRING(
        "{FONT_NARROW}Anwender ahmt das Ziel nach und\n"
        "nimmt dabei dessen Typ an."),
    [MOVE_RETALIATE] = COMPOUND_STRING(
        "Stärker, wenn zuvor ein\n"
        "Partner besiegt wurde."),
    [MOVE_FINAL_GAMBIT] = COMPOUND_STRING(
        "Anwender wird besiegt,\n"
        "Schaden gleich seinen KP."),
    [MOVE_BESTOW] = COMPOUND_STRING(
        "Gibt dem Ziel das eigene\n"
        "getragene Item."),
    [MOVE_INFERNO] = COMPOUND_STRING(
        "Verbrennt das Ziel sicher,\n"
        "trifft aber selten."),
    [MOVE_WATER_PLEDGE] = COMPOUND_STRING(
        "Wassersäule. Erzeugt evtl.\n"
        "einen Regenbogen."),
    [MOVE_FIRE_PLEDGE] = COMPOUND_STRING(
        "Feuersäule. Setzt evtl. das\n"
        "Gras in Brand."),
    [MOVE_GRASS_PLEDGE] = COMPOUND_STRING(
        "Pflanzensäule. Erzeugt\n"
        "evtl. einen Sumpf."),
    [MOVE_VOLT_SWITCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift an und eilt danach\n"
        "an die Seite seines Trainers zurück."),
    [MOVE_STRUGGLE_BUG] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. leistet Widerstand u. greift an.\n"
        "Der Spez.-Angr. der gegn. PKMN sinkt."),
    [MOVE_BULLDOZE] = COMPOUND_STRING(
        "Stampft auf den Boden.\n"
        "Trifft alle, senkt die Init."),
    [MOVE_FROST_BREATH] = COMPOUND_STRING(
        "Eisiger Atem. Immer ein\n"
        "Volltreffer."),
    [MOVE_DRAGON_TAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Putzt das Ziel vom Feld und wechselt es\n"
        "mit einem anderen Pokémon aus."),
    [MOVE_WORK_UP] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. erhält einen Kraftschub, der\n"
        "seinen Angriff u. Spez.-Angr. erhöht."),
    [MOVE_ELECTROWEB] = COMPOUND_STRING(
        "{FONT_NARROWER}Fängt gegn. PKMN mit einem\n"
        "elektrischen Netz u. senkt deren Init.."),
    [MOVE_WILD_CHARGE] = COMPOUND_STRING(
        "{FONT_NARROW}Elektrischer Tackle. Anwender\n"
        "nimmt auch Schaden."),
    [MOVE_DRILL_RUN] = COMPOUND_STRING(
        "Dreht sich wie ein Bohrer.\n"
        "Hohe Volltrefferquote."),
    [MOVE_DUAL_CHOP] = COMPOUND_STRING(
        "Brutale Hiebe, die zweimal\n"
        "treffen."),
    [MOVE_HEART_STAMP] = COMPOUND_STRING(
        "Hieb nach süßer Geste. Ziel\n"
        "schreckt evtl. zurück."),
    [MOVE_HORN_LEECH] = COMPOUND_STRING(
        "Hörner saugen die Hälfte\n"
        "des Schadens als KP ab."),
    [MOVE_SACRED_SWORD] = COMPOUND_STRING(
        "{FONT_NARROW}Ignoriert die\n"
        "Statusveränderungen des Ziels."),
    [MOVE_RAZOR_SHELL] = COMPOUND_STRING(
        "Scharfe Muscheln. Senkt\n"
        "evtl. die Verteidigung."),
    [MOVE_HEAT_CRASH] = COMPOUND_STRING(
        "Stärker, je schwerer der\n"
        "Anwender als das Ziel ist."),
    [MOVE_LEAF_TORNADO] = COMPOUND_STRING(
        "{FONT_NARROW}Umkreist das Ziel mit Blättern.\n"
        "Senkt evtl. die Vert."),
    [MOVE_STEAMROLLER] = COMPOUND_STRING(
        "Walzt das Ziel nieder. Ziel\n"
        "schreckt evtl. zurück."),
    [MOVE_COTTON_GUARD] = COMPOUND_STRING(
        "Hüllt sich in Watte. Erhöht\n"
        "die Vert. drastisch."),
    [MOVE_NIGHT_DAZE] = COMPOUND_STRING(
        "{FONT_NARROWER}Entfesselt eine finstere Druckwelle.\n"
        "Senkt evtl. Spez.-Vert."),
    [MOVE_PSYSTRIKE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}erzeugt{ZWS}eine{ZWS}seltsame{ZWS}Energiewelle,\n"
        "die{ZWS}dem{ZWS}Ziel{ZWS}physischen{ZWS}Schaden{ZWS}zufügt."),
    [MOVE_TAIL_SLAP] = COMPOUND_STRING(
        "Schlägt zwei- bis fünfmal\n"
        "mit dem Schweif zu."),
    [MOVE_HURRICANE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender greift das Ziel an, indem er\n"
        "es mit heftigen Windböen umgibt."),
    [MOVE_HEAD_CHARGE] = COMPOUND_STRING(
        "{FONT_NARROW}Ansturm mit dem Haarschopf.\n"
        "Anwender nimmt Schaden."),
    [MOVE_GEAR_GRIND] = COMPOUND_STRING(
        "Wirft zwei Zahnräder, die\n"
        "zweimal treffen."),
    [MOVE_SEARING_SHOT] = COMPOUND_STRING(
        "Feuerkugeln treffen alle.\n"
        "Evtl. Verbrennung."),
    [MOVE_TECHNO_BLAST] = COMPOUND_STRING(
        "Der Typ hängt vom\n"
        "eingesetzten Modul ab."),
    [MOVE_RELIC_SONG] = COMPOUND_STRING(
        "Ein uraltes Lied. Schläfert\n"
        "evtl. ein."),
    [MOVE_SECRET_SWORD] = COMPOUND_STRING(
        "Ein langes Horn schneidet.\n"
        "Macht physischen Schaden."),
    [MOVE_GLACIATE] = COMPOUND_STRING(
        "Eiskalter Wind trifft\n"
        "Gegner und senkt ihre Init."),
    [MOVE_BOLT_STRIKE] = COMPOUND_STRING(
        "Gewaltiger Blitzschlag.\n"
        "Paralysiert evtl."),
    [MOVE_BLUE_FLARE] = COMPOUND_STRING(
        "Blaue Flammen hüllen das\n"
        "Ziel ein. Evtl. Verbrennung."),
    [MOVE_FIERY_DANCE] = COMPOUND_STRING(
        "Tanz in Flammen. Erhöht\n"
        "evtl. den Spez.-Angr."),
    [MOVE_FREEZE_SHOCK] = COMPOUND_STRING(
        "Starke Attacke über 2\n"
        "Runden. Paralysiert evtl."),
    [MOVE_ICE_BURN] = COMPOUND_STRING(
        "Starke Attacke über 2\n"
        "Runden. Verbrennt evtl."),
    [MOVE_SNARL] = COMPOUND_STRING(
        "Knurrt das Ziel an und\n"
        "senkt seinen Spez.-Angr."),
    [MOVE_ICICLE_CRASH] = COMPOUND_STRING(
        "{FONT_NARROW}Lässt große, schwere Eiszapfen\n"
        "auf das Ziel herabregnen."),
    [MOVE_V_CREATE] = COMPOUND_STRING(
        "Sehr stark, senkt aber\n"
        "Vert., Spez.-Vert. und Init."),
    [MOVE_FUSION_FLARE] = COMPOUND_STRING(
        "Ein Feuerball. Stärker nach\n"
        "Kreuzdonner."),
    [MOVE_FUSION_BOLT] = COMPOUND_STRING(
        "Ein Blitz. Stärker nach\n"
        "Kreuzflamme."),
    [MOVE_FLYING_PRESS] = COMPOUND_STRING(
        "Macht Kampf- und\n"
        "Flug-Schaden zugleich."),
    [MOVE_MAT_BLOCK] = COMPOUND_STRING(
        "Blockt Angriffe. Klappt nur\n"
        "in der ersten Runde."),
    [MOVE_BELCH] = COMPOUND_STRING(
        "Lauter Rülpser. Nur nach\n"
        "dem Verzehr einer Beere."),
    [MOVE_ROTOTILLER] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht Angriff und Spez.-Angr.\n"
        "von Pflanzen-Pokémon."),
    [MOVE_STICKY_WEB] = COMPOUND_STRING(
        "{FONT_NARROW}Klebriges Netz senkt die Init.\n"
        "eingewechselter Gegner."),
    [MOVE_PHANTOM_FORCE] = COMPOUND_STRING(
        "Verschwindet und trifft in\n"
        "der nächsten Runde."),
    [MOVE_TRICK_OR_TREAT] = COMPOUND_STRING(
        "Süßes oder Saures! Ziel\n"
        "wird zusätzlich Geist-Typ."),
    [MOVE_NOBLE_ROAR] = COMPOUND_STRING(
        "Einschüchterndes Brüllen.\n"
        "Senkt Angr. und Spez.-Angr."),
    [MOVE_ION_DELUGE] = COMPOUND_STRING(
        "Normal-Attacken werden zu\n"
        "Elektro-Attacken."),
    [MOVE_PARABOLIC_CHARGE] = COMPOUND_STRING(
        "Trifft alle und heilt die\n"
        "Hälfte des Schadens."),
    [MOVE_FORESTS_CURSE] = COMPOUND_STRING(
        "Fluch des Waldes. Ziel wird\n"
        "zusätzlich Pflanzen-Typ."),
    [MOVE_PETAL_BLIZZARD] = COMPOUND_STRING(
        "Ein heftiger Blütensturm\n"
        "trifft alle."),
    [MOVE_FREEZE_DRY] = COMPOUND_STRING(
        "Sehr effektiv gegen\n"
        "Wasser-Pokémon."),
    [MOVE_DISARMING_VOICE] = COMPOUND_STRING(
        "Betörender Ruf, dem man\n"
        "nicht ausweichen kann."),
    [MOVE_PARTING_SHOT] = COMPOUND_STRING(
        "{FONT_NARROW}Senkt Angr. und Spez.-Angr.,\n"
        "dann wechselt der Anw."),
    [MOVE_TOPSY_TURVY] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender invertiert alle\n"
        "Statusveränderungen des Zieles."),
    [MOVE_DRAINING_KISS] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. stiehlt dem Ziel mit einem Kuss KP\n"
        "u. regeneriert dadurch selbst KP."),
    [MOVE_CRAFTY_SHIELD] = COMPOUND_STRING(
        "Schützt eine Runde lang\n"
        "vor Status-Attacken."),
    [MOVE_FLOWER_SHIELD] = COMPOUND_STRING(
        "Erhöht die Verteidigung\n"
        "von Pflanzen-Pokémon."),
    [MOVE_GRASSY_TERRAIN] = COMPOUND_STRING(
        "Grasfeld für 5 Runden.\n"
        "Heilt jede Runde KP."),
    [MOVE_MISTY_TERRAIN] = COMPOUND_STRING(
        "{FONT_NARROW}Nebelfeld für 5 Runden. Schützt\n"
        "vor Statusproblemen."),
    [MOVE_ELECTRIFY] = COMPOUND_STRING(
        "Die nächste Attacke des\n"
        "Ziels wird zum Elektro-Typ."),
    [MOVE_PLAY_ROUGH] = COMPOUND_STRING(
        "Knuddelt wild. Senkt evtl.\n"
        "den Angriff."),
    [MOVE_FAIRY_WIND] = COMPOUND_STRING(
        "Der Anwender greift das\n"
        "Ziel mit einer Feenbrise an."),
    [MOVE_MOONBLAST] = COMPOUND_STRING(
        "Kraft des Mondes. Senkt\n"
        "evtl. den Spez.-Angr."),
    [MOVE_BOOMBURST] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift mit einem\n"
        "gewaltigen Knall alles im Umkreis an."),
    [MOVE_FAIRY_LOCK] = COMPOUND_STRING(
        "Verhindert in der nächsten\n"
        "Runde jede Flucht."),
    [MOVE_PLAY_NICE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein freundlicher Stups, der\n"
        "trifft und den Angriff senkt."),
    [MOVE_CONFIDE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein schockierendes Geheimnis\n"
        "trifft und senkt Spez.-Angr."),
    [MOVE_DIAMOND_STORM] = COMPOUND_STRING(
        "Diamantsturm. Erhöht evtl.\n"
        "die Verteidigung."),
    [MOVE_STEAM_ERUPTION] = COMPOUND_STRING(
        "Heißer Dampf. Verbrennt\n"
        "das Ziel evtl."),
    [MOVE_HYPERSPACE_HOLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff aus einem Dimensionsloch.\n"
        "Durchbricht Schutz."),
    [MOVE_WATER_SHURIKEN] = COMPOUND_STRING(
        "{FONT_NARROW}Wurfsterne treffen 2-5 Mal.\n"
        "Greift immer zuerst an."),
    [MOVE_MYSTICAL_FIRE] = COMPOUND_STRING(
        "Heißes, magisches Feuer.\n"
        "Senkt den Spez.-Angr."),
    [MOVE_SPIKY_SHIELD] = COMPOUND_STRING(
        "Schützt und verletzt\n"
        "Angreifer bei Kontakt."),
    [MOVE_AROMATIC_MIST] = COMPOUND_STRING(
        "{FONT_NARROW}Süßer Nebel erhöht Spez.-Angr.\n"
        "und Spez.-Vert. beider."),
    [MOVE_EERIE_IMPULSE] = COMPOUND_STRING(
        "Seltsame Impulse senken\n"
        "den Spez.-Angr. stark."),
    [MOVE_VENOM_DRENCH] = COMPOUND_STRING(
        "Senkt Angr., Spez.-Angr.\n"
        "und Init. vergifteter Ziele."),
    [MOVE_POWDER] = COMPOUND_STRING(
        "Pulver explodiert, wenn das\n"
        "Ziel Feuer einsetzt."),
    [MOVE_GEOMANCY] = COMPOUND_STRING(
        "{FONT_NARROW}In Runde 2: Spez.-Angr.,\n"
        "Spez.-Vert. und Init. steigen."),
    [MOVE_MAGNETIC_FLUX] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht die Abwehr von Pokémon\n"
        "mit Plus oder Minus."),
    [MOVE_HAPPY_HOUR] = COMPOUND_STRING(
        "Gute Laune erhöht\n"
        "Spez.-Angr. und Initiative."),
    [MOVE_ELECTRIC_TERRAIN] = COMPOUND_STRING(
        "Elektrofeld für 5 Runden.\n"
        "Verhindert Schlaf."),
    [MOVE_DAZZLING_GLEAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift an, indem er ein\n"
        "mächtiges Licht ausstrahlt."),
    [MOVE_CELEBRATE] = COMPOUND_STRING(
        "Feiert und erhöht Angriff\n"
        "und Spez.-Angr."),
    [MOVE_HOLD_HANDS] = COMPOUND_STRING(
        "{FONT_NARROW}Händchenhalten erhöht Vert.\n"
        "und Spez.-Vert. beider."),
    [MOVE_BABY_DOLL_EYES] = COMPOUND_STRING(
        "Greift zuerst mit süßem\n"
        "Blick an. Senkt den Angriff."),
    [MOVE_NUZZLE] = COMPOUND_STRING(
        "Reibt die Wangen am Ziel\n"
        "und paralysiert es."),
    [MOVE_HOLD_BACK] = COMPOUND_STRING(
        "Lässt dem Ziel immer\n"
        "mindestens 1 KP."),
    [MOVE_POWER_UP_PUNCH] = COMPOUND_STRING(
        "Harter Schlag. Erhöht den\n"
        "eigenen Angriff."),
    [MOVE_OBLIVION_WING] = COMPOUND_STRING(
        "Saugt mehr als die Hälfte\n"
        "des Schadens als KP ab."),
    [MOVE_THOUSAND_ARROWS] = COMPOUND_STRING(
        "Trifft auch Flug-Pokémon\n"
        "und holt sie zu Boden."),
    [MOVE_THOUSAND_WAVES] = COMPOUND_STRING(
        "Getroffene Ziele können\n"
        "nicht mehr fliehen."),
    [MOVE_LANDS_WRATH] = COMPOUND_STRING(
        "Die Kraft des Landes trifft\n"
        "alle Gegner."),
    [MOVE_LIGHT_OF_RUIN] = COMPOUND_STRING(
        "Gewaltiger Lichtstrahl.\n"
        "Anwender nimmt Schaden."),
    [MOVE_ORIGIN_PULSE] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift das Ziel mit\n"
        "unzähligen blau leuchtenden Strahlen an."),
    [MOVE_PRECIPICE_BLADES] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. wandelt die Kraft des Erdreichs in\n"
        "Klingen um u. greift das Ziel damit an."),
    [MOVE_DRAGON_ASCENT] = COMPOUND_STRING(
        "Sturzflug. Senkt Vert. und\n"
        "Spez.-Vert. des Anw."),
    [MOVE_HYPERSPACE_FURY] = COMPOUND_STRING(
        "Durchbricht Schutz, senkt\n"
        "aber die eigene Vert."),
    [MOVE_SHORE_UP] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. sammelt Sand um sich herum u.\n"
        "absorbiert ihn, um KP zu regenerieren."),
    [MOVE_FIRST_IMPRESSION] = COMPOUND_STRING(
        "Trifft stark und zuerst.\n"
        "Nur in der ersten Runde."),
    [MOVE_BANEFUL_BUNKER] = COMPOUND_STRING(
        "Schützt und vergiftet\n"
        "Angreifer bei Kontakt."),
    [MOVE_SPIRIT_SHACKLE] = COMPOUND_STRING(
        "Getroffene Ziele können\n"
        "nicht mehr fliehen."),
    [MOVE_DARKEST_LARIAT] = COMPOUND_STRING(
        "Wirbelt die Arme. Ignoriert\n"
        "Statusveränderungen."),
    [MOVE_SPARKLING_ARIA] = COMPOUND_STRING(
        "{FONT_NARROW}Singt mit Blasen. Heilt\n"
        "Verbrennungen getroffener."),
    [MOVE_ICE_HAMMER] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender trifft mit einem starken\n"
        "Hieb. Senkt Initiative des Anwenders."),
    [MOVE_FLORAL_HEALING] = COMPOUND_STRING(
        "Heilt KP des Ziels. Mehr auf\n"
        "einem Grasfeld."),
    [MOVE_HIGH_HORSEPOWER] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift das Ziel mit einer\n"
        "heftigen Ganzkörper-Attacke an."),
    [MOVE_STRENGTH_SAP] = COMPOUND_STRING(
        "{FONT_NARROW}Heilt KP in Höhe des Angriffs\n"
        "des Ziels und senkt ihn."),
    [MOVE_SOLAR_BLADE] = COMPOUND_STRING(
        "Lädt in Runde 1 auf, dann\n"
        "Hieb mit Lichtklinge."),
    [MOVE_LEAFAGE] = COMPOUND_STRING(
        "Der Anwender greift das\n"
        "Ziel mit Blättern an."),
    [MOVE_SPOTLIGHT] = COMPOUND_STRING(
        "Alle greifen das\n"
        "angestrahlte Pokémon an."),
    [MOVE_TOXIC_THREAD] = COMPOUND_STRING(
        "Giftfaden. Vergiftet und\n"
        "senkt die Initiative."),
    [MOVE_LASER_FOCUS] = COMPOUND_STRING(
        "Die nächste Attacke wird\n"
        "sicher ein Volltreffer."),
    [MOVE_GEAR_UP] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht die Angriffe von\n"
        "Pokémon mit Plus oder Minus."),
    [MOVE_THROAT_CHOP] = COMPOUND_STRING(
        "{FONT_NARROW}Schlag gegen die Kehle. 2\n"
        "Runden keine Laut-Attacken."),
    [MOVE_POLLEN_PUFF] = COMPOUND_STRING(
        "Explodiert beim Gegner,\n"
        "heilt aber Partner."),
    [MOVE_ANCHOR_SHOT] = COMPOUND_STRING(
        "Fesselt mit einer Kette.\n"
        "Ziel kann nicht fliehen."),
    [MOVE_PSYCHIC_TERRAIN] = COMPOUND_STRING(
        "Psychofeld für 5 Runden.\n"
        "Blockt Erstschläge."),
    [MOVE_LUNGE] = COMPOUND_STRING(
        "Stürzt sich auf das Ziel\n"
        "und senkt seinen Angriff."),
    [MOVE_FIRE_LASH] = COMPOUND_STRING(
        "Peitscht mit Feuer und\n"
        "senkt die Verteidigung."),
    [MOVE_POWER_TRIP] = COMPOUND_STRING(
        "Stärker, je mehr eigene\n"
        "Werte erhöht wurden."),
    [MOVE_BURN_UP] = COMPOUND_STRING(
        "Verbrennt sich völlig und\n"
        "verliert den Feuer-Typ."),
    [MOVE_SPEED_SWAP] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender tauscht seinen\n"
        "Initiative-Wert mit dem des Zieles."),
    [MOVE_SMART_STRIKE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. durchbohrt das Ziel mit seinem\n"
        "spitzen Horn. Diese Att. trifft immer."),
    [MOVE_PURIFY] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. heilt das Statusproblem des Zieles\n"
        "u. füllt dadurch seine eigenen KP auf."),
    [MOVE_REVELATION_DANCE] = COMPOUND_STRING(
        "Mystischer Tanz. Hat den\n"
        "Typ des Anwenders."),
    [MOVE_CORE_ENFORCER] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. greift mit einem mächtigen Strahl\n"
        "an, der z-förmig alles niederbrennt."),
    [MOVE_TROP_KICK] = COMPOUND_STRING(
        "Heftiger Tropen-Tritt.\n"
        "Senkt den Angriff."),
    [MOVE_INSTRUCT] = COMPOUND_STRING(
        "Lässt das Ziel seine letzte\n"
        "Attacke wiederholen."),
    [MOVE_BEAK_BLAST] = COMPOUND_STRING(
        "Erhitzt den Schnabel.\n"
        "Verbrennt bei Kontakt."),
    [MOVE_CLANGING_SCALES] = COMPOUND_STRING(
        "Lautes Schuppenrasseln.\n"
        "Senkt die eigene Vert."),
    [MOVE_DRAGON_HAMMER] = COMPOUND_STRING(
        "Schwingt den ganzen Körper\n"
        "wie einen Hammer."),
    [MOVE_BRUTAL_SWING] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender dreht schwungvoll seinen\n"
        "Körper und greift alles im Umkreis an."),
    [MOVE_SHELL_TRAP] = COMPOUND_STRING(
        "Panzerfalle. Explodiert bei\n"
        "Kontakt-Treffern."),
    [MOVE_FLEUR_CANNON] = COMPOUND_STRING(
        "Starker Strahl. Senkt den\n"
        "eigenen Spez.-Angr. stark."),
    [MOVE_PSYCHIC_FANGS] = COMPOUND_STRING(
        "Psycho-Zähne. Zerstört\n"
        "Reflektor und Lichtschild."),
    [MOVE_STOMPING_TANTRUM] = COMPOUND_STRING(
        "Doppelte Kraft, wenn die\n"
        "letzte Attacke scheiterte."),
    [MOVE_SHADOW_BONE] = COMPOUND_STRING(
        "Verfluchter Knochen. Senkt\n"
        "evtl. die Verteidigung."),
    [MOVE_ACCELEROCK] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. prallt mit großer Geschwindigkeit\n"
        "auf das Ziel. Hohe Erstschlagquote."),
    [MOVE_LIQUIDATION] = COMPOUND_STRING(
        "Wasserhieb. Senkt evtl. die\n"
        "Verteidigung."),
    [MOVE_PRISMATIC_LASER] = COMPOUND_STRING(
        "Starker Laser. Anwender\n"
        "muss danach aussetzen."),
    [MOVE_SPECTRAL_THIEF] = COMPOUND_STRING(
        "Stiehlt die Werterhöhungen\n"
        "des Ziels und greift an."),
    [MOVE_SUNSTEEL_STRIKE] = COMPOUND_STRING(
        "Sonnenkraft-Angriff.\n"
        "Ignoriert Fähigkeiten."),
    [MOVE_MOONGEIST_BEAM] = COMPOUND_STRING(
        "Mondkraft-Strahl.\n"
        "Ignoriert Fähigkeiten."),
    [MOVE_TEARFUL_LOOK] = COMPOUND_STRING(
        "Weint. Senkt Angriff und\n"
        "Spez.-Angr. des Ziels."),
    [MOVE_ZING_ZAP] = COMPOUND_STRING(
        "Elektrischer Stoß. Ziel\n"
        "schreckt evtl. zurück."),
    [MOVE_NATURES_MADNESS] = COMPOUND_STRING(
        "Die Kraft der Natur\n"
        "halbiert die KP des Ziels."),
    [MOVE_MULTI_ATTACK] = COMPOUND_STRING(
        "Der Typ hängt von der\n"
        "getragenen Disc ab."),
    [MOVE_MIND_BLOWN] = COMPOUND_STRING(
        "Der Kopf explodiert und\n"
        "trifft alle. Kostet KP."),
    [MOVE_PLASMA_FISTS] = COMPOUND_STRING(
        "{FONT_NARROWER}Elektro-Fäuste. Normal-Attacken\n"
        "werden Elektro."),
    [MOVE_PHOTON_GEYSER] = COMPOUND_STRING(
        "{FONT_NARROW}Kategorie richtet sich nach dem\n"
        "höheren Angriffswert."),
    [MOVE_ZIPPY_ZAP] = COMPOUND_STRING(
        "{FONT_NARROW}Greift zuerst an, immer ein\n"
        "Volltreffer. Erhöht die Init."),
    [MOVE_SPLISHY_SPLASH] = COMPOUND_STRING(
        "Elektrische Riesenwelle.\n"
        "Paralysiert evtl."),
    [MOVE_FLOATY_FALL] = COMPOUND_STRING(
        "Schwebt und stürzt herab.\n"
        "Ziel schreckt evtl. zurück."),
    [MOVE_PIKA_PAPOW] = COMPOUND_STRING(
        "{FONT_NARROW}Je größer Pikachus Liebe, desto\n"
        "stärker. Trifft immer."),
    [MOVE_BUZZY_BUZZ] = COMPOUND_STRING(
        "{FONT_NARROWER}Evoli greift das Ziel mit Elektrizität an,\n"
        "wodurch dieses paralysiert wird."),
    [MOVE_SIZZLY_SLIDE] = COMPOUND_STRING(
        "Feuriger Ansturm.\n"
        "Verbrennt das Ziel immer."),
    [MOVE_GLITZY_GLOW] = COMPOUND_STRING(
        "{FONT_NARROW}Lichtwand, die\n"
        "Spezial-Attacken abschwächt."),
    [MOVE_BADDY_BAD] = COMPOUND_STRING(
        "Wand, die physische\n"
        "Attacken abschwächt."),
    [MOVE_SAPPY_SEED] = COMPOUND_STRING(
        "Samen saugen dem Ziel jede\n"
        "Runde KP ab."),
    [MOVE_FREEZY_FROST] = COMPOUND_STRING(
        "Eiskristall. Hebt alle\n"
        "Statusveränderungen auf."),
    [MOVE_SPARKLY_SWIRL] = COMPOUND_STRING(
        "Duftwirbel. Heilt\n"
        "Statusprobleme im Team."),
    [MOVE_VEEVEE_VOLLEY] = COMPOUND_STRING(
        "{FONT_NARROW}Je größer Evolis Liebe, desto\n"
        "stärker. Trifft immer."),
    [MOVE_DOUBLE_IRON_BASH] = COMPOUND_STRING(
        "{FONT_NARROW}Dreht sich und schlägt zweimal.\n"
        "Evtl. Zurückschrecken."),
    [MOVE_DYNAMAX_CANNON] = COMPOUND_STRING(
        "Entfesselt Kernenergie.\n"
        "Doppelt gegen Dynamax."),
    [MOVE_SNIPE_SHOT] = COMPOUND_STRING(
        "Ignoriert Effekte, die\n"
        "Attacken umlenken."),
    [MOVE_JAW_LOCK] = COMPOUND_STRING(
        "Beißt fest zu. Beide können\n"
        "nicht mehr fliehen."),
    [MOVE_STUFF_CHEEKS] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. frisst die Beere, die er trägt,\n"
        "wodurch seine Vert. stark erhöht wird."),
    [MOVE_NO_RETREAT] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht alle Werte, aber Flucht\n"
        "ist nicht mehr möglich."),
    [MOVE_TAR_SHOT] = COMPOUND_STRING(
        "{FONT_NARROW}Senkt die Init. des Ziels und\n"
        "macht es anfällig für Feuer."),
    [MOVE_MAGIC_POWDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird mit magischem Puder\n"
        "bestreut und nimmt den Typ Psycho an."),
    [MOVE_DRAGON_DARTS] = COMPOUND_STRING(
        "Trifft zweimal. Bei zwei\n"
        "Gegnern jeden einmal."),
    [MOVE_TEATIME] = COMPOUND_STRING(
        "Teestunde! Alle Pokémon\n"
        "essen ihre Beeren."),
    [MOVE_OCTOLOCK] = COMPOUND_STRING(
        "{FONT_NARROW}Hält das Ziel fest. Senkt jede\n"
        "Runde Vert. und Spez.-Vert."),
    [MOVE_BOLT_BEAK] = COMPOUND_STRING(
        "Doppelte Kraft, wenn der\n"
        "Anwender zuerst handelt."),
    [MOVE_FISHIOUS_REND] = COMPOUND_STRING(
        "Doppelte Kraft, wenn der\n"
        "Anwender zuerst handelt."),
    [MOVE_COURT_CHANGE] = COMPOUND_STRING(
        "Tauscht die Effekte beider\n"
        "Feldseiten."),
    [MOVE_CLANGOROUS_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. setzt eine kleine Menge an KP ein,\n"
        "um alle seine Werte zu erhöhen."),
    [MOVE_BODY_PRESS] = COMPOUND_STRING(
        "Je höher die eigene Vert.,\n"
        "desto mehr Schaden."),
    [MOVE_DECORATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Durch Verzierungen werden der Angriff\n"
        "u. Spez.-Angr. des Zieles stark erhöht."),
    [MOVE_DRUM_BEATING] = COMPOUND_STRING(
        "Trommelschlag. Senkt die\n"
        "Init. des Ziels."),
    [MOVE_SNAP_TRAP] = COMPOUND_STRING(
        "Hält das Ziel 4 bis 5 Runden\n"
        "in einer Falle fest."),
    [MOVE_PYRO_BALL] = COMPOUND_STRING(
        "Schießt einen Feuerball.\n"
        "Verbrennt evtl."),
    [MOVE_BEHEMOTH_BLADE] = COMPOUND_STRING(
        "Angriff als Schwert.\n"
        "Doppelt gegen Dynamax."),
    [MOVE_BEHEMOTH_BASH] = COMPOUND_STRING(
        "Angriff als Schild. Doppelt\n"
        "gegen Dynamax."),
    [MOVE_AURA_WHEEL] = COMPOUND_STRING(
        "Erhöht die Init. Der Typ\n"
        "hängt von der Form ab."),
    [MOVE_BREAKING_SWIPE] = COMPOUND_STRING(
        "Schweifhieb, der den\n"
        "Angriff der Gegner senkt."),
    [MOVE_BRANCH_POKE] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender attackiert das\n"
        "Ziel mit einem spitzen Zweig."),
    [MOVE_OVERDRIVE] = COMPOUND_STRING(
        "Starke Vibrationen durch\n"
        "einen Gitarrenriff."),
    [MOVE_APPLE_ACID] = COMPOUND_STRING(
        "Saure Apfelsäure. Senkt die\n"
        "Spez.-Vert. des Ziels."),
    [MOVE_GRAV_APPLE] = COMPOUND_STRING(
        "Ein Apfel fällt von oben.\n"
        "Senkt die Vert. des Ziels."),
    [MOVE_SPIRIT_BREAK] = COMPOUND_STRING(
        "Bricht den Willen. Senkt\n"
        "den Spez.-Angr."),
    [MOVE_STRANGE_STEAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}stößt{ZWS}Dampf{ZWS}aus,{ZWS}mit{ZWS}dem{ZWS}er{ZWS}das\n"
        "Ziel{ZWS}angreift.{ZWS}Dieses{ZWS}wird{ZWS}evtl.{ZWS}verwirrt."),
    [MOVE_LIFE_DEW] = COMPOUND_STRING(
        "Wasser heilt die KP von\n"
        "Anwender und Partnern."),
    [MOVE_OBSTRUCT] = COMPOUND_STRING(
        "Schützt sich. Senkt bei\n"
        "Kontakt die Vert. stark."),
    [MOVE_FALSE_SURRENDER] = COMPOUND_STRING(
        "Verbeugt sich und sticht\n"
        "mit Haaren. Trifft immer."),
    [MOVE_METEOR_ASSAULT] = COMPOUND_STRING(
        "Angriff mit dickem Lauch.\n"
        "Anwender muss aussetzen."),
    [MOVE_ETERNABEAM] = COMPOUND_STRING(
        "{FONT_NARROW}Stärkste Attacke von\n"
        "Endynalos. Danach aussetzen."),
    [MOVE_STEEL_BEAM] = COMPOUND_STRING(
        "Ein Stahlstrahl aus dem\n"
        "Körper. Kostet eigene KP."),
    [MOVE_EXPANDING_FORCE] = COMPOUND_STRING(
        "Auf Psychofeld stärker und\n"
        "trifft alle Gegner."),
    [MOVE_STEEL_ROLLER] = COMPOUND_STRING(
        "Zerstört das Feld.\n"
        "Scheitert ohne Feld."),
    [MOVE_SCALE_SHOT] = COMPOUND_STRING(
        "Schuppen treffen 2-5 Mal.\n"
        "Init. steigt, Vert. sinkt."),
    [MOVE_METEOR_BEAM] = COMPOUND_STRING(
        "In Runde 1 steigt der\n"
        "Spez.-Angr., dann Angriff."),
    [MOVE_SHELL_SIDE_ARM] = COMPOUND_STRING(
        "Wählt den stärkeren\n"
        "Schaden. Vergiftet evtl."),
    [MOVE_MISTY_EXPLOSION] = COMPOUND_STRING(
        "Trifft alle, Anwender wird\n"
        "besiegt. Stärker auf Nebel."),
    [MOVE_GRASSY_GLIDE] = COMPOUND_STRING(
        "Gleitet heran. Auf Grasfeld\n"
        "greift sie zuerst an."),
    [MOVE_RISING_VOLTAGE] = COMPOUND_STRING(
        "Doppelte Kraft auf einem\n"
        "Elektrofeld."),
    [MOVE_TERRAIN_PULSE] = COMPOUND_STRING(
        "Typ und Stärke hängen vom\n"
        "Feld ab."),
    [MOVE_SKITTER_SMACK] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. kriecht hinter das Ziel, greift es\n"
        "an u. senkt dabei dessen Spez.-Angr.."),
    [MOVE_BURNING_JEALOUSY] = COMPOUND_STRING(
        "Verbrennt Gegner, deren\n"
        "Werte diese Runde stiegen."),
    [MOVE_LASH_OUT] = COMPOUND_STRING(
        "{FONT_NARROW}Doppelte Kraft, wenn eigene\n"
        "Werte gesenkt wurden."),
    [MOVE_POLTERGEIST] = COMPOUND_STRING(
        "{FONT_NARROW}Greift mit dem Item des Ziels\n"
        "an. Ohne Item scheitert sie."),
    [MOVE_CORROSIVE_GAS] = COMPOUND_STRING(
        "Ätzendes Gas zerstört die\n"
        "Items aller Pokémon."),
    [MOVE_COACHING] = COMPOUND_STRING(
        "Training erhöht Angriff und\n"
        "Vert. der Partner."),
    [MOVE_FLIP_TURN] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift an und eilt danach\n"
        "an die Seite seines Trainers zurück."),
    [MOVE_TRIPLE_AXEL] = COMPOUND_STRING(
        "Drei Tritte, die mit jedem\n"
        "Treffer stärker werden."),
    [MOVE_DUAL_WINGBEAT] = COMPOUND_STRING(
        "{FONT_NARROW}Trifft zweimal hintereinander\n"
        "mit den Flügeln."),
    [MOVE_SCORCHING_SANDS] = COMPOUND_STRING(
        "Glühend heißer Sand.\n"
        "Verbrennt evtl."),
    [MOVE_JUNGLE_HEALING] = COMPOUND_STRING(
        "Heilt KP und Status von\n"
        "Anwender und Partnern."),
    [MOVE_WICKED_BLOW] = COMPOUND_STRING(
        "Unlicht-Stil. Immer ein\n"
        "Volltreffer."),
    [MOVE_SURGING_STRIKES] = COMPOUND_STRING(
        "Wasser-Stil. Drei Treffer,\n"
        "immer Volltreffer."),
    [MOVE_DRAGON_ENERGY] = COMPOUND_STRING(
        "Je mehr KP der Anwender\n"
        "hat, desto stärker."),
    [MOVE_FIERY_WRATH] = COMPOUND_STRING(
        "Angriff aus Zorn. Ziel\n"
        "schreckt evtl. zurück."),
    [MOVE_THUNDEROUS_KICK] = COMPOUND_STRING(
        "Blitzschneller Tritt. Senkt\n"
        "die Vert. des Ziels."),
    [MOVE_GLACIAL_LANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. wirft eine in einen Blizzard\n"
        "gehüllte Lanze aus Eis auf gegn. PKMN."),
    [MOVE_ASTRAL_BARRAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. greift gegn. PKMN mit vielen\n"
        "kleinen Spukgestalten an."),
    [MOVE_EERIE_SPELL] = COMPOUND_STRING(
        "{FONT_NARROW}Psycho-Kraft. Letzte Attacke\n"
        "des Ziels verliert 3 AP."),
    [MOVE_DIRE_CLAW] = COMPOUND_STRING(
        "{FONT_NARROW}Hohe Volltrefferquote. Evtl.\n"
        "Paralyse, Gift oder Schlaf."),
    [MOVE_PSYSHIELD_BASH] = COMPOUND_STRING(
        "Psycho-Energie. Erhöht\n"
        "evtl. die eigene Vert."),
    [MOVE_POWER_SHIFT] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender tauscht seinen Angriff\n"
        "mit seiner Verteidigung."),
    [MOVE_STONE_AXE] = COMPOUND_STRING(
        "Hinterlässt spitze Steine\n"
        "beim Ziel."),
    [MOVE_SPRINGTIDE_STORM] = COMPOUND_STRING(
        "Heftiger Wind. Wirkt je\n"
        "nach Form anders."),
    [MOVE_MYSTICAL_POWER] = COMPOUND_STRING(
        "{FONT_NARROWER}Greift mit einer wundersamen Kraft an.\n"
        "Der Spez.-Angr. des Anw. steigt."),
    [MOVE_RAGING_FURY] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}wütet{ZWS}u.{ZWS}speit{ZWS}heftige{ZWS}Flammen{ZWS}aus.\n"
        "Danach{ZWS}fixiert{ZWS}er{ZWS}sich{ZWS}auf{ZWS}diese{ZWS}Att.."),
    [MOVE_WAVE_CRASH] = COMPOUND_STRING(
        "Rammt in Wasser gehüllt.\n"
        "Anwender nimmt Schaden."),
    [MOVE_CHLOROBLAST] = COMPOUND_STRING(
        "Gebündeltes Chlorophyll.\n"
        "Kostet eigene KP."),
    [MOVE_MOUNTAIN_GALE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. wirft gigantische Eisbrocken auf\n"
        "das Ziel. Dieses schreckt evtl. zurück."),
    [MOVE_VICTORY_DANCE] = COMPOUND_STRING(
        "Siegestanz. Erhöht Angriff,\n"
        "Vert. und Initiative."),
    [MOVE_HEADLONG_RUSH] = COMPOUND_STRING(
        "{FONT_NARROW}Ganzkörper-Tackle. Senkt\n"
        "eigene Vert. und Spez.-Vert."),
    [MOVE_BARB_BARRAGE] = COMPOUND_STRING(
        "Vergiftet evtl. Stärker\n"
        "gegen vergiftete Ziele."),
    [MOVE_ESPER_WING] = COMPOUND_STRING(
        "Hohe Volltrefferquote.\n"
        "Erhöht die eigene Init."),
    [MOVE_BITTER_MALICE] = COMPOUND_STRING(
        "Eiskalter Groll. Senkt den\n"
        "Angriff des Ziels."),
    [MOVE_SHELTER] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}macht{ZWS}seine{ZWS}Haut{ZWS}so{ZWS}hart{ZWS}wie{ZWS}Eisen\n"
        "u.{ZWS}erhöht{ZWS}dadurch{ZWS}seine{ZWS}Vert.{ZWS}stark."),
    [MOVE_TRIPLE_ARROWS] = COMPOUND_STRING(
        "{FONT_NARROW}Hohe Volltrefferquote. Senkt\n"
        "evtl. Vert. oder schreckt."),
    [MOVE_INFERNAL_PARADE] = COMPOUND_STRING(
        "{FONT_NARROW}Stärker bei Statusproblemen.\n"
        "Verbrennt evtl."),
    [MOVE_CEASELESS_EDGE] = COMPOUND_STRING(
        "Hinterlässt Stacheln beim\n"
        "Ziel."),
    [MOVE_BLEAKWIND_STORM] = COMPOUND_STRING(
        "Eisiger Sturm. Senkt evtl.\n"
        "die Init. der Gegner."),
    [MOVE_WILDBOLT_STORM] = COMPOUND_STRING(
        "Gewittersturm. Paralysiert\n"
        "evtl."),
    [MOVE_SANDSEAR_STORM] = COMPOUND_STRING(
        "Glühender Sandsturm.\n"
        "Verbrennt evtl."),
    [MOVE_LUNAR_BLESSING] = COMPOUND_STRING(
        "Heilt KP und Status von\n"
        "Anwender und Partner."),
    [MOVE_TAKE_HEART] = COMPOUND_STRING(
        "{FONT_NARROW}Heilt Statusprobleme. Erhöht\n"
        "Spez.-Angr. und Spez.-Vert."),
    [MOVE_TERA_BLAST] = COMPOUND_STRING(
        "Nach Terakristallisierung\n"
        "hat sie den Tera-Typ."),
    [MOVE_SILK_TRAP] = COMPOUND_STRING(
        "Schützt sich. Senkt bei\n"
        "Kontakt die Init."),
    [MOVE_AXE_KICK] = COMPOUND_STRING(
        "{FONT_NARROW}Verwirrt evtl. Bei Fehlschlag\n"
        "nimmt der Anw. Schaden."),
    [MOVE_LAST_RESPECTS] = COMPOUND_STRING(
        "Stärker für jedes besiegte\n"
        "Teammitglied."),
    [MOVE_LUMINA_CRASH] = COMPOUND_STRING(
        "{FONT_NARROW}Geistverwirrendes Licht senkt\n"
        "die Spez.-Vert. stark."),
    [MOVE_ORDER_UP] = COMPOUND_STRING(
        "Erhöht Werte je nach\n"
        "Nigiragi im Maul."),
    [MOVE_JET_PUNCH] = COMPOUND_STRING(
        "Blitzschneller Schlag, der\n"
        "zuerst trifft."),
    [MOVE_SPICY_EXTRACT] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht Angriff des Ziels stark,\n"
        "senkt seine Vert. stark."),
    [MOVE_SPIN_OUT] = COMPOUND_STRING(
        "Wilder Dreh. Senkt die\n"
        "eigene Init. stark."),
    [MOVE_POPULATION_BOMB] = COMPOUND_STRING(
        "Freunde greifen ein- bis\n"
        "zehnmal hintereinander an."),
    [MOVE_ICE_SPINNER] = COMPOUND_STRING(
        "Eisige Pirouette. Zerstört\n"
        "das Feld."),
    [MOVE_GLAIVE_RUSH] = COMPOUND_STRING(
        "{FONT_NARROW}Danach treffen gegn. Attacken\n"
        "sicher und doppelt."),
    [MOVE_REVIVAL_BLESSING] = COMPOUND_STRING(
        "{FONT_NARROW}Belebt ein besiegtes\n"
        "Teammitglied mit halben KP."),
    [MOVE_SALT_CURE] = COMPOUND_STRING(
        "{FONT_NARROW}Schadet jede Runde. Doppelt\n"
        "gegen Stahl und Wasser."),
    [MOVE_TRIPLE_DIVE] = COMPOUND_STRING(
        "Trifft dreimal\n"
        "hintereinander mit Wasser."),
    [MOVE_MORTAL_SPIN] = COMPOUND_STRING(
        "{FONT_NARROW}Löst Fesseln und Egelsamen.\n"
        "Vergiftet alle Gegner."),
    [MOVE_DOODLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender und Partner übernehmen die\n"
        "Fähigkeit des Ziels."),
    [MOVE_FILLET_AWAY] = COMPOUND_STRING(
        "Opfert KP. Erhöht Angriffe\n"
        "und Init. stark."),
    [MOVE_KOWTOW_CLEAVE] = COMPOUND_STRING(
        "Verbeugt sich und schlägt\n"
        "zu. Trifft immer."),
    [MOVE_FLOWER_TRICK] = COMPOUND_STRING(
        "{FONT_NARROW}Falscher Strauß. Trifft immer,\n"
        "immer ein Volltreffer."),
    [MOVE_TORCH_SONG] = COMPOUND_STRING(
        "Flammenlied. Erhöht den\n"
        "eigenen Spez.-Angr."),
    [MOVE_AQUA_STEP] = COMPOUND_STRING(
        "Fließende Tanzschritte.\n"
        "Erhöht die eigene Init."),
    [MOVE_RAGING_BULL] = COMPOUND_STRING(
        "Zerstört Barrieren. Typ\n"
        "hängt von der Form ab."),
    [MOVE_MAKE_IT_RAIN] = COMPOUND_STRING(
        "Senkt den eigenen\n"
        "Spez.-Angr. Bringt Geld ein."),
    [MOVE_RUINATION] = COMPOUND_STRING(
        "Ruinöses Unheil halbiert\n"
        "die KP des Ziels."),
    [MOVE_COLLISION_COURSE] = COMPOUND_STRING(
        "{FONT_NARROW}Urzeit-Explosion. Stärker bei\n"
        "sehr effektivem Treffer."),
    [MOVE_ELECTRO_DRIFT] = COMPOUND_STRING(
        "{FONT_NARROW}Zukunfts-Strom. Stärker bei\n"
        "sehr effektivem Treffer."),
    [MOVE_SHED_TAIL] = COMPOUND_STRING(
        "Erzeugt einen Delegator\n"
        "und wechselt dann aus."),
    [MOVE_TIDY_UP] = COMPOUND_STRING(
        "Räumt Fallen weg. Erhöht\n"
        "Angriff und Initiative."),
    [MOVE_POUNCE] = COMPOUND_STRING(
        "Springt das Ziel an und\n"
        "senkt seine Initiative."),
    [MOVE_TRAILBLAZE] = COMPOUND_STRING(
        "Überraschungsangriff.\n"
        "Erhöht die eigene Init."),
    [MOVE_CHILLING_WATER] = COMPOUND_STRING(
        "Eiskaltes Wasser senkt den\n"
        "Angriff des Ziels."),
    [MOVE_HYPER_DRILL] = COMPOUND_STRING(
        "Bohrender Angriff, der\n"
        "Schutz durchbricht."),
    [MOVE_TWIN_BEAM] = COMPOUND_STRING(
        "Mystische Augenstrahlen\n"
        "treffen zweimal."),
    [MOVE_RAGE_FIST] = COMPOUND_STRING(
        "Stärker, je öfter der\n"
        "Anwender getroffen wurde."),
    [MOVE_ARMOR_CANNON] = COMPOUND_STRING(
        "{FONT_NARROW}Verschießt die Rüstung. Senkt\n"
        "eigene Vert. und Spez.-Vert."),
    [MOVE_BITTER_BLADE] = COMPOUND_STRING(
        "Hieb, der die Hälfte des\n"
        "Schadens als KP absaugt."),
    [MOVE_DOUBLE_SHOCK] = COMPOUND_STRING(
        "Entlädt allen Strom und\n"
        "verliert den Elektro-Typ."),
    [MOVE_GIGATON_HAMMER] = COMPOUND_STRING(
        "{FONT_NARROW}Riesiger Hammer. Nicht zweimal\n"
        "in Folge einsetzbar."),
    [MOVE_COMEUPPANCE] = COMPOUND_STRING(
        "Schlägt stark zurück gegen\n"
        "den letzten Angreifer."),
    [MOVE_AQUA_CUTTER] = COMPOUND_STRING(
        "Wasserstrahl unter Druck.\n"
        "Hohe Volltrefferquote."),
    [MOVE_PSYBLADE] = COMPOUND_STRING(
        "Stärker auf einem\n"
        "Elektrofeld."),
    [MOVE_HYDRO_STEAM] = COMPOUND_STRING(
        "Stärker bei starkem\n"
        "Sonnenschein."),
    [MOVE_BLOOD_MOON] = COMPOUND_STRING(
        "Entfesselt den Blutmond.\n"
        "Nicht zweimal in Folge."),
    [MOVE_MATCHA_GOTCHA] = COMPOUND_STRING(
        "{FONT_NARROW}Saugt die Hälfte des Schadens\n"
        "ab. Verbrennt evtl."),
    [MOVE_SYRUP_BOMB] = COMPOUND_STRING(
        "Senkt 3 Runden lang jede\n"
        "Runde die Init. des Ziels."),
    [MOVE_IVY_CUDGEL] = COMPOUND_STRING(
        "Typ hängt von der Maske ab.\n"
        "Hohe Volltrefferquote."),
    [MOVE_ELECTRO_SHOT] = COMPOUND_STRING(
        "Sammelt Strom und feuert\n"
        "einen Hochvolt-Schuss."),
    [MOVE_TERA_STARSTORM] = COMPOUND_STRING(
        "In der Stellarform trifft\n"
        "sie alle Gegner."),
    [MOVE_FICKLE_BEAM] = COMPOUND_STRING(
        "Lichtstrahl. Manchmal\n"
        "doppelt so stark."),
    [MOVE_BURNING_BULWARK] = COMPOUND_STRING(
        "Schützt und verbrennt\n"
        "Angreifer bei Kontakt."),
    [MOVE_THUNDERCLAP] = COMPOUND_STRING(
        "Greift zuerst an, wenn das\n"
        "Ziel angreifen will."),
    [MOVE_MIGHTY_CLEAVE] = COMPOUND_STRING(
        "Spaltet mit Licht.\n"
        "Durchbricht Schutz."),
    [MOVE_TACHYON_CUTTER] = COMPOUND_STRING(
        "Teilchenklingen treffen\n"
        "zweimal."),
    [MOVE_HARD_PRESS] = COMPOUND_STRING(
        "Je mehr KP das Ziel hat,\n"
        "desto stärker die Attacke."),
    [MOVE_DRAGON_CHEER] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht die Volltrefferquote\n"
        "der Partner."),
    [MOVE_ALLURING_VOICE] = COMPOUND_STRING(
        "Verwirrt Ziele, deren Werte\n"
        "diese Runde stiegen."),
    [MOVE_TEMPER_FLARE] = COMPOUND_STRING(
        "Doppelte Kraft, wenn die\n"
        "letzte Attacke scheiterte."),
    [MOVE_SUPERCELL_SLAM] = COMPOUND_STRING(
        "{FONT_NARROW}Elektro-Ramme. Bei Fehlschlag\n"
        "nimmt der Anw. Schaden."),
    [MOVE_PSYCHIC_NOISE] = COMPOUND_STRING(
        "Schallwellen verhindern 2\n"
        "Runden lang Heilung."),
    [MOVE_UPPER_HAND] = COMPOUND_STRING(
        "{FONT_NARROW}Lässt Ziele zurückschrecken,\n"
        "die zuerst angreifen wollen."),
    [MOVE_MALIGNANT_CHAIN] = COMPOUND_STRING(
        "Ätzende Kette. Vergiftet\n"
        "evtl. schwer."),
    [MOVE_BRACE_SLAM] = COMPOUND_STRING(
        "{FONT_NARROW}Rammt das Ziel und erhöht dabei\n"
        "die Verteidigung des Anwenders."),
    [MOVE_RAPID_JAB] = COMPOUND_STRING(
        "Ein blitzschneller Stoß.\n"
        "Erstschlag garantiert."),
    [MOVE_COMEBACK_BLOW] = COMPOUND_STRING(
        "{FONT_NARROWER}Doppelt so stark, wenn der Anwender in\n"
        "dieser Runde getroffen wurde."),
    [MOVE_LUCKY_SWIPE] = COMPOUND_STRING(
        "Ein Glückstreffer mit\n"
        "erhöhter Volltrefferquote."),
    [MOVE_HEAVY_TACKLE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein wuchtiger Rempler, der auch\n"
        "dem Anwender etwas schadet."),
    [MOVE_FLASH_BEAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein greller Strahl. Senkt eventuell die\n"
        "Genauigkeit des Ziels."),
    [MOVE_HIT_AND_RUN] = COMPOUND_STRING(
        "Trifft das Ziel, danach\n"
        "wechselt der Anwender aus."),
    [MOVE_TAIL_LASH] = COMPOUND_STRING(
        "{FONT_NARROW}Peitscht mit dem Schweif. Senkt\n"
        "evtl. die Verteidigung."),
    [MOVE_NERVE_STRIKE] = COMPOUND_STRING(
        "Trifft einen Nervenpunkt.\n"
        "Kann das Ziel paralysieren."),
    [MOVE_GUARD_BREAKER] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Schlag, der die Deckung\n"
        "bricht. Senkt die Verteidigung."),
    [MOVE_SPINNING_HEEL] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Drehtritt mit der Ferse.\n"
        "Das Ziel schreckt evtl. zurück."),
    [MOVE_KI_BURST] = COMPOUND_STRING(
        "{FONT_NARROWER}Entfesselt die ganze innere Kraft.\n"
        "Senkt den eigenen Spezial-Angriff."),
    [MOVE_SWEEP_KICK] = COMPOUND_STRING(
        "{FONT_NARROW}Fegt beiden Gegnern die Beine\n"
        "weg und senkt ihre Initiative."),
    [MOVE_COUNTER_JAB] = COMPOUND_STRING(
        "{FONT_NARROW}Schlägt zuerst zu, aber nur,\n"
        "wenn das Ziel angreifen will."),
    [MOVE_GRAPPLE_LOCK] = COMPOUND_STRING(
        "{FONT_NARROWER}Umklammert das Ziel, sodass es weder\n"
        "fliehen noch wechseln kann."),
    [MOVE_FOOTWORK] = COMPOUND_STRING(
        "Schnelle Beinarbeit erhöht\n"
        "Angriff und Initiative."),
    [MOVE_TALON_DIVE] = COMPOUND_STRING(
        "{FONT_NARROW}Stürzt mit scharfen Krallen\n"
        "herab. Hohe Volltrefferquote."),
    [MOVE_GALE_LASH] = COMPOUND_STRING(
        "{FONT_NARROW}Peitscht beide Gegner mit Böen.\n"
        "Senkt evtl. ihre Initiative."),
    [MOVE_SWOOP] = COMPOUND_STRING(
        "Stößt auf das Ziel herab\n"
        "und wechselt danach aus."),
    [MOVE_BEAK_SPEAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Spießt das Ziel mit dem Schnabel auf.\n"
        "Senkt evtl. die Verteidigung."),
    [MOVE_FEATHER_VOLLEY] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuert zwei- bis fünfmal\n"
        "hintereinander scharfe Federn ab."),
    [MOVE_DOWNBURST] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine wuchtige Fallbö, die fliegende Ziele\n"
        "zu Boden drückt."),
    [MOVE_SOAR] = COMPOUND_STRING(
        "{FONT_NARROW}Steigt hoch in die Luft. Erhöht\n"
        "Initiative und Fluchtwert."),
    [MOVE_VENOM_LANCE] = COMPOUND_STRING(
        "Ein giftiger Stoß. Kann das\n"
        "Ziel schwer vergiften."),
    [MOVE_CORRODE] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Säure, die selbst Metall zerfrisst.\n"
        "Sehr effektiv gegen Stahl."),
    [MOVE_MIASMA] = COMPOUND_STRING(
        "{FONT_NARROW}Eine giftige Wolke, die beide\n"
        "Gegner vergiften kann."),
    [MOVE_VENOM_DRAIN] = COMPOUND_STRING(
        "{FONT_NARROW}Saugt das Ziel mit Gift aus und\n"
        "füllt die eigenen KP auf."),
    [MOVE_SLUDGE_SLAM] = COMPOUND_STRING(
        "Schmettert Schlamm auf\n"
        "das Ziel. Kann es vergiften."),
    [MOVE_STING_BARRAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuert zwei- bis fünfmal Stacheln ab.\n"
        "Diese können vergiften."),
    [MOVE_TOXIC_FUMES] = COMPOUND_STRING(
        "{FONT_NARROWER}Giftige Schwaden senken Angriff und\n"
        "Spezial-Angriff beider Gegner."),
    [MOVE_PLAGUE_BITE] = COMPOUND_STRING(
        "{FONT_NARROW}Doppelt so stark, wenn das Ziel\n"
        "eine Statusveränderung hat."),
    [MOVE_TREMOR_STOMP] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Stampfer, der den Boden beben\n"
        "lässt. Ziel schreckt evtl. zurück."),
    [MOVE_DUST_DEVIL] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Sandwirbel. Senkt evtl. die\n"
        "Genauigkeit beider Gegner."),
    [MOVE_QUICKSAND] = COMPOUND_STRING(
        "{FONT_NARROWER}Lässt das Ziel im Sand versinken. Es\n"
        "kann nicht fliehen oder wechseln."),
    [MOVE_TUNNEL_STRIKE] = COMPOUND_STRING(
        "Greift aus einem Tunnel an\n"
        "und wechselt danach aus."),
    [MOVE_BEDROCK_PRESS] = COMPOUND_STRING(
        "{FONT_NARROWER}Drückt mit seinem Gewicht. Nutzt\n"
        "Verteidigung statt Angriff."),
    [MOVE_EARTH_SPIKE] = COMPOUND_STRING(
        "{FONT_NARROW}Stacheln schießen aus der Erde.\n"
        "Hohe Volltrefferquote."),
    [MOVE_GEO_PULSE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Puls aus der Erde. Senkt\n"
        "evtl. die Spezial-Verteidigung."),
    [MOVE_MUD_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROW}Hüllt sich in harten Schlamm.\n"
        "Erhöht die Verteidigung stark."),
    [MOVE_BOULDER_TOSS] = COMPOUND_STRING(
        "Schleudert einen riesigen\n"
        "Felsbrocken auf das Ziel."),
    [MOVE_CRYSTAL_LANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Durchbohrt das Ziel mit einem Kristall.\n"
        "Hohe Volltrefferquote."),
    [MOVE_GEM_FLASH] = COMPOUND_STRING(
        "{FONT_NARROW}Juwelen blitzen grell auf.\n"
        "Senkt evtl. die Genauigkeit."),
    [MOVE_CLIFF_CHARGE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein steinharter Sturmangriff,\n"
        "der auch dem Anwender schadet."),
    [MOVE_FOSSIL_FANG] = COMPOUND_STRING(
        "{FONT_NARROW}Beißt mit uralten Fängen zu.\n"
        "Das Ziel schreckt evtl. zurück."),
    [MOVE_GEODE_BURST] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Geode platzt auf. Senkt\n"
        "evtl. die Spezial-Verteidigung."),
    [MOVE_CORNERSTONE] = COMPOUND_STRING(
        "{FONT_NARROW}Steht fest wie ein Fels. Erhöht\n"
        "Angriff und Verteidigung."),
    [MOVE_ROLLING_BOULDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Rollt über das Ziel, räumt Fallen weg\n"
        "und erhöht die Initiative."),
    [MOVE_STINGER_LANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Durchbohrt das Ziel mit einem riesigen\n"
        "Stachel. Kann vergiften."),
    [MOVE_SILK_SNARE] = COMPOUND_STRING(
        "Klebrige Seide senkt die\n"
        "Initiative des Ziels."),
    [MOVE_MANDIBLE_CRUSH] = COMPOUND_STRING(
        "{FONT_NARROWER}Zerquetscht das Ziel mit Kieferzangen.\n"
        "Senkt evtl. die Verteidigung."),
    [MOVE_POLLEN_BURST] = COMPOUND_STRING(
        "Ein Pollenstoß trifft beide\n"
        "Gegner. Kann sie verwirren."),
    [MOVE_CHITIN_BASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Rammt mit dem harten Panzer. Nutzt\n"
        "Verteidigung statt Angriff."),
    [MOVE_MOLTING_STRIKE] = COMPOUND_STRING(
        "{FONT_NARROW}Streift die Haut ab und schlägt\n"
        "zu. Erhöht die Initiative."),
    [MOVE_SPIDER_DROP] = COMPOUND_STRING(
        "{FONT_NARROWER}Lässt sich zuerst auf das Ziel fallen,\n"
        "aber nur, wenn es angreifen will."),
    [MOVE_COCOON] = COMPOUND_STRING(
        "{FONT_NARROWER}Hüllt sich in einen Kokon. Erhöht\n"
        "Verteidigung und Spezial-Verteidigung."),
    [MOVE_SPIRIT_LANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Geisterlanze durchbohrt das Ziel.\n"
        "Es schreckt evtl. zurück."),
    [MOVE_GRAVE_CHILL] = COMPOUND_STRING(
        "Eine Kälte aus dem Grab.\n"
        "Kann das Ziel einfrieren."),
    [MOVE_SOUL_SIPHON] = COMPOUND_STRING(
        "{FONT_NARROW}Saugt die Seele des Ziels aus\n"
        "und füllt die eigenen KP auf."),
    [MOVE_FADE_STRIKE] = COMPOUND_STRING(
        "Schlägt zu, verblasst und\n"
        "wechselt danach aus."),
    [MOVE_DEATH_GRIP] = COMPOUND_STRING(
        "{FONT_NARROW}Ein eisiger Griff, der das Ziel\n"
        "nicht entkommen lässt."),
    [MOVE_ECTOPLASM] = COMPOUND_STRING(
        "{FONT_NARROW}Schleimiges Ektoplasma. Senkt\n"
        "evtl. die Initiative des Ziels."),
    [MOVE_HOLLOW_RUSH] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Ansturm aus dem Nichts, der\n"
        "auch dem Anwender schadet."),
    [MOVE_SEANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ruft Geister herbei. Erhöht\n"
        "Spezial-Angriff und Fluchtwert."),
    [MOVE_RAPIER_THRUST] = COMPOUND_STRING(
        "Ein präziser Degenstoß mit\n"
        "hoher Volltrefferquote."),
    [MOVE_GEAR_SPIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Wirbelnde Zahnräder räumen Fallen weg\n"
        "und erhöhen die Initiative."),
    [MOVE_MAGNET_RAY] = COMPOUND_STRING(
        "{FONT_NARROW}Ein magnetischer Strahl. Sehr\n"
        "effektiv gegen Stahl-Pokémon."),
    [MOVE_ANVIL_DROP] = COMPOUND_STRING(
        "Lässt einen schweren\n"
        "Amboss auf das Ziel fallen."),
    [MOVE_CHROME_FLASH] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Chromblitz. Erhöht evtl. die\n"
        "eigene Spezial-Verteidigung."),
    [MOVE_BLADE_WALTZ] = COMPOUND_STRING(
        "Schlägt in einem\n"
        "Klingentanz zweimal zu."),
    [MOVE_BULWARK_SLAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Rammt wie eine Eisenmauer. Nutzt\n"
        "Verteidigung statt Angriff."),
    [MOVE_PLATING] = COMPOUND_STRING(
        "{FONT_NARROWER}Panzert sich mit Stahl. Erhöht\n"
        "Verteidigung und Spezial-Verteidigung."),
    [MOVE_FLAME_LANCE] = COMPOUND_STRING(
        "Eine lodernde Lanze. Kann\n"
        "das Ziel verbrennen."),
    [MOVE_ASH_CLOUD] = COMPOUND_STRING(
        "{FONT_NARROWER}Heiße Asche trifft beide Gegner. Senkt\n"
        "evtl. ihre Genauigkeit."),
    [MOVE_SEARING_GRIP] = COMPOUND_STRING(
        "{FONT_NARROW}Ein glühender Griff, der das\n"
        "Ziel nicht entkommen lässt."),
    [MOVE_FLARE_DASH] = COMPOUND_STRING(
        "{FONT_NARROW}Rast in Flammen durch das Ziel\n"
        "und wechselt danach aus."),
    [MOVE_KINDLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Facht die Flammen an. Doppelt so stark\n"
        "gegen verbrannte Ziele."),
    [MOVE_STEAM_BLAST] = COMPOUND_STRING(
        "{FONT_NARROW}Kochend heißer Dampf. Sehr\n"
        "effektiv gegen Wasser-Pokémon."),
    [MOVE_STOKE] = COMPOUND_STRING(
        "{FONT_NARROWER}Schürt sein inneres Feuer. Erhöht\n"
        "Angriff und Spezial-Angriff."),
    [MOVE_RIPTIDE] = COMPOUND_STRING(
        "Ein Sog, der das Ziel aus\n"
        "dem Kampf zieht."),
    [MOVE_TIDAL_LANCE] = COMPOUND_STRING(
        "Eine Lanze aus Wasser mit\n"
        "hoher Volltrefferquote."),
    [MOVE_GEYSER] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Geysir bricht mit großer\n"
        "Kraft unter dem Ziel hervor."),
    [MOVE_UNDERTOW] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Unterströmung, die das\n"
        "Ziel nicht entkommen lässt."),
    [MOVE_SHARK_RUSH] = COMPOUND_STRING(
        "Beißt zu wie ein Hai. Hohe\n"
        "Volltrefferquote."),
    [MOVE_BUBBLE_BURST] = COMPOUND_STRING(
        "Platzende Blasen senken\n"
        "die Initiative des Ziels."),
    [MOVE_TIDEPOOL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ruht in einem Gezeitenbecken und füllt\n"
        "die Hälfte seiner KP auf."),
    [MOVE_THORN_LANCE] = COMPOUND_STRING(
        "Ein dorniger Stoß. Kann das\n"
        "Ziel vergiften."),
    [MOVE_VINE_SNARE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ranken umschlingen das Ziel. Es kann\n"
        "nicht fliehen oder wechseln."),
    [MOVE_SPORE_CLOUD] = COMPOUND_STRING(
        "{FONT_NARROW}Sporen treffen beide Gegner.\n"
        "Sie schlafen evtl. ein."),
    [MOVE_ROOT_CRUSH] = COMPOUND_STRING(
        "{FONT_NARROWER}Zerquetscht mit riesigen Wurzeln.\n"
        "Senkt die eigene Initiative."),
    [MOVE_PETAL_GALE] = COMPOUND_STRING(
        "Eine Bö aus Blütenblättern\n"
        "trifft beide Gegner."),
    [MOVE_BRIAR_WHIP] = COMPOUND_STRING(
        "{FONT_NARROW}Peitscht mit Dornenranken.\n"
        "Senkt evtl. die Verteidigung."),
    [MOVE_LEAF_DASH] = COMPOUND_STRING(
        "{FONT_NARROW}Rast in einem Blätterwirbel\n"
        "vorbei und wechselt danach aus."),
    [MOVE_SPRING_BLOOM] = COMPOUND_STRING(
        "{FONT_NARROWER}Blüht auf wie im Frühling. Erhöht\n"
        "Spezial-Angriff und -Verteidigung."),
    [MOVE_ARC_LANCE] = COMPOUND_STRING(
        "Eine Lanze aus Lichtbögen.\n"
        "Kann das Ziel paralysieren."),
    [MOVE_STATIC_FIELD] = COMPOUND_STRING(
        "{FONT_NARROW}Statische Ladung trifft beide\n"
        "Gegner. Kann sie paralysieren."),
    [MOVE_SHORT_CIRCUIT] = COMPOUND_STRING(
        "{FONT_NARROWER}Schließt das Ziel kurz. Doppelt so stark\n"
        "gegen paralysierte Ziele."),
    [MOVE_OVERLOAD] = COMPOUND_STRING(
        "{FONT_NARROW}Eine überladene Entladung, die\n"
        "auch dem Anwender schadet."),
    [MOVE_ION_BEAM] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Strahl aus Ionen. Senkt\n"
        "evtl. die Spezial-Verteidigung."),
    [MOVE_THUNDER_KICK] = COMPOUND_STRING(
        "Ein aufgeladener Tritt. Das\n"
        "Ziel schreckt evtl. zurück."),
    [MOVE_CHAIN_LIGHTNING] = COMPOUND_STRING(
        "Ein Blitz springt zwei- bis\n"
        "fünfmal auf das Ziel über."),
    [MOVE_OVERCHARGE] = COMPOUND_STRING(
        "{FONT_NARROW}Lädt den Körper über. Erhöht\n"
        "Spezial-Angriff und Initiative."),
    [MOVE_MIND_SPEAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Speer aus reiner Gedankenkraft.\n"
        "Hohe Volltrefferquote."),
    [MOVE_THOUGHT_WAVE] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Gedankenwelle trifft beide\n"
        "Gegner. Kann verwirren."),
    [MOVE_PSI_FIST] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Schlag voller Psi-Energie.\n"
        "Kann das Ziel verwirren."),
    [MOVE_BLINK_STRIKE] = COMPOUND_STRING(
        "Schlägt zu, teleportiert\n"
        "sich weg und wechselt aus."),
    [MOVE_MIND_SHATTER] = COMPOUND_STRING(
        "{FONT_NARROW}Doppelt so stark, wenn das Ziel\n"
        "eine Statusveränderung hat."),
    [MOVE_PSI_SLAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Schmettert das Ziel mit Telekinese zu\n"
        "Boden. Holt Flieger herunter."),
    [MOVE_PRISM_RAY] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Prismenstrahl. Senkt evtl.\n"
        "die Spezial-Verteidigung."),
    [MOVE_CLAIRVOYANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Sieht Angriffe voraus. Erhöht\n"
        "Spezial-Verteidigung und Initiative."),
    [MOVE_FROST_LANCE] = COMPOUND_STRING(
        "Eine eisige Lanze. Kann das\n"
        "Ziel einfrieren."),
    [MOVE_SNOW_SQUALL] = COMPOUND_STRING(
        "Eine Schneebö trifft beide\n"
        "Gegner. Kann sie einfrieren."),
    [MOVE_COLD_SNAP] = COMPOUND_STRING(
        "{FONT_NARROW}Ein plötzlicher Kälteeinbruch\n"
        "senkt die Initiative des Ziels."),
    [MOVE_GLACIER_SLAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Schlägt mit dem Gewicht eines\n"
        "Gletschers zu. Schadet auch dem Anw.."),
    [MOVE_ICE_SKATE] = COMPOUND_STRING(
        "Gleitet am Ziel vorbei und\n"
        "wechselt danach aus."),
    [MOVE_SNOWBALL] = COMPOUND_STRING(
        "{FONT_NARROW}Wirft zwei- bis fünfmal\n"
        "hintereinander Schneebälle."),
    [MOVE_GLACIAL_PULSE] = COMPOUND_STRING(
        "Ein Puls eisiger Kälte. Kann\n"
        "das Ziel einfrieren."),
    [MOVE_HIBERNATE] = COMPOUND_STRING(
        "Ruht in der Kälte und füllt\n"
        "die Hälfte seiner KP auf."),
    [MOVE_DRAGON_LANCE] = COMPOUND_STRING(
        "Eine Drachenlanze mit\n"
        "hoher Volltrefferquote."),
    [MOVE_WYVERN_GALE] = COMPOUND_STRING(
        "Ein Drachensturm trifft\n"
        "beide Gegner."),
    [MOVE_WYRM_BITE] = COMPOUND_STRING(
        "Ein wilder Drachenbiss. Das\n"
        "Ziel schreckt evtl. zurück."),
    [MOVE_DRAKE_DIVE] = COMPOUND_STRING(
        "{FONT_NARROW}Stürzt sich auf das Ziel und\n"
        "schadet dabei auch sich selbst."),
    [MOVE_RIFT_PULSE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Puls aus einem Riss. Berechnet\n"
        "Schaden über die Verteidigung."),
    [MOVE_DRAGON_DASH] = COMPOUND_STRING(
        "{FONT_NARROW}Rast durch das Ziel hindurch\n"
        "und wechselt danach aus."),
    [MOVE_PRIMAL_BREATH] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein urzeitlicher Atem trifft beide\n"
        "Gegner. Kann paralysieren."),
    [MOVE_DRAGON_PRIDE] = COMPOUND_STRING(
        "{FONT_NARROW}Der Stolz eines Drachen. Erhöht\n"
        "Angriff und Spezial-Angriff."),
    [MOVE_SHIV] = COMPOUND_STRING(
        "Ein hinterhältiger Stich,\n"
        "der immer zuerst trifft."),
    [MOVE_BACK_STAB] = COMPOUND_STRING(
        "{FONT_NARROW}Doppelt so stark, wenn der\n"
        "Anwender vor dem Ziel angreift."),
    [MOVE_EXTORTION] = COMPOUND_STRING(
        "{FONT_NARROW}Doppelt so stark, wenn das Ziel\n"
        "eine Statusveränderung hat."),
    [MOVE_SMOKE_BOMB] = COMPOUND_STRING(
        "Wirft eine Rauchbombe und\n"
        "wechselt danach aus."),
    [MOVE_REND] = COMPOUND_STRING(
        "Zerfetzt das Ziel. Senkt\n"
        "evtl. dessen Verteidigung."),
    [MOVE_NIGHTFALL] = COMPOUND_STRING(
        "{FONT_NARROW}Dunkelheit bricht mit großer\n"
        "Kraft über das Ziel herein."),
    [MOVE_LURK] = COMPOUND_STRING(
        "Lauert im Dunkeln. Erhöht\n"
        "Angriff und Initiative."),
    [MOVE_PIXIE_PIERCE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein spitzer Feenstich. Senkt\n"
        "evtl. den Angriff des Ziels."),
    [MOVE_GLIMMER] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Schimmer saugt beide Gegner aus\n"
        "und füllt die eigenen KP auf."),
    [MOVE_CHARM_STRIKE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein bezaubernder Schlag. Senkt\n"
        "den Angriff des Ziels."),
    [MOVE_STARFALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Sterne regnen auf das Ziel. Senkt evtl.\n"
        "die Spezial-Verteidigung."),
    [MOVE_SUGAR_RUSH] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Treffer im Zuckerrausch, danach\n"
        "wechselt der Anwender aus."),
    [MOVE_PURIFY_PULSE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein läuternder Puls. Sehr\n"
        "effektiv gegen Gift-Pokémon."),
    [MOVE_FAE_FANG] = COMPOUND_STRING(
        "Ein verzaubernder Biss.\n"
        "Kann das Ziel verwirren."),
    [MOVE_BLESSING] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Segen erhöht Spezial-Angriff und\n"
        "Spezial-Verteidigung."),
    [MOVE_BEAT_DROP] = COMPOUND_STRING(
        "{FONT_NARROWER}Lässt den Beat auf das Ziel krachen. Es\n"
        "schreckt evtl. zurück."),
    [MOVE_DRUM_ROLL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Trommelwirbel, der zwei- bis\n"
        "fünfmal hintereinander trifft."),
    [MOVE_BASS_SLAM] = COMPOUND_STRING(
        "Ein dröhnender Schlag. Das\n"
        "Ziel wird evtl. benommen."),
    [MOVE_RHYTHM_STRIKE] = COMPOUND_STRING(
        "{FONT_NARROW}Schlägt im Rhythmus zu. Das\n"
        "Ziel wird evtl. benommen."),
    [MOVE_TEMPO_DASH] = COMPOUND_STRING(
        "Wechselt das Tempo: trifft\n"
        "und wechselt danach aus."),
    [MOVE_CYMBAL_CRASH] = COMPOUND_STRING(
        "{FONT_NARROW}Schlägt Becken zusammen. Das\n"
        "Ziel wird evtl. benommen."),
    [MOVE_SNARE_HIT] = COMPOUND_STRING(
        "{FONT_NARROW}Ein knackiger Snare-Schlag, der\n"
        "immer zuerst trifft."),
    [MOVE_STOMP_BEAT] = COMPOUND_STRING(
        "{FONT_NARROWER}Stampft einen Beat, der beide Gegner\n"
        "trifft. Sie schrecken evtl. zurück."),
    [MOVE_ENCORE_KICK] = COMPOUND_STRING(
        "Tritt zweimal zu, das\n"
        "zweite Mal als Zugabe."),
    [MOVE_SONIC_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Schlag mit Schallgeschwindigkeit.\n"
        "Das Ziel wird evtl. benommen."),
    [MOVE_FEEDBACK] = COMPOUND_STRING(
        "{FONT_NARROWER}Doppelt so stark, wenn der Anwender in\n"
        "dieser Runde getroffen wurde."),
    [MOVE_MOSH_PIT] = COMPOUND_STRING(
        "Wildes Moshen, das auch\n"
        "dem Anwender schadet."),
    [MOVE_AMP_SMASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Schmettert eine schwere Box. Nutzt\n"
        "Verteidigung statt Angriff."),
    [MOVE_FORTISSIMO] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein ohrenbetäubender Hieb. Erhöht evtl.\n"
        "den eigenen Angriff."),
    [MOVE_TUNING_FORK] = COMPOUND_STRING(
        "{FONT_NARROWER}Sticht mit einer summenden\n"
        "Stimmgabel. Hohe Volltrefferquote."),
    [MOVE_BATON_STRIKE] = COMPOUND_STRING(
        "{FONT_NARROW}Doppelt so stark, wenn der\n"
        "Anwender vor dem Ziel angreift."),
    [MOVE_METAL_RIFF] = COMPOUND_STRING(
        "{FONT_NARROW}Ein schweres Metal-Riff. Das\n"
        "Ziel schreckt evtl. zurück."),
    [MOVE_HEADBANG] = COMPOUND_STRING(
        "{FONT_NARROW}Rammt das Ziel beim Headbangen.\n"
        "Es schreckt evtl. zurück."),
    [MOVE_BREAKDANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Dreht sich am Boden, räumt Fallen weg\n"
        "und erhöht die Initiative."),
    [MOVE_STAGE_DIVE] = COMPOUND_STRING(
        "Springt auf das Ziel und\n"
        "wirft es aus dem Kampf."),
    [MOVE_SLAP_BASS] = COMPOUND_STRING(
        "{FONT_NARROW}Schlägt wie auf eine Basssaite.\n"
        "Senkt evtl. die Verteidigung."),
    [MOVE_ECHO_FANG] = COMPOUND_STRING(
        "Ein nachhallender Biss. Das\n"
        "Ziel wird evtl. benommen."),
    [MOVE_KETTLE_DRUM] = COMPOUND_STRING(
        "{FONT_NARROW}Ein donnernder Paukenschlag\n"
        "von gewaltiger Wucht."),
    [MOVE_TAP_DANCE] = COMPOUND_STRING(
        "{FONT_NARROW}Steppt auf dem Ziel herum und\n"
        "erhöht die eigene Initiative."),
    [MOVE_GONG_BASH] = COMPOUND_STRING(
        "{FONT_NARROW}Ein dröhnender Gong. Sehr\n"
        "effektiv gegen Stahl-Pokémon."),
    [MOVE_ECHO_KICK] = COMPOUND_STRING(
        "{FONT_NARROW}Ein nachhallender Tritt. Senkt\n"
        "evtl. die Initiative des Ziels."),
    [MOVE_ROCK_OUT] = COMPOUND_STRING(
        "{FONT_NARROW}Rockt ab. Je mehr KP der\n"
        "Anwender hat, desto stärker."),
    [MOVE_DOWNBEAT] = COMPOUND_STRING(
        "{FONT_NARROWER}Doppelt so stark, wenn der Anwender\n"
        "eine Statusveränderung hat."),
    [MOVE_BELL_STRIKE] = COMPOUND_STRING(
        "{FONT_NARROW}Schlägt zu wie eine Glocke.\n"
        "Senkt evtl. die Verteidigung."),
    [MOVE_MIC_DROP] = COMPOUND_STRING(
        "{FONT_NARROW}Der ultimative Mic-Drop. Senkt\n"
        "danach den eigenen Angriff."),
    [MOVE_SOUND_WAVE] = COMPOUND_STRING(
        "Eine Schallwelle. Das Ziel\n"
        "wird evtl. benommen."),
    [MOVE_SHRIEK_BEAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Strahl aus kreischendem Lärm. Das\n"
        "Ziel wird evtl. benommen."),
    [MOVE_POWER_CHORD] = COMPOUND_STRING(
        "Ein wuchtiger Powerakkord.\n"
        "Hohe Volltrefferquote."),
    [MOVE_ECHO_HEX] = COMPOUND_STRING(
        "Doppelt so stark, wenn das\n"
        "Ziel benommen ist."),
    [MOVE_RESONANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Lässt den Körper des Ziels vibrieren.\n"
        "Berechnet Schaden über die Vert."),
    [MOVE_STATIC_HUM] = COMPOUND_STRING(
        "Ein knisterndes Summen.\n"
        "Kann das Ziel paralysieren."),
    [MOVE_SIREN_SONG] = COMPOUND_STRING(
        "{FONT_NARROW}Ein betörender Sirenengesang.\n"
        "Kann das Ziel verwirren."),
    [MOVE_SONIC_BURST] = COMPOUND_STRING(
        "Schallstöße treffen zwei-\n"
        "bis fünfmal hintereinander."),
    [MOVE_BASS_BOOST] = COMPOUND_STRING(
        "{FONT_NARROW}Wummernder Bass. Erhöht evtl.\n"
        "den eigenen Spezial-Angriff."),
    [MOVE_CRESCENDO] = COMPOUND_STRING(
        "{FONT_NARROWER}Schwillt zum Donnern an. Je mehr KP\n"
        "der Anwender hat, desto stärker."),
    [MOVE_DEATH_METAL] = COMPOUND_STRING(
        "{FONT_NARROW}Schall und Unlicht zugleich. Das\n"
        "Ziel schreckt evtl. zurück."),
    [MOVE_BLUE_NOTE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein schwermütiger Ton. Senkt evtl. den\n"
        "Spezial-Angriff des Ziels."),
    [MOVE_ULTRASOUND] = COMPOUND_STRING(
        "{FONT_NARROWER}Wellen, die Stein zerspringen lassen.\n"
        "Sehr effektiv gegen Gestein."),
    [MOVE_SOUND_SPEAR] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Speer aus gebündeltem\n"
        "Schall. Hohe Volltrefferquote."),
    [MOVE_CHORUS] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Chor trifft beide Gegner.\n"
        "Sie werden evtl. benommen."),
    [MOVE_ECHO_CHAMBER] = COMPOUND_STRING(
        "{FONT_NARROWER}Sperrt das Ziel in Echos ein. Es kann\n"
        "nicht fliehen oder wechseln."),
    [MOVE_WHITE_NOISE] = COMPOUND_STRING(
        "{FONT_NARROW}Rauschen trifft beide Gegner.\n"
        "Senkt evtl. ihre Genauigkeit."),
    [MOVE_AIR_HORN] = COMPOUND_STRING(
        "Ein schrilles Horn, das das\n"
        "Ziel aus dem Kampf bläst."),
    [MOVE_FADE_OUT] = COMPOUND_STRING(
        "{FONT_NARROWER}Trifft, während die Musik ausklingt, und\n"
        "wechselt danach aus."),
    [MOVE_DISTORTION] = COMPOUND_STRING(
        "{FONT_NARROWER}Verzerrter Klang. Senkt evtl. die\n"
        "Spezial-Verteidigung des Ziels."),
    [MOVE_BALLAD] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine ergreifende Ballade saugt das Ziel\n"
        "aus und heilt den Anwender."),
    [MOVE_REQUIEM] = COMPOUND_STRING(
        "Ein Requiem. Es ist zugleich\n"
        "vom Typ Schall und Geist."),
    [MOVE_ARIA] = COMPOUND_STRING(
        "{FONT_NARROW}Eine große Arie. Erhöht evtl.\n"
        "den eigenen Spezial-Angriff."),
    [MOVE_SUBWOOFER] = COMPOUND_STRING(
        "Tiefer Bass holt fliegende\n"
        "Ziele zu Boden."),
    [MOVE_TREBLE] = COMPOUND_STRING(
        "Ein schriller hoher Ton, der\n"
        "immer zuerst trifft."),
    [MOVE_HYMN] = COMPOUND_STRING(
        "{FONT_NARROW}Eine heilige Hymne. Sehr\n"
        "effektiv gegen Geist-Pokémon."),
    [MOVE_BANSHEE_WAIL] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Klagen aus dem Jenseits.\n"
        "Das Ziel wird evtl. benommen."),
    [MOVE_JAMMING] = COMPOUND_STRING(
        "{FONT_NARROWER}Stört das Ziel, sodass es keine\n"
        "Schall-Attacken einsetzen kann."),
    [MOVE_LAMENT] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine traurige Wehklage. Senkt evtl. den\n"
        "Spezial-Angriff des Ziels."),
    [MOVE_BIG_FINALE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein großes Finale. Senkt den\n"
        "eigenen Spezial-Angriff stark."),
    [MOVE_EARWORM] = COMPOUND_STRING(
        "{FONT_NARROW}Eine eingängige Melodie, die das\n"
        "Ziel benommen macht."),
    [MOVE_TINNITUS] = COMPOUND_STRING(
        "{FONT_NARROW}Ein schrilles Klingeln, das\n"
        "beide Gegner benommen macht."),
    [MOVE_STATIC_NOISE] = COMPOUND_STRING(
        "{FONT_NARROW}Knisterndes Rauschen senkt die\n"
        "Genauigkeit beider Gegner."),
    [MOVE_TUNE_UP] = COMPOUND_STRING(
        "{FONT_NARROWER}Stimmt die Stimme ein. Erhöht\n"
        "Spezial-Angriff und -Verteidigung."),
    [MOVE_SOUNDCHECK] = COMPOUND_STRING(
        "{FONT_NARROW}Macht einen Soundcheck. Erhöht\n"
        "Initiative und Genauigkeit."),
    [MOVE_HYPE_UP] = COMPOUND_STRING(
        "{FONT_NARROW}Heizt sich selbst an. Erhöht\n"
        "Angriff und Initiative."),
    [MOVE_LULLABY] = COMPOUND_STRING(
        "Ein Wiegenlied, das das Ziel\n"
        "schläfrig macht."),
    [MOVE_HUSH] = COMPOUND_STRING(
        "{FONT_NARROWER}Bringt das Ziel zum Schweigen. Es kann\n"
        "seine letzte Attacke nicht nutzen."),
    [MOVE_HARMONY] = COMPOUND_STRING(
        "Innere Harmonie füllt die\n"
        "Hälfte der eigenen KP auf."),
    [MOVE_DUET] = COMPOUND_STRING(
        "{FONT_NARROW}Singt im Duett und verstärkt\n"
        "die Attacke eines Partners."),
    [MOVE_MUTE] = COMPOUND_STRING(
        "{FONT_NARROW}Schaltet das Ziel stumm. Senkt\n"
        "dessen Spezial-Angriff stark."),
    [MOVE_DEAFEN] = COMPOUND_STRING(
        "{FONT_NARROWER}Betäubt das Gehör des Ziels. Senkt\n"
        "Initiative und Genauigkeit."),
    [MOVE_BATTLE_CRY] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Kampfschrei, der Angriff\n"
        "und Verteidigung erhöht."),
    [MOVE_DRONE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein dumpfes Brummen senkt\n"
        "Spezial-Verteidigung und Initiative."),
    [MOVE_CACOPHONY] = COMPOUND_STRING(
        "{FONT_NARROW}Ein fürchterlicher Lärm, der\n"
        "alle in der Nähe verwirrt."),
    [MOVE_MIC_CHECK] = COMPOUND_STRING(
        "Prüft das Mikrofon. Erhöht\n"
        "den Spezial-Angriff stark."),
    [MOVE_SILENT_NIGHT] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine stille Nacht, die alle\n"
        "Statusveränderungen zurücksetzt."),
    [MOVE_OVERTURE] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Ouvertüre. Erhöht Spezial-Angriff,\n"
        "Initiative und Genauigkeit."),
    [MOVE_SOUND_SHIELD] = COMPOUND_STRING(
        "Ein Schild aus Schall, das\n"
        "alle Angriffe abblockt."),
    [MOVE_WALL_OF_SOUND] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Klangwand schwächt fünf\n"
        "Runden lang Spezial-Attacken."),
    [MOVE_REVERB] = COMPOUND_STRING(
        "{FONT_NARROW}Wirft Spezial-Schaden doppelt\n"
        "so stark auf den Gegner zurück."),
    [MOVE_DISSONANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Schiefe Töne senken Verteidigung und\n"
        "Spezial-Vert. beider Gegner."),
    [MOVE_SERENADE] = COMPOUND_STRING(
        "Ein süßes Ständchen, das\n"
        "das Ziel betört."),
    [MOVE_SOOTHING_TONE] = COMPOUND_STRING(
        "{FONT_NARROW}Heilt das Team ein wenig und\n"
        "beseitigt Statusveränderungen."),
    [MOVE_STORM_CALL] = COMPOUND_STRING(
        "{FONT_NARROW}Ruft ein Gewitter herbei, das\n"
        "5 Runden lang tobt."),
    [MOVE_STORM_STRIKE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Blitz aus den Wolken. Im\n"
        "Gewitter stärker."),
    [MOVE_SKY_LIGHT] = COMPOUND_STRING(
        "{FONT_NARROW}Lässt 5 Runden lang ein\n"
        "Polarlicht erstrahlen."),
    [MOVE_AURORA_RAY] = COMPOUND_STRING(
        "{FONT_NARROWER}Strahl aus Polarlicht. Senkt evtl.\n"
        "Sp.-Ang. Im Polarlicht stärker."),
    [MOVE_DARKEN] = COMPOUND_STRING(
        "{FONT_NARROW}Verdeckt die Sonne 5 Runden\n"
        "lang mit einer Finsternis."),
    [MOVE_SHADOW_CORONA] = COMPOUND_STRING(
        "{FONT_NARROW}Eine dunkle Korona brennt. In\n"
        "der Finsternis stärker."),
    [MOVE_TOXIC_TERRAIN] = COMPOUND_STRING(
        "{FONT_NARROW}Flutet das Feld 5 Runden\n"
        "lang mit giftiger Säure."),
    [MOVE_ACID_FLOOD] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Welle aus Säure. Vergiftet\n"
        "evtl. Im Giftfeld stärker."),
    [MOVE_ACID_STRIKE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein ätzender Hieb. Im Giftfeld\n"
        "schlägt er zuerst zu."),
    [MOVE_MAGMA_TERRAIN] = COMPOUND_STRING(
        "{FONT_NARROW}Bedeckt das Feld 5 Runden\n"
        "lang mit Magma."),
    [MOVE_MAGMA_WAVE] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Welle aus Magma. Verbrennt\n"
        "evtl. Im Glutfeld stärker."),
    [MOVE_EMBER_RUSH] = COMPOUND_STRING(
        "{FONT_NARROW}Ein glühender Ansturm. Im\n"
        "Glutfeld schlägt er zuerst zu."),
    [MOVE_FATEBLOOM] = COMPOUND_STRING(
        "{FONT_NARROW}Pflanze und Psycho zugleich.\n"
        "Senkt evtl. die Spez.-Vert."),
    [MOVE_RAGNAROK_FANG] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Biss aus Feuer und Eis\n"
        "zugleich. Verbrennt eventuell."),
    [MOVE_ELIXIR_SURGE] = COMPOUND_STRING(
        "{FONT_NARROW}Heilt um den halben Schaden.\n"
        "Das Gebräu vergiftet eventuell."),
    [MOVE_GRAND_FINALE] = COMPOUND_STRING(
        "{FONT_NARROW}Schall und Drache zugleich.\n"
        "Trifft beide Gegner."),
    [MOVE_BREAKNECK_BLITZ] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_ALL_OUT_PUMMELING] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_SUPERSONIC_SKYSTRIKE] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_ACID_DOWNPOUR] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_TECTONIC_RAGE] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_CONTINENTAL_CRUSH] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_SAVAGE_SPIN_OUT] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_NEVER_ENDING_NIGHTMARE] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_CORKSCREW_CRASH] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_INFERNO_OVERDRIVE] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_HYDRO_VORTEX] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_BLOOM_DOOM] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_GIGAVOLT_HAVOC] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_SHATTERED_PSYCHE] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_SUBZERO_SLAMMER] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_DEVASTATING_DRAKE] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_BLACK_HOLE_ECLIPSE] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_TWINKLE_TACKLE] = COMPOUND_STRING(
        "Z-Attacke. Stärke hängt\n"
        "von der Basis-Attacke ab."),
    [MOVE_CATASTROPIKA] = COMPOUND_STRING(
        "{FONT_NARROW}Pikachu greift mit aller Kraft\n"
        "und maximalem Strom an."),
    [MOVE_10000000_VOLT_THUNDERBOLT] = COMPOUND_STRING(
        "Pikachu mit Kappe. Hohe\n"
        "Volltrefferquote."),
    [MOVE_STOKED_SPARKSURFER] = COMPOUND_STRING(
        "Alola-Raichu greift mit\n"
        "aller Kraft an. Paralysiert."),
    [MOVE_EXTREME_EVOBOOST] = COMPOUND_STRING(
        "{FONT_NARROW}Evoli schöpft Kraft aus\n"
        "Freunden. Erhöht alle Werte."),
    [MOVE_PULVERIZING_PANCAKE] = COMPOUND_STRING(
        "Relaxo greift mit aller\n"
        "Kraft an."),
    [MOVE_GENESIS_SUPERNOVA] = COMPOUND_STRING(
        "Mew greift mit aller Kraft\n"
        "an. Erzeugt Psychofeld."),
    [MOVE_SINISTER_ARROW_RAID] = COMPOUND_STRING(
        "Silvarro schießt unzählige\n"
        "Pfeile."),
    [MOVE_MALICIOUS_MOONSAULT] = COMPOUND_STRING(
        "Fuegro stürzt sich mit\n"
        "aller Kraft auf das Ziel."),
    [MOVE_OCEANIC_OPERETTA] = COMPOUND_STRING(
        "Primarene ruft gewaltige\n"
        "Wassermassen herbei."),
    [MOVE_SPLINTERED_STORMSHARDS] = COMPOUND_STRING(
        "Wolwerock greift an und\n"
        "entfernt jedes Feld."),
    [MOVE_LETS_SNUGGLE_FOREVER] = COMPOUND_STRING(
        "Mimigma schlägt mit aller\n"
        "Kraft zu."),
    [MOVE_CLANGOROUS_SOULBLAZE] = COMPOUND_STRING(
        "Grandiras greift an und\n"
        "erhöht alle Werte."),
    [MOVE_GUARDIAN_OF_ALOLA] = COMPOUND_STRING(
        "Der Schutzpatron senkt die\n"
        "KP des Ziels stark."),
    [MOVE_SEARING_SUNRAZE_SMASH] = COMPOUND_STRING(
        "Solgaleo greift mit aller\n"
        "Kraft an. Ignoriert Fähigk."),
    [MOVE_MENACING_MOONRAZE_MAELSTROM] = COMPOUND_STRING(
        "Lunala greift mit aller\n"
        "Kraft an. Ignoriert Fähigk."),
    [MOVE_LIGHT_THAT_BURNS_THE_SKY] = COMPOUND_STRING(
        "{FONT_NARROW}Nutzt den höheren\n"
        "Angriffswert. Ignoriert Fähigk."),
    [MOVE_SOUL_STEALING_7_STAR_STRIKE] = COMPOUND_STRING(
        "Marshadow schlägt und\n"
        "tritt mit aller Kraft."),
    [MOVE_MAX_GUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender wehrt jede Attacke ab.\n"
        "Scheitert eventuell bei Wiederholung."),
    [MOVE_MAX_FLARE] = COMPOUND_STRING(
        "{FONT_NARROW}Dynamax-Feuer. Ruft starken\n"
        "Sonnenschein herbei."),
    [MOVE_MAX_FLUTTERBY] = COMPOUND_STRING(
        "Dynamax-Käfer. Senkt den\n"
        "Spez.-Angr. der Gegner."),
    [MOVE_MAX_LIGHTNING] = COMPOUND_STRING(
        "Dynamax-Elektro. Erzeugt\n"
        "ein Elektrofeld."),
    [MOVE_MAX_STRIKE] = COMPOUND_STRING(
        "Dynamax-Normal. Senkt die\n"
        "Init. der Gegner."),
    [MOVE_MAX_KNUCKLE] = COMPOUND_STRING(
        "Dynamax-Kampf. Erhöht den\n"
        "Angriff der Partner."),
    [MOVE_MAX_PHANTASM] = COMPOUND_STRING(
        "Dynamax-Geist. Senkt die\n"
        "Vert. der Gegner."),
    [MOVE_MAX_OOZE] = COMPOUND_STRING(
        "Dynamax-Gift. Erhöht den\n"
        "Spez.-Angr. der Partner."),
    [MOVE_MAX_GEYSER] = COMPOUND_STRING(
        "Dynamax-Wasser. Ruft\n"
        "Regen herbei."),
    [MOVE_MAX_AIRSTREAM] = COMPOUND_STRING(
        "Dynamax-Flug. Erhöht die\n"
        "Init. der Partner."),
    [MOVE_MAX_STARFALL] = COMPOUND_STRING(
        "Dynamax-Fee. Erzeugt ein\n"
        "Nebelfeld."),
    [MOVE_MAX_WYRMWIND] = COMPOUND_STRING(
        "Dynamax-Drache. Senkt den\n"
        "Angriff der Gegner."),
    [MOVE_MAX_MINDSTORM] = COMPOUND_STRING(
        "Dynamax-Psycho. Erzeugt\n"
        "ein Psychofeld."),
    [MOVE_MAX_ROCKFALL] = COMPOUND_STRING(
        "Dynamax-Gestein. Ruft\n"
        "einen Sandsturm herbei."),
    [MOVE_MAX_QUAKE] = COMPOUND_STRING(
        "Dynamax-Boden. Erhöht die\n"
        "Spez.-Vert. der Partner."),
    [MOVE_MAX_DARKNESS] = COMPOUND_STRING(
        "Dynamax-Unlicht. Senkt die\n"
        "Spez.-Vert. der Gegner."),
    [MOVE_MAX_OVERGROWTH] = COMPOUND_STRING(
        "Dynamax-Pflanze. Erzeugt\n"
        "ein Grasfeld."),
    [MOVE_MAX_STEELSPIKE] = COMPOUND_STRING(
        "Dynamax-Stahl. Erhöht die\n"
        "Vert. der Partner."),
    [MOVE_G_MAX_VINE_LASH] = COMPOUND_STRING(
        "{FONT_NARROW}G-Max-Bisaflor. Schadet 4\n"
        "Runden lang Nicht-Pflanzen."),
    [MOVE_G_MAX_WILDFIRE] = COMPOUND_STRING(
        "G-Max-Glurak. Schadet 4\n"
        "Runden lang Nicht-Feuer."),
    [MOVE_G_MAX_CANNONADE] = COMPOUND_STRING(
        "G-Max-Turtok. Schadet 4\n"
        "Runden lang Nicht-Wasser."),
    [MOVE_G_MAX_BEFUDDLE] = COMPOUND_STRING(
        "{FONT_NARROW}G-Max-Smettbo. Vergiftet,\n"
        "paralysiert oder schläfert ein."),
    [MOVE_G_MAX_VOLT_CRASH] = COMPOUND_STRING(
        "G-Max-Pikachu. Paralysiert\n"
        "die Gegner."),
    [MOVE_G_MAX_GOLD_RUSH] = COMPOUND_STRING(
        "G-Max-Mauzi. Verwirrt die\n"
        "Gegner."),
    [MOVE_G_MAX_CHI_STRIKE] = COMPOUND_STRING(
        "G-Max-Machomei. Erhöht\n"
        "die Volltrefferquote."),
    [MOVE_G_MAX_TERROR] = COMPOUND_STRING(
        "G-Max-Gengar. Das Ziel\n"
        "kann nicht fliehen."),
    [MOVE_G_MAX_FOAM_BURST] = COMPOUND_STRING(
        "G-Max-Kingler. Senkt die\n"
        "Init. der Gegner stark."),
    [MOVE_G_MAX_RESONANCE] = COMPOUND_STRING(
        "G-Max-Lapras. Mindert 5\n"
        "Runden lang Schaden."),
    [MOVE_G_MAX_CUDDLE] = COMPOUND_STRING(
        "G-Max-Evoli. Gegner\n"
        "verlieben sich."),
    [MOVE_G_MAX_REPLENISH] = COMPOUND_STRING(
        "G-Max-Relaxo. Bringt evtl.\n"
        "gegessene Beeren zurück."),
    [MOVE_G_MAX_MALODOR] = COMPOUND_STRING(
        "G-Max-Deponitox.\n"
        "Vergiftet die Gegner."),
    [MOVE_G_MAX_MELTDOWN] = COMPOUND_STRING(
        "G-Max-Melmetal. Quält die\n"
        "Gegner."),
    [MOVE_G_MAX_DRUM_SOLO] = COMPOUND_STRING(
        "G-Max-Gortrom. Ignoriert\n"
        "die Fähigkeit des Ziels."),
    [MOVE_G_MAX_FIREBALL] = COMPOUND_STRING(
        "G-Max-Liberlo. Ignoriert\n"
        "die Fähigkeit des Ziels."),
    [MOVE_G_MAX_HYDROSNIPE] = COMPOUND_STRING(
        "G-Max-Intelleon. Ignoriert\n"
        "die Fähigkeit des Ziels."),
    [MOVE_G_MAX_WIND_RAGE] = COMPOUND_STRING(
        "G-Max-Krarmor. Entfernt\n"
        "Schutzwände der Gegner."),
    [MOVE_G_MAX_GRAVITAS] = COMPOUND_STRING(
        "G-Max-Maritellit. Erhöht 5\n"
        "Runden die Schwerkraft."),
    [MOVE_G_MAX_STONESURGE] = COMPOUND_STRING(
        "G-Max-Kamalm. Verstreut\n"
        "spitze Steine."),
    [MOVE_G_MAX_VOLCALITH] = COMPOUND_STRING(
        "{FONT_NARROW}G-Max-Montecarbo. Schadet 4\n"
        "Runden Nicht-Gestein."),
    [MOVE_G_MAX_TARTNESS] = COMPOUND_STRING(
        "G-Max-Drapfel. Senkt den\n"
        "Fluchtwert der Gegner."),
    [MOVE_G_MAX_SWEETNESS] = COMPOUND_STRING(
        "{FONT_NARROW}G-Max-Schlapfel. Heilt\n"
        "Statusprobleme der Partner."),
    [MOVE_G_MAX_SANDBLAST] = COMPOUND_STRING(
        "G-Max-Sanaconda. Fängt\n"
        "das Ziel im Sandsturm."),
    [MOVE_G_MAX_STUN_SHOCK] = COMPOUND_STRING(
        "G-Max-Riffex. Vergiftet\n"
        "oder paralysiert Gegner."),
    [MOVE_G_MAX_CENTIFERNO] = COMPOUND_STRING(
        "G-Max-Infernopod. Fängt\n"
        "das Ziel in Flammen."),
    [MOVE_G_MAX_SMITE] = COMPOUND_STRING(
        "G-Max-Silembrim. Verwirrt\n"
        "die Gegner."),
    [MOVE_G_MAX_SNOOZE] = COMPOUND_STRING(
        "G-Max-Olangaar. Schläfert\n"
        "das Ziel evtl. ein."),
    [MOVE_G_MAX_FINALE] = COMPOUND_STRING(
        "G-Max-Pokusan. Heilt die\n"
        "KP der Partner."),
    [MOVE_G_MAX_STEELSURGE] = COMPOUND_STRING(
        "G-Max-Patinaraja.\n"
        "Verstreut spitze Stacheln."),
    [MOVE_G_MAX_DEPLETION] = COMPOUND_STRING(
        "G-Max-Duraludon. Senkt die\n"
        "AP des Ziels."),
    [MOVE_ICE_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. greift mit einem eisigen Schlag an,\n"
        "der getroffene Gegner evtl. einfriert."),
    [MOVE_RAZOR_WIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Attacke, die über zwei Runden\n"
        "geht. Hohe Volltrefferquote."),
    [MOVE_BIND] = COMPOUND_STRING(
        "{FONT_NARROW}Umklammert und quetscht das\n"
        "Ziel über vier bis fünf Runden."),
    [MOVE_WRAP] = COMPOUND_STRING(
        "Umwickelt Gegner 2 - 5-mal\n"
        "mit Ranken o. Ä."),
    [MOVE_ACID] = COMPOUND_STRING(
        "{FONT_NARROWER}Versprüht ätzende Flüssigkeit, die evtl.\n"
        "die Spez.-Vert. der gegn. PKMN senkt."),
    [MOVE_SURF] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender greift mit einer\n"
        "gewaltigen Welle alles im Umkreis an."),
    [MOVE_ICE_BEAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. greift mit einem eisigen Strahl an,\n"
        "der getroffene Gegner evtl. einfriert."),
    [MOVE_BLIZZARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Schneesturm wütet, der\n"
        "gegnerische Pokémon einfrieren kann."),
    [MOVE_HYPER_BEAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Starke Attacke, die den Anwender\n"
        "zwingt, eine Runde auszusetzen."),
    [MOVE_LOW_KICK] = COMPOUND_STRING(
        "{FONT_NARROWER}Tritt, der Gegner umwirft und massigen\n"
        "Gegnern schweren Schaden zufügt."),
    [MOVE_GROWTH] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Körper wächst. Dadurch steigen\n"
        "Angriff und Spezial-Angriff."),
    [MOVE_FIRE_SPIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird für vier bis fünf Runden\n"
        "in einem Feuerkreis gefangen."),
    [MOVE_TELEPORT] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender kehrt augenblicklich an\n"
        "die Seite seines Trainers zurück."),
    [MOVE_CLAMP] = COMPOUND_STRING(
        "{FONT_NARROWER}Fängt u. quetscht das Ziel über 4 bis 5\n"
        "Rd. durch die harte Schale des Anw.."),
    [MOVE_POISON_GAS] = COMPOUND_STRING(
        "{FONT_NARROW}Hüllt gegnerische Pokémon in\n"
        "ein Gas ein, das sie vergiftet."),
    [MOVE_CONVERSION] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender wandelt seinen Typ in den\n"
        "Typ seiner ersten Attacke um."),
    [MOVE_COTTON_SPORE] = COMPOUND_STRING(
        "{FONT_NARROWER}Wattebäusche heften sich an das Ziel.\n"
        "Der Initiative-Wert sinkt stark."),
    [MOVE_SPITE] = COMPOUND_STRING(
        "{FONT_NARROW}AP der letzten Attacke des\n"
        "Zieles werden um 4 gesenkt."),
    [MOVE_POWDER_SNOW] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit Schnee, durch den gegn.\n"
        "PKMN evtl. eingefroren werden."),
    [MOVE_ENCORE] = COMPOUND_STRING(
        "{FONT_NARROW}Das Ziel wiederholt die letzte\n"
        "Attacke drei Runden lang."),
    [MOVE_CRUNCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Beißt mit scharfen Reißzähnen zu und\n"
        "senkt eventuell die Verteidigung."),
    [MOVE_WHIRLPOOL] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird für vier bis fünf Runden\n"
        "in einer Wasserhose gefangen."),
    [MOVE_UPROAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzeugt für zwei bis fünf Runden einen\n"
        "Aufruhr. Verhindert Schlaf."),
    [MOVE_STOCKPILE] = COMPOUND_STRING(
        "{FONT_NARROW}Lädt Kraft für später auf. Kann\n"
        "bis zu 3-mal eingesetzt werden."),
    [MOVE_HAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Hagelsturm für fünf Runden. Schadet\n"
        "allen außer Eis-Pokémon."),
    [MOVE_TAUNT] = COMPOUND_STRING(
        "{FONT_NARROWER}Bringt das Ziel in Rage. Dieses kann über\n"
        "drei Rd. hinweg nur noch angreifen."),
    [MOVE_KNOCK_OFF] = COMPOUND_STRING(
        "{FONT_NARROWER}Schlägt Gegner Item weg. Vereitelt so\n"
        "den Gebrauch während d. Kampfes."),
    [MOVE_TAIL_GLOW] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein blinkendes Licht, das den\n"
        "Spezial-Angriff drastisch erhöht."),
    [MOVE_MUD_SPORT] = COMPOUND_STRING(
        "{FONT_NARROW}Schwächt Elektro-Attacken für\n"
        "die Dauer von fünf Runden."),
    [MOVE_BLAST_BURN] = COMPOUND_STRING(
        "Starker Angriff. Angreifer\n"
        "muss eine Runde aussetzen."),
    [MOVE_HYDRO_CANNON] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird von einer Wasserkanone\n"
        "getroffen. Anw. setzt eine Runde aus."),
    [MOVE_SAND_TOMB] = COMPOUND_STRING(
        "{FONT_NARROW}Das Ziel leidet für vier bis\n"
        "fünf Runden in einer Sandhose."),
    [MOVE_SHEER_COLD] = COMPOUND_STRING(
        "Angriff mit Kälte, die das\n"
        "Ziel bei Erfolg besiegt."),
    [MOVE_FRENZY_PLANT] = COMPOUND_STRING(
        "{FONT_NARROWER}Mächtiger Angriff mit Ästen. Der\n"
        "Anwender muss eine Runde aussetzen."),
    [MOVE_WATER_SPORT] = COMPOUND_STRING(
        "{FONT_NARROWER}Schwächt Feuer-Attacken, solang der\n"
        "Anwender am Kampf teilnimmt."),
    [MOVE_TAILWIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}erzeugt{ZWS}einen{ZWS}Wirbelwind,{ZWS}der{ZWS}Init.\n"
        "aller{ZWS}PKMN{ZWS}im{ZWS}Team{ZWS}für{ZWS}vier{ZWS}Rd.{ZWS}steigert."),
    [MOVE_GIGA_IMPACT] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender rennt mit seiner\n"
        "ganzen Kraft gegen das Ziel an."),
    [MOVE_ICE_FANG] = COMPOUND_STRING(
        "Beißt mit eiskalten Zähnen\n"
        "zu. Friert eventuell ein."),
    [MOVE_ROCK_WRECKER] = COMPOUND_STRING(
        "{FONT_NARROW}Starker Angriff. Der Anwender\n"
        "setzt danach eine Runde aus."),
    [MOVE_ROAR_OF_TIME] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender attackiert mit einer Kraft,\n"
        "die selbst die Zeit verzerrt."),
    [MOVE_MAGMA_STORM] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird in einen Feuersog gezogen,\n"
        "der vier bis fünf Runden aktiv ist."),
    [MOVE_INCINERATE] = COMPOUND_STRING(
        "Verbrennt bestimmte\n"
        "Items des Ziels."),
    [MOVE_FELL_STINGER] = COMPOUND_STRING(
        "Besiegt er das Ziel, steigt\n"
        "der Angriff drastisch."),
    [MOVE_KINGS_SHIELD] = COMPOUND_STRING(
        "Schützt vor Schaden. Senkt\n"
        "bei Kontakt den Angriff."),
    [MOVE_INFESTATION] = COMPOUND_STRING(
        "Plagt und schädigt das Ziel\n"
        "vier bis fünf Runden."),
    [MOVE_AURORA_VEIL] = COMPOUND_STRING(
        "{FONT_NARROW}Schwächt alle Angriffe. Geht\n"
        "nur bei Hagel oder Schnee."),
    [MOVE_BOUNCY_BUBBLE] = COMPOUND_STRING(
        "Blubberblasen, die Schaden\n"
        "machen und KP rauben."),
    [MOVE_THUNDER_CAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird für vier bis fünf Runden\n"
        "in einem elektrischen Käfig gefangen."),
    [MOVE_FREEZING_GLARE] = COMPOUND_STRING(
        "Psycho-Kraft aus den\n"
        "Augen. Friert eventuell ein."),
    [MOVE_CHILLY_RECEPTION] = COMPOUND_STRING(
        "{FONT_NARROW}Ein schlechter Witz bringt\n"
        "Schnee. Der Anwender tauscht."),
    [MOVE_SNOWSCAPE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzeugt fünf Rd. lang Schnee. Dadurch\n"
        "wird die Vert. von Eis-PKMN erhöht."),
    [MOVE_MAX_HAILSTORM] = COMPOUND_STRING(
        "{FONT_NARROW}Eis-Dynamax-Attacke. Lässt es\n"
        "hageln oder schneien."),
    [MOVE_G_MAX_ONE_BLOW] = COMPOUND_STRING(
        "{FONT_NARROW}G-Dynamax-Attacke von Wulaosu.\n"
        "Ignoriert Dyna-Wall."),
    [MOVE_G_MAX_RAPID_FLOW] = COMPOUND_STRING(
        "{FONT_NARROW}G-Dynamax-Attacke von Wulaosu.\n"
        "Ignoriert Dyna-Wall."),
};

const u8 *const gTourmalineItemDescsDe[ITEMS_COUNT] =
{
    [ITEM_STRANGE_BALL] = COMPOUND_STRING(
        "ー"),
    [ITEM_POKE_BALL] = COMPOUND_STRING(
        "{FONT_NARROW}Damit fängst du wilde\n"
        "Pokémon. Das Design\n"
        "ähnelt einer Kapsel."),
    [ITEM_GREAT_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Ball mit guter\n"
        "Erfolgsquote. Dem Pokéball in\n"
        "allen Punkten überlegen."),
    [ITEM_ULTRA_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Ball mit hoher\n"
        "Erfolgsquote. Dem Superball in\n"
        "allen Punkten überlegen."),
    [ITEM_MASTER_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}extrem{ZWS}leistungsfähiger\n"
        "Ball,{ZWS}mit{ZWS}dem{ZWS}sich{ZWS}garantiert\n"
        "jedes{ZWS}wilde{ZWS}PKMN{ZWS}fangen{ZWS}lässt."),
    [ITEM_PREMIER_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein eher seltener Ball, der als\n"
        "Reminiszenz an irgendein\n"
        "Ereignis hergestellt wurde."),
    [ITEM_HEAL_BALL] = COMPOUND_STRING(
        "Ein heilender Ball.\n"
        "Heilt das gefangene\n"
        "Pokémon."),
    [ITEM_NET_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Ball, mit dem sich Wasser-\n"
        "und Käfer-Pokémon leichter\n"
        "fangen lassen."),
    [ITEM_NEST_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}etwas{ZWS}ungewöhnlicher{ZWS}Ball,\n"
        "mit{ZWS}dem{ZWS}sich{ZWS}Pokémon{ZWS}niedrigen\n"
        "Levels{ZWS}leichter{ZWS}fangen{ZWS}lassen."),
    [ITEM_DUSK_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein etwas ungewöhnlicher Ball,\n"
        "mit dem sich Pokémon in der\n"
        "Nacht leichter fangen lassen."),
    [ITEM_TIMER_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Ball, mit dem sich Pokémon\n"
        "umso leichter fangen lassen,\n"
        "je länger der Kampf dauert."),
    [ITEM_QUICK_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein ungewöhnlicher Ball, der zu\n"
        "Beginn eines Kampfes am\n"
        "wirkungsvollsten ist."),
    [ITEM_REPEAT_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein BALL, der für bereits\n"
        "gefangene Pokémon besser\n"
        "geeignet ist."),
    [ITEM_LUXURY_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein behaglicher BALL, der\n"
        "Pokémon veranlasst, nach dem\n"
        "Fang freundlicher zu werden."),
    [ITEM_LEVEL_BALL] = COMPOUND_STRING(
        "Besser gegen\n"
        "Pokémon mit\n"
        "niedrigerem Level."),
    [ITEM_LURE_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}Ball,{ZWS}mit{ZWS}dem{ZWS}sich{ZWS}Pokémon,\n"
        "die{ZWS}auf{ZWS}oder{ZWS}im{ZWS}Wasser{ZWS}leben,\n"
        "leichter{ZWS}fangen{ZWS}lassen."),
    [ITEM_MOON_BALL] = COMPOUND_STRING(
        "{FONT_NARROW}Besser gegen Pokémon,\n"
        "die sich mit Mondstein\n"
        "entwickeln."),
    [ITEM_FRIEND_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein besonderer Ball, der die\n"
        "Sympathie von gefangenen\n"
        "PKMN sofort ansteigen lässt."),
    [ITEM_LOVE_BALL] = COMPOUND_STRING(
        "Besser gegen\n"
        "Pokémon des anderen\n"
        "Geschlechts."),
    [ITEM_FAST_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}Ball,{ZWS}mit{ZWS}dem{ZWS}sich{ZWS}Pokémon,\n"
        "die{ZWS}schnell{ZWS}weglaufen,{ZWS}leichter\n"
        "fangen{ZWS}lassen."),
    [ITEM_HEAVY_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}Ball,{ZWS}der{ZWS}sich{ZWS}besonders{ZWS}gut\n"
        "eignet,{ZWS}um{ZWS}PKMN{ZWS}mit{ZWS}hohem\n"
        "Körpergewicht{ZWS}zu{ZWS}fangen."),
    [ITEM_SAFARI_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Ball, der nur im Großmoor\n"
        "eingesetzt wird. Er besticht\n"
        "durch sein Tarnfarbenmuster."),
    [ITEM_SPORT_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein besonderer Ball, der beim\n"
        "Käferturnier der\n"
        "Johto-Region eingesetzt wird."),
    [ITEM_PARK_BALL] = COMPOUND_STRING(
        "Ein Ball, der nur im\n"
        "Park der Freunde\n"
        "eingesetzt wird."),
    [ITEM_BEAST_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein etwas ungewöhnlicher Ball,\n"
        "mit dem sich Pokémon nur\n"
        "schwer fangen lassen."),
    [ITEM_CHERISH_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein seltener Ball, der als\n"
        "Reminiszenz an irgendein\n"
        "Ereignis hergestellt wurde."),
    [ITEM_POTION] = COMPOUND_STRING(
        "{FONT_NARROW}Hilft bei Wunden. Füllt\n"
        "die KP eines Pokémon um\n"
        "20 Punkte auf."),
    [ITEM_MAX_POTION] = COMPOUND_STRING(
        "{FONT_NARROW}Hilft bei Wunden. Füllt\n"
        "die KP eines Pokémon\n"
        "wieder vollständig auf."),
    [ITEM_FULL_RESTORE] = COMPOUND_STRING(
        "{FONT_NARROWER}Füllt die KP eines Pokémon\n"
        "wieder vollständig auf und\n"
        "behebt alle Statusprobleme."),
    [ITEM_REVIVE] = COMPOUND_STRING(
        "{FONT_NARROW}Belebt ein Pokémon und\n"
        "füllt dessen KP zur\n"
        "Hälfte wieder auf."),
    [ITEM_MAX_REVIVE] = COMPOUND_STRING(
        "{FONT_NARROW}Belebt ein Pokémon und\n"
        "füllt die KP vollständig\n"
        "wieder auf."),
    [ITEM_MOOMOO_MILK] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine{ZWS}äußerst{ZWS}nährstoffreiche\n"
        "Milch,{ZWS}die{ZWS}die{ZWS}KP{ZWS}eines{ZWS}Pokémon\n"
        "um{ZWS}100{ZWS}Punkte{ZWS}auffüllt."),
    [ITEM_HEAL_POWDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein bitteres medizinisches\n"
        "Pulver, das alle Statusprobl.\n"
        "eines PKMN behebt."),
    [ITEM_REVIVAL_HERB] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein bitteres Kraut, das\n"
        "besiegte Pokémon belebt und\n"
        "die KP vollständig auffüllt."),
    [ITEM_ANTIDOTE] = COMPOUND_STRING(
        "Ein Spray, das ein\n"
        "Pokémon von\n"
        "Vergiftungen heilt."),
    [ITEM_PARALYZE_HEAL] = COMPOUND_STRING(
        "Ein Spray, das ein\n"
        "Pokémon von\n"
        "Paralyse heilt."),
    [ITEM_BURN_HEAL] = COMPOUND_STRING(
        "Ein Spray, das ein\n"
        "Pokémon von\n"
        "Verbrennungen heilt."),
    [ITEM_AWAKENING] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Spray, das ein\n"
        "schläfriges Pokémon\n"
        "wieder munter macht."),
    [ITEM_FULL_HEAL] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Spray, das alle\n"
        "Statusprobleme eines\n"
        "Pokémon behebt."),
    [ITEM_ETHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Füllt die AP einer\n"
        "ausgewählten Attacke eines\n"
        "Pokémon um 10 Punkte auf."),
    [ITEM_MAX_ETHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Füllt die AP einer\n"
        "ausgewählten Attacke eines\n"
        "Pokémon vollständig auf."),
    [ITEM_ELIXIR] = COMPOUND_STRING(
        "{FONT_NARROW}Füllt die AP aller\n"
        "Attacken eines Pokémon\n"
        "um 10 Punkte auf."),
    [ITEM_MAX_ELIXIR] = COMPOUND_STRING(
        "{FONT_NARROW}Füllt die AP aller\n"
        "Attacken eines Pokémon\n"
        "vollständig auf."),
    [ITEM_BERRY_JUICE] = COMPOUND_STRING(
        "{FONT_NARROWER}100 %iger Fruchtsaft, aus\n"
        "Beeren gekeltert. Er stellt 20\n"
        "KP eines Pokémon wieder her."),
    [ITEM_SACRED_ASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Belebt u. erfrischt alle\n"
        "besiegten PKMN u. füllt deren\n"
        "KP wieder vollständig auf."),
    [ITEM_SWEET_HEART] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein süßer Schokosnack, der\n"
        "die KP eines Pokémon um 20\n"
        "Punkte auffüllt."),
    [ITEM_MAX_HONEY] = COMPOUND_STRING(
        "Belebt ein besiegtes\n"
        "Pokémon mit allen KP\n"
        "wieder."),
    [ITEM_PEWTER_CRUNCHIES] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine{ZWS}berühmte{ZWS}Knabberei{ZWS}aus\n"
        "Marmoria{ZWS}City.{ZWS}Behebt{ZWS}alle\n"
        "Statusprobleme{ZWS}eines{ZWS}Pokémon."),
    [ITEM_RAGE_CANDY_BAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Spezialität aus Mahagonia\n"
        "City, die alle Statusprobleme\n"
        "eines Pokémon heilt."),
    [ITEM_LAVA_COOKIE] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Spezialität aus Bad\n"
        "Lavastadt, die alle\n"
        "Statusprobl. eines PKMN heilt."),
    [ITEM_OLD_GATEAU] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine{ZWS}unbekannte{ZWS}Spezialität.{ZWS}Sie\n"
        "behebt{ZWS}alle{ZWS}Statusprobleme\n"
        "eines{ZWS}Pokémon."),
    [ITEM_CASTELIACONE] = COMPOUND_STRING(
        "{FONT_NARROWER}Dieses Eis ist eine Spezialität\n"
        "aus Stratos City. Es behebt\n"
        "alle Statusprobl. eines PKMN."),
    [ITEM_LUMIOSE_GALETTE] = COMPOUND_STRING(
        "Spezialität aus\n"
        "Illumina. Heilt alle\n"
        "Statusprobleme."),
    [ITEM_SHALOUR_SABLE] = COMPOUND_STRING(
        "Spezialität aus\n"
        "Yantara. Heilt alle\n"
        "Statusprobleme."),
    [ITEM_BIG_MALASADA] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Spezialität aus Alola, die\n"
        "alle Statusprobleme eines\n"
        "Pokémon heilt."),
    [ITEM_HP_UP] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein gehaltvolles Getränk, das\n"
        "die KP-Basispunkte eines\n"
        "Pokémon dauerhaft erhöht."),
    [ITEM_PROTEIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein gehaltvolles Getränk, das\n"
        "die Angriffs-Basispunkte\n"
        "eines PKMN dauerhaft erhöht."),
    [ITEM_IRON] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein gehaltvolles Getränk, das\n"
        "die Vert.s- Basispunkte eines\n"
        "PKMN dauerhaft erhöht."),
    [ITEM_CALCIUM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein gehaltvolles Getränk, das\n"
        "die Spez.-Angr.s- Basispunkte\n"
        "eines PKMN dauerhaft erhöht."),
    [ITEM_ZINC] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein gehaltvolles Getränk, das\n"
        "die Spez.-Vert.s- Basispunkte\n"
        "eines PKMN dauerhaft erhöht."),
    [ITEM_CARBOS] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein gehaltvolles Getränk, das\n"
        "die Init.-Basispunkte eines\n"
        "PKMN dauerhaft erhöht."),
    [ITEM_PP_UP] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht die maximale\n"
        "Anzahl der AP einer\n"
        "Attacke eines Pokémon."),
    [ITEM_PP_MAX] = COMPOUND_STRING(
        "Maximiert die Anzahl\n"
        "der AP einer Attacke\n"
        "eines Pokémon."),
    [ITEM_HEALTH_FEATHER] = COMPOUND_STRING(
        "Erhöht den\n"
        "KP-Basiswert eines\n"
        "Pokémon."),
    [ITEM_MUSCLE_FEATHER] = COMPOUND_STRING(
        "Erhöht den\n"
        "Angriffs-Basiswert\n"
        "eines Pokémon."),
    [ITEM_RESIST_FEATHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Schenkt{ZWS}man{ZWS}einem{ZWS}PKMN{ZWS}dieses\n"
        "Item,{ZWS}wird{ZWS}dessen{ZWS}Vert.s-Wert\n"
        "dauerhaft{ZWS}erhöht."),
    [ITEM_GENIUS_FEATHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Schenkt man einem PKMN\n"
        "dieses Item, wird dessen\n"
        "Spez.-Angr. dauerhaft erhöht."),
    [ITEM_CLEVER_FEATHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Schenkt man einem PKMN\n"
        "dieses Item, wird dessen\n"
        "Spez.-Vert. dauerhaft erhöht."),
    [ITEM_SWIFT_FEATHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Schenkt man einem PKMN\n"
        "dieses Item, wird dessen\n"
        "Init.-Wert dauerhaft erhöht."),
    [ITEM_ABILITY_CAPSULE] = COMPOUND_STRING(
        "Tauscht die\n"
        "Fähigkeit eines\n"
        "Pokémon."),
    [ITEM_ABILITY_PATCH] = COMPOUND_STRING(
        "Ändert die Fähigkeit\n"
        "in eine seltene\n"
        "Fähigkeit."),
    [ITEM_LONELY_MINT] = COMPOUND_STRING(
        "Der Duft erhöht den\n"
        "Angriff und senkt\n"
        "die Vert.."),
    [ITEM_ADAMANT_MINT] = COMPOUND_STRING(
        "Der Duft erhöht den\n"
        "Angriff und senkt\n"
        "den Spez.-Angr.."),
    [ITEM_NAUGHTY_MINT] = COMPOUND_STRING(
        "Der Duft erhöht den\n"
        "Angriff und senkt\n"
        "die Spez.-Vert.."),
    [ITEM_BRAVE_MINT] = COMPOUND_STRING(
        "Der Duft erhöht den\n"
        "Angriff und senkt\n"
        "die Init.."),
    [ITEM_BOLD_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Vert. und senkt den\n"
        "Angriff."),
    [ITEM_IMPISH_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Vert. und senkt den\n"
        "Spez.-Angr.."),
    [ITEM_LAX_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Vert. und senkt die\n"
        "Spez.-Vert.."),
    [ITEM_RELAXED_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Vert. und senkt die\n"
        "Init.."),
    [ITEM_MODEST_MINT] = COMPOUND_STRING(
        "Der Duft erhöht den\n"
        "Spez.-Angr. und\n"
        "senkt den Angriff."),
    [ITEM_MILD_MINT] = COMPOUND_STRING(
        "Der Duft erhöht den\n"
        "Spez.-Angr. und\n"
        "senkt die Vert.."),
    [ITEM_RASH_MINT] = COMPOUND_STRING(
        "{FONT_NARROW}Der Duft erhöht den\n"
        "Spez.-Angr. und senkt\n"
        "die Spez.-Vert.."),
    [ITEM_QUIET_MINT] = COMPOUND_STRING(
        "Der Duft erhöht den\n"
        "Spez.-Angr. und\n"
        "senkt die Init.."),
    [ITEM_CALM_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Spez.-Vert. und\n"
        "senkt den Angriff."),
    [ITEM_GENTLE_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Spez.-Vert. und\n"
        "senkt die Vert.."),
    [ITEM_CAREFUL_MINT] = COMPOUND_STRING(
        "{FONT_NARROW}Der Duft erhöht die\n"
        "Spez.-Vert. und senkt\n"
        "den Spez.-Angr.."),
    [ITEM_SASSY_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Spez.-Vert. und\n"
        "senkt die Init.."),
    [ITEM_TIMID_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Init. und senkt den\n"
        "Angriff."),
    [ITEM_HASTY_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Init. und senkt die\n"
        "Vert.."),
    [ITEM_JOLLY_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Init. und senkt den\n"
        "Spez.-Angr.."),
    [ITEM_NAIVE_MINT] = COMPOUND_STRING(
        "Der Duft erhöht die\n"
        "Init. und senkt die\n"
        "Spez.-Vert.."),
    [ITEM_SERIOUS_MINT] = COMPOUND_STRING(
        "Der Duft lässt alle\n"
        "Werte gleichmäßig\n"
        "wachsen."),
    [ITEM_RARE_CANDY] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein energiereiches Bonbon, das\n"
        "den Level eines Pokémon\n"
        "dauerhaft um 1 erhöht."),
    [ITEM_EXP_CANDY_XS] = COMPOUND_STRING(
        "Gibt einem Pokémon\n"
        "sehr wenige\n"
        "E.-Punkte."),
    [ITEM_EXP_CANDY_S] = COMPOUND_STRING(
        "Gibt einem Pokémon\n"
        "wenige E.-Punkte."),
    [ITEM_EXP_CANDY_M] = COMPOUND_STRING(
        "Gibt einem Pokémon\n"
        "einige E.-Punkte."),
    [ITEM_EXP_CANDY_L] = COMPOUND_STRING(
        "Gibt einem Pokémon\n"
        "viele E.-Punkte."),
    [ITEM_EXP_CANDY_XL] = COMPOUND_STRING(
        "Gibt einem Pokémon\n"
        "sehr viele E.-Punkte."),
    [ITEM_DYNAMAX_CANDY] = COMPOUND_STRING(
        "Erhöht das\n"
        "Dynamax-Level eines\n"
        "Pokémon um eins."),
    [ITEM_BLUE_FLUTE] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Spielzeugflöte aus blauem\n"
        "Glas. Weckt ein schlafendes\n"
        "Pokémon auf."),
    [ITEM_YELLOW_FLUTE] = COMPOUND_STRING(
        "Eine Spielzeugflöte\n"
        "aus gelbem Glas.\n"
        "Heilt Verwirrung."),
    [ITEM_RED_FLUTE] = COMPOUND_STRING(
        "Eine Spielzeugflöte\n"
        "aus rotem Glas. Heilt\n"
        "Anziehung."),
    [ITEM_BLACK_FLUTE] = COMPOUND_STRING(
        "Eine Spielzeugflöte\n"
        "aus schwarzem Glas."),
    [ITEM_WHITE_FLUTE] = COMPOUND_STRING(
        "Eine Spielzeugflöte\n"
        "aus weißem Glas."),
    [ITEM_REPEL] = COMPOUND_STRING(
        "Hält für kurze Zeit\n"
        "schwache wilde\n"
        "Pokémon ab."),
    [ITEM_SUPER_REPEL] = COMPOUND_STRING(
        "{FONT_NARROWER}Hält schwache wilde Pokémon\n"
        "ab. Wirkt länger als das Item\n"
        "Schutz."),
    [ITEM_MAX_REPEL] = COMPOUND_STRING(
        "{FONT_NARROWER}Hält schwache wilde Pokémon\n"
        "ab. Wirkt länger als das Item\n"
        "Superschutz."),
    [ITEM_LURE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Parfüm, das für kurze\n"
        "Zeit vermehrt seltene\n"
        "Pokémon erscheinen lässt."),
    [ITEM_SUPER_LURE] = COMPOUND_STRING(
        "Lockt 200 Schritte\n"
        "lang mehr Pokémon\n"
        "an."),
    [ITEM_MAX_LURE] = COMPOUND_STRING(
        "Lockt 250 Schritte\n"
        "lang mehr Pokémon\n"
        "an."),
    [ITEM_ESCAPE_ROPE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein langes, festes Seil, das die\n"
        "sofortige Flucht aus Höhlen\n"
        "oder Ähnlichem ermöglicht."),
    [ITEM_DIRE_HIT] = COMPOUND_STRING(
        "Hebt die\n"
        "Volltrefferquote\n"
        "für einen Kampf."),
    [ITEM_GUARD_SPEC] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine mögliche Wertänderung\n"
        "der PKMN im Team wird für 5\n"
        "Rd. verhindert."),
    [ITEM_POKE_DOLL] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine hübsche Puppe. Sie\n"
        "ermöglicht die Flucht im\n"
        "Kampf gegen wilde Pokémon."),
    [ITEM_FLUFFY_TAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein hübsches Item. Es\n"
        "ermöglicht die Flucht im\n"
        "Kampf gegen wilde Pokémon."),
    [ITEM_POKE_TOY] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein hübscher Wedel. Er\n"
        "ermöglicht die Flucht im\n"
        "Kampf gegen wilde Pokémon."),
    [ITEM_MAX_MUSHROOMS] = COMPOUND_STRING(
        "Pilze, die in einem\n"
        "Kampf alle Werte\n"
        "erhöhen."),
    [ITEM_BOTTLE_CAP] = COMPOUND_STRING(
        "Ein schöner, silbern\n"
        "glänzender\n"
        "Kronkorken."),
    [ITEM_GOLD_BOTTLE_CAP] = COMPOUND_STRING(
        "Ein schöner, golden\n"
        "glänzender\n"
        "Kronkorken."),
    [ITEM_NUGGET] = COMPOUND_STRING(
        "Ein Barren aus pu-\n"
        "rem Gold, der von\n"
        "großem Wert ist."),
    [ITEM_BIG_NUGGET] = COMPOUND_STRING(
        "Ein großer\n"
        "Goldklumpen. Bringt\n"
        "viel Geld ein."),
    [ITEM_TINY_MUSHROOM] = COMPOUND_STRING(
        "Ein kleiner und\n"
        "seltener Pilz, der\n"
        "seine Liebhaber hat."),
    [ITEM_BIG_MUSHROOM] = COMPOUND_STRING(
        "Ein großer und\n"
        "seltener Pilz, der\n"
        "seine Liebhaber hat."),
    [ITEM_BALM_MUSHROOM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein seltener Pilz, der ein\n"
        "angenehmes Aroma verbreitet.\n"
        "Er ist von großem Wert."),
    [ITEM_PEARL] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine relativ kleine Perle, die in\n"
        "schönem Silber funkelt. Sie ist\n"
        "von geringem Wert."),
    [ITEM_BIG_PEARL] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine relativ große Perle, die\n"
        "in schönem Silber funkelt. Sie\n"
        "ist von hohem Wert."),
    [ITEM_PEARL_STRING] = COMPOUND_STRING(
        "{FONT_NARROWER}Große Perlen, die in schönem\n"
        "Silber funkeln. Können für viel\n"
        "Geld verkauft werden."),
    [ITEM_STARDUST] = COMPOUND_STRING(
        "{FONT_NARROWER}Schöner, roter Sand, der sich\n"
        "seidenweich anfühlt. Kann für\n"
        "wenig Geld verkauft werden."),
    [ITEM_STAR_PIECE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein schöner, roter Edelstein,\n"
        "der einen hohen Preis erzielen\n"
        "kann."),
    [ITEM_COMET_SHARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kometensplitter, der aus\n"
        "dem All herabgefallen ist. Kann\n"
        "für viel Geld verkauft werden."),
    [ITEM_SHOAL_SALT] = COMPOUND_STRING(
        "{FONT_NARROW}Reine Salzkristalle, die\n"
        "du in der Küstenhöhle\n"
        "gefunden hast."),
    [ITEM_SHOAL_SHELL] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine hübsche Muschelschale,\n"
        "die du in der Küstenhöhle\n"
        "gefunden hast."),
    [ITEM_RED_SHARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine{ZWS}rote{ZWS}Scherbe{ZWS}eines{ZWS}antiken\n"
        "Werkzeugs,{ZWS}das{ZWS}vor{ZWS}langer{ZWS}Zeit\n"
        "angefertigt{ZWS}wurde."),
    [ITEM_BLUE_SHARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine{ZWS}blaue{ZWS}Scherbe{ZWS}eines\n"
        "antiken{ZWS}Werkzeugs,{ZWS}das{ZWS}vor\n"
        "langer{ZWS}Zeit{ZWS}angefertigt{ZWS}wurde."),
    [ITEM_YELLOW_SHARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine{ZWS}gelbe{ZWS}Scherbe{ZWS}eines\n"
        "antiken{ZWS}Werkzeugs,{ZWS}das{ZWS}vor\n"
        "langer{ZWS}Zeit{ZWS}angefertigt{ZWS}wurde."),
    [ITEM_GREEN_SHARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine{ZWS}grüne{ZWS}Scherbe{ZWS}eines\n"
        "antiken{ZWS}Werkzeugs,{ZWS}das{ZWS}vor\n"
        "langer{ZWS}Zeit{ZWS}angefertigt{ZWS}wurde."),
    [ITEM_HEART_SCALE] = COMPOUND_STRING(
        "Hübsche Schuppe,\n"
        "höchst begehrt bei\n"
        "Sammlern."),
    [ITEM_HONEY] = COMPOUND_STRING(
        "{FONT_NARROWER}Süß duftender Honig, den\n"
        "Pokémon gesammelt haben. Er\n"
        "ist von geringem Wert."),
    [ITEM_RARE_BONE] = COMPOUND_STRING(
        "{FONT_NARROWER}Dieser Knochen erfreut jeden\n"
        "Pokémon-Archäologen. Er ist\n"
        "von hohem Wert."),
    [ITEM_ODD_KEYSTONE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem rätselhaften Stein\n"
        "kann man violett leuchtende\n"
        "Geisterlichter einsammeln."),
    [ITEM_PRETTY_FEATHER] = COMPOUND_STRING(
        "Eine ganz normale\n"
        "Feder, die rein gar\n"
        "nichts bewirkt."),
    [ITEM_RELIC_COPPER] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine alte Kupfermünze. Die\n"
        "Währung einer gut 3000 Jahre\n"
        "alten Kultur."),
    [ITEM_RELIC_SILVER] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine alte Silbermünze. Die\n"
        "Währung einer gut 3000 Jahre\n"
        "alten Kultur."),
    [ITEM_RELIC_GOLD] = COMPOUND_STRING(
        "{FONT_NARROW}Eine alte Goldmünze. Die\n"
        "Währung einer gut 3000\n"
        "Jahre alten Kultur."),
    [ITEM_RELIC_VASE] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Vase, angefertigt\n"
        "von einer gut 3000\n"
        "Jahre alten Kultur."),
    [ITEM_RELIC_BAND] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Armreif, angefertigt von\n"
        "einer gut 3000 Jahre alten\n"
        "Kultur."),
    [ITEM_RELIC_STATUE] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Statue, angefertigt von\n"
        "einer gut 3000 Jahre alten\n"
        "Kultur."),
    [ITEM_RELIC_CROWN] = COMPOUND_STRING(
        "{FONT_NARROWER}Die Krone eines Königs,\n"
        "angefertigt von einer gut\n"
        "3000 Jahre alten Kultur."),
    [ITEM_STRANGE_SOUVENIR] = COMPOUND_STRING(
        "Ein Schmuckstück\n"
        "mit einem Pokémon\n"
        "aus Alola."),
    [ITEM_HELIX_FOSSIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Fossil eines uralten PKMN,\n"
        "das in der Tiefsee lebte. Es\n"
        "ähnelt einer Muschelschale."),
    [ITEM_DOME_FOSSIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Fossil eines antiken PKMN,\n"
        "das am Meeresgrund lebte. Es\n"
        "sieht wie ein Panzer aus."),
    [ITEM_OLD_AMBER] = COMPOUND_STRING(
        "Bernstein mit den\n"
        "Genen eines antiken\n"
        "PKMN."),
    [ITEM_ROOT_FOSSIL] = COMPOUND_STRING(
        "Fossil eines ural-\n"
        "ten Pokémon, das in\n"
        "der Tiefsee lebte."),
    [ITEM_CLAW_FOSSIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Fossil eines uralten PKMN,\n"
        "das in der Tiefsee lebte. Es\n"
        "sieht wie eine Klaue aus."),
    [ITEM_ARMOR_FOSSIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Fossil eines uralten PKMN,\n"
        "das an Land lebte. Es sieht\n"
        "wie ein Schlüsselbein aus."),
    [ITEM_SKULL_FOSSIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Fossil eines uralten\n"
        "Pokémon, das an Land lebte.\n"
        "Es sieht wie ein Schädel aus."),
    [ITEM_COVER_FOSSIL] = COMPOUND_STRING(
        "Teil vom Rücken\n"
        "eines uralten\n"
        "Meeres-Pokémon."),
    [ITEM_PLUME_FOSSIL] = COMPOUND_STRING(
        "Teil vom Flügel eines\n"
        "uralten\n"
        "Himmels-Pokémon."),
    [ITEM_JAW_FOSSIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Fossil eines uralten PKMN,\n"
        "das an Land lebte. Es sieht\n"
        "wie ein Kieferknochen aus."),
    [ITEM_SAIL_FOSSIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Fossil eines uralten\n"
        "Pokémon, das an Land lebte.\n"
        "Es sieht wie eine Flosse aus."),
    [ITEM_FOSSILIZED_BIRD] = COMPOUND_STRING(
        "Fossil eines uralten,\n"
        "fliegenden Pokémon."),
    [ITEM_FOSSILIZED_FISH] = COMPOUND_STRING(
        "Fossil eines uralten\n"
        "Pokémon aus dem\n"
        "Meer."),
    [ITEM_FOSSILIZED_DRAKE] = COMPOUND_STRING(
        "Fossil eines uralten\n"
        "Pokémon vom Land."),
    [ITEM_FOSSILIZED_DINO] = COMPOUND_STRING(
        "Fossil eines uralten\n"
        "Pokémon aus dem\n"
        "Meer."),
    [ITEM_GROWTH_MULCH] = COMPOUND_STRING(
        "{FONT_NARROWER}In Regionen, wo man Beeren\n"
        "anbaut, mengt man ihn unter\n"
        "weiche Lehmerde."),
    [ITEM_DAMP_MULCH] = COMPOUND_STRING(
        "{FONT_NARROWER}In Regionen, wo man Beeren\n"
        "anbaut, mengt man ihn unter\n"
        "weiche Lehmerde."),
    [ITEM_STABLE_MULCH] = COMPOUND_STRING(
        "{FONT_NARROWER}In Regionen, wo man Beeren\n"
        "anbaut, mengt man ihn unter\n"
        "weiche Lehmerde."),
    [ITEM_GOOEY_MULCH] = COMPOUND_STRING(
        "{FONT_NARROWER}In Regionen, wo man Beeren\n"
        "anbaut, mengt man ihn unter\n"
        "weiche Lehmerde."),
    [ITEM_RICH_MULCH] = COMPOUND_STRING(
        "Dünger für Beeren.\n"
        "Erhöht die Ernte."),
    [ITEM_SURPRISE_MULCH] = COMPOUND_STRING(
        "Dünger für Beeren.\n"
        "Sorgt für\n"
        "Mutationen."),
    [ITEM_BOOST_MULCH] = COMPOUND_STRING(
        "Dünger. Gießen\n"
        "erhöht die\n"
        "Beeren-Ernte."),
    [ITEM_AMAZE_MULCH] = COMPOUND_STRING(
        "Dünger mit allen\n"
        "Effekten der\n"
        "anderen Mulche."),
    [ITEM_RED_APRICORN] = COMPOUND_STRING(
        "Eine rote Aprikoko.\n"
        "Sie verströmt einen\n"
        "stechenden Geruch."),
    [ITEM_BLUE_APRICORN] = COMPOUND_STRING(
        "Eine blaue Aprikoko.\n"
        "Sie verströmt einen\n"
        "unreifen Geruch."),
    [ITEM_YELLOW_APRICORN] = COMPOUND_STRING(
        "Eine gelbe Aprikoko.\n"
        "Sie verströmt einen\n"
        "frischen Geruch."),
    [ITEM_GREEN_APRICORN] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine grüne Aprikoko. Sie\n"
        "verströmt einen seltsam\n"
        "aromatischen Geruch."),
    [ITEM_PINK_APRICORN] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine pinkfarbene Aprikoko. Sie\n"
        "verströmt einen süßen und\n"
        "appetitanregenden Geruch."),
    [ITEM_WHITE_APRICORN] = COMPOUND_STRING(
        "Eine weiße Aprikoko.\n"
        "Sie riecht nach\n"
        "überhaupt nichts."),
    [ITEM_BLACK_APRICORN] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine schwarze Aprikoko. Sie\n"
        "verströmt einen\n"
        "unbeschreiblichen Geruch."),
    [ITEM_WISHING_PIECE] = COMPOUND_STRING(
        "{FONT_NARROWER}Wirft man ihn in ein\n"
        "Pokémon-Nest, taucht ein\n"
        "Dynamax-Pokémon auf."),
    [ITEM_GALARICA_TWIG] = COMPOUND_STRING(
        "Ein Zweig des\n"
        "Galarnuss-Baums aus\n"
        "Galar."),
    [ITEM_ARMORITE_ORE] = COMPOUND_STRING(
        "Seltenes Erz von der\n"
        "Insel der Rüstung."),
    [ITEM_DYNITE_ORE] = COMPOUND_STRING(
        "Geheimnisvolles Erz\n"
        "aus dem Dyna-Nest."),
    [ITEM_ORANGE_MAIL] = COMPOUND_STRING(
        "BRIEF (Tragen) mit\n"
        "ZIGZACHS- Aufdruck."),
    [ITEM_HARBOR_MAIL] = COMPOUND_STRING(
        "BRIEF (Tragen) mit\n"
        "WINGULL- Aufdruck."),
    [ITEM_GLITTER_MAIL] = COMPOUND_STRING(
        "BRIEF (Tragen) mit\n"
        "PIKACHU- Aufdruck."),
    [ITEM_MECH_MAIL] = COMPOUND_STRING(
        "BRIEF (Tragen) mit\n"
        "MAGNETILO-\n"
        "Aufdruck."),
    [ITEM_WOOD_MAIL] = COMPOUND_STRING(
        "BRIEF (Tragen) mit\n"
        "BUMMELZ- Aufdruck."),
    [ITEM_WAVE_MAIL] = COMPOUND_STRING(
        "BRIEF (Tragen) mit\n"
        "WAILMER- Aufdruck."),
    [ITEM_BEAD_MAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein BRIEF, der von einem PKMN\n"
        "getragen werden kann u. als\n"
        "Aufdruck den Träger hat."),
    [ITEM_SHADOW_MAIL] = COMPOUND_STRING(
        "BRIEF (Tragen) mit\n"
        "ZWIRRLICHT-\n"
        "Aufdruck."),
    [ITEM_TROPIC_MAIL] = COMPOUND_STRING(
        "BRIEF (Tragen) mit\n"
        "BLUBELLA- Aufdruck."),
    [ITEM_DREAM_MAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein BRIEF, der von einem PKMN\n"
        "getragen werden kann u. als\n"
        "Aufdruck den Träger hat."),
    [ITEM_FAB_MAIL] = COMPOUND_STRING(
        "BRIEF (Tragen) mit\n"
        "edlem Aufdruck."),
    [ITEM_RETRO_MAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}BRIEF mit dem Aufdruck\n"
        "dreier niedlicher, possierlicher\n"
        "Pokémon-Gesichter."),
    [ITEM_FIRE_STONE] = COMPOUND_STRING(
        "Löst bei bestimm-\n"
        "ten Pokémon die\n"
        "Entwicklung aus."),
    [ITEM_WATER_STONE] = COMPOUND_STRING(
        "Löst bei bestimm-\n"
        "ten Pokémon die\n"
        "Entwicklung aus."),
    [ITEM_THUNDER_STONE] = COMPOUND_STRING(
        "Löst bei bestimm-\n"
        "ten Pokémon die\n"
        "Entwicklung aus."),
    [ITEM_LEAF_STONE] = COMPOUND_STRING(
        "Löst bei bestimm-\n"
        "ten Pokémon die\n"
        "Entwicklung aus."),
    [ITEM_ICE_STONE] = COMPOUND_STRING(
        "Entwickelt\n"
        "bestimmte Pokémon."),
    [ITEM_SUN_STONE] = COMPOUND_STRING(
        "Löst bei bestimm-\n"
        "ten Pokémon die\n"
        "Entwicklung aus."),
    [ITEM_MOON_STONE] = COMPOUND_STRING(
        "Löst bei bestimm-\n"
        "ten Pokémon die\n"
        "Entwicklung aus."),
    [ITEM_SHINY_STONE] = COMPOUND_STRING(
        "{FONT_NARROWER}Dieser{ZWS}besondere,{ZWS}hell\n"
        "leuchtende{ZWS}Stein{ZWS}hilft{ZWS}manchen\n"
        "Pokémon{ZWS}bei{ZWS}ihrer{ZWS}Entwicklung."),
    [ITEM_DUSK_STONE] = COMPOUND_STRING(
        "{FONT_NARROWER}Dieser besondere, düstere\n"
        "Stein hilft manchen Pokémon\n"
        "bei ihrer Entwicklung."),
    [ITEM_DAWN_STONE] = COMPOUND_STRING(
        "{FONT_NARROWER}Dieser besondere, glitzernde\n"
        "Stein hilft manchen Pokémon\n"
        "bei ihrer Entwicklung."),
    [ITEM_SWEET_APPLE] = COMPOUND_STRING(
        "Ein süßer Apfel, der\n"
        "bestimmte Pokémon\n"
        "entwickelt."),
    [ITEM_TART_APPLE] = COMPOUND_STRING(
        "Ein saurer Apfel, der\n"
        "bestimmte Pokémon\n"
        "entwickelt."),
    [ITEM_CRACKED_POT] = COMPOUND_STRING(
        "{FONT_NARROW}Eine kaputte Teekanne.\n"
        "Entwickelt bestimmte\n"
        "Pokémon."),
    [ITEM_CHIPPED_POT] = COMPOUND_STRING(
        "Eine angeschlagene\n"
        "Kanne. Entwickelt\n"
        "bestimmte Pokémon."),
    [ITEM_GALARICA_CUFF] = COMPOUND_STRING(
        "Ein Armreif, der\n"
        "Galar-Flegmon\n"
        "glücklich macht."),
    [ITEM_GALARICA_WREATH] = COMPOUND_STRING(
        "Ein Kranz, der\n"
        "Galar-Flegmon\n"
        "glücklich macht."),
    [ITEM_DRAGON_SCALE] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine dicke und starke Haut.\n"
        "Drachen-Pokémon tragen\n"
        "dieses Item eventuell bei sich."),
    [ITEM_UPGRADE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein durchsichtiges Gerät. Es\n"
        "enthält alle möglichen Daten.\n"
        "Hergestellt von Silph Co."),
    [ITEM_PROTECTOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}schützendes{ZWS}Item.{ZWS}Steif\n"
        "und{ZWS}schwer.{ZWS}Das{ZWS}Lieblingsstück\n"
        "eines{ZWS}bestimmten{ZWS}Pokémon."),
    [ITEM_ELECTIRIZER] = COMPOUND_STRING(
        "Eine Kiste voller\n"
        "Elektro-Energie. Ein\n"
        "Pokémon mag sie."),
    [ITEM_MAGMARIZER] = COMPOUND_STRING(
        "Eine Kiste voller\n"
        "Magma-Energie. Ein\n"
        "Pokémon mag sie."),
    [ITEM_DUBIOUS_DISC] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Scheibe mit\n"
        "seltsamen Daten. Ihr\n"
        "Ursprung ist unbekannt."),
    [ITEM_REAPER_CLOTH] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Stoffumhang mit geistiger\n"
        "Energie. Das Lieblingsstück\n"
        "eines bestimmten Pokémon."),
    [ITEM_PRISM_SCALE] = COMPOUND_STRING(
        "Eine seltsame\n"
        "Schuppe, die\n"
        "Pokémon entwickelt."),
    [ITEM_WHIPPED_DREAM] = COMPOUND_STRING(
        "Weiche, süße Sahne.\n"
        "Ein Pokémon mag sie."),
    [ITEM_SACHET] = COMPOUND_STRING(
        "Ein Duftsäckchen.\n"
        "Ein Pokémon mag es."),
    [ITEM_OVAL_STONE] = COMPOUND_STRING(
        "{FONT_NARROWER}Dieser besondere, eiförmige\n"
        "Stein hilft manchen Pokémon\n"
        "bei ihrer Entwicklung."),
    [ITEM_STRAWBERRY_SWEET] = COMPOUND_STRING(
        "Eine Süßigkeit in\n"
        "Erdbeerform. Milza\n"
        "mag sie."),
    [ITEM_LOVE_SWEET] = COMPOUND_STRING(
        "Eine Süßigkeit in\n"
        "Herzform. Milza mag\n"
        "sie."),
    [ITEM_BERRY_SWEET] = COMPOUND_STRING(
        "Eine Süßigkeit in\n"
        "Beerenform. Milza\n"
        "mag sie."),
    [ITEM_CLOVER_SWEET] = COMPOUND_STRING(
        "Eine Süßigkeit in\n"
        "Kleeform. Milza mag\n"
        "sie."),
    [ITEM_FLOWER_SWEET] = COMPOUND_STRING(
        "Eine Süßigkeit in\n"
        "Blumenform. Milza\n"
        "mag sie."),
    [ITEM_STAR_SWEET] = COMPOUND_STRING(
        "Eine Süßigkeit in\n"
        "Sternform. Milza\n"
        "mag sie."),
    [ITEM_RIBBON_SWEET] = COMPOUND_STRING(
        "Eine Süßigkeit in\n"
        "Schleifenform. Milza\n"
        "mag sie."),
    [ITEM_EVERSTONE] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Es bewirkt einen\n"
        "Entwicklungsstopp."),
    [ITEM_RED_NECTAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein tiefroter Blütennektar.\n"
        "Ein bestimmtes Pokémon kann\n"
        "damit seine Form ändern."),
    [ITEM_YELLOW_NECTAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein goldgelber Blütennektar.\n"
        "Ein bestimmtes Pokémon kann\n"
        "damit seine Form ändern."),
    [ITEM_PINK_NECTAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein zartrosa Blütennektar. Ein\n"
        "bestimmtes Pokémon kann\n"
        "damit seine Form ändern."),
    [ITEM_PURPLE_NECTAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein violetter Blütennektar. Ein\n"
        "bestimmtes Pokémon kann\n"
        "damit seine Form ändern."),
    [ITEM_FLAME_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Feuer."),
    [ITEM_SPLASH_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Wasser."),
    [ITEM_ZAP_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Elektro."),
    [ITEM_MEADOW_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Pflanze."),
    [ITEM_ICICLE_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Eis."),
    [ITEM_FIST_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Kampf."),
    [ITEM_TOXIC_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Gift."),
    [ITEM_EARTH_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Boden."),
    [ITEM_SKY_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Flug."),
    [ITEM_MIND_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Psycho."),
    [ITEM_INSECT_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Käfer."),
    [ITEM_STONE_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Gestein."),
    [ITEM_SPOOKY_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Geist."),
    [ITEM_DRACO_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Drache."),
    [ITEM_DREAD_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Unlicht."),
    [ITEM_IRON_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Stahl."),
    [ITEM_PIXIE_PLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "Steintafel verstärkt\n"
        "Attacken vom Typ Fee."),
    [ITEM_DOUSE_DRIVE] = COMPOUND_STRING(
        "Macht Techblaster\n"
        "zur Wasser-Attacke."),
    [ITEM_SHOCK_DRIVE] = COMPOUND_STRING(
        "Macht Techblaster\n"
        "zur\n"
        "Elektro-Attacke."),
    [ITEM_BURN_DRIVE] = COMPOUND_STRING(
        "Macht Techblaster\n"
        "zur Feuer-Attacke."),
    [ITEM_CHILL_DRIVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt{ZWS}man{ZWS}es{ZWS}Genesect{ZWS}zum\n"
        "Tragen,{ZWS}wandelt{ZWS}es{ZWS}den{ZWS}Typ{ZWS}der\n"
        "Att.{ZWS}Techblaster{ZWS}in{ZWS}Eis{ZWS}um."),
    [ITEM_FIRE_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Feuer-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_WATER_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Wasser-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_ELECTRIC_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Elektro-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_GRASS_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Pflanzen-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_ICE_MEMORY] = COMPOUND_STRING(
        "Enthält Eis-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_FIGHTING_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Kampf-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_POISON_MEMORY] = COMPOUND_STRING(
        "Enthält Gift-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_GROUND_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Boden-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_FLYING_MEMORY] = COMPOUND_STRING(
        "Enthält Flug-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_PSYCHIC_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Psycho-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_BUG_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Käfer-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_ROCK_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Gestein-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_GHOST_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Geist-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_DRAGON_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Drachen-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_DARK_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Unlicht-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_STEEL_MEMORY] = COMPOUND_STRING(
        "{FONT_NARROW}Enthält Stahl-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_FAIRY_MEMORY] = COMPOUND_STRING(
        "Enthält Feen-Daten.\n"
        "Ändert den Typ von\n"
        "Amigento."),
    [ITEM_RUSTED_SWORD] = COMPOUND_STRING(
        "Ein Held hielt mit\n"
        "diesem Schwert eine\n"
        "Katastrophe auf."),
    [ITEM_RUSTED_SHIELD] = COMPOUND_STRING(
        "Ein Held hielt mit\n"
        "diesem Schild eine\n"
        "Katastrophe auf."),
    [ITEM_RED_ORB] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein rot schimmernder Stein,\n"
        "von dem in den Legenden der\n"
        "Eternia-Region berichtet wird."),
    [ITEM_BLUE_ORB] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein blau schimmernder Stein,\n"
        "von dem in den Legenden der\n"
        "Eternia-Region berichtet wird."),
    [ITEM_VENUSAURITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Bisaflor\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CHARIZARDITE_X] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Glurak\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CHARIZARDITE_Y] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Glurak\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_BLASTOISINITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Turtok\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_BEEDRILLITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Bibor\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_PIDGEOTITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Tauboss\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ALAKAZITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Simsala\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SLOWBRONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Lahmus\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GENGARITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Gengar\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_KANGASKHANITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Kangama im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_PINSIRITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Pinsir\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GYARADOSITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Garados\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_AERODACTYLITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Aerodactyl im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MEWTWONITE_X] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Mewtu\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MEWTWONITE_Y] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Mewtu\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_AMPHAROSITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Ampharos im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_STEELIXITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Stahlos\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SCIZORITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Scherox\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_HERACRONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Skaraborn im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_HOUNDOOMINITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Hundemon im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_TYRANITARITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Despotar im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SCEPTILITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Gewaldro im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_BLAZIKENITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Lohgock\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SWAMPERTITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Sumpex\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GARDEVOIRITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Guardevoir im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SABLENITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Zobiris\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MAWILITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Flunkifer im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_AGGRONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Stolloss\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MEDICHAMITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Meditalis im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MANECTITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Voltenso im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SHARPEDONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Tohaido\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CAMERUPTITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Camerupt im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ALTARIANITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Altaria\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_BANETTITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Banette\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ABSOLITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Absol\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GLALITITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Firnontor im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SALAMENCITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Brutalanda im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_METAGROSSITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Metagross im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_LATIASITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Latias\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_LATIOSITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Latios\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_LOPUNNITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Schlapor im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GARCHOMPITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Knakrack im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_LUCARIONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Lucario\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ABOMASITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Rexblisar im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GALLADITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Galagladi im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_AUDINITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Ohrdoch\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_DIANCITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Diancie\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CLEFABLITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Pixi im\n"
        "Kampf die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_VICTREEBELITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Sarzenia im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_STARMINITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Starmie\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_DRAGONINITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Dragoran im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MEGANIUMITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Meganie\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_FERALIGITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Impergator im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SKARMORITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Panzaeron im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_FROSLASSITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Frosdedje im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_EMBOARITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Flambirex im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_EXCADRITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Stalobor im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SCOLIPITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Cerapendra im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SCRAFTINITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Irokex\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_EELEKTROSSITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Zapplarang im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CHANDELURITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Skelabra im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CHESNAUGHTITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Brigaron im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_DELPHOXITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Fennexis im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GRENINJITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Quajutsu im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_PYROARITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Pyroleo\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_FLOETTITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Floette\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MALAMARITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Calamanero im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_BARBARACITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Thanathora im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_DRAGALGITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Tandrak\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_HAWLUCHANITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Resladero im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ZYGARDITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Zygarde\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_DRAMPANITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Sen-Long im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_FALINKSITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Legios\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_HEATRANITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Heatran\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_DARKRANITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Darkrai\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ZERAORITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Zeraora\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_RAICHUNITE_X] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Raichu\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_RAICHUNITE_Y] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Raichu\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CHIMECHITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Palimpalim im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ABSOLITE_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Absol\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_STARAPTITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Staraptor im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GARCHOMPITE_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Knakrack im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_LUCARIONITE_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Lucario\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GOLURKITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Golgantes im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MEOWSTICITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Psiaugon im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CRABOMINITE] = COMPOUND_STRING(
        "Lässt Krawell im\n"
        "Kampf\n"
        "mega-entwickeln."),
    [ITEM_GOLISOPITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Tectass\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MAGEARNITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Magearna im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SCOVILLAINITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Halupenjo im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_BAXCALIBRITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Espinodon im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_TATSUGIRINITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Nigiragi\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GLIMMORANITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Lumiflora im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_INFINITY_HP_UP] = COMPOUND_STRING(
        "Geht nie aus.\n"
        "Maximiert die\n"
        "KP-Fleißpunkte."),
    [ITEM_INFINITY_PROTEIN] = COMPOUND_STRING(
        "{FONT_NARROW}Geht nie aus. Maximiert\n"
        "die\n"
        "Angriffs-Fleißpunkte."),
    [ITEM_INFINITY_IRON] = COMPOUND_STRING(
        "Geht nie aus.\n"
        "Maximiert die\n"
        "Vert.-Fleißpunkte."),
    [ITEM_INFINITY_CARBOS] = COMPOUND_STRING(
        "Geht nie aus.\n"
        "Maximiert die\n"
        "Init.-Fleißpunkte."),
    [ITEM_INFINITY_CALCIUM] = COMPOUND_STRING(
        "{FONT_NARROWER}Geht nie aus. Maximiert die\n"
        "Spez.-Angr.-Fleißpunkte."),
    [ITEM_INFINITY_ZINC] = COMPOUND_STRING(
        "{FONT_NARROWER}Geht nie aus. Maximiert die\n"
        "Spez.-Vert.-Fleißpunkte."),
    [ITEM_VENUSAURITE_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Bisaflor\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_BLASTOISINITE_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Turtok\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CHARIZARDITE_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Glurak\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_BUTTERFREENITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Smettbo im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_PIKACHUNITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Pikachu\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MEOWTHITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Mauzi\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MACHAMPITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Machomei im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GENGARITE_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Gengar\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_KINGLERITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Kingler\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_LAPRASITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Lapras\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_EEVITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Evoli im\n"
        "Kampf die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_SNORLAXITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Relaxo\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GARBODORITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Deponitox im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_MELMETALITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Melmetal im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_RILLABOOMITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Gortrom im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CINDERACITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Liberlo\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_INTELEONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Intelleon im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CORVIKNIGHTITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Krarmor im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ORBEETLITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Maritellit im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_DREDNAWITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Kamalm\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_COALOSSALITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Montecarbo im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_FLAPPLITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Drapfel\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_APPLETUNITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Schlapfel im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SANDACONDITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Sanaconda im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_TOXTRICITITE_X] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Riffex\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_TOXTRICITITE_Y] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Riffex\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CENTISKORCHITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Infernopod im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_HATTERENITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Silembrim im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_GRIMMSNARLITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Olangaar im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ALCREMITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Pokusan\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_COPPERAJITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Patinaraja im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_DURALUDITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Duraludon im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_URSHIFITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Wulaosu\n"
        "im Kampf die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CALYREXITE_S] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Coronospa (Rappenreiter) die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CALYREXITE_I] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Coronospa (Schimmelreiter)\n"
        "mega-entwickeln."),
    [ITEM_EXPLOUDITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Krawumms die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_YVELTALITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Yveltal\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_XERNEASITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Xerneas\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_FLYGONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Libelldra die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_VIVILLONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Vivillon\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_GOGOATITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Chevrumm die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_VOLCANIONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Volcanion die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ETERNATUSITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Endynalos die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_LUNATONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Lunastein die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_SOLROCKITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Sonnfel\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_HO_OHNITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Ho-Oh\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_LUGIANITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Lugia\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_GROUDONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Groudon\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_KYOGRITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Kyogre\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_REGIGIGASITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Regigigas die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_JADE_ORB] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine grün leuchtende Kugel,\n"
        "in der die Kraft des Himmels\n"
        "ruhen soll."),
    [ITEM_ZOROARKITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Zoroark\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_HISUI_ZOROARKITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Hisui-Zoroark die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_LUXRAYITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Luxtra\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_GALVANTULITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Voltula\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_TROPIUSITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Tropius\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_FURRETITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Wiesenior die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_FLAMIGONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Flaminkno die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_ORACERVIDITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Orakelch die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_FENRIGORITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Fenriglut die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_TOXOLOTLITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Toxolotl\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_HAXORITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Maxax\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_DRAGAPULTITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Katapuldra die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_HYDREIGONITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Trikephalo die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_KINGDRANITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Seedraking die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_CRESCENDRAKITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann\n"
        "Crescendrak die\n"
        "Mega-Entwicklung vollziehen."),
    [ITEM_PLAGUINITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit diesem Stein kann Pestuin\n"
        "die Mega-Entwicklung\n"
        "vollziehen."),
    [ITEM_INFINITE_CANDY] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht das Level eines\n"
        "Pokémon um 1. Wird\n"
        "nie verbraucht."),
    [ITEM_INFINITE_REPEL] = COMPOUND_STRING(
        "{FONT_NARROWER}Hält alle wilden Pokémon\n"
        "fern, bis du es wieder\n"
        "ausschaltest."),
    [ITEM_POKE_VIAL] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt überall das ganze\n"
        "Team, so oft du\n"
        "möchtest."),
    [ITEM_NORMAL_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Normal."),
    [ITEM_FIRE_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Feuer."),
    [ITEM_WATER_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Wasser."),
    [ITEM_ELECTRIC_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Elektro."),
    [ITEM_GRASS_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Pflanze."),
    [ITEM_ICE_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Eis."),
    [ITEM_FIGHTING_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Kampf."),
    [ITEM_POISON_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Gift."),
    [ITEM_GROUND_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Boden."),
    [ITEM_FLYING_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Flug."),
    [ITEM_PSYCHIC_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Psycho."),
    [ITEM_BUG_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Käfer."),
    [ITEM_ROCK_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Gestein."),
    [ITEM_GHOST_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Geist."),
    [ITEM_DRAGON_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Drache."),
    [ITEM_DARK_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Unlicht."),
    [ITEM_STEEL_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig eine\n"
        "Attacke vom Typ Stahl."),
    [ITEM_FAIRY_GEM] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Juwel verstärkt einmalig\n"
        "Attacken vom Typ Fee."),
    [ITEM_NORMALIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Normal-Att. zu Z-Att. auf."),
    [ITEM_FIRIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Feuer-Att. zu Z-Att. auf."),
    [ITEM_WATERIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Wasser-Att. zu Z-Att. auf."),
    [ITEM_ELECTRIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Elektro-Att. zu Z-Att. auf."),
    [ITEM_GRASSIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Pflanzen-Att. zu Z-Att. auf."),
    [ITEM_ICIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft Eis-Att.\n"
        "zu Z-Att. auf."),
    [ITEM_FIGHTINIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Kampf-Att. zu Z-Att. auf."),
    [ITEM_POISONIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft Gift-Att.\n"
        "zu Z-Att. auf."),
    [ITEM_GROUNDIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Boden-Att. zu Z-Att. auf."),
    [ITEM_FLYINIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft Flug-Att.\n"
        "zu Z-Att. auf."),
    [ITEM_PSYCHIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Psycho-Att. zu Z-Att. auf."),
    [ITEM_BUGINIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Käfer-Att. zu Z-Att. auf."),
    [ITEM_ROCKIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Gesteins-Att. zu Z-Att. auf."),
    [ITEM_GHOSTIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Geister-Att. zu Z-Att. auf."),
    [ITEM_DRAGONIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Drachen-Att. zu Z-Att. auf."),
    [ITEM_DARKINIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Unlicht-Att. zu Z-Att. auf."),
    [ITEM_STEELIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft\n"
        "Stahl-Att. zu Z-Att. auf."),
    [ITEM_FAIRIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Kristall, dem Z-Kraft\n"
        "innewohnt. Er stuft Feen-Att.\n"
        "zu Z-Att. auf."),
    [ITEM_PIKANIUM_Z] = COMPOUND_STRING(
        "Macht Pikachus\n"
        "Volttackle zur\n"
        "Z-Attacke."),
    [ITEM_EEVIUM_Z] = COMPOUND_STRING(
        "Macht Evolis\n"
        "Zuflucht zur\n"
        "Z-Attacke."),
    [ITEM_SNORLIUM_Z] = COMPOUND_STRING(
        "Macht Relaxos\n"
        "Gigastoß zur\n"
        "Z-Attacke."),
    [ITEM_MEWNIUM_Z] = COMPOUND_STRING(
        "Macht Mews\n"
        "Psychokinese zur\n"
        "Z-Attacke."),
    [ITEM_DECIDIUM_Z] = COMPOUND_STRING(
        "Macht Silvarros\n"
        "Schattenfessel zur\n"
        "Z-Attacke."),
    [ITEM_INCINIUM_Z] = COMPOUND_STRING(
        "Macht Fuegros Dark\n"
        "Lariat zur\n"
        "Z-Attacke."),
    [ITEM_PRIMARIUM_Z] = COMPOUND_STRING(
        "Macht Primarenes\n"
        "Schaumserenade zur\n"
        "Z-Attacke."),
    [ITEM_LYCANIUM_Z] = COMPOUND_STRING(
        "Macht Wolwerocks\n"
        "Steinkante zur\n"
        "Z-Attacke."),
    [ITEM_MIMIKIUM_Z] = COMPOUND_STRING(
        "Macht Mimigmas\n"
        "Knuddler zur\n"
        "Z-Attacke."),
    [ITEM_KOMMONIUM_Z] = COMPOUND_STRING(
        "Macht Grandiras\n"
        "Schuppenrasseln zur\n"
        "Z-Attacke."),
    [ITEM_TAPUNIUM_Z] = COMPOUND_STRING(
        "Macht Naturzorn der\n"
        "Kapu zur Z-Attacke."),
    [ITEM_SOLGANIUM_Z] = COMPOUND_STRING(
        "Macht Solgaleos\n"
        "Stahlgestirn zur\n"
        "Z-Attacke."),
    [ITEM_LUNALIUM_Z] = COMPOUND_STRING(
        "Macht Lunalas\n"
        "Schattenstrahl zur\n"
        "Z-Attacke."),
    [ITEM_MARSHADIUM_Z] = COMPOUND_STRING(
        "Macht Marshadows\n"
        "Diebesschatten zur\n"
        "Z-Attacke."),
    [ITEM_ALORAICHIUM_Z] = COMPOUND_STRING(
        "Macht Alola-Raichus\n"
        "Donnerblitz zur\n"
        "Z-Attacke."),
    [ITEM_PIKASHUNIUM_Z] = COMPOUND_STRING(
        "{FONT_NARROW}Macht den Donnerblitz\n"
        "von Pikachu mit Kappe\n"
        "zur Z-Attacke."),
    [ITEM_ULTRANECROZIUM_Z] = COMPOUND_STRING(
        "Macht Necrozmas\n"
        "Photonen-Geysir zur\n"
        "Z-Attacke."),
    [ITEM_THICK_CLUB] = COMPOUND_STRING(
        "Item (Tragen) er-\n"
        "höht ANGR.-Wert v.\n"
        "TRAGOSSO/KNOGGA."),
    [ITEM_LUCKY_PUNCH] = COMPOUND_STRING(
        "Item (Tragen) erhöht\n"
        "CHANEIRAs\n"
        "Volltrefferquote."),
    [ITEM_METAL_POWDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das von Ditto\n"
        "getragen werden kann. Es\n"
        "erhöht seinen Vert.s-Wert."),
    [ITEM_QUICK_POWDER] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Erhöht die Init. von\n"
        "Ditto."),
    [ITEM_DEEP_SEA_SCALE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es hebt SP. VER. für PERLU!"),
    [ITEM_DEEP_SEA_TOOTH] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es hebt SP. ANG. für PERLU!"),
    [ITEM_ADAMANT_ORB] = COMPOUND_STRING(
        "Stärkt Drachen- und\n"
        "Stahl-Attacken von\n"
        "Dialga."),
    [ITEM_LUSTROUS_ORB] = COMPOUND_STRING(
        "Stärkt Drachen- und\n"
        "Wasser-Attacken\n"
        "von Palkia."),
    [ITEM_GRISEOUS_ORB] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein glühender Orb. Verstärkt\n"
        "Attacken vom Typ Drache und\n"
        "Geist, wenn Giratina ihn trägt."),
    [ITEM_SEA_INCENSE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es verstärkt WASSER-Att.."),
    [ITEM_LAX_INCENSE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Das\n"
        "verwirrende Aroma senkt die\n"
        "Genauigkeit des Gegners."),
    [ITEM_ODD_INCENSE] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Stärkt\n"
        "Psycho-Attacken."),
    [ITEM_ROCK_INCENSE] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Stärkt\n"
        "Gesteins-Attacken."),
    [ITEM_FULL_INCENSE] = COMPOUND_STRING(
        "Der Träger handelt\n"
        "langsamer als sonst."),
    [ITEM_WAVE_INCENSE] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Stärkt\n"
        "Wasser-Attacken."),
    [ITEM_ROSE_INCENSE] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Stärkt\n"
        "Pflanzen-Attacken."),
    [ITEM_LUCK_INCENSE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}Item{ZWS}zum{ZWS}Tragen.{ZWS}Es{ZWS}bringt\n"
        "doppeltes{ZWS}Preisgeld,{ZWS}wenn{ZWS}der\n"
        "Träger{ZWS}am{ZWS}Kampf{ZWS}teilnimmt."),
    [ITEM_PURE_INCENSE] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Hält wilde Pokémon\n"
        "fern."),
    [ITEM_RED_SCARF] = COMPOUND_STRING(
        "{FONT_NARROW}Zum Tragen. Erhöht in\n"
        "Wettbewerben die\n"
        "Coolness des Pokémon."),
    [ITEM_BLUE_SCARF] = COMPOUND_STRING(
        "{FONT_NARROW}Zum Tragen. Erhöht in\n"
        "Wettbewerben die\n"
        "Schönheit des Pokémon."),
    [ITEM_PINK_SCARF] = COMPOUND_STRING(
        "{FONT_NARROW}Zum Tragen. Erhöht in\n"
        "Wettbewerben die\n"
        "Putzigkeit des Pokémon."),
    [ITEM_GREEN_SCARF] = COMPOUND_STRING(
        "{FONT_NARROW}Zum Tragen. Erhöht in\n"
        "Wettbewerben die\n"
        "Klugheit des Pokémon."),
    [ITEM_YELLOW_SCARF] = COMPOUND_STRING(
        "Zum Tragen. Erhöht\n"
        "in Wettbewerben die\n"
        "Stärke des Pokémon."),
    [ITEM_MACHO_BRACE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}Item,{ZWS}das{ZWS}einem{ZWS}PKMN{ZWS}zum\n"
        "Tragen{ZWS}gegeben{ZWS}werden{ZWS}kann.\n"
        "Fördert{ZWS}Wachstum,{ZWS}senkt{ZWS}Init.."),
    [ITEM_POWER_WEIGHT] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Erhöht\n"
        "nach dem Kampf die maximalen\n"
        "KP, senkt aber die Initiative."),
    [ITEM_POWER_BRACER] = COMPOUND_STRING(
        "{FONT_NARROW}Fördert\n"
        "Angriffs-Fleißpunkte,\n"
        "senkt aber die Init."),
    [ITEM_POWER_BELT] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Erhöht\n"
        "bei Levelaufstieg den Vert.s-\n"
        "Wert, senkt aber die Init.."),
    [ITEM_POWER_LENS] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Erhöht\n"
        "bei Levelaufstieg den Spezial-\n"
        "Angriff, senkt aber die Init.."),
    [ITEM_POWER_BAND] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Erhöht\n"
        "bei Levelaufstieg die Spezial-\n"
        "Vert., senkt aber die Init.."),
    [ITEM_POWER_ANKLET] = COMPOUND_STRING(
        "Fördert\n"
        "Init.-Fleißpunkte,\n"
        "senkt aber die Init."),
    [ITEM_SILK_SCARF] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Ein\n"
        "kostbarer Schal, der Attacken\n"
        "vom Typ Normal verstärkt."),
    [ITEM_CHARCOAL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Ein\n"
        "Brennstoff, der Attacken vom\n"
        "Typ Feuer verstärkt."),
    [ITEM_MYSTIC_WATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es verstärkt WASSER-Att.."),
    [ITEM_MAGNET] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Ein\n"
        "starker Magnet, der Attacken\n"
        "vom Typ Elektro verstärkt."),
    [ITEM_MIRACLE_SEED] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}Item{ZWS}zum{ZWS}Tragen.{ZWS}Ein{ZWS}Samen\n"
        "voller{ZWS}Lebenskraft,{ZWS}der{ZWS}Att.\n"
        "vom{ZWS}Typ{ZWS}Pflanze{ZWS}verstärkt."),
    [ITEM_NEVER_MELT_ICE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Ein\n"
        "Stück Eis, das Hitze fernhält\n"
        "u. Att. vom Typ Eis verstärkt."),
    [ITEM_BLACK_BELT] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es verstärkt KAMPF-Att.."),
    [ITEM_POISON_BARB] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es verstärkt GIFT-Att.."),
    [ITEM_SOFT_SAND] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen.\n"
        "Samtiger Sand, der Attacken\n"
        "vom Typ Boden verstärkt."),
    [ITEM_SHARP_BEAK] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Ein\n"
        "langer, scharfer Schnabel, der\n"
        "Att. vom Typ Flug verstärkt."),
    [ITEM_TWISTED_SPOON] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es verstärkt PSYCHO-Att.."),
    [ITEM_SILVER_POWDER] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Item zum Tragen. Es\n"
        "verstärkt Attacken vom\n"
        "Typ Käfer."),
    [ITEM_HARD_STONE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es verstärkt GESTEIN-Att.."),
    [ITEM_SPELL_TAG] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es verstärkt GEIST-Att.."),
    [ITEM_DRAGON_FANG] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es verstärkt DRACHE-Att.."),
    [ITEM_BLACK_GLASSES] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Eine\n"
        "dunkle Brille, die Attacken vom\n"
        "Typ Unlicht verstärkt."),
    [ITEM_METAL_COAT] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es verstärkt STAHL-Att.."),
    [ITEM_CHOICE_BAND] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Erhöht\n"
        "den Angriff, aber nur eine\n"
        "Attacke ist einsetzbar."),
    [ITEM_CHOICE_SPECS] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}Item{ZWS}zum{ZWS}Tragen.{ZWS}Die{ZWS}Brille\n"
        "erhöht{ZWS}den{ZWS}Spez.-Angr.,{ZWS}aber\n"
        "nur{ZWS}eine{ZWS}Att.{ZWS}ist{ZWS}einsetzbar."),
    [ITEM_CHOICE_SCARF] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieser\n"
        "Schal erhöht die Init., aber\n"
        "nur eine Att. ist einsetzbar."),
    [ITEM_FLAME_ORB] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieser\n"
        "bizarre Orb fügt seinem\n"
        "Träger Verbrennungen zu."),
    [ITEM_TOXIC_ORB] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieser\n"
        "bizarre Orb vergiftet seinen\n"
        "Träger im Kampf schwer."),
    [ITEM_DAMP_ROCK] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Verlängert die Dauer\n"
        "von Regentanz."),
    [ITEM_HEAT_ROCK] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Verlängert die Dauer\n"
        "von Sonnentag."),
    [ITEM_SMOOTH_ROCK] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Verlängert die Dauer\n"
        "von Sandsturm."),
    [ITEM_ICY_ROCK] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Verlängert die Dauer\n"
        "von Hagelsturm."),
    [ITEM_ELECTRIC_SEED] = COMPOUND_STRING(
        "Erhöht auf\n"
        "Elektrofeld einmal\n"
        "die Vert."),
    [ITEM_PSYCHIC_SEED] = COMPOUND_STRING(
        "Erhöht auf\n"
        "Psychofeld einmal\n"
        "die Spez.-Vert."),
    [ITEM_MISTY_SEED] = COMPOUND_STRING(
        "Erhöht auf Nebelfeld\n"
        "einmal die\n"
        "Spez.-Vert."),
    [ITEM_GRASSY_SEED] = COMPOUND_STRING(
        "Erhöht auf Grasfeld\n"
        "einmal die Vert."),
    [ITEM_ABSORB_BULB] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht den Spez.-Angr.\n"
        "nach einem\n"
        "Wasser-Treffer."),
    [ITEM_CELL_BATTERY] = COMPOUND_STRING(
        "Erhöht den Angriff\n"
        "nach einem\n"
        "Elektro-Treffer."),
    [ITEM_LUMINOUS_MOSS] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht die Spez.-Vert.\n"
        "nach einem\n"
        "Wasser-Treffer."),
    [ITEM_SNOWBALL] = COMPOUND_STRING(
        "Erhöht den Angriff\n"
        "nach einem\n"
        "Eis-Treffer."),
    [ITEM_BRIGHT_POWDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Es\n"
        "senkt die Genauigkeit von\n"
        "gegnerischen Pokémon."),
    [ITEM_WHITE_HERB] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Es hebt\n"
        "einmalig jede negative\n"
        "Statusveränderung auf."),
    [ITEM_EXP_SHARE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das einem PKMN zum\n"
        "Tragen gegeben werden kann.\n"
        "Es teilt die Kampf-E.-Punkte."),
    [ITEM_QUICK_CLAW] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Item zum Tragen. Es\n"
        "ermöglicht gelegentlich\n"
        "den Erstschlag."),
    [ITEM_SOOTHE_BELL] = COMPOUND_STRING(
        "Item (Tragen) be-\n"
        "sänftigt und för-\n"
        "dert Sympathie."),
    [ITEM_KINGS_ROCK] = COMPOUND_STRING(
        "Item (Tragen) kann\n"
        "Gegner zurück-\n"
        "weichen lassen."),
    [ITEM_AMULET_COIN] = COMPOUND_STRING(
        "{FONT_NARROW}Zum Tragen. Verdoppelt\n"
        "das Preisgeld, wenn der\n"
        "Träger mitkämpft."),
    [ITEM_CLEANSE_TAG] = COMPOUND_STRING(
        "Item (Tragen) kann\n"
        "wilde Pokémon\n"
        "abhalten."),
    [ITEM_SMOKE_BALL] = COMPOUND_STRING(
        "Item (Tragen) er-\n"
        "möglicht Flucht vor\n"
        "wilden Pokémon."),
    [ITEM_FOCUS_BAND] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item (Tragen), das eine\n"
        "Kampfunfähigkeit verhindern\n"
        "kann, da dem Anw. 1 KP bleibt."),
    [ITEM_LUCKY_EGG] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item, das ein Pokémon\n"
        "trägt, um Extra-E.-Punkte im\n"
        "Kampf zu erhalten."),
    [ITEM_SCOPE_LENS] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Es erhöht die\n"
        "Volltrefferquote."),
    [ITEM_LEFTOVERS] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Es füllt stetig KP\n"
        "auf."),
    [ITEM_SHELL_BELL] = COMPOUND_STRING(
        "Item (Tragen) füllt\n"
        "im Kampf langsam KP\n"
        "wieder auf."),
    [ITEM_WIDE_LENS] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Vergrößerungsglas erhöht die\n"
        "Genauigkeit etwas."),
    [ITEM_MUSCLE_BAND] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieses\n"
        "Stirnband verstärkt\n"
        "physische Attacken ein wenig."),
    [ITEM_WISE_GLASSES] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Diese\n"
        "dicke Brille verstärkt auf\n"
        "Spez.-Angr. basierende Att.."),
    [ITEM_EXPERT_BELT] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Dieser\n"
        "alte Gürtel verstärkt sehr\n"
        "effektive Attacken."),
    [ITEM_LIGHT_CLAY] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen.\n"
        "Verlängert die Dauer von\n"
        "Lichtschild, Reflektor etc."),
    [ITEM_LIFE_ORB] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen.\n"
        "Verstärkt Att., aber jede\n"
        "Att. kostet den Träger KP."),
    [ITEM_POWER_HERB] = COMPOUND_STRING(
        "Attacken mit\n"
        "Aufladung wirken\n"
        "sofort. Einmalig."),
    [ITEM_FOCUS_SASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Bei\n"
        "vollen KP reduziert eine\n"
        "K.O.-Attacke die KP nur auf 1."),
    [ITEM_ZOOM_LENS] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Agiert\n"
        "das Ziel zuerst, erhöht sich\n"
        "die Genauigkeit des Trägers."),
    [ITEM_METRONOME] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen.\n"
        "Verstärkt eine Att., je öfter\n"
        "sie in Folge ausgeführt wird."),
    [ITEM_IRON_BALL] = COMPOUND_STRING(
        "Senkt die Init.\n"
        "Boden-Attacken\n"
        "treffen den Träger."),
    [ITEM_LAGGING_TAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Es ist\n"
        "immens schwer und lässt den\n"
        "Träger langsamer agieren."),
    [ITEM_DESTINY_KNOT] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Wird\n"
        "der Träger betört, gilt dies\n"
        "auch für den Angreifer."),
    [ITEM_BLACK_SLUDGE] = COMPOUND_STRING(
        "Heilt Gift-Pokémon.\n"
        "Schadet allen\n"
        "anderen."),
    [ITEM_GRIP_CLAW] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen.\n"
        "Verlängert die Dauer von\n"
        "Klammergriff, Wickel etc."),
    [ITEM_STICKY_BARB] = COMPOUND_STRING(
        "Schadet dem Träger.\n"
        "Haftet bei Kontakt\n"
        "am Gegner."),
    [ITEM_SHED_SHELL] = COMPOUND_STRING(
        "{FONT_NARROW}Der Träger kann immer\n"
        "ausgewechselt werden."),
    [ITEM_BIG_ROOT] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen.\n"
        "Verstärkt den Effekt von\n"
        "KP-stehlenden Attacken."),
    [ITEM_RAZOR_CLAW] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Item zum Tragen. Die\n"
        "scharfe Klaue erhöht die\n"
        "Volltrefferquote des Trägers."),
    [ITEM_RAZOR_FANG] = COMPOUND_STRING(
        "Ziele schrecken bei\n"
        "Treffern evtl.\n"
        "zurück."),
    [ITEM_EVIOLITE] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht Vert. und\n"
        "Spez.-Vert. nicht voll\n"
        "entwickelter Pokémon."),
    [ITEM_FLOAT_STONE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein federleichter\n"
        "Stein, der das Gewicht\n"
        "des Trägers verringert."),
    [ITEM_ROCKY_HELMET] = COMPOUND_STRING(
        "Schadet Gegnern, die\n"
        "den Träger berühren."),
    [ITEM_AIR_BALLOON] = COMPOUND_STRING(
        "Der Träger schwebt.\n"
        "Platzt bei einem\n"
        "Treffer."),
    [ITEM_RED_CARD] = COMPOUND_STRING(
        "Wer den Träger\n"
        "trifft, wird\n"
        "ausgewechselt."),
    [ITEM_RING_TARGET] = COMPOUND_STRING(
        "Typ-Immunitäten\n"
        "des Trägers wirken\n"
        "nicht mehr."),
    [ITEM_BINDING_BAND] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Band, das die Stärke\n"
        "aller Klammerattacken\n"
        "des Trägers erhöht."),
    [ITEM_EJECT_BUTTON] = COMPOUND_STRING(
        "Wird der Träger\n"
        "getroffen, wird er\n"
        "ausgewechselt."),
    [ITEM_WEAKNESS_POLICY] = COMPOUND_STRING(
        "Bei sehr effektivem\n"
        "Treffer steigen die\n"
        "Angriffe stark."),
    [ITEM_ASSAULT_VEST] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht die Spez.-Vert.\n"
        "Keine Status-Attacken\n"
        "möglich."),
    [ITEM_SAFETY_GOGGLES] = COMPOUND_STRING(
        "Schützt vor\n"
        "Wetterschaden,\n"
        "Pulvern und Sporen."),
    [ITEM_ADRENALINE_ORB] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht die Init., wenn\n"
        "der Träger\n"
        "eingeschüchtert wird."),
    [ITEM_TERRAIN_EXTENDER] = COMPOUND_STRING(
        "Verlängert vom\n"
        "Träger erzeugte\n"
        "Felder."),
    [ITEM_PROTECTIVE_PADS] = COMPOUND_STRING(
        "Schützt vor\n"
        "Effekten durch\n"
        "Kontakt."),
    [ITEM_THROAT_SPRAY] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht bei Einsatz einer\n"
        "Geräusch-Attacke den\n"
        "Spezial-Angriff des Trägers."),
    [ITEM_EJECT_PACK] = COMPOUND_STRING(
        "Sinken Werte des\n"
        "Trägers, wird er\n"
        "ausgewechselt."),
    [ITEM_HEAVY_DUTY_BOOTS] = COMPOUND_STRING(
        "Schützt vor Fallen\n"
        "auf dem Feld."),
    [ITEM_BLUNDER_POLICY] = COMPOUND_STRING(
        "Erhöht die Init.\n"
        "stark, wenn eine\n"
        "Attacke verfehlt."),
    [ITEM_ROOM_SERVICE] = COMPOUND_STRING(
        "Senkt die Initiative\n"
        "des Trägers, wenn\n"
        "Bizarroraum wirkt."),
    [ITEM_UTILITY_UMBRELLA] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Träger ist gegen die\n"
        "Effekte von Regen und\n"
        "Sonnenlicht geschützt."),
    [ITEM_CHERI_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Als getragenes Item\n"
        "heilt diese Beere das\n"
        "Pokémon von Paralyse."),
    [ITEM_CHESTO_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als getragenes Item macht\n"
        "diese Beere ein schläfriges\n"
        "Pokémon wieder munter."),
    [ITEM_PECHA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Als getragenes Item\n"
        "heilt diese Beere das\n"
        "Pokémon von Vergiftung."),
    [ITEM_RAWST_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als getragenes Item heilt\n"
        "diese Beere das Pokémon von\n"
        "Verbrennungen."),
    [ITEM_LEPPA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als getragenes Item füllt\n"
        "diese Beere die AP einer Att.\n"
        "des PKMN um 10 Punkte auf."),
    [ITEM_ORAN_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als getragenes Item füllt\n"
        "diese Beere die KP des\n"
        "Pokémon um 10 Punkte auf."),
    [ITEM_PERSIM_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Als getragenes Item\n"
        "heilt diese Beere das\n"
        "Pokémon von Verwirrung."),
    [ITEM_LUM_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als getragenes Item behebt\n"
        "diese Beere alle\n"
        "Statusprobleme des Pokémon."),
    [ITEM_SITRUS_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als getragenes Item füllt\n"
        "diese Beere die KP des\n"
        "Pokémon ein wenig auf."),
    [ITEM_FIGY_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Item (Tragen) füllt im\n"
        "Kampf KP auf, bewirkt\n"
        "aber evtl. Verwirrung."),
    [ITEM_WIKI_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Item (Tragen) füllt im\n"
        "Kampf KP auf, bewirkt\n"
        "aber evtl. Verwirrung."),
    [ITEM_MAGO_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Item (Tragen) füllt im\n"
        "Kampf KP auf, bewirkt\n"
        "aber evtl. Verwirrung."),
    [ITEM_AGUAV_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Item (Tragen) füllt im\n"
        "Kampf KP auf, bewirkt\n"
        "aber evtl. Verwirrung."),
    [ITEM_IAPAPA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Item (Tragen) füllt im\n"
        "Kampf KP auf, bewirkt\n"
        "aber evtl. Verwirrung."),
    [ITEM_RAZZ_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibst du diese Beere einem\n"
        "PKMN zu essen, lässt es sich\n"
        "ein bisschen leichter fangen."),
    [ITEM_BLUK_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_NANAB_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_WEPEAR_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_PINAP_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_POMEG_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Isst ein Pokémon diese Beere,\n"
        "wird es zutraulicher, aber\n"
        "seine KP-Basispunkte sinken."),
    [ITEM_KELPSY_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Kann zu einem Pulver\n"
        "gemahlen werden, um\n"
        "Medizin herzustellen."),
    [ITEM_QUALOT_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Kann zu einem Pulver\n"
        "gemahlen werden, um\n"
        "Medizin herzustellen."),
    [ITEM_HONDEW_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Kann zu einem Pulver\n"
        "gemahlen werden, um\n"
        "Medizin herzustellen."),
    [ITEM_GREPA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Kann zu einem Pulver\n"
        "gemahlen werden, um\n"
        "Medizin herzustellen."),
    [ITEM_TAMATO_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Kann zu einem Pulver\n"
        "gemahlen werden, um\n"
        "Medizin herzustellen."),
    [ITEM_CORNN_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_MAGOST_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_RABUTA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_NOMEL_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_SPELON_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_PAMTRE_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_WATMEL_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_DURIN_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_BELUE_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Eine Beerensorte, die in\n"
        "der Einall-Region ganz\n"
        "besonders selten ist."),
    [ITEM_CHILAN_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}gegnerische\n"
        "Attacken{ZWS}vom{ZWS}Typ{ZWS}Normal."),
    [ITEM_OCCA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Feuer."),
    [ITEM_PASSHO_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Wasser."),
    [ITEM_WACAN_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Elektro."),
    [ITEM_RINDO_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Pflanze."),
    [ITEM_YACHE_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Eis."),
    [ITEM_CHOPLE_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Kampf."),
    [ITEM_KEBIA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Gift."),
    [ITEM_SHUCA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Boden."),
    [ITEM_COBA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Flug."),
    [ITEM_PAYAPA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Psycho."),
    [ITEM_TANGA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Käfer."),
    [ITEM_CHARTI_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Gestein."),
    [ITEM_KASIB_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Geist."),
    [ITEM_HABAN_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Drache."),
    [ITEM_COLBUR_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Unlicht."),
    [ITEM_BABIRI_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Stahl."),
    [ITEM_ROSELI_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}getragenes{ZWS}Item{ZWS}schwächt\n"
        "diese{ZWS}Beere{ZWS}sehr{ZWS}effektive\n"
        "gegn.{ZWS}Att.{ZWS}vom{ZWS}Typ{ZWS}Fee."),
    [ITEM_LIECHI_BERRY] = COMPOUND_STRING(
        "Item (Tragen) hebt\n"
        "ANGR.-Wert in einer\n"
        "Notlage."),
    [ITEM_GANLON_BERRY] = COMPOUND_STRING(
        "Item (Tragen) hebt\n"
        "VERT.-Wert in einer\n"
        "Notlage."),
    [ITEM_SALAC_BERRY] = COMPOUND_STRING(
        "Item (Tragen) hebt\n"
        "INIT.-Wert in einer\n"
        "Notlage."),
    [ITEM_PETAYA_BERRY] = COMPOUND_STRING(
        "Item (Tragen) hebt\n"
        "SP. ANG.-Wert in\n"
        "einer Notlage."),
    [ITEM_APICOT_BERRY] = COMPOUND_STRING(
        "Item (Tragen) hebt\n"
        "SP. VER.-Wert in\n"
        "einer Notlage."),
    [ITEM_LANSAT_BERRY] = COMPOUND_STRING(
        "Item (Tragen) hebt\n"
        "Volltrefferquote in\n"
        "einer Notlage."),
    [ITEM_STARF_BERRY] = COMPOUND_STRING(
        "Item (Tragen) hebt\n"
        "einen Statuswert in\n"
        "einer Notlage."),
    [ITEM_ENIGMA_BERRY] = COMPOUND_STRING(
        "{FONT_NARROW}Kann zu einem Pulver\n"
        "gemahlen werden, um\n"
        "Medizin herzustellen."),
    [ITEM_MICLE_BERRY] = COMPOUND_STRING(
        "Erhöht in einer\n"
        "Notlage die\n"
        "Genauigkeit."),
    [ITEM_CUSTAP_BERRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Als{ZWS}gehaltenes{ZWS}Item{ZWS}ermöglicht\n"
        "die{ZWS}Beere{ZWS}dem{ZWS}Träger{ZWS}in{ZWS}einer\n"
        "Notlage{ZWS}den{ZWS}Erstschlag."),
    [ITEM_JABOCA_BERRY] = COMPOUND_STRING(
        "Bei physischem\n"
        "Treffer nimmt auch\n"
        "der Gegner Schaden."),
    [ITEM_ROWAP_BERRY] = COMPOUND_STRING(
        "Bei Spezial-Treffer\n"
        "nimmt auch der\n"
        "Gegner Schaden."),
    [ITEM_KEE_BERRY] = COMPOUND_STRING(
        "Erhöht nach\n"
        "physischem Treffer\n"
        "die Vert."),
    [ITEM_MARANGA_BERRY] = COMPOUND_STRING(
        "Erhöht nach\n"
        "Spezial-Treffer die\n"
        "Spez.-Vert."),
    [ITEM_ENIGMA_BERRY_E_READER] = COMPOUND_STRING(
        "{FONT_NARROW}Kann zu einem Pulver\n"
        "gemahlen werden, um\n"
        "Medizin herzustellen."),
    [ITEM_HM_CUT] = COMPOUND_STRING(
        "ー"),
    [ITEM_HM_FLY] = COMPOUND_STRING(
        "ー"),
    [ITEM_HM_STRENGTH] = COMPOUND_STRING(
        "ー"),
    [ITEM_HM_FLASH] = COMPOUND_STRING(
        "ー"),
    [ITEM_HM_ROCK_SMASH] = COMPOUND_STRING(
        "ー"),
    [ITEM_HM_DIVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine{ZWS}Attacke,{ZWS}die{ZWS}den{ZWS}Gegner\n"
        "eventuell{ZWS}verwirrt.{ZWS}Mit{ZWS}ihr\n"
        "kann{ZWS}man{ZWS}Felswände{ZWS}bezwingen."),
    [ITEM_OVAL_CHARM] = COMPOUND_STRING(
        "Erhöht die Chance,\n"
        "Pokémon-Eier zu\n"
        "finden."),
    [ITEM_SHINY_CHARM] = COMPOUND_STRING(
        "Erhöht die Chance\n"
        "auf schillernde\n"
        "Pokémon."),
    [ITEM_CATCHING_CHARM] = COMPOUND_STRING(
        "Erhöht die Chance\n"
        "auf einen\n"
        "Volltreffer-Fang."),
    [ITEM_EXP_CHARM] = COMPOUND_STRING(
        "Pokémon erhalten\n"
        "mehr\n"
        "Erfahrungspunkte."),
    [ITEM_ROTOM_CATALOG] = COMPOUND_STRING(
        "Lässt Rotom in die\n"
        "gelisteten Geräte\n"
        "schlüpfen."),
    [ITEM_GRACIDEA] = COMPOUND_STRING(
        "Eine Blume, die man\n"
        "als Dank verschenkt."),
    [ITEM_REVEAL_GLASS] = COMPOUND_STRING(
        "Bringt ein Pokémon\n"
        "in seine\n"
        "ursprüngliche Form."),
    [ITEM_DNA_SPLICERS] = COMPOUND_STRING(
        "{FONT_NARROW}Verschmilzt Kyurem mit\n"
        "einem bestimmten\n"
        "Pokémon."),
    [ITEM_ZYGARDE_CUBE] = COMPOUND_STRING(
        "Ändert die Form von\n"
        "Zygarde."),
    [ITEM_PRISON_BOTTLE] = COMPOUND_STRING(
        "Eine Flasche, die\n"
        "einst ein Pokémon\n"
        "versiegelte."),
    [ITEM_N_SOLARIZER] = COMPOUND_STRING(
        "{FONT_NARROWER}Necrozma,{ZWS}das{ZWS}Licht{ZWS}benötigt,\n"
        "kann{ZWS}mithilfe{ZWS}dieser{ZWS}Maschine\n"
        "mit{ZWS}Solgaleo{ZWS}fusioniert{ZWS}werden."),
    [ITEM_N_LUNARIZER] = COMPOUND_STRING(
        "{FONT_NARROWER}Necrozma, das Licht benötigt,\n"
        "kann mithilfe dieser Maschine\n"
        "mit Lunala fusioniert werden."),
    [ITEM_REINS_OF_UNITY] = COMPOUND_STRING(
        "Vereint oder trennt\n"
        "Coronospa und sein\n"
        "Ross."),
    [ITEM_MEGA_RING] = COMPOUND_STRING(
        "Lässt Pokémon mit\n"
        "Mega-Stein\n"
        "mega-entwickeln."),
    [ITEM_Z_POWER_RING] = COMPOUND_STRING(
        "Ein Ring, mit dem\n"
        "Pokémon Z-Kraft\n"
        "nutzen."),
    [ITEM_DYNAMAX_BAND] = COMPOUND_STRING(
        "Erlaubt Dynamax an\n"
        "einem Dyna-Punkt."),
    [ITEM_BICYCLE] = COMPOUND_STRING(
        "Ein Klapprad, mit\n"
        "dem man schneller\n"
        "ist als zu Fuß."),
    [ITEM_MACH_BIKE] = COMPOUND_STRING(
        "{FONT_NARROW}Klapprad, das doppelt\n"
        "so schnell ist wie ein\n"
        "Fußgänger."),
    [ITEM_ACRO_BIKE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Klapprad, mit dem du\n"
        "Kunststücke wie Sprünge oder\n"
        "Wheelies ausführen kannst."),
    [ITEM_OLD_ROD] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine{ZWS}alte,{ZWS}abgenutzte{ZWS}Angel.\n"
        "Damit{ZWS}kannst{ZWS}du{ZWS}in{ZWS}jedem\n"
        "Gewässer{ZWS}nach{ZWS}Pokémon{ZWS}angeln."),
    [ITEM_GOOD_ROD] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine recht gute Angel. Damit\n"
        "kannst du in jedem Gewässer\n"
        "nach Pokémon angeln."),
    [ITEM_SUPER_ROD] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine wundervoll gefertigte\n"
        "Angel. Die beste Angel, um\n"
        "Pokémon an Land zu ziehen."),
    [ITEM_DOWSING_MACHINE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Gerät, das\n"
        "verborgene Items via\n"
        "Schallwellen ortet."),
    [ITEM_TOWN_MAP] = COMPOUND_STRING(
        "Kann stets aufge-\n"
        "rufen werden. Zeigt\n"
        "Standort."),
    [ITEM_VS_SEEKER] = COMPOUND_STRING(
        "Gerät, das rück-\n"
        "kampfwillige\n"
        "TRAINER anzeigt."),
    [ITEM_TM_CASE] = COMPOUND_STRING(
        "ー"),
    [ITEM_BERRY_POUCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Tüte, in der BEEREN\n"
        "aufbewahrt werden. Sie ist in\n"
        "deinen BEUTEL integriert."),
    [ITEM_POKEMON_BOX_LINK] = COMPOUND_STRING(
        "{FONT_NARROWER}Öffnet das\n"
        "Pokémon-Lagerungssystem."),
    [ITEM_COIN_CASE] = COMPOUND_STRING(
        "{FONT_NARROW}Im Korb finden bis zu 50\n"
        "000 Münzen des\n"
        "Gamer-Paradieses Platz."),
    [ITEM_POWDER_JAR] = COMPOUND_STRING(
        "Glas für BEEREN-\n"
        "PUDER der\n"
        "BEERENMÜHLE."),
    [ITEM_WAILMER_PAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Gießkanne. Gießt du mit\n"
        "ihr im Boden angepflanzte\n"
        "Beeren, wachsen sie schneller."),
    [ITEM_POKE_RADAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Spürt Pokémon im hohen Gras\n"
        "auf. Die Batterie wird beim\n"
        "Reisen aufgeladen."),
    [ITEM_POKEBLOCK_CASE] = COMPOUND_STRING(
        "Ein Etui für\n"
        "{POKEBLOCK} aus dem\n"
        "Beerenmixer."),
    [ITEM_SOOT_SACK] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Tasche, mit der du\n"
        "herabgerieselte Vulkanasche\n"
        "aufsammeln kannst."),
    [ITEM_POKE_FLUTE] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Flöte, die so wundervolle\n"
        "Töne spielen kann, dass selbst\n"
        "schlafende PKMN aufwachen."),
    [ITEM_FAME_CHECKER] = COMPOUND_STRING(
        "Gerät, das Infos\n"
        "über wichtige Per-\n"
        "sonen speichert."),
    [ITEM_TEACHY_TV] = COMPOUND_STRING(
        "Sendung, die dem\n"
        "Anfänger-TRAINER\n"
        "Tipps gibt."),
    [ITEM_SS_TICKET] = COMPOUND_STRING(
        "Ein Ticket zur Fahrt\n"
        "auf einer Fähre."),
    [ITEM_EON_TICKET] = COMPOUND_STRING(
        "Bootsticket zu einer\n"
        "fernen Insel im\n"
        "Süden."),
    [ITEM_MYSTIC_TICKET] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Fahrkarte für das Schiff\n"
        "zum NABELFELSEN. Sie leuchtet\n"
        "geheimnisvoll."),
    [ITEM_AURORA_TICKET] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine Fahrkarte für das Schiff\n"
        "zur ENTSTEHUNGSINSEL. Sie\n"
        "leuchtet wundervoll."),
    [ITEM_OLD_SEA_MAP] = COMPOUND_STRING(
        "Alte Seekarte! Zeigt\n"
        "den Weg zu einer\n"
        "Insel."),
    [ITEM_LETTER] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein äußerst wichtiger Brief\n"
        "an TROY, vom PRÄSIDENTEN der\n"
        "DEVON CORP."),
    [ITEM_DEVON_PARTS] = COMPOUND_STRING(
        "Ein Paket mit\n"
        "Maschinenteilen der\n"
        "Devon Corp."),
    [ITEM_GO_GOGGLES] = COMPOUND_STRING(
        "{FONT_NARROW}Eine schicke Brille, die\n"
        "deine Augen vor\n"
        "Sandstürmen schützt."),
    [ITEM_DEVON_SCOPE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Gerät der DEVON\n"
        "CORP., das unsichtbare\n"
        "Pokémon entlarvt."),
    [ITEM_BASEMENT_KEY] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Schlüssel, der eine Tür in\n"
        "der Dukatia-Passage von\n"
        "Dukatia City öffnet."),
    [ITEM_SCANNER] = COMPOUND_STRING(
        "Ein Gerät, das du in\n"
        "Seewoge Malvenfroh\n"
        "gefunden hast."),
    [ITEM_STORAGE_KEY] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Schlüssel zur Lagerhalle\n"
        "von Team Galaktik am Rande\n"
        "von Schleiede."),
    [ITEM_KEY_TO_ROOM_1] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Schlüssel, der in das\n"
        "Schloss eines Raumes auf\n"
        "Seewoge Malvenfroh passt."),
    [ITEM_KEY_TO_ROOM_2] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Schlüssel, der in das\n"
        "Schloss eines Raumes auf\n"
        "Seewoge Malvenfroh passt."),
    [ITEM_KEY_TO_ROOM_4] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Schlüssel, der in das\n"
        "Schloss eines Raumes auf\n"
        "Seewoge Malvenfroh passt."),
    [ITEM_KEY_TO_ROOM_6] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Schlüssel, der in das\n"
        "Schloss eines Raumes auf\n"
        "Seewoge Malvenfroh passt."),
    [ITEM_METEORITE] = COMPOUND_STRING(
        "{FONT_NARROW}Ein Meteorit, der im\n"
        "MONDBERG aufschlug. Ein\n"
        "sehr harter Klumpen."),
    [ITEM_MAGMA_EMBLEM] = COMPOUND_STRING(
        "EMBLEM in der Form\n"
        "von TEAM MAGMAs\n"
        "Abzeichen."),
    [ITEM_CONTEST_PASS] = COMPOUND_STRING(
        "Ausweis zur Teil-\n"
        "nahme an Pokémon-\n"
        "WETTBEWERBEN."),
    [ITEM_PARCEL] = COMPOUND_STRING(
        "Ein Paket für Prof.\n"
        "Eich vom Verkäufer\n"
        "im Markt."),
    [ITEM_SECRET_KEY] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Schlüssel zur ARENA der\n"
        "ZINNOBERINSEL. Er ist rot und\n"
        "reich verziert."),
    [ITEM_BIKE_VOUCHER] = COMPOUND_STRING(
        "Gutschein für ein\n"
        "FAHRRAD im LADEN in\n"
        "AZURIA."),
    [ITEM_GOLD_TEETH] = COMPOUND_STRING(
        "Verlorenes Gebiss\n"
        "des WÄRTERs der\n"
        "SAFARI-ZONE."),
    [ITEM_CARD_KEY] = COMPOUND_STRING(
        "Eine Schlüsselkarte,\n"
        "die eine Tür im\n"
        "Radioturm öffnet."),
    [ITEM_LIFT_KEY] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Schlüssel, mit dem der\n"
        "Aufzug im VERSTECK von TEAM\n"
        "ROCKET aktiviert wird."),
    [ITEM_SILPH_SCOPE] = COMPOUND_STRING(
        "Linse, mit der\n"
        "unsichtbare PKMN\n"
        "sichtbar werden."),
    [ITEM_TRI_PASS] = COMPOUND_STRING(
        "Pass für die Fähren\n"
        "zwischen EILAND\n"
        "EINS, ZWEI, DREI."),
    [ITEM_RAINBOW_PASS] = COMPOUND_STRING(
        "Pass für die Fähren\n"
        "zwischen ORANIA/\n"
        "SEVII EILANDEN."),
    [ITEM_TEA] = COMPOUND_STRING(
        "TEE, der von einer\n"
        "alten Dame\n"
        "zubereitet wird."),
    [ITEM_RUBY] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein ausgesprochen schönes\n"
        "Juwel, das rötlich schimmert.\n"
        "Es symbolisiert Leidenschaft."),
    [ITEM_SAPPHIRE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein ausgesprochen schönes\n"
        "Juwel, das blau schimmert. Es\n"
        "symbolisiert Ehrlichkeit."),
    [ITEM_ABILITY_SHIELD] = COMPOUND_STRING(
        "Die Fähigkeit des\n"
        "Trägers kann nicht\n"
        "geändert werden."),
    [ITEM_CLEAR_AMULET] = COMPOUND_STRING(
        "Schützt den Träger\n"
        "vor Wertesenkungen."),
    [ITEM_PUNCHING_GLOVE] = COMPOUND_STRING(
        "Stärkt\n"
        "Schlag-Attacken und\n"
        "verhindert Kontakt."),
    [ITEM_COVERT_CLOAK] = COMPOUND_STRING(
        "Schützt vor\n"
        "Zusatzeffekten von\n"
        "Attacken."),
    [ITEM_LOADED_DICE] = COMPOUND_STRING(
        "Mehrfach-Attacken\n"
        "treffen öfter."),
    [ITEM_AUSPICIOUS_ARMOR] = COMPOUND_STRING(
        "Eine Rüstung, die\n"
        "bestimmte Pokémon\n"
        "entwickelt."),
    [ITEM_BOOSTER_ENERGY] = COMPOUND_STRING(
        "Stärkt Pokémon mit\n"
        "bestimmten\n"
        "Fähigkeiten."),
    [ITEM_BIG_BAMBOO_SHOOT] = COMPOUND_STRING(
        "{FONT_NARROW}Ein großer\n"
        "Bambusspross. Bei\n"
        "Feinschmeckern beliebt."),
    [ITEM_GIMMIGHOUL_COIN] = COMPOUND_STRING(
        "Eine Münze, die\n"
        "Gierspenst gern\n"
        "hortet."),
    [ITEM_LEADERS_CREST] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter einer Klinge.\n"
        "Anführer-Caesurio\n"
        "tragen ihn."),
    [ITEM_MALICIOUS_ARMOR] = COMPOUND_STRING(
        "Eine Rüstung, die\n"
        "bestimmte Pokémon\n"
        "entwickelt."),
    [ITEM_MIRROR_HERB] = COMPOUND_STRING(
        "Kopiert einmal die\n"
        "Werterhöhungen\n"
        "eines Gegners."),
    [ITEM_SCROLL_OF_DARKNESS] = COMPOUND_STRING(
        "{FONT_NARROW}Eine seltsame\n"
        "Schriftrolle.\n"
        "Entwickelt ein Pokémon."),
    [ITEM_SCROLL_OF_WATERS] = COMPOUND_STRING(
        "{FONT_NARROW}Eine seltsame\n"
        "Schriftrolle.\n"
        "Entwickelt ein Pokémon."),
    [ITEM_TERA_ORB] = COMPOUND_STRING(
        "Aufgeladen lässt sie\n"
        "Pokémon\n"
        "terakristallisieren."),
    [ITEM_TINY_BAMBOO_SHOOT] = COMPOUND_STRING(
        "{FONT_NARROW}Ein kleiner\n"
        "Bambusspross. Bei\n"
        "Feinschmeckern beliebt."),
    [ITEM_BUG_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_DARK_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_DRAGON_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_ELECTRIC_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_FAIRY_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_FIGHTING_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_FIRE_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_FLYING_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_GHOST_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_GRASS_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_GROUND_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_ICE_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_NORMAL_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_POISON_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_PSYCHIC_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_ROCK_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_STEEL_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_WATER_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_ADAMANT_CRYSTAL] = COMPOUND_STRING(
        "Ein leuchtender\n"
        "Edelstein. Ändert\n"
        "Dialgas Form."),
    [ITEM_GRISEOUS_CORE] = COMPOUND_STRING(
        "Ein leuchtender\n"
        "Edelstein. Ändert\n"
        "Giratinas Form."),
    [ITEM_LUSTROUS_GLOBE] = COMPOUND_STRING(
        "Ein leuchtender\n"
        "Edelstein. Ändert\n"
        "Palkias Form."),
    [ITEM_BLACK_AUGURITE] = COMPOUND_STRING(
        "Ein schwarzer Stein.\n"
        "Ein Pokémon mag ihn."),
    [ITEM_LINKING_CORD] = COMPOUND_STRING(
        "Eine Schnur voller\n"
        "Energie. Pokémon\n"
        "mögen sie."),
    [ITEM_PEAT_BLOCK] = COMPOUND_STRING(
        "Ein Torfblock. Ein\n"
        "Pokémon mag ihn."),
    [ITEM_BERSERK_GENE] = COMPOUND_STRING(
        "Erhöht den Angriff\n"
        "stark, verwirrt aber\n"
        "dauerhaft."),
    [ITEM_FAIRY_FEATHER] = COMPOUND_STRING(
        "Ein Item zum Tragen.\n"
        "Stärkt\n"
        "Feen-Attacken."),
    [ITEM_SYRUPY_APPLE] = COMPOUND_STRING(
        "Ein Sirup-Apfel, der\n"
        "bestimmte Pokémon\n"
        "entwickelt."),
    [ITEM_UNREMARKABLE_TEACUP] = COMPOUND_STRING(
        "{FONT_NARROW}Eine schlichte\n"
        "Teeschale. Entwickelt\n"
        "ein Pokémon."),
    [ITEM_MASTERPIECE_TEACUP] = COMPOUND_STRING(
        "Eine edle Teeschale.\n"
        "Entwickelt ein\n"
        "Pokémon."),
    [ITEM_CORNERSTONE_MASK] = COMPOUND_STRING(
        "Gibt Ogerpon im\n"
        "Kampf den\n"
        "Gestein-Typ."),
    [ITEM_WELLSPRING_MASK] = COMPOUND_STRING(
        "Gibt Ogerpon im\n"
        "Kampf den\n"
        "Wasser-Typ."),
    [ITEM_HEARTHFLAME_MASK] = COMPOUND_STRING(
        "Gibt Ogerpon im\n"
        "Kampf den\n"
        "Feuer-Typ."),
    [ITEM_HEALTH_MOCHI] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}mit{ZWS}Beeren{ZWS}gefüllter{ZWS}Mochi,\n"
        "der{ZWS}die{ZWS}KP-Basispunkte{ZWS}eines\n"
        "Pokémon{ZWS}dauerhaft{ZWS}erhöht."),
    [ITEM_MUSCLE_MOCHI] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}mit{ZWS}Beeren{ZWS}gefüllter{ZWS}Mochi,\n"
        "der{ZWS}die{ZWS}Angriffs-{ZWS}Basispunkte\n"
        "eines{ZWS}PKMN{ZWS}dauerhaft{ZWS}erhöht."),
    [ITEM_RESIST_MOCHI] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}mit{ZWS}Beeren{ZWS}gefüllter{ZWS}Mochi,\n"
        "der{ZWS}die{ZWS}Vert.s-{ZWS}Basispunkte\n"
        "eines{ZWS}PKMN{ZWS}dauerhaft{ZWS}erhöht."),
    [ITEM_GENIUS_MOCHI] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht den\n"
        "Spez.-Angr.-Basiswert\n"
        "eines Pokémon."),
    [ITEM_CLEVER_MOCHI] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht den\n"
        "Spez.-Vert.-Basiswert\n"
        "eines Pokémon."),
    [ITEM_SWIFT_MOCHI] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein{ZWS}mit{ZWS}Beeren{ZWS}gefüllter{ZWS}Mochi,\n"
        "der{ZWS}die{ZWS}Init.-{ZWS}Basispunkte{ZWS}eines\n"
        "PKMN{ZWS}dauerhaft{ZWS}erhöht."),
    [ITEM_FRESH_START_MOCHI] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein mit Beeren gefüllter\n"
        "Mochi, der alle Basispunkte\n"
        "eines Pokémon zurücksetzt."),
    [ITEM_GLIMMERING_CHARM] = COMPOUND_STRING(
        "Mehr Tera-Stücke\n"
        "aus Raids."),
    [ITEM_METAL_ALLOY] = COMPOUND_STRING(
        "{FONT_NARROW}Ein seltsames Metall,\n"
        "das bestimmte Pokémon\n"
        "entwickelt."),
    [ITEM_STELLAR_TERA_SHARD] = COMPOUND_STRING(
        "{FONT_NARROW}Splitter, die entstehen\n"
        "können, wenn ein\n"
        "Tera-Pokémon fällt."),
    [ITEM_JUBILIFE_MUFFIN] = COMPOUND_STRING(
        "Spezialität aus\n"
        "Jubeldorf. Heilt alle\n"
        "Statusprobleme."),
    [ITEM_REMEDY] = COMPOUND_STRING(
        "Bitteres Pulver.\n"
        "Füllt 20 KP auf."),
    [ITEM_CHOICE_DUMPLING] = COMPOUND_STRING(
        "Knödel, der Kraft\n"
        "und Initiative\n"
        "erhöht."),
    [ITEM_SWAP_SNACK] = COMPOUND_STRING(
        "Snack, der\n"
        "Verteidigung und\n"
        "Fluchtwert erhöht."),
    [ITEM_TWICE_SPICED_RADISH] = COMPOUND_STRING(
        "Scharfer Rettich,\n"
        "der Angriff und Vert.\n"
        "erhöht."),
    [ITEM_POKESHI_DOLL] = COMPOUND_STRING(
        "Ein Holzspielzeug in\n"
        "Pokémon-Form.\n"
        "Verkäuflich."),
    [ITEM_DIVE_BALL] = COMPOUND_STRING(
        "Besser gegen\n"
        "Pokémon im Wasser."),
    [ITEM_DREAM_BALL] = COMPOUND_STRING(
        "Besser gegen\n"
        "schlafende Pokémon."),
    [ITEM_SUPER_POTION] = COMPOUND_STRING(
        "Füllt 60 KP eines\n"
        "Pokémon auf."),
    [ITEM_HYPER_POTION] = COMPOUND_STRING(
        "Füllt 120 KP eines\n"
        "Pokémon auf."),
    [ITEM_FRESH_WATER] = COMPOUND_STRING(
        "Mineralwasser. Füllt\n"
        "30 KP auf."),
    [ITEM_SODA_POP] = COMPOUND_STRING(
        "Sprudel. Füllt 50 KP\n"
        "auf."),
    [ITEM_LEMONADE] = COMPOUND_STRING(
        "Limonade. Füllt 70 KP\n"
        "auf."),
    [ITEM_ENERGY_POWDER] = COMPOUND_STRING(
        "Bitteres Pulver.\n"
        "Füllt 60 KP auf."),
    [ITEM_ENERGY_ROOT] = COMPOUND_STRING(
        "Bittere Wurzel. Füllt\n"
        "120 KP auf."),
    [ITEM_ICE_HEAL] = COMPOUND_STRING(
        "Taut ein gefrorenes\n"
        "Pokémon auf."),
    [ITEM_X_ATTACK] = COMPOUND_STRING(
        "Erhöht im Kampf den\n"
        "Angriff stark."),
    [ITEM_X_DEFENSE] = COMPOUND_STRING(
        "Erhöht im Kampf die\n"
        "Vert. stark."),
    [ITEM_X_SP_ATK] = COMPOUND_STRING(
        "Erhöht im Kampf den\n"
        "Spez.-Angr. stark."),
    [ITEM_X_SP_DEF] = COMPOUND_STRING(
        "Erhöht im Kampf die\n"
        "Spez.-Vert. stark."),
    [ITEM_X_SPEED] = COMPOUND_STRING(
        "Erhöht im Kampf die\n"
        "Initiative stark."),
    [ITEM_X_ACCURACY] = COMPOUND_STRING(
        "Erhöht im Kampf die\n"
        "Genauigkeit stark."),
    [ITEM_LIGHT_BALL] = COMPOUND_STRING(
        "Pikachu-Item.\n"
        "Verdoppelt Angriff\n"
        "und Spez.-Angr."),
    [ITEM_LEEK] = COMPOUND_STRING(
        "Lauchstange. Erhöht\n"
        "die Volltrefferquote\n"
        "von Porenta."),
    [ITEM_SOUL_DEW] = COMPOUND_STRING(
        "{FONT_NARROW}Stärkt Drachen- und\n"
        "Psycho-Attacken von\n"
        "Latios und Latias."),
    [ITEM_MENTAL_HERB] = COMPOUND_STRING(
        "{FONT_NARROW}Löst einmal Anziehung,\n"
        "Verhöhner und\n"
        "Ähnliches."),
    [ITEM_ASPEAR_BERRY] = COMPOUND_STRING(
        "Taut im Kampf ein\n"
        "gefrorenes Pokémon\n"
        "auf."),
    [ITEM_TM_FOCUS_PUNCH] = COMPOUND_STRING(
        "{FONT_NARROW}Angriff, der zuletzt\n"
        "erfolgt. Der Anwender\n"
        "schreckt evtl. zurück."),
    [ITEM_TM_DRAGON_CLAW] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender greift das\n"
        "Ziel mit riesigen,\n"
        "scharfen Klauen an."),
    [ITEM_TM_WATER_PULSE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. greift das Ziel mit einer\n"
        "Wasserwelle an. Getroffene\n"
        "Gegner werden evtl. verwirrt."),
    [ITEM_TM_CALM_MIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht Spezial-Angriff und\n"
        "Spezial-Verteidigung durch\n"
        "Konzentration."),
    [ITEM_TM_ROAR] = COMPOUND_STRING(
        "Verjagt das Ziel und\n"
        "ersetzt es durch ein\n"
        "anderes Pokémon."),
    [ITEM_TM_TOXIC] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. vergiftet das Ziel\n"
        "schwer. Der Schaden durch\n"
        "das Gift steigt mit der Zeit."),
    [ITEM_TM_HAIL] = COMPOUND_STRING(
        "{FONT_NARROW}Hagelsturm für fünf\n"
        "Runden. Schadet allen\n"
        "außer Eis-Pokémon."),
    [ITEM_TM_BULK_UP] = COMPOUND_STRING(
        "{FONT_NARROWER}Der{ZWS}Anwender{ZWS}spannt{ZWS}seine\n"
        "Muskeln{ZWS}an,{ZWS}um{ZWS}den{ZWS}Angriff{ZWS}und\n"
        "die{ZWS}Verteidigung{ZWS}zu{ZWS}erhöhen."),
    [ITEM_TM_BULLET_SEED] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender feuert fünfmal\n"
        "hintereinander mit großer\n"
        "Wucht Samen ab."),
    [ITEM_TM_HIDDEN_POWER] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Typ dieser Attacke\n"
        "ändert sich je nachdem,\n"
        "welches Pokémon sie einsetzt."),
    [ITEM_TM_SUNNY_DAY] = COMPOUND_STRING(
        "{FONT_NARROWER}Die{ZWS}Sonne{ZWS}brennt{ZWS}unbarmherzig\n"
        "fünf{ZWS}Rd.{ZWS}lang.{ZWS}Dadurch{ZWS}werden\n"
        "Att.{ZWS}vom{ZWS}Typ{ZWS}Feuer{ZWS}verstärkt."),
    [ITEM_TM_TAUNT] = COMPOUND_STRING(
        "{FONT_NARROWER}Bringt das Ziel in Rage. Dieses\n"
        "kann über drei Runden hinweg\n"
        "nur noch angreifen."),
    [ITEM_TM_ICE_BEAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. greift mit einem eisigen\n"
        "Strahl an, der getroffene\n"
        "Gegner evtl. einfriert."),
    [ITEM_TM_BLIZZARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein Schneesturm wütet, der\n"
        "gegnerische Pokémon\n"
        "einfrieren kann."),
    [ITEM_TM_HYPER_BEAM] = COMPOUND_STRING(
        "{FONT_NARROW}Starke Attacke, die den\n"
        "Anwender zwingt, eine\n"
        "Runde auszusetzen."),
    [ITEM_TM_LIGHT_SCREEN] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzeugt eine Lichtwand u.\n"
        "senkt den Schaden durch\n"
        "Spezial-Att. für fünf Rd.."),
    [ITEM_TM_PROTECT] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender verstärkt seine\n"
        "Abwehr und wird so vor jeder\n"
        "Attacke geschützt."),
    [ITEM_TM_RAIN_DANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. erzeugt starken Regen.\n"
        "Die Stärke von Wasser-Att.\n"
        "erhöht sich fünf Rd. lang."),
    [ITEM_TM_GIGA_DRAIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Starke Attacke! Absorbiert\n"
        "die Hälfte des angerichteten\n"
        "Schadens."),
    [ITEM_TM_SAFEGUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Team des Anwenders ist fünf\n"
        "Runden lang vor\n"
        "Statusproblemen geschützt."),
    [ITEM_TM_FRUSTRATION] = COMPOUND_STRING(
        "{FONT_NARROWER}Die Attacke wird stärker, je\n"
        "weniger der Anwender seinen\n"
        "Trainer mag."),
    [ITEM_TM_SOLAR_BEAM] = COMPOUND_STRING(
        "Absorbiert Licht in\n"
        "Runde 1. In Runde 2\n"
        "erfolgt der Angriff."),
    [ITEM_TM_IRON_TAIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Att. mit hartem Eisenschweif.\n"
        "Senkt evtl. den Vert.s-Wert\n"
        "des Zieles."),
    [ITEM_TM_THUNDERBOLT] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. greift mit einem starken\n"
        "Stromstoß an, der getroffene\n"
        "Gegner evtl. paralysiert."),
    [ITEM_TM_THUNDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine verheerende\n"
        "Elektro-Attacke, die das Ziel\n"
        "eventuell paralysiert."),
    [ITEM_TM_EARTHQUAKE] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender greift mit\n"
        "einem mächtigen Beben\n"
        "alles im Umkreis an."),
    [ITEM_TM_RETURN] = COMPOUND_STRING(
        "{FONT_NARROWER}Die Attacke wird stärker, je\n"
        "mehr der Anwender seinen\n"
        "Trainer mag."),
    [ITEM_TM_DIG] = COMPOUND_STRING(
        "{FONT_NARROWER}Der{ZWS}Anwender{ZWS}gräbt{ZWS}sich{ZWS}ein\n"
        "und{ZWS}verschwindet.{ZWS}Nach{ZWS}kurzer\n"
        "Zeit{ZWS}greift{ZWS}er{ZWS}das{ZWS}Ziel{ZWS}an."),
    [ITEM_TM_PSYCHIC] = COMPOUND_STRING(
        "{FONT_NARROW}Starke Psycho-Att., die\n"
        "evtl. die Spez.-Vert.\n"
        "des Zieles senkt."),
    [ITEM_TM_SHADOW_BALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Bewirft das Ziel mit einem\n"
        "gruseligen Ball u. senkt evtl.\n"
        "dessen Spez.-Vert.."),
    [ITEM_TM_BRICK_BREAK] = COMPOUND_STRING(
        "{FONT_NARROW}Durchbricht Barrieren\n"
        "wie Lichtschild und\n"
        "Reflektor."),
    [ITEM_TM_DOUBLE_TEAM] = COMPOUND_STRING(
        "{FONT_NARROW}Schnelle Doppelgänger\n"
        "erhöhen Vert. und\n"
        "Initiative."),
    [ITEM_TM_REFLECT] = COMPOUND_STRING(
        "{FONT_NARROWER}Lichtwand, die fünf Runden\n"
        "den Schaden von physischen\n"
        "gegn. Treffern reduziert."),
    [ITEM_TM_SHOCK_WAVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit schnellem\n"
        "Elektro-Schlag. Ausweichen\n"
        "nicht möglich."),
    [ITEM_TM_FLAMETHROWER] = COMPOUND_STRING(
        "{FONT_NARROWER}Starke Feuer-Attacke, durch\n"
        "die das Ziel eventuell\n"
        "Verbrennungen erleidet."),
    [ITEM_TM_SLUDGE_BOMB] = COMPOUND_STRING(
        "Wirft Schlamm auf\n"
        "das Ziel. Dieses wird\n"
        "eventuell vergiftet."),
    [ITEM_TM_SANDSTORM] = COMPOUND_STRING(
        "{FONT_NARROWER}Sandsturm für fünf Runden.\n"
        "Kein Effekt bei Gestein, Boden\n"
        "und Stahl."),
    [ITEM_TM_FIRE_BLAST] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuersbrunst, die das Ziel\n"
        "versengt und ihm eventuell\n"
        "Verbrennungen zufügt."),
    [ITEM_TM_ROCK_TOMB] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit Felsen. Bei Erfolg\n"
        "wird der Initiative-Wert des\n"
        "Zieles gesenkt."),
    [ITEM_TM_AERIAL_ACE] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender irritiert das\n"
        "Ziel mit schnellen Bewegungen\n"
        "und greift an."),
    [ITEM_TM_TORMENT] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. erzürnt das Ziel, um den\n"
        "wiederholten Einsatz\n"
        "derselben Att. zu erschweren."),
    [ITEM_TM_FACADE] = COMPOUND_STRING(
        "{FONT_NARROW}Doppelte Stärke nach\n"
        "Verbrennung, Paralyse\n"
        "oder Vergiftung."),
    [ITEM_TM_SECRET_POWER] = COMPOUND_STRING(
        "Die Wirkung dieser\n"
        "Attacke ist\n"
        "ortsabhängig."),
    [ITEM_TM_REST] = COMPOUND_STRING(
        "{FONT_NARROWER}Die KP des Anwenders werden\n"
        "aufgefüllt. Dafür wird er\n"
        "allerdings schläfrig."),
    [ITEM_TM_ATTRACT] = COMPOUND_STRING(
        "{FONT_NARROW}Angriff auf Anwender\n"
        "vom anderen Geschlecht\n"
        "wird unwahrscheinlich."),
    [ITEM_TM_THIEF] = COMPOUND_STRING(
        "{FONT_NARROWER}Gegnerisches Item kann\n"
        "gestohlen werden, wenn\n"
        "Anwender kein Item hält."),
    [ITEM_TM_STEEL_WING] = COMPOUND_STRING(
        "{FONT_NARROW}Anw. greift mit harten\n"
        "Flügeln an. Seine Vert.\n"
        "wird evtl. erhöht."),
    [ITEM_TM_SKILL_SWAP] = COMPOUND_STRING(
        "Anwender tauscht\n"
        "seine Fähigkeit mit\n"
        "der des Zieles."),
    [ITEM_TM_SNATCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Raubt den Effekt heilender\n"
        "oder Werte verändernder\n"
        "Attacken des Zieles."),
    [ITEM_TM_OVERHEAT] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit voller Kraft, der\n"
        "die Offensivkraft des Anw.\n"
        "durch den Rückstoß senkt."),
    [ITEM_TM51] = COMPOUND_STRING(
        "Feuert zwei bis fünf\n"
        "Eiszapfen auf das\n"
        "Ziel."),
    [ITEM_TM52] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. springt u. landet in der\n"
        "nächsten Runde auf dem Ziel.\n"
        "Das Ziel wird evtl. paralysiert."),
    [ITEM_TM53] = COMPOUND_STRING(
        "{FONT_NARROW}Angriff mit Lehm, der\n"
        "den Initiative-Wert des\n"
        "Zieles senkt."),
    [ITEM_TM54] = COMPOUND_STRING(
        "{FONT_NARROW}Wirft zwei- bis fünfmal\n"
        "in Folge Felsblöcke auf\n"
        "das Ziel."),
    [ITEM_TM55] = COMPOUND_STRING(
        "{FONT_NARROW}Das Ziel wird von einem\n"
        "Eisstrahl getroffen und\n"
        "friert eventuell ein."),
    [ITEM_TM56] = COMPOUND_STRING(
        "{FONT_NARROWER}Nach der Att. eilt der Anw.\n"
        "zurück u. tauscht den Platz\n"
        "mit einem anderen PKMN."),
    [ITEM_TM57] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird mit Münzen\n"
        "beworfen. Das Geld wird nach\n"
        "dem Kampf aufgesammelt."),
    [ITEM_TM58] = COMPOUND_STRING(
        "{FONT_NARROWER}Nach fatalen Attacken bleibt\n"
        "stets 1 KP übrig. Misserfolg\n"
        "bei Wiederholung möglich."),
    [ITEM_TM59] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. schleudert sein Item auf\n"
        "das Ziel. Stärke u. Effekt der\n"
        "Att. hängen vom Item ab."),
    [ITEM_TM60] = COMPOUND_STRING(
        "{FONT_NARROWER}Entzieht dem Ziel Energie. Die\n"
        "Hälfte des Schadens wird den\n"
        "KP des Anw. zugerechnet."),
    [ITEM_TM61] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender feuert unheimliche\n"
        "Flammen ab, die beim Ziel\n"
        "Verbrennungen verursachen."),
    [ITEM_TM62] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender tauscht\n"
        "seinen Initiative-Wert\n"
        "mit dem des Zieles."),
    [ITEM_TM63] = COMPOUND_STRING(
        "{FONT_NARROWER}Entzieht dem Ziel Energie. Die\n"
        "Hälfte des Schadens wird den\n"
        "KP des Anw. zugerechnet."),
    [ITEM_TM65] = COMPOUND_STRING(
        "{FONT_NARROWER}Greift das Ziel mit einer\n"
        "scharfen Klaue aus Schatten\n"
        "an. Hohe Volltrefferquote."),
    [ITEM_TM67] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. beißt mit eiskalten\n"
        "Reißzähnen zu. Ziel schreckt\n"
        "evtl. zurück oder friert ein."),
    [ITEM_TM68] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. rennt mit seiner ganzen\n"
        "Kraft gegen das Ziel an u.\n"
        "muss dann eine Runde ruhen."),
    [ITEM_TM69] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. reduziert so gut wie\n"
        "möglich den Luftwiderstand.\n"
        "Erhöht den Init.-Wert stark."),
    [ITEM_TM70] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. erzeugt einen bizarren\n"
        "Raum, in dem langsame PKMN\n"
        "fünf Rd. lang zuerst agieren."),
    [ITEM_TM71] = COMPOUND_STRING(
        "{FONT_NARROWER}Anwender schleudert scharfe\n"
        "Steine auf das Ziel. Hohe\n"
        "Volltrefferquote."),
    [ITEM_TM72] = COMPOUND_STRING(
        "{FONT_NARROWER}Nach der Att. eilt der Anw.\n"
        "zurück u. tauscht den Platz\n"
        "mit einem anderen PKMN."),
    [ITEM_TM73] = COMPOUND_STRING(
        "{FONT_NARROWER}Ein schneidender Hieb, der das\n"
        "Ziel eventuell vergiftet. Hat\n"
        "eine hohe Volltrefferquote."),
    [ITEM_TM74] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine verzerrte Drehattacke.\n"
        "Je langsamer der Anw., desto\n"
        "mehr Schaden fügt er zu."),
    [ITEM_TM76] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit Gesang. Singt der\n"
        "Anwender mit allen im Kanon,\n"
        "steigt die Stärke."),
    [ITEM_TM77] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. hypnotisiert sich selbst,\n"
        "um die Statusveränderungen\n"
        "des Zieles zu kopieren."),
    [ITEM_TM79] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}greift{ZWS}mit{ZWS}fürchterlicher\n"
        "Aura{ZWS}schlechter{ZWS}Gedanken{ZWS}an.\n"
        "Ziel{ZWS}schreckt{ZWS}evtl.{ZWS}zurück."),
    [ITEM_TM80] = COMPOUND_STRING(
        "{FONT_NARROWER}Nach der Att. eilt der Anw.\n"
        "zurück u. tauscht den Platz\n"
        "mit einem anderen PKMN."),
    [ITEM_TM81] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender führt eine\n"
        "Attacke aus, die einer\n"
        "Scherenbewegung ähnelt."),
    [ITEM_TM82] = COMPOUND_STRING(
        "{FONT_NARROWER}Fängt gegnerische Pokémon\n"
        "mit einem elektrischen Netz\n"
        "und senkt deren Initiative."),
    [ITEM_TM83] = COMPOUND_STRING(
        "{FONT_NARROWER}Schneideangriff mit einer\n"
        "scharfen Muschelschale. Senkt\n"
        "evtl. die Vert. des Zieles."),
    [ITEM_TM84] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw.{ZWS}greift{ZWS}das{ZWS}Ziel{ZWS}mit{ZWS}seiner\n"
        "schlagfesten{ZWS}Rute{ZWS}zwei-{ZWS}bis\n"
        "fünfmal{ZWS}hintereinander{ZWS}an."),
    [ITEM_TM85] = COMPOUND_STRING(
        "{FONT_NARROWER}Wirkt nur auf schlafende\n"
        "Ziele. Angreifer erhält 50 %\n"
        "des Schadens als KP."),
    [ITEM_TM87] = COMPOUND_STRING(
        "{FONT_NARROW}Verwirrt das Ziel und\n"
        "erhöht dessen\n"
        "Angriffs-Wert stark."),
    [ITEM_TM88] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. pickt das Ziel, nimmt die\n"
        "Beere, falls das Ziel eine\n"
        "trägt, u. erhält ihren Effekt."),
    [ITEM_TM89] = COMPOUND_STRING(
        "{FONT_NARROWER}Nach der Att. eilt der Anw.\n"
        "zurück u. tauscht den Platz\n"
        "mit einem anderen PKMN."),
    [ITEM_TM90] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Angreifer erschafft aus\n"
        "ein paar eigenen KP einen Klon,\n"
        "der als Ablenkung dient."),
    [ITEM_TM91] = COMPOUND_STRING(
        "{FONT_NARROWER}Entfesselt konzentrierte\n"
        "Lichtenergie. Die Spez.-Vert.\n"
        "des Zieles sinkt evtl.."),
    [ITEM_TM92] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. erzeugt einen bizarren\n"
        "Raum, in dem langsame PKMN\n"
        "fünf Rd. lang zuerst agieren."),
    [ITEM_TM94] = COMPOUND_STRING(
        "Ein Angriff, der dem\n"
        "Ziel zumindest 1 KP\n"
        "lässt."),
    [ITEM_TM95] = COMPOUND_STRING(
        "{FONT_NARROWER}Das Ziel wird mit einer\n"
        "Luftklinge angegriffen. Ziel\n"
        "schreckt eventuell zurück."),
    [ITEM_TM96] = COMPOUND_STRING(
        "{FONT_NARROWER}Der Anwender durchbohrt das\n"
        "Ziel mit seinem spitzen Horn.\n"
        "Diese Attacke trifft immer."),
    [ITEM_TM97] = COMPOUND_STRING(
        "{FONT_NARROWER}Anw. dreht schwungvoll seinen\n"
        "Körper u. fügt allen PKMN im\n"
        "Umkreis dabei Schaden zu."),
    [ITEM_TM98] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine mächtige Attacke, durch\n"
        "die das Ziel eventuell\n"
        "zurückschreckt."),
    [ITEM_TM99] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff mit einem starken\n"
        "Lichtstrahl, der dem Gegner\n"
        "Schaden zufügt."),
    [ITEM_HM_SURF] = COMPOUND_STRING(
        "{FONT_NARROW}Der Anwender greift mit\n"
        "einer gewaltigen Welle\n"
        "alles im Umkreis an."),
    [ITEM_HM_WATERFALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Eine mächtige Attacke, durch\n"
        "die das Ziel eventuell\n"
        "zurückschreckt."),
    [ITEM_FINE_REMEDY] = COMPOUND_STRING(
        "Bitteres Heilmittel.\n"
        "Füllt 50 KP auf."),
    [ITEM_SUPERB_REMEDY] = COMPOUND_STRING(
        "Starkes Heilmittel.\n"
        "Füllt 200 KP auf."),
    [ITEM_AUX_EVASION] = COMPOUND_STRING(
        "Erhöht im Kampf den\n"
        "Fluchtwert stark."),
    [ITEM_AUX_GUARD] = COMPOUND_STRING(
        "Erhöht im Kampf\n"
        "Vert. und Spez.-Vert.\n"
        "stark."),
    [ITEM_AUX_POWER] = COMPOUND_STRING(
        "Erhöht im Kampf\n"
        "Angr. und Spez.-Angr.\n"
        "stark."),
    [ITEM_AUX_POWERGUARD] = COMPOUND_STRING(
        "Erhöht im Kampf\n"
        "Angriff und\n"
        "Verteidigung stark."),
};

const u8 *const gTourmalineAbilityDescsDe[ABILITIES_COUNT] =
{
    [ABILITY_NONE] = COMPOUND_STRING(
        "Keine Fähigkeit."),
    [ABILITY_STENCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Kann Ziele zurückschrecken lassen. Gift-Attacken +30 %."),
    [ABILITY_DRIZZLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ruft bei Kampfantritt Regen herbei."),
    [ABILITY_SPEED_BOOST] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht in jeder Runde die Initiative."),
    [ABILITY_BATTLE_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Keine Volltreffer. Verteidigung +20 %."),
    [ABILITY_STURDY] = COMPOUND_STRING(
        "{FONT_NARROWER}Bietet Schutz gegen K.O.-Treffer."),
    [ABILITY_DAMP] = COMPOUND_STRING(
        "{FONT_NARROWER}Verhindert Explosionen. Halbiert Feuer-Schaden."),
    [ABILITY_LIMBER] = COMPOUND_STRING(
        "Verhindert Paralyse."),
    [ABILITY_SAND_VEIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht in Sandstürmen den Fluchtwert."),
    [ABILITY_STATIC] = COMPOUND_STRING(
        "{FONT_NARROWER}Kann bei Berührung paralysieren."),
    [ABILITY_VOLT_ABSORB] = COMPOUND_STRING(
        "{FONT_NARROW}Wandelt Elektrizität in KP um."),
    [ABILITY_WATER_ABSORB] = COMPOUND_STRING(
        "Wandelt Wasser in KP um."),
    [ABILITY_CLOUD_NINE] = COMPOUND_STRING(
        "{FONT_NARROWER}Alle Wettereffekte werden aufgehoben."),
    [ABILITY_COMPOUND_EYES] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht die Genauigkeit von Attacken."),
    [ABILITY_INSOMNIA] = COMPOUND_STRING(
        "Verhindert Einschlafen."),
    [ABILITY_COLOR_CHANGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Typ{ZWS}des{ZWS}Anw.{ZWS}wird{ZWS}zu{ZWS}dem{ZWS}der{ZWS}gegn.{ZWS}Att."),
    [ABILITY_IMMUNITY] = COMPOUND_STRING(
        "Verhindert Vergiftungen."),
    [ABILITY_FLASH_FIRE] = COMPOUND_STRING(
        "Steigt, wenn v. Feuer getr."),
    [ABILITY_SHIELD_DUST] = COMPOUND_STRING(
        "{FONT_NARROWER}Blockiert Zusatz-Effekte gegn.r Att.."),
    [ABILITY_OWN_TEMPO] = COMPOUND_STRING(
        "Verhindert Verwirrung."),
    [ABILITY_SUCTION_CUPS] = COMPOUND_STRING(
        "{FONT_NARROWER}Kann nicht ausgewechselt werden. Verteidigung +20 %."),
    [ABILITY_INTIMIDATE] = COMPOUND_STRING(
        "Senkt Angriff des Gegners."),
    [ABILITY_SHADOW_TAG] = COMPOUND_STRING(
        "{FONT_NARROW}Hindert Gegner an der Flucht."),
    [ABILITY_ROUGH_SKIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Verletzt Angreifer bei Berührung."),
    [ABILITY_WONDER_GUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Nur sehr effektive Treffer schaden."),
    [ABILITY_LEVITATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Schwebt: immun gegen Boden, dritter Typ Flug."),
    [ABILITY_EFFECT_SPORE] = COMPOUND_STRING(
        "Gibt bei Kontakt Sporen ab."),
    [ABILITY_SYNCHRONIZE] = COMPOUND_STRING(
        "{FONT_NARROW}Gibt Stat.-Probleme weiter."),
    [ABILITY_CLEAR_BODY] = COMPOUND_STRING(
        "{FONT_NARROWER}Verhindert Absenken der Werte evtl."),
    [ABILITY_NATURAL_CURE] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt bei Austausch Statusprobleme."),
    [ABILITY_SERENE_GRACE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht Chance auf Zusatz-Effekte."),
    [ABILITY_SWIFT_SWIM] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei Regen steigt die Init. des PKMN."),
    [ABILITY_CHLOROPHYLL] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht bei Sonnenschein die Initiative."),
    [ABILITY_TRACE] = COMPOUND_STRING(
        "{FONT_NARROWER}Das PKMN kopiert Fähigk. des Gegners."),
    [ABILITY_HUGE_POWER] = COMPOUND_STRING(
        "Stärkt physische Attacken."),
    [ABILITY_POISON_POINT] = COMPOUND_STRING(
        "Vergiftet bei Berührung."),
    [ABILITY_INNER_FOCUS] = COMPOUND_STRING(
        "{FONT_NARROW}Verhindert Zurückschrecken."),
    [ABILITY_WATER_VEIL] = COMPOUND_STRING(
        "Verhindert Verbrennungen."),
    [ABILITY_MAGNET_PULL] = COMPOUND_STRING(
        "{FONT_NARROWER}Hindert Stahl-Pokémon an der Flucht."),
    [ABILITY_SOUNDPROOF] = COMPOUND_STRING(
        "{FONT_NARROWER}Volle Immunität gegen alle Lärm-Att.."),
    [ABILITY_RAIN_DISH] = COMPOUND_STRING(
        "{FONT_NARROWER}Regeneriert bei Regen nach und nach KP."),
    [ABILITY_SAND_STREAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzeugt bei Kampfantritt Sandstürme."),
    [ABILITY_PRESSURE] = COMPOUND_STRING(
        "{FONT_NARROWER}Steigert den AP-Verbrauch des Gegners."),
    [ABILITY_THICK_FAT] = COMPOUND_STRING(
        "Schutz vor Hitze und Kälte."),
    [ABILITY_EARLY_BIRD] = COMPOUND_STRING(
        "Schnelles Aufwachen."),
    [ABILITY_FLAME_BODY] = COMPOUND_STRING(
        "Verbrennt bei Berührung."),
    [ABILITY_RUN_AWAY] = COMPOUND_STRING(
        "{FONT_NARROWER}Flucht klappt immer. Unter halben KP: Initiative +50 %."),
    [ABILITY_KEEN_EYE] = COMPOUND_STRING(
        "{FONT_NARROWER}Verhindert Verlust der Genauigkeit."),
    [ABILITY_HYPER_CUTTER] = COMPOUND_STRING(
        "Verhindert Angriff-Reduz."),
    [ABILITY_PICKUP] = COMPOUND_STRING(
        "{FONT_NARROW}Hebt gelegentlich Items auf."),
    [ABILITY_TRUANT] = COMPOUND_STRING(
        "{FONT_NARROWER}Faulenzt jede zweite Runde, kann dann aber Tagedieb nutzen."),
    [ABILITY_HUSTLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht Angriffs-Wert, senkt Genauigk.."),
    [ABILITY_CUTE_CHARM] = COMPOUND_STRING(
        "{FONT_NARROWER}Kann bei Kontakt betörend wirken."),
    [ABILITY_FORECAST] = COMPOUND_STRING(
        "Ist vom Wetter abhängig."),
    [ABILITY_STICKY_HOLD] = COMPOUND_STRING(
        "Verhindert Item-Diebstahl."),
    [ABILITY_SHED_SKIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Das PKMN heilt evtl. seine Statusprobl.."),
    [ABILITY_GUTS] = COMPOUND_STRING(
        "{FONT_NARROWER}Steigert Angriff bei Statusproblemen."),
    [ABILITY_MARVEL_SCALE] = COMPOUND_STRING(
        "{FONT_NARROWER}Steigert bei Statusprobl.n die Vert.."),
    [ABILITY_LIQUID_OOZE] = COMPOUND_STRING(
        "Saug-Attacken schädigen."),
    [ABILITY_OVERGROW] = COMPOUND_STRING(
        "{FONT_NARROWER}Pflanzen-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_BLAZE] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuer-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_TORRENT] = COMPOUND_STRING(
        "{FONT_NARROWER}Wasser-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_SWARM] = COMPOUND_STRING(
        "{FONT_NARROWER}Käfer-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_ROCK_HEAD] = COMPOUND_STRING(
        "Verh. Rückstoß-Schaden."),
    [ABILITY_DROUGHT] = COMPOUND_STRING(
        "Erzeugt Sonne im Kampf."),
    [ABILITY_ARENA_TRAP] = COMPOUND_STRING(
        "{FONT_NARROWER}Hindert Gegner im Kampf an der Flucht."),
    [ABILITY_VITAL_SPIRIT] = COMPOUND_STRING(
        "Verhindert Einschlafen."),
    [ABILITY_WHITE_SMOKE] = COMPOUND_STRING(
        "{FONT_NARROWER}Verhindert das Absenken der Werte."),
    [ABILITY_PURE_POWER] = COMPOUND_STRING(
        "Stärkt physische Attacken."),
    [ABILITY_SHELL_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Keine Volltreffer. Sp.-Verteidigung +20 %."),
    [ABILITY_AIR_LOCK] = COMPOUND_STRING(
        "{FONT_NARROWER}Alle Wettereffekte werden aufgehoben."),
    [ABILITY_TANGLED_FEET] = COMPOUND_STRING(
        "{FONT_NARROWER}Verwirrt: Fluchtwert und Initiative +50 %."),
    [ABILITY_MOTOR_DRIVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht Init. nach einer Elektro-Att.."),
    [ABILITY_RIVALRY] = COMPOUND_STRING(
        "{FONT_NARROWER}Gegen gleiches Geschlecht +25 %, sonst kein Nachteil."),
    [ABILITY_STEADFAST] = COMPOUND_STRING(
        "{FONT_NARROWER}Zurückschrecken erhöht die Init."),
    [ABILITY_GLUTTONY] = COMPOUND_STRING(
        "{FONT_NARROWER}Isst Beeren schon bei halben KP."),
    [ABILITY_ANGER_POINT] = COMPOUND_STRING(
        "{FONT_NARROWER}Volltreffer maximiert den Angriff."),
    [ABILITY_UNBURDEN] = COMPOUND_STRING(
        "{FONT_NARROW}Itemverlust erhöht die Init."),
    [ABILITY_HEATPROOF] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt die Stärke von Feuer-Attacken."),
    [ABILITY_SIMPLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Verdoppelt Werteveränderungen."),
    [ABILITY_DRY_SKIN] = COMPOUND_STRING(
        "{FONT_NARROW}Hitze schadet, Wasser heilt."),
    [ABILITY_DOWNLOAD] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht Angriff passend zum Gegner."),
    [ABILITY_IRON_FIST] = COMPOUND_STRING(
        "{FONT_NARROWER}Steigert die Effektivität von Box-Att.."),
    [ABILITY_POISON_HEAL] = COMPOUND_STRING(
        "Heilt bei Vergiftungen KP."),
    [ABILITY_ADAPTABILITY] = COMPOUND_STRING(
        "{FONT_NARROWER}Steigert Attacken desselben Typs."),
    [ABILITY_SKILL_LINK] = COMPOUND_STRING(
        "{FONT_NARROWER}Mehrfach-Attacken treffen maximal."),
    [ABILITY_HYDRATION] = COMPOUND_STRING(
        "{FONT_NARROW}Heilt bei Regen Statusprobleme."),
    [ABILITY_SOLAR_POWER] = COMPOUND_STRING(
        "{FONT_NARROW}Sonne stärkt, kostet aber KP."),
    [ABILITY_QUICK_FEET] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht bei Statusprobl.n die Init.."),
    [ABILITY_NORMALIZE] = COMPOUND_STRING(
        "{FONT_NARROWER}Alle{ZWS}Att.{ZWS}des{ZWS}PKMN{ZWS}werden{ZWS}zu{ZWS}Normal-Att."),
    [ABILITY_SNIPER] = COMPOUND_STRING(
        "{FONT_NARROWER}Steigert den Schaden von Volltreffern."),
    [ABILITY_MAGIC_GUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Nur Attacken richten Schaden an."),
    [ABILITY_NO_GUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Att. des PKMN u. des Gegners treffen."),
    [ABILITY_STALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Handelt zuletzt, dafür Vert. und Sp.-Vert. +30 %."),
    [ABILITY_TECHNICIAN] = COMPOUND_STRING(
        "Stärkt schwache Attacken."),
    [ABILITY_LEAF_GUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei Sonne: kein Statusproblem und KP-Heilung."),
    [ABILITY_KLUTZ] = COMPOUND_STRING(
        "{FONT_NARROWER}Kann keine Items nutzen, dafür Angriff und Sp.-Angriff +30 %."),
    [ABILITY_MOLD_BREAKER] = COMPOUND_STRING(
        "{FONT_NARROWER}Attacken ignorieren Fähigkeiten."),
    [ABILITY_SUPER_LUCK] = COMPOUND_STRING(
        "{FONT_NARROW}Erhöht die Volltrefferquote."),
    [ABILITY_AFTERMATH] = COMPOUND_STRING(
        "{FONT_NARROW}Schadet dem Gegner beim K.O."),
    [ABILITY_ANTICIPATION] = COMPOUND_STRING(
        "{FONT_NARROWER}Spürt{ZWS}Gefahren.{ZWS}Sp.-Verteidigung{ZWS}+30{ZWS}%."),
    [ABILITY_FOREWARN] = COMPOUND_STRING(
        "{FONT_NARROWER}Warnt vor Attacken. Bei vollen KP: Sp.-Angriff +30 %."),
    [ABILITY_UNAWARE] = COMPOUND_STRING(
        "{FONT_NARROWER}Ignoriert Wechsel der Werte des Zieles."),
    [ABILITY_TINTED_LENS] = COMPOUND_STRING(
        "{FONT_NARROWER}Verstärkt nicht sehr effektive Att.."),
    [ABILITY_FILTER] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt die Stärke sehr effektiver Att.."),
    [ABILITY_SLOW_START] = COMPOUND_STRING(
        "{FONT_NARROWER}Fünf Runden lang Angriff und Initiative +50 %."),
    [ABILITY_SCRAPPY] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal und Kampf treffen Geister."),
    [ABILITY_SOLID_ROCK] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt die Stärke sehr effektiver Att.."),
    [ABILITY_SNOW_WARNING] = COMPOUND_STRING(
        "{FONT_NARROWER}Löst bei Kampfantritt Hagel aus."),
    [ABILITY_HONEY_GATHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Nascht Honig: heilt jede Runde KP und sammelt Honig."),
    [ABILITY_FRISK] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt Auskunft über gegnerische Items."),
    [ABILITY_RECKLESS] = COMPOUND_STRING(
        "{FONT_NARROWER}Verstärkt Att. mit Rückstoß-Schaden."),
    [ABILITY_MULTITYPE] = COMPOUND_STRING(
        "Typ passend zur Tafel."),
    [ABILITY_FLOWER_GIFT] = COMPOUND_STRING(
        "Sonne stärkt das Team."),
    [ABILITY_BAD_DREAMS] = COMPOUND_STRING(
        "{FONT_NARROWER}Fügt schlafenden Gegnern Schaden zu."),
    [ABILITY_PICKPOCKET] = COMPOUND_STRING(
        "{FONT_NARROW}Stiehlt bei Treffern das Item."),
    [ABILITY_SHEER_FORCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Mehr Kraft statt Zusatzeffekten."),
    [ABILITY_CONTRARY] = COMPOUND_STRING(
        "{FONT_NARROWER}Statusveränderungen werden umgekehrt."),
    [ABILITY_UNNERVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Gegner können keine Beeren essen."),
    [ABILITY_DEFIANT] = COMPOUND_STRING(
        "{FONT_NARROWER}Sinken{ZWS}Werte,{ZWS}steigt{ZWS}der{ZWS}Angriffs-Wert."),
    [ABILITY_DEFEATIST] = COMPOUND_STRING(
        "{FONT_NARROWER}Unter halben KP: Initiative verdoppelt."),
    [ABILITY_CURSED_BODY] = COMPOUND_STRING(
        "{FONT_NARROWER}Blockiert gelegentlich Attacken."),
    [ABILITY_HEALER] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt jede Runde KP und kann Partner kurieren."),
    [ABILITY_FRIEND_GUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Verringert{ZWS}den{ZWS}Schaden{ZWS}an{ZWS}Mitstreitern."),
    [ABILITY_WEAK_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Treffer: Vert. sinkt, Init. steigt."),
    [ABILITY_HEAVY_METAL] = COMPOUND_STRING(
        "{FONT_NARROWER}Verdoppelt das Gewicht. Verteidigung +30 %."),
    [ABILITY_LIGHT_METAL] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert das Gewicht. Initiative +30 %."),
    [ABILITY_MULTISCALE] = COMPOUND_STRING(
        "{FONT_NARROW}Weniger Schaden bei vollen KP."),
    [ABILITY_TOXIC_BOOST] = COMPOUND_STRING(
        "Gift erhöht den Angriff."),
    [ABILITY_FLARE_BOOST] = COMPOUND_STRING(
        "{FONT_NARROWER}Verbrennung erhöht den Spez.-Angr."),
    [ABILITY_HARVEST] = COMPOUND_STRING(
        "{FONT_NARROW}Erzeugt evtl. eine Beere neu."),
    [ABILITY_TELEPATHY] = COMPOUND_STRING(
        "{FONT_NARROWER}Weicht Attacken von Partnern aus."),
    [ABILITY_MOODY] = COMPOUND_STRING(
        "{FONT_NARROW}Werte ändern sich jede Runde."),
    [ABILITY_POISON_TOUCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt-Attacken vergiften evtl."),
    [ABILITY_REGENERATOR] = COMPOUND_STRING(
        "Heilt KP beim Auswechseln."),
    [ABILITY_BIG_PECKS] = COMPOUND_STRING(
        "{FONT_NARROWER}Verteidigung kann nicht sinken. Flug-Attacken +30 %."),
    [ABILITY_SAND_RUSH] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht in Sandstürmen die Initiative."),
    [ABILITY_WONDER_SKIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Weicht evtl. Status-Attacken aus."),
    [ABILITY_ANALYTIC] = COMPOUND_STRING(
        "{FONT_NARROW}Stärker, wenn zuletzt am Zug."),
    [ABILITY_ILLUSION] = COMPOUND_STRING(
        "{FONT_NARROW}Tarnt sich als Teammitglied."),
    [ABILITY_IMPOSTER] = COMPOUND_STRING(
        "{FONT_NARROWER}Kämpft als Kopie seines Gegenübers."),
    [ABILITY_INFILTRATOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Überwindet gegn. Schilde u. greift an."),
    [ABILITY_MUMMY] = COMPOUND_STRING(
        "{FONT_NARROWER}Überträgt Fähigkeit bei Kontakt."),
    [ABILITY_MOXIE] = COMPOUND_STRING(
        "K.O. erhöht den Angriff."),
    [ABILITY_JUSTIFIED] = COMPOUND_STRING(
        "{FONT_NARROWER}Unlicht-Treffer erhöht Angriff."),
    [ABILITY_RATTLED] = COMPOUND_STRING(
        "{FONT_NARROW}Angst erhöht die Initiative."),
    [ABILITY_MAGIC_BOUNCE] = COMPOUND_STRING(
        "{FONT_NARROW}Wirft Status-Attacken zurück."),
    [ABILITY_SAP_SIPPER] = COMPOUND_STRING(
        "{FONT_NARROWER}Pflanzen-Treffer erhöht Angriff."),
    [ABILITY_PRANKSTER] = COMPOUND_STRING(
        "{FONT_NARROWER}Ermöglicht Erstschlag mit Status-Att.."),
    [ABILITY_SAND_FORCE] = COMPOUND_STRING(
        "Stärker im Sandsturm."),
    [ABILITY_IRON_BARBS] = COMPOUND_STRING(
        "Schadet bei Kontakt."),
    [ABILITY_ZEN_MODE] = COMPOUND_STRING(
        "{FONT_NARROW}Ändert die Form bei halben KP."),
    [ABILITY_VICTORY_STAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht die Genauigk. aller Team-PKMN."),
    [ABILITY_TURBOBLAZE] = COMPOUND_STRING(
        "{FONT_NARROWER}Attacken ignorieren Fähigkeiten."),
    [ABILITY_TERAVOLT] = COMPOUND_STRING(
        "{FONT_NARROWER}Attacken ignorieren Fähigkeiten."),
    [ABILITY_AROMA_VEIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Schützt Team vor Attacken-Sperren."),
    [ABILITY_FLOWER_VEIL] = COMPOUND_STRING(
        "Schützt Pflanzen-Partner."),
    [ABILITY_CHEEK_POUCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt beim Konsum von Beeren KP."),
    [ABILITY_PROTEAN] = COMPOUND_STRING(
        "{FONT_NARROW}Nimmt den Typ der Attacke an."),
    [ABILITY_FUR_COAT] = COMPOUND_STRING(
        "{FONT_NARROW}Halbiert physischen Schaden."),
    [ABILITY_MAGICIAN] = COMPOUND_STRING(
        "{FONT_NARROW}Stiehlt das Item des Gegners."),
    [ABILITY_BULLETPROOF] = COMPOUND_STRING(
        "{FONT_NARROWER}Blockt Ball- und Bomben-Attacken."),
    [ABILITY_COMPETITIVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Wertesenkung erhöht Spez.-Angr."),
    [ABILITY_STRONG_JAW] = COMPOUND_STRING(
        "Stärkt Biss-Attacken."),
    [ABILITY_REFRIGERATE] = COMPOUND_STRING(
        "{FONT_NARROW}Normal-Attacken werden Eis."),
    [ABILITY_SWEET_VEIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Alle{ZWS}Team-PKMN{ZWS}können{ZWS}nicht{ZWS}einschlafen."),
    [ABILITY_STANCE_CHANGE] = COMPOUND_STRING(
        "{FONT_NARROW}Wechselt im Kampf die Form."),
    [ABILITY_GALE_WINGS] = COMPOUND_STRING(
        "{FONT_NARROWER}Flug-Attacken greifen zuerst an."),
    [ABILITY_MEGA_LAUNCHER] = COMPOUND_STRING(
        "Stärkt Puls-Attacken."),
    [ABILITY_GRASS_PELT] = COMPOUND_STRING(
        "Grasfeld erhöht die Vert."),
    [ABILITY_SYMBIOSIS] = COMPOUND_STRING(
        "Gibt Partnern sein Item."),
    [ABILITY_TOUGH_CLAWS] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht die Stärke von direkten Att.."),
    [ABILITY_PIXILATE] = COMPOUND_STRING(
        "{FONT_NARROW}Normal-Attacken werden Fee."),
    [ABILITY_GOOEY] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt senkt die Init. des Gegners."),
    [ABILITY_AERILATE] = COMPOUND_STRING(
        "{FONT_NARROW}Normal-Attacken werden Flug."),
    [ABILITY_PARENTAL_BOND] = COMPOUND_STRING(
        "{FONT_NARROW}Elternteil und Kind greifen an."),
    [ABILITY_DARK_AURA] = COMPOUND_STRING(
        "{FONT_NARROW}Stärkt alle Unlicht-Attacken."),
    [ABILITY_FAIRY_AURA] = COMPOUND_STRING(
        "Stärkt alle Feen-Attacken."),
    [ABILITY_AURA_BREAK] = COMPOUND_STRING(
        "{FONT_NARROW}Kehrt die Wirkung von Auren um."),
    [ABILITY_PRIMORDIAL_SEA] = COMPOUND_STRING(
        "Ruft starken Regen herbei."),
    [ABILITY_DESOLATE_LAND] = COMPOUND_STRING(
        "{FONT_NARROWER}Ruft extremes Sonnenlicht herbei."),
    [ABILITY_DELTA_STREAM] = COMPOUND_STRING(
        "Ruft starke Winde herbei."),
    [ABILITY_STAMINA] = COMPOUND_STRING(
        "Treffer erhöhen die Vert."),
    [ABILITY_WIMP_OUT] = COMPOUND_STRING(
        "Flieht bei halben KP."),
    [ABILITY_EMERGENCY_EXIT] = COMPOUND_STRING(
        "Flieht bei halben KP."),
    [ABILITY_WATER_COMPACTION] = COMPOUND_STRING(
        "{FONT_NARROWER}Wasser-Treffer erhöht Vert. stark."),
    [ABILITY_MERCILESS] = COMPOUND_STRING(
        "{FONT_NARROWER}Volltreffer gegen vergiftete Ziele."),
    [ABILITY_SHIELDS_DOWN] = COMPOUND_STRING(
        "{FONT_NARROW}Panzer bricht bei halben KP."),
    [ABILITY_STAKEOUT] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärker gegen eingewechselte Ziele."),
    [ABILITY_WATER_BUBBLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Schützt vor Feuer und Verbrennung."),
    [ABILITY_STEELWORKER] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht die Stärke von Stahl-Attacken."),
    [ABILITY_BERSERK] = COMPOUND_STRING(
        "{FONT_NARROWER}Spez.-Angr. steigt bei halben KP."),
    [ABILITY_LONG_REACH] = COMPOUND_STRING(
        "Attacken ohne Kontakt."),
    [ABILITY_LIQUID_VOICE] = COMPOUND_STRING(
        "{FONT_NARROW}Laut-Attacken werden Wasser."),
    [ABILITY_TRIAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Heil-Attacken greifen zuerst an."),
    [ABILITY_GALVANIZE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden Elektro."),
    [ABILITY_SURGE_SURFER] = COMPOUND_STRING(
        "{FONT_NARROW}Elektrofeld erhöht die Init."),
    [ABILITY_SCHOOLING] = COMPOUND_STRING(
        "{FONT_NARROWER}Bildet bei vielen KP einen Schwarm."),
    [ABILITY_DISGUISE] = COMPOUND_STRING(
        "{FONT_NARROW}Die Verkleidung schützt einmal."),
    [ABILITY_BATTLE_BOND] = COMPOUND_STRING(
        "{FONT_NARROW}Ändert die Form nach einem K.O."),
    [ABILITY_POWER_CONSTRUCT] = COMPOUND_STRING(
        "{FONT_NARROW}Ändert die Form bei halben KP."),
    [ABILITY_CORROSION] = COMPOUND_STRING(
        "{FONT_NARROW}Vergiftet auch Stahl und Gift."),
    [ABILITY_COMATOSE] = COMPOUND_STRING(
        "Ist immer im Halbschlaf."),
    [ABILITY_QUEENLY_MAJESTY] = COMPOUND_STRING(
        "{FONT_NARROW}Blockt Erstschlag-Attacken."),
    [ABILITY_INNARDS_OUT] = COMPOUND_STRING(
        "{FONT_NARROW}Schadet dem Gegner beim K.O."),
    [ABILITY_DANCER] = COMPOUND_STRING(
        "{FONT_NARROW}Tanzt die Tänze anderer mit."),
    [ABILITY_BATTERY] = COMPOUND_STRING(
        "{FONT_NARROW}Stärkt Spez.-Angr. der Partner."),
    [ABILITY_FLUFFY] = COMPOUND_STRING(
        "{FONT_NARROWER}Halber Kontaktschaden, Feuer doppelt."),
    [ABILITY_DAZZLING] = COMPOUND_STRING(
        "{FONT_NARROW}Blockt Erstschlag-Attacken."),
    [ABILITY_SOUL_HEART] = COMPOUND_STRING(
        "{FONT_NARROW}K.O.s erhöhen den Spez.-Angr."),
    [ABILITY_TANGLING_HAIR] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt senkt die Init. des Gegners."),
    [ABILITY_RECEIVER] = COMPOUND_STRING(
        "{FONT_NARROWER}Übernimmt Fähigkeit besiegter Partner."),
    [ABILITY_POWER_OF_ALCHEMY] = COMPOUND_STRING(
        "{FONT_NARROWER}Übernimmt Fähigkeit besiegter Partner."),
    [ABILITY_BEAST_BOOST] = COMPOUND_STRING(
        "{FONT_NARROW}K.O. erhöht den besten Wert."),
    [ABILITY_RKS_SYSTEM] = COMPOUND_STRING(
        "Typ passend zur Disc."),
    [ABILITY_ELECTRIC_SURGE] = COMPOUND_STRING(
        "Erzeugt ein Elektrofeld."),
    [ABILITY_TOXIC_SURGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzeugt bei Kampfantritt ein Giftfeld."),
    [ABILITY_MAGMA_SURGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzeugt bei Kampfantritt ein Glutfeld."),
    [ABILITY_STORM_BRINGER] = COMPOUND_STRING(
        "{FONT_NARROWER}Ruft bei Kampfantritt ein Gewitter herbei."),
    [ABILITY_AURORA_GLOW] = COMPOUND_STRING(
        "{FONT_NARROWER}Lässt bei Kampfantritt ein Polarlicht erstrahlen."),
    [ABILITY_ECLIPSE_CALL] = COMPOUND_STRING(
        "{FONT_NARROWER}Ruft bei Kampfantritt eine Finsternis herbei."),
    [ABILITY_EMBER_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Feuer als dritten Typ."),
    [ABILITY_TIDE_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt{ZWS}ihm{ZWS}den{ZWS}Typ{ZWS}Wasser{ZWS}als{ZWS}dritten{ZWS}Typ."),
    [ABILITY_GROVE_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt{ZWS}ihm{ZWS}den{ZWS}Typ{ZWS}Pflanze{ZWS}als{ZWS}dritten{ZWS}Typ."),
    [ABILITY_SPARK_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt{ZWS}ihm{ZWS}den{ZWS}Typ{ZWS}Elektro{ZWS}als{ZWS}dritten{ZWS}Typ."),
    [ABILITY_FROST_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Eis als dritten Typ."),
    [ABILITY_WARRIOR_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Kampf als dritten Typ."),
    [ABILITY_VENOM_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Gift als dritten Typ."),
    [ABILITY_EARTH_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Boden als dritten Typ."),
    [ABILITY_SKY_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Flug als dritten Typ."),
    [ABILITY_PSI_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Psycho als dritten Typ."),
    [ABILITY_SWARM_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Käfer als dritten Typ."),
    [ABILITY_STONE_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt{ZWS}ihm{ZWS}den{ZWS}Typ{ZWS}Gestein{ZWS}als{ZWS}dritten{ZWS}Typ."),
    [ABILITY_PHANTOM_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Geist als dritten Typ."),
    [ABILITY_DRAGON_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Drache als dritten Typ."),
    [ABILITY_SHADE_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Unlicht als dritten Typ."),
    [ABILITY_STEEL_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Stahl als dritten Typ."),
    [ABILITY_FAE_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Fee als dritten Typ."),
    [ABILITY_ECHO_SOUL] = COMPOUND_STRING(
        "{FONT_NARROWER}Gibt ihm den Typ Schall als dritten Typ."),
    [ABILITY_PSI_OVERLORD] = COMPOUND_STRING(
        "{FONT_NARROWER}Psycho-Attacken und sehr effektive Treffer sind stärker."),
    [ABILITY_ORIGIN_GENE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht beim Eintritt Angriff und Spezial-Angriff."),
    [ABILITY_GLACIAL_WINGS] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Eis-Attacken, nimmt weniger Feuer/Gestein."),
    [ABILITY_THUNDER_WINGS] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Elektro-Attacken, Treffer können paralysieren."),
    [ABILITY_PHOENIX_FLAME] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Feuer-Attacken, heilt sich jede Runde etwas."),
    [ABILITY_STORM_GUARDIAN] = COMPOUND_STRING(
        "{FONT_NARROWER}Nimmt viel weniger Schaden, vor allem von Spezial-Attacken."),
    [ABILITY_HOLY_PHOENIX] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt sich jede Runde und bekommt keine Statusprobleme."),
    [ABILITY_THUNDER_BEAST] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Elektro-Attacken, bei vollen KP mit Vorrang."),
    [ABILITY_VOLCANO_BEAST] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Feuer-Attacken, ein K.O. erhöht den Angriff."),
    [ABILITY_PURE_SPRING] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Wasser-Attacken und keine Statusprobleme."),
    [ABILITY_TIME_BLOOM] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Pflanzen-Attacken, heilt sich jede Runde."),
    [ABILITY_LIVING_STONE] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Gestein-Attacken, weniger physischer Schaden."),
    [ABILITY_LIVING_ICE] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Eis-Attacken, weniger Spezial-Schaden."),
    [ABILITY_LIVING_STEEL] = COMPOUND_STRING(
        "{FONT_NARROWER}Nimmt von jeder Attacke weniger Schaden."),
    [ABILITY_EON_SHIELD] = COMPOUND_STRING(
        "{FONT_NARROWER}Weniger Spezial-Schaden, heilt sich jede Runde."),
    [ABILITY_EON_LANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Verstärkt Drachen- und Psycho-Attacken."),
    [ABILITY_WISH_STAR] = COMPOUND_STRING(
        "{FONT_NARROWER}Verstärkt Stahl- und Psycho-Attacken."),
    [ABILITY_COSMIC_VIRUS] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht beim Eintritt die Initiative, sehr effektive Treffer stärker."),
    [ABILITY_TIME_LORD] = COMPOUND_STRING(
        "{FONT_NARROWER}Verstärkt Drachen- und Stahl-Attacken."),
    [ABILITY_SPACE_LORD] = COMPOUND_STRING(
        "{FONT_NARROWER}Verstärkt Drachen- und Wasser-Attacken."),
    [ABILITY_SHADOW_LORD] = COMPOUND_STRING(
        "{FONT_NARROWER}Verstärkt Geist- und Drachen-Attacken."),
    [ABILITY_MAGMA_CORE] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Feuer-Attacken, weniger Wasser/Boden-Schaden."),
    [ABILITY_LUNAR_VEIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Weniger Spezial-Schaden, kann nicht einschlafen."),
    [ABILITY_NIGHTMARE_LORD] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Unlicht-Attacken, Treffer können einschläfern."),
    [ABILITY_MIND_KEEPER] = COMPOUND_STRING(
        "{FONT_NARROWER}Nimmt von jeder Attacke weniger Schaden."),
    [ABILITY_HEART_KEEPER] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt sich jede Runde und bekommt keine Statusprobleme."),
    [ABILITY_WILL_KEEPER] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Psycho-Attacken, erhöht beim Eintritt Initiative."),
    [ABILITY_SWORD_OATH] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Schneide-Attacken, ein K.O. erhöht den Angriff."),
    [ABILITY_PHOENIX_ASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Steht einmal pro Kampf mit vollen KP wieder auf, statt zu fallen."),
    [ABILITY_PHANTOM_MIRAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Der erste Treffer nach dem Einwechseln geht daneben. Stärkere Geist-Attacken."),
    [ABILITY_X_RAY_EYES] = COMPOUND_STRING(
        "{FONT_NARROWER}Sieht die Items der Gegner. Seine Attacken ignorieren ihre Fähigkeiten."),
    [ABILITY_ENLIGHTEN] = COMPOUND_STRING(
        "{FONT_NARROWER}Nach einer Status-Attacke trifft die nächste Attacke 1,5-mal so stark."),
    [ABILITY_FROSTFIRE] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuer kann einfrieren, Eis verbrennen. Halber Feuer- und Eisschaden."),
    [ABILITY_VENOM_GILLS] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt kann schwer vergiften. Wasser-Attacken können vergiften."),
    [ABILITY_FROST_PLAGUE] = COMPOUND_STRING(
        "{FONT_NARROWER}Gift- und Eis-Attacken sind gegen Stahl sehr effektiv."),
    [ABILITY_SOUND_CASCADE] = COMPOUND_STRING(
        "{FONT_NARROWER}Schall-Attacken in Folge werden jedes Mal um 20 % stärker."),
    [ABILITY_CHARGED_WEB] = COMPOUND_STRING(
        "{FONT_NARROWER}Legt ein Klebenetz um die Gegner, das niemand entfernen kann."),
    [ABILITY_PSYCHIC_SURGE] = COMPOUND_STRING(
        "Erzeugt ein Psychofeld."),
    [ABILITY_MISTY_SURGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzeugt bei Kampfantritt ein Nebelfeld."),
    [ABILITY_GRASSY_SURGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erzeugt bei Kampfantritt ein Grasfeld."),
    [ABILITY_FULL_METAL_BODY] = COMPOUND_STRING(
        "Werte können nicht sinken."),
    [ABILITY_SHADOW_SHIELD] = COMPOUND_STRING(
        "{FONT_NARROW}Weniger Schaden bei vollen KP."),
    [ABILITY_PRISM_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Schwächt sehr effektive Treffer."),
    [ABILITY_NEUROFORCE] = COMPOUND_STRING(
        "{FONT_NARROW}Stärkt sehr effektive Treffer."),
    [ABILITY_LIBERO] = COMPOUND_STRING(
        "{FONT_NARROW}Nimmt den Typ der Attacke an."),
    [ABILITY_BALL_FETCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Ball- und Bomben-Attacken und holt Bälle zurück."),
    [ABILITY_COTTON_DOWN] = COMPOUND_STRING(
        "{FONT_NARROW}Treffer senken die Init. aller."),
    [ABILITY_PROPELLER_TAIL] = COMPOUND_STRING(
        "Ignoriert Umlenk-Effekte."),
    [ABILITY_MIRROR_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROW}Wirft Wertesenkungen zurück."),
    [ABILITY_GULP_MISSILE] = COMPOUND_STRING(
        "{FONT_NARROWER}Spuckt nach Surfer oder Taucher."),
    [ABILITY_STALWART] = COMPOUND_STRING(
        "Ignoriert Umlenk-Effekte."),
    [ABILITY_STEAM_ENGINE] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuer und Wasser erhöhen die Init."),
    [ABILITY_PUNK_ROCK] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Laut-Attacken, mindert sie."),
    [ABILITY_SAND_SPIT] = COMPOUND_STRING(
        "{FONT_NARROWER}Treffer erzeugen einen Sandsturm."),
    [ABILITY_ICE_SCALES] = COMPOUND_STRING(
        "Halbiert Spezial-Schaden."),
    [ABILITY_RIPEN] = COMPOUND_STRING(
        "{FONT_NARROW}Verdoppelt Beeren-Effekte."),
    [ABILITY_POWER_SPOT] = COMPOUND_STRING(
        "{FONT_NARROW}Stärkt Attacken der Partner."),
    [ABILITY_MIMICRY] = COMPOUND_STRING(
        "Typ passend zum Feld."),
    [ABILITY_SCREEN_CLEANER] = COMPOUND_STRING(
        "{FONT_NARROWER}Entfernt Schutzwände beim Einsatz."),
    [ABILITY_STEELY_SPIRIT] = COMPOUND_STRING(
        "{FONT_NARROW}Stärkt Stahl-Attacken im Team."),
    [ABILITY_PERISH_BODY] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt: beide gehen in 3 Runden K.O."),
    [ABILITY_WANDERING_SPIRIT] = COMPOUND_STRING(
        "{FONT_NARROWER}Tauscht Fähigkeiten bei Kontakt."),
    [ABILITY_GORILLA_TACTICS] = COMPOUND_STRING(
        "{FONT_NARROWER}Mehr Angriff, aber nur eine Attacke."),
    [ABILITY_NEUTRALIZING_GAS] = COMPOUND_STRING(
        "{FONT_NARROWER}Hebt alle anderen Fähigkeiten auf."),
    [ABILITY_PASTEL_VEIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Team kann nicht vergiftet werden."),
    [ABILITY_HUNGER_SWITCH] = COMPOUND_STRING(
        "{FONT_NARROW}Wechselt jede Runde die Form."),
    [ABILITY_QUICK_DRAW] = COMPOUND_STRING(
        "Handelt manchmal zuerst."),
    [ABILITY_UNSEEN_FIST] = COMPOUND_STRING(
        "{FONT_NARROW}Kontakt durchbricht Schutz."),
    [ABILITY_CURIOUS_MEDICINE] = COMPOUND_STRING(
        "{FONT_NARROWER}Hebt Werteveränderungen im Team auf."),
    [ABILITY_TRANSISTOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht die Stärke von Elektro-Att.."),
    [ABILITY_DRAGONS_MAW] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht die Stärke von Drachen-Att.."),
    [ABILITY_CHILLING_NEIGH] = COMPOUND_STRING(
        "K.O. erhöht den Angriff."),
    [ABILITY_GRIM_NEIGH] = COMPOUND_STRING(
        "K.O. erhöht den Spez.-Angr."),
    [ABILITY_AS_ONE_ICE_RIDER] = COMPOUND_STRING(
        "{FONT_NARROW}Anspannung und Helles Wiehern."),
    [ABILITY_AS_ONE_SHADOW_RIDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Anspannung und Dunkles Wiehern."),
    [ABILITY_LINGERING_AROMA] = COMPOUND_STRING(
        "{FONT_NARROWER}Überträgt Fähigkeit bei Kontakt."),
    [ABILITY_SEED_SOWER] = COMPOUND_STRING(
        "{FONT_NARROW}Treffer erzeugen ein Grasfeld."),
    [ABILITY_THERMAL_EXCHANGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuer-Treffer erhöht den Angriff."),
    [ABILITY_ANGER_SHELL] = COMPOUND_STRING(
        "Ändert Werte bei halben KP."),
    [ABILITY_PURIFYING_SALT] = COMPOUND_STRING(
        "{FONT_NARROW}Schützt vor Status und Geist."),
    [ABILITY_WELL_BAKED_BODY] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuer-Treffer erhöht Vert. stark."),
    [ABILITY_WIND_RIDER] = COMPOUND_STRING(
        "{FONT_NARROW}Wind-Attacken erhöhen Angriff."),
    [ABILITY_GUARD_DOG] = COMPOUND_STRING(
        "{FONT_NARROWER}Einschüchterung erhöht Angriff."),
    [ABILITY_ROCKY_PAYLOAD] = COMPOUND_STRING(
        "Stärkt Gesteins-Attacken."),
    [ABILITY_WIND_POWER] = COMPOUND_STRING(
        "Wind-Treffer laden auf."),
    [ABILITY_ZERO_TO_HERO] = COMPOUND_STRING(
        "{FONT_NARROW}Ändert die Form beim Wechsel."),
    [ABILITY_COMMANDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Steuert aus dem Maul von Heerashai."),
    [ABILITY_ELECTROMORPHOSIS] = COMPOUND_STRING(
        "Treffer laden auf."),
    [ABILITY_PROTOSYNTHESIS] = COMPOUND_STRING(
        "{FONT_NARROW}Sonne erhöht den besten Wert."),
    [ABILITY_QUARK_DRIVE] = COMPOUND_STRING(
        "{FONT_NARROWER}Elektrofeld erhöht besten Wert."),
    [ABILITY_GOOD_AS_GOLD] = COMPOUND_STRING(
        "{FONT_NARROW}Immun gegen Status-Attacken."),
    [ABILITY_VESSEL_OF_RUIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt Spez.-Angr. aller anderen."),
    [ABILITY_SWORD_OF_RUIN] = COMPOUND_STRING(
        "Senkt Vert. aller anderen."),
    [ABILITY_TABLETS_OF_RUIN] = COMPOUND_STRING(
        "{FONT_NARROW}Senkt Angriff aller anderen."),
    [ABILITY_BEADS_OF_RUIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt Spez.-Vert. aller anderen."),
    [ABILITY_ORICHALCUM_PULSE] = COMPOUND_STRING(
        "{FONT_NARROW}Ruft Sonne und erhöht Angriff."),
    [ABILITY_HADRON_ENGINE] = COMPOUND_STRING(
        "{FONT_NARROW}Elektrofeld, erhöht Spez.-Angr."),
    [ABILITY_OPPORTUNIST] = COMPOUND_STRING(
        "{FONT_NARROWER}Kopiert Werterhöhungen des Gegners."),
    [ABILITY_CUD_CHEW] = COMPOUND_STRING(
        "Isst Beeren später erneut."),
    [ABILITY_SHARPNESS] = COMPOUND_STRING(
        "Stärkt Schneide-Attacken."),
    [ABILITY_SUPREME_OVERLORD] = COMPOUND_STRING(
        "{FONT_NARROWER}Besiegte Partner stärken Attacken."),
    [ABILITY_COSTAR] = COMPOUND_STRING(
        "{FONT_NARROW}Kopiert Werte des Partners."),
    [ABILITY_TOXIC_DEBRIS] = COMPOUND_STRING(
        "{FONT_NARROW}Treffer streuen Giftspitzen."),
    [ABILITY_ARMOR_TAIL] = COMPOUND_STRING(
        "{FONT_NARROW}Blockt Erstschlag-Attacken."),
    [ABILITY_EARTH_EATER] = COMPOUND_STRING(
        "Boden-Treffer heilen KP."),
    [ABILITY_MYCELIUM_MIGHT] = COMPOUND_STRING(
        "{FONT_NARROW}Status-Attacken scheitern nie."),
    [ABILITY_HOSPITALITY] = COMPOUND_STRING(
        "{FONT_NARROW}Heilt Partner beim Einwechseln."),
    [ABILITY_MINDS_EYE] = COMPOUND_STRING(
        "Wirkt wie Gesichte."),
    [ABILITY_EMBODY_ASPECT_TEAL_MASK] = COMPOUND_STRING(
        "{FONT_NARROW}Terakristall erhöht die Init."),
    [ABILITY_EMBODY_ASPECT_HEARTHFLAME_MASK] = COMPOUND_STRING(
        "{FONT_NARROWER}Terakristall erhöht den Angriff."),
    [ABILITY_EMBODY_ASPECT_WELLSPRING_MASK] = COMPOUND_STRING(
        "{FONT_NARROW}Terakristall erhöht Spez.-Vert."),
    [ABILITY_EMBODY_ASPECT_CORNERSTONE_MASK] = COMPOUND_STRING(
        "{FONT_NARROW}Terakristall erhöht die Vert."),
    [ABILITY_TOXIC_CHAIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Attacken vergiften evtl. schwer."),
    [ABILITY_SUPERSWEET_SYRUP] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt{ZWS}einmal{ZWS}den{ZWS}Fluchtwert{ZWS}der{ZWS}Gegner."),
    [ABILITY_TERA_SHIFT] = COMPOUND_STRING(
        "{FONT_NARROW}Ändert die Form beim Einsatz."),
    [ABILITY_TERA_SHELL] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei vollen KP alles nicht sehr effektiv."),
    [ABILITY_TERAFORM_ZERO] = COMPOUND_STRING(
        "Hebt Wetter und Felder auf."),
    [ABILITY_POISON_PUPPETEER] = COMPOUND_STRING(
        "Vergiftung verwirrt auch."),
    [ABILITY_PIERCING_DRILL] = COMPOUND_STRING(
        "{FONT_NARROW}Kontakt durchbricht Schutz."),
    [ABILITY_DRAGONIZE] = COMPOUND_STRING(
        "{FONT_NARROW}Normal-Attacken werden Drache."),
    [ABILITY_EELEVATE] = COMPOUND_STRING(
        "{FONT_NARROW}Schwebe und Bestien-Boost."),
    [ABILITY_314] = COMPOUND_STRING(
        "Keine besondere Fähigkeit."),
    [ABILITY_MEGA_SOL] = COMPOUND_STRING(
        "{FONT_NARROW}Handelt wie bei Sonnenschein."),
    [ABILITY_FIRE_MANE] = COMPOUND_STRING(
        "Stärkt Feuer-Attacken."),
    [ABILITY_317] = COMPOUND_STRING(
        "Keine besondere Fähigkeit."),
    [ABILITY_SPICY_SPRAY] = COMPOUND_STRING(
        "{FONT_NARROWER}Verbrennt Angreifer bei Treffern."),
    [ABILITY_AURA_GUARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden durch Kontakt."),
    [ABILITY_SPEARHEAD] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Horn- und Stich-Attacken."),
    [ABILITY_ILLUMINATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Blendet beim Eintreten: senkt die Genauigkeit der Gegner."),
    [ABILITY_PLUS] = COMPOUND_STRING(
        "{FONT_NARROWER}Sp.-Angriff +30 %, mit Plus/Minus-Partner noch mehr."),
    [ABILITY_MINUS] = COMPOUND_STRING(
        "{FONT_NARROWER}Sp.-Verteidigung +30 %, mit Partner Sp.-Angriff +50 %."),
    [ABILITY_MAGMA_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Kein Einfrieren. Halbiert Eis- und Wasser-Schaden."),
    [ABILITY_MIND_MENACE] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt beim Eintreten den Sp.-Angriff der Gegner."),
    [ABILITY_CHILLING_GAZE] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt beim Eintreten die Initiative der Gegner."),
    [ABILITY_CRUSHING_GLARE] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt beim Eintreten die Verteidigung der Gegner."),
    [ABILITY_HEX_GLARE] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt beim Eintreten die Sp.-Verteidigung der Gegner."),
    [ABILITY_DAZZLE_GLOW] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt beim Eintreten die Genauigkeit der Gegner."),
    [ABILITY_DREAD_AURA] = COMPOUND_STRING(
        "{FONT_NARROWER}Senkt Angriff und Sp.-Angriff der Gegner beim Eintreten."),
    [ABILITY_ARCANE_SPARK] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht beim Eintreten den Sp.-Angriff."),
    [ABILITY_WARD_SPIRIT] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht beim Eintreten die Sp.-Verteidigung."),
    [ABILITY_SPRINT_START] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht beim Eintreten die Initiative."),
    [ABILITY_PURE_FORCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Normal-Attacken um 50 %."),
    [ABILITY_KINDLING] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Feuer-Attacken um 50 %."),
    [ABILITY_TIDAL_HEART] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Wasser-Attacken um 50 %."),
    [ABILITY_VERDANT_HEART] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Pflanzen-Attacken um 50 %."),
    [ABILITY_FROST_HEART] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Eis-Attacken um 50 %."),
    [ABILITY_MARTIAL_SPIRIT] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Kampf-Attacken um 50 %."),
    [ABILITY_VENOM_GLAND] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Gift-Attacken um 50 %."),
    [ABILITY_BEDROCK_POWER] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Boden-Attacken um 50 %."),
    [ABILITY_SKY_LORD] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Flug-Attacken um 50 %."),
    [ABILITY_PSI_FOCUS] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Psycho-Attacken um 50 %."),
    [ABILITY_HIVE_MIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Käfer-Attacken um 50 %."),
    [ABILITY_SPECTRAL_HEART] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Geist-Attacken um 50 %."),
    [ABILITY_SHADOW_HEART] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Unlicht-Attacken um 50 %."),
    [ABILITY_FAE_HEART] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Feen-Attacken um 50 %."),
    [ABILITY_RESONANCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Sound-Attacken um 50 %."),
    [ABILITY_LAST_STAND] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_OVERCHARGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Elektro-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_PERMAFROST] = COMPOUND_STRING(
        "{FONT_NARROWER}Eis-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_IRON_WILL] = COMPOUND_STRING(
        "{FONT_NARROWER}Kampf-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_TOXIC_RAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Gift-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_LANDSLIDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Boden-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_UPDRAFT] = COMPOUND_STRING(
        "{FONT_NARROWER}Flug-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_MIND_SURGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Psycho-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_BEDROCK] = COMPOUND_STRING(
        "{FONT_NARROWER}Gestein-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_PHANTOM_RAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Geist-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_WYRM_FURY] = COMPOUND_STRING(
        "{FONT_NARROWER}Drachen-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_NIGHT_FURY] = COMPOUND_STRING(
        "{FONT_NARROWER}Unlicht-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_FORGE_HEART] = COMPOUND_STRING(
        "{FONT_NARROWER}Stahl-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_FAE_FURY] = COMPOUND_STRING(
        "{FONT_NARROWER}Feen-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_CRESCENDO] = COMPOUND_STRING(
        "{FONT_NARROWER}Sound-Attacken +30 %, unter halben KP +80 %."),
    [ABILITY_PYROLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Feuer-Attacken (+20 %)."),
    [ABILITY_HYDROLATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Wasser-Attacken (+20 %)."),
    [ABILITY_FLORALATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Pflanzen-Attacken (+20 %)."),
    [ABILITY_BRAWLIZE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Kampf-Attacken (+20 %)."),
    [ABILITY_TOXILATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Gift-Attacken (+20 %)."),
    [ABILITY_TERRALATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Boden-Attacken (+20 %)."),
    [ABILITY_PSYCHILATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Psycho-Attacken (+20 %)."),
    [ABILITY_INSECTIZE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Käfer-Attacken (+20 %)."),
    [ABILITY_PETRILATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Gestein-Attacken (+20 %)."),
    [ABILITY_SPECTRATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Geist-Attacken (+20 %)."),
    [ABILITY_UMBRATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Unlicht-Attacken (+20 %)."),
    [ABILITY_METALLIZE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Stahl-Attacken (+20 %)."),
    [ABILITY_SONATE] = COMPOUND_STRING(
        "{FONT_NARROWER}Normal-Attacken werden zu Sound-Attacken (+20 %)."),
    [ABILITY_EMBER_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuer-Attacken{ZWS}heilen{ZWS}statt{ZWS}zu{ZWS}schaden."),
    [ABILITY_ICE_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Eis-Attacken heilen statt zu schaden."),
    [ABILITY_VENOM_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Gift-Attacken heilen statt zu schaden."),
    [ABILITY_MIND_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Psycho-Attacken heilen statt zu schaden."),
    [ABILITY_BUG_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Käfer-Attacken{ZWS}heilen{ZWS}statt{ZWS}zu{ZWS}schaden."),
    [ABILITY_ROCK_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Gestein-Attacken heilen statt zu schaden."),
    [ABILITY_SOUL_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Geist-Attacken heilen statt zu schaden."),
    [ABILITY_SHADOW_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Unlicht-Attacken heilen statt zu schaden."),
    [ABILITY_FAE_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Feen-Attacken heilen statt zu schaden."),
    [ABILITY_ECHO_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Sound-Attacken{ZWS}heilen{ZWS}statt{ZWS}zu{ZWS}schaden."),
    [ABILITY_DRAGON_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Drachen-Attacken heilen statt zu schaden."),
    [ABILITY_METAL_EATER] = COMPOUND_STRING(
        "{FONT_NARROWER}Stahl-Attacken heilen statt zu schaden."),
    [ABILITY_FIRE_CATCHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuer-Attacken wirkungslos, erhöhen Sp.-Angriff."),
    [ABILITY_ICE_CATCHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Eis-Attacken wirkungslos, erhöhen Sp.-Verteidigung."),
    [ABILITY_COUNTERFORCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Kampf-Attacken wirkungslos, erhöhen Angriff."),
    [ABILITY_VENOM_SIPHON] = COMPOUND_STRING(
        "{FONT_NARROWER}Gift-Attacken wirkungslos, erhöhen Sp.-Angriff."),
    [ABILITY_WIND_CATCHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Flug-Attacken wirkungslos, erhöhen Initiative."),
    [ABILITY_MIND_SHIELD] = COMPOUND_STRING(
        "{FONT_NARROWER}Psycho-Attacken wirkungslos, erhöhen Sp.-Verteidigung."),
    [ABILITY_ROCK_CATCHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Gestein-Attacken wirkungslos, erhöhen Verteidigung."),
    [ABILITY_LEAF_CATCHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Pflanzen-Attacken wirkungslos, erhöhen Sp.-Angriff."),
    [ABILITY_RINGING_BODY] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt kann den Angreifer benommen machen."),
    [ABILITY_FROST_BODY] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt kann den Angreifer Erfrierungen geben."),
    [ABILITY_DROWSY_FUR] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt{ZWS}kann{ZWS}den{ZWS}Angreifer{ZWS}einschläfern."),
    [ABILITY_DIZZY_BODY] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt kann den Angreifer verwirren."),
    [ABILITY_TOXIN_SPINES] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt kann den Angreifer schwer vergiften."),
    [ABILITY_STICKY_SLIME] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt senkt den Angriff des Angreifers."),
    [ABILITY_CORROSIVE_SKIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt senkt die Verteidigung des Angreifers."),
    [ABILITY_MUDDLE_FUR] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt senkt den Sp.-Angriff des Angreifers."),
    [ABILITY_EMBER_TOUCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt-Attacken können verbrennen."),
    [ABILITY_SHOCK_TOUCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt-Attacken können paralysieren."),
    [ABILITY_FROST_TOUCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt-Attacken können Erfrierungen geben."),
    [ABILITY_DAZE_TOUCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt-Attacken können benommen machen."),
    [ABILITY_LULL_TOUCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt-Attacken können einschläfern."),
    [ABILITY_DIZZY_TOUCH] = COMPOUND_STRING(
        "{FONT_NARROWER}Kontakt-Attacken können verwirren."),
    [ABILITY_DEAFENING] = COMPOUND_STRING(
        "{FONT_NARROWER}Sound-Attacken können benommen machen."),
    [ABILITY_VENOM_JAWS] = COMPOUND_STRING(
        "{FONT_NARROWER}Biss-Attacken können vergiften."),
    [ABILITY_SEARING_BLADE] = COMPOUND_STRING(
        "{FONT_NARROWER}Schneide-Attacken können verbrennen."),
    [ABILITY_THUNDER_FIST] = COMPOUND_STRING(
        "{FONT_NARROWER}Schlag-Attacken können paralysieren."),
    [ABILITY_VENOM_TIP] = COMPOUND_STRING(
        "{FONT_NARROWER}Stich-Attacken können vergiften."),
    [ABILITY_RESILIENCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Treffer erhöhen die Sp.-Verteidigung."),
    [ABILITY_GRUDGE_FURY] = COMPOUND_STRING(
        "{FONT_NARROWER}Physische Treffer erhöhen den Angriff."),
    [ABILITY_SPELL_ECHO] = COMPOUND_STRING(
        "{FONT_NARROWER}Spezielle Treffer erhöhen den Sp.-Angriff."),
    [ABILITY_FLIGHT_REFLEX] = COMPOUND_STRING(
        "{FONT_NARROWER}Treffer erhöhen die Initiative."),
    [ABILITY_COMEBACK] = COMPOUND_STRING(
        "{FONT_NARROWER}Sehr effektive Treffer erhöhen Angriff und Sp.-Angriff."),
    [ABILITY_HAUNTED] = COMPOUND_STRING(
        "{FONT_NARROWER}Geist-Treffer erhöhen den Sp.-Angriff."),
    [ABILITY_IRON_HIDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Kampf-Treffer erhöhen die Verteidigung stark."),
    [ABILITY_FAE_SPITE] = COMPOUND_STRING(
        "{FONT_NARROWER}Feen-Treffer erhöhen den Angriff."),
    [ABILITY_HOT_FOOT] = COMPOUND_STRING(
        "{FONT_NARROWER}Feuer-Treffer erhöhen die Initiative."),
    [ABILITY_FROST_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Eis-Treffer erhöhen die Verteidigung."),
    [ABILITY_CONDUCTOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Elektro-Treffer erhöhen den Sp.-Angriff."),
    [ABILITY_SLIPSTREAM] = COMPOUND_STRING(
        "{FONT_NARROWER}Wasser-Treffer erhöhen die Initiative."),
    [ABILITY_ANTIBODIES] = COMPOUND_STRING(
        "{FONT_NARROWER}Gift-Treffer erhöhen die Sp.-Verteidigung."),
    [ABILITY_RUBBLE_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Gestein-Treffer erhöhen die Verteidigung."),
    [ABILITY_MOMENTUM] = COMPOUND_STRING(
        "{FONT_NARROWER}Besiegt es ein Ziel, steigt die Initiative."),
    [ABILITY_CONQUEROR] = COMPOUND_STRING(
        "{FONT_NARROWER}Besiegt es ein Ziel, steigt die Verteidigung."),
    [ABILITY_COMPOSURE] = COMPOUND_STRING(
        "{FONT_NARROWER}Besiegt es ein Ziel, steigt die Sp.-Verteidigung."),
    [ABILITY_SAND_FORTRESS] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei Sandsturm steigt jede Runde die Verteidigung."),
    [ABILITY_SNOW_MANTLE] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei Schnee steigt jede Runde die Sp.-Verteidigung."),
    [ABILITY_SOLAR_CHARGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei Sonne steigt jede Runde der Sp.-Angriff."),
    [ABILITY_STORM_RAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei{ZWS}Regen{ZWS}steigt{ZWS}jede{ZWS}Runde{ZWS}der{ZWS}Angriff."),
    [ABILITY_INNER_CALM] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht jede Runde die Sp.-Verteidigung."),
    [ABILITY_SUN_BATHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt bei Sonne jede Runde etwas KP."),
    [ABILITY_SAND_BATHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt{ZWS}im{ZWS}Sandsturm{ZWS}jede{ZWS}Runde{ZWS}etwas{ZWS}KP."),
    [ABILITY_REGROWTH] = COMPOUND_STRING(
        "Heilt jede Runde etwas KP."),
    [ABILITY_STUBBORN] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt mit Statusproblem jede Runde KP."),
    [ABILITY_MIST_BLOOM] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt auf Nebelfeld jede Runde KP."),
    [ABILITY_SECOND_WIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Heilt unter halben KP jede Runde KP."),
    [ABILITY_LIVE_WIRE] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei vollen KP: Elektro-Attacken mit Vorrang."),
    [ABILITY_RIPTIDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei vollen KP: Wasser-Attacken mit Vorrang."),
    [ABILITY_SKITTER] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei vollen KP: Käfer-Attacken mit Vorrang."),
    [ABILITY_FIRST_STRIKE] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei vollen KP: Kampf-Attacken mit Vorrang."),
    [ABILITY_COLD_SNAP] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei vollen KP: Eis-Attacken mit Vorrang."),
    [ABILITY_OVERTURE] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei vollen KP: Sound-Attacken mit Vorrang."),
    [ABILITY_FAE_STEP] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei{ZWS}vollen{ZWS}KP:{ZWS}Feen-Attacken{ZWS}mit{ZWS}Vorrang."),
    [ABILITY_PHANTOM_STEP] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei vollen KP: Geist-Attacken mit Vorrang."),
    [ABILITY_FIERY_WILL] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit Statusproblem: Sp.-Angriff +50 %."),
    [ABILITY_SAND_ARMOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Im Sandsturm: Verteidigung +50 %."),
    [ABILITY_RAIN_VEIL] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei Regen: Sp.-Verteidigung +50 %."),
    [ABILITY_STORM_MIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei Regen: Sp.-Angriff +50 %."),
    [ABILITY_SUN_STRENGTH] = COMPOUND_STRING(
        "Bei Sonne: Angriff +50 %."),
    [ABILITY_FROST_FURY] = COMPOUND_STRING(
        "Bei Schnee: Angriff +50 %."),
    [ABILITY_SAND_SAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Im Sandsturm: Sp.-Angriff +50 %."),
    [ABILITY_MIND_RUSH] = COMPOUND_STRING(
        "{FONT_NARROWER}Auf Psychofeld: Initiative verdoppelt."),
    [ABILITY_MIST_DANCER] = COMPOUND_STRING(
        "{FONT_NARROWER}Auf Nebelfeld: Initiative verdoppelt."),
    [ABILITY_MEADOW_RUSH] = COMPOUND_STRING(
        "{FONT_NARROWER}Auf Grasfeld: Initiative verdoppelt."),
    [ABILITY_FULL_VIGOR] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei vollen KP: Angriff +30 %."),
    [ABILITY_CLEAR_MIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei vollen KP: Sp.-Angriff +30 %."),
    [ABILITY_LAST_BASTION] = COMPOUND_STRING(
        "{FONT_NARROWER}Unter halben KP: Verteidigung +50 %."),
    [ABILITY_LAST_WARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Unter{ZWS}halben{ZWS}KP:{ZWS}Sp.-Verteidigung{ZWS}+50{ZWS}%."),
    [ABILITY_ESCAPE_ARTIST] = COMPOUND_STRING(
        "{FONT_NARROWER}Unter halben KP: Initiative +50 %."),
    [ABILITY_RAGE_MODE] = COMPOUND_STRING(
        "{FONT_NARROWER}Unter halben KP: Angriff +50 %."),
    [ABILITY_DESPERATION] = COMPOUND_STRING(
        "{FONT_NARROWER}Unter halben KP: Sp.-Angriff +50 %."),
    [ABILITY_IRON_MIND] = COMPOUND_STRING(
        "{FONT_NARROWER}Mit Statusproblem: Sp.-Verteidigung +50 %."),
    [ABILITY_WEATHER_RIDER] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei jedem Wetter: Initiative +50 %."),
    [ABILITY_FIELD_LORD] = COMPOUND_STRING(
        "{FONT_NARROWER}Auf jedem Feld: Angriff +30 %."),
    [ABILITY_THICK_HIDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht die Sp.-Verteidigung um 30 %."),
    [ABILITY_STURDY_SHELL] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht die Verteidigung um 30 %."),
    [ABILITY_FLEET_FOOT] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht die Initiative um 30 %."),
    [ABILITY_MYSTIC_AURA] = COMPOUND_STRING(
        "{FONT_NARROWER}Sp.-Angriff und Sp.-Verteidigung +20 %."),
    [ABILITY_BRAWN] = COMPOUND_STRING(
        "{FONT_NARROWER}Angriff und Verteidigung +20 %."),
    [ABILITY_ROCK_HIDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Kampf- und Gestein-Attacken."),
    [ABILITY_GROUNDING] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Elektro-Attacken."),
    [ABILITY_SWAMP_HIDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Wasser- und Pflanzen-Attacken."),
    [ABILITY_ANTIDOTE] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Gift-Attacken."),
    [ABILITY_MIND_WARD] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Psycho- und Geist-Attacken."),
    [ABILITY_HOLY_LIGHT] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Unlicht- und Geist-Attacken."),
    [ABILITY_MYTHIC_HIDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Drachen- und Feen-Attacken."),
    [ABILITY_WINTER_COAT] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Eis-Attacken."),
    [ABILITY_HARD_SHELL] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Käfer- und Flug-Attacken."),
    [ABILITY_SHOCK_ABSORBER] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Boden-Attacken."),
    [ABILITY_EARMUFFS] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Sound-Attacken."),
    [ABILITY_STEAM_HIDE] = COMPOUND_STRING(
        "{FONT_NARROWER}Halbiert Schaden von Feuer- und Wasser-Attacken."),
    [ABILITY_TOUGH_HIDE] = COMPOUND_STRING(
        "Physischer Schaden -25 %."),
    [ABILITY_MYSTIC_WARD] = COMPOUND_STRING(
        "Spezieller Schaden -25 %."),
    [ABILITY_WEAK_SPOT] = COMPOUND_STRING(
        "{FONT_NARROWER}Sehr effektive Treffer +25 % Schaden."),
    [ABILITY_CANNONEER] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Ball- und Bomben-Attacken um 50 %."),
    [ABILITY_DANCE_FEVER] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Tanz-Attacken um 50 %."),
    [ABILITY_GALE_FORCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Wind-Attacken um 50 %."),
    [ABILITY_LONG_RANGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Attacken ohne Kontakt um 30 %."),
    [ABILITY_BARRAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Serien-Attacken um 30 %."),
    [ABILITY_AMBUSHER] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt Erstschlag-Attacken um 50 %."),
    [ABILITY_ARCANE_POWER] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt spezielle Attacken um 20 %."),
    [ABILITY_BRUTE_FORCE] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkt physische Attacken um 20 %."),
    [ABILITY_THERMAL_SKIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Schützt{ZWS}vor{ZWS}Verbrennung{ZWS}und{ZWS}Erfrierung."),
    [ABILITY_STEADY_NERVES] = COMPOUND_STRING(
        "{FONT_NARROWER}Schützt{ZWS}vor{ZWS}Paralyse{ZWS}und{ZWS}Benommenheit."),
    [ABILITY_CLEAN_BLOOD] = COMPOUND_STRING(
        "{FONT_NARROWER}Schützt vor Vergiftung und Schlaf."),
    [ABILITY_PURE_SPIRIT] = COMPOUND_STRING(
        "{FONT_NARROWER}Schützt vor allen Statusproblemen."),
    [ABILITY_DEEP_CALM] = COMPOUND_STRING(
        "{FONT_NARROWER}Schützt vor Benommenheit und Schlaf."),
    [ABILITY_OBLIVIOUS] = COMPOUND_STRING(
        "Verhindert Anziehung."),
    [ABILITY_LIGHTNING_ROD] = COMPOUND_STRING(
        "Zieht Elektro-Attacken an."),
    [ABILITY_SNOW_CLOAK] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht bei Hagel den Ausweichwert."),
    [ABILITY_STORM_DRAIN] = COMPOUND_STRING(
        "{FONT_NARROWER}Ruft Wasser herbei und erhöht Sp.-Ang."),
    [ABILITY_ICE_BODY] = COMPOUND_STRING(
        "{FONT_NARROWER}Regeneriert bei Hagel nach und nach KP."),
    [ABILITY_OVERCOAT] = COMPOUND_STRING(
        "{FONT_NARROW}Schützt vor Wetter und Puder."),
    [ABILITY_SLUSH_RUSH] = COMPOUND_STRING(
        "{FONT_NARROWER}Bei Schnee steigt die Init. des PKMN."),
    [ABILITY_INTREPID_SWORD] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht bei Kampfantritt den Angriff."),
    [ABILITY_DAUNTLESS_SHIELD] = COMPOUND_STRING(
        "{FONT_NARROWER}Erhöht bei Kampfantritt die Vert.."),
    [ABILITY_ICE_FACE] = COMPOUND_STRING(
        "{FONT_NARROW}Hagel/Schnee erneuert das Eis."),
};

const u8 *const gTourmalineSpeciesDescsDe[NUM_SPECIES] =
{
    [SPECIES_BULBASAUR] = COMPOUND_STRING(
        "Diesem Pokémon wurde bei seiner Geburt\n"
        "ein sonderbarer Samen auf dem Rücken\n"
        "eingepflanzt, von dem man sagt, dass er\n"
        "mit ihm wachse."),
    [SPECIES_IVYSAUR] = COMPOUND_STRING(
        "Es trägt eine Knospe auf seinem Rücken.\n"
        "Wenn sie Nährstoffe absorbiert, soll sie\n"
        "zu einer großen Blume erblühen."),
    [SPECIES_VENUSAUR] = COMPOUND_STRING(
        "Nach einem Regentag duftet die Blume auf\n"
        "seinem Rücken noch intensiver und zieht\n"
        "mit ihrem Aroma andere Pokémon an."),
    [SPECIES_VENUSAUR_MEGA] = COMPOUND_STRING(
        "Damit es seine durch die\n"
        "Mega-Entwicklung gewachsene Blüte\n"
        "tragen kann, sind Rücken und Beine\n"
        "kräftiger geworden."),
    [SPECIES_VENUSAUR_GMAX] = COMPOUND_STRING(
        "Stößt Unmengen Pollen aus wie ein Vulkan.\n"
        "Wer zu viel davon einatmet, fällt in\n"
        "Ohnmacht."),
    [SPECIES_CHARMANDER] = COMPOUND_STRING(
        "Die Flamme auf seiner Schwanzspitze ist\n"
        "ein Zeichen seiner Lebensenergie. Ist es\n"
        "gesund, lodert sie kräftig."),
    [SPECIES_CHARMELEON] = COMPOUND_STRING(
        "Es schlägt mit dem Schwanz um sich und\n"
        "stößt damit seine Gegner um. Anschließend\n"
        "zerfetzt es die Gegner mit seinen\n"
        "scharfen Klauen."),
    [SPECIES_CHARIZARD] = COMPOUND_STRING(
        "Dieses Pokémon kann mit seinen Flügeln\n"
        "eine Höhe von bis zu 1400 m erreichen. Es\n"
        "spuckt sehr heißes Feuer."),
    [SPECIES_CHARIZARD_MEGA_X] = COMPOUND_STRING(
        "Die überwältigende Kraft in seinem Körper\n"
        "färbt ihn schwarz und erzeugt gewaltige\n"
        "blaue Flammen."),
    [SPECIES_CHARIZARD_MEGA_Y] = COMPOUND_STRING(
        "Das Band zu seinem Trainer ist die Quelle\n"
        "seiner Kraft. Es ist schneller und\n"
        "wendiger als ein Düsenjet."),
    [SPECIES_CHARIZARD_GMAX] = COMPOUND_STRING(
        "Die Flamme in seinem Körper ist über 2.000\n"
        "Grad heiß. Wenn es brüllt, steigt die Hitze\n"
        "noch weiter."),
    [SPECIES_SQUIRTLE] = COMPOUND_STRING(
        "Es zieht sich zum Schutz in seinen Panzer\n"
        "zurück und nutzt jede Unachtsamkeit des\n"
        "Gegners aus, um mit Wasserstrahlen\n"
        "zurückzuschlagen."),
    [SPECIES_WARTORTLE] = COMPOUND_STRING(
        "Wenn es einen Schlag auf den Kopf\n"
        "bekommt, zieht es sich in seinen Panzer\n"
        "zurück. Seine Schwanzspitze ragt jedoch\n"
        "ein wenig heraus."),
    [SPECIES_BLASTOISE] = COMPOUND_STRING(
        "Es begräbt seine Gegner unter seinem\n"
        "enormen Körpergewicht, sodass sie\n"
        "bewusstlos werden. In Notlagen versteckt\n"
        "es sich in seinem Panzer."),
    [SPECIES_BLASTOISE_MEGA] = COMPOUND_STRING(
        "Die Kanone auf seinem Rücken ist so stark\n"
        "wie ein Panzergeschütz. Kräftige Beine\n"
        "fangen den Rückstoß ab."),
    [SPECIES_BLASTOISE_GMAX] = COMPOUND_STRING(
        "Zielen ist nicht seine Stärke. Im Kampf\n"
        "feuert es einfach immer wieder aus all\n"
        "seinen 31 Kanonen."),
    [SPECIES_CATERPIE] = COMPOUND_STRING(
        "Seine roten Antennen sondern einen\n"
        "Gestank ab, der Feinde verjagt. Es wächst,\n"
        "indem es sich wiederholt häutet."),
    [SPECIES_METAPOD] = COMPOUND_STRING(
        "Der stahlharte Panzer schützt sein\n"
        "weiches Inneres, während es geduldig bis\n"
        "zu seiner Entwicklung ausharrt."),
    [SPECIES_BUTTERFREE] = COMPOUND_STRING(
        "Es liebt Blütennektar und ist in der Lage,\n"
        "schon anhand einer geringen Menge\n"
        "Blütenstaubes Blumenwiesen aufzuspüren."),
    [SPECIES_BUTTERFREE_GMAX] = COMPOUND_STRING(
        "Es fängt Gegner in einem Wirbelsturm, der\n"
        "Lastwagen umwirft, und erledigt sie mit\n"
        "giftigen Schuppen."),
    [SPECIES_WEEDLE] = COMPOUND_STRING(
        "Es lebt bevorzugt in Wäldern und auf\n"
        "Wiesen. Der spitze, giftige Stachel auf\n"
        "seinem Kopf ist circa 5 cm lang."),
    [SPECIES_KAKUNA] = COMPOUND_STRING(
        "Dieses Pokémon kann sich zwar kaum\n"
        "bewegen, aber bei drohender Gefahr\n"
        "scheint es sich zu seinem Schutz zu\n"
        "verhärten."),
    [SPECIES_BEEDRILL] = COMPOUND_STRING(
        "Es kann in Schwärmen auftauchen und\n"
        "schwirrt enorm schnell umher. Mit dem\n"
        "Giftstachel an seinem Hinterteil sticht\n"
        "es unablässig zu."),
    [SPECIES_BEEDRILL_MEGA] = COMPOUND_STRING(
        "Seine Beine sind zu Giftstacheln\n"
        "geworden. Den letzten Stich setzt es mit\n"
        "dem Stachel am Hinterleib."),
    [SPECIES_PIDGEY] = COMPOUND_STRING(
        "Dieses Pokémon ist ruhig und kämpft nicht\n"
        "gern, doch wenn man es reizt, schlägt es\n"
        "unerbittlich zurück."),
    [SPECIES_PIDGEOTTO] = COMPOUND_STRING(
        "Tauboga hat ein weitläufiges Revier.\n"
        "Störenfriede, die in dieses eindringen,\n"
        "werden heftig gepickt."),
    [SPECIES_PIDGEOT] = COMPOUND_STRING(
        "Dieses Pokémon gleitet bei der\n"
        "Nahrungssuche dicht über der\n"
        "Wasseroberfläche und greift sich\n"
        "Karpador oder andere Beute."),
    [SPECIES_PIDGEOT_MEGA] = COMPOUND_STRING(
        "Seine Muskelkraft ist enorm gestiegen. Es\n"
        "kann zwei Wochen lang ohne Pause fliegen."),
    [SPECIES_RATTATA] = COMPOUND_STRING(
        "Dank seiner ungeheuren Lebenskraft ist\n"
        "dieses extrem vorsichtige Pokémon\n"
        "imstande, in jeder Umgebung zu leben."),
    [SPECIES_RATICATE] = COMPOUND_STRING(
        "Es wetzt seine ständig wachsenden\n"
        "Nagezähne an harten Dingen. Mit ihnen\n"
        "kann es sogar Mauern aus Beton zernagen."),
    [SPECIES_RATTATA_ALOLA] = COMPOUND_STRING(
        "Es nagt sich durch Türen in Häuser und\n"
        "stiehlt mit zuckenden Schnurrhaaren\n"
        "jedes Essen, das es findet."),
    [SPECIES_SPEAROW] = COMPOUND_STRING(
        "Um fliegen zu können, muss es eifrig mit\n"
        "seinen kurzen Flügeln schlagen. Mit dem\n"
        "Schnabel sucht es im hohen Gras nach\n"
        "Beute."),
    [SPECIES_FEAROW] = COMPOUND_STRING(
        "Es hat genügend Ausdauer, um den ganzen\n"
        "Tag mithilfe seiner großen Schwingen\n"
        "umherzufliegen. Im Kampf setzt es seinen\n"
        "spitzen Schnabel ein."),
    [SPECIES_EKANS] = COMPOUND_STRING(
        "Mit dem Alter wird der Körper dieses\n"
        "Pokémon immer länger. Nachts wickelt es\n"
        "sich um Äste, um zu ruhen."),
    [SPECIES_ARBOK] = COMPOUND_STRING(
        "Es dehnt zur Abschreckung seine Brust\n"
        "aus. Die aus seinem Maul entweichende\n"
        "Luft erzeugt unheimliche Laute, die\n"
        "Gegnern Angst einflößen."),
    [SPECIES_PIKACHU_ORIGINAL] = COMPOUND_STRING(
        "Es hat kleine Backentaschen, die mit\n"
        "Elektrizität gefüllt sind. Bei Gefahr\n"
        "entlädt es sie."),
    [SPECIES_PIKACHU_HOENN] = COMPOUND_STRING(
        "Dieses Pikachu trägt die Kappe seines\n"
        "Partners. Sie zeigt das starke Band, das\n"
        "die beiden auf ihren Reisen durch Eternia\n"
        "geknüpft haben."),
    [SPECIES_PIKACHU_SINNOH] = COMPOUND_STRING(
        "Dieses Pikachu trägt die Kappe seines\n"
        "Partners. Sie zeigt das starke Band, das\n"
        "die beiden auf ihren Reisen durch Sinnoh\n"
        "geknüpft haben."),
    [SPECIES_PIKACHU_UNOVA] = COMPOUND_STRING(
        "Dieses Pikachu trägt die Kappe seines\n"
        "Partners. Sie zeigt das starke Band, das\n"
        "die beiden auf ihren Reisen durch Einall\n"
        "geknüpft haben."),
    [SPECIES_PIKACHU_KALOS] = COMPOUND_STRING(
        "Dieses Pikachu trägt die Kappe seines\n"
        "Partners. Sie zeigt das starke Band, das\n"
        "die beiden auf ihren Reisen durch Kalos\n"
        "geknüpft haben."),
    [SPECIES_PIKACHU_ALOLA] = COMPOUND_STRING(
        "Dieses Pikachu trägt die Kappe seines\n"
        "Partners. Sie zeigt das starke Band, das\n"
        "die beiden auf ihren Reisen durch Alola\n"
        "geknüpft haben."),
    [SPECIES_PIKACHU_PARTNER] = COMPOUND_STRING(
        "Dieses Pikachu trägt die Kappe seines\n"
        "Partners. Sie zeigt das starke Band, das\n"
        "die beiden in schweren Zeiten geknüpft\n"
        "haben."),
    [SPECIES_PIKACHU_WORLD] = COMPOUND_STRING(
        "Dieses Pikachu trägt die Kappe seines\n"
        "Partners. Sie zeigt das starke Band, das\n"
        "die beiden auf ihren Reisen um die Welt\n"
        "geknüpft haben."),
    [SPECIES_PIKACHU_GMAX] = COMPOUND_STRING(
        "Trifft es Gegner mit seinem blitzförmigen\n"
        "Schweif, entlädt es Strom wie ein\n"
        "Blitzeinschlag."),
    [SPECIES_RAICHU] = COMPOUND_STRING(
        "Wenn Raichu sich auflädt, stimuliert dies\n"
        "seine Muskeln und es wird kampflustiger\n"
        "als sonst."),
    [SPECIES_RAICHU_ALOLA] = COMPOUND_STRING(
        "Es steuert Strom mit Psychokräften. Es\n"
        "lädt seinen Schweif mit Energie auf und\n"
        "surft darauf."),
    [SPECIES_RAICHU_MEGA_X] = COMPOUND_STRING(
        "Es fliegt wie ein X durch die Luft, während\n"
        "aus Ohren und Schweif 50 Millionen Volt\n"
        "sprühen."),
    [SPECIES_RAICHU_MEGA_Y] = COMPOUND_STRING(
        "Es schießt Blitze aus Schweifspitze und\n"
        "Fellbüscheln. Der Strom formt dabei den\n"
        "Buchstaben Y."),
    [SPECIES_SANDSHREW] = COMPOUND_STRING(
        "Egal, aus welcher Höhe dieses Pokémon\n"
        "fällt, es kann den Sturz abfangen, indem\n"
        "es sich zusammenrollt und vom Boden\n"
        "abprallt."),
    [SPECIES_SANDSLASH] = COMPOUND_STRING(
        "Seine Stacheln sind erhärtete Haut. Im\n"
        "Kampf rollt es sich zusammen und greift\n"
        "den Gegner mit den Stacheln an."),
    [SPECIES_SANDSHREW_ALOLA] = COMPOUND_STRING(
        "Das Leben in verschneiten Bergen gab ihm\n"
        "einen Körper aus Eis, hart wie Stahl. Sein\n"
        "Bauch ist weich."),
    [SPECIES_SANDSLASH_ALOLA] = COMPOUND_STRING(
        "Mit großen Krallen bahnt es sich den Weg\n"
        "durch tiefen Schnee. In den Bergen ist es\n"
        "schneller als alle."),
    [SPECIES_NIDORAN_F] = COMPOUND_STRING(
        "Es kämpft zwar nur ungern, doch bereits\n"
        "ein einziger Tropfen des Gifts, das es aus\n"
        "seinen Stacheln absondert, ist tödlich."),
    [SPECIES_NIDORINA] = COMPOUND_STRING(
        "Wittert es Gefahr, stellt es die Stacheln\n"
        "an seinem gesamten Körper auf. Diese\n"
        "wachsen langsamer als bei Nidorino."),
    [SPECIES_NIDOQUEEN] = COMPOUND_STRING(
        "Harte Schuppen umhüllen seinen gesamten\n"
        "Körper wie eine Rüstung. Den Nachwuchs im\n"
        "Bau beschützt es unter Einsatz seines\n"
        "Lebens."),
    [SPECIES_NIDORAN_M] = COMPOUND_STRING(
        "Während es die Umgebung erkundet, lässt\n"
        "es nur seine Ohren aus dem Gras ragen. Bei\n"
        "Gefahr schützt es sich mit seinem\n"
        "hochgiftigen Horn."),
    [SPECIES_NIDORINO] = COMPOUND_STRING(
        "Es ist sehr aggressiv und durchbohrt\n"
        "Gegner mit seinem Horn, das bei Berührung\n"
        "ein starkes Gift absondert."),
    [SPECIES_NIDOKING] = COMPOUND_STRING(
        "Ein einziger Schlag mit seinem Schwanz\n"
        "kann einen Strommast zerteilen, als wäre\n"
        "er ein Streichholz."),
    [SPECIES_CLEFFA] = COMPOUND_STRING(
        "Man erzählt sich, dass überall dort\n"
        "besonders häufig Pii anzutreffen seien,\n"
        "wo Sternschnuppen eingeschlagen sind."),
    [SPECIES_CLEFAIRY] = COMPOUND_STRING(
        "Offenbar kann es aufgrund des\n"
        "gespeicherten Mondlichts in seinen\n"
        "Flügeln auf dem Rücken in der Luft\n"
        "schweben."),
    [SPECIES_CLEFABLE] = COMPOUND_STRING(
        "Ein feenhaftes Pokémon, das sich den\n"
        "Menschen nur selten zeigt. Es scheint\n"
        "sofort die Flucht zu ergreifen, wenn es\n"
        "deren Anwesenheit spürt."),
    [SPECIES_CLEFABLE_MEGA] = COMPOUND_STRING(
        "Es fliegt, indem es mit der Kraft des\n"
        "Mondlichts die Schwerkraft um sich herum\n"
        "steuert."),
    [SPECIES_VULPIX] = COMPOUND_STRING(
        "Während es wächst, wird das Fell seiner\n"
        "sechs warmen Schweife noch schöner und\n"
        "weicher."),
    [SPECIES_NINETALES] = COMPOUND_STRING(
        "Es hat neun lange Schweife und sein Fell\n"
        "glänzt gülden. Man sagt, es soll\n"
        "mindestens 1000 Jahre lang leben."),
    [SPECIES_VULPIX_ALOLA] = COMPOUND_STRING(
        "Sie leben in Gruppen und helfen einander.\n"
        "Bei Hitze erzeugt es mit seinen Schweifen\n"
        "Eissplitter."),
    [SPECIES_NINETALES_ALOLA] = COMPOUND_STRING(
        "Es führt Verirrte im Schnee sicher ins Tal,\n"
        "vergibt aber niemandem, der der Natur\n"
        "schadet."),
    [SPECIES_IGGLYBUFF] = COMPOUND_STRING(
        "Es liebt das Singen, ist aber noch nicht\n"
        "sehr gut darin. Lobt man es regelmäßig,\n"
        "verbessern sich seine Gesangskünste\n"
        "jedoch nach und nach."),
    [SPECIES_JIGGLYPUFF] = COMPOUND_STRING(
        "Wenn es tief einatmet und sich aufbläht,\n"
        "kann es ein noch längeres Lied singen, das\n"
        "seine Zuhörer unweigerlich in Schlaf\n"
        "versetzt."),
    [SPECIES_WIGGLYTUFF] = COMPOUND_STRING(
        "Sein dichtes, flauschiges Fell fühlt sich\n"
        "so toll an, dass man nicht aufhören kann,\n"
        "es anzufassen."),
    [SPECIES_ZUBAT] = COMPOUND_STRING(
        "Da es Sonnenlicht nicht ausstehen kann,\n"
        "schläft es bis zum Sonnenuntergang in\n"
        "Höhlen oder tief im Waldesinneren."),
    [SPECIES_GOLBAT] = COMPOUND_STRING(
        "Untersucht man die scharfen Fangzähne,\n"
        "die es in seine Beute bohrt, um ihr Blut zu\n"
        "saugen, so sind diese innen hohl und\n"
        "erinnern an Strohhalme."),
    [SPECIES_CROBAT] = COMPOUND_STRING(
        "Da sich seine beiden Beine im Laufe der\n"
        "Zeit ebenfalls zu Flügeln entwickelten,\n"
        "verbesserte sich seine Flugfertigkeit\n"
        "enorm."),
    [SPECIES_ODDISH] = COMPOUND_STRING(
        "Es erwacht bei Mondschein und wandert\n"
        "umher. Tagsüber verharrt es still unter\n"
        "der Erde."),
    [SPECIES_GLOOM] = COMPOUND_STRING(
        "Es scheidet klebrigen, speichelähnlichen\n"
        "Nektar aus. Obwohl dieser sehr süß ist,\n"
        "stinkt er so schlimm, dass man sich ihm\n"
        "nicht nähern kann."),
    [SPECIES_VILEPLUME] = COMPOUND_STRING(
        "Es besitzt die größten Blütenblätter der\n"
        "Welt. Aus ihnen verstreut es wie besessen\n"
        "Pollen, die Allergien auslösen."),
    [SPECIES_BELLOSSOM] = COMPOUND_STRING(
        "Es verlässt den Wald, in dem es\n"
        "aufgewachsen ist, um sich mit anderen\n"
        "Blubella zusammenzutun. Ist es\n"
        "aufgeregt, fängt es an zu tanzen."),
    [SPECIES_PARAS] = COMPOUND_STRING(
        "Man findet es vereinzelt an Baumwurzeln\n"
        "in feuchten Wäldern. Die Tochukaso-Pilze\n"
        "auf dem Rücken fehlen bei Geburt und\n"
        "wachsen erst mit der Zeit heran."),
    [SPECIES_PARASECT] = COMPOUND_STRING(
        "Dieses Pokémon wird von einem Pilz\n"
        "kontrolliert, der größer ist als es selbst.\n"
        "Man sagt, dass es feuchte Orte bevorzuge."),
    [SPECIES_VENONAT] = COMPOUND_STRING(
        "Seine Augen setzt es als Radar ein, damit\n"
        "es im Dunkeln aktiv sein kann. Aus ihnen\n"
        "kann Bluzuk auch Strahlen schießen."),
    [SPECIES_VENOMOTH] = COMPOUND_STRING(
        "Beim Angriff schlägt es wild mit seinen\n"
        "großen Flügeln, um seinen Giftpuder\n"
        "überall zu verstreuen."),
    [SPECIES_DIGLETT] = COMPOUND_STRING(
        "Seine Haut ist sehr dünn. Wird es Licht\n"
        "ausgesetzt, erhitzt sich sein Blut und es\n"
        "wird schwach."),
    [SPECIES_DUGTRIO] = COMPOUND_STRING(
        "Im Kampf gräbt es sich ein und attackiert\n"
        "den Gegner plötzlich aus einer\n"
        "unvorhersehbaren Richtung."),
    [SPECIES_DIGLETT_ALOLA] = COMPOUND_STRING(
        "Der metallreiche Boden ließ ihm\n"
        "Stahlhaare wachsen. Sie ändern ihre Form\n"
        "je nach Stimmung."),
    [SPECIES_DUGTRIO_ALOLA] = COMPOUND_STRING(
        "Seine schönen Metallhaare schützen die\n"
        "Köpfe wie ein Helm und dienen als feine\n"
        "Sensoren."),
    [SPECIES_MEOWTH] = COMPOUND_STRING(
        "Glänzende Dinge faszinieren es. Findet es\n"
        "etwas Schimmerndes, leuchtet auch die\n"
        "Münze an seinem Kopf aus unbekanntem\n"
        "Grund auf."),
    [SPECIES_PERSIAN] = COMPOUND_STRING(
        "Es ist aufbrausend. Richtet es seinen\n"
        "Schweif auf, ist Vorsicht geboten. Das ist\n"
        "ein Anzeichen dafür, dass Snobilikat\n"
        "gleich losspringt und zubeißt."),
    [SPECIES_MEOWTH_ALOLA] = COMPOUND_STRING(
        "Es lebte einst bei Alolas Königsfamilie\n"
        "und ist Luxus gewohnt. Klug, stolz und\n"
        "schwer zu zähmen."),
    [SPECIES_PERSIAN_ALOLA] = COMPOUND_STRING(
        "Es blickt auf alle herab. Trotz seines\n"
        "hübschen Gesichts ist es grausam zu\n"
        "geschwächter Beute."),
    [SPECIES_MEOWTH_GALAR] = COMPOUND_STRING(
        "Das Leben bei rauen Seefahrern hat Teile\n"
        "seines Körpers zu Eisen gehärtet."),
    [SPECIES_PERRSERKER] = COMPOUND_STRING(
        "Es entwickelte sich nach einer langen Zeit\n"
        "voller Kämpfe. Nun kann es seine Krallen\n"
        "ausfahren, um sie als Dolche zu nutzen."),
    [SPECIES_MEOWTH_GMAX] = COMPOUND_STRING(
        "Das Muster auf seiner Riesenmünze soll\n"
        "der Schlüssel zum Geheimnis des\n"
        "Dynamax-Phänomens sein."),
    [SPECIES_PSYDUCK] = COMPOUND_STRING(
        "Wenn seine chronischen Kopfschmerzen\n"
        "stärker werden, kann es mysteriöse\n"
        "Kräfte entfalten. Danach erinnert es sich\n"
        "anscheinend nicht daran."),
    [SPECIES_GOLDUCK] = COMPOUND_STRING(
        "Entoron mag stille, langsam fließende\n"
        "Flüsse und Seen. Es ist ein sehr anmutiger\n"
        "Schwimmer."),
    [SPECIES_MANKEY] = COMPOUND_STRING(
        "Auch wenn es guter Stimmung ist, kann es\n"
        "wegen einer Kleinigkeit plötzlich\n"
        "ausrasten und ist daher gefürchtet."),
    [SPECIES_PRIMEAPE] = COMPOUND_STRING(
        "Der Theorie eines Forschers zufolge\n"
        "schäumt Rasaff sogar im Inneren von\n"
        "Pokébällen weiter vor Wut."),
    [SPECIES_ANNIHILAPE] = COMPOUND_STRING(
        "Es leitet den geballten Zorn, den es tief\n"
        "im Herzen trägt, in seine Fäuste. Wenn es\n"
        "zuschlägt, erschüttert es seinen Gegner\n"
        "bis ins Mark."),
    [SPECIES_GROWLITHE] = COMPOUND_STRING(
        "Es ist sehr freundlich und treu. Durch\n"
        "Bellen und Beißen versucht es, Feinde zu\n"
        "verscheuchen."),
    [SPECIES_ARCANINE] = COMPOUND_STRING(
        "Sein imposantes Bellen klingt so\n"
        "majestätisch, dass sich jeder, der es\n"
        "vernimmt, unwillkürlich zu Boden wirft."),
    [SPECIES_GROWLITHE_HISUI] = COMPOUND_STRING(
        "Sie bewachen ihr Revier zu zweit.\n"
        "Vulkangestein im Fell stammt wohl von der\n"
        "Aktivität seiner Heimat."),
    [SPECIES_ARCANINE_HISUI] = COMPOUND_STRING(
        "Es beißt mit flammenden Reißzähnen zu.\n"
        "Trotz seiner Größe täuscht es Gegner mit\n"
        "flinken Finten."),
    [SPECIES_POLIWAG] = COMPOUND_STRING(
        "Da sich seine Beine gerade erst\n"
        "herausgebildet haben, kann es noch nicht\n"
        "gut laufen. Es scheint lieber im Wasser zu\n"
        "schwimmen."),
    [SPECIES_POLIWHIRL] = COMPOUND_STRING(
        "Die Haut seines gesamten Körpers ist\n"
        "feucht. Auf der Bauchspirale fühlt sie\n"
        "sich zudem glatt und weich an."),
    [SPECIES_POLIWRATH] = COMPOUND_STRING(
        "Mittels seiner starken Arme und Beine\n"
        "kann es für den Bruchteil einer Sekunde\n"
        "über Wasser laufen."),
    [SPECIES_POLITOED] = COMPOUND_STRING(
        "Es ist der Anführer von Quapsel und\n"
        "Quaputzi. Fängt Quaxo an, laut seinen\n"
        "Unmut zu äußern, werfen sich alle vor\n"
        "lauter Angst direkt zu Boden."),
    [SPECIES_ABRA] = COMPOUND_STRING(
        "Es schläft 18 Stunden am Tag. Selbst im\n"
        "Schlaf setzt es verschiedene\n"
        "Psycho-Kräfte ein."),
    [SPECIES_KADABRA] = COMPOUND_STRING(
        "Jedes Mal, wenn es seine Kräfte einsetzt,\n"
        "sendet sein Körper besondere Alphawellen\n"
        "aus, die Störungen bei Maschinen\n"
        "hervorrufen."),
    [SPECIES_ALAKAZAM] = COMPOUND_STRING(
        "Seine Gehirnzellen teilen sich\n"
        "kontinuierlich und vermehren sich bis zu\n"
        "seinem Tod. Daher kann es sich an alles\n"
        "erinnern."),
    [SPECIES_ALAKAZAM_MEGA] = COMPOUND_STRING(
        "Es hat seine Muskeln eingetauscht und so\n"
        "seine wahre Kraft entfesselt. Es kann\n"
        "alles vorhersehen."),
    [SPECIES_MACHOP] = COMPOUND_STRING(
        "Sein ganzer Körper besteht aus Muskeln.\n"
        "Auch wenn es nur so groß wie ein\n"
        "Menschenkind ist, kann es 100 Erwachsene\n"
        "durch die Luft werfen."),
    [SPECIES_MACHOKE] = COMPOUND_STRING(
        "Es kann mit einer Hand einen Lastwagen\n"
        "stemmen und nutzt seine Kraft, um\n"
        "Menschen bei schweren körperlichen\n"
        "Arbeiten zu helfen."),
    [SPECIES_MACHAMP] = COMPOUND_STRING(
        "Mit seinen vier Armen hält es die Glieder\n"
        "seiner Gegner fest und macht sie so\n"
        "bewegungsunfähig. Dann wirft es sie weit\n"
        "über den Horizont hinaus."),
    [SPECIES_MACHAMP_GMAX] = COMPOUND_STRING(
        "Eines von ihnen hob einst mit seiner Kraft\n"
        "ein Schiff in Seenot und trug es in den\n"
        "Hafen."),
    [SPECIES_BELLSPROUT] = COMPOUND_STRING(
        "Obwohl sein Körper sehr schmal ist,\n"
        "schnappt es sich seine Beute mit\n"
        "Bewegungen, die so schnell sind, dass man\n"
        "sie mit bloßem Auge kaum sieht."),
    [SPECIES_WEEPINBELL] = COMPOUND_STRING(
        "Dieses Pokémon spuckt Giftpuder, um den\n"
        "Gegner zu lähmen, bevor es ihn mit Säure\n"
        "erledigt."),
    [SPECIES_VICTREEBEL] = COMPOUND_STRING(
        "In seinen Körper aufgenommene Objekte\n"
        "werden von der Säure restlos aufgelöst,\n"
        "egal wie hart sie sind."),
    [SPECIES_VICTREEBEL_MEGA] = COMPOUND_STRING(
        "Durch die Mega-Entwicklung ist seine\n"
        "Säure so viel geworden, dass sie aus dem\n"
        "Maul überläuft."),
    [SPECIES_TENTACOOL] = COMPOUND_STRING(
        "Seine Augen sind durchsichtig wie\n"
        "Kristalle. Aus ihnen schießt es\n"
        "geheimnisvolle Lichtstrahlen."),
    [SPECIES_TENTACRUEL] = COMPOUND_STRING(
        "Im Kampf breitet es all seine 80 Tentakel\n"
        "aus und bildet mit ihnen ein giftiges Netz,\n"
        "um seine Gegner darin zu fangen."),
    [SPECIES_GEODUDE] = COMPOUND_STRING(
        "Viele Leute bemerken dieses Pokémon\n"
        "nicht. Sieht man sich die Umgebung jedoch\n"
        "genauer an, kann man dort viele Kleinstein\n"
        "entdecken."),
    [SPECIES_GRAVELER] = COMPOUND_STRING(
        "Mit Moos überzogene Steine sind seine\n"
        "absolute Leibspeise. Es vertilgt täglich\n"
        "laut knirschend mindestens eine Tonne\n"
        "davon."),
    [SPECIES_GOLEM] = COMPOUND_STRING(
        "Es kann sich in die Luft sprengen und\n"
        "nutzt die Kraft dieser Explosionen, um von\n"
        "Berg zu Berg zu springen."),
    [SPECIES_GEODUDE_ALOLA] = COMPOUND_STRING(
        "Sein Körper ist ein Magnetstein. Wer\n"
        "versehentlich darauf tritt, bekommt\n"
        "einen Kopfstoß mit Stromschlag."),
    [SPECIES_GRAVELER_ALOLA] = COMPOUND_STRING(
        "Streiten zwei um ihr Lieblingsfutter,\n"
        "blitzt und knallt es. Man nennt sie das\n"
        "Feuerwerk der Erde."),
    [SPECIES_GOLEM_ALOLA] = COMPOUND_STRING(
        "Es feuert elektrisch geladene Steine ab.\n"
        "Schon ein Streifschuss lähmt den Gegner."),
    [SPECIES_PONYTA] = COMPOUND_STRING(
        "Sie leben in Herden auf Grasebenen. Bei\n"
        "der Geburt fehlt ihnen die feurige Mähne,\n"
        "doch sie wächst in nur einer Stunde\n"
        "vollständig heran."),
    [SPECIES_RAPIDASH] = COMPOUND_STRING(
        "Dank seiner erstaunlichen\n"
        "Beschleunigungskraft erreicht es aus dem\n"
        "Stand in nur zehn Schritten seine\n"
        "Höchstgeschwindigkeit."),
    [SPECIES_PONYTA_GALAR] = COMPOUND_STRING(
        "Sein Horn hat heilende Kräfte. Es liest in\n"
        "deinem Herzen. Findet es Böses, versteckt\n"
        "es sich sofort."),
    [SPECIES_RAPIDASH_GALAR] = COMPOUND_STRING(
        "Kaum etwas widersteht seiner\n"
        "Psychoklinge. Sie schlägt ein Loch durch\n"
        "dicke Metallplatten."),
    [SPECIES_SLOWPOKE] = COMPOUND_STRING(
        "Es faulenzt geistesabwesend am Wasser.\n"
        "Wenn es in den Schweif gebissen wird,\n"
        "bemerkt es das erst am nächsten Tag."),
    [SPECIES_SLOWBRO] = COMPOUND_STRING(
        "Das Muschas an seiner Rute lässt nicht\n"
        "locker, da ein leckerer Geschmack aus\n"
        "dieser strömt."),
    [SPECIES_SLOWKING] = COMPOUND_STRING(
        "Sein scharfer Intellekt und sein feines\n"
        "Gespür zeichnen es aus. Es bleibt in jeder\n"
        "Situation gelassen und besonnen."),
    [SPECIES_SLOWBRO_MEGA] = COMPOUND_STRING(
        "Von Mega-Energie durchströmt, wird\n"
        "Muschas zu einer undurchdringlichen\n"
        "Rüstung. Flegmon bleibt gleich."),
    [SPECIES_SLOWPOKE_GALAR] = COMPOUND_STRING(
        "Meist döst es vor sich hin. Seine Nahrung\n"
        "macht seinen Schweif würzig und seinen\n"
        "Blick manchmal scharf."),
    [SPECIES_SLOWBRO_GALAR] = COMPOUND_STRING(
        "Ein Biss von Muschas löste mit den\n"
        "Gewürzen im Körper eine Reaktion aus.\n"
        "Seitdem ist es ein Gift-Pokémon."),
    [SPECIES_SLOWKING_GALAR] = COMPOUND_STRING(
        "Gift und der Schock der Entwicklung haben\n"
        "Muschas so klug gemacht, dass es nun\n"
        "Laschoking steuert."),
    [SPECIES_MAGNEMITE] = COMPOUND_STRING(
        "Es bewegt sich schwebend. Seine Magnete\n"
        "an den Seiten senden unter anderem\n"
        "elektromagnetische Wellen aus."),
    [SPECIES_MAGNETON] = COMPOUND_STRING(
        "Mehrere miteinander verbundene\n"
        "Magnetilo bilden dieses Pokémon. Es heißt,\n"
        "es erscheine in Massen, wenn vermehrt\n"
        "Sonnenflecken auftreten."),
    [SPECIES_MAGNEZONE] = COMPOUND_STRING(
        "Ein besonderes Magnetfeld ordnete\n"
        "Magnetons Moleküle neu und es\n"
        "entwickelte sich zu Magnezone."),
    [SPECIES_FARFETCHD] = COMPOUND_STRING(
        "Ohne seine Lauchstange ist es nicht\n"
        "lebensfähig, weshalb es sie bis zum\n"
        "Äußersten gegen Feinde verteidigt."),
    [SPECIES_FARFETCHD_GALAR] = COMPOUND_STRING(
        "Die Lauchstangen in Galar sind dicker und\n"
        "länger. Tapfere Porenta passten sich\n"
        "ihnen an."),
    [SPECIES_SIRFETCHD] = COMPOUND_STRING(
        "Der Lauch dient ihm als Waffe und zur\n"
        "Abwehr, aber viele essen ihn auch. Mit den\n"
        "harten Blättern pariert es und mit der\n"
        "scharfen Stange kontert es."),
    [SPECIES_DODUO] = COMPOUND_STRING(
        "Seine beiden Köpfe schlafen nie\n"
        "gleichzeitig, sondern wechseln sich\n"
        "ungefähr jede Stunde mit der Wache ab."),
    [SPECIES_DODRIO] = COMPOUND_STRING(
        "Der stärkste Kopf mit dem dicksten Hals\n"
        "übernimmt als Anführer die Kontrolle über\n"
        "den Körper."),
    [SPECIES_SEEL] = COMPOUND_STRING(
        "Je niedriger die Temperatur, desto wohler\n"
        "fühlt es sich. Es schwimmt vergnügt durch\n"
        "kalte Meere, auf denen Eisschollen\n"
        "treiben."),
    [SPECIES_DEWGONG] = COMPOUND_STRING(
        "Es speichert thermische Energie in seinem\n"
        "Körper, um der Kälte standzuhalten.\n"
        "Selbst in eiskalten Meeren schwimmt es\n"
        "acht Knoten schnell."),
    [SPECIES_GRIMER] = COMPOUND_STRING(
        "Wenn die Körper von zwei Sleima\n"
        "miteinander kombiniert werden, so\n"
        "entstehen völlig neue Arten von Gift."),
    [SPECIES_MUK] = COMPOUND_STRING(
        "Sein Gestank ist unerträglich. Das starke\n"
        "Gift, aus dem sein Körper besteht, macht\n"
        "jeder Pflanze in seinem Weg den Garaus."),
    [SPECIES_GRIMER_ALOLA] = COMPOUND_STRING(
        "Rund hundert von ihnen leben auf Alolas\n"
        "Müllhalde. Fleißig fressen sie jede Art von\n"
        "Abfall."),
    [SPECIES_MUK_ALOLA] = COMPOUND_STRING(
        "Es ist ruhig und freundlich. Bekommt es\n"
        "aber lange keinen Müll, zerlegt und frisst\n"
        "es die Möbel."),
    [SPECIES_SHELLDER] = COMPOUND_STRING(
        "Klammert es sich mit seiner Schale an\n"
        "einen Gegner, so wird sein weiches\n"
        "Inneres freigelegt. Es tut dies daher nur\n"
        "im äußersten Notfall."),
    [SPECIES_CLOYSTER] = COMPOUND_STRING(
        "Niemand weiß, wie Austos ohne Schale\n"
        "aussieht. Wird es angegriffen, schießt es\n"
        "ununterbrochen mit seinen Stacheln."),
    [SPECIES_GASTLY] = COMPOUND_STRING(
        "Es ist aus Gasen entstanden. Wird jemand\n"
        "in seinen gasförmigen, giftigen Körper\n"
        "gehüllt, so fällt er in Ohnmacht."),
    [SPECIES_HAUNTER] = COMPOUND_STRING(
        "Wen es mit seiner gasförmigen Zunge\n"
        "ableckt, dem wird die Lebenskraft\n"
        "entzogen. In der Dunkelheit verborgen\n"
        "lauert es auf seine Beute."),
    [SPECIES_GENGAR] = COMPOUND_STRING(
        "Es versteckt sich nachts im Schatten der\n"
        "Menschen und absorbiert deren Wärme,\n"
        "sodass sie unaufhörlich schaudern."),
    [SPECIES_GENGAR_MEGA] = COMPOUND_STRING(
        "Es will jedem das Leben nehmen und\n"
        "versucht sogar, seinen eigenen Trainer zu\n"
        "verfluchen."),
    [SPECIES_GENGAR_GMAX] = COMPOUND_STRING(
        "Gerüchten zufolge führt sein riesiges\n"
        "Maul nicht in seinen Körper, sondern\n"
        "direkt ins Jenseits."),
    [SPECIES_ONIX] = COMPOUND_STRING(
        "Es lebt gewöhnlich unter der Erde.\n"
        "Während es sich mit 80 km/h durchs\n"
        "Erdreich bohrt, sucht es nach Nahrung."),
    [SPECIES_STEELIX] = COMPOUND_STRING(
        "Mit den kräftigen Kiefern beißt es sich\n"
        "seinen Weg durchs Felsgestein. Es kann\n"
        "selbst in der unterirdischen Dunkelheit\n"
        "noch sehen."),
    [SPECIES_STEELIX_MEGA] = COMPOUND_STRING(
        "Seine Zellen sind durch Mega-Energie\n"
        "kristallisiert, härter als jedes Mineral\n"
        "und hitzebeständig."),
    [SPECIES_DROWZEE] = COMPOUND_STRING(
        "Wenn es mit seiner großen Nase zuckt,\n"
        "kann es feststellen, wo jemand schläft\n"
        "und was er gerade träumt."),
    [SPECIES_HYPNO] = COMPOUND_STRING(
        "Es hält immer ein Pendel, welches es in\n"
        "einem gleichmäßigen Rhythmus bewegt.\n"
        "Dies verursacht bei jedem in seiner Nähe\n"
        "Müdigkeit."),
    [SPECIES_KRABBY] = COMPOUND_STRING(
        "Es lebt in Löchern, die es am Strand in den\n"
        "Sand gräbt. Seine Scheren wachsen\n"
        "vollständig nach, wenn es sie im Kampf\n"
        "verliert."),
    [SPECIES_KINGLER] = COMPOUND_STRING(
        "Seine größere Schere verfügt zwar über\n"
        "eine außerordentliche Stärke, aber durch\n"
        "ihr immenses Gewicht ist sie nur schwer\n"
        "zu handhaben."),
    [SPECIES_KINGLER_GMAX] = COMPOUND_STRING(
        "Gigadynamax-Energie ließ seine linke\n"
        "Schere riesig wachsen. Sie kann alles\n"
        "zermalmen."),
    [SPECIES_VOLTORB] = COMPOUND_STRING(
        "Viele Menschen verwechseln Voltobal mit\n"
        "einem Pokéball und erhalten beim\n"
        "Anfassen einen Stromschlag. Es lebt\n"
        "vorwiegend in Kraftwerken."),
    [SPECIES_ELECTRODE] = COMPOUND_STRING(
        "Es explodiert schon bei kleinsten Reizen\n"
        "und ist unter dem Spitznamen\n"
        "“Bombenkugel“ gefürchtet."),
    [SPECIES_VOLTORB_HISUI] = COMPOUND_STRING(
        "Es ähnelt einem alten Pokéball. Aufgeregt\n"
        "entlädt es den Strom in seinem Bauch und\n"
        "lacht laut."),
    [SPECIES_ELECTRODE_HISUI] = COMPOUND_STRING(
        "Seine Haut ähnelt einer Aprikoko. Gereizt\n"
        "entlädt es Strom wie 20 Blitze."),
    [SPECIES_EXEGGCUTE] = COMPOUND_STRING(
        "Die Köpfe nutzen untereinander\n"
        "Telepathie, die nur sie wahrnehmen\n"
        "können, um stets eine Gruppe von sechs\n"
        "Exemplaren zu bilden."),
    [SPECIES_EXEGGUTOR] = COMPOUND_STRING(
        "Es heißt, in sehr seltenen Fällen falle\n"
        "einer seiner Köpfe zu Boden und lebe als\n"
        "Owei weiter."),
    [SPECIES_EXEGGUTOR_ALOLA] = COMPOUND_STRING(
        "Alola ist ideal für dieses Pokémon. Die\n"
        "Einheimischen sagen, so müsse Kokowei\n"
        "aussehen."),
    [SPECIES_CUBONE] = COMPOUND_STRING(
        "Denkt es an seine verstorbene Mutter,\n"
        "bricht es in Tränen aus. Sein Wehklagen\n"
        "lässt den Schädel, den es auf dem Kopf\n"
        "trägt, klappern."),
    [SPECIES_MAROWAK] = COMPOUND_STRING(
        "Von Geburt an führt dieses wilde Pokémon\n"
        "einen Knochen mit sich, den es geschickt\n"
        "einzusetzen weiß."),
    [SPECIES_TYROGUE] = COMPOUND_STRING(
        "Um immer stärker zu werden, stählt es\n"
        "seinen Körper wie besessen und fordert\n"
        "absolut jeden zum Kampf heraus, der ihm\n"
        "über den Weg läuft."),
    [SPECIES_HITMONLEE] = COMPOUND_STRING(
        "Es kann die Bänder in seinen Beinen nach\n"
        "Belieben dehnen und zusammenziehen,\n"
        "wodurch sich die Reichweite seiner Tritte\n"
        "verdoppelt."),
    [SPECIES_HITMONCHAN] = COMPOUND_STRING(
        "Seine Fäuste bestehen aus reiner\n"
        "Muskelmasse. Alle drei Minuten muss es\n"
        "kurz Pause machen, um Luft zu schnappen\n"
        "und sich zu sammeln."),
    [SPECIES_HITMONTOP] = COMPOUND_STRING(
        "Es dreht sich auf seinem Horn um die\n"
        "eigene Achse und teilt dabei elegante\n"
        "Tritte aus. Das Horn wächst sein ganzes\n"
        "Leben lang weiter."),
    [SPECIES_LICKITUNG] = COMPOUND_STRING(
        "Anstatt der Hände verwendet es seine\n"
        "Zunge, die doppelt so lang ist wie sein\n"
        "Körper. An seinem klebrigen Speichel\n"
        "bleibt alles haften."),
    [SPECIES_LICKILICKY] = COMPOUND_STRING(
        "Es umklammert Dinge mit seiner dehnbaren\n"
        "Zunge. Nähert man sich ihm achtlos, wird\n"
        "man von seinem Speichel durchnässt."),
    [SPECIES_KOFFING] = COMPOUND_STRING(
        "Das giftige Gas in seinem Inneren ist\n"
        "etwas leichter als Luft. Dadurch schwebt\n"
        "es stets in geringer Höhe."),
    [SPECIES_WEEZING] = COMPOUND_STRING(
        "Atmet es giftige Gase von Abfällen ein,\n"
        "bläht es sich auf und sein Inneres riecht\n"
        "noch schlimmer."),
    [SPECIES_WEEZING_GALAR] = COMPOUND_STRING(
        "Als Fabriken einst die Luft verpesteten,\n"
        "nahm es diese Form an. Es frisst Schmutz\n"
        "und atmet saubere Luft aus."),
    [SPECIES_RHYHORN] = COMPOUND_STRING(
        "Wenn es losstürmt, können selbst\n"
        "Felsbrocken es nicht mehr stoppen. Wegen\n"
        "dieser Veranlagung vergrößerte sich sein\n"
        "Lebensraum immer weiter."),
    [SPECIES_RHYDON] = COMPOUND_STRING(
        "Da es nach seiner Entwicklung aufrecht\n"
        "auf seinen Hinterbeinen gehen kann,\n"
        "erstreckt sich sein Lebensraum nun auch\n"
        "über raue Berge."),
    [SPECIES_RHYPERIOR] = COMPOUND_STRING(
        "Sein Gehirn mag zwar noch kleiner sein als\n"
        "das von Rizeros, aber dafür investiert es\n"
        "umso mehr Energie in den Kampf. Deshalb\n"
        "ist es sehr stark."),
    [SPECIES_HAPPINY] = COMPOUND_STRING(
        "Es hält den runden, weißen Stein für ein Ei\n"
        "und kümmert sich um ihn. Es achtet sehr\n"
        "auf seine Haarlocke."),
    [SPECIES_CHANSEY] = COMPOUND_STRING(
        "Chaneira bewegt sich behutsam, damit\n"
        "sein Ei nicht zerbricht. Es kann jedoch\n"
        "sehr schnell davonlaufen."),
    [SPECIES_BLISSEY] = COMPOUND_STRING(
        "Eier, die es legt, stecken voller\n"
        "Fröhlichkeit. Schon ein Bissen erzeugt ein\n"
        "breites Lächeln."),
    [SPECIES_TANGELA] = COMPOUND_STRING(
        "Es ist von blauen Ranken umgeben. Niemand\n"
        "hat jemals das dahinter verborgene\n"
        "Gesicht gesehen."),
    [SPECIES_TANGROWTH] = COMPOUND_STRING(
        "Aufgrund der langen Ranken, die seine\n"
        "Gestalt bedecken, erinnert es an einen\n"
        "Busch. Es bewegt gebündelte Ranken wie\n"
        "Arme und umschlingt damit seine Beute."),
    [SPECIES_KANGASKHAN] = COMPOUND_STRING(
        "Es zieht seinen Nachwuchs in dem Beutel\n"
        "seines Bauches heran und lässt ihn nur\n"
        "hinaus zum Spielen, wenn es sich sicher\n"
        "fühlt."),
    [SPECIES_KANGASKHAN_MEGA] = COMPOUND_STRING(
        "Sieht die Mutter ihr mega-entwickeltes\n"
        "Kind, denkt sie an den Tag, an dem es sie\n"
        "verlassen wird."),
    [SPECIES_HORSEA] = COMPOUND_STRING(
        "Es hält mithilfe seines Schwanzes, der\n"
        "wie eine Spule aufgewickelt ist, das\n"
        "Gleichgewicht. Manchmal spuckt es Tinte\n"
        "aus seinem Mund."),
    [SPECIES_SEADRA] = COMPOUND_STRING(
        "Aus seinen Flossenspitzen tritt Gift aus.\n"
        "Seine Flossen und Knochen stehen als\n"
        "Inhaltsstoffe für traditionelle Medizin\n"
        "hoch im Kurs."),
    [SPECIES_KINGDRA] = COMPOUND_STRING(
        "Dieses Pokémon soll Kraft sammeln, indem\n"
        "es in Meerestiefen schläft, in die kein\n"
        "anderes Lebewesen vordringen kann."),
    [SPECIES_GOLDEEN] = COMPOUND_STRING(
        "Dieses Pokémon, das mit einer\n"
        "Geschwindigkeit von bis zu fünf Knoten\n"
        "schwimmt, wehrt sich bei Gefahr mit\n"
        "seinem spitzen Horn."),
    [SPECIES_SEAKING] = COMPOUND_STRING(
        "Dieses Pokémon lebt in ausgehöhlten\n"
        "Felsen im Flussbett und setzt sein\n"
        "spitzes Horn ein, um seine Familie zu\n"
        "beschützen."),
    [SPECIES_STARYU] = COMPOUND_STRING(
        "Auch wenn sein Körper\n"
        "auseinandergerissen wird, kann es sich\n"
        "regenerieren, solange sein leuchtender\n"
        "Kern intakt bleibt."),
    [SPECIES_STARMIE] = COMPOUND_STRING(
        "Der rote Kern in seiner Körpermitte\n"
        "sendet mysteriöse Radiowellen in den\n"
        "Nachthimmel."),
    [SPECIES_STARMIE_MEGA] = COMPOUND_STRING(
        "Seine Bewegungen sind menschlicher\n"
        "geworden. Ob es reden oder die Menschheit\n"
        "ersetzen will, ist unklar."),
    [SPECIES_MIME_JR] = COMPOUND_STRING(
        "Ab u. zu taucht es unerwartet auf\n"
        "lebhaften Märkten auf. Wie ein kleines\n"
        "Kind ahmt es Menschen nach u. beobachtet\n"
        "dann gespannt, wie sie darauf reagieren."),
    [SPECIES_MR_MIME] = COMPOUND_STRING(
        "Mit Wellen, die es aus seinen\n"
        "Fingerspitzen ausstößt, verhärtet es die\n"
        "Luft und erzeugt eine Wand, an der selbst\n"
        "mächtige Attacken scheitern."),
    [SPECIES_MR_MIME_GALAR] = COMPOUND_STRING(
        "Es steppt gern. Mit seinen Füßen erzeugt\n"
        "es einen Eisboden, den es als Barriere\n"
        "hochtritt."),
    [SPECIES_MR_RIME] = COMPOUND_STRING(
        "Dank seiner unterhaltsamen Bewegungen\n"
        "ist es allseits sehr beliebt. Von dem\n"
        "Muster auf seinem Bauch sendet es\n"
        "Psycho-Kräfte aus."),
    [SPECIES_SCYTHER] = COMPOUND_STRING(
        "Es erlegt seine Beute, indem es sie mit\n"
        "seinen scharfen Sicheln zerschlitzt.\n"
        "Seine Flügel nutzt es nur äußerst selten\n"
        "zum Fliegen."),
    [SPECIES_SCIZOR] = COMPOUND_STRING(
        "Sein Körper besteht aus Stahl. Es\n"
        "schüchtert Gegner ein, indem es seine mit\n"
        "Augenmustern versehenen Scheren erhebt."),
    [SPECIES_SCIZOR_MEGA] = COMPOUND_STRING(
        "Die Energie in seinem Körper droht ständig\n"
        "überzulaufen. Lange Kämpfe hält es nicht\n"
        "durch."),
    [SPECIES_KLEAVOR] = COMPOUND_STRING(
        "Dieses grobe, ungehobelte und aggressive\n"
        "Pokémon wirbelt wild mit seinen\n"
        "wuchtigen Äxten aus Stein, um Beute\n"
        "niederzustrecken."),
    [SPECIES_SMOOCHUM] = COMPOUND_STRING(
        "Dieses Pokémon berührt alles Mögliche\n"
        "prüfend mit seinen Lippen, die sich dann\n"
        "merken, was es mag und was nicht."),
    [SPECIES_JYNX] = COMPOUND_STRING(
        "Sein Ruf klingt wie menschliche Sprache.\n"
        "Trotzdem ist nicht zu verstehen, was es\n"
        "sagt."),
    [SPECIES_ELEKID] = COMPOUND_STRING(
        "Es lässt seine Arme kreisen, um\n"
        "Elektrizität zu generieren, doch da es\n"
        "schnell müde wird, erzeugt es nur eine\n"
        "kleine Menge."),
    [SPECIES_ELECTABUZZ] = COMPOUND_STRING(
        "Es wird danach geforscht, die Energie von\n"
        "Blitzen in Elektek zu speichern, um sie so\n"
        "jederzeit verfügbar zu machen."),
    [SPECIES_ELECTIVIRE] = COMPOUND_STRING(
        "Es berührt Gegner mit seinen\n"
        "Schweifspitzen, um dann augenblicklich\n"
        "Starkstrom mit einer Spannung von über\n"
        "20 000 V zu entladen."),
    [SPECIES_MAGBY] = COMPOUND_STRING(
        "Bei jedem Atemzug springen Funken aus\n"
        "seinem Mund und aus seinen Nasenlöchern."),
    [SPECIES_MAGMAR] = COMPOUND_STRING(
        "Auf der Oberfläche seines Körpers\n"
        "entstehen lodernde Flammen, die an die\n"
        "der Sonne erinnern."),
    [SPECIES_MAGMORTAR] = COMPOUND_STRING(
        "Es lebt in Vulkankratern. Angeblich gibt es\n"
        "pro Vulkan immer nur ein Magbrant-Paar."),
    [SPECIES_PINSIR] = COMPOUND_STRING(
        "Beim Angriff schwingt es seine langen\n"
        "Hörner umher. In Kälteperioden versteckt\n"
        "es sich tief im Wald."),
    [SPECIES_PINSIR_MEGA] = COMPOUND_STRING(
        "Die Mega-Entwicklung versetzt es in\n"
        "ständige Erregung. Es spießt Gegner mit\n"
        "seinen Hörnern auf."),
    [SPECIES_TAUROS] = COMPOUND_STRING(
        "Sie kämpfen mit ihren Hörnern. Starke\n"
        "Tauros, welche die Herde beschützen, sind\n"
        "stolz auf ihre mit vielen Kampfspuren\n"
        "versehenen Hörner."),
    [SPECIES_TAUROS_PALDEA_COMBAT] = COMPOUND_STRING(
        "Es hat einen muskulösen Körper und glänzt\n"
        "im Nahkampf. Mit kurzen Hörnern trifft es\n"
        "Schwachstellen."),
    [SPECIES_TAUROS_PALDEA_BLAZE] = COMPOUND_STRING(
        "Seine Hörner werden über 1.000 Grad heiß.\n"
        "Wer getroffen wird, erleidet Wunden und\n"
        "Verbrennungen."),
    [SPECIES_TAUROS_PALDEA_AQUA] = COMPOUND_STRING(
        "Es schießt Wasser aus Löchern in den\n"
        "Hornspitzen. Die Strahlen durchbohren\n"
        "seine Gegner."),
    [SPECIES_MAGIKARP] = COMPOUND_STRING(
        "Es ist nahezu nutzlos, was\n"
        "Geschwindigkeit und Kraft angeht. Dieses\n"
        "Pokémon ist das schwächste und\n"
        "erbärmlichste der Welt."),
    [SPECIES_GYARADOS] = COMPOUND_STRING(
        "In alten Schriften wird von einem Garados\n"
        "berichtet, das ein Dorf niedergebrannt\n"
        "haben soll, in dem ein Streit ausgebrochen\n"
        "war."),
    [SPECIES_GYARADOS_MEGA] = COMPOUND_STRING(
        "Es will alles zerstören, was es erreicht,\n"
        "gehorcht aber einem Trainer, dem es\n"
        "wirklich vertraut."),
    [SPECIES_LAPRAS] = COMPOUND_STRING(
        "Dieses intelligente Pokémon versteht die\n"
        "Sprache der Menschen und liebt es, mit\n"
        "ihnen auf dem Rücken über das Meer zu\n"
        "schwimmen."),
    [SPECIES_LAPRAS_GMAX] = COMPOUND_STRING(
        "Über 5.000 Menschen können zugleich auf\n"
        "seinem Panzer reiten, ganz ohne zu\n"
        "schaukeln."),
    [SPECIES_DITTO] = COMPOUND_STRING(
        "Es kann seine eigene Zellstruktur frei\n"
        "zusammensetzen und sich in jede andere\n"
        "Lebensform verwandeln."),
    [SPECIES_EEVEE_GMAX] = COMPOUND_STRING(
        "Das Erbmaterial dieses besonderen\n"
        "Pokémon ist instabil, weshalb es das\n"
        "Potenzial für viele verschiedene\n"
        "Entwicklungen in sich trägt."),
    [SPECIES_VAPOREON] = COMPOUND_STRING(
        "Durch die Entwicklung ist sein Körper wie\n"
        "geschaffen für das Leben unter Wasser.\n"
        "Es wird eins mit dem Wasser und somit\n"
        "unsichtbar."),
    [SPECIES_JOLTEON] = COMPOUND_STRING(
        "Dieses Pokémon entzieht der Atmosphäre\n"
        "negative Ionen und kann dann Blitze von\n"
        "10 000 V Stärke aus seinem Maul abfeuern."),
    [SPECIES_FLAREON] = COMPOUND_STRING(
        "Es trägt einen Flammensack im Körper und\n"
        "erhöht seine Körpertemperatur\n"
        "unmittelbar vor einem Kampf auf bis zu\n"
        "900 ºC."),
    [SPECIES_ESPEON] = COMPOUND_STRING(
        "Sein ganzer Körper ist mit feinen Haaren\n"
        "bedeckt, durch die es Luftströme spüren\n"
        "und so das Wetter und die Gedanken von\n"
        "Feinden voraussagen kann."),
    [SPECIES_UMBREON] = COMPOUND_STRING(
        "Dieses Pokémon entstand, als das\n"
        "Mondlicht die genetische Struktur eines\n"
        "Evoli veränderte. Es lauert seiner Beute\n"
        "im Schutz der Dunkelheit auf."),
    [SPECIES_LEAFEON] = COMPOUND_STRING(
        "Genau wie Pflanzen betreibt es\n"
        "Fotosynthese und ist deshalb stets von\n"
        "sauberer Luft umgeben."),
    [SPECIES_GLACEON] = COMPOUND_STRING(
        "Indem es seine Körpertemperatur\n"
        "kontrolliert, lässt es die Luft um sich\n"
        "herum gefrieren und erzeugt so ein\n"
        "Diamantstaubgestöber."),
    [SPECIES_SYLVEON] = COMPOUND_STRING(
        "Es umwickelt den Arm seines geliebten\n"
        "Trainers mit seinen bandförmigen Fühlern\n"
        "und geht so mit ihm spazieren."),
    [SPECIES_PORYGON] = COMPOUND_STRING(
        "Dieses künstliche Pokémon wurde mithilfe\n"
        "neuester Technologien erschaffen. Es\n"
        "kann durch den Cyberspace reisen."),
    [SPECIES_PORYGON2] = COMPOUND_STRING(
        "Diese verbesserte Version von Porygon\n"
        "wurde für die Erschließung anderer\n"
        "Planeten gebaut, jedoch kann sie noch\n"
        "nicht einmal fliegen."),
    [SPECIES_PORYGON_Z] = COMPOUND_STRING(
        "Es wurde umprogrammiert, um auch in\n"
        "anderen Dimensionen einsatzfähig zu sein.\n"
        "Dies verlief jedoch nicht so wie geplant."),
    [SPECIES_OMANYTE] = COMPOUND_STRING(
        "Dieses Pokémon, welches mittels\n"
        "hochmoderner Wissenschaft aus einem\n"
        "Fossil reanimiert wurde, lebte vor\n"
        "Urzeiten im Meer."),
    [SPECIES_OMASTAR] = COMPOUND_STRING(
        "Man geht davon aus, dass dieses Pokémon\n"
        "einst ausgestorben ist, weil sein\n"
        "spiralförmiges Gehäuse zu groß wurde."),
    [SPECIES_KABUTO] = COMPOUND_STRING(
        "Man geht davon aus, dass dieses Pokémon,\n"
        "das sich mit einem harten Panzer schützt,\n"
        "vor 300 Millionen Jahren die Strände\n"
        "bevölkerte."),
    [SPECIES_KABUTOPS] = COMPOUND_STRING(
        "Man vermutet, dass dieses Pokémon\n"
        "begann, an Land zu leben, weil seine Beute\n"
        "irgendwann ebenfalls seinen Lebensraum\n"
        "dorthin verlagerte."),
    [SPECIES_AERODACTYL] = COMPOUND_STRING(
        "In Bernstein eingeschlossenes\n"
        "genetisches Material eines Pterosauriers\n"
        "war der Ursprung dieses Pokémon. Beim\n"
        "Fliegen schreit es schrill."),
    [SPECIES_AERODACTYL_MEGA] = COMPOUND_STRING(
        "Die Mega-Entwicklung hat seine Gene ganz\n"
        "wiederhergestellt. Die Steine am Körper\n"
        "sind härter als Diamant."),
    [SPECIES_MUNCHLAX] = COMPOUND_STRING(
        "Wenn es damit beschäftigt ist, sein\n"
        "Futter hinunterzuschlingen, vergisst es\n"
        "glatt, dass es auch noch Futter unter\n"
        "seinem Fell versteckt hat."),
    [SPECIES_SNORLAX] = COMPOUND_STRING(
        "Seine Magensäfte können jedes Gift\n"
        "zersetzen. Es macht ihm nichts aus, Dinge\n"
        "vom Boden zu fressen."),
    [SPECIES_SNORLAX_GMAX] = COMPOUND_STRING(
        "Gigadynamax-Energie ließ Samen und\n"
        "Kiesel, die an Relaxo kleben, riesig\n"
        "wachsen."),
    [SPECIES_ARTICUNO] = COMPOUND_STRING(
        "Ein Legendäres Vogel-Pokémon. Es kann die\n"
        "Feuchtigkeit in der Luft gefrieren lassen\n"
        "und so Schneestürme erzeugen."),
    [SPECIES_ARTICUNO_GALAR] = COMPOUND_STRING(
        "Seine Strahlen lähmen Gegner wie\n"
        "gefroren. Federn aus Psycho-Energie\n"
        "schneiden Eisenplatten."),
    [SPECIES_ZAPDOS] = COMPOUND_STRING(
        "Ein Legendäres Vogel-Pokémon. Es soll in\n"
        "Gewitterwolken leben und herrscht frei\n"
        "über Blitz und Donner."),
    [SPECIES_ZAPDOS_GALAR] = COMPOUND_STRING(
        "Seine Federn knistern wie Strom. Es rennt\n"
        "mit fast 300 km/h durch die Berge."),
    [SPECIES_MOLTRES] = COMPOUND_STRING(
        "Ein Legendäres Vogel-Pokémon. Es heißt,\n"
        "der Frühling breche an, wenn sich Lavados\n"
        "zeigt."),
    [SPECIES_MOLTRES_GALAR] = COMPOUND_STRING(
        "Seine finstere Aura verzehrt den Geist\n"
        "jedes Wesens, das sie trifft."),
    [SPECIES_DRATINI] = COMPOUND_STRING(
        "Dieses Pokémon strotzt vor\n"
        "Lebensenergie. Es häutet sich ständig und\n"
        "wird dadurch größer."),
    [SPECIES_DRAGONAIR] = COMPOUND_STRING(
        "Die kristallenen Bälle an seinem Schweif\n"
        "scheinen es ihm zu ermöglichen, das\n"
        "Wetter nach Belieben zu beeinflussen."),
    [SPECIES_DRAGONITE] = COMPOUND_STRING(
        "Dieses Pokémon lebt angeblich irgendwo in\n"
        "den Weiten des Meeres. Boote, die\n"
        "Schiffbruch erlitten haben, geleitet es\n"
        "sicher an die Küste."),
    [SPECIES_DRAGONITE_MEGA] = COMPOUND_STRING(
        "Die Mega-Entwicklung hat seine Güte\n"
        "übermäßig verstärkt. Es besiegt Gegner\n"
        "voller Mitgefühl."),
    [SPECIES_MEWTWO] = COMPOUND_STRING(
        "Dieses Pokémon ist das Resultat\n"
        "jahrelanger skrupelloser Genexperimente,\n"
        "die von einem Wissenschaftler\n"
        "durchgeführt wurden."),
    [SPECIES_MEWTWO_MEGA_X] = COMPOUND_STRING(
        "Psycho-Kraft stärkt seine Muskeln. Es\n"
        "greift mit einer Tonne Kraft und sprintet\n"
        "100 m in 2 Sekunden."),
    [SPECIES_MEWTWO_MEGA_Y] = COMPOUND_STRING(
        "Es ist kleiner geworden, doch seine\n"
        "Geisteskraft ist enorm. Ein Gedanke\n"
        "zerschmettert Hochhäuser."),
    [SPECIES_MEW] = COMPOUND_STRING(
        "Da es alle möglichen Attacken beherrschen\n"
        "kann, wird es von Wissenschaftlern als\n"
        "Vorfahre aller Pokémon betrachtet."),
    [SPECIES_CHIKORITA] = COMPOUND_STRING(
        "Ein leicht süßlicher Duft geht von dem\n"
        "Blatt auf seinem Kopf aus. Es ist\n"
        "sanftmütig und badet gern in der Sonne."),
    [SPECIES_BAYLEEF] = COMPOUND_STRING(
        "Ein würziges Aroma geht von seiner\n"
        "Halsgegend aus. Es hat eine belebende\n"
        "Wirkung."),
    [SPECIES_MEGANIUM] = COMPOUND_STRING(
        "Das Aroma, das von seinen Blütenblättern\n"
        "ausgeht, enthält Stoffe, die jegliche\n"
        "Aggressivität schwinden lassen."),
    [SPECIES_MEGANIUM_MEGA] = COMPOUND_STRING(
        "Aus seinen vier Blüten feuert es einen\n"
        "gewaltigen Solarstrahl, die\n"
        "Mega-Solarkanone."),
    [SPECIES_CYNDAQUIL] = COMPOUND_STRING(
        "Die Flammen auf seinem Rücken lodern am\n"
        "stärksten, wenn es zornig ist. Dadurch\n"
        "schüchtert es seine Feinde ein."),
    [SPECIES_QUILAVA] = COMPOUND_STRING(
        "Das Fell dieses Pokémon ist nicht\n"
        "entflammbar. Feuer-Angriffe jeglicher\n"
        "Art machen ihm nichts aus."),
    [SPECIES_TYPHLOSION] = COMPOUND_STRING(
        "Wenn sein Zorn das Maximum erreicht, wird\n"
        "es so heiß, dass alles, was es berührt,\n"
        "augenblicklich in Flammen aufgeht."),
    [SPECIES_TYPHLOSION_HISUI] = COMPOUND_STRING(
        "Es soll verlorene Seelen mit seinen\n"
        "Flammen reinigen und ins Jenseits führen."),
    [SPECIES_TOTODILE] = COMPOUND_STRING(
        "Dieses Pokémon ist trotz seiner geringen\n"
        "Größe sehr wild. Sobald es sieht, dass sich\n"
        "etwas bewegt, schnappt es danach."),
    [SPECIES_CROCONAW] = COMPOUND_STRING(
        "Verliert es einen seiner Zähne, wächst\n"
        "prompt ein neuer nach. Es hat immer 48\n"
        "Zähne in seinem Maul."),
    [SPECIES_FERALIGATR] = COMPOUND_STRING(
        "Für gewöhnlich bewegt es sich eher\n"
        "langsam. Schnappt es jedoch nach Beute,\n"
        "ist es so schnell, dass man ihm mit den\n"
        "Augen kaum folgen kann."),
    [SPECIES_FERALIGATR_MEGA] = COMPOUND_STRING(
        "Mit Armen und Flosse bildet es ein\n"
        "Riesenmaul, das zehnmal stärker zubeißt\n"
        "als sein echtes."),
    [SPECIES_SENTRET] = COMPOUND_STRING(
        "Trifft es auf Feinde, stellt es sich auf\n"
        "seinen Schweif, um größer zu erscheinen\n"
        "und sie so einzuschüchtern."),
    [SPECIES_FURRET] = COMPOUND_STRING(
        "Es ist flink und sehr geschmeidig. Selbst\n"
        "wenn man es gefangen hat, kann es einem\n"
        "leicht wieder aus den Armen schlüpfen."),
    [SPECIES_HOOTHOOT] = COMPOUND_STRING(
        "Da es die Uhrzeit präzise ansagt, gilt es\n"
        "in manchen Ländern als Gottheit der\n"
        "Weisheit, die mit den Regeln der Welt\n"
        "vertraut ist."),
    [SPECIES_NOCTOWL] = COMPOUND_STRING(
        "Aufgrund seiner geschmeidigen Flügel\n"
        "fliegt es so leise, dass es sich unbemerkt\n"
        "seiner Beute nähern kann."),
    [SPECIES_LEDYBA] = COMPOUND_STRING(
        "Es ist so scheu, dass es sich nur als Teil\n"
        "eines Schwarms von Artgenossen bewegt,\n"
        "denen es seine Gefühle über Gerüche\n"
        "mitteilt."),
    [SPECIES_LEDIAN] = COMPOUND_STRING(
        "Es nutzt das Licht der Sterne als\n"
        "Energiequelle. Je mehr Sterne am\n"
        "Nachthimmel funkeln, desto größer ist das\n"
        "Muster auf seinem Rücken."),
    [SPECIES_SPINARAK] = COMPOUND_STRING(
        "Es spinnt ein Netz aus feinem, aber\n"
        "reißfestem Faden. Dann wartet es\n"
        "geduldig auf Beute, die darin hängen\n"
        "bleibt."),
    [SPECIES_ARIADOS] = COMPOUND_STRING(
        "Da es Fäden sowohl mit dem Hinterleib als\n"
        "auch mit dem Mund spinnt, ist auf den\n"
        "ersten Blick schwer erkennbar, wo sein\n"
        "Kopf ist."),
    [SPECIES_CHINCHOU] = COMPOUND_STRING(
        "Über die Enden seiner Antennen setzt es\n"
        "positive und negative elektrische Ladung\n"
        "frei, um seine Gegner zu betäuben."),
    [SPECIES_LANTURN] = COMPOUND_STRING(
        "Es blendet seine Beute mit einem grellen\n"
        "Licht. Während diese sich nicht rühren\n"
        "kann, verschlingt es sie in einem Stück."),
    [SPECIES_TOGEPI] = COMPOUND_STRING(
        "Aufgrund seines Aussehens wird es in der\n"
        "freien Natur oft mit einem sich\n"
        "bewegenden Ei verwechselt. Sein argloses\n"
        "Lächeln ist Balsam für die Seele."),
    [SPECIES_TOGETIC] = COMPOUND_STRING(
        "Man sagt, es erscheine vor gutherzigen\n"
        "Menschen und streue glänzende Daunen\n"
        "aus, die unter dem Namen “Glücksstaub“\n"
        "bekannt sind."),
    [SPECIES_TOGEKISS] = COMPOUND_STRING(
        "Nur wenige hatten je das Privileg, dieses\n"
        "Pokémon zu Gesicht zu bekommen. Alten\n"
        "Aufzeichnungen zufolge zeigt es sich nur,\n"
        "wenn auf der Welt Frieden herrscht."),
    [SPECIES_NATU] = COMPOUND_STRING(
        "Es bewegt sich hüpfend fort und pickt\n"
        "seine Nahrung aus Kakteen, wobei es\n"
        "Knospen und Dornen geschickt meidet."),
    [SPECIES_XATU] = COMPOUND_STRING(
        "Dieses kuriose Pokémon kann die\n"
        "Vergangenheit und die Zukunft sehen. Es\n"
        "beobachtet täglich den Lauf der Sonne."),
    [SPECIES_MAREEP] = COMPOUND_STRING(
        "Sein weiches Fell wird doppelt so dick,\n"
        "wenn sich statische Elektrizität darin\n"
        "ansammelt. Berührt man es, bekommt man\n"
        "einen Stromschlag."),
    [SPECIES_FLAAFFY] = COMPOUND_STRING(
        "Ist sein Fell vollständig elektrisch\n"
        "geladen, leuchtet sein Schweif. Es feuert\n"
        "Haare ab, die sich bei Berührung entladen."),
    [SPECIES_AMPHAROS] = COMPOUND_STRING(
        "Seine Schwanzspitze leuchtet hell. Ihr\n"
        "Licht ist von Weitem zu sehen und dient\n"
        "all jenen, die sich verirrt haben, als\n"
        "Orientierungspunkt."),
    [SPECIES_AMPHAROS_MEGA] = COMPOUND_STRING(
        "Gewaltige Energie hat seine Zellen gereizt\n"
        "und so sein schlafendes Drachenblut\n"
        "geweckt."),
    [SPECIES_AZURILL] = COMPOUND_STRING(
        "Sein großer, runder Schweif steckt voller\n"
        "Nährstoffe, die es für sein Wachstum\n"
        "braucht."),
    [SPECIES_MARILL] = COMPOUND_STRING(
        "Sein ölgefüllter Schweif dient ihm als\n"
        "Rettungsboje, die es vor der Strömung\n"
        "reißender Flüsse schützt."),
    [SPECIES_AZUMARILL] = COMPOUND_STRING(
        "Verhält es sich regungslos und lauscht, so\n"
        "kann es hören, was sich in reißenden\n"
        "Flüssen verbirgt."),
    [SPECIES_BONSLY] = COMPOUND_STRING(
        "Überschüssiges Wasser in seinem Körper\n"
        "scheidet es über die Augen aus. Die\n"
        "Zusammensetzung der Flüssigkeit ähnelt\n"
        "dem Schweiß von Menschen."),
    [SPECIES_SUDOWOODO] = COMPOUND_STRING(
        "Um nicht angegriffen zu werden, gibt es\n"
        "vor, ein Baum zu sein. Es hasst jedoch\n"
        "Wasser und flieht vor Regen."),
    [SPECIES_HOPPIP] = COMPOUND_STRING(
        "Abgesehen von kalten Gegenden sind sie\n"
        "nahezu überall anzutreffen. Das liegt\n"
        "daran, dass sie sich vom Wind an alle\n"
        "möglichen Orte tragen lassen."),
    [SPECIES_SKIPLOOM] = COMPOUND_STRING(
        "Bei Kälte schließt sich seine Blüte,\n"
        "wodurch es keine Fotosynthese mehr\n"
        "betreiben kann. Geschieht dies, so fliegt\n"
        "es in wärmere Gefilde."),
    [SPECIES_JUMPLUFF] = COMPOUND_STRING(
        "Man hüte sich vor den Baumwollsamen\n"
        "dieses Pokémon. Werden diese nämlich\n"
        "versehentlich eingeatmet, lösen sie\n"
        "Husten und Juckreiz aus."),
    [SPECIES_AIPOM] = COMPOUND_STRING(
        "Griffel lebt hoch oben in Baumwipfeln, wo\n"
        "es seinen Schweif geschickt einsetzt.\n"
        "Dieser ist viel beweglicher als seine\n"
        "Hände."),
    [SPECIES_AMBIPOM] = COMPOUND_STRING(
        "Sein Schweif hat sich in zwei gespalten.\n"
        "Es kann so geschickt mit diesen\n"
        "Schweifen umgehen, dass es seine Hände\n"
        "nur noch selten gebraucht."),
    [SPECIES_SUNKERN] = COMPOUND_STRING(
        "Es ist sehr schwach und kann sich nur\n"
        "gegen Feinde verteidigen, indem es\n"
        "verzweifelt seine Blätter schüttelt."),
    [SPECIES_SUNFLORA] = COMPOUND_STRING(
        "Tagsüber richtet es sich stets auf die\n"
        "Sonne aus, um ihr Licht aufzufangen und in\n"
        "Energie umzuwandeln."),
    [SPECIES_YANMA] = COMPOUND_STRING(
        "Es kann in alle Richtungen sehen, ohne\n"
        "seine großen Augen zu bewegen. So nimmt\n"
        "es Feinde und Beute auf Anhieb wahr."),
    [SPECIES_YANMEGA] = COMPOUND_STRING(
        "Die Kraft seines Kiefers ist unglaublich.\n"
        "Es kann Gegner zerbeißen, während es mit\n"
        "hoher Geschwindigkeit an ihnen\n"
        "vorbeifliegt."),
    [SPECIES_WOOPER] = COMPOUND_STRING(
        "Bewegt es sich an Land, bedeckt es seinen\n"
        "gesamten Körper mit einem schleimigen\n"
        "Giftfilm."),
    [SPECIES_QUAGSIRE] = COMPOUND_STRING(
        "Dieses unbekümmerte Pokémon stößt beim\n"
        "Schwimmen oft mit dem Kopf gegen Felsen\n"
        "im Flussbett oder gegen Schiffsrümpfe."),
    [SPECIES_WOOPER_PALDEA] = COMPOUND_STRING(
        "Nach einem verlorenen Revierkampf lebte\n"
        "es an Land und bildete eine giftige\n"
        "Schutzschicht."),
    [SPECIES_CLODSIRE] = COMPOUND_STRING(
        "Es lebt auf dem Grund von Teichen und\n"
        "Sümpfen. Man kann beobachten, wie es\n"
        "Felino auf seinem Rücken von einem Ufer\n"
        "zum anderen befördert."),
    [SPECIES_MURKROW] = COMPOUND_STRING(
        "Entdeckt man ein Kramurx und folgt ihm\n"
        "leichtsinnig, lockt es einen auf Bergpfade\n"
        "und bringt einen dazu, sich zu verlaufen."),
    [SPECIES_HONCHKROW] = COMPOUND_STRING(
        "Dieses nachtaktive Pokémon kann mit\n"
        "einem einzigen Ruf über 100 seiner\n"
        "untergebenen Kramurx versammeln."),
    [SPECIES_MISDREAVUS] = COMPOUND_STRING(
        "Es zieht Leute gerne von hinten an den\n"
        "Haaren oder beißt sich plötzlich in ihren\n"
        "Schopf fest, um sich an der verdutzten\n"
        "Reaktion zu erfreuen."),
    [SPECIES_MISMAGIUS] = COMPOUND_STRING(
        "Sein bizarrer, bannfluchartiger Ruf quält\n"
        "seine Gegner. Es verschwindet so\n"
        "plötzlich, wie es auftaucht."),
    [SPECIES_WYNAUT] = COMPOUND_STRING(
        "Diese Pokémon rempeln sich gegenseitig\n"
        "an, um dadurch ihre Ausdauer zu\n"
        "trainieren. Sie fressen liebend gerne süße\n"
        "Früchte."),
    [SPECIES_WOBBUFFET] = COMPOUND_STRING(
        "Da es um jeden Preis versucht, seinen\n"
        "schwarzen Schweif versteckt zu halten,\n"
        "vermutet man, dass in diesem ein\n"
        "Geheimnis verborgen liege."),
    [SPECIES_GIRAFARIG] = COMPOUND_STRING(
        "An seinem Schweif befindet sich ein\n"
        "kleiner Kopf. Dieser beißt instinktiv zu,\n"
        "wenn sich dem Pokémon ein Feind von\n"
        "hinten nähert."),
    [SPECIES_FARIGIRAF] = COMPOUND_STRING(
        "Während es seinen langen Hals\n"
        "umherschwingt und damit Stöße austeilt,\n"
        "wird sein Hauptkopf vom harten\n"
        "Schweifkopf geschützt."),
    [SPECIES_PINECO] = COMPOUND_STRING(
        "Mit der klebrigen Flüssigkeit, die es über\n"
        "den Mund ausspeit, befestigt es\n"
        "Baumrinde an seinem Körper. An der Luft\n"
        "erhärtet dieser Klebstoff."),
    [SPECIES_FORRETRESS] = COMPOUND_STRING(
        "Sein gesamter Körper steckt in einer\n"
        "stahlharten Schale. Ihr Inneres bleibt ein\n"
        "Geheimnis."),
    [SPECIES_DUNSPARCE] = COMPOUND_STRING(
        "Wird es entdeckt, gräbt es sich mit\n"
        "seinem Schwanz ins Erdreich, um zu\n"
        "fliehen. Setzt es seine Flügel ein, kann es\n"
        "ein bisschen schweben."),
    [SPECIES_DUDUNSPARCE_TWO_SEGMENT] = COMPOUND_STRING(
        "Es vertreibt Feinde aus seinem Nest,\n"
        "indem es große Mengen Luft in seine lange,\n"
        "schmale Lunge saugt und eine mächtige\n"
        "Druckwelle ausstößt."),
    [SPECIES_DUDUNSPARCE_THREE_SEGMENT] = COMPOUND_STRING(
        "Eine Studie zeigte, dass die Zahl der\n"
        "Körpersegmente von den Genen abhängt."),
    [SPECIES_GLIGAR] = COMPOUND_STRING(
        "Es fliegt gleitend heran und erschreckt\n"
        "seine Opfer, indem es sich an ihr Gesicht\n"
        "klammert. Dann greift es sie mit seinem\n"
        "Giftstachel an."),
    [SPECIES_GLISCOR] = COMPOUND_STRING(
        "Skorgro fliegt lautlos durch die Luft.\n"
        "Beute fängt es mit seinem langen\n"
        "Schwanz, ehe es mit seinen Fangzähnen\n"
        "ihre Schwachstelle attackiert."),
    [SPECIES_SNUBBULL] = COMPOUND_STRING(
        "Snubbulls Knurren jagt Gegnern Angst ein.\n"
        "Normalerweise geht es die Dinge gemütlich\n"
        "an und schläft den halben Tag."),
    [SPECIES_GRANBULL] = COMPOUND_STRING(
        "Wenn es sein großes Maul öffnet und seine\n"
        "dicken Fangzähne zeigt, nimmt fast jedes\n"
        "Pokémon Reißaus."),
    [SPECIES_QWILFISH] = COMPOUND_STRING(
        "Angelveteranen zufolge sollte man\n"
        "Baldorfish unmittelbar nach Abschuss\n"
        "seiner Giftstacheln versuchen zu fangen,\n"
        "weil es dann wehrlos ist."),
    [SPECIES_QWILFISH_HISUI] = COMPOUND_STRING(
        "Eine Form aus alter Zeit. Fischer hassen\n"
        "es, weil es überall Gift aus seinen\n"
        "Stacheln versprüht."),
    [SPECIES_OVERQWIL] = COMPOUND_STRING(
        "Es ist ungestüm und brutal. Die Spitzen\n"
        "seiner Giftstacheln sind gezackt, wodurch\n"
        "sie sich nach einem Stich nur schwer\n"
        "entfernen lassen."),
    [SPECIES_SHUCKLE] = COMPOUND_STRING(
        "In seiner Schale lagert es Beeren, welche\n"
        "sich im Laufe der Zeit mit körpereigenen\n"
        "Flüssigkeiten mischen und so einen\n"
        "leckeren Saft ergeben."),
    [SPECIES_HERACROSS] = COMPOUND_STRING(
        "Dieser Kraftprotz rammt sein Horn, auf\n"
        "das er sehr stolz ist, unter den Rumpf\n"
        "seines Gegners und schleudert ihn in\n"
        "einem Ruck hinfort."),
    [SPECIES_HERACROSS_MEGA] = COMPOUND_STRING(
        "Gewaltige Energie stärkt es. Endet die\n"
        "Mega-Entwicklung, plagt es schlimmer\n"
        "Muskelkater."),
    [SPECIES_SNEASEL] = COMPOUND_STRING(
        "Diese raffinierten Pokémon arbeiten\n"
        "bisweilen zu zweit, um Nester\n"
        "auszurauben. Während eines die Eltern\n"
        "weglockt, holt sich das andere die Eier."),
    [SPECIES_WEAVILE] = COMPOUND_STRING(
        "Sie sind immer zu viert oder fünft\n"
        "unterwegs. Bei der Jagd arbeiten sie\n"
        "zusammen, indem sie Zeichen in Felsen und\n"
        "Bäume ritzen."),
    [SPECIES_SNEASEL_HISUI] = COMPOUND_STRING(
        "Mit gebogenen Krallen klettert es an\n"
        "Klippen. Aus den Krallen tropft ein\n"
        "Nervengift."),
    [SPECIES_SNEASLER] = COMPOUND_STRING(
        "Mit seinem Gift und seiner Kraft ist es im\n"
        "eisigen Hochland unbesiegbar. Es lebt\n"
        "lieber allein."),
    [SPECIES_TEDDIURSA] = COMPOUND_STRING(
        "Seine Pranken sind durchtränkt von Honig.\n"
        "Ist es besorgt, schleckt es sie ab und\n"
        "strahlt im Nu wieder über das ganze\n"
        "Gesicht."),
    [SPECIES_URSARING] = COMPOUND_STRING(
        "Dieser geschickte Kletterer erklimmt\n"
        "Bäume, um in deren Kronen nach Beeren zu\n"
        "suchen. Trifft er dort auf ein Rasaff,\n"
        "entbrennt sogleich ein Streit."),
    [SPECIES_URSALUNA] = COMPOUND_STRING(
        "Dieses besondere Ursaluna schützt seinen\n"
        "Körper mit Schlamm, der mit der Zeit\n"
        "stahlhart wurde. Sein linkes Auge kann\n"
        "selbst im Dunkeln sehen."),
    [SPECIES_URSALUNA_BLOODMOON] = COMPOUND_STRING(
        "Es kam über das Meer in ein neues Land.\n"
        "Das Überleben dort gab ihm ein besonderes\n"
        "Aussehen."),
    [SPECIES_SLUGMA] = COMPOUND_STRING(
        "Vor Urzeiten, als die Vulkane noch aktiver\n"
        "waren, soll es viel mehr Schneckmag\n"
        "gegeben haben als heutzutage."),
    [SPECIES_MAGCARGO] = COMPOUND_STRING(
        "Überlieferungen zufolge steht ein\n"
        "Vulkanausbruch kurz bevor, wenn plötzlich\n"
        "vermehrt wilde Magcargo auftauchen."),
    [SPECIES_SWINUB] = COMPOUND_STRING(
        "Auf Nahrungssuche wühlt es sich mit der\n"
        "Nase durch das Erdreich. Manchmal stößt\n"
        "es dabei auf heiße Quellen."),
    [SPECIES_PILOSWINE] = COMPOUND_STRING(
        "Da sein langes Fell ihm die Sicht verdeckt,\n"
        "prescht es einfach unablässig immer\n"
        "wieder nach vorne."),
    [SPECIES_MAMOSWINE] = COMPOUND_STRING(
        "Ein gefrorenes Exemplar wurde aus 10 000\n"
        "Jahre altem Erdreich ausgegraben. Dass es\n"
        "obendrein erwachte, erregte viel\n"
        "Aufsehen."),
    [SPECIES_CORSOLA] = COMPOUND_STRING(
        "Viele Corasonn nennen die sauberen Meere\n"
        "in südlichen Gefilden ihr Zuhause. In\n"
        "verschmutzten Gewässern können sie\n"
        "nicht leben."),
    [SPECIES_CORSOLA_GALAR] = COMPOUND_STRING(
        "Ein Klimawandel löschte diese alte Form\n"
        "aus. Mit seinen Ästen saugt es anderen\n"
        "Lebenskraft ab."),
    [SPECIES_CURSOLA] = COMPOUND_STRING(
        "Vor dem geisterhaften Ektoplasma, das\n"
        "seine Seele umhüllt, ist Vorsicht geboten.\n"
        "Berührt man es, erstarrt man wie zu Stein."),
    [SPECIES_REMORAID] = COMPOUND_STRING(
        "Es heftet sich an Mantax, um von dessen\n"
        "Essensresten zu leben und sich so\n"
        "gleichzeitig auch vor Feinden zu\n"
        "schützen."),
    [SPECIES_OCTILLERY] = COMPOUND_STRING(
        "Dieses Pokémon nistet in Felsspalten und\n"
        "versprüht schwarze Tinte, um die Sicht\n"
        "seiner Gegner zu verdunkeln."),
    [SPECIES_DELIBIRD] = COMPOUND_STRING(
        "Das Futter, das es in seinen Schweif\n"
        "eingewickelt bei sich trägt, teilt es mit\n"
        "Menschen, die sich in den Bergen verlaufen\n"
        "haben."),
    [SPECIES_MANTYKE] = COMPOUND_STRING(
        "Ein zutrauliches Pokémon, das mit seinen\n"
        "beiden Antennen selbst die leichtesten\n"
        "Strömungen des Meeres wahrnimmt."),
    [SPECIES_MANTINE] = COMPOUND_STRING(
        "{FONT_NARROW}Dieses friedliche PKMN schwimmt anmutig durchs\n"
        "Meer. Wenn es beschleunigt, kann es auch kurz\n"
        "über den Wellen gleiten, wodurch es oft für ein\n"
        "Vogel-PKMN gehalten wird."),
    [SPECIES_SKARMORY] = COMPOUND_STRING(
        "Da es in dornigem Gestrüpp nistet,\n"
        "wachsen seine Jungen mit häufigen\n"
        "Verletzungen durch Dornen auf, was ihre\n"
        "Federn abhärtet."),
    [SPECIES_SKARMORY_MEGA] = COMPOUND_STRING(
        "Durch die Mega-Entwicklung sind seine\n"
        "Zangen teuflischer geworden und\n"
        "zerfetzen alles."),
    [SPECIES_HOUNDOUR] = COMPOUND_STRING(
        "Mit dem ominösen Heulen, das bei\n"
        "Morgengrauen über das Gebiet schallt,\n"
        "erheben diese Pokémon Anspruch auf ihr\n"
        "Territorium."),
    [SPECIES_HOUNDOOM] = COMPOUND_STRING(
        "Wenn es wütend ist, schießt es aus seinem\n"
        "Maul Flammen, die Giftstoffe enthalten.\n"
        "Eine durch sie verursachte Verbrennung\n"
        "wird ewig schmerzen."),
    [SPECIES_HOUNDOOM_MEGA] = COMPOUND_STRING(
        "Seine roten Krallen und die Schweifspitze\n"
        "schmelzen durch die enorme Hitze in\n"
        "seinem Körper."),
    [SPECIES_PHANPY] = COMPOUND_STRING(
        "Es ist viel stärker, als es aussieht. Wenn\n"
        "es seinen Rüssel umherschwingt und einen\n"
        "dabei am Arm erwischt, ist dieser\n"
        "wahrscheinlich gebrochen."),
    [SPECIES_DONPHAN] = COMPOUND_STRING(
        "Für gewöhnlich ist es von ruhigem Gemüt.\n"
        "Reizt man es jedoch, rollt es sich ein und\n"
        "donnert auf einen zu."),
    [SPECIES_STANTLER] = COMPOUND_STRING(
        "Vor langer Zeit, als es zahlreiche\n"
        "natürliche Feinde hatte, soll es stärker\n"
        "gewesen sein und sich aus eigener Kraft\n"
        "entwickelt haben."),
    [SPECIES_WYRDEER] = COMPOUND_STRING(
        "Die schwarzen Kugeln leuchten, wenn es\n"
        "unsichtbare Barrieren errichtet. Sein\n"
        "Bartfell wärmt im Winter."),
    [SPECIES_SMEARGLE] = COMPOUND_STRING(
        "Die Farbe des mysteriösen Sekrets, das\n"
        "aus ihrer Schweifspitze austritt, variiert\n"
        "je nach Farbeagle."),
    [SPECIES_MILTANK] = COMPOUND_STRING(
        "Es heißt, dass Kinder, die Miltanks Milch\n"
        "trinken, zu gesunden, starken\n"
        "Erwachsenen heranwachsen."),
    [SPECIES_RAIKOU] = COMPOUND_STRING(
        "Es wird erzählt, dass es mit Blitz und\n"
        "Donner vom Himmel kam. Aus der\n"
        "Regenwolke auf seinem Rücken kann es\n"
        "Blitze schleudern."),
    [SPECIES_ENTEI] = COMPOUND_STRING(
        "Es heißt, wenn Entei brüllt, breche\n"
        "irgendwo auf der Welt ein Vulkan aus."),
    [SPECIES_SUICUNE] = COMPOUND_STRING(
        "Es durchstreift die Welt, um\n"
        "verschmutztes Wasser zu reinigen, und\n"
        "zieht mit dem Nordwind wieder davon."),
    [SPECIES_LARVITAR] = COMPOUND_STRING(
        "Es ernährt sich von Erde. Nachdem es einen\n"
        "Berg verspeist hat, schläft es ein, um zu\n"
        "wachsen."),
    [SPECIES_PUPITAR] = COMPOUND_STRING(
        "Sein Körper ist hart wie Fels. Indem es\n"
        "komprimiertes Gas ausstößt, kann es wie\n"
        "eine Rakete in die Lüfte schießen."),
    [SPECIES_TYRANITAR] = COMPOUND_STRING(
        "Wenn Despotar tobt, zerstört es Berge und\n"
        "verschüttet Flüsse, sodass Landkarten\n"
        "neu gezeichnet werden müssen."),
    [SPECIES_TYRANITAR_MEGA] = COMPOUND_STRING(
        "Die gewaltige Kraft ließ seinen Rücken\n"
        "aufbrechen. Nur sein Zerstörungstrieb\n"
        "hält es in Bewegung."),
    [SPECIES_LUGIA] = COMPOUND_STRING(
        "Lugia schläft am Grund eines\n"
        "Tiefseegrabens. Es heißt, mit seinem\n"
        "Flügelschlag könne es einen Sturm\n"
        "auslösen, der 40 Tage andauert."),
    [SPECIES_HO_OH] = COMPOUND_STRING(
        "Es heißt, dass demjenigen, der dieses\n"
        "Pokémon mit seinen siebenfarbigen\n"
        "Schwingen erblickt, ewiges Glück\n"
        "beschieden sei."),
    [SPECIES_CELEBI] = COMPOUND_STRING(
        "Es ist in der Lage, durch die Zeit zu\n"
        "reisen, zeigt sich jedoch nur in\n"
        "Friedenszeiten."),
    [SPECIES_TREECKO] = COMPOUND_STRING(
        "Es kann selbst Wände blitzschnell\n"
        "emporklettern. Mit seinem Schwanz misst\n"
        "es die Luftfeuchtigkeit, um das Wetter\n"
        "des nächsten Tages vorherzusagen."),
    [SPECIES_GROVYLE] = COMPOUND_STRING(
        "Es verfügt über eine erstaunliche\n"
        "Sprungkraft und bewegt sich auf hohen\n"
        "Bäumen mit Leichtigkeit von Ast zu Ast\n"
        "fort."),
    [SPECIES_SCEPTILE] = COMPOUND_STRING(
        "Die Blätter an seinen Armen sind so scharf\n"
        "wie Schwerter. Es hüpft mühelos von Ast\n"
        "zu Ast und stürzt sich dann auf seine\n"
        "Feinde."),
    [SPECIES_SCEPTILE_MEGA] = COMPOUND_STRING(
        "Mit flinken Beinen ist es im Nu beim\n"
        "Gegner. Es feuert Teile seines Schweifs\n"
        "wie Raketen ab."),
    [SPECIES_TORCHIC] = COMPOUND_STRING(
        "Flemmli trägt einen Flammensack in\n"
        "seinem Bauch. Daher fühlt es sich so warm\n"
        "wie eine Wärmflasche an, wenn man es im\n"
        "Arm hält."),
    [SPECIES_COMBUSKEN] = COMPOUND_STRING(
        "Im Kampf lodert das Feuer in seinem\n"
        "Körper auf. Seine Tritte besitzen eine\n"
        "außergewöhnliche Zerstörungskraft."),
    [SPECIES_BLAZIKEN] = COMPOUND_STRING(
        "Es kann über 30-stöckige Häuser springen.\n"
        "Seine feurigen Schläge lassen seine\n"
        "Gegner in Flammen aufgehen."),
    [SPECIES_BLAZIKEN_MEGA] = COMPOUND_STRING(
        "Bei seinen wilden Tritten können seine\n"
        "Beine durch die Reibung der Luft zu\n"
        "brennen beginnen."),
    [SPECIES_MUDKIP] = COMPOUND_STRING(
        "Wenn es seine große Schwanzflosse\n"
        "einsetzt, kann es im Wasser schnell\n"
        "beschleunigen. Es ist überraschend stark\n"
        "für seine geringe Größe."),
    [SPECIES_MARSHTOMP] = COMPOUND_STRING(
        "Auf instabilem, schlammigem Untergrund\n"
        "kann es sein wahres Potenzial entfalten.\n"
        "Feststeckende Gegner überwältigt es im\n"
        "Handumdrehen."),
    [SPECIES_SWAMPERT] = COMPOUND_STRING(
        "Seine Arme sind steinhart. Mit nur einem\n"
        "Schlag kann es Gegner zu Boden strecken.\n"
        "Es baut sein Nest an pittoresken\n"
        "Stränden."),
    [SPECIES_SWAMPERT_MEGA] = COMPOUND_STRING(
        "Durch die Mega-Entwicklung ist es\n"
        "stärker geworden und nutzt seine Kraft\n"
        "an Land wie im Wasser."),
    [SPECIES_POOCHYENA] = COMPOUND_STRING(
        "Es jagt Beute im Rudel nach. Ist diese\n"
        "erschöpft, bringt es sie zur Strecke.\n"
        "Stößt Fiffyen jedoch auf Widerstand,\n"
        "ergreift es auch mal die Flucht."),
    [SPECIES_MIGHTYENA] = COMPOUND_STRING(
        "Sobald es Beute in großer Entfernung\n"
        "wittert, setzt sich das gesamte Rudel auf\n"
        "Befehl des Anführers hin sofort in\n"
        "Bewegung."),
    [SPECIES_ZIGZAGOON] = COMPOUND_STRING(
        "Es läuft im Zickzack und ist gut darin, im\n"
        "Gras oder unter der Erde verborgene\n"
        "Schätze zu finden."),
    [SPECIES_LINOONE] = COMPOUND_STRING(
        "Es stürzt sich mit 100 km/h auf seine\n"
        "Beute. Da es nur geradeaus laufen kann,\n"
        "scheitern seine Jagdversuche dennoch\n"
        "häufig."),
    [SPECIES_ZIGZAGOON_GALAR] = COMPOUND_STRING(
        "Es ist rastlos und läuft im Zickzack. Es\n"
        "rempelt andere absichtlich an, um Streit\n"
        "anzufangen."),
    [SPECIES_LINOONE_GALAR] = COMPOUND_STRING(
        "Es fordert selbst stärkere Gegner heraus.\n"
        "Mit seiner langen Zunge reizt es sie und\n"
        "rammt sie dann."),
    [SPECIES_OBSTAGOON] = COMPOUND_STRING(
        "Durch das Austragen unzähliger Kämpfe\n"
        "hat es sich entwickelt. Formt es mit den\n"
        "Armen ein “X“ und stößt einen Schrei aus,\n"
        "verschreckt das jeden."),
    [SPECIES_WURMPLE] = COMPOUND_STRING(
        "Waumpel spuckt weiße Seide aus seinem\n"
        "Mund, die an der Luft klebrig wird, und\n"
        "macht so seine Gegner bewegungsunfähig."),
    [SPECIES_SILCOON] = COMPOUND_STRING(
        "Es trinkt Tau, der sich in seinen Fäden\n"
        "verfängt, und wartet auf seine\n"
        "Entwicklung. Der harte Kokon schützt es\n"
        "vor Angriffen."),
    [SPECIES_BEAUTIFLY] = COMPOUND_STRING(
        "Stehen die Blumenbeete in voller Blüte,\n"
        "fliegt es umher, um Pollen zu sammeln.\n"
        "Sein Aussehen täuscht, denn es ist\n"
        "äußerst aggressiv."),
    [SPECIES_CASCOON] = COMPOUND_STRING(
        "Geschützt durch seinen stabilen Kokon\n"
        "übersteht es die Angriffe seiner Gegner.\n"
        "Es vergisst niemals deren Aussehen."),
    [SPECIES_DUSTOX] = COMPOUND_STRING(
        "Dieses Pokémon wird des Nachts von\n"
        "Lagerfeuern angezogen. Da es giftigen\n"
        "Puder verstreut, ist es nur schwer aus\n"
        "Siedlungen zu verscheuchen."),
    [SPECIES_LOTAD] = COMPOUND_STRING(
        "Loturzel versammeln sich in Scharen auf\n"
        "Teichen mit guter Wasserqualität. Dabei\n"
        "kommt es vor, dass ihre Blätter die ganze\n"
        "Oberfläche bedecken."),
    [SPECIES_LOMBRE] = COMPOUND_STRING(
        "Es bevorzugt Ufer, an denen es viel Futter\n"
        "findet. Um sich nicht mit Vogel-Pokémon\n"
        "darum streiten zu müssen, wurde es\n"
        "nachtaktiv."),
    [SPECIES_LUDICOLO] = COMPOUND_STRING(
        "Tanzt es zu fröhlichen Rhythmen, steigt\n"
        "seine Stimmung und jegliche Angst vor\n"
        "seinen Feinden verfliegt."),
    [SPECIES_SEEDOT] = COMPOUND_STRING(
        "Es hängt von Ästen herab und lebt dort,\n"
        "indem es ihnen Feuchtigkeit entzieht. An\n"
        "großen, jungen Bäumen finden sich\n"
        "reihenweise Samurzel."),
    [SPECIES_NUZLEAF] = COMPOUND_STRING(
        "In seiner spitzen Nase konzentrieren sich\n"
        "viele Sinnesrezeptoren, mit denen es\n"
        "seine Umgebung wahrnimmt, doch sie ist\n"
        "auch sein Schwachpunkt."),
    [SPECIES_SHIFTRY] = COMPOUND_STRING(
        "Laut einer Legende war es ein\n"
        "Vogel-Pokémon, das als göttliche Strafe\n"
        "für seine Missetaten seine Flügel und\n"
        "seinen Schnabel einbüßen musste."),
    [SPECIES_TAILLOW] = COMPOUND_STRING(
        "Dieses mutige Pokémon schreckt auch vor\n"
        "starken Gegnern nicht zurück. Auf der\n"
        "Suche nach warmem Klima fliegt es stets\n"
        "an neue Orte."),
    [SPECIES_SWELLOW] = COMPOUND_STRING(
        "Auf der Suche nach Beute kreist dieses\n"
        "Pokémon am Himmel. Wird es fündig, setzt\n"
        "es zum Sturzflug an und schnappt sie sich."),
    [SPECIES_WINGULL] = COMPOUND_STRING(
        "Es nutzt den Seewind, um wie ein\n"
        "Segelflugzeug durch die Lüfte zu gleiten.\n"
        "Im Winter versteckt es Nahrung bei\n"
        "seinem Nest."),
    [SPECIES_PELIPPER] = COMPOUND_STRING(
        "Es trägt seine Jungen zum Schutz vor\n"
        "Feinden im Schnabel. Bei Windstille treibt\n"
        "es auf den Wellen, um sich auszuruhen."),
    [SPECIES_RALTS] = COMPOUND_STRING(
        "Wenn es mit seinen roten Hörnern\n"
        "freundliche Gefühle von Menschen oder\n"
        "Pokémon erfasst, erwärmt sich sein\n"
        "ganzer Körper ein bisschen."),
    [SPECIES_KIRLIA] = COMPOUND_STRING(
        "Die fröhliche Stimmung seines Trainers\n"
        "ist die Quelle seiner Psycho-Kräfte. Wenn\n"
        "es glücklich ist, dreht es sich und tanzt."),
    [SPECIES_GARDEVOIR] = COMPOUND_STRING(
        "Es kann die Zukunft vorhersagen.\n"
        "Beschützt es seinen Trainer, erreicht\n"
        "seine Kraft ihren Höhepunkt."),
    [SPECIES_GARDEVOIR_MEGA] = COMPOUND_STRING(
        "Öffnet es sein Herz, nutzt es enorme\n"
        "Psychokräfte. Die rote Platte auf der\n"
        "Brust ist sein Herz."),
    [SPECIES_GALLADE] = COMPOUND_STRING(
        "Im Kampf setzt es die ausfahrbaren\n"
        "Schwerter an seinen Ellbogen ein. Es ist\n"
        "nicht nur ein Meister der Schwertkunst,\n"
        "sondern auch überaus höflich."),
    [SPECIES_GALLADE_MEGA] = COMPOUND_STRING(
        "Es wirkt wie ein Ritter. Mit Psychokraft\n"
        "formt es beide Arme zu Klingen und kämpft\n"
        "mit zwei Schwertern."),
    [SPECIES_SURSKIT] = COMPOUND_STRING(
        "Aus dem Fortsatz an seinem Kopf sondert\n"
        "es eine süß duftende, sirupartige\n"
        "Flüssigkeit ab. Es lebt in Tümpeln, die\n"
        "reich an Wasserpflanzen sind."),
    [SPECIES_MASQUERAIN] = COMPOUND_STRING(
        "Die Fühler haben ein unverkennbares\n"
        "Muster, das Augen ähnelt. Bei Regen\n"
        "werden sie schwer und es kann nicht\n"
        "fliegen."),
    [SPECIES_SHROOMISH] = COMPOUND_STRING(
        "Bei Gefahr schützt es sich, indem es\n"
        "giftige Sporen aus seiner Kopfspitze\n"
        "freisetzt."),
    [SPECIES_BRELOOM] = COMPOUND_STRING(
        "Die Samen an seiner Rute bestehen aus\n"
        "giftigen Sporen. Es besiegt Gegner mit\n"
        "schnellen, nahezu unsichtbaren Schlägen."),
    [SPECIES_SLAKOTH] = COMPOUND_STRING(
        "Schon der bloße Anblick von Bummelz führt\n"
        "dazu, dass man ebenfalls von Trägheit\n"
        "überwältigt wird."),
    [SPECIES_VIGOROTH] = COMPOUND_STRING(
        "Es hat immer Hunger, da es ständig\n"
        "randaliert. Auch während des Essens kann\n"
        "es nicht still sitzen."),
    [SPECIES_SLAKING] = COMPOUND_STRING(
        "Es verbringt sein Leben im Liegen und\n"
        "dreht sich nur dann mal um, wenn es in\n"
        "seinem Umfeld kein Gras mehr gibt, das es\n"
        "essen könnte."),
    [SPECIES_NINCADA] = COMPOUND_STRING(
        "Es wächst unter der Erde heran und\n"
        "erkundet die Umgebung mit seinen Fühlern,\n"
        "da es auf beiden Augen so gut wie blind\n"
        "ist."),
    [SPECIES_NINJASK] = COMPOUND_STRING(
        "Es bewegt sich so schnell, dass es für das\n"
        "bloße Auge mitunter unsichtbar wird. Mit\n"
        "Artgenossen schart es sich um Baumharz."),
    [SPECIES_SHEDINJA] = COMPOUND_STRING(
        "Ein abgeworfener Käferpanzer, der zum\n"
        "Leben erwachte. Schaut man in den Spalt\n"
        "an seinem Rücken, saugt es einem die\n"
        "Seele aus."),
    [SPECIES_WHISMUR] = COMPOUND_STRING(
        "Normalerweise klingen seine Rufe wie\n"
        "Gemurmel. Hat es jedoch Angst, erreicht\n"
        "es den gleichen Geräuschpegel wie ein\n"
        "Düsenflugzeug."),
    [SPECIES_LOUDRED] = COMPOUND_STRING(
        "Die Schockwellen, die sein Gebrüll\n"
        "verursacht, können einen LKW umkippen. Es\n"
        "erhöht seine Stärke, indem es mit den\n"
        "Füßen aufstampft."),
    [SPECIES_EXPLOUD] = COMPOUND_STRING(
        "Sein Heulen hört man noch in 10 km\n"
        "Entfernung. Durch die Löcher an seinem\n"
        "Körper stößt es allerlei Geräusche aus."),
    [SPECIES_MAKUHITA] = COMPOUND_STRING(
        "Indem es immer wieder große Bäume\n"
        "rammt, erhält es einen zähen Körper und\n"
        "einen stahlharten Willen."),
    [SPECIES_HARIYAMA] = COMPOUND_STRING(
        "Es stampft auf den Boden, um Kraft zu\n"
        "sammeln. Mit einem Schlag seiner\n"
        "Handfläche kann es einen 10 t schweren\n"
        "LKW durch die Luft wirbeln."),
    [SPECIES_NOSEPASS] = COMPOUND_STRING(
        "Es schützt sich bei Gefahr durch\n"
        "Gegenstände aus Eisen, die es mit\n"
        "erhöhtem Magnetismus an sich zieht."),
    [SPECIES_PROBOPASS] = COMPOUND_STRING(
        "Es strahlt eine starke magnetische Kraft\n"
        "aus, weshalb Elektrogeräte in seiner Nähe\n"
        "unbrauchbar werden."),
    [SPECIES_SKITTY] = COMPOUND_STRING(
        "Es kann nicht anders, als Dinge zu jagen,\n"
        "die sich bewegen. So dreht es sich auf der\n"
        "Jagd nach seinem eigenen Schweif\n"
        "zuweilen im Kreis."),
    [SPECIES_DELCATTY] = COMPOUND_STRING(
        "Wegen seines schönen Fells ist es bei\n"
        "vielen Trainern sehr beliebt. Es hat keine\n"
        "feste Bleibe."),
    [SPECIES_SABLEYE] = COMPOUND_STRING(
        "Es versteckt sich in der Dunkelheit von\n"
        "Höhlen. Durch den Verzehr von Edelsteinen\n"
        "sind seine Augen zu Edelsteinen geworden."),
    [SPECIES_SABLEYE_MEGA] = COMPOUND_STRING(
        "Von Mega-Energie durchströmt, wächst\n"
        "der Edelstein auf seiner Brust, reißt die\n"
        "Haut auf und fällt ab."),
    [SPECIES_MAWILE] = COMPOUND_STRING(
        "Der riesige Kiefer auf seinem Kopf\n"
        "entstand aus Hörnern und ist stark genug,\n"
        "um selbst Stahlgerüste zu zermalmen."),
    [SPECIES_MAWILE_MEGA] = COMPOUND_STRING(
        "Seine zwei Kiefer toben, als hätten sie\n"
        "einen eigenen Willen. Ein Biss zermahlt\n"
        "Felsen zu Staub."),
    [SPECIES_ARON] = COMPOUND_STRING(
        "Den Stahlpanzer, der seinen Körper\n"
        "bedeckt, wirft es bei der Entwicklung ab.\n"
        "Danach bildet sich ein neuer Panzer."),
    [SPECIES_LAIRON] = COMPOUND_STRING(
        "Diese Pokémon sind verrückt nach\n"
        "Eisenerz. Bei Revierkämpfen lassen sie\n"
        "ihre stählernen Körper\n"
        "gegeneinanderprallen."),
    [SPECIES_AGGRON] = COMPOUND_STRING(
        "Es beansprucht einen ganzen Berg als\n"
        "Revier. Stolloss, die mit Narben übersät\n"
        "sind, haben viel gekämpft und sollten\n"
        "nicht unterschätzt werden."),
    [SPECIES_AGGRON_MEGA] = COMPOUND_STRING(
        "Mit seinen furchterregenden Hörnern\n"
        "macht es selbst einen Panzer zu Schrott."),
    [SPECIES_MEDITITE] = COMPOUND_STRING(
        "Es schärft seinen Geist durch Meditation.\n"
        "Man sagt, es nehme jeden Tag nur eine\n"
        "Beere zu sich."),
    [SPECIES_MEDICHAM] = COMPOUND_STRING(
        "Mit Yogaübungen hat es seine\n"
        "Psycho-Kräfte geschärft und ahnt so die\n"
        "Attacken seiner Gegner voraus."),
    [SPECIES_MEDICHAM_MEGA] = COMPOUND_STRING(
        "Mit seiner Willenskraft erzeugt es\n"
        "zusätzliche Arme. Je besser sein Geist\n"
        "trainiert ist, desto echter wirken sie."),
    [SPECIES_ELECTRIKE] = COMPOUND_STRING(
        "In seinem Fell speichert es statische\n"
        "Elektrizität für spätere Entladungen.\n"
        "Nähert sich ein Sturm, sprühen Funken von\n"
        "seinem ganzen Körper."),
    [SPECIES_MANECTRIC] = COMPOUND_STRING(
        "Es entlädt Elektrizität aus seiner Mähne.\n"
        "Über seinem Kopf erschafft es\n"
        "Gewitterwolken, aus denen es Blitze auf\n"
        "Gegner regnen lässt."),
    [SPECIES_MANECTRIC_MEGA] = COMPOUND_STRING(
        "Zu viel Strom hat sich in seinem Körper\n"
        "gestaut und reizt es. Es ist so schnell wie\n"
        "ein Blitz."),
    [SPECIES_PLUSLE] = COMPOUND_STRING(
        "Es saugt Elektrizität aus Strommasten.\n"
        "Erzeugt es mit dem im Körper\n"
        "gespeicherten Strom einen Kurzschluss,\n"
        "erklingt ein Geräusch."),
    [SPECIES_MINUN] = COMPOUND_STRING(
        "Da es Wasser verabscheut, versteckt es\n"
        "sich bei Regen unter Dachvorsprüngen. Es\n"
        "setzt Pompons aus Funken zum Anfeuern\n"
        "ein."),
    [SPECIES_VOLBEAT] = COMPOUND_STRING(
        "Volbeat kommuniziert mit seinen\n"
        "Artgenossen, indem es mit dem Licht an\n"
        "seinem Hinterteil blinkt. Es liebt den\n"
        "süßen Duft von Illumise."),
    [SPECIES_ILLUMISE] = COMPOUND_STRING(
        "Es veranlasst Volbeat dazu, Zeichen in den\n"
        "Nachthimmel zu malen. Manche Forscher\n"
        "untersuchen die Bedeutung dieser Muster."),
    [SPECIES_BUDEW] = COMPOUND_STRING(
        "Bei Sonnenlicht öffnet es seine Knospe\n"
        "und gibt Pollen ab. Es lebt in der Nähe von\n"
        "sauberem Wasser."),
    [SPECIES_ROSELIA] = COMPOUND_STRING(
        "Seine Hände scheiden beim Angriff jeweils\n"
        "ein anderes Gift aus. Je stärker Roselia\n"
        "duftet, desto gesünder ist es."),
    [SPECIES_ROSERADE] = COMPOUND_STRING(
        "Es lockt seine Beute mit süßem Duft an\n"
        "und erledigt sie dann, indem es sie mit den\n"
        "dornigen Giftranken an seinen Armen\n"
        "peitscht und würgt."),
    [SPECIES_GULPIN] = COMPOUND_STRING(
        "Sein Herz und Hirn sind winzig, während\n"
        "der Magen den Großteil seines Körpers\n"
        "einnimmt. Sein Magensaft ist in der Lage,\n"
        "alles zu verdauen."),
    [SPECIES_SWALOT] = COMPOUND_STRING(
        "Es kann einen ganzen Reifen auf einmal\n"
        "verschlingen. Seine Poren sondern eine\n"
        "äußerst giftige Flüssigkeit ab."),
    [SPECIES_CARVANHA] = COMPOUND_STRING(
        "Sie leben in großen Flüssen, die durch\n"
        "Dschungel fließen. Wenn sich Beute in ihr\n"
        "Revier verirrt, wird sie von Kanivanha im\n"
        "Schwarm angegriffen."),
    [SPECIES_SHARPEDO] = COMPOUND_STRING(
        "Dieser Rowdy der Ozeane schwimmt mit\n"
        "einer Geschwindigkeit von bis zu 120\n"
        "km/h, indem er Meerwasser aus seinem\n"
        "Hinterteil ausstößt."),
    [SPECIES_SHARPEDO_MEGA] = COMPOUND_STRING(
        "Die gelben Muster sind alte Narben.\n"
        "Mega-Energie fließt hindurch und bereitet\n"
        "ihm starke Schmerzen."),
    [SPECIES_WAILMER] = COMPOUND_STRING(
        "An Sonnentagen begegnet man diesen\n"
        "Pokémon an Stränden, wo sie wie Bälle\n"
        "herumhüpfen und spielen. Sie spritzen\n"
        "Wasser aus den Nasenlöchern."),
    [SPECIES_WAILORD] = COMPOUND_STRING(
        "Es ist das größte aller Pokémon und kann\n"
        "mit nur einem Atemzug in eine Tiefe von\n"
        "bis zu 3 000 m abtauchen."),
    [SPECIES_NUMEL] = COMPOUND_STRING(
        "Das heiße Magma in seinem Höcker dient\n"
        "ihm als Energiereserve und verleiht ihm\n"
        "enorme Stärke."),
    [SPECIES_CAMERUPT] = COMPOUND_STRING(
        "Alle zehn Jahre kommt es zu einer großen\n"
        "Eruption der Vulkanhöcker auf seinem\n"
        "Rücken. Sie brechen auch aus, wenn es sehr\n"
        "wütend ist."),
    [SPECIES_CAMERUPT_MEGA] = COMPOUND_STRING(
        "Seine Höcker sind zu einem aktiven Vulkan\n"
        "verschmolzen. Es hasst Wasser und ist\n"
        "äußerst reizbar."),
    [SPECIES_TORKOAL] = COMPOUND_STRING(
        "Kohle ist die Quelle seiner Energie. Es lebt\n"
        "daher meist in Bergen, die ein großes\n"
        "Kohlevorkommen aufweisen."),
    [SPECIES_SPOINK] = COMPOUND_STRING(
        "Es nutzt seinen Schweif als Sprungfeder,\n"
        "um sein Herz am Pumpen zu halten. Hört es\n"
        "auf zu springen, stirbt es."),
    [SPECIES_GRUMPIG] = COMPOUND_STRING(
        "Mit schwarzen Perlen verstärkt es seine\n"
        "Psycho-Kräfte. Es kontrolliert seine\n"
        "Gegner mit seltsamen Tanzschritten."),
    [SPECIES_SPINDA] = COMPOUND_STRING(
        "Jedes Pandir hat ein einzigartiges\n"
        "Fleckenmuster. Sein taumelnder Gang\n"
        "senkt die gegnerische Zielsicherheit."),
    [SPECIES_TRAPINCH] = COMPOUND_STRING(
        "Es gräbt im Sand und zermalmt dabei mit\n"
        "seinem großen Kiefer störende Felsen.\n"
        "Sein Bau hat die Form eines Trichters."),
    [SPECIES_VIBRAVA] = COMPOUND_STRING(
        "Durch gewaltiges Schlagen seiner Flügel\n"
        "entstehen Ultraschallwellen. Ohnmächtig\n"
        "gewordene Beute löst es mittels Säure\n"
        "auf."),
    [SPECIES_FLYGON] = COMPOUND_STRING(
        "Mit den Flügeln erzeugt es Töne, die wie\n"
        "Gesang klingen. Wer so in seinen Bann\n"
        "gerät, wird von einem Sandsturm umgeben\n"
        "und zu seiner Beute."),
    [SPECIES_CACNEA] = COMPOUND_STRING(
        "Dieses Pokémon lebt an trockenen Orten\n"
        "mit wenig Niederschlag. Seine gelbe Blume\n"
        "blüht ein Mal im Jahr."),
    [SPECIES_CACTURNE] = COMPOUND_STRING(
        "Es lebt in der Wüste. Nachts wird es aktiv\n"
        "und jagt nach Beute, die von der Hitze, die\n"
        "tagsüber herrscht, erschöpft ist."),
    [SPECIES_SWABLU] = COMPOUND_STRING(
        "Aus irgendeinem Grund setzt es sich gerne\n"
        "auf den Kopf von Menschen und tut so, als\n"
        "sei es ein Hut."),
    [SPECIES_ALTARIA] = COMPOUND_STRING(
        "Es schwebt gemächlich durch den Himmel.\n"
        "Sein wunderschönes Summen gibt einem\n"
        "das Gefühl zu träumen."),
    [SPECIES_ALTARIA_MEGA] = COMPOUND_STRING(
        "Es singt noch schöner als zuvor. Seine\n"
        "größeren Federn schützen es und\n"
        "schimmern in allen Farben."),
    [SPECIES_ZANGOOSE] = COMPOUND_STRING(
        "Wenn es Vipitis begegnet, sträubt sich\n"
        "sein Fell und es geht in Kampfstellung.\n"
        "Seine scharfen Klauen sind seine beste\n"
        "Waffe."),
    [SPECIES_SEVIPER] = COMPOUND_STRING(
        "Es hält die Klinge an seinem Schwanz\n"
        "extrem scharf, indem es sie ständig an\n"
        "Steinen wetzt. Vipitis ist der Erzfeind\n"
        "von Sengo."),
    [SPECIES_LUNATONE] = COMPOUND_STRING(
        "Da es in Vollmondnächten aktiv wird, sagt\n"
        "man ihm nach, mit den Mondphasen in\n"
        "Verbindung zu stehen."),
    [SPECIES_SOLROCK] = COMPOUND_STRING(
        "Gerüchten zufolge soll diese neue\n"
        "Pokémon-Art der Sonne entsprungen sein.\n"
        "Sonnfel strahlt Licht aus, während es sich\n"
        "um die eigene Achse dreht."),
    [SPECIES_BARBOACH] = COMPOUND_STRING(
        "Es untersucht schlammige Flussbetten\n"
        "mit seinen beiden langen Barteln. Sein\n"
        "Körper wird von einem Schleimfilm\n"
        "geschützt."),
    [SPECIES_WHISCASH] = COMPOUND_STRING(
        "Man glaubt, der Anblick eines über die\n"
        "Wasseroberfläche springenden\n"
        "Welsar-Schwarms sei ein Vorbote für ein\n"
        "Erdbeben."),
    [SPECIES_CORPHISH] = COMPOUND_STRING(
        "Da ihm schmutziges Wasser nichts\n"
        "ausmacht, muss es nicht mit anderen\n"
        "Wasser-Pokémon ums Futter streiten.\n"
        "Deshalb konnte es sich rasch vermehren."),
    [SPECIES_CRAWDAUNT] = COMPOUND_STRING(
        "Ein grobes Pokémon, das mit seinen\n"
        "riesigen Scheren wild um sich schlägt. Man\n"
        "sagt, dass es sehr schwer zu trainieren\n"
        "sei."),
    [SPECIES_BALTOY] = COMPOUND_STRING(
        "Ein seltenes Pokémon, das in alten Ruinen\n"
        "entdeckt wurde. Es bewegt sich fort,\n"
        "indem es sich auf seinem Fuß dreht."),
    [SPECIES_CLAYDOL] = COMPOUND_STRING(
        "Dieses Pokémon entstand, als eine antike\n"
        "Lehmstatue durch rätselhafte Strahlen\n"
        "zum Leben erweckt wurde."),
    [SPECIES_LILEEP] = COMPOUND_STRING(
        "Vor etwa 100 Millionen Jahren lebte\n"
        "dieses Pokémon am Meeresgrund, doch\n"
        "kürzlich wurde es mittels moderner\n"
        "Wissenschaft wiederbelebt."),
    [SPECIES_CRADILY] = COMPOUND_STRING(
        "Dieses Pokémon lebt an seichten Stellen\n"
        "warmer Meere. Bei Ebbe gräbt es im Sand\n"
        "nach Beute, um sie dann zu verspeisen."),
    [SPECIES_ANORITH] = COMPOUND_STRING(
        "Dieser Vorfahre der Pokémon wurde aus\n"
        "einem Fossil wiederbelebt. Es lebt im Meer\n"
        "und jagt Beute mit seinen Klauen."),
    [SPECIES_ARMALDO] = COMPOUND_STRING(
        "Nach seiner Entwicklung ging es an Land.\n"
        "Sein gesamter Körper ist von einer\n"
        "robusten Rüstung umhüllt."),
    [SPECIES_FEEBAS] = COMPOUND_STRING(
        "Das schäbigste Pokémon von allen. Es lebt\n"
        "in großen Gruppen auf dem Grund von\n"
        "Flüssen, wo viele Wasserpflanzen\n"
        "wachsen."),
    [SPECIES_MILOTIC] = COMPOUND_STRING(
        "Es lebt auf dem Grund von klaren,\n"
        "ungetrübten Seen. Zu Kriegszeiten\n"
        "erscheint es, um die Herzen der Menschen\n"
        "zu besänftigen."),
    [SPECIES_CASTFORM_NORMAL] = COMPOUND_STRING(
        "Seine Gestalt ändert sich mit dem Wetter.\n"
        "Kürzlich entdeckte man, dass sein\n"
        "molekularer Aufbau mit dem von Wasser\n"
        "übereinstimmt."),
    [SPECIES_CASTFORM_SUNNY] = COMPOUND_STRING(
        "Diese Form nimmt es an sonnigen Tagen an.\n"
        "Vor einer Heizung verwandelte es sich\n"
        "nicht. Es ist warm."),
    [SPECIES_CASTFORM_RAINY] = COMPOUND_STRING(
        "Diese Form nimmt es bei Regen an. Unter\n"
        "der Dusche verwandelte es sich nicht. Es\n"
        "ist weich und feucht."),
    [SPECIES_CASTFORM_SNOWY] = COMPOUND_STRING(
        "Diese Form nimmt es bei Hagel an. Im\n"
        "Gefrierfach verwandelte es sich nicht.\n"
        "Seine Haut ist glatt wie Eis."),
    [SPECIES_CASTFORM_SANDY] = COMPOUND_STRING(
        "Diese Form nimmt es im Sandsturm an. Es\n"
        "wirbelt den Sand um seinen Körper. Seine\n"
        "Haut ist hart wie Sandstein."),
    [SPECIES_CASTFORM_STORMY] = COMPOUND_STRING(
        "Diese Form nimmt es im Gewitter an. In\n"
        "seinem dunklen Körper zucken Blitze. Wer\n"
        "es berührt, steht unter Strom."),
    [SPECIES_CASTFORM_AURORA] = COMPOUND_STRING(
        "Diese Form nimmt es unter Polarlicht an.\n"
        "Ein schimmerndes Lichtband umgibt es. Es\n"
        "soll ein Jahr lang Glück bringen."),
    [SPECIES_CASTFORM_ECLIPSE] = COMPOUND_STRING(
        "Diese Form nimmt es bei Finsternis an.\n"
        "Sein Gesicht wird dunkel wie die\n"
        "verdeckte Sonne, nur ein goldener Rand\n"
        "leuchtet."),
    [SPECIES_KECLEON] = COMPOUND_STRING(
        "Es kann nach Belieben seine Farbe ändern.\n"
        "Das gezackte Muster auf seinem Bauch\n"
        "bleibt jedoch immer gleich."),
    [SPECIES_SHUPPET] = COMPOUND_STRING(
        "Man sagt, durch das Horn an seinem Kopf\n"
        "ernähre es sich von Rachsucht und Neid.\n"
        "Erst nachts wird es richtig aktiv."),
    [SPECIES_BANETTE] = COMPOUND_STRING(
        "Der Groll darüber, weggeworfen worden zu\n"
        "sein, machte aus einer Plüschpuppe dieses\n"
        "Pokémon. Es sucht das Kind, von dem es\n"
        "verstoßen wurde."),
    [SPECIES_BANETTE_MEGA] = COMPOUND_STRING(
        "Außergewöhnliche Energie verstärkt\n"
        "seinen Fluch so sehr, dass es sogar seinen\n"
        "Trainer verflucht."),
    [SPECIES_DUSKULL] = COMPOUND_STRING(
        "Fixiert es mit seinem feuerroten Auge ein\n"
        "Opfer, saugt es ihm Lebensenergie aus und\n"
        "lässt einen schrecklichen Schauer über\n"
        "dessen Rücken laufen."),
    [SPECIES_DUSCLOPS] = COMPOUND_STRING(
        "Es heißt, sein eigentlicher Körper sei ein\n"
        "feuerrotes Auge, das in seinem Inneren\n"
        "lodert, doch niemand hat es je gesehen."),
    [SPECIES_DUSKNOIR] = COMPOUND_STRING(
        "Es reist zwischen dem Dies- und dem\n"
        "Jenseits. Die Menschen fürchten es, da es\n"
        "umherirrende Seelen aufsaugen und\n"
        "davontragen soll."),
    [SPECIES_TROPIUS] = COMPOUND_STRING(
        "Da es immer nur die gleichen Früchte aß,\n"
        "begannen köstliche Früchte an seinem\n"
        "Hals zu wachsen."),
    [SPECIES_CHINGLING] = COMPOUND_STRING(
        "Menschenohren können die hohe Frequenz\n"
        "seines Rufs nicht hören. Fängt es einmal\n"
        "an zu schreien, hört es so bald nicht mehr\n"
        "auf."),
    [SPECIES_CHIMECHO] = COMPOUND_STRING(
        "Sein Ruf hallt im Hohlraum seines Körpers\n"
        "wider und wird zu einem wunderschönen\n"
        "Klang, der Gegner erschreckt und verjagt."),
    [SPECIES_CHIMECHO_MEGA] = COMPOUND_STRING(
        "Es greift mit Schallwellen in alle\n"
        "Richtungen an. Wer sie hört, vergisst, wer\n"
        "er ist."),
    [SPECIES_ABSOL] = COMPOUND_STRING(
        "Es spürt drohende Katastrophen und zeigt\n"
        "sich den Menschen angeblich nur dann,\n"
        "wenn es sie vor der Gefahr warnen will."),
    [SPECIES_ABSOL_MEGA] = COMPOUND_STRING(
        "Von Mega-Energie erfüllt, sträubt sich\n"
        "sein Fell. Die Flügel auf dem Rücken sind\n"
        "nicht echt."),
    [SPECIES_ABSOL_MEGA_Z] = COMPOUND_STRING(
        "Mit krallenförmigem Fell fällt es Gegner\n"
        "mit einem Hieb. So erspart es ihnen Leid."),
    [SPECIES_SNORUNT] = COMPOUND_STRING(
        "In schneereichen Gebieten erzählt man\n"
        "sich, dass Reichtum in Häuser einziehe, in\n"
        "denen sich Schneppke niederlassen."),
    [SPECIES_GLALIE] = COMPOUND_STRING(
        "Es lässt die Feuchtigkeit in der Luft\n"
        "gefrieren und stellt so einen Panzer aus\n"
        "Eis her, mit dem es seinen Körper schützt."),
    [SPECIES_GLALIE_MEGA] = COMPOUND_STRING(
        "Die Mega-Entwicklung war so stark, dass\n"
        "sie seinen Kiefer zertrümmerte. Es kann\n"
        "kaum essen und ist gereizt."),
    [SPECIES_FROSLASS] = COMPOUND_STRING(
        "Menschen und Pokémon, die ihm gefallen,\n"
        "friert es mit eisiger Luft ein. Dann nimmt\n"
        "es sie mit in seinen Bau und stellt sie\n"
        "dort aus."),
    [SPECIES_FROSLASS_MEGA] = COMPOUND_STRING(
        "Mit geisterhafter Kälte friert es sogar\n"
        "Dinge ohne Körper ein, wie Flammen oder\n"
        "Wind."),
    [SPECIES_SPHEAL] = COMPOUND_STRING(
        "Da sein Körper nicht zum Schwimmen\n"
        "geeignet ist, rollt es stattdessen über\n"
        "Eisschollen, um die Küste zu erreichen."),
    [SPECIES_SEALEO] = COMPOUND_STRING(
        "Seine weißen Barthaare sind sehr\n"
        "empfindlich. Es balanciert Seemops auf\n"
        "seiner Nasenspitze und prüft durch\n"
        "Tasten und Riechen, ob diese gesund sind."),
    [SPECIES_WALREIN] = COMPOUND_STRING(
        "Mit den Stoßzähnen zertrümmert es\n"
        "Eisbrocken. Seine dicke Speckschicht\n"
        "schützt es sowohl vor Kälte als auch vor\n"
        "gegnerischen Angriffen."),
    [SPECIES_CLAMPERL] = COMPOUND_STRING(
        "Im Laufe seines Lebens erschafft es eine\n"
        "einzige Perle. Diese soll angeblich\n"
        "Psycho-Kräfte verstärken."),
    [SPECIES_HUNTAIL] = COMPOUND_STRING(
        "Dieses Pokémon lebt in der Tiefsee. Mit\n"
        "seiner Schwanzflosse, die wie ein Fisch\n"
        "geformt ist, lockt es Beute an."),
    [SPECIES_GOREBYSS] = COMPOUND_STRING(
        "Es lebt am Meeresgrund. Im Frühling\n"
        "scheint die pinke Färbung seines Körpers\n"
        "aus unerfindlichen Gründen intensiver zu\n"
        "sein als sonst."),
    [SPECIES_RELICANTH] = COMPOUND_STRING(
        "Tiefseeforscher fanden dieses seltene\n"
        "Pokémon, dessen Gestalt sich seit 100\n"
        "Millionen Jahren nicht verändert hat."),
    [SPECIES_LUVDISC] = COMPOUND_STRING(
        "Während der Laichzeit versammeln sich\n"
        "zahllose Liebiskus in Korallenriffen,\n"
        "wodurch die dortigen Gewässer rosafarben\n"
        "erscheinen."),
    [SPECIES_BAGON] = COMPOUND_STRING(
        "Mit seinen durchtrainierten\n"
        "Nackenmuskeln und seinem stahlharten\n"
        "Kopf kann es sogar massive Felsen\n"
        "zertrümmern."),
    [SPECIES_SHELGON] = COMPOUND_STRING(
        "Unter der harten Schale durchlaufen seine\n"
        "Zellen eine Transformation. Wenn es sich\n"
        "entwickelt, fällt die Schale von ihm ab."),
    [SPECIES_SALAMENCE] = COMPOUND_STRING(
        "Ist es erst einmal wütend, verfällt es in\n"
        "eine unkontrollierbare Rage. Es fliegt\n"
        "über Felder und Berge und verbrennt alles\n"
        "mit seinen Flammen."),
    [SPECIES_SALAMENCE_MEGA] = COMPOUND_STRING(
        "Die Mega-Entwicklung nährt seine\n"
        "Brutalität. Es kann sich sogar gegen\n"
        "seinen Trainer wenden."),
    [SPECIES_BELDUM] = COMPOUND_STRING(
        "Es kommuniziert durch magnetische\n"
        "Impulse mit seinen Artgenossen. Im\n"
        "Schwarm bewegen sie sich als perfekte\n"
        "Einheit."),
    [SPECIES_METANG] = COMPOUND_STRING(
        "Zwei Tanhel haben sich zu diesem Pokémon\n"
        "vereint. Sein stählerner Körper bleibt\n"
        "sogar bei einer Kollision mit einem Jet\n"
        "unversehrt."),
    [SPECIES_METAGROSS] = COMPOUND_STRING(
        "Dieses Pokémon hat sich aus mehreren\n"
        "Metang gebildet. Mit seinen vier Gehirnen\n"
        "besitzt es die Intelligenz eines\n"
        "Supercomputers."),
    [SPECIES_METAGROSS_MEGA] = COMPOUND_STRING(
        "Weiß es, dass es nicht gewinnen kann,\n"
        "krallt es sich am Gegner fest und zündet\n"
        "eine Explosion."),
    [SPECIES_REGIROCK] = COMPOUND_STRING(
        "Sein Körper besteht aus Felsgestein.\n"
        "Bricht im Kampf ein Stück ab, heilt es\n"
        "sich, indem es andere Steine an die\n"
        "Bruchstelle heftet."),
    [SPECIES_REGICE] = COMPOUND_STRING(
        "Sein Körper besteht aus eiszeitlichem Eis.\n"
        "Es kontrolliert bis zu -200 ºC kalte Luft."),
    [SPECIES_REGISTEEL] = COMPOUND_STRING(
        "Sein metallener Körper, der über\n"
        "Jahrtausende durch unterirdischen Druck\n"
        "gestärkt wurde, ist nahezu kratzfest."),
    [SPECIES_LATIAS] = COMPOUND_STRING(
        "Sein gesamter Körper ist mit Daunen\n"
        "bedeckt, die das Licht brechen, wodurch\n"
        "das Pokémon unsichtbar werden kann."),
    [SPECIES_LATIAS_MEGA] = COMPOUND_STRING(
        "Es ist kleiner und wendiger als\n"
        "Mega-Latios. Seine Verteidigung steigt\n"
        "durch die Mega-Entwicklung stark."),
    [SPECIES_LATIOS] = COMPOUND_STRING(
        "Ein hochintelligentes Pokémon, das\n"
        "schneller ist als ein Jet, wenn es im Flug\n"
        "seine Flügel nach hinten faltet."),
    [SPECIES_LATIOS_MEGA] = COMPOUND_STRING(
        "Es ist größer und schneller als\n"
        "Mega-Latias. Im Kampf entfesselt es\n"
        "einen Hagel von Angriffen."),
    [SPECIES_KYOGRE] = COMPOUND_STRING(
        "Man sagt, es habe die Meere vergrößert,\n"
        "indem es starken Regen heraufbeschwor.\n"
        "Einst schlief es am Grund eines\n"
        "Tiefseegrabens."),
    [SPECIES_KYOGRE_PRIMAL] = COMPOUND_STRING(
        "Als Kyogre brüllte, strömte Wasser hervor\n"
        "und die Meere wuchsen. Dunkle Wolken\n"
        "bedeckten die Welt."),
    [SPECIES_GROUDON] = COMPOUND_STRING(
        "Nachdem es sich vor Urzeiten einen\n"
        "erbitterten Kampf mit Kyogre geliefert\n"
        "hatte, schlief es in tief unter dem\n"
        "Erdboden gelegenem Magma."),
    [SPECIES_GROUDON_PRIMAL] = COMPOUND_STRING(
        "Als Groudon heulte, hob sich die Erde und\n"
        "das Land wuchs. Glühende Hitze umgab die\n"
        "ganze Welt."),
    [SPECIES_RAYQUAZA] = COMPOUND_STRING(
        "Es lebt in der Ozonschicht hoch über den\n"
        "Wolken und kann daher vom Boden aus\n"
        "nicht gesehen werden."),
    [SPECIES_RAYQUAZA_MEGA] = COMPOUND_STRING(
        "Aus den Fäden an seinem Kiefer strömen\n"
        "Teilchen. Mit ihnen steuert es Luft und\n"
        "Wetter."),
    [SPECIES_JIRACHI] = COMPOUND_STRING(
        "Man sagt, es erwache alle 1 000 Jahre für\n"
        "sieben Tage und besitze die Macht, jeden\n"
        "Wunsch zu erfüllen."),
    [SPECIES_DEOXYS_NORMAL] = COMPOUND_STRING(
        "Als die an einem Meteoriten haftende DNA\n"
        "eines außerirdischen Virus mutierte,\n"
        "entstand dadurch dieses Pokémon."),
    [SPECIES_DEOXYS_ATTACK] = COMPOUND_STRING(
        "Dieses Deoxys hat seine Angriffsform\n"
        "angenommen. Es täuscht Gegner, indem es\n"
        "sein Aussehen ändert."),
    [SPECIES_DEOXYS_DEFENSE] = COMPOUND_STRING(
        "Wechselt es die Form, erscheint ein\n"
        "Polarlicht. Es fängt Angriffe ab, indem es\n"
        "seine Zellen ändert."),
    [SPECIES_DEOXYS_SPEED] = COMPOUND_STRING(
        "Ein Virus aus dem All mutierte durch einen\n"
        "Laserstrahl. Sein Körper ist auf Tempo\n"
        "ausgelegt."),
    [SPECIES_TURTWIG] = COMPOUND_STRING(
        "Es badet im Sonnenlicht und betreibt\n"
        "dabei mit dem ganzen Körper\n"
        "Fotosynthese. Sein Panzer besteht aus\n"
        "hartem Lehm."),
    [SPECIES_GROTLE] = COMPOUND_STRING(
        "Es weiß, wo es reinstes Quellwasser\n"
        "finden kann. Pokémon, mit denen es sich\n"
        "angefreundet hat, trägt es auf seinem\n"
        "Rücken dorthin."),
    [SPECIES_TORTERRA] = COMPOUND_STRING(
        "Manche Pokémon werden auf dem Rücken\n"
        "eines Chelterrar geboren und verbringen\n"
        "ihr ganzes Leben dort."),
    [SPECIES_CHIMCHAR] = COMPOUND_STRING(
        "An seinem Hinterteil verbrennt es Gase,\n"
        "die im Bauch produziert werden. Geht es\n"
        "Panflam schlecht, leuchtet seine Flamme\n"
        "weniger hell."),
    [SPECIES_MONFERNO] = COMPOUND_STRING(
        "Je intensiver das Blau seiner\n"
        "Gesichtszeichnung und je größer das\n"
        "Feuer an seinem Schweif, desto höher ist\n"
        "sein Rang in der Gruppe."),
    [SPECIES_INFERNAPE] = COMPOUND_STRING(
        "Es nutzt einzigartige Kampftechniken, bei\n"
        "denen es seine Hände und Füße in Flammen\n"
        "hüllt, und stellt sich damit jedem Gegner."),
    [SPECIES_PIPLUP] = COMPOUND_STRING(
        "Plinfa hasst es, wenn man sich um es\n"
        "kümmert. Es ist schwer, Vertrauen zu ihm\n"
        "aufzubauen, da es den Befehlen seines\n"
        "Trainers nicht gehorcht."),
    [SPECIES_PRINPLUP] = COMPOUND_STRING(
        "Jedes Pliprin geht davon aus, dass es das\n"
        "wichtigste ist. Daher können sie keine\n"
        "Gruppen bilden."),
    [SPECIES_EMPOLEON] = COMPOUND_STRING(
        "Es vermeidet unnötige Kämpfe. Ist jedoch\n"
        "die Sicherheit seiner Gruppe in Gefahr,\n"
        "zeigt es sich unerbittlich."),
    [SPECIES_STARLY] = COMPOUND_STRING(
        "Einzeln sind sie schwach, daher bilden sie\n"
        "Schwärme. Werden diese jedoch zu groß,\n"
        "zanken sie sich."),
    [SPECIES_STARAVIA] = COMPOUND_STRING(
        "Es neigt dazu, sich in großen Schwärmen\n"
        "zu bewegen. Zwischen diesen kommt es zu\n"
        "heftigen Kämpfen."),
    [SPECIES_STARAPTOR] = COMPOUND_STRING(
        "Selbst mit einer Verletzung greift es\n"
        "immer weiter an. Es legt großen Wert auf\n"
        "das Aussehen seines Kamms."),
    [SPECIES_STARAPTOR_MEGA] = COMPOUND_STRING(
        "Ein Spitzenflieger. Es trägt mühelos ein\n"
        "Stahlos, das über 400 kg wiegt, durch die\n"
        "Lüfte."),
    [SPECIES_BIDOOF] = COMPOUND_STRING(
        "{FONT_NARROW}Nichts bringt diese arglos dreinschauenden\n"
        "Pokémon aus dem Konzept. Bisweilen spazieren\n"
        "sie seelenruhig ins Dorf und nagen die dortigen\n"
        "Häuser an."),
    [SPECIES_BIBAREL] = COMPOUND_STRING(
        "Sein Fell ist hochgradig wasserabweisend\n"
        "und eignet sich hervorragend zur\n"
        "Wärmeisolierung. Die Dämme, die es in\n"
        "Flüssen errichtet, dienen ihm als Bau."),
    [SPECIES_KRICKETOT] = COMPOUND_STRING(
        "Wenn seine zwei Antennen einander\n"
        "berühren, erinnert dies an den Klang eines\n"
        "Xylofons."),
    [SPECIES_KRICKETUNE] = COMPOUND_STRING(
        "Es gibt ein Dorf, wo ein Wettbewerb\n"
        "abgehalten wird, bei dem man Zirpeise mit\n"
        "ihren vielseitigen Rufen gegeneinander\n"
        "antreten lässt."),
    [SPECIES_SHINX] = COMPOUND_STRING(
        "Es erzeugt Elektrizität, indem es seine\n"
        "Muskeln streckt und wieder\n"
        "zusammenzieht. Steckt es in der Klemme,\n"
        "leuchtet sein Fell gleißend hell."),
    [SPECIES_LUXIO] = COMPOUND_STRING(
        "Verbindet es seinen Schweif mit dem eines\n"
        "Artgenossen, können seine Krallen noch\n"
        "heftigere Stromstöße austeilen."),
    [SPECIES_LUXRAY] = COMPOUND_STRING(
        "Beim Aufspüren von Gefahren ist Luxtras\n"
        "Röntgenblick äußerst hilfreich."),
    [SPECIES_CRANIDOS] = COMPOUND_STRING(
        "Indem sie ihre robusten Schädel\n"
        "aufeinander- prallen lassen, machen\n"
        "Koknodon sie noch härter."),
    [SPECIES_RAMPARDOS] = COMPOUND_STRING(
        "Selbst wenn sie mit den Köpfen heftig\n"
        "zusammenstoßen, verhindern ihre 30 cm\n"
        "dicken Schädel, dass sie ohnmächtig\n"
        "werden."),
    [SPECIES_SHIELDON] = COMPOUND_STRING(
        "Man nimmt an, dass es dank seines\n"
        "gepanzerten Gesichts kaum Feinde hatte.\n"
        "Es lebte vor Urzeiten im Dschungel."),
    [SPECIES_BASTIODON] = COMPOUND_STRING(
        "Wird ihre Herde attackiert, stellen sich\n"
        "Bollterus Seite an Seite auf, um mit ihren\n"
        "harten Gesichtern die Angriffe des\n"
        "Feindes abzuwehren."),
    [SPECIES_BURMY_PLANT] = COMPOUND_STRING(
        "Sein Körper ist dürr und kälteanfällig.\n"
        "Wird sein Umhang auch nur leicht\n"
        "beschädigt, bessert es ihn sogleich mit\n"
        "Material in greifbarer Nähe aus."),
    [SPECIES_BURMY_SANDY] = COMPOUND_STRING(
        "Es webt seinen Umhang aus Sand, Schlamm\n"
        "und Seide. Weil Regen ihn zerstört,\n"
        "versteckt es sich in Höhlen."),
    [SPECIES_BURMY_TRASH] = COMPOUND_STRING(
        "Fehlt anderes Material, macht es seinen\n"
        "Umhang aus Staub und Müll. Er ist\n"
        "bequemer als gedacht."),
    [SPECIES_WORMADAM_PLANT] = COMPOUND_STRING(
        "Da das umliegende Material Teil seines\n"
        "Körpers wird, hängt sein Aussehen davon\n"
        "ab, wo es seine Entwicklung vollzogen hat."),
    [SPECIES_WORMADAM_SANDY] = COMPOUND_STRING(
        "Seine Haut aus Erde ist recht hart und\n"
        "hält Picks von Staralili mühelos stand."),
    [SPECIES_WORMADAM_TRASH] = COMPOUND_STRING(
        "Sein Körper aus Müll fügt sich unauffällig\n"
        "in die Umgebung ein. So entgeht es\n"
        "Fressfeinden."),
    [SPECIES_COMBEE] = COMPOUND_STRING(
        "Dieses Trio ist von Geburt an zusammen.\n"
        "Es sammelt fleißig Blütennektar, um\n"
        "Honweisel eine Freude zu bereiten."),
    [SPECIES_VESPIQUEN] = COMPOUND_STRING(
        "In den Hohlräumen seines Rumpfes zieht\n"
        "es Larven groß. Mithilfe der Pheromone,\n"
        "die es absondert, kontrolliert es Wadribie."),
    [SPECIES_PACHIRISU] = COMPOUND_STRING(
        "Mitunter kann man beobachten, wie zwei\n"
        "Pachirisu ihre Backentaschen\n"
        "aneinanderreiben, um gespeicherte\n"
        "Elektrizität zu teilen."),
    [SPECIES_BUIZEL] = COMPOUND_STRING(
        "Füllt es die Schwimmblase um seinen Hals\n"
        "mit Luft, ragt sein Kopf aus dem Wasser\n"
        "und es kann die Bewegungen von Beute an\n"
        "Land beobachten."),
    [SPECIES_FLOATZEL] = COMPOUND_STRING(
        "Man findet es oft in der Nähe von Häfen,\n"
        "wo es Fischern dabei hilft, ihren Fang zu\n"
        "transportieren, und Menschen vor dem\n"
        "Ertrinken rettet."),
    [SPECIES_CHERUBI] = COMPOUND_STRING(
        "Sonnenlicht färbt es rot. Sind die\n"
        "Nährstoffe des kleinen Bällchens\n"
        "aufgebraucht, welkt dieses und die\n"
        "Entwicklung steht bevor."),
    [SPECIES_CHERRIM_OVERCAST] = COMPOUND_STRING(
        "Bis auf ein gelegentliches Zittern\n"
        "erscheint es völlig regungslos. Der Duft,\n"
        "den seine Blütenblätter verströmen, lockt\n"
        "eine Vielfalt von Pokémon an."),
    [SPECIES_CHERRIM_SUNSHINE] = COMPOUND_STRING(
        "So sieht es an sonnigen Tagen aus.\n"
        "Verschwindet die Sonne, schließt es\n"
        "sofort seine Blüte."),
    [SPECIES_SHELLOS_WEST] = COMPOUND_STRING(
        "Es sondert eine lilafarbene Flüssigkeit\n"
        "ab, um Feinde abzuschrecken. Heute\n"
        "scheint diese Form weiter verbreitet zu\n"
        "sein als früher."),
    [SPECIES_SHELLOS_EAST] = COMPOUND_STRING(
        "Es kann kurz an Land leben, bis seine Haut\n"
        "austrocknet. Kalte Meere sollen diese\n"
        "Form bewirken."),
    [SPECIES_GASTRODON_WEST] = COMPOUND_STRING(
        "Es taucht in flachen Küstengewässern\n"
        "auf. Gefangene Beute löst es langsam mit\n"
        "seinem Schleim auf, bevor es sie\n"
        "aufschlürft."),
    [SPECIES_GASTRODON_EAST] = COMPOUND_STRING(
        "Es lebt an felsigen Küsten. Bei Regen\n"
        "findet man es manchmal sogar auf Bergen\n"
        "fern vom Meer."),
    [SPECIES_DRIFLOON] = COMPOUND_STRING(
        "Aufgrund seines ziellosen\n"
        "Herumschwebens wird es in einer alten\n"
        "Volkssage als “Wegweiser für\n"
        "umherstreifende Geister“ bezeichnet."),
    [SPECIES_DRIFBLIM] = COMPOUND_STRING(
        "Es transportiert Menschen und Pokémon.\n"
        "Wohin sie fliegen, bestimmt jedoch ganz\n"
        "alleine die Windrichtung."),
    [SPECIES_BUNEARY] = COMPOUND_STRING(
        "Wenn es sein stets aufgerolltes Ohr mit\n"
        "voller Wucht entrollt, kann es damit\n"
        "selbst große Felsbrocken mühelos\n"
        "zertrümmern."),
    [SPECIES_LOPUNNY] = COMPOUND_STRING(
        "Es scheint sehr empfindliche Ohren zu\n"
        "haben. Fasst man sie zu grob an, wird es\n"
        "mit seinen grazilen Beinen zutreten."),
    [SPECIES_LOPUNNY_MEGA] = COMPOUND_STRING(
        "Die Mega-Entwicklung weckt seinen\n"
        "Kampfgeist. Fell, das beim Angriff stört,\n"
        "hat es abgeworfen."),
    [SPECIES_GLAMEOW] = COMPOUND_STRING(
        "Mit seinem scharfen Blick versetzt dieses\n"
        "äußerst launenhafte Pokémon seine\n"
        "Gegner in einen leicht hypnotischen\n"
        "Zustand."),
    [SPECIES_PURUGLY] = COMPOUND_STRING(
        "Damit es bedrohlicher und größer\n"
        "aussieht, umschlingt es seine Taille fest\n"
        "mit seinem gespaltenen Schweif."),
    [SPECIES_STUNKY] = COMPOUND_STRING(
        "Der Gestank der Flüssigkeit, die es aus\n"
        "seinem Hinterleib versprüht, dreht\n"
        "Menschen selbst auf 2 km Entfernung den\n"
        "Magen um."),
    [SPECIES_SKUNTANK] = COMPOUND_STRING(
        "Es greift an, indem es eine stinkende\n"
        "Flüssigkeit aus der Spitze seines\n"
        "Schweifs versprüht. Feuert es sie\n"
        "wiederholt ab, lässt der Geruch nach."),
    [SPECIES_BRONZOR] = COMPOUND_STRING(
        "Man findet sie in alten Grabstätten. Es\n"
        "heißt, die Muster auf ihrem Rücken bergen\n"
        "mystische Kräfte."),
    [SPECIES_BRONZONG] = COMPOUND_STRING(
        "Ihm wurden reiche Ernten zugeschrieben,\n"
        "da es Portale zu anderen Welten öffnete,\n"
        "um für Regen zu sorgen."),
    [SPECIES_CHATOT] = COMPOUND_STRING(
        "Es hält den Takt, indem es seine\n"
        "Schwanzfeder wie ein Metronom nach links\n"
        "und rechts schwingt. Auch kann es\n"
        "menschliche Sprache nachahmen."),
    [SPECIES_SPIRITOMB] = COMPOUND_STRING(
        "Es besteht aus 108 Geistern, die an einen\n"
        "Spiritkern gebunden sind, damit sie nichts\n"
        "mehr anstellen."),
    [SPECIES_GIBLE] = COMPOUND_STRING(
        "Dieses Pokémon nistet in kleinen Löchern\n"
        "in Höhlenwänden. Nähert sich Beute, so\n"
        "springt es flink heraus und schnappt sie\n"
        "sich."),
    [SPECIES_GABITE] = COMPOUND_STRING(
        "Es hat die Angewohnheit, Rohedelsteine,\n"
        "die beim Erweitern seiner Höhle zum\n"
        "Vorschein kommen, in seinem Nest zu\n"
        "horten."),
    [SPECIES_GARCHOMP] = COMPOUND_STRING(
        "Es fliegt mit der Geschwindigkeit eines\n"
        "Kampfjets durch die Lüfte und lässt\n"
        "Beute, die es ins Visier genommen hat,\n"
        "niemals entkommen."),
    [SPECIES_GARCHOMP_MEGA] = COMPOUND_STRING(
        "Überschüssige Energie formte Arme und\n"
        "Flügel zu Sensen. Rasend vor Wut\n"
        "zerschneidet es den Boden."),
    [SPECIES_GARCHOMP_MEGA_Z] = COMPOUND_STRING(
        "Eine neue Mega-Form. Es umkreist Gegner\n"
        "mit Schallgeschwindigkeit und zerfetzt\n"
        "sie mit Flügelkrallen."),
    [SPECIES_RIOLU] = COMPOUND_STRING(
        "Riolu strahlt eine Aura aus, die sich\n"
        "verstärkt, wenn es Angst oder Trauer\n"
        "verspürt. Dadurch werden seine\n"
        "Artgenossen bei Gefahr alarmiert."),
    [SPECIES_LUCARIO] = COMPOUND_STRING(
        "Da es in der Lage ist, die Auren jeglicher\n"
        "Dinge wahrzunehmen, erfasst es die\n"
        "Gefühle anderer Wesen selbst aus 1 km\n"
        "Entfernung."),
    [SPECIES_LUCARIO_MEGA] = COMPOUND_STRING(
        "Es sammelt seine Geisteskraft gegen\n"
        "seine Feinde. Sein Kampfstil lässt sich in\n"
        "einem Wort fassen: gnadenlos."),
    [SPECIES_LUCARIO_MEGA_Z] = COMPOUND_STRING(
        "In seine Aura gehüllt, pariert es jeden\n"
        "Angriff und kämpft, als würde es anmutig\n"
        "tanzen."),
    [SPECIES_HIPPOPOTAS] = COMPOUND_STRING(
        "Es bedeckt seinen gesamten Körper mit\n"
        "Sand, um sich vor Keimen zu schützen.\n"
        "Nass zu werden behagt ihm überhaupt\n"
        "nicht."),
    [SPECIES_HIPPOWDON] = COMPOUND_STRING(
        "Es wirbelt den Sand, den es in seinem\n"
        "Körper sammelt, durch die Öffnungen\n"
        "hinaus und erzeugt so eine große\n"
        "Windhose, mit der es angreift."),
    [SPECIES_SKORUPI] = COMPOUND_STRING(
        "Seine scharfen und giftigen Scheren\n"
        "machen es zu einem wahrlich gefährlichen\n"
        "Pokémon. Kälte scheint es jedoch nicht so\n"
        "gut zu vertragen."),
    [SPECIES_DRAPION] = COMPOUND_STRING(
        "Ein robuster Panzer umgibt seinen Körper.\n"
        "Da es den Kopf um 180 Grad drehen kann,\n"
        "weist sein Blickfeld keine toten Winkel\n"
        "auf."),
    [SPECIES_CROAGUNK] = COMPOUND_STRING(
        "Aufgrund seines starken\n"
        "Überlebensdrangs kämpft es selten fair.\n"
        "Es ist als Maskottchen äußerst beliebt."),
    [SPECIES_TOXICROAK] = COMPOUND_STRING(
        "Toxiquak verfügt über einen Giftsack an\n"
        "seiner Kehle. Quakt es, schäumt das Gift\n"
        "und wird so noch stärker."),
    [SPECIES_CARNIVINE] = COMPOUND_STRING(
        "Es zählt zwar zu den Pflanzen-Pokémon,\n"
        "ist aber sehr gefräßig und wild. Beute\n"
        "greift es an, indem es sein riesiges Maul\n"
        "öffnet."),
    [SPECIES_FINNEON] = COMPOUND_STRING(
        "Der rosafarbene Teil seiner Haut\n"
        "speichert Sonnenlicht und leuchtet. Es\n"
        "wird angenommen, dass dies der Tarnung\n"
        "dient."),
    [SPECIES_LUMINEON] = COMPOUND_STRING(
        "In der Tiefsee funkelt ein Schwarm\n"
        "Lumineon fast so wie der Sternenhimmel."),
    [SPECIES_SNOVER] = COMPOUND_STRING(
        "Im Frühjahr wachsen um seinen Bauch\n"
        "herum Beeren, deren Konsistenz an\n"
        "Wassereis erinnert."),
    [SPECIES_ABOMASNOW] = COMPOUND_STRING(
        "Dieses Pokémon wird auch das\n"
        "“Eismonster“ genannt und bedeckt weite\n"
        "Gebiete mit Schnee, indem es\n"
        "Schneestürme hervorruft."),
    [SPECIES_ABOMASNOW_MEGA] = COMPOUND_STRING(
        "Die Sprossen auf seinem Rücken werden zu\n"
        "Eissäulen. Es lebt lieber allein tief in den\n"
        "Bergen."),
    [SPECIES_ROTOM] = COMPOUND_STRING(
        "Dieses Pokémon wurde lange Zeit\n"
        "erforscht, um als Energiequelle für\n"
        "besondere Motoren zu dienen."),
    [SPECIES_ROTOM_HEAT] = COMPOUND_STRING(
        "Funktioniert der Ofen nicht richtig, wird\n"
        "das Rotom darin träge. Es dreht gern die\n"
        "Hitze hoch."),
    [SPECIES_ROTOM_WASH] = COMPOUND_STRING(
        "Es spielt gern Streiche mit Wasser. Seine\n"
        "Waschmaschine wird nicht mehr gebaut\n"
        "und ist sehr teuer."),
    [SPECIES_ROTOM_FROST] = COMPOUND_STRING(
        "In dieser Form spielt es eiskalte Streiche\n"
        "und verwandelt ein volles Bad in einen\n"
        "Eisblock."),
    [SPECIES_ROTOM_FAN] = COMPOUND_STRING(
        "Der Ventilator war das erste Gerät für\n"
        "Rotom. Es bläst gern wichtige Unterlagen\n"
        "durch die Gegend."),
    [SPECIES_ROTOM_MOW] = COMPOUND_STRING(
        "Es mäht Gras und Blumen und stolziert\n"
        "danach stolz herum."),
    [SPECIES_ROTOM_JUKEBOX] = COMPOUND_STRING(
        "Es steckt in einer alten Jukebox, spielt\n"
        "Tag und Nacht laute Musik und blinkt im\n"
        "Takt. Seine Noten sind elektrisch geladen."),
    [SPECIES_UXIE] = COMPOUND_STRING(
        "Ihm wird Ehrfurcht entgegengebracht, da\n"
        "es boshafte Menschen ihrer Erinnerungen\n"
        "beraubt. Entdeckten Aufzeichnungen\n"
        "zufolge gebietet es über das Wissen."),
    [SPECIES_MESPRIT] = COMPOUND_STRING(
        "Dieses Pokémon ist auch als das “fühlende\n"
        "Wesen“ bekannt. Den Legenden nach wird\n"
        "es gefürchtet, da es die Gefühlswelt\n"
        "respektloser Menschen ins Chaos stürzt."),
    [SPECIES_AZELF] = COMPOUND_STRING(
        "{FONT_NARROW}Dieses gefürchtete Pokémon wird auch das\n"
        "“starke Wesen“ genannt. Legenden zufolge\n"
        "kontrolliert es den Willen von Gegnern und\n"
        "verwandelt diese in seine Marionetten."),
    [SPECIES_DIALGA] = COMPOUND_STRING(
        "In den Legenden Hisuis wird es als\n"
        "Gottheit verehrt. Durch seine Geburt\n"
        "begann in unserer Welt der Fluss der Zeit\n"
        "zu fließen."),
    [SPECIES_DIALGA_ORIGIN] = COMPOUND_STRING(
        "Ein Lichtschein gab Dialga eine Form, die\n"
        "dem Schöpfer-Pokémon ähnelt. Vielleicht\n"
        "ist es seine wahre Form."),
    [SPECIES_PALKIA] = COMPOUND_STRING(
        "Von diesem in der Mythologie erwähnten\n"
        "Pokémon heißt es, dass es in einem Spalt\n"
        "zwischen parallelen Dimensionen lebe."),
    [SPECIES_PALKIA_ORIGIN] = COMPOUND_STRING(
        "Es fliegt in einer Form, die dem Schöpfer\n"
        "aller Dinge gleicht. Vielleicht will es so\n"
        "Arceus’ Kräfte erlangen."),
    [SPECIES_HEATRAN] = COMPOUND_STRING(
        "{FONT_NARROW}Es heißt, dass dieses Pokémon im brodelnden\n"
        "Magma des Kraterbergs geboren wurde. Sein\n"
        "Körper aus geschmolzenem Stahl wirft viele\n"
        "Fragen auf."),
    [SPECIES_HEATRAN_MEGA] = COMPOUND_STRING(
        "Gibt es alles, wird sein Körper über eine\n"
        "Million Grad heiß. Diese Hitze hält Feinde\n"
        "fern."),
    [SPECIES_REGIGIGAS] = COMPOUND_STRING(
        "{FONT_NARROW}Der Legende nach erschuf es Hisui, indem es\n"
        "Kontinente verschob und mit Seilen\n"
        "zusammenband. Ich bezweifle dies, doch\n"
        "womöglich steckt ein Stück Wahrheit darin."),
    [SPECIES_GIRATINA_ALTERED] = COMPOUND_STRING(
        "In Hisui gibt es ein altes Sprichwort:\n"
        "“Gleißendes Licht wirft einen tiefen\n"
        "Schatten.“ Ob mit dem tiefen Schatten\n"
        "wohl Giratina gemeint ist?"),
    [SPECIES_GIRATINA_ORIGIN] = COMPOUND_STRING(
        "In dieser Form verliert es seine Beine. Es\n"
        "soll aus einer Welt stammen, in der Himmel\n"
        "und Erde eins sind."),
    [SPECIES_CRESSELIA] = COMPOUND_STRING(
        "Im Flug geben seine schleierartigen Flügel\n"
        "schimmernde Partikel ab. Man sagt, es\n"
        "verkörpere die Mondsichel."),
    [SPECIES_PHIONE] = COMPOUND_STRING(
        "Es ist in warmen Meeren zu Hause und\n"
        "bläst den Schwimmbeutel am Kopf auf, um\n"
        "sich bei der Nahrungssuche auf den Wellen\n"
        "treiben zu lassen."),
    [SPECIES_MANAPHY] = COMPOUND_STRING(
        "Sein Körper besteht zu 80 % aus Wasser. Es\n"
        "wird leicht von seiner Umgebung\n"
        "beeinflusst."),
    [SPECIES_DARKRAI] = COMPOUND_STRING(
        "Laut einer Volkssage verursacht dieses\n"
        "Pokémon in mondlosen Nächten\n"
        "schreckliche Alpträume."),
    [SPECIES_DARKRAI_MEGA] = COMPOUND_STRING(
        "Seine dunkle Kraft verdeckt die Sonne.\n"
        "Seinem bösen Blick entkommt niemand."),
    [SPECIES_SHAYMIN_LAND] = COMPOUND_STRING(
        "Es kann die Luft von Giftstoffen reinigen\n"
        "und Ödland im Nu in blühende Blumenfelder\n"
        "verwandeln."),
    [SPECIES_SHAYMIN_SKY] = COMPOUND_STRING(
        "Riecht es eine seltene Blume, umhüllt es\n"
        "Licht und sein kleiner Körper erhält die\n"
        "Kraft zu fliegen."),
    [SPECIES_VICTINI] = COMPOUND_STRING(
        "Jeder, dem Victini seine grenzenlose\n"
        "Energie zuteilwerden lässt, strotzt nur\n"
        "so vor Kraft."),
    [SPECIES_SNIVY] = COMPOUND_STRING(
        "Es schließt sich nicht gern zu Gruppen\n"
        "zusammen. Statt seiner kurzen Arme nutzt\n"
        "es im Alltag seine Ranken, die es\n"
        "geschickt kontrollieren kann."),
    [SPECIES_SERVINE] = COMPOUND_STRING(
        "Sein übermäßiger Stolz ist sein einziger\n"
        "Makel. Es braucht Zeit, bis es mit anderen\n"
        "Pokémon zusammenarbeiten kann."),
    [SPECIES_SERPERIOR] = COMPOUND_STRING(
        "Dank seines würdevollen Aussehens und\n"
        "seines stechenden Blicks, der andere\n"
        "erstarren lässt, nennt man es auch den\n"
        "“Herrscher des Waldes“."),
    [SPECIES_TEPIG] = COMPOUND_STRING(
        "Es weicht flink gegnerischen Angriffen\n"
        "aus und schießt Feuerbälle aus seinem\n"
        "Rüssel. Bevor es Beeren verspeist, röstet\n"
        "es sie mit Flammen."),
    [SPECIES_PIGNITE] = COMPOUND_STRING(
        "Je mehr es frisst, desto mehr Brennstoff\n"
        "hat es, um das Feuer in seinem Magen zu\n"
        "schüren und so seine Kraft zu erhöhen."),
    [SPECIES_EMBOAR] = COMPOUND_STRING(
        "Es trägt einen Backenbart aus Feuer und\n"
        "beherrscht Kampftechniken, die ebenso\n"
        "wuchtig wie schnell sind."),
    [SPECIES_EMBOAR_MEGA] = COMPOUND_STRING(
        "Mit einer schlangenförmigen\n"
        "Flammenlanze eilt es bedrohten Freunden\n"
        "zu Hilfe."),
    [SPECIES_OSHAWOTT] = COMPOUND_STRING(
        "Angeblich fing es an, seine Muschel mit\n"
        "Steinen aus Flüssen in Stand zu halten,\n"
        "nachdem es sah, wie Menschen Wetzsteine\n"
        "nutzen."),
    [SPECIES_DEWOTT] = COMPOUND_STRING(
        "Es ist fleißig und diszipliniert. Durch\n"
        "regelmäßiges sowie hingebungsvolles\n"
        "Training hat es sich die Handhabung seiner\n"
        "Muscheln zu eigen gemacht."),
    [SPECIES_SAMUROTT] = COMPOUND_STRING(
        "Es ist ein strenger Anführer. Wer die\n"
        "Regeln der Gruppe nicht befolgt, wird\n"
        "erbarmungslos niedergeschlagen."),
    [SPECIES_SAMUROTT_HISUI] = COMPOUND_STRING(
        "Hart im Herzen und geschickt mit der\n"
        "Klinge. Diese Form entstand in der Region\n"
        "Hisui."),
    [SPECIES_PATRAT] = COMPOUND_STRING(
        "Es hortet in seinen Backentaschen Futter,\n"
        "um tagelang Wache stehen zu können, und\n"
        "gibt Kameraden über seine Rute Signale."),
    [SPECIES_WATCHOG] = COMPOUND_STRING(
        "Mit einer körpereigenen Leuchtsubstanz\n"
        "lässt es seine Augen und die Markierungen\n"
        "an seinem Körper aufleuchten. Dies\n"
        "schreckt seine Angreifer ab."),
    [SPECIES_LILLIPUP] = COMPOUND_STRING(
        "Yorkleff ist deutlich intelligenter als die\n"
        "meisten Kinder und vergisst nie, wenn man\n"
        "ihm Zuneigung entgegenbringt oder es\n"
        "schlecht behandelt."),
    [SPECIES_HERDIER] = COMPOUND_STRING(
        "Das dunkle Fell, das seinen Körper\n"
        "bedeckt, ist sehr dicht und federnd.\n"
        "Selbst Angriffe mit scharfen Fangzähnen\n"
        "prallen davon ab."),
    [SPECIES_STOUTLAND] = COMPOUND_STRING(
        "Seinen üppigen Schnauzbart trägt es mit\n"
        "Stolz. Angeblich entscheidet dessen\n"
        "Länge über die Rangordnung innerhalb\n"
        "dieser Pokémon-Art."),
    [SPECIES_PURRLOIN] = COMPOUND_STRING(
        "Es wiegt andere durch liebenswertes\n"
        "Verhalten in Sicherheit, kratzt sie dann\n"
        "plötzlich und amüsiert sich prächtig\n"
        "darüber."),
    [SPECIES_LIEPARD] = COMPOUND_STRING(
        "Dieses Pokémon schleicht sich völlig\n"
        "geräuschlos von hinten an seine Beute\n"
        "heran. Es bestreitet Revierkämpfe mit\n"
        "Gaunux."),
    [SPECIES_PANSAGE] = COMPOUND_STRING(
        "Schwächelnden Pokémon gibt es ein paar\n"
        "der Blätter auf seinem Kopf ab und hilft\n"
        "ihnen so wieder auf die Beine."),
    [SPECIES_SIMISAGE] = COMPOUND_STRING(
        "Ein hitziger Geselle, der im Kampf seinen\n"
        "dornigen Schweif umherschwingt. Die\n"
        "Blätter auf seinem Kopf schmecken sehr\n"
        "bitter."),
    [SPECIES_PANSEAR] = COMPOUND_STRING(
        "Ein sehr intelligentes Pokémon, das\n"
        "Beeren vor dem Verzehr stets anbrät. Es\n"
        "bietet den Menschen gerne seine Hilfe an."),
    [SPECIES_SIMISEAR] = COMPOUND_STRING(
        "Ist es aufgeregt, erhitzt sich sein Körper\n"
        "und aus seinem Kopf und Schweif sprühen\n"
        "Funken. Aus irgendeinem Grund liebt es\n"
        "Süßigkeiten."),
    [SPECIES_PANPOUR] = COMPOUND_STRING(
        "Das Büschel auf seinem Kopf enthält eine\n"
        "sehr nahrhafte Flüssigkeit, die es mit\n"
        "seinem Schweif nutzt, um Pflanzen zu\n"
        "bewässern."),
    [SPECIES_SIMIPOUR] = COMPOUND_STRING(
        "Es hält sich bevorzugt in reinen\n"
        "Gewässern auf. Geht das Wasser in seinem\n"
        "Kopf zur Neige, tankt es nach, indem es\n"
        "welches mit seinem Schweif aufsaugt."),
    [SPECIES_MUNNA] = COMPOUND_STRING(
        "Während es Träume frisst, stößt es Dunst\n"
        "aus. Bei fröhlichen Träumen ist dieser\n"
        "rosafarben, bei Alpträumen schwärzlich."),
    [SPECIES_MUSHARNA] = COMPOUND_STRING(
        "Es schlummert und träumt immerzu. Wenn\n"
        "es geweckt wird, bekommt es schlechte\n"
        "Laune. Deshalb sollte man es lieber in Ruhe\n"
        "lassen."),
    [SPECIES_PIDOVE] = COMPOUND_STRING(
        "Sie sind vergesslich und nicht besonders\n"
        "clever, aber da sie sehr zutraulich und\n"
        "fleißig sind, haben viele Trainer sie ins\n"
        "Herz geschlossen."),
    [SPECIES_TRANQUILL] = COMPOUND_STRING(
        "Es ist clever und hat ein gutes\n"
        "Gedächtnis. Anscheinend wird es von\n"
        "vielen Lieferanten als Partner\n"
        "ausgewählt."),
    [SPECIES_UNFEZANT] = COMPOUND_STRING(
        "Es ist schlau, aber auch sehr stolz. Seine\n"
        "Trainer genießen daher generell großen\n"
        "Respekt."),
    [SPECIES_BLITZLE] = COMPOUND_STRING(
        "Es bevorzugt Gebiete, in denen häufig\n"
        "Blitze einschlagen. Diese fängt es mit\n"
        "seiner Mähne, um ihre Energie in seinem\n"
        "Körper zu horten."),
    [SPECIES_ZEBSTRIKA] = COMPOUND_STRING(
        "Hören sie Donnergrollen, jagen sie in der\n"
        "Herde den Gewitterwolken hinterher,\n"
        "damit die Elezeba in ihren Reihen daraus\n"
        "Strom tanken können."),
    [SPECIES_ROGGENROLA] = COMPOUND_STRING(
        "Es bewegt sich stets auf Geräuschquellen\n"
        "zu. Dank seines Energiekerns fühlt es sich\n"
        "immer leicht warm an, wenn man es\n"
        "berührt."),
    [SPECIES_BOLDORE] = COMPOUND_STRING(
        "Es nimmt die Umgebung über akustische\n"
        "Reize wahr. Ärgerliche Störenfriede kann\n"
        "es verfolgen, ohne sich ihnen zuwenden zu\n"
        "müssen."),
    [SPECIES_GIGALITH] = COMPOUND_STRING(
        "Seine Energiekugeln können einen\n"
        "Lastwagen durch die Luft schleudern.\n"
        "Diese kann es aber nur bei schönem Wetter\n"
        "abfeuern."),
    [SPECIES_WOOBAT] = COMPOUND_STRING(
        "Es fliegt umher und sendet\n"
        "Ultraschallwellen aus, um Käfer-Pokémon\n"
        "aufzuspüren, welche ihm als Nahrung\n"
        "dienen."),
    [SPECIES_SWOOBAT] = COMPOUND_STRING(
        "Es wird in manchen Regionen für seine\n"
        "Nasenform verehrt, die angeblich Glück\n"
        "bringen soll."),
    [SPECIES_DRILBUR] = COMPOUND_STRING(
        "Es gräbt sich mit 50 km/h schnurstracks\n"
        "durch das Erdreich, indem es sich rapide\n"
        "um die eigene Achse dreht."),
    [SPECIES_EXCADRILL] = COMPOUND_STRING(
        "Es legt verworrene Baue 100 m unter der\n"
        "Erde an. Gelegentlich gräbt es auch Löcher\n"
        "in U-Bahn- Schächte."),
    [SPECIES_EXCADRILL_MEGA] = COMPOUND_STRING(
        "Legt es Arme und Kopf stromlinienförmig\n"
        "zusammen und dreht sich schnell, zerstört\n"
        "es alles."),
    [SPECIES_AUDINO] = COMPOUND_STRING(
        "Berührt es andere mit den Fühlern an\n"
        "seinen Ohren, erkennt es durch deren\n"
        "Herzschlag ihr körperliches und\n"
        "emotionales Befinden."),
    [SPECIES_AUDINO_MEGA] = COMPOUND_STRING(
        "Es sendet beruhigende Wellen aus. Wer\n"
        "seine zweiten Fühler berührt, fällt in\n"
        "tiefen Schlaf."),
    [SPECIES_TIMBURR] = COMPOUND_STRING(
        "Es kämpft, indem es einen Holzbalken\n"
        "schwingt. Fällt es ihm leicht, den\n"
        "schweren Balken zu tragen, ist seine\n"
        "Entwicklung nah."),
    [SPECIES_GURDURR] = COMPOUND_STRING(
        "Selbst wenn es von mehreren\n"
        "Profi-Wrestlern auf einmal angegriffen\n"
        "wird, lässt es dies dank seiner gestählten\n"
        "Muskeln kalt."),
    [SPECIES_CONKELDURR] = COMPOUND_STRING(
        "Anstatt sich auf seine Stärke zu\n"
        "verlassen, setzt es Attacken ein, bei\n"
        "denen es seine Betonpfeiler mithilfe der\n"
        "Zentrifugalkraft umherschwingt."),
    [SPECIES_TYMPOLE] = COMPOUND_STRING(
        "Es kommuniziert mit seinen Artgenossen\n"
        "über Schallwellen. Seine Warnrufe sind für\n"
        "Menschen und andere Pokémon nicht\n"
        "hörbar."),
    [SPECIES_PALPITOAD] = COMPOUND_STRING(
        "Gelegentlich singt es sehr schön. Je\n"
        "größer die Fortsätze an seinem Körper\n"
        "ausgebildet sind, desto ausgeprägter\n"
        "fällt sein Stimmumfang aus."),
    [SPECIES_SEISMITOAD] = COMPOUND_STRING(
        "Es erfreut sich großer Beliebtheit bei\n"
        "Senioren, seit bekannt wurde, dass sich\n"
        "seine vibrierenden Beulen zur\n"
        "Massagetherapie einsetzen lassen."),
    [SPECIES_THROH] = COMPOUND_STRING(
        "Es trainiert stets in Fünferrudeln. Wer\n"
        "beim Training nicht mithalten kann,\n"
        "entledigt sich seines Gürtels und\n"
        "verlässt das Rudel."),
    [SPECIES_SAWK] = COMPOUND_STRING(
        "Der Karateschlag eines perfekt\n"
        "durchtrainierten Karadonis’ hat genug\n"
        "Wucht, um selbst das Meer zu spalten."),
    [SPECIES_SEWADDLE] = COMPOUND_STRING(
        "Bei den Beulen auf seinem Kopf handelt es\n"
        "sich um Sinnesorgane. Begegnen sich zwei\n"
        "Strawickl, reiben sie diese zur Begrüßung\n"
        "aneinander."),
    [SPECIES_SWADLOON] = COMPOUND_STRING(
        "Es wickelt sich zum Schutz in Laub und\n"
        "scannt seine Umgebung, indem es mit den\n"
        "Blättern auf seinem Kopf die\n"
        "Luftbewegungen erfasst."),
    [SPECIES_LEAVANNY] = COMPOUND_STRING(
        "Matrifol schneidert Kleidung aus\n"
        "Blättern. Es ist friedfertig, doch wenn\n"
        "jemand es auf jüngere Pokémon abgesehen\n"
        "hat, kennt es kein Erbarmen."),
    [SPECIES_VENIPEDE] = COMPOUND_STRING(
        "Sein Biss injiziert ein starkes Gift, das\n"
        "selbst große Vogel-Pokémon, seine\n"
        "natürlichen Feinde, lähmt."),
    [SPECIES_WHIRLIPEDE] = COMPOUND_STRING(
        "Es wird von einem harten Panzer\n"
        "geschützt und greift seine Gegner an,\n"
        "indem es mit großer Wucht wie ein Rad in\n"
        "sie hineinrollt."),
    [SPECIES_SCOLIPEDE] = COMPOUND_STRING(
        "Es klemmt seine Beute zwischen den\n"
        "Krallen an seinem Hals ein und macht sie\n"
        "bewegungsunfähig. Mit einer Ladung Gift\n"
        "gibt es ihr den Rest."),
    [SPECIES_SCOLIPEDE_MEGA] = COMPOUND_STRING(
        "Sein tödliches Gift leuchtet schwach. Es\n"
        "benebelt seinen Geist und macht es noch\n"
        "bösartiger."),
    [SPECIES_COTTONEE] = COMPOUND_STRING(
        "Wird es angegriffen, verstreut es zur\n"
        "Täuschung Watte. Es flieht, während der\n"
        "Gegner nach dem wahren Waumboll sucht."),
    [SPECIES_WHIMSICOTT] = COMPOUND_STRING(
        "Über Luftzüge dringt es in Häuser ein,\n"
        "verstreut in allen Zimmern Watte und\n"
        "macht sich dann lächelnd davon."),
    [SPECIES_PETILIL] = COMPOUND_STRING(
        "Wenn man ab und zu seine Blätter\n"
        "schneidet, wächst sein Körper rund und\n"
        "prächtig heran."),
    [SPECIES_LILLIGANT] = COMPOUND_STRING(
        "Egal, wie viel Mühe und Geld investiert\n"
        "wird, sein Blumenschmuck ist wild\n"
        "gewachsen immer schöner als von\n"
        "Menschenhand gezüchtet."),
    [SPECIES_LILLIGANT_HISUI] = COMPOUND_STRING(
        "Seine kräftigen Beine kommen vom Leben\n"
        "in verschneiten Bergen. Sein Blütenduft\n"
        "macht Mut."),
    [SPECIES_BASCULIN_RED_STRIPED] = COMPOUND_STRING(
        "Es ist so brutal, dass man es “Rowdy des\n"
        "Flusses“ nennt. Dennoch wird es bisweilen\n"
        "von Pokémon wie Heerashai und Adebom als\n"
        "Beute gejagt."),
    [SPECIES_BASCULIN_BLUE_STRIPED] = COMPOUND_STRING(
        "Sie bilden Schwärme gleicher Farbe. Der\n"
        "größte Feind blauer Barschuft sind rote\n"
        "Schwärme."),
    [SPECIES_BASCULIN_WHITE_STRIPED] = COMPOUND_STRING(
        "Diese alte Form gleicht den anderen in\n"
        "vielem, ist aber viel sanfter."),
    [SPECIES_BASCULEGION_M] = COMPOUND_STRING(
        "Es verfügt über eine nahezu unheimliche\n"
        "Sprungkraft. Der Zorn von verstorbenen\n"
        "Artgenossen färbt seinen Körper rot."),
    [SPECIES_BASCULEGION_F] = COMPOUND_STRING(
        "Die Seelen seiner Gefährten umhüllen es\n"
        "und tragen es mühelos durch reißende\n"
        "Strömungen."),
    [SPECIES_SANDILE] = COMPOUND_STRING(
        "Während es sich durch den Sand gräbt,\n"
        "streckt es Nase und Augen hervor. Die\n"
        "schwarze Membran dient als Augenschutz."),
    [SPECIES_KROKOROK] = COMPOUND_STRING(
        "Dank der speziellen Membran um seine\n"
        "Augen nimmt es die Wärme von Objekten\n"
        "wahr und kann so seine Umgebung auch im\n"
        "Dunkeln sehen."),
    [SPECIES_KROOKODILE] = COMPOUND_STRING(
        "Hat es seine Beute erblickt, gibt es kein\n"
        "Entrinnen mehr. Sein mächtiger Kiefer\n"
        "knackt selbst Karosserien."),
    [SPECIES_DARUMAKA] = COMPOUND_STRING(
        "Während es schläft, lässt es sich nicht\n"
        "mal mit Gewalt umstoßen. Aus diesem\n"
        "Grund ist es ein beliebtes Motiv für\n"
        "Glücksbringer."),
    [SPECIES_DARMANITAN_STANDARD] = COMPOUND_STRING(
        "Je heißer das Feuer in ihm brennt, desto\n"
        "mehr Kraft steht ihm zur Verfügung. Seine\n"
        "innere Temperatur erreicht mitunter mehr\n"
        "als 1 400 ºC."),
    [SPECIES_DARMANITAN_ZEN] = COMPOUND_STRING(
        "Verletzt, verharrt es reglos wie Stein und\n"
        "meditiert, um Geist und Seele zu schärfen."),
    [SPECIES_DARUMAKA_GALAR] = COMPOUND_STRING(
        "Je kälter es ist, desto munterer wird es.\n"
        "Mit gefrorenem Atem formt es\n"
        "Schneebälle zum Spielen."),
    [SPECIES_DARMANITAN_GALAR_STANDARD] = COMPOUND_STRING(
        "Bei Schneesturm kommt es zu den\n"
        "Menschen. Im Schneeball auf dem Kopf\n"
        "verstaut es Futter."),
    [SPECIES_DARMANITAN_GALAR_ZEN] = COMPOUND_STRING(
        "Diese Form nimmt es im Zorn an. Es speit\n"
        "Flammen, bis seine Wut verraucht, selbst\n"
        "wenn es schmilzt."),
    [SPECIES_MARACTUS] = COMPOUND_STRING(
        "Es verstreut ein Mal im Jahr Samen, die\n"
        "jede Menge Nährstoffe enthalten und in\n"
        "der Wüste als kostbares Nahrungsmittel\n"
        "gelten."),
    [SPECIES_DWEBBLE] = COMPOUND_STRING(
        "Wenn es keinen Stein findet, der sich als\n"
        "Haus eignet, lässt es sich manchmal in den\n"
        "Öffnungen im Körper eines Hippoterus’\n"
        "nieder."),
    [SPECIES_CRUSTLE] = COMPOUND_STRING(
        "Seine kräftigen Scheren sind robuste\n"
        "Waffen. Sie sind hart genug, um selbst in\n"
        "den Schützern von Rihornior Risse zu\n"
        "hinterlassen."),
    [SPECIES_SCRAGGY] = COMPOUND_STRING(
        "Es nimmt eine Abwehrhaltung ein, indem es\n"
        "seine Haut bis zum Hals hochzieht. Da sie\n"
        "elastisch wie Gummi ist, nimmt es so\n"
        "weniger Schaden."),
    [SPECIES_SCRAFTY] = COMPOUND_STRING(
        "Es zieht seine abgeworfene Haut hoch, um\n"
        "so Schaden zu reduzieren, und kontert mit\n"
        "Tritten. Sein Ego entspricht der Größe\n"
        "seines Kamms."),
    [SPECIES_SCRAFTY_MEGA] = COMPOUND_STRING(
        "Durch die Mega-Entwicklung ist seine\n"
        "Haut weiß, zäh und geschmeidig.\n"
        "Rauflustig ist es noch immer."),
    [SPECIES_SIGILYPH] = COMPOUND_STRING(
        "In den Wüsten, in denen man Symvolara\n"
        "fliegen sieht, wurden Ruinen gefunden, die\n"
        "man für die Überreste einer Stadt aus\n"
        "uralten Zeiten hält."),
    [SPECIES_YAMASK] = COMPOUND_STRING(
        "Makabaja sind Seelen von Menschen aus\n"
        "uralten Zeiten, die zu Pokémon wurden. Sie\n"
        "suchen in Ruinen nach Leuten, die ihr\n"
        "Gesicht kennen."),
    [SPECIES_COFAGRIGUS] = COMPOUND_STRING(
        "Darstellungen von Echnatoll auf den\n"
        "Wänden alter Königsgräber sind ein\n"
        "Zeichen dafür, dass der dort begrabene\n"
        "Regent wohlhabend war."),
    [SPECIES_YAMASK_GALAR] = COMPOUND_STRING(
        "Eine Tontafel mit Fluchinschrift hat es\n"
        "besessen. Sie soll seine dunkle Kraft\n"
        "aufsaugen."),
    [SPECIES_RUNERIGUS] = COMPOUND_STRING(
        "Man sollte seinen schattenhaften Körper\n"
        "nicht berühren, sonst zeigt es einem die\n"
        "schauerlichen Erinnerungen, die in sein\n"
        "Bild eingraviert wurden."),
    [SPECIES_TIRTOUGA] = COMPOUND_STRING(
        "Man vermutet, Galapaflos sei der Vorfahr\n"
        "vieler Schildkröten-Pokémon. Es wurde\n"
        "aus einem urzeitlichen Fossil wieder zum\n"
        "Leben erweckt."),
    [SPECIES_CARRACOSTA] = COMPOUND_STRING(
        "Obwohl es sich außerhalb des Wassers\n"
        "langsamer fortbewegt, kommt es an Land,\n"
        "um nach Beute zu suchen."),
    [SPECIES_ARCHEN] = COMPOUND_STRING(
        "Flapteryx wird oft als Urahn der\n"
        "Vogel-Pokémon bezeichnet. Es lebte in\n"
        "Baumwipfeln und ernährte sich von Beeren\n"
        "und Käfer-Pokémon."),
    [SPECIES_ARCHEOPS] = COMPOUND_STRING(
        "Es konnte zwar auch fliegen, schien aber\n"
        "sehr viel geschickter darin zu sein, am\n"
        "Boden Jagd auf Beute zu machen."),
    [SPECIES_TRUBBISH] = COMPOUND_STRING(
        "Dieses Pokémon entstand durch eine\n"
        "chemische Reaktion zwischen\n"
        "Industrieabfällen und einer Mülltüte."),
    [SPECIES_GARBODOR] = COMPOUND_STRING(
        "Durch das Aufsaugen von Abfall erzeugt es\n"
        "in seinem Inneren völlig neue Formen von\n"
        "Giftgasen und Toxinen."),
    [SPECIES_GARBODOR_GMAX] = COMPOUND_STRING(
        "Es versprüht giftiges Gas aus Maul und\n"
        "Fingern. Das Gift dringt bis in die\n"
        "Knochen."),
    [SPECIES_ZORUA] = COMPOUND_STRING(
        "Es schützt sich vor Gefahren, indem es\n"
        "seine wahre Gestalt geheim hält und sich\n"
        "in Menschen oder andere Pokémon\n"
        "verwandelt."),
    [SPECIES_ZOROARK] = COMPOUND_STRING(
        "Es kann auf einen Schlag große Massen von\n"
        "Menschen täuschen und kreiert Illusionen,\n"
        "um sein Revier zu schützen."),
    [SPECIES_ZORUA_HISUI] = COMPOUND_STRING(
        "Es zieht Kraft aus Groll, der als Energie\n"
        "über seinem Kopf die Form von Feinden\n"
        "annimmt."),
    [SPECIES_ZOROARK_HISUI] = COMPOUND_STRING(
        "Ohne Rücksicht auf sich selbst greift es\n"
        "mit bitterer Energie an, die auch seinen\n"
        "Körper verletzt."),
    [SPECIES_MINCCINO] = COMPOUND_STRING(
        "Dieses Pokémon hat einen Putzfimmel. Es\n"
        "benutzt seinen Schweif als Staubwedel\n"
        "und fegt seinen Bau, bis alles picobello\n"
        "ist."),
    [SPECIES_CINCCINO] = COMPOUND_STRING(
        "Aus seinem Körper tritt besonders\n"
        "schmieriges Öl aus, das für Menschen, die\n"
        "unter trockener Haut leiden, von großem\n"
        "Nutzen ist."),
    [SPECIES_GOTHITA] = COMPOUND_STRING(
        "Die schleifenförmigen Fühler, mit denen\n"
        "es seine Psycho-Kräfte kontrolliert,\n"
        "sollte man nicht berühren, da es sonst\n"
        "heftig zu weinen beginnt."),
    [SPECIES_GOTHORITA] = COMPOUND_STRING(
        "Mit seinen Psycho-Kräften ordnet es\n"
        "Kieselsteine zu Sternbildern an. Manche\n"
        "Menschen glauben, es sei aus dem Weltall\n"
        "gekommen."),
    [SPECIES_GOTHITELLE] = COMPOUND_STRING(
        "Es betrachtet die Sterne, um in die\n"
        "Zukunft zu blicken. Da es das Ende aller\n"
        "Dinge kennt, verhält es sich etwas\n"
        "distanziert."),
    [SPECIES_SOLOSIS] = COMPOUND_STRING(
        "Es wehrt Angreifer ab, indem es\n"
        "Psycho-Kräfte freisetzt. Mit Artgenossen\n"
        "kommuniziert es telepathisch."),
    [SPECIES_DUOSION] = COMPOUND_STRING(
        "Kommen beide Hälften seines gespaltenen\n"
        "Denkapparates auf dieselbe Idee,\n"
        "entfesselt sich seine volle Kraft."),
    [SPECIES_REUNICLUS] = COMPOUND_STRING(
        "Fassen sich Zytomega bei den Händen,\n"
        "verbinden sich ihre Denkapparate zu einem\n"
        "Netzwerk und ihre Psycho-Kräfte werden\n"
        "verstärkt."),
    [SPECIES_DUCKLETT] = COMPOUND_STRING(
        "Auf der Suche nach Torfmoos, seiner\n"
        "Nahrung, schwimmt es tief unten in\n"
        "Teichen umher und stählt so seinen\n"
        "Körper."),
    [SPECIES_SWANNA] = COMPOUND_STRING(
        "Der bezaubernde Tanz, den dieses Pokémon\n"
        "bei Dämmerung aufführt, soll schon vielen\n"
        "Künstlern als Inspiration gedient haben."),
    [SPECIES_VANILLITE] = COMPOUND_STRING(
        "Es entstand angeblich aus einem\n"
        "Eiszapfen und speit -50 ºC kalte Luft aus,\n"
        "um die Umgebung auf seine\n"
        "Wohlfühltemperatur abzukühlen."),
    [SPECIES_VANILLISH] = COMPOUND_STRING(
        "Es produziert Eiskörner, indem es die Luft\n"
        "um sich herum abkühlt, und friert mit\n"
        "diesen seine Gegner ein."),
    [SPECIES_VANILLUXE] = COMPOUND_STRING(
        "Wenn seine beiden Köpfe gleichzeitig in\n"
        "Rage geraten, stößt sein Horn heftige\n"
        "Eisböen aus und alles in seiner Umgebung\n"
        "versinkt im Schnee."),
    [SPECIES_DEERLING_SPRING] = COMPOUND_STRING(
        "Es sieht zwar niedlich aus, frisst aber\n"
        "gerne junge Pflanzentriebe. Bei\n"
        "Landwirten ist es daher nicht sehr\n"
        "beliebt."),
    [SPECIES_DEERLING_SUMMER] = COMPOUND_STRING(
        "Um es von ihren Feldern fernzuhalten,\n"
        "lassen Bauern Wolwerock Wache stehen."),
    [SPECIES_DEERLING_AUTUMN] = COMPOUND_STRING(
        "Sein Duft ändert sich mit den\n"
        "Jahreszeiten. In dieser Form duftet es\n"
        "sanft und süß."),
    [SPECIES_DEERLING_WINTER] = COMPOUND_STRING(
        "Sein Duft ändert sich mit den\n"
        "Jahreszeiten. In der Winterform riecht es\n"
        "kaum."),
    [SPECIES_SAWSBUCK_SPRING] = COMPOUND_STRING(
        "Dieses Pokémon hat viele Bewunderer. Es\n"
        "wird als umso schöner empfunden, je\n"
        "blasser die rosafarbenen Blüten auf\n"
        "seinen Hörnern blühen."),
    [SPECIES_SAWSBUCK_SUMMER] = COMPOUND_STRING(
        "Je dicker und größer Äste und Blätter am\n"
        "Geweih, desto majestätischer gilt es."),
    [SPECIES_SAWSBUCK_AUTUMN] = COMPOUND_STRING(
        "In der Herbstform ist es sehr reizbar. Die\n"
        "Männchen streiten unablässig."),
    [SPECIES_SAWSBUCK_WINTER] = COMPOUND_STRING(
        "Es hat viele Fans, doch gerade diese\n"
        "Winterform ist nicht sehr beliebt."),
    [SPECIES_EMOLGA] = COMPOUND_STRING(
        "Den Strom, den es in seinen Backentaschen\n"
        "erzeugt, speichert es auf den Innenseiten\n"
        "seiner Membranen. Beim Gleiten entlädt es\n"
        "ihn wieder."),
    [SPECIES_KARRABLAST] = COMPOUND_STRING(
        "Es nutzt die Flüssigkeit aus seinem Mund,\n"
        "um die Muschel von Schnuthelm\n"
        "aufzulösen. Dann verspeist es den Inhalt."),
    [SPECIES_ESCAVALIER] = COMPOUND_STRING(
        "Es greift Gegner mit seinen Lanzen an. Auf\n"
        "einem berühmten Gemälde ist ein Duell\n"
        "zwischen ihm und Lauchzelot zu sehen."),
    [SPECIES_FOONGUS] = COMPOUND_STRING(
        "Tarnpignon hält sich gerne an feuchten\n"
        "Orten auf. Herannahende Feinde\n"
        "verscheucht es, indem es sie mit\n"
        "Giftsporen besprüht."),
    [SPECIES_AMOONGUSS] = COMPOUND_STRING(
        "Hutsassa imitiert Pokébälle, aber ob es\n"
        "damit auch andere Pokémon täuschen kann,\n"
        "ist unklar."),
    [SPECIES_FRILLISH] = COMPOUND_STRING(
        "Einer Sage nach sind Quabbel in\n"
        "Wirklichkeit Bewohner einer uralten, im\n"
        "Meer versunkenen Stadt, die zu Pokémon\n"
        "wurden."),
    [SPECIES_JELLICENT] = COMPOUND_STRING(
        "Bei Vollmond treiben Apoquallyp in\n"
        "Schwärmen an die Meeresoberfläche und\n"
        "lauern dort ihrer Beute auf."),
    [SPECIES_ALOMOMOLA] = COMPOUND_STRING(
        "Es treibt durch den Ozean. Um Mamolida\n"
        "versammeln sich stets viele\n"
        "Wasser-Pokémon."),
    [SPECIES_JOLTIK] = COMPOUND_STRING(
        "Da es selbst keinen Strom erzeugen kann,\n"
        "heftet es sich an größere Pokémon, um\n"
        "ihnen statische Elektrizität abzusaugen."),
    [SPECIES_GALVANTULA] = COMPOUND_STRING(
        "Wird es angegriffen, spuckt es mit vielen\n"
        "elektrisch geladenen Fäden um sich und\n"
        "baut sich eine Elektrobarriere."),
    [SPECIES_FERROSEED] = COMPOUND_STRING(
        "Es fühlt sich in moosbewachsenen Höhlen\n"
        "wohl. Die im Moos enthaltenen Enzyme\n"
        "lassen seine Stacheln besonders groß und\n"
        "kräftig werden."),
    [SPECIES_FERROTHORN] = COMPOUND_STRING(
        "Seine Dornen sind härter als Stahl. Es\n"
        "bewegt sich fort, indem es seine\n"
        "dornengespickten Schlingen in Felswänden\n"
        "verhakt und sich vorwärtszieht."),
    [SPECIES_KLINK] = COMPOUND_STRING(
        "Man sagt, dass vor langer Zeit ein Mensch\n"
        "das Zahnrad erfand, weil er so von der\n"
        "Begegnung mit diesem Pokémon inspiriert\n"
        "wurde."),
    [SPECIES_KLANG] = COMPOUND_STRING(
        "Da es symbolisch für die Industriebranche\n"
        "steht, ist es im Logo unzähliger Firmen\n"
        "Galars abgebildet."),
    [SPECIES_KLINKLANG] = COMPOUND_STRING(
        "Dieses Pokémon besteht aus drei schnell\n"
        "rotierenden Zahnrädern. Das neue dritte\n"
        "Rad mit den Stacheln ist unbelebt."),
    [SPECIES_TYNAMO] = COMPOUND_STRING(
        "Da sie alleine nur geringe Mengen an\n"
        "Elektrizität erzeugen, sammeln sie sich in\n"
        "Schwärmen, um mächtige Stromsalven\n"
        "abzufeuern."),
    [SPECIES_EELEKTRIK] = COMPOUND_STRING(
        "Es umschlingt seine Gegner und lähmt sie,\n"
        "indem es an seinen runden Flecken Strom\n"
        "entlädt. Dann beißt es mit Wucht zu."),
    [SPECIES_EELEKTROSS] = COMPOUND_STRING(
        "Mit seinem Saugnapfmaul heftet es sich\n"
        "an seiner Beute fest und versetzt ihr über\n"
        "seine Fangzähne Stromschläge."),
    [SPECIES_EELEKTROSS_MEGA] = COMPOUND_STRING(
        "Es erzeugt zehnmal mehr Strom als zuvor\n"
        "und entlädt ihn über ein falsches Ampedin\n"
        "aus Schleim."),
    [SPECIES_ELGYEM] = COMPOUND_STRING(
        "Ein Pokémon, das vor 50 Jahren entdeckt\n"
        "wurde. Sein hochentwickeltes Gehirn\n"
        "verleiht ihm Psycho-Kräfte."),
    [SPECIES_BEHEEYEM] = COMPOUND_STRING(
        "Es kann die Gedanken anderer\n"
        "manipulieren. Manchmal wird es dabei\n"
        "beobachtet, wie es über Weizenfelder\n"
        "gleitet."),
    [SPECIES_LITWICK] = COMPOUND_STRING(
        "Es entfacht eine Flamme, die brennt,\n"
        "indem sie die Lebensenergie von Menschen\n"
        "und Pokémon absorbiert."),
    [SPECIES_LAMPENT] = COMPOUND_STRING(
        "Es erscheint im Augenblick des Todes und\n"
        "verschlingt die Seele des Verblichenen,\n"
        "sofort nachdem sie den Körper verlassen\n"
        "hat."),
    [SPECIES_CHANDELURE] = COMPOUND_STRING(
        "Es entzieht und verbrennt die Seele eines\n"
        "jeden, der von seinen Flammen eingehüllt\n"
        "wird, und hinterlässt nur eine leere Hülle."),
    [SPECIES_CHANDELURE_MEGA] = COMPOUND_STRING(
        "Eines seiner Augen ist ein Fenster ins\n"
        "Jenseits. Es zieht Hass an und verwandelt\n"
        "ihn in Kraft."),
    [SPECIES_AXEW] = COMPOUND_STRING(
        "Sind an Felsen oder Bäumen eigenartige\n"
        "Zahnabdrücke zu finden, lebt\n"
        "wahrscheinlich ein Milza in der Nähe."),
    [SPECIES_FRAXURE] = COMPOUND_STRING(
        "Mit seinen dicken Stoßzähnen zerteilt es\n"
        "seine Beute säuberlich. Einen Teil frisst\n"
        "es sofort, den Rest hebt es sich für\n"
        "später auf."),
    [SPECIES_HAXORUS] = COMPOUND_STRING(
        "Die Stoßzähne, mit denen es Feinde\n"
        "überwältigt, sind so scharf, dass sie\n"
        "Hochspannungsmasten mit einem Streich\n"
        "zerteilen. Sie sind sein ganzer Stolz."),
    [SPECIES_CUBCHOO] = COMPOUND_STRING(
        "Man sollte sich in Acht nehmen, wenn es\n"
        "niesen muss. Bekommt man den eisigen\n"
        "Nasenschleim ab, führt das zu\n"
        "Frostbeulen."),
    [SPECIES_BEARTIC] = COMPOUND_STRING(
        "Im Norden wird es als der “Weiße Dämon“\n"
        "gefürchtet. Mit seinen eisigen Klauen und\n"
        "Fangzähnen fällt es seine Beute an."),
    [SPECIES_CRYOGONAL] = COMPOUND_STRING(
        "Dieses Pokémon nutzt seine Ketten aus\n"
        "Eis, um Gegner zu umschlingen und sie auf\n"
        "der Stelle gefrieren zu lassen."),
    [SPECIES_SHELMET] = COMPOUND_STRING(
        "Sein Körper reagiert unerklärlicherweise\n"
        "auf Elektrizität. Es heißt, die\n"
        "Anwesenheit von Laukaps löse bei ihm die\n"
        "Entwicklung aus."),
    [SPECIES_ACCELGOR] = COMPOUND_STRING(
        "Seit es seine Muschel abgestreift hat, ist\n"
        "es viel leichter und agiler. Es umhüllt sich\n"
        "mit einer Schleimhaut, die es vor dem\n"
        "Austrocknen schützt."),
    [SPECIES_STUNFISK] = COMPOUND_STRING(
        "Es vergräbt sich im Morast der\n"
        "Meeresküste und lauert auf Beute. Wird es\n"
        "von dieser gestreift, lähmt es sie mit\n"
        "Strom."),
    [SPECIES_STUNFISK_GALAR] = COMPOUND_STRING(
        "Im Schlamm lockt es Beute mit seinen\n"
        "Lippen an. Kommt sie nah, schnappen seine\n"
        "Stahlflossen zu."),
    [SPECIES_MIENFOO] = COMPOUND_STRING(
        "Mit seiner Gruppe zieht es sich tief in die\n"
        "Berge zurück, um dort zu trainieren. Jede\n"
        "der Gruppen entwickelt eigene Schlag- und\n"
        "Tritt-Techniken."),
    [SPECIES_MIENSHAO] = COMPOUND_STRING(
        "Niemand kann es aufhalten, wenn es das\n"
        "Fell an seinen Armen geschickt wie\n"
        "Peitschen einsetzt, um eine Angriffsserie\n"
        "zu starten."),
    [SPECIES_DRUDDIGON] = COMPOUND_STRING(
        "Shardrago ist grausam und gerissen. Es\n"
        "nimmt die selbstgegrabenen Höhlen\n"
        "anderer Pokémon ein, um sie zu seinem\n"
        "Unterschlupf zu machen."),
    [SPECIES_GOLETT] = COMPOUND_STRING(
        "Es wird seit uralten Zeiten durch eine\n"
        "Energie rätselhaften Ursprungs\n"
        "angetrieben. Manche gehen davon aus,\n"
        "dass diese bald erschöpft ist."),
    [SPECIES_GOLURK] = COMPOUND_STRING(
        "Ein uraltes Volk erschuf es als Hüter von\n"
        "Pokémon und Menschen. Es wird durch eine\n"
        "rätselhafte Energie angetrieben."),
    [SPECIES_GOLURK_MEGA] = COMPOUND_STRING(
        "Die Mega-Entwicklung hat die Energie in\n"
        "seinem Inneren angeregt. Es könnte\n"
        "jederzeit explodieren."),
    [SPECIES_PAWNIARD] = COMPOUND_STRING(
        "Nach jedem Kampf pflegt es seine Klingen\n"
        "sorgfältig mit seinem Lieblingswetzstein.\n"
        "Schartige Klingen könnten seinen Tod\n"
        "bedeuten."),
    [SPECIES_BISHARP] = COMPOUND_STRING(
        "Mit den scharfen Klingen an seinem Körper\n"
        "hackt es Gegner gnadenlos in Stücke. Um\n"
        "den Sieg zu erringen, ist ihm jedes Mittel\n"
        "recht."),
    [SPECIES_KINGAMBIT] = COMPOUND_STRING(
        "Es führt eine große Armee in den Kampf. Da\n"
        "es jedoch kein guter Stratege ist, muss es\n"
        "sich letztendlich auf rohe Gewalt\n"
        "verlassen."),
    [SPECIES_BOUFFALANT] = COMPOUND_STRING(
        "Es lebt in Gruppen von circa 20\n"
        "Artgenossen. Verrät ein Bisofank seine\n"
        "Herde, fällt ihm aus unbekannten Gründen\n"
        "das Fell am Kopf aus."),
    [SPECIES_RUFFLET] = COMPOUND_STRING(
        "Mit seinen scharfen Fängen packt es seine\n"
        "Beute und pickt danach. Generell ist es\n"
        "ein Fleischfresser, es isst aber auch\n"
        "Beeren."),
    [SPECIES_BRAVIARY] = COMPOUND_STRING(
        "Ein tapferer Krieger der Lüfte, der für\n"
        "seine Kameraden ohne Rücksicht auf\n"
        "eigene Verletzungen immer weiterkämpft."),
    [SPECIES_BRAVIARY_HISUI] = COMPOUND_STRING(
        "Mit markerschütterndem Kampfschrei\n"
        "geht dieser riesige, wilde Vogel auf die\n"
        "Jagd."),
    [SPECIES_VULLABY] = COMPOUND_STRING(
        "Durch seinen ständigen Appetit hat\n"
        "Skallyk fortlaufend Wachstumsschübe.\n"
        "Deshalb muss es seine Schädelwindel\n"
        "immerzu auswechseln."),
    [SPECIES_MANDIBUZZ] = COMPOUND_STRING(
        "Aus der Luft überblickt Grypheldis das\n"
        "Areal und stürzt sich auf geschwächte\n"
        "Beute. Es hat die Angewohnheit, sich mit\n"
        "Knochen zu schmücken."),
    [SPECIES_HEATMOR] = COMPOUND_STRING(
        "Es nutzt eine Flamme als Zunge. Damit\n"
        "bringt es die Panzer von Fermicula zum\n"
        "Schmelzen und verspeist im Anschluss ihr\n"
        "Inneres."),
    [SPECIES_DURANT] = COMPOUND_STRING(
        "Ihre mächtigen Kiefer können Felsen\n"
        "zerbeißen. Sie rotten sich zu Gruppen\n"
        "zusammen, um ihre Eier vor Sanaconda zu\n"
        "beschützen."),
    [SPECIES_DEINO] = COMPOUND_STRING(
        "Kapuno lebt in den Tiefen von Höhlen. Da\n"
        "es dort kaum Nahrung gibt, beißt es alles,\n"
        "was sich bewegt, und versucht es zu\n"
        "fressen."),
    [SPECIES_ZWEILOUS] = COMPOUND_STRING(
        "Seine beiden Köpfe haben\n"
        "unterschiedliche Vorlieben. Da sie sich\n"
        "ständig bekämpfen, werden sie auch ohne\n"
        "die Hilfe anderer stärker."),
    [SPECIES_HYDREIGON] = COMPOUND_STRING(
        "Man sagt, es sei so gewalttätig geworden,\n"
        "da die Menschen es einst als Verkörperung\n"
        "des Bösen verabscheuten und es ohne\n"
        "Unterlass angriffen."),
    [SPECIES_LARVESTA] = COMPOUND_STRING(
        "Vor langer Zeit wurde es zwar als Bote der\n"
        "Sonne verehrt, aber da es öfter\n"
        "Waldbrände verursachte, hüteten sich die\n"
        "Leute auch vor ihm."),
    [SPECIES_VOLCARONA] = COMPOUND_STRING(
        "Es verstreut glühenden Flügelstaub. Doch\n"
        "noch gefährlicher als dessen Hitze ist der\n"
        "Umstand, dass er der Umgebung den\n"
        "Sauerstoff entzieht."),
    [SPECIES_COBALION] = COMPOUND_STRING(
        "Kobalium ist der geborene Anführer.\n"
        "Selbst die gefährlichsten Gegner\n"
        "unterwerfen sich ihm."),
    [SPECIES_TERRAKION] = COMPOUND_STRING(
        "Eine Legende aus der Einall-Region\n"
        "handelt davon, wie sich Terrakium gegen\n"
        "die Menschen stellte, um die Pokémon zu\n"
        "beschützen."),
    [SPECIES_VIRIZION] = COMPOUND_STRING(
        "Es täuscht seine Gegner mit flinken\n"
        "Bewegungen, um sie dann blitzartig\n"
        "anzugreifen und ohne jede Gnade mit\n"
        "seinen Hörnern aufzuschlitzen."),
    [SPECIES_TORNADUS_INCARNATE] = COMPOUND_STRING(
        "Mit der Energie aus seiner Rute erzeugt es\n"
        "wilde Stürme, die stark genug sind, um\n"
        "ganze Wohnhäuser davonzuwehen."),
    [SPECIES_TORNADUS_THERIAN] = COMPOUND_STRING(
        "Ein Beispiel für einen Formwechsel. In\n"
        "dieser Form wurde es beim Überqueren des\n"
        "Meeres gesichtet."),
    [SPECIES_THUNDURUS_INCARNATE] = COMPOUND_STRING(
        "Seit Urzeiten soll es mit Blitzgewittern\n"
        "gegen seinen Erzfeind Boreos zu Felde\n"
        "ziehen. Seine Blitze bohren sich ins\n"
        "Erdreich und bereichern den Boden."),
    [SPECIES_THUNDURUS_THERIAN] = COMPOUND_STRING(
        "Mit den Kugeln an seinem Schweif lässt es\n"
        "verheerende Blitze auf seine Gegner\n"
        "niederprasseln."),
    [SPECIES_RESHIRAM] = COMPOUND_STRING(
        "Alte Mythen warnen, dass es alle Welt in\n"
        "Brand setzen wird, wenn die Menschen die\n"
        "Wirklichkeit missachten und der Gier\n"
        "verfallen."),
    [SPECIES_ZEKROM] = COMPOUND_STRING(
        "Viele Mythen besingen den Donner, mit dem\n"
        "es die Welt vernichten wird, wenn die\n"
        "Menschen den Sinn für die Gerechtigkeit\n"
        "verlieren."),
    [SPECIES_LANDORUS_INCARNATE] = COMPOUND_STRING(
        "Seine aus Wind und Donner gewonnene\n"
        "Energie sorgt für reiche Ernten, da sie\n"
        "den Boden mit Nährstoffen anreichert."),
    [SPECIES_LANDORUS_THERIAN] = COMPOUND_STRING(
        "In dieser Form fliegt es über das Land und\n"
        "schenkt reiche Ernten. Die Menschen\n"
        "verehren es."),
    [SPECIES_KYUREM] = COMPOUND_STRING(
        "Es erzeugt Kälteenergie, mit der es seinen\n"
        "Körper gefroren hält. Damit verfolgt es\n"
        "offenbar das Ziel, seine Zellstruktur zu\n"
        "stabilisieren."),
    [SPECIES_KYUREM_WHITE] = COMPOUND_STRING(
        "Ähnliche Gene ließen Kyurem Reshiram\n"
        "aufnehmen. Nun beherrscht es Feuer und\n"
        "Eis."),
    [SPECIES_KYUREM_BLACK] = COMPOUND_STRING(
        "Ähnliche Gene ließen Kyurem Zekrom\n"
        "aufnehmen. Nun beherrscht es Strom und\n"
        "Eis."),
    [SPECIES_KELDEO_ORDINARY] = COMPOUND_STRING(
        "Man sagt, wenn Keldeo schwere Kämpfe\n"
        "übersteht und das Horn an seiner Stirn\n"
        "stärker wird, erwache irgendwann seine\n"
        "wahre Kraft."),
    [SPECIES_KELDEO_RESOLUTE] = COMPOUND_STRING(
        "Seine verborgene Kraft umhüllt nun sein\n"
        "Horn und macht es zu einem Schwert, das\n"
        "alles schneidet."),
    [SPECIES_MELOETTA_ARIA] = COMPOUND_STRING(
        "Wer die Melodie hört, die es in einer\n"
        "speziellen Stimmlage von sich gibt, steht\n"
        "voll in seinem Bann."),
    [SPECIES_MELOETTA_PIROUETTE] = COMPOUND_STRING(
        "Seine Melodien werden mit einer\n"
        "besonderen Stimme gesungen, die die\n"
        "Gefühle der Zuhörer lenkt."),
    [SPECIES_CHESPIN] = COMPOUND_STRING(
        "Konzentriert es seine Kraft auf die sonst\n"
        "weichen Stacheln auf seinem Kopf, werden\n"
        "diese scharf und hart genug, um damit\n"
        "Steine zu durchbohren."),
    [SPECIES_QUILLADIN] = COMPOUND_STRING(
        "Sie stärken ihren Unterleib, indem sie sich\n"
        "gegenseitig anrempeln. Sie sind sehr\n"
        "freundlich und würden niemals einen\n"
        "Streit anfangen."),
    [SPECIES_CHESNAUGHT] = COMPOUND_STRING(
        "Es ist so stark, dass es selbst 50 t\n"
        "schwere Panzer umkippen kann. Es schützt\n"
        "Kameraden, indem es sich ihnen als Schild\n"
        "anbietet."),
    [SPECIES_CHESNAUGHT_MEGA] = COMPOUND_STRING(
        "Es hat eine verstärkte Rüstung und den\n"
        "Willen, um jeden Preis zu schützen. Beides\n"
        "ist enorm."),
    [SPECIES_FENNEKIN] = COMPOUND_STRING(
        "Zweige sind ein Snack für Fynx. Wenn es\n"
        "auf ihnen herumkaut, fasst es den Mut,\n"
        "sich starken Gegnern entgegenzustellen."),
    [SPECIES_BRAIXEN] = COMPOUND_STRING(
        "In seinem Schweif steckt ein Zweig, den\n"
        "es mit der Reibungswärme seiner\n"
        "Schweifhaare anzündet, um zu kämpfen."),
    [SPECIES_DELPHOX] = COMPOUND_STRING(
        "Mit der Flamme an der Spitze seines\n"
        "Stabes zeichnet es Brandspuren auf den\n"
        "Boden. Früher haben Menschen daraus\n"
        "Weissagungen gelesen."),
    [SPECIES_DELPHOX_MEGA] = COMPOUND_STRING(
        "Mit flammenden Zweigen blendet es\n"
        "Gegner, bevor es sie mit einem riesigen\n"
        "Feuerball verbrennt."),
    [SPECIES_FROAKIE] = COMPOUND_STRING(
        "Es schützt seine Haut mit feinen Blasen,\n"
        "die den Körper umhüllen. Obwohl es sich\n"
        "sorglos gibt, hat es die Umgebung stets\n"
        "aufmerksam im Auge."),
    [SPECIES_FROGADIER] = COMPOUND_STRING(
        "Seine Flinkheit sucht ihresgleichen. Es\n"
        "kann einen über 600 m hohen Turm\n"
        "innerhalb einer Minute erklimmen."),
    [SPECIES_GRENINJA_MEGA] = COMPOUND_STRING(
        "Es stellt Wurfsterne aus komprimiertem\n"
        "Wasser her, die durch ihre hohe\n"
        "Drehgeschwindigkeit beim Werfen sogar\n"
        "Metall durchtrennen."),
    [SPECIES_BUNNELBY] = COMPOUND_STRING(
        "Mit seinen großen Ohren schaufelt es sich\n"
        "einen Bau. Es kann die ganze Nacht ohne\n"
        "Pause durchschaufeln."),
    [SPECIES_DIGGERSBY] = COMPOUND_STRING(
        "Seine großen Ohren besitzen die Kraft,\n"
        "über eine Tonne schwere Felsen mühelos\n"
        "hochzuheben. Auf Baustellen ist es\n"
        "deshalb eine große Hilfe."),
    [SPECIES_FLETCHLING] = COMPOUND_STRING(
        "Sein Zwitschern ist wunderschön, aber\n"
        "wenn Gegner sein Revier betreten, kennt\n"
        "es keine Gnade."),
    [SPECIES_FLETCHINDER] = COMPOUND_STRING(
        "Je mehr sich der Flammensack in seinem\n"
        "Bauch aufheizt, desto schneller kann es\n"
        "fliegen. Bis es zur Zündung kommt, dauert\n"
        "es jedoch eine Weile."),
    [SPECIES_TALONFLAME] = COMPOUND_STRING(
        "Verspürt es Aufregung in einem harten\n"
        "Kampf, sprüht es im Flug aus den\n"
        "Zwischenräumen seines Gefieders Funken."),
    [SPECIES_VIVILLON_ICY_SNOW] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus eisigen\n"
        "Ländern. Im Kampf verstreut es giftige\n"
        "Schuppen."),
    [SPECIES_VIVILLON_POLAR] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus\n"
        "verschneiten Ländern. Im Kampf verstreut\n"
        "es giftige Schuppen."),
    [SPECIES_VIVILLON_TUNDRA] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus sehr\n"
        "kalten Ländern. Im Kampf verstreut es\n"
        "giftige Schuppen."),
    [SPECIES_VIVILLON_CONTINENTAL] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus weiten\n"
        "Ländern. Im Kampf verstreut es giftige\n"
        "Schuppen."),
    [SPECIES_VIVILLON_GARDEN] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus grünen\n"
        "Ländern. Im Kampf verstreut es giftige\n"
        "Schuppen."),
    [SPECIES_VIVILLON_ELEGANT] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus Ländern\n"
        "mit klaren Jahreszeiten. Im Kampf\n"
        "verstreut es giftige Schuppen."),
    [SPECIES_VIVILLON_MEADOW] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus\n"
        "blühenden Ländern. Im Kampf verstreut es\n"
        "giftige Schuppen."),
    [SPECIES_VIVILLON_MODERN] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus\n"
        "sonnigen Ländern. Im Kampf verstreut es\n"
        "giftige Schuppen."),
    [SPECIES_VIVILLON_MARINE] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus Ländern\n"
        "mit Meeresbrise. Im Kampf verstreut es\n"
        "giftige Schuppen."),
    [SPECIES_VIVILLON_ARCHIPELAGO] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus\n"
        "Gegenden mit vielen Inseln. Im Kampf\n"
        "verstreut es giftige Schuppen."),
    [SPECIES_VIVILLON_HIGH_PLAINS] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus\n"
        "regenarmen Ländern. Im Kampf verstreut\n"
        "es giftige Schuppen."),
    [SPECIES_VIVILLON_SANDSTORM] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus\n"
        "trockenen Ländern. Im Kampf verstreut es\n"
        "giftige Schuppen."),
    [SPECIES_VIVILLON_RIVER] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus Ländern\n"
        "mit großen Flüssen. Im Kampf verstreut\n"
        "es giftige Schuppen."),
    [SPECIES_VIVILLON_MONSOON] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus Ländern\n"
        "mit starkem Regen. Im Kampf verstreut es\n"
        "giftige Schuppen."),
    [SPECIES_VIVILLON_SAVANNA] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus\n"
        "tropischen Ländern. Im Kampf verstreut\n"
        "es giftige Schuppen."),
    [SPECIES_VIVILLON_SUN] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus\n"
        "lichtdurchfluteten Ländern. Im Kampf\n"
        "verstreut es giftige Schuppen."),
    [SPECIES_VIVILLON_OCEAN] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus Ländern\n"
        "ewigen Sommers. Im Kampf verstreut es\n"
        "giftige Schuppen."),
    [SPECIES_VIVILLON_JUNGLE] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus\n"
        "Regenwäldern. Im Kampf verstreut es\n"
        "giftige Schuppen."),
    [SPECIES_VIVILLON_FANCY] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus einem\n"
        "geheimnisvollen Land. Im Kampf verstreut\n"
        "es giftige Schuppen."),
    [SPECIES_VIVILLON_POKEBALL] = COMPOUND_STRING(
        "Sein Muster hängt vom Klima seiner\n"
        "Heimat ab. Diese Form stammt aus einem\n"
        "besonderen Land. Im Kampf verstreut es\n"
        "giftige Schuppen."),
    [SPECIES_LITLEO] = COMPOUND_STRING(
        "Um stärker zu werden, verlassen sie ihr\n"
        "Rudel und leben allein. Sie sind sehr\n"
        "hitzköpfig und streitlustig."),
    [SPECIES_PYROAR] = COMPOUND_STRING(
        "Das Männchen mit der prächtigsten\n"
        "Feuermähne führt das Rudel an."),
    [SPECIES_PYROAR_MEGA] = COMPOUND_STRING(
        "Es speit über 10.000 Grad heiße Flammen\n"
        "und schwingt seine lodernde Mähne, um\n"
        "Freunde zu schützen."),
    [SPECIES_FLABEBE_RED] = COMPOUND_STRING(
        "Es reitet auf einer roten Blume. Gleich\n"
        "nach der Geburt sucht es fliegend nach\n"
        "einer Lieblingsblume."),
    [SPECIES_FLABEBE_YELLOW] = COMPOUND_STRING(
        "Es nutzt die verborgene Kraft der Blumen\n"
        "für seine Attacken. Gelbe Blumen mag es\n"
        "besonders."),
    [SPECIES_FLABEBE_ORANGE] = COMPOUND_STRING(
        "Es erhält Kraft von Blumen und gibt ihnen\n"
        "Energie zurück. Orange Blumen mag es am\n"
        "liebsten."),
    [SPECIES_FLABEBE_BLUE] = COMPOUND_STRING(
        "Blaue Blumen mag es am liebsten. Mit der\n"
        "Kraft seiner Blume schwebt es leicht\n"
        "durch die Luft."),
    [SPECIES_FLABEBE_WHITE] = COMPOUND_STRING(
        "Über rote Farbwellenlängen lässt es\n"
        "Blumen seine Energie zukommen, um diesen\n"
        "so ihr volles Potenzial zu entlocken."),
    [SPECIES_FLOETTE_RED] = COMPOUND_STRING(
        "Mit rotem Licht schenkt es Blumen seine\n"
        "Energie und weckt ihre verborgene Kraft."),
    [SPECIES_FLOETTE_YELLOW] = COMPOUND_STRING(
        "Es weckt die Kraft gelber Blumen und\n"
        "nutzt sie als Attacken, um sich zu\n"
        "schützen."),
    [SPECIES_FLOETTE_ORANGE] = COMPOUND_STRING(
        "Im Einklang mit orangen Blumen kann es\n"
        "mehr Kraft wecken als mit Blumen anderer\n"
        "Farben."),
    [SPECIES_FLOETTE_BLUE] = COMPOUND_STRING(
        "Findet es welkende Pflanzen, bringt es sie\n"
        "in sein Revier und pflegt sie."),
    [SPECIES_FLOETTE_WHITE] = COMPOUND_STRING(
        "Wer ein Blumenbeet zerstört, wird\n"
        "gnadenlos angegriffen. Weiße Blumen\n"
        "pflegt es besonders gut."),
    [SPECIES_FLOETTE_ETERNAL] = COMPOUND_STRING(
        "Es heißt, die von ihm angelegten\n"
        "Blumengärten sollen unablässig eine\n"
        "Energie verströmen, die Körper und Geist\n"
        "heilt."),
    [SPECIES_FLORGES_RED] = COMPOUND_STRING(
        "Es legt in seinem Revier einen prächtigen\n"
        "Blumengarten an und nutzt die Kraft roter\n"
        "Blumen."),
    [SPECIES_FLORGES_YELLOW] = COMPOUND_STRING(
        "Es kämpft mit der Kraft gelber Blumen und\n"
        "bestraft jeden, der Blumen zertrampelt."),
    [SPECIES_FLORGES_ORANGE] = COMPOUND_STRING(
        "Einst zogen Burgherren es liebevoll auf,\n"
        "damit es die herrlichen Burggärten pflegt."),
    [SPECIES_FLORGES_BLUE] = COMPOUND_STRING(
        "Blaue Farbe war früher sehr teuer.\n"
        "Gemälde blauer Florges sind darum sehr\n"
        "wertvoll."),
    [SPECIES_FLORGES_WHITE] = COMPOUND_STRING(
        "Der Garten eines weißen Florges ist mit\n"
        "Blumen vieler verschiedener Farben\n"
        "geschmückt."),
    [SPECIES_FLOETTE_MEGA] = COMPOUND_STRING(
        "Die Ewige Blume hat alle Mega-Energie\n"
        "aufgenommen und greift Gegner nun selbst\n"
        "an."),
    [SPECIES_SKIDDO] = COMPOUND_STRING(
        "Solange es Wasser und Sonnenlicht hat,\n"
        "kann es mit den Blättern auf seinem\n"
        "Rücken Energie erzeugen. Deswegen kommt\n"
        "es auch ohne Futter zurecht."),
    [SPECIES_GOGOAT] = COMPOUND_STRING(
        "Da es die Gefühle seines Trainers an der\n"
        "kleinsten Veränderung des Griffes um\n"
        "seine Hörner abliest, können sie im Galopp\n"
        "eine ideale Einheit bilden."),
    [SPECIES_PANCHAM] = COMPOUND_STRING(
        "Es starrt den Gegner finster an, um nicht\n"
        "unterschätzt zu werden, doch wenn es\n"
        "sich entspannt, muss es unwillkürlich\n"
        "grinsen."),
    [SPECIES_PANGORO] = COMPOUND_STRING(
        "Es ist sehr grob und streitlustig, lässt es\n"
        "aber nicht zu, dass Schwächere gemobbt\n"
        "werden. Mit seinem Blatt erspürt es die\n"
        "Bewegungen des Gegners."),
    [SPECIES_ESPURR] = COMPOUND_STRING(
        "Damit die starken Psycho-Kräfte dieses\n"
        "Pokémon nicht unkontrolliert nach außen\n"
        "dringen, bedeckt es das Organ, das sie\n"
        "freisetzt, mit seinen Ohren."),
    [SPECIES_MEOWSTIC_M] = COMPOUND_STRING(
        "In Gefahrensituationen hebt es seine\n"
        "Ohren an und setzt Psycho-Kräfte frei,\n"
        "die einen 10 t schweren LKW zu Schrott\n"
        "verarbeiten können."),
    [SPECIES_MEOWSTIC_F] = COMPOUND_STRING(
        "Weibchen sind selbstsüchtiger und\n"
        "aggressiver. Bekommen sie nicht, was sie\n"
        "wollen, quälen sie mit Psychokraft."),
    [SPECIES_MEOWSTIC_M_MEGA] = COMPOUND_STRING(
        "Mit Psychokraft kann es alles\n"
        "zusammendrücken oder ausdehnen. Es\n"
        "verbiegt sogar den Raum."),
    [SPECIES_MEOWSTIC_F_MEGA] = COMPOUND_STRING(
        "Mit Psychokraft kann es alles\n"
        "zusammendrücken oder ausdehnen. Es\n"
        "verbiegt sogar den Raum."),
    [SPECIES_HONEDGE] = COMPOUND_STRING(
        "Das blaue Auge auf der Parierstange ist\n"
        "sein wahrer Körper. Mithilfe eines alten\n"
        "Tuchs absorbiert es die Lebenskraft von\n"
        "Menschen."),
    [SPECIES_DOUBLADE] = COMPOUND_STRING(
        "Bei der Entwicklung hat es sich in zwei\n"
        "Schwerter geteilt. Diese verständigen\n"
        "sich mittels Telepathie und zerteilen\n"
        "Gegner mit koordinierten Attacken."),
    [SPECIES_AEGISLASH_SHIELD] = COMPOUND_STRING(
        "Angeblich erkennt es in Menschen das\n"
        "Potenzial zum Herrscher. Es heißt, von ihm\n"
        "anerkannte Personen werden einst den\n"
        "Thron besteigen."),
    [SPECIES_AEGISLASH_BLADE] = COMPOUND_STRING(
        "Einst herrschte ein König mit einem\n"
        "Durengard. Es raubte ihm die Lebenskraft,\n"
        "und sein Reich zerfiel."),
    [SPECIES_SPRITZEE] = COMPOUND_STRING(
        "Statt Parfüm zu benutzen, sollen\n"
        "vornehme Damen früher ein Parfi mit sich\n"
        "geführt haben, das ihren Lieblingsduft\n"
        "verströmte."),
    [SPECIES_AROMATISSE] = COMPOUND_STRING(
        "Weil sein Duft äußerst stark ist, muss\n"
        "sein Trainer diesen wirklich mögen, da es\n"
        "sich sonst als sehr unangenehm erweist,\n"
        "es an seiner Seite zu haben."),
    [SPECIES_SWIRLIX] = COMPOUND_STRING(
        "Es stößt weiße Fäden aus, die so süß und\n"
        "klebrig wie Zuckerwatte sind. Mit ihnen\n"
        "umwickelt es den Gegner und hindert ihn\n"
        "daran, sich zu bewegen."),
    [SPECIES_SLURPUFF] = COMPOUND_STRING(
        "Es verfügt über einen feinen Geruchssinn,\n"
        "mit dem es selbst die schwächsten\n"
        "Gerüche erkennen kann. Es hilft deshalb\n"
        "oft in Konditoreien aus."),
    [SPECIES_INKAY] = COMPOUND_STRING(
        "Nachdem es Angreifern mit seinen\n"
        "blinkenden Punkten den Kampfeswillen\n"
        "geraubt hat, nutzt es die Gelegenheit, um\n"
        "sich zu verstecken."),
    [SPECIES_MALAMAR] = COMPOUND_STRING(
        "Unter allen Pokémon verfügt es über die\n"
        "stärksten hypnotischen Kräfte, mit denen\n"
        "es Gegner nach Belieben kontrollieren\n"
        "kann."),
    [SPECIES_MALAMAR_MEGA] = COMPOUND_STRING(
        "Mit bunten Lichtern überschreibt es die\n"
        "Persönlichkeit und Erinnerungen anderer\n"
        "und steuert sie."),
    [SPECIES_BINACLE] = COMPOUND_STRING(
        "Bithora bewohnen jeweils zu zweit einen\n"
        "Felsen. Entzweien sie sich im Streit,\n"
        "sucht sich eines der beiden einen neuen\n"
        "Felsen als Unterkunft."),
    [SPECIES_BARBARACLE] = COMPOUND_STRING(
        "Die Augen auf den Händen überwachen sein\n"
        "gesamtes Umfeld. In Notsituationen\n"
        "greifen Arme und Beine eigenständig an."),
    [SPECIES_BARBARACLE_MEGA] = COMPOUND_STRING(
        "Mit seinen vielen Armen spielt es mit\n"
        "Gegnern. Das hält den Kopf ständig\n"
        "beschäftigt."),
    [SPECIES_SKRELP] = COMPOUND_STRING(
        "Als verfaulter Seetang getarnt, bespritzt\n"
        "es Beute, die sich ahnungslos nähert, mit\n"
        "flüssigem Gift und gibt ihr so den Rest."),
    [SPECIES_DRAGALGE] = COMPOUND_STRING(
        "Das Gift, mit dem es willkürlich\n"
        "Eindringlinge in seinem Revier bespritzt,\n"
        "ist ätzend genug, um sich durch den Stahl\n"
        "eines Tankschiffes zu fressen."),
    [SPECIES_DRAGALGE_MEGA] = COMPOUND_STRING(
        "Es spuckt eine Flüssigkeit, die Zellen wild\n"
        "wuchern lässt. Für alle anderen ist sie\n"
        "tödlich."),
    [SPECIES_CLAUNCHER] = COMPOUND_STRING(
        "Es feuert komprimiertes Wasser aus\n"
        "seiner großen Schere wie aus einer Pistole\n"
        "ab und holt damit fliegende Beute aus der\n"
        "Luft."),
    [SPECIES_CLAWITZER] = COMPOUND_STRING(
        "Die Geschosse aus Meerwasser, die es aus\n"
        "seiner Schere abfeuert, sind stark genug,\n"
        "um den Rumpf von Tankschiffen zu\n"
        "durchbohren."),
    [SPECIES_HELIOPTILE] = COMPOUND_STRING(
        "Die Zellen der Hautlappen, die sich\n"
        "beidseitig an seinem Kopf befinden,\n"
        "erzeugen Strom, wenn sie von\n"
        "Sonnenstrahlen beschienen werden."),
    [SPECIES_HELIOLISK] = COMPOUND_STRING(
        "Es stellt seinen Kragen auf und erzeugt\n"
        "so Strom. Ein einzelnes Elezard generiert\n"
        "genug Elektrizität, um einen ganzen\n"
        "Wolkenkratzer zu versorgen."),
    [SPECIES_TYRUNT] = COMPOUND_STRING(
        "Dieses Pokémon wurde aus einem Fossil\n"
        "reanimiert. Missfällt ihm etwas, bekommt\n"
        "es einen Wutanfall und tobt wild umher."),
    [SPECIES_TYRANTRUM] = COMPOUND_STRING(
        "Vor 100 Millionen Jahren rühmte sich\n"
        "dieses Pokémon damit, dass niemand ihm\n"
        "gewachsen sei, weshalb es sich wie ein\n"
        "König verhielt."),
    [SPECIES_AMAURA] = COMPOUND_STRING(
        "Dieses urzeitliche Pokémon wurde aus\n"
        "Teilen seines Körpers reanimiert, die 100\n"
        "Millionen Jahre lang im ewigen Eis\n"
        "geschlummert hatten."),
    [SPECIES_AURORUS] = COMPOUND_STRING(
        "Wenn es von wildem Zorn erfüllt ist,\n"
        "entströmt ihm gewaltige Kälte, die seine\n"
        "ganze Umgebung einfriert."),
    [SPECIES_HAWLUCHA] = COMPOUND_STRING(
        "Es nutzt seine Flügel, um sich am Himmel\n"
        "in Position zu halten. Gegen seine\n"
        "Angriffe aus der Luft kann man sich nur\n"
        "schwer zur Wehr setzen."),
    [SPECIES_HAWLUCHA_MEGA] = COMPOUND_STRING(
        "Die Mega-Entwicklung hat alle Muskeln\n"
        "aufgepumpt. Es posiert gern, um seine\n"
        "Kraft zu zeigen."),
    [SPECIES_DEDENNE] = COMPOUND_STRING(
        "Seine Schnurrhaare dienen ihm als\n"
        "Antennen. Durch das Senden und Empfangen\n"
        "von elektrischen Wellen kann es mit weit\n"
        "entfernten Freunden kommunizieren."),
    [SPECIES_CARBINK] = COMPOUND_STRING(
        "Dieses Pokémon entstand tief unter der\n"
        "Erde in einer Umgebung von Druck und\n"
        "Hitze. Mithilfe des Steines in seinem Kopf\n"
        "sondert es Energie ab."),
    [SPECIES_GOOMY] = COMPOUND_STRING(
        "Sein von einer glitschigen Schleimhaut\n"
        "umhüllter Körper lässt gegnerische Tritte\n"
        "und Schläge abgleiten."),
    [SPECIES_SLIGGOO] = COMPOUND_STRING(
        "Wittert Viscargot Gefahr, verdickt sich\n"
        "die Schleimschicht, die seinen Körper\n"
        "bedeckt. So kann sie alles zersetzen."),
    [SPECIES_GOODRA] = COMPOUND_STRING(
        "Dieses äußerst freundliche\n"
        "Drachen-Pokémon neigt dazu, seinen\n"
        "geliebten Trainer zu umarmen und so mit\n"
        "einer dicken Schleimschicht zu umhüllen."),
    [SPECIES_SLIGGOO_HISUI] = COMPOUND_STRING(
        "Ein schwermütiges Wesen. Sein\n"
        "Metallpanzer entstand aus Schleim und\n"
        "dem Eisen im Wasser Hisuis."),
    [SPECIES_GOODRA_HISUI] = COMPOUND_STRING(
        "Es hasst die Einsamkeit und ist sehr\n"
        "anhänglich. Verlassen es seine Liebsten,\n"
        "tobt es."),
    [SPECIES_KLEFKI] = COMPOUND_STRING(
        "Da es Schlüssel, die ihm gefallen, wie\n"
        "seinen Augapfel hütet, vertrauen\n"
        "Menschen ihm die Schlüssel ihrer Tresore\n"
        "an, um Diebstahl vorzubeugen."),
    [SPECIES_PHANTUMP] = COMPOUND_STRING(
        "Bei diesen Pokémon soll es sich um die\n"
        "Seelen von Kindern handeln, die sich im\n"
        "Wald verliefen und ums Leben kamen und\n"
        "nun in Baumstümpfen hausen."),
    [SPECIES_TREVENANT] = COMPOUND_STRING(
        "Es nutzt seine Wurzeln als Nervensystem\n"
        "und kontrolliert so die Bäume des Waldes.\n"
        "Zu den Pokémon, die in ihm hausen, ist es\n"
        "stets nett."),
    [SPECIES_PUMPKABOO_AVERAGE] = COMPOUND_STRING(
        "Jüngst entdeckte man, dass seine Sorten\n"
        "nicht nur je nach Körpergröße variieren,\n"
        "sondern auch je nach der Größe der Seelen,\n"
        "die sie entführen."),
    [SPECIES_PUMPKABOO_SMALL] = COMPOUND_STRING(
        "Kleine Irrbis bringen lieber die Seelen von\n"
        "Kindern ins Jenseits als die von\n"
        "Erwachsenen."),
    [SPECIES_PUMPKABOO_LARGE] = COMPOUND_STRING(
        "Große Irrbis bringen lieber die Seelen von\n"
        "Erwachsenen ins Jenseits als die von\n"
        "Kindern."),
    [SPECIES_PUMPKABOO_SUPER] = COMPOUND_STRING(
        "Riesige Irrbis mögen besonders die Seelen\n"
        "von Menschen, die selbst sehr groß waren."),
    [SPECIES_GOURGEIST_AVERAGE] = COMPOUND_STRING(
        "Unter unheimlichen Gesängen durchstreift\n"
        "es in Neumondnächten Städte und Dörfer.\n"
        "Wer dem Gesang lauscht, wird verflucht."),
    [SPECIES_GOURGEIST_SMALL] = COMPOUND_STRING(
        "Ein kleiner Irrbis entwickelt sich zu\n"
        "einem kleinen Pumpdjinn. Die Körpergröße\n"
        "wird auch an Nachkommen vererbt."),
    [SPECIES_GOURGEIST_LARGE] = COMPOUND_STRING(
        "Ein großer Irrbis entwickelt sich zu einem\n"
        "großen Pumpdjinn. Die Körpergröße wird\n"
        "auch an Nachkommen vererbt."),
    [SPECIES_GOURGEIST_SUPER] = COMPOUND_STRING(
        "Ein riesiger Irrbis entwickelt sich zu\n"
        "einem riesigen Pumpdjinn. Die Körpergröße\n"
        "wird auch an Nachkommen vererbt."),
    [SPECIES_BERGMITE] = COMPOUND_STRING(
        "Das Eis, das seinen Körper umhüllt,\n"
        "schützt es vor gegnerischen Angriffen.\n"
        "Bruchstellen friert es mithilfe von kalter\n"
        "Luft wieder zu."),
    [SPECIES_AVALUGG] = COMPOUND_STRING(
        "Sein gigantischer eisbedeckter Körper ist\n"
        "so hart wie Stahl. Es nutzt ihn, um\n"
        "Hindernisse zu zerstören und sich so\n"
        "seinen Weg zu bahnen."),
    [SPECIES_AVALUGG_HISUI] = COMPOUND_STRING(
        "Der Eispanzer an seinem Unterkiefer ist\n"
        "härter als Stahl und zerschmettert\n"
        "mühelos Felsen."),
    [SPECIES_NOIBAT] = COMPOUND_STRING(
        "Die 200 000 Hz hohen Ultraschallwellen\n"
        "dieses Pokémon machen selbst einen\n"
        "gestandenen Ringer schwindelig und\n"
        "zwingen ihn in die Knie."),
    [SPECIES_NOIVERN] = COMPOUND_STRING(
        "Es fliegt in finsterer, mondloser Nacht\n"
        "umher und macht Jagd auf achtlose Beute.\n"
        "Bei Dunkelheit ist es im Kampf jedem\n"
        "Gegner überlegen."),
    [SPECIES_YVELTAL] = COMPOUND_STRING(
        "Neigt sich seine Lebensspanne dem Ende\n"
        "zu, entzieht es anderen Lebewesen die\n"
        "Lebenskraft und verwandelt sich zurück\n"
        "in einen Kokon."),
    [SPECIES_ZYGARDE_COMPLETE] = COMPOUND_STRING(
        "Es wird gemutmaßt, dass es tief in Höhlen\n"
        "lebt und all jene beobachtet, die dem\n"
        "Ökosystem Schaden zufügen."),
    [SPECIES_ZYGARDE_MEGA] = COMPOUND_STRING(
        "In einer nie dagewesenen Krise\n"
        "mega-entwickelt es sich und beruhigt die\n"
        "Lage mit seiner Kraft."),
    [SPECIES_DIANCIE] = COMPOUND_STRING(
        "Dieses Pokémon ist eine Mutation von\n"
        "Rocara. Sein rosafarben schimmernder\n"
        "Körper gilt als schönster Anblick\n"
        "überhaupt."),
    [SPECIES_DIANCIE_MEGA] = COMPOUND_STRING(
        "Die Unreinheiten seiner Oberfläche sind\n"
        "abgefallen. Es funkelt so hell, dass man es\n"
        "kaum ansehen kann."),
    [SPECIES_HOOPA_CONFINED] = COMPOUND_STRING(
        "Mithilfe seiner Ringe hortet es Dinge, die\n"
        "ihm gefallen, an einem geheimen Ort. Es\n"
        "teleportiert diese, indem es sie durch\n"
        "seine Ringe bewegt."),
    [SPECIES_HOOPA_UNBOUND] = COMPOUND_STRING(
        "Die wahre, einst versiegelte Form. Seine\n"
        "Ringe verbiegen Dimensionen und holen\n"
        "alles auf der Welt herbei."),
    [SPECIES_VOLCANION] = COMPOUND_STRING(
        "Über die Arme auf seinem Rücken stößt es\n"
        "Wasserdampf aus. Seine Kraft reicht aus,\n"
        "um Berge zu versetzen."),
    [SPECIES_ROWLET] = COMPOUND_STRING(
        "An engen, dunklen Orten fühlt es sich\n"
        "wohl. Manchmal schlüpft es in die Jacke\n"
        "oder den Beutel des Trainers und nutzt\n"
        "diese als Nest."),
    [SPECIES_DARTRIX] = COMPOUND_STRING(
        "Es wirft “Flügelklingen“ genannte\n"
        "messerscharfe Federn nach Feind und\n"
        "Beute. Dabei erreicht es eine nahezu\n"
        "hundertprozentige Trefferquote."),
    [SPECIES_DECIDUEYE] = COMPOUND_STRING(
        "Es legt seine Federpfeile an, um sie auf\n"
        "Gegner zu schießen. Muss ein Schuss\n"
        "sitzen, zieht es zur Fokussierung an den\n"
        "Ranken an seinem Hals."),
    [SPECIES_DECIDUEYE_HISUI] = COMPOUND_STRING(
        "Die Luft in den Federkielen schützt es vor\n"
        "der bitteren Kälte Hisuis."),
    [SPECIES_LITTEN] = COMPOUND_STRING(
        "Es speit Feuer, indem es die Haare\n"
        "verbrennt, die sich bei der Fellpflege in\n"
        "seinem Bauch anhäufen. Die Flammen\n"
        "variieren je nach Art des Speiens."),
    [SPECIES_TORRACAT] = COMPOUND_STRING(
        "Zutrauliche Miezunder schmiegen sich\n"
        "zwar an ihren Trainer an, da sie aber stark\n"
        "und ihre Krallen scharf sind, erleidet\n"
        "dieser überall Kratzwunden."),
    [SPECIES_INCINEROAR] = COMPOUND_STRING(
        "Nach einer Reihe heftiger Schläge und\n"
        "Tritte schießt es Feuer aus seinem\n"
        "Bauchnabel, um dem Gegner den Garaus zu\n"
        "machen."),
    [SPECIES_POPPLIO] = COMPOUND_STRING(
        "Dank seines täglichen Trainings gelingt es\n"
        "ihm, mit seiner Nase immer größere Blasen\n"
        "zu erzeugen."),
    [SPECIES_BRIONNE] = COMPOUND_STRING(
        "Das Wohlergehen seiner Freunde ist ihm\n"
        "sehr wichtig. Wenn sein Trainer schlechte\n"
        "Laune hat, versucht es, ihn mit einem\n"
        "Tänzchen aufzuheitern."),
    [SPECIES_PRIMARINA] = COMPOUND_STRING(
        "Der Anblick, wenn es in mondhellen\n"
        "Nächten singt und seine Kolonie anführt,\n"
        "ist magisch. Es wird auch Primadonna\n"
        "genannt."),
    [SPECIES_PIKIPEK] = COMPOUND_STRING(
        "Selbst wenn sein Kopf heftig\n"
        "durchgerüttelt wird, schadet ihm das dank\n"
        "seiner starken Halsmuskeln überhaupt\n"
        "nicht."),
    [SPECIES_TRUMBEAK] = COMPOUND_STRING(
        "Trifft es auf Feinde, feuert es eine Salve\n"
        "Samen, die es in seinem Schnabel\n"
        "angesammelt hat, auf sie ab."),
    [SPECIES_TOUCANNON] = COMPOUND_STRING(
        "Tukanon-Pärchen erhöhen die Temperatur\n"
        "ihrer Schnäbel, um sich gegenseitig zu\n"
        "wärmen. Daher gelten sie als Symbol für\n"
        "Harmonie."),
    [SPECIES_YUNGOOS] = COMPOUND_STRING(
        "Wenn es nicht gerade schläft, ist es\n"
        "ständig auf der Suche nach Nahrung. Hat\n"
        "es Hunger, nimmt seine Grausamkeit zu."),
    [SPECIES_GRUBBIN] = COMPOUND_STRING(
        "Es spuckt klebrige Fäden, die es um Äste\n"
        "wickelt, um sich dann mit pendelnden\n"
        "Bewegungen geschickt von Baum zu Baum\n"
        "zu schwingen."),
    [SPECIES_CHARJABUG] = COMPOUND_STRING(
        "Gefressenes Laub verwandelt Akkup\n"
        "während der Verdauung in Strom, den es\n"
        "speichert. Über die Spitzen an seinem\n"
        "Kiefer entlädt es ihn dann."),
    [SPECIES_CRABRAWLER] = COMPOUND_STRING(
        "Verliert es seine Scheren, so wachsen\n"
        "diese sofort nach. Aus deren Schale lässt\n"
        "sich eine leckere Brühe herstellen, die\n"
        "gern für Paella genutzt wird."),
    [SPECIES_CRABOMINABLE] = COMPOUND_STRING(
        "Seine Schläge sind stark, aber es kann\n"
        "sich nur langsam bewegen. Aus seinem\n"
        "Mund schießt es eisige Blasen, die seine\n"
        "Gegner immobilisieren."),
    [SPECIES_CRABOMINABLE_MEGA] = COMPOUND_STRING(
        "Ein leichter Hieb seiner eisbedeckten\n"
        "Fäuste zertrümmert Stahlbeton."),
    [SPECIES_ORICORIO_BAILE] = COMPOUND_STRING(
        "Dieses Choreogel hat Roten Nektar\n"
        "geschlürft. Mit seinen feurigen\n"
        "Tanzschritten lässt es lodernde Flammen\n"
        "aufwirbeln."),
    [SPECIES_ORICORIO_POM_POM] = COMPOUND_STRING(
        "Es hat gelben Nektar getrunken. Mit\n"
        "flinken Schritten nähert es sich und teilt\n"
        "Elektro-Schläge aus."),
    [SPECIES_ORICORIO_PAU] = COMPOUND_STRING(
        "Es hat rosa Nektar getrunken. Mit sanften\n"
        "Tanzschritten sammelt es\n"
        "Psycho-Energie."),
    [SPECIES_ORICORIO_SENSU] = COMPOUND_STRING(
        "Es betört mit seinem Tanz. Lassen Gegner\n"
        "ihre Deckung fallen, belegt es sie mit\n"
        "einem Fluch."),
    [SPECIES_CUTIEFLY] = COMPOUND_STRING(
        "Mit seinem langen Rüssel saugt es\n"
        "Blütenstaub und Nektar auf. Wenn es satt\n"
        "ist, lagert es den restlichen Blütenstaub\n"
        "in seinem Fell."),
    [SPECIES_LYCANROC_MIDDAY] = COMPOUND_STRING(
        "Es ist von Natur aus ruhig und geht stets\n"
        "mit Bedacht vor. Flink nähert es sich\n"
        "seiner Beute und schlitzt sie mit der\n"
        "scharfen Steinmähne auf."),
    [SPECIES_LYCANROC_MIDNIGHT] = COMPOUND_STRING(
        "Mit seiner Felsmähne schlägt es jeden,\n"
        "der sich nähert. Es missachtet sogar\n"
        "Befehle seines Trainers."),
    [SPECIES_LYCANROC_DUSK] = COMPOUND_STRING(
        "Es ist ruhig und wild zugleich. Diese Form\n"
        "soll am schwierigsten aufzuziehen sein."),
    [SPECIES_WISHIWASHI_SOLO] = COMPOUND_STRING(
        "Wenn es Gefahr verspürt, tränen seine\n"
        "Augen. Das Leuchten der Tränen fungiert\n"
        "als Signal, mit dem es etliche Artgenossen\n"
        "zu sich ruft."),
    [SPECIES_WISHIWASHI_SCHOOL] = COMPOUND_STRING(
        "Gegen starke Gegner bilden sie einen\n"
        "Schwarm. Verletzt, zerstreuen sie sich\n"
        "wieder."),
    [SPECIES_MAREANIE] = COMPOUND_STRING(
        "Es hat beeindruckende regenerative\n"
        "Kräfte. Von ihm abgefallene Tentakel\n"
        "schmecken so bitter und herb, dass sie\n"
        "kulinarisch ungenießbar sind."),
    [SPECIES_TOXAPEX] = COMPOUND_STRING(
        "Aggrostella kämpft mit Knirfish erbittert\n"
        "um Gebiete mit warmer Meeresströmung,\n"
        "doch es ist meist im Nachteil."),
    [SPECIES_MUDBRAY] = COMPOUND_STRING(
        "Es bewegt sich zwar langsam, ist aber\n"
        "sehr kräftig. Sein Gang ändert sich auch\n"
        "dann nicht, wenn es das Fünfzigfache\n"
        "seines eigenen Gewichts trägt."),
    [SPECIES_MUDSDALE] = COMPOUND_STRING(
        "Durch Schlamm werden seine Beine härter\n"
        "als Stein. Mit einem einzigen Tritt kann es\n"
        "selbst große Lastwagen verschrotten."),
    [SPECIES_DEWPIDER] = COMPOUND_STRING(
        "Araqua stützt die Wasserblase, die seinen\n"
        "Kopf einhüllt, mit dreien seiner Beine.\n"
        "Manchmal wechselt es diese heimlich."),
    [SPECIES_FOMANTIS] = COMPOUND_STRING(
        "Viele Trainer geben Imantis einen eigenen\n"
        "Blumentopf, damit es ungestört\n"
        "sonnenbaden kann."),
    [SPECIES_MORELULL] = COMPOUND_STRING(
        "Auch die hellsten Tage verbringt Bubungus\n"
        "in dunklen Wäldern. Es streut blinkende\n"
        "Sporen aus, um seine Gegner in den Schlaf\n"
        "zu lullen."),
    [SPECIES_SHIINOTIC] = COMPOUND_STRING(
        "Stößt man im nächtlichen Wald auf ein\n"
        "Leuchten, sollte man sich diesem nicht\n"
        "nähern. Sonst wird man nämlich von\n"
        "Lamellux in den Schlaf gelullt."),
    [SPECIES_SALANDIT] = COMPOUND_STRING(
        "Die Weibchen produzieren ein\n"
        "pheromonhaltiges Gas. Kommt ein\n"
        "Männchen damit in Kontakt, gehorcht es\n"
        "dem Weibchen aufs Wort."),
    [SPECIES_STUFFUL] = COMPOUND_STRING(
        "Strampelt es zum Schutz mit den\n"
        "Vorderbeinen, sieht das zwar niedlich aus,\n"
        "aber ein Treffer mit ihnen ist stark\n"
        "genug, um große Bäume zu fällen."),
    [SPECIES_BEWEAR] = COMPOUND_STRING(
        "Es schlägt seine Beute mit Attacken\n"
        "nieder, die Profikampfsportler erblassen\n"
        "lassen. Danach trägt es sie unter seinen\n"
        "beiden Armen in sein Versteck."),
    [SPECIES_BOUNSWEET] = COMPOUND_STRING(
        "Sein süßer Duft lockt oft Schlaraffel an,\n"
        "die Frubberl dann zusammen mit Beeren in\n"
        "ihren Schweif packen und forttragen."),
    [SPECIES_STEENEE] = COMPOUND_STRING(
        "Es hüpft fröhlich durch den Wald. Zerreibt\n"
        "man die von ihm abgefallene Schale, kann\n"
        "man daraus Medizin gewinnen, die\n"
        "Bauchschmerzen lindert."),
    [SPECIES_TSAREENA] = COMPOUND_STRING(
        "Mit seinen langen Beinen verteilt es\n"
        "anmutige, doch zugleich auch\n"
        "unerbittliche Tritte. Zwischen ihm und\n"
        "Bailonda herrscht große Rivalität."),
    [SPECIES_COMFEY] = COMPOUND_STRING(
        "Wenn es Blüten an sich trägt, ist es\n"
        "glücklich und strahlt mit diesen eine\n"
        "heilsame Wirkung aus. Es bevorzugt\n"
        "Gebiete mit vielen Blumen."),
    [SPECIES_ORANGURU] = COMPOUND_STRING(
        "Es lebt friedlich in den Tiefen des Waldes.\n"
        "Sein lilafarbenes, umhangähnliches Fell\n"
        "wird immer länger, je älter das Pokémon\n"
        "wird."),
    [SPECIES_PASSIMIAN] = COMPOUND_STRING(
        "Der Anführer wählt zehn\n"
        "Gruppenmitglieder aus, die auf die Jagd\n"
        "gehen und danach ihre Beute gerecht mit\n"
        "dem Rest der Gruppe teilen."),
    [SPECIES_WIMPOD] = COMPOUND_STRING(
        "Sie schließen sich zu Schwärmen\n"
        "zusammen und halten stets Ausschau nach\n"
        "Gefahr. Sichten sie einen Feind, nehmen\n"
        "sie in alle Winde Reißaus."),
    [SPECIES_GOLISOPOD] = COMPOUND_STRING(
        "Tectass leben in Tiefseehöhlen und\n"
        "versunkenen Schiffswracks. Sie liefern\n"
        "sich Kämpfe mit Kaocto, nach denen der\n"
        "Sieger den Verlierer verspeist."),
    [SPECIES_GOLISOPOD_MEGA] = COMPOUND_STRING(
        "Es greift mit vier Armen an. Ist der\n"
        "Gegner am Ende, erledigt es ihn mit den\n"
        "versteckten Armen."),
    [SPECIES_SANDYGAST] = COMPOUND_STRING(
        "Es wirft seiner Beute Sand in die Augen,\n"
        "wodurch diese nichts sieht, und nähert\n"
        "sich ihr dann. Es ist jedoch so langsam,\n"
        "dass die Beute oft entkommt."),
    [SPECIES_PALOSSAND] = COMPOUND_STRING(
        "Aus den Hohlräumen in seinen Armen feuert\n"
        "es die Knochen seiner ausgetrockneten\n"
        "Opfer, deren Lebenskraft es ausgesaugt\n"
        "hat."),
    [SPECIES_PYUKUMUKU] = COMPOUND_STRING(
        "Seine Schleimschicht hydriert seine Haut\n"
        "so effizient, dass es mehrere Tage an\n"
        "Land leben kann, ohne auszutrocknen."),
    [SPECIES_TYPE_NULL] = COMPOUND_STRING(
        "Typ:Null ist eine künstliche Nachbildung\n"
        "eines Pokémon aus einer alten Sage. Die\n"
        "Maske dient dazu, seine Kräfte unter\n"
        "Kontrolle zu halten."),
    [SPECIES_KOMALA] = COMPOUND_STRING(
        "Verdünnt man Koalelus Speichel, so erhält\n"
        "man ein starkes Betäubungsmittel, das\n"
        "früher bei chirurgischen Eingriffen\n"
        "verwendet wurde."),
    [SPECIES_TURTONATOR] = COMPOUND_STRING(
        "Da es in Vulkanen lebt, nimmt es mit der\n"
        "Nahrung viel Schwefel auf, was seinen\n"
        "Panzer und seinen Kot explosiv macht.\n"
        "Letzterer ist ein Gefahrengut."),
    [SPECIES_BRUXISH] = COMPOUND_STRING(
        "Wenn Sonnenlicht von den Wellen\n"
        "reflektiert wird, die durch sein\n"
        "Zähneknirschen entstehen, glitzert das\n"
        "Wasser um es herum blendend hell."),
    [SPECIES_DRAMPA] = COMPOUND_STRING(
        "Es hat ein freundliches Wesen, aber wenn\n"
        "es zur Weißglut gebracht wird, zerstört\n"
        "es mit einem heftigen Hauch die gesamte\n"
        "Umgebung."),
    [SPECIES_DRAMPA_MEGA] = COMPOUND_STRING(
        "Seine Zellen wurden verjüngt. Es steuert\n"
        "die Atmosphäre und ruft Stürme herbei."),
    [SPECIES_DHELMISE] = COMPOUND_STRING(
        "Im Meer wirft es seinen Anker aus und\n"
        "legt sich auf die Lauer. Es fängt sich\n"
        "möglichst große Beute wie Wailord und\n"
        "saugt ihr die Lebensenergie aus."),
    [SPECIES_JANGMO_O] = COMPOUND_STRING(
        "Miniras kommunizieren durch das Rasseln\n"
        "ihrer Schuppen miteinander. Herden von\n"
        "ihnen sind sehr laut."),
    [SPECIES_HAKAMO_O] = COMPOUND_STRING(
        "Es spornt sich selbst mit einem Tanz an,\n"
        "bei dem es kraftvoll mit den Schuppen\n"
        "rasselt. Mit einem Schrei signalisiert es\n"
        "den Kampfbeginn."),
    [SPECIES_TAPU_KOKO] = COMPOUND_STRING(
        "Der Schutzpatron Mele-Meles gebietet\n"
        "über Blitz und Donner. Dieses lebhafte,\n"
        "neugierige Pokémon zeigt sich ab und an\n"
        "den Menschen."),
    [SPECIES_TAPU_LELE] = COMPOUND_STRING(
        "Obwohl man es Schutzpatron nennt,\n"
        "verkörpert sein zugleich unschuldiges und\n"
        "grausames Gemüt das zwiegespaltene\n"
        "Wesen der Natur."),
    [SPECIES_TAPU_BULU] = COMPOUND_STRING(
        "Als Gebieter über die Pflanzen macht\n"
        "Ula-Ulas Schutzpatron mit seinem Schweif\n"
        "auf sich aufmerksam, um unnötige Kämpfe\n"
        "zu vermeiden."),
    [SPECIES_TAPU_FINI] = COMPOUND_STRING(
        "Man bezeichnet es zwar als Schutzpatron,\n"
        "doch all jene, die sich ihm unbedacht\n"
        "nähern, werden von furchtbaren\n"
        "Katastrophen heimgesucht."),
    [SPECIES_COSMOG] = COMPOUND_STRING(
        "Es ist sehr neugierig und handelt oft\n"
        "unüberlegt, weshalb es häufig in brenzlige\n"
        "Situationen gerät. Wenn es in Gefahr ist,\n"
        "teleportiert es sich weg."),
    [SPECIES_COSMOEM] = COMPOUND_STRING(
        "Es zieht mit unglaublicher Wucht Staub\n"
        "aus der Luft und produziert damit in\n"
        "seinem Kern fleißig Energie für seine\n"
        "Entwicklung."),
    [SPECIES_SOLGALEO] = COMPOUND_STRING(
        "Einst wurde es “Sonnenverschlinger“\n"
        "genannt. Es strahlt unerschöpfliche\n"
        "Lichtenergie aus."),
    [SPECIES_LUNALA] = COMPOUND_STRING(
        "Es raubt seiner Umgebung all ihr Licht und\n"
        "nimmt die Gestalt des Vollmondes an. So\n"
        "leuchtet es in der Dunkelheit der Nacht."),
    [SPECIES_NIHILEGO] = COMPOUND_STRING(
        "Anego kam durch eine Ultrapforte in diese\n"
        "Welt. Es scheint ein Parasit zu sein, der\n"
        "Pokémon und Menschen befällt."),
    [SPECIES_BUZZWOLE] = COMPOUND_STRING(
        "Diese Ultrabestie stellt gerne ihre extrem\n"
        "angeschwollenen Muskeln stolz zur Schau."),
    [SPECIES_PHEROMOSA] = COMPOUND_STRING(
        "In dieser Welt wirkt sein Aussehen\n"
        "gefährlich und fremdartig, doch in seiner\n"
        "ursprünglichen Welt ist es ein ganz\n"
        "gewöhnliches Lebewesen."),
    [SPECIES_XURKITREE] = COMPOUND_STRING(
        "Eine der sogenannten Ultrabestien. Es\n"
        "gibt auch Exemplare, die ihre Gliedmaßen\n"
        "in den Boden rammen und regungslos wie\n"
        "Bäume verharren."),
    [SPECIES_CELESTEELA] = COMPOUND_STRING(
        "In dieser Welt wirkt sein Aussehen\n"
        "gefährlich und fremdartig, doch in seiner\n"
        "ursprünglichen Welt ist es ein ganz\n"
        "gewöhnliches Lebewesen."),
    [SPECIES_KARTANA] = COMPOUND_STRING(
        "In dieser Welt wirkt sein Aussehen\n"
        "gefährlich und fremdartig, doch in seiner\n"
        "ursprünglichen Welt ist es ein ganz\n"
        "gewöhnliches Lebewesen."),
    [SPECIES_GUZZLORD] = COMPOUND_STRING(
        "Eine unbekannte Lebensform, die zu den\n"
        "Ultrabestien gehört. Sie scheint immer\n"
        "hungrig zu sein, da sie ununterbrochen\n"
        "frisst."),
    [SPECIES_NECROZMA] = COMPOUND_STRING(
        "Auf der Suche nach Licht, das es zum\n"
        "Überleben benötigt, wütet es umher. Es\n"
        "setzt Laserstrahlen frei, die alles\n"
        "zerteilen."),
    [SPECIES_NECROZMA_DUSK_MANE] = COMPOUND_STRING(
        "So sieht es aus, wenn es das Licht von\n"
        "Solgaleo verschlingt. Es zerfetzt Gegner\n"
        "mit seinen Klauen."),
    [SPECIES_NECROZMA_DAWN_WINGS] = COMPOUND_STRING(
        "So sieht es aus, wenn es das Licht von\n"
        "Lunala verschlingt. Es zerreißt Gegner mit\n"
        "riesigen Klauen."),
    [SPECIES_NECROZMA_ULTRA] = COMPOUND_STRING(
        "Das Licht, das aus seinem ganzen Körper\n"
        "strömt, wirkt auf Lebewesen und Natur\n"
        "auf viele Arten."),
    [SPECIES_MAGEARNA] = COMPOUND_STRING(
        "Es wurde vor ungefähr 500 Jahren von\n"
        "einem Wissenschaftler erschaffen. Sein\n"
        "eigentlicher Körper ist der als\n"
        "“Seelenherz“ bezeichnete Teil."),
    [SPECIES_MAGEARNA_ORIGINAL] = COMPOUND_STRING(
        "Seine Form vor fast 500 Jahren. Der Körper\n"
        "ist nur ein Gefäß, das künstliche Herz ist\n"
        "das Lebewesen."),
    [SPECIES_MAGEARNA_MEGA] = COMPOUND_STRING(
        "Ein verborgener Modus ist aktiv. Seine\n"
        "neuen Gefühle verstecken sich, während\n"
        "es Gegner besiegt."),
    [SPECIES_MAGEARNA_ORIGINAL_MEGA] = COMPOUND_STRING(
        "Ein Mechanismus, der seine Grenzen\n"
        "aufhebt, lag 500 Jahre in ihm verborgen.\n"
        "Ein Mega-Stein löst ihn aus."),
    [SPECIES_MARSHADOW] = COMPOUND_STRING(
        "Da es in der Lage ist, mit jedem Schatten\n"
        "zu verschmelzen, ist es lange Zeit\n"
        "unentdeckt geblieben."),
    [SPECIES_POIPOLE] = COMPOUND_STRING(
        "Diese Ultrabestie aus einer anderen Welt\n"
        "besprüht Gegner laut lachend mit einer\n"
        "giftigen Flüssigkeit aus den Stacheln auf\n"
        "ihrem Kopf."),
    [SPECIES_NAGANADEL] = COMPOUND_STRING(
        "Diese Ultrabestie verschießt aus ihren\n"
        "Giftstacheln ein leuchtendes,\n"
        "dickflüssiges Gift."),
    [SPECIES_STAKATAKA] = COMPOUND_STRING(
        "Diese rätselhafte Lebensform ist\n"
        "vermutlich eine Ultrabestie. Sie sieht aus\n"
        "wie eine Steinmauer, bis sie sich plötzlich\n"
        "bewegt und angreift."),
    [SPECIES_BLACEPHALON] = COMPOUND_STRING(
        "Eine Ultrabestie, die durch eine\n"
        "Ultrapforte kam. Sie erschreckt ihre\n"
        "Gegner mit Explosionen und raubt ihnen\n"
        "dann ihre Lebenskraft."),
    [SPECIES_ZERAORA] = COMPOUND_STRING(
        "Über die Ballen an seinen Pfoten entlädt\n"
        "es Elektrizität. Wenn Zeraora an einem\n"
        "vorbeirennt, zuckt ein Blitz auf und man\n"
        "hört Donnergrollen."),
    [SPECIES_ZERAORA_MEGA] = COMPOUND_STRING(
        "Es speichert den Strom von zehn Blitzen.\n"
        "Ohne Zurückhaltung zählt es zu den\n"
        "stärksten Elektro-Pokémon."),
    [SPECIES_MELTAN] = COMPOUND_STRING(
        "Sie leben in Gruppen. Doch wenn die Zeit\n"
        "reif ist, nimmt ein starkes Meltan seine\n"
        "Artgenossen in sich auf und entwickelt\n"
        "sich."),
    [SPECIES_MELMETAL] = COMPOUND_STRING(
        "Es holt mit Fliehkraft Schwung, um mit\n"
        "seinen schweren Muttern Hiebe\n"
        "auszuteilen, die stärker sein sollen als\n"
        "die aller anderen Pokémon."),
    [SPECIES_MELMETAL_GMAX] = COMPOUND_STRING(
        "Ein fernes Land kennt Legenden von einem\n"
        "einäugigen Riesen. Es war ein Melmetal\n"
        "voller Gigadynamax-Energie."),
    [SPECIES_GROOKEY] = COMPOUND_STRING(
        "Wenn es mit seinem Schlägel auf allerhand\n"
        "Dinge eintrommelt, lässt es sich immer\n"
        "mehr mitreißen und sein Rhythmus wird\n"
        "immer schwungvoller."),
    [SPECIES_THWACKEY] = COMPOUND_STRING(
        "Verliert es sich in seinem wilden Beat, so\n"
        "kann es vorkommen, dass es die Befehle\n"
        "seines Trainers nicht mehr wahrnimmt."),
    [SPECIES_RILLABOOM] = COMPOUND_STRING(
        "Wenn ein Gortrom den Anführer einer\n"
        "Gruppe herausfordert, entbrennt ein\n"
        "Trommelwettkampf. Der Gewinner führt ab\n"
        "dann die Gruppe an."),
    [SPECIES_RILLABOOM_GMAX] = COMPOUND_STRING(
        "Es ist eins mit seinem Trommelwald und\n"
        "spielt Rhythmen, die ganz Galar erbeben\n"
        "lassen."),
    [SPECIES_SCORBUNNY] = COMPOUND_STRING(
        "Die Ballen an seinen Läufen werden\n"
        "aufgrund der Feuer-Energie, die sich dort\n"
        "sammelt, sehr heiß und können Gegnern\n"
        "großen Schaden zufügen."),
    [SPECIES_RABOOT] = COMPOUND_STRING(
        "Vielfältige Tritt-Attacken sind sein\n"
        "ganzer Stolz, aber ein Stoß mit seiner\n"
        "Stirn, die durch sein Feuer erhitzt wurde,\n"
        "hat es ebenfalls in sich."),
    [SPECIES_CINDERACE] = COMPOUND_STRING(
        "Es erschafft einen Ball aus Flammen, mit\n"
        "dem es seine Gegner blendet und in Schach\n"
        "hält."),
    [SPECIES_CINDERACE_GMAX] = COMPOUND_STRING(
        "Vom Kampfgeist erfüllt, verfehlt der\n"
        "riesige Feuerball nie sein Ziel und röstet\n"
        "Gegner völlig."),
    [SPECIES_SOBBLE] = COMPOUND_STRING(
        "Es ist extrem vorsichtig. Wenn sich ein\n"
        "Kampf nicht vermeiden lässt, greift es\n"
        "erst an, nachdem es sich getarnt hat."),
    [SPECIES_DRIZZILE] = COMPOUND_STRING(
        "Es ist hochintelligent, aber zugleich\n"
        "lustlos und faul. Daher verteidigt es sein\n"
        "Revier, indem es Fallen aufstellt."),
    [SPECIES_INTELEON] = COMPOUND_STRING(
        "Es präsentiert sich gern gesittet, aber im\n"
        "Herzen ist und bleibt es ein Faulpelz.\n"
        "Lässt sein Trainer es aus den Augen, gönnt\n"
        "es sich eine Auszeit."),
    [SPECIES_INTELEON_GMAX] = COMPOUND_STRING(
        "Seine Aquaknarre schießt mit Mach 7. Beim\n"
        "Zielen misst es mit dem Kamm Wind und\n"
        "Temperatur."),
    [SPECIES_SKWOVET] = COMPOUND_STRING(
        "Egal, wie sehr es sich auch vollstopft, es\n"
        "lebt in ständiger Sorge vor dem nächsten\n"
        "Hungeranfall und hortet daher Beeren in\n"
        "Schweif und Backen."),
    [SPECIES_GREEDENT] = COMPOUND_STRING(
        "Sein Schweif ist etwa doppelt so lang wie\n"
        "sein Körper. Es umwickelt damit von\n"
        "Bäumen gefallene Beeren und trägt sie mit\n"
        "sich fort."),
    [SPECIES_ROOKIDEE] = COMPOUND_STRING(
        "Weibliche Meikro sind deutlich\n"
        "empfindlicher als männliche. Beschmutzt\n"
        "jemand ihre Flügel, picken sie ihn\n"
        "wutentbrannt mit dem Schnabel nieder."),
    [SPECIES_CORVISQUIRE] = COMPOUND_STRING(
        "Es ist sehr klug und erlernt mit\n"
        "Leichtigkeit die Handhabung von\n"
        "Werkzeug, das es mit seinem Schnabel oder\n"
        "den Krallen bedienen kann."),
    [SPECIES_CORVIKNIGHT] = COMPOUND_STRING(
        "Obwohl seine Flügel nun deutlich schwerer\n"
        "sind, da sie zum Teil aus Stahl bestehen,\n"
        "segelt es mit Leichtigkeit durch die\n"
        "Lüfte."),
    [SPECIES_CORVIKNIGHT_GMAX] = COMPOUND_STRING(
        "Mit Gigadynamax-Energie erzeugen seine\n"
        "Flügel Winde, stärker als jeder Orkan."),
    [SPECIES_BLIPBUG] = COMPOUND_STRING(
        "Dieses Pokémon trifft man oft auf\n"
        "Feldern an. Mit den Haaren, die an seinem\n"
        "Körper wachsen, spürt es, was in der\n"
        "Umgebung vor sich geht."),
    [SPECIES_DOTTLER] = COMPOUND_STRING(
        "Im Inneren seines Panzers wächst es.\n"
        "Während es sich auf die Entwicklung\n"
        "vorbereitet, prüft es mit seinen\n"
        "Psycho-Kräften, was im Freien geschieht."),
    [SPECIES_ORBEETLE] = COMPOUND_STRING(
        "Indem es Psycho-Kräfte ausstrahlt,\n"
        "erfasst es die Umgebung. Seine\n"
        "Observation umfasst dabei einen\n"
        "beeindruckenden Umkreis von 10 km."),
    [SPECIES_ORBEETLE_GMAX] = COMPOUND_STRING(
        "Sein Gehirn ist gewaltig gewachsen. Sein\n"
        "Verstand und seine Psychokräfte sind\n"
        "überwältigend."),
    [SPECIES_NICKIT] = COMPOUND_STRING(
        "Es ist sehr vorsichtig und gerissen.\n"
        "Nachdem es Futter stibitzt hat, macht es\n"
        "sich davon und verwischt dabei seine\n"
        "Spuren mit seinem Schweif."),
    [SPECIES_THIEVUL] = COMPOUND_STRING(
        "Dank seines agilen Körpers und seiner\n"
        "scharfen Klauen ist es ihm ein Leichtes,\n"
        "überall Futter und Eier zu stehlen.\n"
        "Bellektro ist sein Erzfeind."),
    [SPECIES_GOSSIFLEUR] = COMPOUND_STRING(
        "Viele Leute werden ihre Trainer, weil sie\n"
        "es niedlich finden, wie diese Pokémon in\n"
        "sanften Brisen herumwirbeln und voller\n"
        "Freude singen."),
    [SPECIES_ELDEGOSS] = COMPOUND_STRING(
        "Aus dem Flaum auf seinem Kopf werden\n"
        "wunderschöne, glänzende Fäden\n"
        "gesponnen. Die Galar-Region ist bekannt\n"
        "für dieses Produkt."),
    [SPECIES_WOOLOO] = COMPOUND_STRING(
        "Werden seine Haare zu lang, kann es sich\n"
        "nicht mehr bewegen. Der aus Wollys Wolle\n"
        "gewobene Stoff ist unglaublich robust."),
    [SPECIES_DUBWOOL] = COMPOUND_STRING(
        "Seine prächtig gewachsenen Hörner dienen\n"
        "dazu, dem anderen Geschlecht zu\n"
        "imponieren. Es nutzt sie nicht als Waffe."),
    [SPECIES_CHEWTLE] = COMPOUND_STRING(
        "Bei einem beliebten Kinderspiel hebt man\n"
        "Äste hoch, in die sich Kamehaps verbissen\n"
        "haben, und vergleicht, welches am\n"
        "längsten hängen bleibt."),
    [SPECIES_DREDNAW] = COMPOUND_STRING(
        "Dieses Pokémon liegt an Ufern auf der\n"
        "Lauer. Nähert sich Beute, um Wasser zu\n"
        "trinken, streckt es seinen Hals weit aus\n"
        "und beißt beherzt zu."),
    [SPECIES_DREDNAW_GMAX] = COMPOUND_STRING(
        "In Galar erzählt man, es habe einen Berg\n"
        "zerkaut und mit dem Geröll eine Flut\n"
        "gestoppt."),
    [SPECIES_YAMPER] = COMPOUND_STRING(
        "Im Austausch gegen Leckerlis hilft dieser\n"
        "kleine Vielfraß Menschen bei der Arbeit.\n"
        "Beim Rennen wird es von knisternder\n"
        "Elektrizität umhüllt."),
    [SPECIES_BOLTUND] = COMPOUND_STRING(
        "Mit Elektrizität verstärkt es seine\n"
        "Beinkraft. So erreicht es mit Leichtigkeit\n"
        "eine Höchstgeschwindigkeit von über 90\n"
        "km/h."),
    [SPECIES_ROLYCOLY] = COMPOUND_STRING(
        "Bruchstücke der Oberfläche dieses\n"
        "Pokémon, die altersbedingt herabfallen,\n"
        "werden seit jeher als Brennstoffersatz\n"
        "für Steinkohle verwendet."),
    [SPECIES_CARKOL] = COMPOUND_STRING(
        "Der Kohlehaufen auf seinem Rücken\n"
        "zerfällt selbst bei sehr schneller\n"
        "Fortbewegung nicht, was an dem Teer\n"
        "liegt, den es darin produziert."),
    [SPECIES_COALOSSAL] = COMPOUND_STRING(
        "Es schüttelt seinen Körper kräftig und\n"
        "verstreut so ringsum die Steinkohle von\n"
        "seinem lodernden Rücken, um andere\n"
        "einzuschüchtern."),
    [SPECIES_COALOSSAL_GMAX] = COMPOUND_STRING(
        "Sein Körper ist ein riesiger Ofen. Mit\n"
        "Gigadynamax-Energie brennt sein Feuer\n"
        "über 2.000 Grad heiß."),
    [SPECIES_APPLIN] = COMPOUND_STRING(
        "Dieses Pokémon lebt im Inneren eines\n"
        "Apfels. Ohne diesen verliert sein Körper\n"
        "Flüssigkeit, wodurch es schwächer wird."),
    [SPECIES_FLAPPLE] = COMPOUND_STRING(
        "Schäden an seinem Apfel repariert es mit\n"
        "seiner Körperflüssigkeit. Die Äpfel von\n"
        "kampferprobten Drapfel sind lehmfarben."),
    [SPECIES_FLAPPLE_GMAX] = COMPOUND_STRING(
        "Durch Gigadynamax-Energie erzeugt es\n"
        "viel mehr Nektar und sieht aus wie ein\n"
        "riesiger Apfel."),
    [SPECIES_APPLETUN] = COMPOUND_STRING(
        "Nähern sich Ferkuli, um Schlapfel den\n"
        "süßen Nektar vom Rücken zu schlecken,\n"
        "spuckt es klebrigen Nektar auf sie, um sie\n"
        "zu vertreiben."),
    [SPECIES_APPLETUN_GMAX] = COMPOUND_STRING(
        "Gigadynamax-Energie hat seinen Nektar\n"
        "verdickt. So fängt er mehr Schaden ab als\n"
        "zuvor."),
    [SPECIES_DIPPLIN] = COMPOUND_STRING(
        "Im Apfel leben die sich gegenseitig\n"
        "helfenden “Kopfel“ und “Schwanzel“. Beim\n"
        "Ersten ragt der Kopf heraus, beim Zweiten\n"
        "der Schwanz."),
    [SPECIES_HYDRAPPLE] = COMPOUND_STRING(
        "Es entfaltet seine wahre Stärke, wenn\n"
        "sich die zusammenlebende launische\n"
        "Gruppe sogenannter “Schlangel“\n"
        "ausnahmsweise mal einig ist."),
    [SPECIES_SILICOBRA] = COMPOUND_STRING(
        "Da seine großen Nasenlöcher darauf\n"
        "spezialisiert sind, Sand zu verschießen,\n"
        "eignen sie sich nicht gut dazu, Gerüche zu\n"
        "unterscheiden."),
    [SPECIES_SANDACONDA] = COMPOUND_STRING(
        "Der von ihm ausgespiene Sand enthält\n"
        "spitzen Kies, bei dem es sich eigentlich\n"
        "um Sand handelt, der durch seinen Speichel\n"
        "erhärtet wurde."),
    [SPECIES_SANDACONDA_GMAX] = COMPOUND_STRING(
        "Über eine Million Tonnen Sand wirbeln um\n"
        "seinen Körper, stark genug, um Hochhäuser\n"
        "zu zermahlen."),
    [SPECIES_CRAMORANT] = COMPOUND_STRING(
        "Sein Gedächtnis ist schlecht, aber indem\n"
        "es so wenig Energie wie möglich für sein\n"
        "Gehirn nutzt, kann es sie stattdessen zum\n"
        "Kämpfen verwenden."),
    [SPECIES_CRAMORANT_GULPING] = COMPOUND_STRING(
        "Aus Gier wollte es ein Pikuda ganz\n"
        "schlucken. Nun steckt es ihm im Hals fest."),
    [SPECIES_CRAMORANT_GORGING] = COMPOUND_STRING(
        "Ihm steckt versehentlich ein Pikachu im\n"
        "Schlund. Es würgt ein wenig, stört sich\n"
        "aber kaum daran."),
    [SPECIES_ARROKUDA] = COMPOUND_STRING(
        "Beute erlegt es durch Stoßangriffe mit\n"
        "seinem harten, spitzen Kiefer. Wegen\n"
        "seines schlechten Sehvermögens ist die\n"
        "Erfolgsquote jedoch gering."),
    [SPECIES_BARRASKEWDA] = COMPOUND_STRING(
        "Es schwimmt mit einer Geschwindigkeit\n"
        "von über 100 Knoten und streitet sich mit\n"
        "Gruppen von Normifin erbittert um Futter."),
    [SPECIES_TOXEL] = COMPOUND_STRING(
        "Dieses selbstsüchtige und verzogene\n"
        "Pokémon speichert Gift und Elektrizität\n"
        "in zwei separaten Säcken in seinem\n"
        "Körper."),
    [SPECIES_TOXTRICITY_AMPED] = COMPOUND_STRING(
        "Durch wildes Kratzen an seinem\n"
        "Brustfortsatz erzeugt es Stromstöße, die\n"
        "mit Leichtigkeit eine Stärke von 15 000\n"
        "Volt übersteigen."),
    [SPECIES_TOXTRICITY_LOW_KEY] = COMPOUND_STRING(
        "Es erzeugt 15.000 Volt und blickt auf\n"
        "jeden herab, der es herausfordert."),
    [SPECIES_SIZZLIPEDE] = COMPOUND_STRING(
        "Es nimmt Beute mit seinem aufgeheizten\n"
        "Körper in die Mangel. Sobald sie gut\n"
        "durchgebraten ist, frisst es sie\n"
        "genüsslich."),
    [SPECIES_CENTISKORCH] = COMPOUND_STRING(
        "Es ist angriffslustig veranlagt. Sein\n"
        "entflammter Körper und sein großes,\n"
        "scharfes Mundwerkzeug stellen eine\n"
        "enorme Gefahr dar."),
    [SPECIES_CENTISKORCH_GMAX] = COMPOUND_STRING(
        "Seine Hitze bringt Luftströmungen\n"
        "durcheinander. Manchmal entstehen\n"
        "dadurch sogar Stürme."),
    [SPECIES_CLOBBOPUS] = COMPOUND_STRING(
        "Sein Verstand ist ungefähr auf dem Level\n"
        "eines dreijährigen Kindes. Es macht ihm\n"
        "nichts aus, dass seine Tentakel oft\n"
        "abreißen, da sie nachwachsen."),
    [SPECIES_GRAPPLOCT] = COMPOUND_STRING(
        "Um sein Können zu testen, kommt es an\n"
        "Land und begibt sich auf die Suche nach\n"
        "Gegnern. Sind die Kämpfe vorbei, kehrt es\n"
        "ins Meer zurück."),
    [SPECIES_SINISTEA_PHONY] = COMPOUND_STRING(
        "Dieses Pokémon dringt in den Körper\n"
        "derjenigen ein, die von ihm trinken, und\n"
        "raubt ihnen von innen Lebensenergie. Es\n"
        "schmeckt scheußlich."),
    [SPECIES_SINISTEA_ANTIQUE] = COMPOUND_STRING(
        "Der Wirbel in seinem Körper ist seine\n"
        "Schwachstelle. Wird umgerührt, wird ihm\n"
        "schwindelig."),
    [SPECIES_POLTEAGEIST_PHONY] = COMPOUND_STRING(
        "Es kriecht in Teekannen und ergießt sich\n"
        "über nicht ausgetrunkenen Schwarztee,\n"
        "um sich zu vermehren."),
    [SPECIES_POLTEAGEIST_ANTIQUE] = COMPOUND_STRING(
        "Trainer, denen es vertraut, dürfen ein\n"
        "winziges Schlückchen seines Tees\n"
        "probieren."),
    [SPECIES_HATENNA] = COMPOUND_STRING(
        "Es nimmt die Gefühle anderer Lebewesen\n"
        "wahr. Man sollte es jedoch nicht allzu\n"
        "lang starken Emotionen aussetzen, da es\n"
        "sonst ermattet."),
    [SPECIES_HATTREM] = COMPOUND_STRING(
        "Entdeckt es jemanden, der starke\n"
        "Emotionen aussendet, bringt es ihn sofort\n"
        "zum Schweigen, indem es ihn mit den\n"
        "Zöpfen bewusstlos schlägt."),
    [SPECIES_HATTERENE] = COMPOUND_STRING(
        "Bei Wäldern ohne Anzeichen von Leben\n"
        "sollte man Vorsicht walten lassen. Es ist\n"
        "gut möglich, dass man sich im Revier eines\n"
        "Silembrim befindet."),
    [SPECIES_HATTERENE_GMAX] = COMPOUND_STRING(
        "Es spürt Gefühle aus über 50 km\n"
        "Entfernung. Bemerkt es Feindseligkeit,\n"
        "greift es sofort an."),
    [SPECIES_IMPIDIMP] = COMPOUND_STRING(
        "Bähmon leben in Gruppen, innerhalb derer\n"
        "sie sich gegenseitig Streiche spielen und\n"
        "einander ärgern. So werden sie immer\n"
        "besser darin."),
    [SPECIES_MORGREM] = COMPOUND_STRING(
        "Es absorbiert negative Gefühle und\n"
        "wandelt sie in Energie um. Bei Pessimisten\n"
        "ist es sehr beliebt."),
    [SPECIES_GRIMMSNARL] = COMPOUND_STRING(
        "Es ist in den Tiefen von Wäldern zu Hause.\n"
        "Trotz seiner stattlichen Entwicklung hört\n"
        "es nicht auf, Schabernack zu treiben."),
    [SPECIES_GRIMMSNARL_GMAX] = COMPOUND_STRING(
        "Gigadynamax-Energie ließ mehr Haare\n"
        "sprießen. Damit springt es über das\n"
        "höchste Gebäude der Welt."),
    [SPECIES_MILCERY] = COMPOUND_STRING(
        "Wenn es angegriffen wird, stürzt es sich\n"
        "auf den Feind. Ist dieser blind vor lauter\n"
        "Sahne oder verblüfft vom leckeren\n"
        "Geschmack, flieht es."),
    [SPECIES_ALCREMIE_GMAX] = COMPOUND_STRING(
        "Pokusan, die gut behandelt werden,\n"
        "produzieren besonders leckere Sahne.\n"
        "Trainer kümmern sich daher immer sehr\n"
        "liebevoll um diese Pokémon."),
    [SPECIES_FALINKS] = COMPOUND_STRING(
        "Dieses Pokémon besteht aus fünf\n"
        "Untergebenen und einem Anführer. Die\n"
        "Befehle des Anführers werden nie in Frage\n"
        "gestellt."),
    [SPECIES_FALINKS_MEGA] = COMPOUND_STRING(
        "Es hat die ultimative Kampfformation\n"
        "angenommen. Sie gelingt nur mit dem\n"
        "stärksten Zusammenhalt."),
    [SPECIES_PINCURCHIN] = COMPOUND_STRING(
        "Es ist so furchtsam, dass es schon durch\n"
        "die bloße Berührung mit einer Alge vor\n"
        "Schreck Strom entlädt. Seine Lippen\n"
        "leiten keine Elektrizität."),
    [SPECIES_SNOM] = COMPOUND_STRING(
        "Mit den inneren Organen verstärkt es die\n"
        "Kälte, die es mit dem Schnee aufnimmt.\n"
        "Dadurch kann es Stacheln formen, die wie\n"
        "Eiszapfen aussehen."),
    [SPECIES_FROSMOTH] = COMPOUND_STRING(
        "Seine großen Flügel setzen beim Fliegen\n"
        "eine Eiseskälte frei, wodurch es\n"
        "Schneestürme auslöst. Klares\n"
        "Schmelzwasser trinkt es besonders gern."),
    [SPECIES_STONJOURNER] = COMPOUND_STRING(
        "Es verbringt sein Leben damit,\n"
        "Sonnenuntergänge zu beobachten und mit\n"
        "seinen 200 kg schweren Beinen aus Stein\n"
        "über Wiesen zu spazieren."),
    [SPECIES_EISCUE_ICE] = COMPOUND_STRING(
        "Das Eis um seinen Kopf schmeckt leicht\n"
        "salzig. Mithilfe von Meeresströmungen ist\n"
        "es aus einer weit entfernten, kalten\n"
        "Region hergekommen."),
    [SPECIES_EISCUE_NOICE] = COMPOUND_STRING(
        "Seine Kopfhaare sind mit dem Gehirn\n"
        "verbunden. Grübelt es, kühlen sie die Luft\n"
        "ringsum."),
    [SPECIES_INDEEDEE_M] = COMPOUND_STRING(
        "Es hält sich stets an der Seite seines\n"
        "Trainers auf und nutzt Psycho-Kräfte, um\n"
        "dessen Handlungen zu erahnen und sich um\n"
        "ihn kümmern zu können."),
    [SPECIES_INDEEDEE_F] = COMPOUND_STRING(
        "Sie dienen Menschen und Pokémon, um\n"
        "Dankbarkeit zu sammeln. Weibchen sind\n"
        "gute Babysitter."),
    [SPECIES_MORPEKO_FULL_BELLY] = COMPOUND_STRING(
        "Da sein Magen klein ist, wird es sofort\n"
        "hungrig, wenn es nicht ständig die Samen\n"
        "aus seinen Taschen frisst."),
    [SPECIES_MORPEKO_HANGRY] = COMPOUND_STRING(
        "Großer Hunger macht es gewalttätig. Der\n"
        "Strom in seinen Backen wird zu\n"
        "Unlicht-Energie."),
    [SPECIES_CUFANT] = COMPOUND_STRING(
        "Kupfanti kann ein Gewicht von 5 t\n"
        "stemmen. Morgens macht es sich mit\n"
        "seiner Herde auf den Weg zu Höhlen, wo es\n"
        "Erz zum Fressen sucht."),
    [SPECIES_COPPERAJAH] = COMPOUND_STRING(
        "Es ist sehr stolz und mürrisch. Exemplare\n"
        "mit leuchtend grüner Haut werden von\n"
        "ihren Artgenossen besonders stark\n"
        "respektiert."),
    [SPECIES_COPPERAJAH_GMAX] = COMPOUND_STRING(
        "Nach dem Gigadynamax zerstört seine\n"
        "riesige Nase große Gebäude mit einem\n"
        "einzigen Schlag."),
    [SPECIES_DRACOZOLT] = COMPOUND_STRING(
        "Mit den kräftigen Muskeln in seinem\n"
        "Schwanz erzeugt es Elektrizität. Sein\n"
        "Oberkörper ist im Vergleich zu seinem\n"
        "Unterkörper zu klein."),
    [SPECIES_ARCTOZOLT] = COMPOUND_STRING(
        "In der Urzeit lebte es am Strand und\n"
        "konnte mit seinem kalten Körper Futter\n"
        "haltbar machen. Es starb wegen seiner\n"
        "trägen Bewegungen aus."),
    [SPECIES_DRACOVISH] = COMPOUND_STRING(
        "Seine außergewöhnlich kräftigen Beine\n"
        "lassen es zwar über 60 km/h schnell\n"
        "laufen, doch atmen kann es nur unter\n"
        "Wasser."),
    [SPECIES_ARCTOVISH] = COMPOUND_STRING(
        "Kein Angriff konnte seine Gesichtshaut\n"
        "verletzen, doch es war in seiner Atmung\n"
        "eingeschränkt und starb daher aus."),
    [SPECIES_DURALUDON] = COMPOUND_STRING(
        "Sein metallener Körper ist robust, aber\n"
        "heizt sich schnell auf. Um einen Hitzestau\n"
        "zu verhindern, leitet es Wärme durch\n"
        "Schlitze im Schwanz ab."),
    [SPECIES_DURALUDON_GMAX] = COMPOUND_STRING(
        "Seine Zellen sind selbst für\n"
        "Stahl-Pokémon außergewöhnlich hart. Sein\n"
        "Körper widersteht Erdbeben."),
    [SPECIES_ARCHALUDON] = COMPOUND_STRING(
        "Auf der Suche nach Futter gräbt es in den\n"
        "Bergen Löcher. Es ist so robust, dass es\n"
        "ihm auch nichts ausmacht, wenn diese\n"
        "über ihm einstürzen."),
    [SPECIES_DREEPY] = COMPOUND_STRING(
        "Es beißt sich oft an Scampisto fest, ohne\n"
        "dieses zu fressen. Das hält man für eine\n"
        "Angewohnheit aus einer Zeit, als Grolldra\n"
        "noch am Leben war."),
    [SPECIES_DRAKLOAK] = COMPOUND_STRING(
        "In der Lunge sammelt es Energie, die es\n"
        "dann abschießt. Es kümmert sich so lange\n"
        "um Grolldra, bis dieses ausgewachsen ist."),
    [SPECIES_DRAGAPULT] = COMPOUND_STRING(
        "Das schnellste Exemplar einer Gruppe ist\n"
        "immer von Grolldra umgeben, die darauf\n"
        "aus sind, mit Schallgeschwindigkeit zu\n"
        "fliegen."),
    [SPECIES_ZACIAN_HERO] = COMPOUND_STRING(
        "Man sagt, es sei wie ein älteres\n"
        "Geschwisterteil, aber auch wie ein Rivale\n"
        "zu Zamazenta, welches in einen langen\n"
        "Schlaf gefallen war."),
    [SPECIES_ZACIAN_CROWNED] = COMPOUND_STRING(
        "Es kann alles mit einem Hieb zerteilen.\n"
        "Man nannte es das Schwert des\n"
        "Feenkönigs."),
    [SPECIES_ZAMAZENTA_HERO] = COMPOUND_STRING(
        "Dieses Pokémon fiel in Form einer\n"
        "Steinstatue in solch einen langen Schlaf,\n"
        "dass es in Vergessenheit geraten ist."),
    [SPECIES_ZAMAZENTA_CROWNED] = COMPOUND_STRING(
        "Es wehrt jeden Angriff ab. Man nannte es\n"
        "das Schild des Kampfmeisters."),
    [SPECIES_ETERNATUS] = COMPOUND_STRING(
        "Es steckte in einem Meteorit, der vor 20\n"
        "000 Jahren herabstürzte. Es scheint in\n"
        "Verbindung mit dem Dynamax-Phänomen zu\n"
        "stehen."),
    [SPECIES_ETERNATUS_ETERNAMAX] = COMPOUND_STRING(
        "Durch Roses Eingreifen hat es alle Energie\n"
        "Galars aufgenommen und ist völlig\n"
        "überladen."),
    [SPECIES_KUBFU] = COMPOUND_STRING(
        "Zieht es an dem langen weißen Fell an\n"
        "seinem Hinterkopf, steigert das seinen\n"
        "Kampfgeist und aus seiner Körpermitte\n"
        "steigt Kraft empor."),
    [SPECIES_URSHIFU_SINGLE_STRIKE] = COMPOUND_STRING(
        "Wulaosu lebt in den Bergen einer fernen\n"
        "Region. Um die Beine zu stählen und seine\n"
        "Kampftechnik zu verbessern, rennt es\n"
        "steile Klippen entlang."),
    [SPECIES_URSHIFU_SINGLE_STRIKE_GMAX] = COMPOUND_STRING(
        "Man nennt es die Verkörperung der Wut.\n"
        "Sein Schrei soll alles Böse aus der Welt\n"
        "vertreiben."),
    [SPECIES_URSHIFU_RAPID_STRIKE] = COMPOUND_STRING(
        "Diese Form besiegt Gegner mit vielen\n"
        "Schlägen, die unaufhörlich fließen wie ein\n"
        "Fluss."),
    [SPECIES_URSHIFU_RAPID_STRIKE_GMAX] = COMPOUND_STRING(
        "Es wartet auf einem Bein auf den\n"
        "richtigen Moment, ohne auch nur zu\n"
        "zucken."),
    [SPECIES_CALYREX_SHADOW_MEGA] = COMPOUND_STRING(
        "Das Band zu Phantoross leuchtet in\n"
        "zartem Rosa. Der König reitet so\n"
        "schnell, dass Gegner nur sein\n"
        "leuchtendes Nachbild sehen."),
    [SPECIES_CALYREX_ICE_MEGA] = COMPOUND_STRING(
        "Der Eispanzer von Polaross wird so\n"
        "dick wie ein Gletscher. Es bewegt sich\n"
        "langsam, doch jeder Tritt zertrümmert\n"
        "einen Berg."),
    [SPECIES_EXPLOUD_MEGA] = COMPOUND_STRING(
        "Seine Lautsprecher-Röhren glühen vor\n"
        "Schallenergie. Ein einziger Schrei ist\n"
        "lauter als ein Sturm und über das\n"
        "ganze Meer zu hören."),
    [SPECIES_YVELTAL_MEGA] = COMPOUND_STRING(
        "Breitet es seine blutroten Flügel aus,\n"
        "verdunkelt sich die Sonne. In der\n"
        "Finsternis, die es herbeiruft, kennt\n"
        "seine Kraft keine Grenzen."),
    [SPECIES_XERNEAS_MEGA] = COMPOUND_STRING(
        "Sein Körper nimmt das Grün eines\n"
        "uralten Waldes an. Wo es geht, blühen\n"
        "Blumen, und ein Polarlicht erhellt den\n"
        "Nachthimmel."),
    [SPECIES_FLYGON_MEGA] = COMPOUND_STRING(
        "Seine roten Linsen werden zu großen\n"
        "Facettenaugen. Seine Flügel schlagen\n"
        "so schnell, dass sie wie ein Schwarm\n"
        "aus tausend Käfern singen."),
    [SPECIES_VIVILLON_MEGA] = COMPOUND_STRING(
        "Seine Flügel leuchten in den Farben\n"
        "aller Länder zugleich. Die Schuppen,\n"
        "die es verstreut, schützen es vor\n"
        "jedem ersten Treffer."),
    [SPECIES_GOGOAT_MEGA] = COMPOUND_STRING(
        "Seine Hörner werden zu einer Krone aus\n"
        "Wurzeln. Wo es aufstampft, sprießt\n"
        "Gras, und der Boden selbst erhebt sich\n"
        "mit ihm."),
    [SPECIES_VOLCANION_MEGA] = COMPOUND_STRING(
        "Sein Arm wird zur Dampfkanone. Ein\n"
        "Schuss schmilzt Stein und spaltet\n"
        "einen Hügel."),
    [SPECIES_ETERNATUS_MEGA] = COMPOUND_STRING(
        "Sein Kern brennt heller als ein Stern.\n"
        "Das Gift, das es verströmt, bedeckt\n"
        "das ganze Kampffeld und zehrt an\n"
        "seinen Gegnern."),
    [SPECIES_LUNATONE_MEGA] = COMPOUND_STRING(
        "In Neumondnächten wird es dunkel wie\n"
        "ein Schatten. Sein Auge glüht, und\n"
        "jedes Licht um es herum erlischt."),
    [SPECIES_SOLROCK_MEGA] = COMPOUND_STRING(
        "Seine Strahlen brennen wie die\n"
        "Mittagssonne. Die Hitze, die es\n"
        "abgibt, lässt Flüsse austrocknen und\n"
        "die Luft über ihm flimmern."),
    [SPECIES_HO_OH_MEGA] = COMPOUND_STRING(
        "Seine Federn glühen in\n"
        "Regenbogenfeuer. Fällt es, erhebt es\n"
        "sich aus seiner Asche und strahlt\n"
        "heller als zuvor."),
    [SPECIES_LUGIA_MEGA] = COMPOUND_STRING(
        "Es schläft am Grund des Meeres und\n"
        "beruhigt die Wellen mit seinem Geist.\n"
        "Seine Gedanken sind über den ganzen\n"
        "Ozean zu spüren."),
    [SPECIES_GROUDON_MEGA] = COMPOUND_STRING(
        "Durch die Risse seines Körpers fließt\n"
        "Magma. Mit jedem Schritt schmilzt der\n"
        "Boden zu einem Meer aus glühendem\n"
        "Gestein."),
    [SPECIES_KYOGRE_MEGA] = COMPOUND_STRING(
        "Es taucht ins Polarmeer, und sein\n"
        "Körper wird zu Eis. Wo es schwimmt,\n"
        "gefrieren die Wellen, und es beginnt\n"
        "zu schneien."),
    [SPECIES_REGIGIGAS_MEGA] = COMPOUND_STRING(
        "Auf seinem Körper wachsen Moos und\n"
        "uralte Bäume. Es soll ganze Kontinente\n"
        "mit der Kraft seiner Wurzeln gezogen\n"
        "haben."),
    [SPECIES_RAYQUAZA_PRIMAL] = COMPOUND_STRING(
        "Durch die Kraft der Jadekugel kehrt es\n"
        "zu seiner ältesten Form zurück. Wohin\n"
        "es auch fliegt, folgt ihm der Donner."),
    [SPECIES_ZOROARK_MEGA] = COMPOUND_STRING(
        "Seine Illusionen werden zu echten\n"
        "Geistern. Gegner schlagen nach seinem\n"
        "Schatten, während das echte Zoroark\n"
        "hinter ihnen lacht."),
    [SPECIES_ZOROARK_HISUI_MEGA] = COMPOUND_STRING(
        "In seiner Mähne brennt der Groll\n"
        "seiner gefallenen Gefährten. Mit jedem\n"
        "Freund, den es verliert, werden seine\n"
        "Flüche schrecklicher."),
    [SPECIES_LUXRAY_MEGA] = COMPOUND_STRING(
        "Seine goldenen Augen sehen durch Wände\n"
        "und jede List. Nichts, was seine\n"
        "Gegner verbergen, bleibt vor ihm\n"
        "verborgen."),
    [SPECIES_GALVANTULA_MEGA] = COMPOUND_STRING(
        "Es spinnt ein Netz aus reinem Blitz\n"
        "über das ganze Kampffeld. Solange\n"
        "Voltula in der Nähe ist, kann es\n"
        "niemand zerreißen."),
    [SPECIES_TROPIUS_MEGA] = COMPOUND_STRING(
        "Seine Blätter werden zu\n"
        "Drachenflügeln. Die Früchte an seinem\n"
        "Hals leuchten wie eine kleine Sonne\n"
        "und lassen die Luft flimmern."),
    [SPECIES_FURRET_MEGA] = COMPOUND_STRING(
        "Es rollt seinen langen Körper ein und\n"
        "schnellt auf den Gegner zu. Mit jedem\n"
        "Schlag wird es schneller, bis ihm kein\n"
        "Auge mehr folgen kann."),
    [SPECIES_FLAMIGO_MEGA] = COMPOUND_STRING(
        "Auf einem Bein stehend, tritt es mit\n"
        "dem anderen schneller zu, als das Auge\n"
        "sehen kann. Seine Krallen spalten\n"
        "einen Felsbrocken."),
    [SPECIES_FERNAWN] = COMPOUND_STRING(
        "Der Turmalin auf seiner Stirn\n"
        "leuchtet, bevor Regen oder Gefahr\n"
        "kommt. Trotz wackliger Beine tritt es\n"
        "nie in eine Falle."),
    [SPECIES_STAGLADE] = COMPOUND_STRING(
        "Sein junges Geweih fängt die Gedanken\n"
        "des Waldes auf. Lautlos führt es\n"
        "verirrte Reisende nach Hause."),
    [SPECIES_ORACERVID] = COMPOUND_STRING(
        "Das Orakel von Eternia. Ein Auge im\n"
        "Geweih sieht, was war, das andere, was\n"
        "sein wird. Es spricht nur in Träumen."),
    [SPECIES_KINDLUP] = COMPOUND_STRING(
        "Wenn es sich freut, sprühen Funken von\n"
        "seinen Ohrspitzen. Es kläfft alles an,\n"
        "was größer ist, und das ist eine\n"
        "Menge."),
    [SPECIES_RIMEWULF] = COMPOUND_STRING(
        "Seine Mähne brennt, sein Schweif ist\n"
        "gefroren. Beide Kräfte ringen in ihm,\n"
        "und nur im Lauf bleiben sie im\n"
        "Gleichgewicht."),
    [SPECIES_FENRIGORE] = COMPOUND_STRING(
        "Die Klinge von Eternia. Sommer und\n"
        "Winter sollen begonnen haben, als es\n"
        "Sonne und Mond biss. Sein Heulen teilt\n"
        "den Himmel."),
    [SPECIES_GILLKIN] = COMPOUND_STRING(
        "Es kostet von jeder Pfütze. Bricht\n"
        "eine Kieme ab, wächst sie über Nacht\n"
        "nach und ist noch bunter als zuvor."),
    [SPECIES_AXOLURK] = COMPOUND_STRING(
        "Es mischt das Gift seiner Kiemen mit\n"
        "Quellwasser und füllt es in Flaschen.\n"
        "Beim Lauern verrät es sich durch sein\n"
        "Kichern."),
    [SPECIES_TOXOLOTL] = COMPOUND_STRING(
        "Der Alchemist von Eternia sucht das\n"
        "Elixier des ewigen Lebens. Ein Tropfen\n"
        "seines Gebräus heilt oder vergiftet,\n"
        "ganz nach Laune."),
    [SPECIES_ORACERVID_MEGA] = COMPOUND_STRING(
        "Ein Ring aus Turmalinen umkreist sein\n"
        "Geweih. Alle Augen sind offen, und es\n"
        "sieht jede mögliche Zukunft zugleich."),
    [SPECIES_FENRIGORE_MEGA] = COMPOUND_STRING(
        "Drei Feuerschweife und eine Mähne aus\n"
        "Eis brechen aus ihm hervor. Über ihm\n"
        "brennt der Nachthimmel in den Farben\n"
        "des Polarlichts."),
    [SPECIES_TOXOLOTL_MEGA] = COMPOUND_STRING(
        "Es hat sein eigenes Elixier getrunken.\n"
        "Seine Kiemen sind zu einem leuchtenden\n"
        "Mantel gewachsen, und jeder Tropfen\n"
        "vergiftet den Boden."),
    [SPECIES_TOXIKIT] = COMPOUND_STRING(
        "Es döst unter Tollkirschen und trägt\n"
        "eine Beere hinter dem Ohr. Ihm schadet\n"
        "das Gift nicht, doch streichelnde\n"
        "Hände werden taub."),
    [SPECIES_STRAYVENN] = COMPOUND_STRING(
        "Nachts herrscht es über die\n"
        "Hinterhöfe. Vor jedem Kampf taucht es\n"
        "seine Krallen in sein giftgetränktes\n"
        "Halstuch."),
    [SPECIES_BELLADONYX] = COMPOUND_STRING(
        "Der Duft seiner Blüten ist süß und\n"
        "betäubend. Es verbeugt sich höflich,\n"
        "und da schläft sein Gegner schon."),
    [SPECIES_HOOPLET] = COMPOUND_STRING(
        "Es gräbt sein Nest in sandige Ufer und\n"
        "stochert mit dem langen Schnabel nach\n"
        "Futter. Erschrickt es, stellt es die\n"
        "Haube auf."),
    [SPECIES_PHAROOPOE] = COMPOUND_STRING(
        "Die alten Könige der Wüste trugen\n"
        "seine Federn in ihren Kronen. Mit\n"
        "einem Flügelschlag türmt es Wände aus\n"
        "Sand auf."),
    [SPECIES_CHIMELET] = COMPOUND_STRING(
        "Das Glöckchen am Schweif klingt bei\n"
        "jedem Schritt. Es ahmt jeden Ton nach\n"
        "und summt sich mit seinen\n"
        "Trompetenhörnern in den Schlaf."),
    [SPECIES_ARPEGGON] = COMPOUND_STRING(
        "Seine Flügel sind bespannt wie eine\n"
        "Harfe. Weht der Wind durch die\n"
        "Bergtäler, musizieren ganze Schwärme\n"
        "miteinander."),
    [SPECIES_CRESCENDRAKE] = COMPOUND_STRING(
        "Ein lebendes Orchester. Sein Lied\n"
        "beginnt als Flüstern und endet als\n"
        "Sturm, der Felsen spaltet."),
    [SPECIES_HAXORUS_MEGA] = COMPOUND_STRING(
        "Seine Schuppen sind zu Stahl geworden,\n"
        "und aus Rücken und Armen wachsen\n"
        "Axtklingen. Beim Schwung glühen sie\n"
        "rot auf."),
    [SPECIES_DRAGAPULT_MEGA] = COMPOUND_STRING(
        "Geisterfeuer treibt es lautlos durch\n"
        "die Nacht. Seine Grolldra fliegen in\n"
        "Schwärmen aus und schlagen immer\n"
        "wieder zu."),
    [SPECIES_HYDREIGON_MEGA] = COMPOUND_STRING(
        "In seiner Brust schlägt ein Kern aus\n"
        "brennender Wut. Die drei Köpfe\n"
        "streiten nicht mehr. Sie wollen nur\n"
        "noch alles verbrennen."),
    [SPECIES_KINGDRA_MEGA] = COMPOUND_STRING(
        "Der gekrönte Herrscher der Tiefsee.\n"
        "Steigt es zur Oberfläche auf, sammeln\n"
        "sich die Wolken und verneigen sich mit\n"
        "Regen vor ihm."),
    [SPECIES_CRESCENDRAKE_MEGA] = COMPOUND_STRING(
        "Aus seinem Rücken wachsen\n"
        "Orgelpfeifen, und sein Herz schlägt\n"
        "wie eine Trommel. Den Schlussakkord\n"
        "vergisst niemand mehr."),
    [SPECIES_PLAGUIN] = COMPOUND_STRING(
        "Sein Schnabel ist eine Maske aus Eis.\n"
        "Es zieht von Ort zu Ort, atmet\n"
        "Krankheiten ein und friert sie in\n"
        "kleinen Flaschen ein."),
    [SPECIES_VALOREON] = COMPOUND_STRING(
        "Vor jedem Kampf bindet es sein\n"
        "Stirnband neu. Es greift nie von\n"
        "hinten an und verneigt sich vor jedem,\n"
        "der es besiegt."),
    [SPECIES_PHANTEON] = COMPOUND_STRING(
        "Seine Beine vergehen zu Nebel, und im\n"
        "Schnee bleibt keine Spur. Die\n"
        "Irrlichter seiner Mähne führen\n"
        "verirrte Kinder heim."),
    [SPECIES_DRACEON] = COMPOUND_STRING(
        "In ihm ist das Blut eines alten\n"
        "Drachen erwacht. Ist es wütend, stellt\n"
        "sich seine goldene Halskrause auf und\n"
        "glüht."),
    [SPECIES_CHITINEON] = COMPOUND_STRING(
        "Tagsüber schläft es in Rosenblüten.\n"
        "Nachts schimmern seine Flügeldecken in\n"
        "allen Farben, und es tanzt durch den\n"
        "Wald."),
    [SPECIES_FERREON] = COMPOUND_STRING(
        "Jeden Abend poliert es seine Rüstung.\n"
        "Sein Schweif ist eine Klinge, doch es\n"
        "zieht sie nur, um andere zu\n"
        "beschützen."),
    [SPECIES_LITHOREON] = COMPOUND_STRING(
        "In seiner Mähne wachsen Turmaline. Es\n"
        "steht so lange still, dass Wanderer es\n"
        "für einen Felsen halten und sich\n"
        "daraufsetzen."),
    [SPECIES_TERREON] = COMPOUND_STRING(
        "Mit seinen großen Ohren hört es Wasser\n"
        "tief unter der Wüste. Alte\n"
        "Höhlenbilder zeigen, wie es ganze\n"
        "Völker führte."),
    [SPECIES_TOXEON] = COMPOUND_STRING(
        "Die grellen Ringe im Fell sind eine\n"
        "Warnung. Ein Tropfen von seinem\n"
        "Schweif heilt oder lähmt, und nur es\n"
        "selbst weiß, was."),
    [SPECIES_SONEON] = COMPOUND_STRING(
        "Seine Ohren sind Trichter, die jeden\n"
        "Laut schön klingen lassen. Treffen\n"
        "sich zwei, singen sie zweistimmig bis\n"
        "zum Morgen."),
    [SPECIES_ZEPHYREON] = COMPOUND_STRING(
        "Es ist so leicht, dass es über Wolken\n"
        "läuft. Wo es seinen Schweif schüttelt,\n"
        "weht den ganzen Tag ein warmer Wind."),
    [SPECIES_PLAGUIN_MEGA] = COMPOUND_STRING(
        "All die Krankheiten, die es je\n"
        "eingefroren hat, sind sein Umhang\n"
        "geworden. In seinem kalten Atem rostet\n"
        "sogar Stahl."),
    [SPECIES_EEVEE] = COMPOUND_STRING(
        "Seine Gene sind instabil. Steine, Orte,\n"
        "Wetter und sogar Melodien verändern es.\n"
        "Kein anderes Pokémon kann sich in so\n"
        "viele Formen entwickeln."),
    [SPECIES_MAREEP_ETERNIA] = COMPOUND_STRING(
        "Wer die Sterne in seiner Wolle zählt,\n"
        "schläft vor dem zehnten ein. Die Kugel\n"
        "an seinem Schweif zeigt, was man\n"
        "träumt."),
    [SPECIES_FLAAFFY_ETERNIA] = COMPOUND_STRING(
        "Nachts schüttelt es seine Wolle über\n"
        "schlafenden Städten aus. Wo ein Stern\n"
        "hinfällt, hat niemand einen Albtraum."),
    [SPECIES_AMPHAROS_ETERNIA] = COMPOUND_STRING(
        "In seiner leuchtenden Kugel bewahrt es\n"
        "die Träume einer ganzen Stadt.\n"
        "Verirrte Seeleute sahen darin ihr\n"
        "Zuhause."),
    [SPECIES_BUDEW_ETERNIA] = COMPOUND_STRING(
        "Es keimt in Asche, die noch warm ist.\n"
        "Wer im Winter seine Knospen an die\n"
        "Ohren hält, friert nicht mehr."),
    [SPECIES_ROSELIA_ETERNIA] = COMPOUND_STRING(
        "Die Blüten seiner Rosen glimmen wie\n"
        "Kohlen. Verliebte lassen sich von ihm\n"
        "Laternen anzünden, die nie ausgehen\n"
        "sollen."),
    [SPECIES_ROSERADE_ETERNIA] = COMPOUND_STRING(
        "Hinter seiner Maske aus Asche tanzt\n"
        "es, bis sein Umhang Funken wirft. Den\n"
        "letzten Schritt hat nie jemand\n"
        "gesehen."),
    [SPECIES_ROLYCOLY_ETERNIA] = COMPOUND_STRING(
        "Es fraß Turmaline statt Kohle. Rollt\n"
        "es bergab, laden sich seine Kristalle\n"
        "auf und der Staub auf ihm steht zu\n"
        "Berge."),
    [SPECIES_CARKOL_ETERNIA] = COMPOUND_STRING(
        "Seine Ladung aus Edelsteinen summt\n"
        "unter Druck. In alten Minen\n"
        "beleuchtete ein einziges nachts alle\n"
        "Stollen."),
    [SPECIES_COALOSSAL_ETERNIA] = COMPOUND_STRING(
        "Auf seinem Rücken wächst ein Berg aus\n"
        "Turmalin. Es ist sanft, doch wer einen\n"
        "Stein stehlen will, bekommt einen\n"
        "Schlag."),
    [SPECIES_CATERPIE_ETERNIA] = COMPOUND_STRING(
        "Nachts kriecht es über alte Gräber.\n"
        "Das Licht seiner Augen zeigt verirrten\n"
        "Wanderern den Weg zurück ins Dorf."),
    [SPECIES_METAPOD_ETERNIA] = COMPOUND_STRING(
        "Es wickelt sich in Stoff aus einer\n"
        "anderen Welt. Wer genau hinhört,\n"
        "vernimmt leise Stimmen, die ihm\n"
        "Geschichten erzählen."),
    [SPECIES_BUTTERFREE_ETERNIA] = COMPOUND_STRING(
        "Es fliegt verirrten Seelen voraus,\n"
        "damit sie sich nicht fürchten. Sein\n"
        "Schädelmuster ist keine Drohung,\n"
        "sondern ein Gruß."),
    [SPECIES_SNIVY_ETERNIA] = COMPOUND_STRING(
        "Es ist ein Kind des Königshofs und\n"
        "weiß das auch. Es läuft nur über Sand,\n"
        "den vor ihm noch niemand betreten hat."),
    [SPECIES_SERVINE_ETERNIA] = COMPOUND_STRING(
        "Die Augen auf seiner Haube sehen durch\n"
        "jeden Sandsturm. Es führt Karawanen\n"
        "zum Wasser, verlangt aber erst eine\n"
        "Verbeugung."),
    [SPECIES_SERPERIOR_ETERNIA] = COMPOUND_STRING(
        "Die Königin der Wüste. Ein einziger\n"
        "Blick ihrer Haube hält einen Sturm an.\n"
        "Kobras stehen an ihrem Hof Wache."),
    [SPECIES_CHIMCHAR_ETERNIA] = COMPOUND_STRING(
        "Es trommelt mit dem Schweif, sogar im\n"
        "Schlaf. Setzt der Takt einmal aus,\n"
        "stimmt etwas nicht mit ihm."),
    [SPECIES_MONFERNO_ETERNIA] = COMPOUND_STRING(
        "Es kämpft im Takt der eigenen Trommel.\n"
        "Ganze Trupps spielen so laut, dass die\n"
        "Blätter von den Bäumen fallen."),
    [SPECIES_INFERNAPE_ETERNIA] = COMPOUND_STRING(
        "Fünf Trommeln umkreisen es und\n"
        "antworten auf jeden Schlag. Seine\n"
        "Mähne besteht aus Klang und fällt\n"
        "erst, wenn es ruht."),
    [SPECIES_SPHEAL_ETERNIA] = COMPOUND_STRING(
        "Es kugelt von einer heißen Quelle zur\n"
        "nächsten. Das Handtuch auf seinem Kopf\n"
        "faltet jeden Morgen die ganze Herde\n"
        "neu."),
    [SPECIES_SEALEO_ETERNIA] = COMPOUND_STRING(
        "Mit der Nase prüft es das Wasser und\n"
        "heizt es, bis es genau richtig ist.\n"
        "Alte Leute schwören auf ein Bad neben\n"
        "ihm."),
    [SPECIES_WALREIN_ETERNIA] = COMPOUND_STRING(
        "Seine Stoßzähne sind aus Obsidian vom\n"
        "Grund eines Vulkans. Wo es sich\n"
        "schlafen legt, entsteht eine neue\n"
        "heiße Quelle."),
    [SPECIES_COALOSSAL_ETERNIA_MEGA] = COMPOUND_STRING(
        "Sein ganzer Körper ist eine riesige\n"
        "Kristalldruse. Zwischen den Spitzen\n"
        "springen Blitze, die nie den Boden\n"
        "berühren."),
    [SPECIES_BUTTERFREE_ETERNIA_MEGA] = COMPOUND_STRING(
        "Mondlicht fällt durch seine Flügel wie\n"
        "durch Kirchenfenster. In seiner\n"
        "Laterne hält es eine einzelne Seele\n"
        "warm."),
    [SPECIES_CARVANHA_ETERNIA] = COMPOUND_STRING(
        "Als das Meer der Wüste austrocknete,\n"
        "schwamm es einfach weiter. Im Sand\n"
        "verrät es nur noch seine Rückenflosse."),
    [SPECIES_SHARPEDO_ETERNIA] = COMPOUND_STRING(
        "Seine rostigen Platten stammen von\n"
        "versunkenen Schiffen. Karawanen\n"
        "fürchten das Geräusch seiner Säge im\n"
        "Fels."),
    [SPECIES_SWABLU_ETERNIA] = COMPOUND_STRING(
        "Seine Schwingen sind kleine\n"
        "Sturmwolken. Erschrickt es, regnet es\n"
        "eine Minute lang, aber nur genau über\n"
        "ihm."),
    [SPECIES_ALTARIA_ETERNIA] = COMPOUND_STRING(
        "Es singt vor jedem Gewitter. Die\n"
        "Bauern von Eternia lassen ihre Fenster\n"
        "offen, um den ersten Ton zu hören."),
    [SPECIES_ARON_ETERNIA] = COMPOUND_STRING(
        "Es wurde gemeißelt, um einen Tempel zu\n"
        "bewachen. Nach tausend Jahren Schlaf\n"
        "wuchs eine Wiese auf seinem Kopf."),
    [SPECIES_LAIRON_ETERNIA] = COMPOUND_STRING(
        "Die Zeichen auf ihm erzählen die\n"
        "Geschichte seines Tempels. Deckt Moos\n"
        "ein Wort zu, möchte es gebürstet\n"
        "werden."),
    [SPECIES_AGGRON_ETERNIA] = COMPOUND_STRING(
        "Wo einst seine Hörner saßen, wachsen\n"
        "zwei Bäume. Weil Vögel darin nisten,\n"
        "geht es immer nur im Schritt."),
    [SPECIES_GASTLY_ETERNIA] = COMPOUND_STRING(
        "Es blieb zurück, als der Jahrmarkt\n"
        "weiterzog. Es schmeckt nach Erdbeeren,\n"
        "beißt aber zurück."),
    [SPECIES_HAUNTER_ETERNIA] = COMPOUND_STRING(
        "Mit klebrigen Händen stibitzt es Süßes\n"
        "aus Taschen. Dafür lässt es einen Witz\n"
        "da, der erst Tage später lustig ist."),
    [SPECIES_GENGAR_ETERNIA] = COMPOUND_STRING(
        "Der Direktor eines Zirkus, der nur um\n"
        "Mitternacht erscheint. Wer über seine\n"
        "Tricks lacht, darf wieder nach Hause."),
    [SPECIES_BELDUM_ETERNIA] = COMPOUND_STRING(
        "Es ist der Klöppel einer Glocke, die\n"
        "am Meeresgrund liegt. Es sucht nach\n"
        "ihr und schlägt zu jeder vollen\n"
        "Stunde."),
    [SPECIES_METANG_ETERNIA] = COMPOUND_STRING(
        "Seine zwei Glocken sind aufeinander\n"
        "gestimmt. Hat eine davon einen Sprung,\n"
        "summt es den fehlenden Ton selbst."),
    [SPECIES_METAGROSS_ETERNIA] = COMPOUND_STRING(
        "Der Turm einer Kathedrale, die im Meer\n"
        "versank. Läutet seine große Glocke,\n"
        "legen sich die Wellen zur Ruhe."),
    [SPECIES_WAILMER_ETERNIA] = COMPOUND_STRING(
        "Es hüpft von Wolke zu Wolke und\n"
        "verschluckt Sternschnuppen. Deshalb\n"
        "glitzert sein Rücken."),
    [SPECIES_WAILORD_ETERNIA] = COMPOUND_STRING(
        "In klaren Nächten gleitet es über\n"
        "Eternia. Seeleute richten sich nach\n"
        "den Sternbildern auf seinem Rücken."),
    [SPECIES_SKORUPI_ETERNIA] = COMPOUND_STRING(
        "Ob Drache oder Skorpion, weiß niemand.\n"
        "Es brüllt wie ein Drache, ist dabei\n"
        "aber nur so laut wie eine Katze."),
    [SPECIES_DRAPION_ETERNIA] = COMPOUND_STRING(
        "Das Gift seiner zwei Schweife wird an\n"
        "der Luft zu Nebel. Jagt es, leuchtet\n"
        "das ganze Tal violett."),
    [SPECIES_AGGRON_ETERNIA_MEGA] = COMPOUND_STRING(
        "Auf den Schultern trägt es die letzten\n"
        "Säulen seines Tempels. Wo es geht,\n"
        "beginnt der Frühling früher."),
    [SPECIES_GENGAR_ETERNIA_MEGA] = COMPOUND_STRING(
        "Auf seinem Kopf dreht sich ein ganzes\n"
        "Karussell. Die Fahrt ist umsonst, doch\n"
        "niemand weiß, wie lange sie dauert."),
    [SPECIES_METAGROSS_ETERNIA_MEGA] = COMPOUND_STRING(
        "Acht Glocken umkreisen es, eine für\n"
        "jeden versunkenen Turm. Zusammen\n"
        "spielen sie ein Lied, das niemand\n"
        "schrieb."),
    [SPECIES_ZARUDE] = COMPOUND_STRING(
        "Reißen die an seinem Körper wachsenden\n"
        "Ranken ab, werden sie zu Nährstoffen für\n"
        "den Boden, was den Pflanzen im Wald zum\n"
        "Wachstum verhilft."),
    [SPECIES_ZARUDE_DADA] = COMPOUND_STRING(
        "Seine besondere Stärke kommt von der\n"
        "Liebe zu einem Waisenkind, das es\n"
        "großgezogen hat."),
    [SPECIES_REGIELEKI] = COMPOUND_STRING(
        "Sein Körper besteht aus einem Organ, das\n"
        "elektrische Energie erzeugt. Regieleki\n"
        "kann genug Strom produzieren, um ganz\n"
        "Galar zu versorgen."),
    [SPECIES_REGIDRAGO] = COMPOUND_STRING(
        "Sein ganzer Körper besteht aus\n"
        "kristallisierter Drachen-Energie. Es soll\n"
        "über die Kräfte aller Drachen-Pokémon\n"
        "verfügen."),
    [SPECIES_GLASTRIER] = COMPOUND_STRING(
        "Das Gesicht dieses außergewöhnlich\n"
        "starken Pokémon wird von einer Maske aus\n"
        "Eis bedeckt, die hundertmal härter als\n"
        "Diamant ist."),
    [SPECIES_SPECTRIER] = COMPOUND_STRING(
        "Es galoppiert durch die finstere Nacht\n"
        "und absorbiert die Lebensenergie der\n"
        "Schlafenden. Phantoross bevorzugt\n"
        "Einsamkeit und Stille."),
    [SPECIES_CALYREX] = COMPOUND_STRING(
        "Ein legendärer König, der einst Galar\n"
        "regierte. Coronospa besitzt die Macht,\n"
        "Herzen zu besänftigen und Pflanzen\n"
        "gedeihen zu lassen."),
    [SPECIES_CALYREX_ICE] = COMPOUND_STRING(
        "Der Sage nach kannte es keine Gnade mit\n"
        "Gegnern, heilte aber nach dem Kampf ihre\n"
        "Wunden."),
    [SPECIES_CALYREX_SHADOW] = COMPOUND_STRING(
        "Coronospa und sein Ross sollen ganz Galar\n"
        "durchquert haben, um Ödland zu begrünen."),
    [SPECIES_ENAMORUS_INCARNATE] = COMPOUND_STRING(
        "Kommt es übers Meer geflogen, neigt sich\n"
        "der harsche Winter dem Ende zu. Der\n"
        "Volksmund sagt, dass dank seiner Liebe\n"
        "neues Leben in Hisui Knospen treibe."),
    [SPECIES_ENAMORUS_THERIAN] = COMPOUND_STRING(
        "Es steigt aus den Wolken herab und\n"
        "bestraft gnadenlos jeden, der Leben\n"
        "missachtet."),
    [SPECIES_SPRIGATITO] = COMPOUND_STRING(
        "Es verzaubert alle in seiner Umgebung mit\n"
        "dem süßen Duft, der von ihm ausgeht.\n"
        "Dieser wird durch Sonnenschein noch\n"
        "intensiver."),
    [SPECIES_FLORAGATO] = COMPOUND_STRING(
        "Die Geschmeidigkeit seines Fells ändert\n"
        "sich je nach Laune des Pokémon. Macht es\n"
        "sich für den Kampf bereit, wird das Fell so\n"
        "spitz wie Nadeln."),
    [SPECIES_MEOWSCARADA] = COMPOUND_STRING(
        "Es lenkt seine Gegner geschickt ab, um\n"
        "ihnen unbemerkt Blumenbomben voller\n"
        "Pollen unterzuschieben, die es dann\n"
        "explodieren lässt."),
    [SPECIES_FUECOCO] = COMPOUND_STRING(
        "Sein Flammensack ist noch klein, weshalb\n"
        "überquellende Energie über die Vertiefung\n"
        "an seinem Kopf flackernd freigesetzt\n"
        "wird."),
    [SPECIES_CROCALOR] = COMPOUND_STRING(
        "Das Ventil für seinen Flammensack ist eng\n"
        "mit den Stimmbändern verbunden. Wenn es\n"
        "Feuer spuckt, stößt es raue Laute aus."),
    [SPECIES_SKELEDIRGE] = COMPOUND_STRING(
        "Der feurige Vogel, der durch Skelokroks\n"
        "Gesang die Gestalt ändert, soll eine Seele\n"
        "sein, die sich in dem Feuerball auf seinem\n"
        "Kopf niederließ."),
    [SPECIES_QUAXLY] = COMPOUND_STRING(
        "Seine Beine sind so kräftig, dass es auch\n"
        "in Flüssen mit starker Strömung frei\n"
        "schwimmen kann. Es ist ordnungsliebend\n"
        "und starrsinnig."),
    [SPECIES_QUAXWELL] = COMPOUND_STRING(
        "Dieses fleißige Pokémon beobachtet\n"
        "Menschen sowie Pokémon aus diversen\n"
        "Regionen und baut ihre Bewegungen in\n"
        "seine eigenen Tänze ein."),
    [SPECIES_QUAQUAVAL] = COMPOUND_STRING(
        "Mit seinen ausgefallenen Tänzen betört\n"
        "es alle, die ihm zuschauen. Es schlitzt\n"
        "Gegner mit einem Schwung seiner\n"
        "Schmuckfedern aus Wasser auf."),
    [SPECIES_LECHONK] = COMPOUND_STRING(
        "Es nimmt nur erlesene Kost zu sich. Sein\n"
        "Körper sondert einen kräuterartigen\n"
        "Geruch ab, den Käfer-Pokémon abstoßend\n"
        "finden."),
    [SPECIES_OINKOLOGNE_M] = COMPOUND_STRING(
        "Sein ganzer Körper verströmt einen süßen,\n"
        "bezaubernden Duft, der weibliche Pokémon\n"
        "schwach werden lässt."),
    [SPECIES_OINKOLOGNE_F] = COMPOUND_STRING(
        "Ein ordentliches Pokémon. Sein\n"
        "Blumenduft beruhigt die Pokémon um es\n"
        "herum."),
    [SPECIES_TAROUNTULA] = COMPOUND_STRING(
        "Der Faden, den Tarundel über seinen\n"
        "Hinterleib absondert, ist so stark wie\n"
        "Draht. Das Geheimnis dieser Stärke wird\n"
        "noch erforscht."),
    [SPECIES_SPIDOPS] = COMPOUND_STRING(
        "In seinem Revier spannt es überall\n"
        "kräftige, klebrige Fäden, um Fallen für\n"
        "Eindringlinge zu legen."),
    [SPECIES_NYMBLE] = COMPOUND_STRING(
        "Im Kampf ist es darauf spezialisiert,\n"
        "mithilfe seiner Sprungkraft gegnerischen\n"
        "Angriffen auszuweichen und gleichzeitig\n"
        "Schaden auszuteilen."),
    [SPECIES_LOKIX] = COMPOUND_STRING(
        "Es kann den Showdown-Modus, bei dem es\n"
        "sein eingeklapptes drittes Beinpaar\n"
        "nutzt, nicht lange aufrechterhalten, da er\n"
        "seinen Körper strapaziert."),
    [SPECIES_PAWMI] = COMPOUND_STRING(
        "Seine Pfotenballen sind Organe zur\n"
        "elektrischen Entladung. Gelingt es ihm,\n"
        "auf den Hinterbeinen zu stehen, schießt\n"
        "es Strom aus den Vorderpfoten."),
    [SPECIES_PAWMO] = COMPOUND_STRING(
        "Es nutzt eine besondere Kampftechnik, bei\n"
        "der es mit den Vorderpfoten zuschlägt und\n"
        "zeitgleich Elektroschocks aus den\n"
        "Pfotenballen schießt."),
    [SPECIES_PAWMOT] = COMPOUND_STRING(
        "Sein flauschiges Fell dient ihm als\n"
        "Batterie. Darin kann es dieselbe Menge an\n"
        "Strom speichern wie ein Elektroauto."),
    [SPECIES_TANDEMAUS] = COMPOUND_STRING(
        "Die beiden sind unzertrennlich. Finden sie\n"
        "Futter, teilen sie dieses in zwei\n"
        "identische Hälften, ehe sie es zu fressen\n"
        "beginnen."),
    [SPECIES_MAUSHOLD_THREE] = COMPOUND_STRING(
        "Auf einmal waren sie zu dritt. Obgleich\n"
        "diese Gruppe wie eine Familie\n"
        "zusammenlebt, ist das Verhältnis der drei\n"
        "untereinander unbekannt."),
    [SPECIES_MAUSHOLD_FOUR] = COMPOUND_STRING(
        "Das größere Paar schützt im Kampf die\n"
        "Kleinen. Gegen starke Gegner kämpft die\n"
        "ganze Familie."),
    [SPECIES_FIDOUGH] = COMPOUND_STRING(
        "Seit jeher steht dieses Pokémon unter\n"
        "dem Schutz der Menschen, da die in seinem\n"
        "Atem enthaltene Hefe nützlich für die\n"
        "Zubereitung von Speisen ist."),
    [SPECIES_DACHSBUN] = COMPOUND_STRING(
        "Die Oberfläche seiner Haut erhärtet, wenn\n"
        "sie starker Hitze ausgesetzt wird. Der\n"
        "Körper dieses Pokémon duftet herrlich."),
    [SPECIES_SMOLIV] = COMPOUND_STRING(
        "Olini wandelt Nährstoffe in Öl um, welches\n"
        "es in der Frucht auf seinem Kopf\n"
        "speichert. Es kommt mühelos eine Woche\n"
        "ohne Essen und Trinken aus."),
    [SPECIES_DOLLIV] = COMPOUND_STRING(
        "Es badet ausgiebig in der Sonne. Sind die\n"
        "Früchte auf seinem Kopf ausgereift, lässt\n"
        "es menschliche Ansiedlungen hinter sich\n"
        "und geht auf Reisen."),
    [SPECIES_ARBOLIVA] = COMPOUND_STRING(
        "Feinde schlägt es zurück, indem es\n"
        "duftendes, aromatisches Öl mit einer\n"
        "Wucht abfeuert, die sogar Felsen\n"
        "zertrümmern kann."),
    [SPECIES_SQUAWKABILLY_GREEN] = COMPOUND_STRING(
        "Krawalloro mit grünem Gefieder haben den\n"
        "größten Einfluss. Die Futtersuche am\n"
        "Morgen und Abend ist mit sehr viel Lärm\n"
        "verbunden."),
    [SPECIES_SQUAWKABILLY_BLUE] = COMPOUND_STRING(
        "Ihre Schwärme zählen über 50 Tiere.\n"
        "Lautstark fliegen sie auf Futtersuche\n"
        "durch Städte und Wälder."),
    [SPECIES_SQUAWKABILLY_YELLOW] = COMPOUND_STRING(
        "Diese Krawalloro sind hitzköpfig und\n"
        "kämpfen brutal im Nahkampf."),
    [SPECIES_SQUAWKABILLY_WHITE] = COMPOUND_STRING(
        "Sie sind am seltensten, fallen in Städten\n"
        "aber zwischen weißen Häusern kaum auf."),
    [SPECIES_NACLI] = COMPOUND_STRING(
        "Mit jedem Schritt schabt sein Körper am\n"
        "Boden und hinterlässt dabei Salz. Sein\n"
        "Körper stellt jedoch kontinuierlich neues\n"
        "Salz her."),
    [SPECIES_NACLSTACK] = COMPOUND_STRING(
        "In seinem Körper komprimiert es Steinsalz\n"
        "zu harten Salzgeschossen. Wenn es diese\n"
        "abfeuert, durchdringen sie selbst\n"
        "Eisenplatten."),
    [SPECIES_GARGANACL] = COMPOUND_STRING(
        "Viele Pokémon scharen sich um Saltigant,\n"
        "in der Hoffnung, an seinem mineralreichen\n"
        "Salz lecken zu können."),
    [SPECIES_CHARCADET] = COMPOUND_STRING(
        "Ein verbranntes Stück Holzkohle ist als\n"
        "Pokémon zum Leben erwacht. Es fordert\n"
        "selbst starke Gegner heraus und hat einen\n"
        "feurigen Kampfgeist."),
    [SPECIES_ARMAROUGE] = COMPOUND_STRING(
        "Es trägt eine Rüstung, die mit Psycho-\n"
        "sowie Feuer-Energie verstärkt wurde, und\n"
        "verschießt glühend heiße Feuerbälle."),
    [SPECIES_CERULEDGE] = COMPOUND_STRING(
        "Es entwickelte sich durch eine von tiefem\n"
        "Groll durchdrungene, alte Rüstung zu\n"
        "dieser Form. Feinde schneidet es ohne\n"
        "Erbarmen in Stücke."),
    [SPECIES_TADBULB] = COMPOUND_STRING(
        "Durch den in seinem Körper gespeicherten\n"
        "Strom kann es schweben. Bei Gewittern\n"
        "schwebt es höher über dem Boden als\n"
        "gewöhnlich."),
    [SPECIES_BELLIBOLT] = COMPOUND_STRING(
        "Was aussieht wie Augen, sind eigentlich\n"
        "Organe, durch die es die Elektrizität\n"
        "entlädt, die es mit dem Nabeldynamo in\n"
        "seinem Bauch erzeugt hat."),
    [SPECIES_WATTREL] = COMPOUND_STRING(
        "Es nistet an Steilküsten. Seine Nester\n"
        "sind als Delikatesse geschätzt, da ihre\n"
        "Textur ein seltsames Knistergefühl im\n"
        "Mund erzeugt."),
    [SPECIES_KILOWATTREL] = COMPOUND_STRING(
        "Mit den Flügeln erzeugt es Strom, den es\n"
        "in seinem Kehlsack speichert. Da sein\n"
        "Gefieder kaum Öl enthält, kann es nicht\n"
        "gut schwimmen."),
    [SPECIES_MASCHIFF] = COMPOUND_STRING(
        "Kiefer und Fangzähne dieses Pokémon sind\n"
        "gut entwickelt und stark genug, Felsen zu\n"
        "zerbeißen. Seine dicke Fettschicht bietet\n"
        "optimalen Schutz."),
    [SPECIES_MABOSSTIFF] = COMPOUND_STRING(
        "Dieses Pokémon liebt es, mit Kindern zu\n"
        "spielen. Für gewöhnlich ist es friedfertig,\n"
        "doch wenn es seine Familie beschützt,\n"
        "ändert sich das."),
    [SPECIES_SHROODLE] = COMPOUND_STRING(
        "Um Feinde von seinem Revier fernzuhalten,\n"
        "malt es mit einer giftigen, stechend\n"
        "riechenden Flüssigkeit Markierungen um\n"
        "sein Nest herum."),
    [SPECIES_GRAFAIAI] = COMPOUND_STRING(
        "Jedes Affiti malt sein eigenes\n"
        "individuelles Muster, das es sein Leben\n"
        "lang immer wieder reproduziert."),
    [SPECIES_BRAMBLIN] = COMPOUND_STRING(
        "Vom Wind getrieben rollt dieses Pokémon\n"
        "durch die Ödnis, ohne zu wissen, wohin die\n"
        "Reise geht. Es verabscheut es, nass zu\n"
        "werden."),
    [SPECIES_BRAMBLEGHAST] = COMPOUND_STRING(
        "Diese Pokémon durchstreifen\n"
        "Trockenzonen. In sehr seltenen Fällen\n"
        "treten sie massenhaft auf und begraben\n"
        "eine ganze Stadt unter sich."),
    [SPECIES_TOEDSCOOL] = COMPOUND_STRING(
        "Obwohl es wie ein Tentacha aussieht,\n"
        "handelt es sich um eine völlig andere Art.\n"
        "Seine Beine sind dünn, aber es kann bis zu\n"
        "50 km/h schnell laufen."),
    [SPECIES_TOEDSCRUEL] = COMPOUND_STRING(
        "Mit den zehn Tentakeln umschlingt es\n"
        "Beute und saugt ihr auf schmerzhafte\n"
        "Weise die Nährstoffe aus. Die Falten am\n"
        "Hutsaum sind eine Delikatesse."),
    [SPECIES_KLAWF] = COMPOUND_STRING(
        "Steile Klippen sind sein Zuhause. Es\n"
        "bewegt sich seitwärts, um Attacken\n"
        "auszuweichen, und greift gegnerische\n"
        "Schwachstellen mit den Scheren an."),
    [SPECIES_CAPSAKID] = COMPOUND_STRING(
        "Die regionale Küche Paldeas ist sehr\n"
        "scharf, weil die ausgefallenen\n"
        "Vorderzähne von Chilingel zum Würzen\n"
        "verwendet werden."),
    [SPECIES_SCOVILLAIN] = COMPOUND_STRING(
        "Der grüne Kopf hat eine brutale\n"
        "Veranlagung, da Scharfstoffe sein Gehirn\n"
        "stimulieren. Wütet er erst einmal, ist er\n"
        "nicht mehr aufzuhalten."),
    [SPECIES_SCOVILLAIN_MEGA] = COMPOUND_STRING(
        "Die Mega-Entwicklung hat seine Schärfe\n"
        "erhöht. Es schwingt seine Krawatte gegen\n"
        "Gegner."),
    [SPECIES_RELLOR] = COMPOUND_STRING(
        "Relluk wälzt seine Schlammkugel umher,\n"
        "während es die Energie für seine\n"
        "anstehende Entwicklung heranreifen\n"
        "lässt."),
    [SPECIES_RABSCA] = COMPOUND_STRING(
        "Im Inneren seiner Kugel schläft ein\n"
        "Junges. Skarabaks dreht die Kugel\n"
        "besänftigend mit seinen Beinen, damit\n"
        "dieses gemütlich schläft."),
    [SPECIES_FLITTLE] = COMPOUND_STRING(
        "Es verbringt seinen Alltag damit, durchs\n"
        "Ödland zu rennen. Wenn jemand seine\n"
        "geliebten Beeren stiehlt, setzt es dem\n"
        "Täter nach und nimmt Rache."),
    [SPECIES_ESPATHRA] = COMPOUND_STRING(
        "Es macht Gegner bewegungsunfähig, indem\n"
        "es Psycho-Kräfte über seine großen Augen\n"
        "freisetzt. Entgegen seinem Äußeren ist es\n"
        "ziemlich brutal."),
    [SPECIES_TINKATINK] = COMPOUND_STRING(
        "Es stellt seinen Hammer her, indem es\n"
        "Eisenspäne zusammenstampft. Diesen\n"
        "Vorgang wiederholt es so oft, bis es mit\n"
        "dem Ergebnis zufrieden ist."),
    [SPECIES_TINKATUFF] = COMPOUND_STRING(
        "Sie wohnen in Haufen aus Metallschrott.\n"
        "Um die Stärke ihrer Hämmer zu testen,\n"
        "schlagen sie diese kräftig gegeneinander."),
    [SPECIES_TINKATON] = COMPOUND_STRING(
        "Granforgita schwingt den über 100 kg\n"
        "schweren Hammer mühelos umher. Es\n"
        "schleppt alles mit sich nach Hause, was\n"
        "ihm gefällt."),
    [SPECIES_WIGLETT] = COMPOUND_STRING(
        "Es erinnert an Digda, ist jedoch eine\n"
        "völlig andere Art. Offenbar ist durch die\n"
        "Anpassung an seine Umwelt eine zufällige\n"
        "Ähnlichkeit entstanden."),
    [SPECIES_WUGTRIO] = COMPOUND_STRING(
        "Schligdri ist eine Art Fisch-Pokémon.\n"
        "Einst wurde es für eine Regionalform von\n"
        "Digdri gehalten."),
    [SPECIES_BOMBIRDIER] = COMPOUND_STRING(
        "Es wickelt Futter in seine Brustschürze\n"
        "und trägt es so heim ins Nest. Liebend\n"
        "gern lässt es Dinge herabfallen, die beim\n"
        "Aufprall Lärm verursachen."),
    [SPECIES_FINIZEN] = COMPOUND_STRING(
        "Sein Wasserring besteht aus einer\n"
        "Mischung aus Meerwasser und einer\n"
        "klebrigen Flüssigkeit, die aus dem\n"
        "Blasloch auf seinem Kopf austritt."),
    [SPECIES_PALAFIN_ZERO] = COMPOUND_STRING(
        "Seine körperliche Kraft unterscheidet\n"
        "sich nicht von Normifin. Ist jedoch ein\n"
        "Artgenosse in Not, verwandelt es sich und\n"
        "wird viel stärker."),
    [SPECIES_PALAFIN_HERO] = COMPOUND_STRING(
        "Seine uralten Gene sind erwacht. Es hebt\n"
        "mit einer Flosse mühelos ein\n"
        "Kreuzfahrtschiff."),
    [SPECIES_VAROOM] = COMPOUND_STRING(
        "Der stählerne Teil ist sein eigentlicher\n"
        "Körper. Es heftet sich an Felsen, um deren\n"
        "Bestandteile in Energie für sich selbst\n"
        "umzuwandeln."),
    [SPECIES_REVAVROOM] = COMPOUND_STRING(
        "Den Auspufflärm nutzt es als starke\n"
        "Drohgebärde. Es streckt seine Zunge aus\n"
        "dem zylindrischen Mund und verteilt dabei\n"
        "eine giftige Flüssigkeit."),
    [SPECIES_CYCLIZAR] = COMPOUND_STRING(
        "Es kann mit 120 km/h umherdüsen, während\n"
        "es einen Menschen trägt. Die Körperwärme\n"
        "der Person wärmt seinen Rücken und gibt\n"
        "ihm Kraft."),
    [SPECIES_ORTHWORM] = COMPOUND_STRING(
        "Es lebt in trockenen Wüstengebieten, wo\n"
        "es den im Boden enthaltenen Eisenanteil\n"
        "konsumiert, um seinen metallenen Körper\n"
        "instand zu halten."),
    [SPECIES_GLIMMET] = COMPOUND_STRING(
        "Die giftigen Kristalle sehen echten\n"
        "Blütenblättern zum Verwechseln ähnlich.\n"
        "Es schützt sich, indem es einen\n"
        "pollenartigen Giftpuder verstreut."),
    [SPECIES_GLIMMORA] = COMPOUND_STRING(
        "Vor Kurzem wurde festgestellt, dass seine\n"
        "Blütenblätter, die aus kristallisierter\n"
        "toxischer Energie bestehen,\n"
        "Terakristallen ähneln."),
    [SPECIES_GLIMMORA_MEGA] = COMPOUND_STRING(
        "Seine größeren, losgelösten Blätter\n"
        "kreisen schützend um es und verstreuen\n"
        "giftige Splitter."),
    [SPECIES_GREAVARD] = COMPOUND_STRING(
        "Dieses anhängliche Pokémon ist nicht gern\n"
        "allein. Auch wenn man sich nur kurz um es\n"
        "kümmert, läuft es einem auf ewig nach."),
    [SPECIES_HOUNDSTONE] = COMPOUND_STRING(
        "Friedwuff ist die Reinkarnation eines\n"
        "liebevoll betrauerten Pokémon. Es wird\n"
        "nur ungern am Fortsatz auf seinem Kopf\n"
        "berührt."),
    [SPECIES_FLAMIGO] = COMPOUND_STRING(
        "Dank ihres synchronisierten Verhaltens\n"
        "können alle Mitglieder eines Schwarms\n"
        "perfekt aufeinander abgestimmte\n"
        "Angriffe ausführen."),
    [SPECIES_CETODDLE] = COMPOUND_STRING(
        "In Herden aus circa fünf Artgenossen\n"
        "bewohnt es frostige Gebiete. Am liebsten\n"
        "frisst es Mineralien, die in Schnee und Eis\n"
        "enthalten sind."),
    [SPECIES_CETITAN] = COMPOUND_STRING(
        "Im Horn seines Oberkiefers speichert es\n"
        "Eis-Energie, wodurch dieses eisige\n"
        "Temperaturen annimmt und sein Umfeld\n"
        "einfriert."),
    [SPECIES_VELUZA] = COMPOUND_STRING(
        "Es kann sich sehr schnell regenerieren.\n"
        "Wirft es Teile seines Körpers ab, wird es\n"
        "leichter und ist somit imstande, seine\n"
        "Beute flink zu attackieren."),
    [SPECIES_DONDOZO] = COMPOUND_STRING(
        "Dieses Pokémon ist sehr stark, aber\n"
        "anscheinend nicht besonders schlau. Es\n"
        "ist Nigiragi treu ergeben, so als wäre\n"
        "dieses sein Anführer."),
    [SPECIES_TATSUGIRI_CURLY] = COMPOUND_STRING(
        "Dieses äußerst gerissene Pokémon gibt\n"
        "vor, geschwächt zu sein, um so Beute\n"
        "anzulocken, die sein Partner daraufhin\n"
        "angreift."),
    [SPECIES_TATSUGIRI_DROOPY] = COMPOUND_STRING(
        "Es täuscht Gegner, indem es sich tot\n"
        "stellt. Klein und schwach, überlebt es mit\n"
        "List."),
    [SPECIES_TATSUGIRI_STRETCHY] = COMPOUND_STRING(
        "Eines der klügsten Drachen-Pokémon. Es\n"
        "tarnt sich, indem es seinen Kehlsack\n"
        "aufbläst."),
    [SPECIES_TATSUGIRI_CURLY_MEGA] = COMPOUND_STRING(
        "Die Mega-Entwicklung macht es noch\n"
        "listiger. Es erzeugt Kopien von sich und\n"
        "befehligt sie."),
    [SPECIES_TATSUGIRI_DROOPY_MEGA] = COMPOUND_STRING(
        "Es verfestigt Mega-Energie zu\n"
        "Geschossen, die bei Kontakt explodieren."),
    [SPECIES_TATSUGIRI_STRETCHY_MEGA] = COMPOUND_STRING(
        "Aus Mega-Energie formt es eine Schale,\n"
        "auf der es frei umherfliegt."),
    [SPECIES_GREAT_TUSK] = COMPOUND_STRING(
        "Es gleicht einem geheimnisvollen Pokémon,\n"
        "das einer esoterischen Zeitschrift\n"
        "zufolge seit grauer Vorzeit überdauert\n"
        "haben soll."),
    [SPECIES_SCREAM_TAIL] = COMPOUND_STRING(
        "Es ähnelt einem rätselhaften Pokémon,\n"
        "das in einer esoterischen Zeitschrift als\n"
        "ein Pummeluff von vor einer Milliarde\n"
        "Jahren vorgestellt wurde."),
    [SPECIES_BRUTE_BONNET] = COMPOUND_STRING(
        "Es weist leichte Ähnlichkeit zu einem\n"
        "Pokémon auf, das in einer fragwürdigen\n"
        "Zeitschrift als eine Mischung aus Pilz und\n"
        "Saurier beschrieben wurde."),
    [SPECIES_FLUTTER_MANE] = COMPOUND_STRING(
        "Es weist gemeinsame Merkmale mit dem\n"
        "Geist eines Flugsauriers auf, über den in\n"
        "einer esoterischen Zeitschrift berichtet\n"
        "wurde."),
    [SPECIES_SLITHER_WING] = COMPOUND_STRING(
        "Dieses Pokémon hat eine gewisse\n"
        "Ähnlichkeit mit einer uralten Form von\n"
        "Ramoth, die in einer fragwürdigen\n"
        "Zeitschrift vorgestellt wurde."),
    [SPECIES_SANDY_SHOCKS] = COMPOUND_STRING(
        "Es hat gewisse Ähnlichkeit mit einem\n"
        "Magneton, das 10 000 Jahre lang lebte und\n"
        "in einem Artikel einer esoterischen\n"
        "Zeitschrift thematisiert wurde."),
    [SPECIES_IRON_TREADS] = COMPOUND_STRING(
        "In den letzten Jahren gab es Sichtungen\n"
        "dieses Pokémon. Ein alter\n"
        "Expeditionsbericht erwähnt ein\n"
        "mysteriöses Objekt, dem es ähnelt."),
    [SPECIES_IRON_BUNDLE] = COMPOUND_STRING(
        "Es ähnelt einem rätselhaften Objekt, von\n"
        "dem in einer alten Schrift die Rede ist.\n"
        "Bisher wurde dieses Pokémon erst zwei\n"
        "Mal gesichtet."),
    [SPECIES_IRON_HANDS] = COMPOUND_STRING(
        "Dieses Pokémon weist viele Ähnlichkeiten\n"
        "mit einem Objekt namens Eisenhand auf,\n"
        "das in einem gewissen Expeditionsbericht\n"
        "erwähnt wurde."),
    [SPECIES_IRON_JUGULIS] = COMPOUND_STRING(
        "Womöglich handelt es sich bei diesem\n"
        "Pokémon um ein Objekt namens Eisenhals,\n"
        "das in einer alten Schrift beschrieben\n"
        "wurde."),
    [SPECIES_IRON_MOTH] = COMPOUND_STRING(
        "Da es noch nie gefangen wurde, ist die\n"
        "Datenlage dürftig. Seine Merkmale decken\n"
        "sich mit einem Objekt, das in einer alten\n"
        "Schrift erwähnt wurde."),
    [SPECIES_IRON_THORNS] = COMPOUND_STRING(
        "Einige seiner Merkmale decken sich mit\n"
        "einem Objekt, das in einem gewissen\n"
        "Expeditionsbericht als Eisendorn\n"
        "dokumentiert wurde."),
    [SPECIES_FRIGIBAX] = COMPOUND_STRING(
        "Es lebt in Wäldern und Felsgebieten. Mit\n"
        "der Kraft seiner Rückenflosse kühlt es\n"
        "sein Nest wie eine Gefriertruhe herunter."),
    [SPECIES_ARCTIBAX] = COMPOUND_STRING(
        "Seine starken Beine ermöglichen es ihm,\n"
        "einen Vorwärtssalto zu machen und mit\n"
        "den Klingen seiner gefrorenen\n"
        "Rückenflosse anzugreifen."),
    [SPECIES_BAXCALIBUR] = COMPOUND_STRING(
        "Es stürzt sich kopfüber in den Kampf,\n"
        "indem es eisigen Atem aus dem Maul stößt.\n"
        "Mit seiner Rückenflossenklinge erledigt\n"
        "es Feinde."),
    [SPECIES_BAXCALIBUR_MEGA] = COMPOUND_STRING(
        "Seine Rückenklinge ist noch gewaltiger\n"
        "geworden. Es feuert Strahlen aus dem\n"
        "Griff auf seiner Brust."),
    [SPECIES_GIMMIGHOUL_CHEST] = COMPOUND_STRING(
        "Es haust in einer alten Schatztruhe und\n"
        "landet manchmal bei Antiquitätenhändlern\n"
        "in der Ladenecke, da man es nicht als\n"
        "Pokémon erkennt."),
    [SPECIES_GIMMIGHOUL_ROAMING] = COMPOUND_STRING(
        "Es wandert mit einer alten Münze umher\n"
        "und saugt Menschen, die sie aufheben,\n"
        "Lebenskraft ab."),
    [SPECIES_GHOLDENGO] = COMPOUND_STRING(
        "Sein robuster Körper besteht aus\n"
        "gestapelten Münzen, die es in rascher\n"
        "Folge auf Feinde schießt, um sie zu\n"
        "überwältigen."),
    [SPECIES_WO_CHIEN] = COMPOUND_STRING(
        "Es entzieht der Vegetation Energie,\n"
        "sodass umliegende Wälder auf der Stelle\n"
        "verdorren und Felder unfruchtbar werden."),
    [SPECIES_CHIEN_PAO] = COMPOUND_STRING(
        "Der Hass derjenigen, die vor langer Zeit\n"
        "durch das Schwert umkamen, hüllte sich in\n"
        "Schnee und wurde zu diesem Pokémon."),
    [SPECIES_TING_LU] = COMPOUND_STRING(
        "Schwingt es seinen außerordentlich\n"
        "schweren Kopf langsam zu Boden, kann es\n"
        "gewaltige Erdspalten von 50 m Tiefe\n"
        "verursachen."),
    [SPECIES_CHI_YU] = COMPOUND_STRING(
        "Der Neid, der sich in Krummjuwelen\n"
        "sammelte, die viel Streit\n"
        "heraufbeschworen, hüllte sich in Feuer\n"
        "und wurde zu diesem Pokémon."),
    [SPECIES_ROARING_MOON] = COMPOUND_STRING(
        "Laut einem Artikel einer fragwürdigen\n"
        "Zeitschrift hat dieses Pokémon etwas mit\n"
        "einem Phänomen zu tun, das in einer\n"
        "bestimmten Region auftritt."),
    [SPECIES_IRON_VALIANT] = COMPOUND_STRING(
        "Möglicherweise handelt es sich hierbei um\n"
        "ein Objekt, das in einem gewissen\n"
        "Expeditionsbericht unter dem Namen\n"
        "Eisenkrieger erwähnt wurde."),
    [SPECIES_KORAIDON] = COMPOUND_STRING(
        "Es ähnelt Mopex, ist aber deutlich\n"
        "kräftiger und brutaler. Über seine\n"
        "Lebensweise ist nichts bekannt."),
    [SPECIES_MIRAIDON] = COMPOUND_STRING(
        "Offenbar ist dies das Objekt\n"
        "Eisenschlange, das in einer alten Schrift\n"
        "erwähnt wurde. Es soll das Land mit\n"
        "Blitzen zu Asche verwandelt haben."),
    [SPECIES_WALKING_WAKE] = COMPOUND_STRING(
        "Es ähnelt einer Illustration aus einer\n"
        "esoterischen Zeitschrift, die ein\n"
        "urzeitliches Suicune abbildet."),
    [SPECIES_IRON_LEAVES] = COMPOUND_STRING(
        "Einigen wenigen Augenzeugenberichten\n"
        "zufolge hat dieses Pokémon mit seinen\n"
        "leuchtenden Schwertern riesige Bäume und\n"
        "Felsen zerkleinert."),
    [SPECIES_POLTCHAGEIST_COUNTERFEIT] = COMPOUND_STRING(
        "Es sieht aus wie eine Regionalform von\n"
        "Fatalitee, doch vor Kurzem fand man\n"
        "heraus, dass zwischen den beiden Pokémon\n"
        "keine Verbindung besteht."),
    [SPECIES_POLTCHAGEIST_ARTISAN] = COMPOUND_STRING(
        "Es wohnt in einer teuren Teedose. Nur\n"
        "Experten erkennen den Unterschied zu\n"
        "billigen."),
    [SPECIES_SINISTCHA_UNREMARKABLE] = COMPOUND_STRING(
        "Es hält sich gern an dunklen und kalten\n"
        "Orten auf wie etwa unter Fußböden oder\n"
        "hinter Regalen. Nach Sonnenuntergang\n"
        "geht es auf Beutejagd."),
    [SPECIES_SINISTCHA_MASTERPIECE] = COMPOUND_STRING(
        "Je mehr es mit dem Besen auf dem Kopf\n"
        "rührt, desto mehr Energie sammelt es für\n"
        "den Kampf."),
    [SPECIES_OKIDOGI] = COMPOUND_STRING(
        "Diesem ungehobelten Pokémon steigt das\n"
        "Blut schnell zu Kopf. Es schwingt die\n"
        "Kette an seinem Hals, um alles zu\n"
        "zerstören."),
    [SPECIES_MUNKIDORI] = COMPOUND_STRING(
        "Es spielt mit seinen Feinden, indem es von\n"
        "einem sicheren Ort aus telekinetische\n"
        "Energie ausstrahlt, die starken Schwindel\n"
        "verursacht."),
    [SPECIES_FEZANDIPITI] = COMPOUND_STRING(
        "Schlägt es mit seinen anmutigen Flügeln,\n"
        "verteilt es Pheromone, durch die es\n"
        "Menschen und Pokémon in seinen Bann\n"
        "zieht."),
    [SPECIES_GOUGING_FIRE] = COMPOUND_STRING(
        "Es ähnelt einem fragwürdigen Pokémon,\n"
        "das von einer esoterischen Zeitschrift\n"
        "als ein aus einem Fossil wiedererwecktes\n"
        "Entei bezeichnet wurde."),
    [SPECIES_RAGING_BOLT] = COMPOUND_STRING(
        "Es ähnelt einem Vorfahren von Raikou, der\n"
        "kurz Gesprächsthema Nummer eins war,\n"
        "nachdem eine esoterische Zeitschrift\n"
        "über ihn berichtet hatte."),
    [SPECIES_IRON_BOULDER] = COMPOUND_STRING(
        "Es scheint einen Körper aus Metall zu\n"
        "haben. Seinen Namen erhielt es in\n"
        "Anlehnung an ein rätselhaftes Objekt aus\n"
        "einem alten Buch."),
    [SPECIES_IRON_CROWN] = COMPOUND_STRING(
        "Angeblich hat es mit den leuchtenden\n"
        "Klingen, die es abfeuert, seine Umgebung\n"
        "komplett verwüstet, aber mehr ist nicht\n"
        "über es bekannt."),
    [SPECIES_TERAPAGOS_NORMAL] = COMPOUND_STRING(
        "Es lebte im urzeitlichen Paldea, fiel\n"
        "jedoch den tektonischen\n"
        "Plattenbewegungen zum Opfer und galt als\n"
        "ausgestorben."),
    [SPECIES_TERAPAGOS_TERASTAL] = COMPOUND_STRING(
        "Sein Panzer besteht aus Terakristall. Er\n"
        "saugt die Energie von Attacken auf."),
    [SPECIES_TERAPAGOS_STELLAR] = COMPOUND_STRING(
        "Ein altes Tagebuch beschreibt es tief in\n"
        "der Erde wie einen Planeten, der im All\n"
        "schwebt."),
    [SPECIES_PECHARUNT] = COMPOUND_STRING(
        "In der wie ein Pfirsich geformten Schale\n"
        "speichert es Gift und stellt daraus\n"
        "giftige Mochi her, die es Menschen und\n"
        "Pokémon anbietet."),
};
