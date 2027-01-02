# Pokémon Tourmaline – Spieler- und Entwickler-Guide

Dieser Guide erklärt die eigenen Funktionen von Pokémon Tourmaline:

- Geheimcodes und Infinity-Vitamine
- Raid-Bosskämpfe
- „Scale to Cap“ im Team-Menü
- die dunklen Menüs
- Mugshots
- die Kampfmusik
- Team Licht und Team Eternity
- die Kampfhintergründe
- die überarbeiteten Attacken
- die Trainer-Teams und alle Einstellungen der Trainer-Datei
- die Geschichte der Insel mit dem Leuchtturm
- das Festland mit Strand und Dorf

Die ganze Geschichte Schritt für Schritt, mit allen Prüfungen, Raids, Totems, Trainern, Items und wilden Pokémon, steht im **[Story-Guide](STORY_GUIDE.md)**. Seine Tabellen schreibt `python3 dev_scripts/tourmaline/story_guide.py` aus den Spieldaten neu, `--check` prüft nur, ob sie noch stimmen.

Die meisten Teile haben einen Abschnitt für Spieler und einen für Entwickler, die selbst etwas anlegen wollen. Nach jeder Änderung am Code wird das Spiel mit `make` neu gebaut.

## 1. Geheimcodes – für Spieler

### Wo gebe ich einen Code ein?

1. Öffne im laufenden Spiel mit **START** das Menü. Dort steht der Eintrag **CODES**. Im Hauptmenü gibt es ihn nicht mehr.
2. Wähle CODES. Es öffnet sich die Tastatur mit der Überschrift „Code eingeben:“.
3. Tippe den Code ein. Groß- und Kleinschreibung spielen keine Rolle: `tourmaline`, `TOURMALINE` und `Tourmaline` sind derselbe Code.
4. Drücke **START**, um zu **OK** zu springen, und bestätige mit **A**. Mit **B** kommst du ohne Eingabe zurück ins Menü.

### Was passiert dann?

- **Code angenommen!** Die Belohnungen kommen sofort an: Items in den Beutel, Geld aufs Konto, Pokémon ins Team (oder in den PC, wenn das Team voll ist). Danach wird das Spiel **automatisch gespeichert**. Nur ein neues Spiel, das du noch nie gespeichert hast, speicherst du selbst. So überschreibt ein Code nie einen anderen Spielstand.
- **Dieser Code ist leider ungültig.** Den Code gibt es nicht. Prüfe die Schreibweise.
- **Diesen Code hast du schon eingelöst.** Die meisten Codes gelten nur einmal pro Spielstand.
- **Für die Belohnungen ist kein Platz.** Der Beutel oder der PC ist voll. Du bekommst dann nichts. Mach Platz und versuch es noch einmal. Der Code bleibt so lange gültig.
- **In diesem Code steckt ein Pokémon.** Solche Codes gehen erst, wenn du dein erstes Pokémon gewählt hast.

### Die Codes im Spiel

| Code | Belohnung |
|---|---|
| `TOURMALINE` | 5 Sonderbonbons und 1 Meisterball |
| `WILLKOMMEN` | 10 Pokébälle, 5 Tränke und 3000 ¥ |
| `DARTIRI` | ein schillerndes Dartiri (Fletchling) auf Level 5 |
| `INFINITYUP` | die sechs Infinity-Vitamine (siehe unten) |

Alle Codes stehen im [Story-Guide](STORY_GUIDE.md#8-geheimcodes).

### Die Infinity-Vitamine

Der Code `INFINITYUP` gibt sechs besondere Vitamine: **Infinity HP Up, Infinity Protein, Infinity Iron, Infinity Carbos, Infinity Calcium und Infinity Zinc**. Sie liegen in der Items-Tasche des Beutels und haben diese Eigenschaften:

- Sie werden **nie verbraucht**. Man kann sie beliebig oft benutzen.
- Ein Einsatz setzt die EVs des passenden Werts **sofort auf das Maximum**: 252, solange die Summe aller EVs (510) noch Platz lässt.
- Ist der Wert schon voll, oder ist die Summe 510 erreicht, kommt „Das hätte keine Wirkung.“

Zum Benutzen: Beutel öffnen → Vitamin wählen → BENUTZEN → Pokémon antippen. Die Meldung lautet z. B. „Die Angriff-EVs von Dartiri sind jetzt am Maximum!“.

## 2. Geheimcodes – einen neuen Code anlegen

Alle Codes stehen in **`src/data/tourmaline_secret_codes.h`**. Ein neuer Code ist ein neuer Eintrag **am Ende** der Liste `sSecretCodes`.

### Ein Beispiel

```c
{
    .code = COMPOUND_STRING("SOMMER"),
    .rewards =
    {
        GIFT_ITEM(ITEM_SUPER_POTION, 5),
        GIFT_MONEY(2000),
        GIFT_MON(SPECIES_PIKACHU, 10),
    },
    .messageDE = COMPOUND_STRING("Einen schönen Sommer!"),
    .message = COMPOUND_STRING("Have a nice summer!"),
},
```

### Die Felder

| Feld | Bedeutung |
|---|---|
| `.code` | Was der Spieler eintippt, höchstens 11 Zeichen. Am besten nur Buchstaben A–Z. |
| `.rewards` | Bis zu **10** Belohnungen (siehe unten). |
| `.messageDE` / `.message` | Freiwilliger Text nach den Belohnungen, deutsch und englisch. `\n` bricht die Zeile um, höchstens vier Zeilen pro Seite, `\p` beginnt eine neue Seite. |
| `.reusable` | `TRUE`: der Code lässt sich beliebig oft einlösen. Ohne Angabe: nur einmal. |

### Die Belohnungen

| Kurzform | Bedeutung |
|---|---|
| `GIFT_ITEM(item, anzahl)` | Items, z. B. `GIFT_ITEM(ITEM_RARE_CANDY, 5)` |
| `GIFT_MONEY(betrag)` | Geld |
| `GIFT_MON(pokémon, level)` | Ein Pokémon, z. B. `GIFT_MON(SPECIES_EEVEE, 5)` |
| `GIFT_SHINY_MON(pokémon, level)` | Ein schillerndes Pokémon |
| `GIFT_FLAG(flag)` | Setzt ein Flag. Damit lassen sich Ereignisse im Spiel freischalten, z. B. eine Person, die erst nach dem Code erscheint. |

### Grenzen

- Platz ist für **1280 Codes**. Mehr gehen, wenn man `TOURMALINE_MAX_SECRET_CODES` in `include/global.h` erhöht (das kostet Platz im Spielstand).
- Ob ein Code eingelöst ist, merkt sich der Spielstand unter der **Nummer des Codes in der Liste**. Deshalb gilt:
  - neue Codes immer **hinten** anhängen,
  - keine alten Codes löschen oder umsortieren.

  Sonst gelten bei alten Spielständen die falschen Codes als eingelöst. `test/tourmaline_secret_codes.c` prüft alle Codes der Liste. Um einen Code abzuschalten, setzt man `.code` auf etwas, das niemand eintippt.

## 3. Raids – für Spieler

Ein Raid ist ein Kampf gegen einen einzelnen, besonders starken **Raid-Boss**, ähnlich den Mega-Kämpfen aus Pokémon-Legenden: Z-A.

### So läuft ein Raid ab

- Ein Raid wartet an einem festen **Ort auf der Karte**. Wo sie in ETERNIA stehen, zeigt der Story-Guide.
- Jede Raid-Art hat ihre eigene **Arena** und Musik: den Bau, den Mega-Tempel, die Tera-Höhle, das Dynamax-Stadion und den Riss der Proto-Pokémon.
- Vor dem Kampf öffnet sich der **Raid-Bildschirm** (nächster Abschnitt).
- Du kannst **nicht fliehen**, und während des Kampfs lassen sich keine Pokébälle werfen (Ausnahme: fangbare Bosse nach der letzten Phase, siehe unten). Der Boss kämpft mit der klugen Kampf-KI und kann **mehr KP** haben als ein normales Pokémon.
- Manche Bosse beginnen den Kampf mit einem **Auftakt**: Sie errichten z. B. sofort eine Barriere oder rufen Nebel herbei.
- Wird der Boss besiegt oder sinkt er unter eine bestimmte KP-Grenze, fällt er nicht. Er **wechselt die Phase**. Dabei kann er:
  - KP zurückbekommen,
  - sich **mega-entwickeln**,
  - Zustände abschütteln und gesenkte Werte zurücksetzen,
  - seine Statuswerte steigern und **neue Attacken** lernen,
  - eine **neue Fähigkeit** bekommen,
  - eine **Barriere** errichten, die Schaden verringert, oder eine Barriere fallen lassen,
  - **Wetter** (Regen, Sonne, Sandsturm, Hagel, Schnee, Nebel) oder ein **Feld** (Gras, Nebel, Elektro, Psycho) herbeirufen,
  - dein Pokémon **vergiften, verbrennen, lähmen, einschläfern oder einfrieren**,
  - die Werte deines Pokémon senken oder seine Steigerungen löschen.
- Jeder Phasenwechsel hat eine eigene Animation: Der Bildschirm wird dunkel, der Boden bebt, eine Aura in der Farbe des Bosses und Funken sammeln sich um den Boss, dann folgen ein Lichtblitz und Lichtsäulen. Eine neue Barriere leuchtet auf, eine zerbrechende Barriere zersplittert, und wenn die Aura dein Pokémon trifft, flackert es in dieser Farbe. Bekommt der Boss eine neue Fähigkeit, erscheint ihr Name in einem Fenster.
- Ein Boss kann bis zu **8 Phasenwechsel** haben. Erst in der letzten Phase kann er wirklich besiegt werden.
- **Fangbare Bosse:** Bei manchen Raids fällt der Boss nach der letzten Phase nicht einfach um. Stattdessen fragt das Spiel „Fangen / Nicht fangen“, und du darfst **einen** Ball werfen. Je nach Raid fängt der Ball sicher oder mit der normalen Fangchance. Das gefangene Pokémon hat wieder seine normalen Werte, ohne die Raid-KP. Die Belohnungen bekommst du trotzdem.
- Manche Raids erlauben Items aus dem Beutel, andere nicht. Pokébälle gehen nur bei fangbaren Bossen, und erst nach der letzten Phase.
- Für den **ersten Sieg** gibt es besondere Belohnungen, für **jeden** Sieg Beute. Die meisten Raids kommen am nächsten Tag wieder.
- Verlierst du, wirst du wie nach jeder Niederlage ins Pokémon-Center bzw. nach Hause gebracht.

### Der Bildschirm vor dem Raid

Er zeigt den Boss (bis zum ersten Sieg nur als Schatten), Sterne, Typ, Level, Schwächen, Regeln, Beute und deinen Rekord. Dort wählst du:

| Wahl | Bedeutung |
|---|---|
| Stufe | **Normal**, **Schwer** (3 Level, 30 % KP und 1 Beutewurf mehr) oder **Extrem** (6 Level, 60 % KP und 2 Beutewürfe mehr). Ein Sieg öffnet die nächste Stufe. Manche Beute gibt es nur auf hohen Stufen |
| Helfer | PROF. ZEDER, CORVIN, SERICA oder LINNEA, sobald du sie kennst. Sie greifen alle paar Züge ein. Ohne Helfer gibt es 1 Beutewurf mehr |
| Zuerst | welches Pokémon den Kampf beginnt |

Für Entwickler: `.stars`, `.noHelpers`, `.noTiers` und bei der Beute `.minTier` in der Datei des Raids (siehe `src/data/tourmaline/raids/VORLAGE.txt`), neue Helfer in `src/tourmaline/raid_helpers.c`.

Nach dem Sieg zeigt der **Belohnungs-Bildschirm** den Boss, deine Züge, K.O.s, die Stufe und eine Note von C bis S. Dann decken sich die Beutekarten eine nach der anderen auf. Die Farbe des Rahmens sagt, wie selten etwas ist.

### Wo die Raids und Totems stehen

Ort, Orden, Attacken und Beute **jedes** Raids und Totems stehen immer aktuell im [Story-Guide](STORY_GUIDE.md#4-raids). Auf der Insel gibt es vier Raids: **Tera-Trasla** und **Dynamax-Sterndu** schon vor dem ersten Orden, **Königin Honweisel** und **Eternia-Stollrak** danach.

Auf der Insel gibt es nur **ein Totem**, das Haupt-Totem Dressella. Sechs weitere sind fertig gebaut, stehen aber auf keiner Karte (Gengar, Tropius, Ampharos, Seedraking, Camerupt und Frosdedje). Für eine Prüfung auf dem Festland trägst du in ihrer Datei unter `src/data/tourmaline/totems/` nur den Ort bei `.places` ein.

Raids kommen nach einem Sieg wieder, Totems besiegst du nur einmal.

## 4. Raids – einen neuen Raid anlegen

Ein Raid ist **eine einzige Datei**. Die Person auf der Karte, den Bildschirm davor, den Kampf und die Belohnungen macht das Spiel daraus von selbst. In Porymap ist nichts einzutragen.

### In vier Schritten

**1. Nummer vergeben.** In `include/constants/tourmaline_raids.h` hinten eine Nummer anhängen und `RAID_COUNT` um eins erhöhen:

```c
#define RAID_MEGA_GARDEVOIR     15  // neu
#define RAID_COUNT              16  // war 15
```

**2. Datei anlegen.** `src/data/tourmaline/raids/VORLAGE.txt` enthält **jede** Einstellung mit Erklärung. Für den Anfang reicht das hier, zum Beispiel als `raids/gardevoir.h`:

```c
[RAID_MEGA_GARDEVOIR] =
{
    // ==== 1. WO ER STEHT
    NAME("Mega Gardevoir", "Mega-Guardevoir"),
    .places = { { MAP_PALMERA_BEACH, 31, 32 } },   // Karte, x, y
    .look = BOSS_LOOK_MEGA,
    .minBadges = 2,
    .showLocked = TRUE,
    .respawnDays = 1,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_GARDEVOIR,
    .levelMode = BOSS_LEVEL_PARTY,                 // so stark wie dein stärkstes Pokémon
    .nature = NATURE_MODEST,
    .heldItem = ITEM_GARDEVOIRITE,                 // für die Mega-Entwicklung nötig
    .moves = { MOVE_MOONBLAST, MOVE_PSYCHIC, MOVE_CALM_MIND, MOVE_THUNDERBOLT },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 200,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_MEGA,
    .music = MUS_TM_VS_RAID_MEGA,
    .auraColor = RGB(31, 12, 24),                  // färbt Kampf und Bildschirme

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_MEGA,
    .stages =
    {
        {   // bei 50 % KP: Mega-Entwicklung und ein Schild, der 3 Treffer hält
            .belowHp = 50,
            .holdAtHp = TRUE,
            .action = { .megaEvolve = TRUE, .shield = 50, .shieldHits = 3 },
        },
    },

    // ==== 6. REGELN
    .stars = 3,
    .playerGimmicks = BOSS_GIMMICK_ALL,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_GARDEVOIRITE, 1), GIFT_MONEY(5000) },   // nur beim ersten Sieg
    .drops =                                                            // bei jedem Sieg
    {
        { .item = ITEM_EXP_CANDY_M, .count = 2, .chance = 100 },
        { .item = ITEM_ABILITY_PATCH, .count = 1, .chance = 25, .minTier = RAID_TIER_EXTREME },
    },
    .money = 1000,
    .rolls = 1,
},
```

**3. Datei einhängen.** In `src/data/tourmaline/raids.h` eine Zeile bei den anderen, vor `};`: `#include "raids/gardevoir.h"`

**4. Prüfen und bauen:**

```bash
python3 dev_scripts/tourmaline/orte.py
python3 dev_scripts/tourmaline/pokemon_check.py
python3 dev_scripts/tourmaline/story_guide.py
make
```

`orte.py` sagt, ob der Boss an seinem Platz stehen kann. `orte.py MAP_PALMERA_BEACH` zeigt freie Stellen. `pokemon_check.py` sagt, ob das Pokémon im Spiel eingeschaltet ist.

### Die Regel, die alles erklärt

**Was in der Datei steht, gilt. Was nicht darin steht, gibt es nicht.** Ohne `.pulse` gibt es keinen Puls, ohne `.stages` keine Phasen.

### Die Bausteine des Kampfs

| Baustein | Wann er passiert | Gut für |
|---|---|---|
| `.opening` | gleich am Anfang | Schild, Wetter, ein Auftritt |
| `.pulse` | alle paar Runden | ständiger Druck, etwas Schaden |
| `.charge` | angekündigt, eine Runde später schlägt es ein | „Unterbrich ihn!“: genug Schaden (`.breakPercent`) stoppt den Angriff |
| `.stun` | wenn der Schild bricht oder die Ladung unterbrochen wird | die Belohnung für gutes Spiel: Der Boss verliert einen Zug und nimmt mehr Schaden |
| `.stages` | bei einer KP-Grenze (`.belowHp`), in einer Runde (`.atTurn`) oder kurz vor der Niederlage (`.lastStand`) | neue Form, neue Attacken, das große Finale |

In jedem Baustein steckt eine **Aktion** mit denselben Feldern: heilen, Schild, Wetter, Feld, Statuswerte, neue Attacken, Schaden am Spieler, neue Musik und mehr. Alle stehen in der Vorlage bei `.opening`.

**Damit ein Raid Spaß macht:**

- Ein Schild mit `.shieldHits` ist besser als einer ohne: Der Spieler sieht, dass er vorankommt.
- Zu jeder `.charge` gehört `.stun` mit `.onInterrupt = TRUE`.
- `.holdAtHp = TRUE` verhindert, dass ein starker Treffer eine Phase überspringt.
- Vor dem ersten Orden reichen `.hpPercent` um 100 bis 130 und zwei Phasen.

### Die Bildschirme

| Was | Wo |
|---|---|
| Farben | `.auraColor` des Bosses. Mehr ist nicht nötig, alles andere wird daraus gemischt |
| gemalte Bühnen je Arena | `dev_scripts/tourmaline/make_raid_screens.py` nach `graphics/tourmaline_raid/` |
| Bewegung, gemeinsame Teile | `src/tourmaline/raid_screen.c` |
| Auswahl vor dem Kampf | `src/tourmaline/raid_lobby.c` |
| Belohnungen, Note, Seltenheit | `src/tourmaline/raid_rewards.c`, die Beute selbst in `raid_loot.c` |
| Anzeige im Kampf: Phasen, Schild, Ladung | `src/tourmaline/raid_hud.c` |
| Sounds der Raids | `dev_scripts/tourmaline/music/raid_sounds.py` |
| Helfer: Teams, Texte | `src/tourmaline/raid_helpers.c`, Rückenbild und KI in `src/data/battle_partners.party`, `enum RaidHelper` in `include/tourmaline_raid.h` |
| Stufen | `RAID_TIER_LEVELS` und `RAID_TIER_HP` in `include/tourmaline_raid.h` |

### Die Raid-Nester

Nester haben keinen festen Boss. `src/data/tourmaline/raids/nests.h` sagt nur, wo sie stehen. `src/tourmaline/raid_nests.c` würfelt den Rest aus Tag, Nest und Zahl der Siege: Pokémon, Art, Sterne, Werte, Phasen und Beute. Derselbe Tag ergibt also immer denselben Raid, auch nach dem Neuladen.

| Was | Wo in `raid_nests.c` |
|---|---|
| welche Pokémon bei welchen Sternen | `sOneStar` bis `sFiveStars`, `sMegas` |
| Beute | `sCandy`, `sTreasures`, `sStones`, `sBattleItems`, `MakeDrops` |
| Schild, Phasen, großer Angriff | `MakeStages` |
| Chancen auf selten und schillernd | `RARE_CHANCE`, `SHINY_ONE_IN` |

### Ein Raid mitten in einer Szene

Ohne `.places` steht der Boss auf keiner Karte. Ein Skript startet ihn dann so:

```
setvar VAR_0x8004, RAID_MEGA_GARDEVOIR
goto Common_EventScript_Raid
```

### Grenzen

- Platz ist für **80 Raids** und **255 Totems**. Ob ein Raid gewonnen ist, steht im Spielstand unter seiner Nummer. Nummern deshalb nie ändern oder neu vergeben.
- Totems funktionieren genauso, mit `tourmaline_totems.h`, dem Ordner `totems/` und `totems.h`.
- Raids sind Einzelkämpfe gegen einen Boss. Mit Helfer werden sie zum Doppelkampf: zwei gegen einen.
- Die Tests der Bosse: `make check TESTS="Tourmaline raids"`.

## 5. Scale to Cap

Im Team-Menü gibt es bei jedem Pokémon den neuen Punkt **SCALE TO CAP**. Er bringt das Pokémon **sofort auf das aktuelle Level-Limit**. Dabei passiert alles, was auch bei einem Sonderbonbon passiert:

- Die neuen Werte werden angezeigt.
- Das Pokémon lernt neue Attacken (mit der üblichen Frage, wenn schon vier da sind).
- Entwicklungen starten wie gewohnt.

Danach steht z. B. „Dartiri wurde auf Lv. 15 gebracht!“. Ist das Pokémon schon auf oder über dem Limit, passiert nichts. Für Eier gibt es den Punkt nicht.

Kann sich das Pokémon entwickeln, obwohl es schon auf dem Limit ist (etwa durch Freundschaft oder ein getragenes Item), startet hier die Entwicklung.

Das Limit ist immer das **Level des stärksten Pokémon im Team des nächsten Bosses**, je nach Schwierigkeit. Über dem Limit gibt es keine EP. Alle Werte stehen in `STORY_GUIDE.md` unter „Level-Grenze und Orden“.

**Für Entwickler:** Die Reihenfolge der Bosse steht in `sLevelCaps` in `src/caps.c`: eine Variable oder Flag, der Wert, ab dem der Boss besiegt ist, und der Trainer. Das Level liest das Spiel selbst aus dem Team in `src/data/trainers_tourmaline.party`. `LEVEL_CAP_AFTER_LAST_BOSS` gilt nach dem letzten Boss.

## 6. Dunkle Menüs

| Bildschirm | Was er kann | Datei |
|---|---|---|
| Hauptmenü | Insel bei Nacht, Karte mit Spielstand und Team, Neues Spiel, Optionen | `src/tourmaline/main_screen.c` |
| Startmenü | Raster aus Kacheln; unter dem Raster steht zum gewählten Punkt ein aktueller Wert (z. B. gefangene Arten), dazu Team, Geld und Uhr; Speichern mit eigener Seite; SELECT speichert sofort | `src/tourmaline_start_menu.c`, Bilder `make_menu_icons.py` |
| Pokédex | Kästchen mit allen Pokémon, Filter nach gesehen, gefangen und Typ, Werte, Entwicklungen, Attacken, Fundorte | `src/tourmaline/dex.c` |
| Beutel | zwölf Taschen als Raster mit Bildern, bei TMs sieht man, wer sie lernt | `src/item_menu.c`, `src/tourmaline/bag_grid.h`, Grafik `make_bag.py` |
| Team | Aufbau wie in Schwert und Schild: links die Liste, rechts eine Tafel mit Bild, Typen, Fähigkeit, Item und Attacken; links/rechts springt an den Anfang und das Ende | `src/party_menu.c`, Grafik `make_party_menu.py` |
| Bericht | Name, Wesen, Fähigkeit, Attacken, FP und DV direkt ändern | `src/tourmaline/report.c` |
| Trainerpass | Orden, Spielzeit, Fortschritt, bis zu fünf Sterne, lässt sich umdrehen | `src/tourmaline/trainer_pass.c` |
| Aufgaben | Seite 1: die Geschichte in Kapiteln, danach je Gebiet die Nebenquests; rechts der nächste Schritt und die Belohnung | `src/tourmaline/quest_log.c` |
| Optionen | vier Gruppen (Spiel, Kampf, Menü, Ton), neu: Tempo der Animationen, Lautstärke der Musik, KP-Alarm, Wirkungs-Hinweis, Ortsnamen, Bewegung in Menüs, Uhr mit 12 oder 24 Stunden | `src/option_menu.c` |
| Raids | siehe Abschnitt 4 | `src/tourmaline/raid_*.c` |

Die Grafik-Skripte liegen in `dev_scripts/tourmaline/`. Die gemalten Hintergründe macht `make_ui_art.py`.

**Die Sterne auf dem Trainerpass** gibt es für: alle Orden, alle Raids, einen besiegten Totem-Boss, 150 gefangene Arten und den Modus Extrem.

**FP und DV im Bericht:** auf der Seite WERTE mit A anfangen. Links und rechts ändern den Wert (4 FP pro Schritt, schneller beim Halten), L und R setzen ihn auf null oder so hoch wie möglich, SELECT wechselt zwischen FP und DV. Mehr als 510 FP insgesamt gehen nicht. Im Kampf ist alles gesperrt.

### Eine neue Option

In `src/option_menu.c`: ein Name im `enum`, ein Eintrag in `sOptions` (Name, Erklärung, Auswahl), je eine Zeile in `Get()` und `Set()` und der Platz in `sGroups`. Gespeichert wird in `struct SaveBlock2` in `include/global.h`; die Bits neben `optionsAnimSpeed` sind die letzten, für mehr braucht es ein neues Feld.

### Ein eigenes Menü bauen

Alle neuen Bildschirme benutzen denselben Baukasten, `src/tourmaline/ui_kit.h`. Der ganze Bildschirm ist eine Leinwand, auf die man Karten, Balken und Texte malt. So sieht ein kleines Menü aus:

```c
#include "ui_kit.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"

TEXT2(sText_Title, "MY MENU", "MEIN MENÜ");
TEXT2(sText_Hello, "Hello!", "Hallo!");
TEXT2(sText_Help, "{B_BUTTON} Back", "{B_BUTTON} Zurück");

static void CB2_Leave(void)
{
    UiKit_Frame();
    if (!gPaletteFade.active)
    {
        UiKit_Close();
        SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
    }
}

static void CB2_MyMenu(void)
{
    UiKit_Frame();
    if (!gPaletteFade.active && JOY_NEW(B_BUTTON))
    {
        UiKit_FadeOut();
        SetMainCallback2(CB2_Leave);
    }
}

void CB2_OpenMyMenu(void)
{
    UiKit_SetArt(&gUiArt_Options);              // ein gemalter Hintergrund; ohne diese Zeile: Kristalle in der Farbe des Themas
    UiKit_Open(&gUiTheme_Mint);                 // auch _Plum und _Gold
    UiKit_Header(T2(sText_Title), NULL);
    UiKit_Card(12, 30, 216, 40, UC_CARD, UC_BORDER);
    UiKit_TextFit(20, 40, FONT_NORMAL, gUiWhite, T2(sText_Hello), 200);
    UiKit_Footer(T2(sText_Help));
    UiKit_Show();
    SetMainCallback2(CB2_MyMenu);
}
```

- `TEXT2(name, englisch, deutsch)` legt einen Text in beiden Sprachen an, `T2(name)` nimmt den richtigen.
- `UiKit_TextFit` nimmt eine schmalere Schrift, wenn der Text nicht passt. `UiKit_TextBlock` bricht lange Texte selbst um.
- Ändert sich etwas: `UiKit_Clear()`, alles neu malen, **einmal** `UiKit_Copy()`. Nicht öfter als einmal pro Bild.
- Geräusche: `SE_TM_CURSOR` (Cursor), `SE_TM_TAB` (andere Seite), `SE_TM_OPEN`, `SE_TM_BACK`, `SE_TM_PLUS`, `SE_TM_MINUS`, `SE_TM_ACCEPT`. Sie entstehen in `dev_scripts/tourmaline/music/ui_sounds.py`.

### Eine neue Aufgabe im Aufgabenbuch

Das Buch speichert nichts Eigenes, es liest Flags und Variablen der Skripte. In `src/tourmaline/quest_log.c`:

1. Texte mit `TEXT2` schreiben, einen für jeden Stand der Quest.
2. Eine Funktion `Step_MeineQuest`, die je nach Flag oder Variable `STEP(QUEST_NEW, …)`, `STEP(QUEST_OPEN, …)` oder `STEP(QUEST_DONE, …)` liefert.
3. Eine Zeile in `sQuests`: Namen, Pokémon als Bild, Belohnung, Funktion.

Die Quests der Insel selbst (Personen, Dialoge, Kämpfe) stehen in `dev_scripts/tourmaline/island/quests.py` und `stories.py`. Ist jede Quest erledigt, schenkt der Brunnen in CORALIA ein Glücks-Ei. Kommt eine achte dazu, muss sie auch in die Abfrage am Brunnen in `quests.py`.

### Die Taschen des Beutels

In welche Tasche ein Item kommt, sagt `.pocket` in `src/data/items.h`:

| Tasche | Konstante | Plätze |
|---|---|---|
| Items | `POCKET_ITEMS` | 72 |
| Medizin | `POCKET_MEDICINE` | 50 |
| Bälle | `POCKET_POKE_BALLS` | 30 |
| Kampf | `POCKET_BATTLE` | 24 |
| Training | `POCKET_TRAINING` | 62 |
| Trage-Items | `POCKET_HELD` | 194 |
| Entwicklung | `POCKET_EVOLUTION` | 58 |
| Mega-Steine | `POCKET_MEGA` | 120 |
| Schätze | `POCKET_TREASURES` | 72 |
| TMs und VMs | `POCKET_TM_HM` | 108 |
| Beeren | `POCKET_BERRIES` | 70 |
| Basis-Items | `POCKET_KEY_ITEMS` | 90 |

Die Plätze stehen in `include/constants/global.h` (`BAG_…_COUNT`). Wer sie ändert, macht alte Spielstände unbrauchbar. Der Test `make check TESTS="Items are"` meldet Items ohne passende Tasche.

### Die Kampf-Oberfläche

- **Bilder:** `dev_scripts/tourmaline/make_battle_ui.py` zeichnet KP-Boxen, KP- und EP-Balken, Status-Schilder (deutsch `status_de.png`, englisch `status.png`), die Ball-Leiste, den Textkasten, das Fähigkeiten-Fenster, die Hinweise „L INFO“ und „R Ball“, die Knöpfe für Mega, Z und so weiter und die Wetter-Anzeige. Die Farben stehen oben im Skript (`BOX`, `BAR`, `PANEL`, `MENU`, `POP`).
- **Symbole:** `dev_scripts/tourmaline/make_battle_icons.py` schreibt die Typ- und Menü-Symbole und die Zeichen für die Wirkung nach `src/data/tourmaline_battle_icons.h`.
- **Menü:** `src/tourmaline/battle_menu.c` zeichnet die vier Knöpfe (Kampf, Beutel, Pokémon, Flucht) und die Attacken-Karten. Die Typ-Farben stehen in `sTypeColors`, die Farben der Wirkung in `sSignColors`.
- **Zeichen auf den Karten:** grüner Pfeil nach oben = sehr effektiv, Kreis = normal, oranger Pfeil nach unten = nicht sehr effektiv, Kreuz = keine Wirkung. AP werden gelb, orange und rot, wenn sie knapp werden.

## 7. Mugshots

Vor wichtigen Kämpfen schiebt sich ein **Mugshot-Banner** ins Bild, mit dem Gegner auf der einen und dem Spieler auf der anderen Seite. Das neue Banner hat:

- Diagonalstreifen und Glanz,
- Speed-Lines,
- eine Zickzack-Kante zwischen den beiden Hälften.

### Die Farben

Zu den bisherigen Farben Lila, Grün, Pink, Blau und Gelb kommen elf neue: **Braun, Gold, Silber, Rot, Orange, Weiß, Schwarz, Hellblau, Dunkelgrün, Bronze und Platin**.

### Wer hat einen Mugshot?

| Trainer | Farbe |
|---|---|
| SILVAN (Hainwächter) | Grün |
| SERICA (Arena 1) | Lila |
| LINNEA | Pink |
| CORVIN | Navy |
| SOLARA und HELIO (Team Licht) | Sand |

**Für Entwickler:** Einen Mugshot bekommt ein Trainer in `src/data/trainers_tourmaline.party` mit einer Zeile wie `Mugshot: Gold`. Erlaubt sind die Farben oben auf Englisch (`Purple`, `Green`, `Pink`, `Blue`, `Yellow`, `Brown`, `Gold`, `Silver`, `Red`, `Orange`, `White`, `Black`, `Light Blue`, `Dark Green`, `Bronze`, `Platinum`). Das Banner erzeugt `dev_scripts/tourmaline/make_mugshot_gfx.py`.

## 8. Die Musik

Alle Werkzeuge liegen in `dev_scripts/tourmaline/music/`. Jedes wird **aus dem Hauptordner** des Spiels gestartet, danach kommt `make`.

| Ich möchte … | Werkzeug |
|---|---|
| ein altes Lied remixen | `make_remixes.py` |
| ein eigenes Kampflied schreiben | Melodie in `themes.py`, Stil in `styles.py`, dann `make_battle_music.py` |
| alle Lieder gleich laut machen | `level.py` |
| prüfen, ob sich zwei Lieder zu ähnlich sind | `compare.py` |
| Musik für einen Ort, den Titel, Surfen oder Fahrrad | `place_themes.py`, dann `make_place_music.py NAME` und `level.py world` |
| Musik für einen Sieg oder eine Fanfare | `scene_themes.py`, dann `make_scene_music.py` |
| ein Lied anhören, ohne zu spielen | `render.py` |
| eigene Instrumente | `samples.py` |
| Töne für Cursor, Text und Menüs | `ui_sounds.py` |
| Töne für Türen, Wände, Bälle, Treffer, Ohnmacht und alles andere in der Spielwelt | `world_sounds.py` |

### Ein Lied benutzen

Jedes Lied hat einen Namen wie `MUS_TM_VS_ACE` oder `MUS_VS_RIVAL`. Alle stehen in `include/constants/songs.h`. Die Lieder mit `TM` sind neu geschrieben, `MUS_VS_…`, `MUS_ENCOUNTER_…` und `MUS_VICTORY_…` ohne `TM` sind die Remixe.

| Wo soll es spielen? | So geht es |
|---|---|
| im Kampf gegen einen Trainer | in `src/data/trainers_tourmaline.party`: `Battle Music: MUS_VS_RIVAL` |
| wenn ein Trainer dich anspricht | dort die Zeile `Music: …` |
| in einem Raid oder Totem-Kampf | in der Datei des Bosses: `.music = MUS_VS_RAYQUAZA,` |
| ab einer bestimmten Phase | in der Aktion der Phase: `.music = MUS_TM_VS_RAID_FINAL` |
| auf einer Karte | in Porymap bei der Karte unter „Song“ |
| in einer Szene | im Skript `playbgm MUS_TM_NIGHTMARE, FALSE`, danach `fadedefaultbgm` |

Ohne eigene Angabe entscheidet `GetBattleBGM` in `src/pokemon.c`. Remix und neues Thema wechseln sich bei normalen Trainern und wilden Pokémon ab (`Tourmaline_PlaysRemix` in `src/tourmaline/battle_music.c`): Ein Trainer hat immer dasselbe Lied, bei wilden Pokémon entscheidet der Zufall.

### Die Musik der Welt

Jeder Ort hat ein eigenes Stück mit eigenem Takt und eigenen Instrumenten. **Pokémon-Center, Markt und Arena sind Remixe der Hoenn-Themen** (`MUS_POKE_CENTER`, `MUS_POKE_MART`, `MUS_GYM`).

Durch alles zieht sich das **Turmalin-Motiv** (sol la DO, mi re): Es eröffnet den Titel, gehört zu INSEL CORALIA, klingt in den Häusern als Spieluhr, schaut bei der Überfahrt zurück, geht im Albtraum schief und strahlt vom befreiten Leuchtturm. Auch der Orden erklingt damit.

| Ort | Lied | Charakter |
|---|---|---|
| Titel | `MUS_TITLE` | Hörner, Pauken, großes Orchester |
| INSEL CORALIA / Häuser | `MUS_TM_CORALIA`, `_HOME` | Flöte und Harfe / Spieluhr im Walzertakt |
| Strände von CORALIA | `MUS_TM_CORALIA_BEACH` | Steel-Band |
| der letzte Abend | `MUS_TM_CORALIA_NIGHT` | Gitarre am Feuer |
| LEUCHTTURMWEG | `MUS_TM_CORALIA_COAST` | Seemannslied |
| INSELPFAD | `MUS_TM_CORALIA_FOREST` | Wanderlied mit Trompete |
| MOOSHAIN / Häuser | `MUS_TM_MOSSGROVE`, `_HOME` | Polka zum Erntefest / derselbe Tanz, müde am Ofen |
| BLÜTENWALD | `MUS_TM_BLOSSOM_WOODS` | fünf Schläge, Bambusflöte |
| LABOR | `MUS_TM_LAB` | Synthesizer und Glas |
| LEUCHTTURM | `MUS_TM_LIGHTHOUSE`, `_DAY` | Uhrwerk in Moll / das Motiv in Dur |
| PALMERA-STRAND | `MUS_TM_PALMERA_BEACH` | Reggae |
| PALMERA / Häuser | `MUS_TM_PALMERA`, `_HOME` | Bossa nova |
| vor einem Raid | `MUS_TM_RAID_LOBBY` | Taiko und Bass |
| Räume für zwei Spieler | `MUS_TM_LINK` | Konsolen-Pop |

Ein Ort sieht in `place_themes.py` so aus wie ein Kampflied (nächste Abschnitte), dazu kommen zwei Buchstaben für `form`: `k` ist die Begleitung (`comp`, gespielt von `comp_v`), `r` die Hand-Trommeln (`perc`).

### Die Remixe

Ein Remix nimmt das Original unverändert aus `music/emerald/` und baut daraus ein längeres Stück:

1. **Intro und erste Runde:** das Original mit neuem Schlagzeug, neuem Bass, Gitarre oder Synthesizer und einer zweiten Stimme.
2. **Ruhiger Teil:** kein Schlagzeug, lange Bassnoten, gebrochene Akkorde, die Melodie steht allein.
3. **Trommelwirbel**, der immer dichter wird.
4. **Der Drop:** ein anderer Rhythmus, neue Akkorde, die Melodie zweistimmig, in Kämpfen außerdem höher als vorher.
5. Ein Lauf über die Trommeln, dann beginnt es wieder bei 1.

**Einen Remix ändern.** In `make_remixes.py` hat jedes Lied eine Zeile in `SONGS`:

```python
'vs_rival': dict(ROCK, groove='punk', drop='metal', riff='sync', lift=3),
```

| Einstellung | Bedeutung | Werte |
|---|---|---|
| erstes Wort | der Grundklang | `ROCK` (Gitarre und Blech), `DANCE` (Synthesizer), `SOFT` (E-Piano) |
| `groove` | Schlagzeug der ersten Runde | `drive`, `rush`, `gallop`, `metal`, `punk`, `half`, `march`, `dance`, `dnb`, `funk`, `tribal`, `soft`, `none` |
| `drop` | Schlagzeug im Drop | dieselben |
| `riff` | Rhythmus der Akkorde im Drop | `chug`, `gallop`, `stabs`, `sync`, `long`, `eighth`, `off`, `tresillo` |
| `lift` | so viele Halbtöne höher ist der Drop | 0 bis 3 klingt gut |
| `breaks` | höchstens so viele Takte ruhiger Teil | 0 = keiner |
| `chords` | wer den Bass begleitet | `power`, `chug`, `saw`, `epiano`, `None` |
| `second` | wer die zweite Stimme spielt | `brass`, `saw`, `None` |
| `lead` | wer die Melodie im Drop übernimmt | jedes Instrument aus `P` in `arranger.py`, z. B. `flute`, `koto`, `piano` |
| `bass` | neuer Bass im Drop | ein Name aus `BASSES` in `arranger.py` oder `forms.py` |
| `kit` | andere Trommeln | `CLAPS` (Klatschen), `WOOD` (Tamburin) |
| `tempo` | Geschwindigkeit | 1.05 = 5 % schneller |
| `vol` | Lautstärke | ROCK 66, SOFT 74, höchstens 127 |

Dann nur dieses Lied neu machen, anhören und bauen:

```bash
python3 dev_scripts/tourmaline/music/make_remixes.py vs_rival
python3 dev_scripts/tourmaline/music/render.py hoerprobe mus_vs_rival
make
```

**Nach jeder Änderung an der Musik** einmal prüfen, ob das Spiel ein Lied verlangt, das gar nicht in der ROM ist. So ein Lied wäre stumm:

```bash
python3 dev_scripts/tourmaline/music/check_songs.py
```

Die Hörprobe liegt dann als `hoerprobe/mus_vs_rival.mp3` im Hauptordner (braucht `ffmpeg` und `numpy`). Sie klingt fast wie im Spiel, aber nicht ganz genau gleich.

**Ein weiteres Lied remixen:**

1. Die unveränderte Datei `mus_NAME.mid` nach `dev_scripts/tourmaline/music/emerald/` kopieren. Gut geeignet sind Lieder mit eigener Bass-Stimme und höchstens 9 Spuren. Die Schleife muss mit den Marken `[` und `]` markiert sein, sonst gibt es keinen Drop.
2. Eine Zeile in `SONGS` eintragen. Bei Liedern, die nicht aus Smaragd sind, gehört die Instrumenten-Gruppe dazu, sie heißt wie die Datei in `sound/voicegroups/`: `instruments='rg_route1'`.
3. `make_remixes.py NAME` starten. Steht das Lied in `sound/song_table.inc` als `not used`, muss es dort wieder eingetragen werden. Wie das geht, steht oben in der Datei. Meldet der Bau danach ein fehlendes `DirectSoundWaveData_…`, in `sound/direct_sound_data.inc` bei diesem Namen das `@ not used:` und in der Zeile darunter das `@` entfernen.

### Ein eigenes Kampflied schreiben

In `themes.py` ist ein Lied ein Steckbrief und eine Melodie. Ein Eintrag pro Takt, `Ton:Länge`, die Länge in Achteln:

```python
'trainer': dict(NORMAL, key='A', mode='aeolian', bpm=184, lead='trumpet',
    A=['5:3 8:3 7:2', '8:1 7:1 5:4 3:1 4:1', …],   # Strophe
    B=['10:6 9:1 8:1', '7:4 5:4', …],              # Refrain
    C=['1:1 1:1 r:1 3:1 r:1 4:1 5:2', …]),         # ruhiger Teil
```

- Die Töne sind Stufen der Tonleiter: `1` Grundton, `5` Quinte, `8` Grundton eine Oktave höher. `r` ist eine Pause, `-` hält den Ton davor, `#7` und `b2` verändern ihn um einen Halbton.
- `mode`: `aeolian` klingt traurig oder kämpferisch, `major` fröhlich, `phrygian` bedrohlich, `mixolydian` heldenhaft.
- Akkorde, Bass, Gitarre, Schlagzeug und Intro findet `arranger.py` selbst.
- `python3 dev_scripts/tourmaline/music/make_battle_music.py trainer` schreibt das Lied und trägt es überall ein. Aus dem Namen `mein_lied` wird `MUS_TM_VS_MEIN_LIED`.

### Der Stil eines Kampflieds

Die Melodie allein macht noch kein eigenes Lied. In `styles.py` hat jedes Thema eine Zeile, die sagt, **wie** es gespielt wird:

```python
'double': dict(key='G', mode='harmonic', bpm=132, intro='count', turn='stop',
    form=['A dbga', '? dbgc', 'B dbg2p', 'A dbg2at'], drums='latin', bass_a='tango',
    lead='accordion', lead_b='trumpet', guitar='nylon', ...),
```

| Wort | Bedeutung | Beispiele |
|---|---|---|
| `bpm`, `bar` | Tempo und Achtel pro Takt | `bar=6` Walzer, `7` Siebenertakt, `10` Fünfertakt, `12` Zwölfachtel |
| `intro` | der Anfang | `riff`, `taiko`, `solo`, `bells`, `riser`, `crash`, `count`, `chip`, `choir`, `call`, `fanfare`, `alarm` |
| `form` | die Abschnitte nacheinander | `'A dbg2a'`: Melodie A mit Schlagzeug, Bass, Gitarre, zweiter Stimme, Antworten; `'! dbg'` ist ein Solo |
| `ost` | das eigene Riff | eine Zeile wie in der Melodie |
| `turn` | der Weg zurück zum Anfang | `stop`, `drums`, `riser`, `breath`, `run`, `none` |
| `lead`, `lead_b`, `second`, `answer`, `guitar` | wer spielt | jedes Instrument aus `P` in `arranger.py` |

Alle Buchstaben für `form` stehen oben in `forms.py`. Danach `make_battle_music.py NAME`, dann `level.py mus_tm_vs_NAME` für die Lautstärke. `compare.py` zeigt die ähnlichsten Paare. Über 75 würde man zwei Lieder verwechseln.

Die Siegeslieder stehen in `scene_themes.py` unter `VICTORY` und benutzen dieselben Wörter. Nur diese neu machen: `make_scene_music.py victory`.

### Was die Hardware vorgibt

- Höchstens **10 Spuren** pro Lied, höchstens **12 Instrumente** klingen gleichzeitig. Ist alles belegt, behalten Melodie, Bass und Schlagzeug ihren Platz.
- Soundeffekte haben immer Vorrang vor der Musik.

## 9. Team Licht und Team Eternity

Tourmaline hat zwei eigene Schurken-Teams:

| | Team Licht | Team Eternity |
|---|---|---|
| Farben | Weiß und Gold | Schwarz und Violett |
| Logo im Kampfübergang | eine Sonne | ein Unendlich-Zeichen |
| Trainerklassen | TEAM LICHT, LICHT ADMIN, LICHT BOSS | ETERNITY, ETERN. ADMIN, ETERN. BOSS |
| Rüpel | Philo, Aurora, Lux, Stella | noch keine |
| Admins | Solara, Helio (Mugshot Sand) | noch keine |
| Boss | Lumen (wird bisher nur erwähnt) | noch keiner |
| Kampfhintergrund | goldene Bühne | violette Bühne |

Jedes Team hat außerdem:

- Trainerbilder für Rüpel (männlich und weiblich), Admins und Boss,
- Overworld-Figuren (Rüpel männlich und weiblich, Boss) mit eigener Palette: `OBJ_EVENT_GFX_LICHT_GRUNT_M`, `_F`, `OBJ_EVENT_GFX_LICHT_LEADER` und die Gegenstücke mit `ETERNITY`,
- eigene Rüpel- und Boss-Musik (siehe Abschnitt 8).

Den ersten Auftritt hat **Team Licht** im Leuchtturm (Abschnitt 13): Rüpel auf den Etagen, Solara und Helio auf dem Dach. Von Team Eternity gibt es Grafiken, Klassen und Musik, aber **noch keine Trainer**: In der Trainer-Datei stehen nur Trainer, gegen die man im Spiel wirklich kämpft. Wenn das Team auftreten soll, legt man seine Trainer dort neu an (Abschnitt 12).

Die Grafiken erzeugt `dev_scripts/tourmaline/make_teams_gfx.py`. Die Trainerbilder und Figuren sind umgefärbte Team-Aqua- und Team-Magma-Figuren. Die Overworld-Figur des Licht-Bosses basiert auf Troy.

## 10. Kampfhintergründe

Es gibt **58 eigene Hintergründe** und keinen Original-Hintergrund mehr. Alle sind neu gemalt: mit Licht, Tiefe und einer passenden Plattform (Grasbüschel, Steinplatte, Wolke, Wasserringe, leuchtende Arena-Scheibe). Sie sich nach Ort, Boden, Wetter und Gegner richten.

### Die Hintergründe

- **Natur:**
  - Wald
  - Strand (Meer und Palmen)
  - Wüste (Dünen)
  - Asche
  - Schnee
  - Vulkan
  - Regen mit Pfützen
  - Marsch
  - Sumpf
- **Besondere Orte:**
  - Stadt (Skyline)
  - Friedhof (Grabsteine, Mond)
  - Über den Wolken
  - Eishöhle
  - Himmelssäule
  - Zerrwelt
  - Weltraum
  - Ultra-Raum
  - Raid-Höhle
- **Arenen:**
  - eine für jeden Typ: Normal, Gestein, Kampf, Elektro, Feuer, Flug, Psycho, Wasser, Pflanze, Gift und Boden
  - je eine Bühne für Team Licht und Team Eternity

### Wann kommt welcher Hintergrund?

| Wo / gegen wen | Hintergrund |
|---|---|
| Prüfungswald von MOOSHAIN | Wald |
| Jede Arena | Arena des passenden Typs |
| Sandsturm | Wüste |
| Sand | Strand |
| Pfützen, und Regen auf Routen und in Städten | Regen mit Pfützen |
| Seichtes, fließendes Wasser | Marsch |
| Nebel auf Routen und in Städten | Sumpf |
| Schneewetter | Schnee |
| Normaler Boden in Großstädten | Stadt |
| Raids | Raid-Höhle |
| Team Licht / Team Eternity | ihre Bühne |
| Endynalos | Eternity-Bühne |
| Giratina | Zerrwelt |
| Deoxys, Jirachi, Dialga, Palkia, Arceus | Weltraum |
| Necrozma, Solgaleo, Lunala und alle Ultrabestien | Ultra-Raum |
| Ho-Oh, Lugia, Latias, Latios, Zapdos und die Kräfte-Legenden (Boreos, Voltolos, Demeteros, Cupidos) | Über den Wolken |
| Arktos, Regice, Kyurem, Polaross | Schnee |
| Lavados, Entei, Heatran, Volcanion | Vulkan |
| Mew, Celebi, Shaymin, Viridium, Zarude | Wald |
| Marshadow, Phantoross | Friedhof |

Groudon und Kyogre kämpfen zwischen Lava und Meer, Rayquaza auf der Himmelssäule. Wo nichts davon zutrifft, kommen die neuen Bilder für Gras, Höhle, Wasser, Gebäude und so weiter. Die Hintergründe beeinflussen auch Naturkraft, Geheimpower und Tarnung.

### Für Entwickler

- Die Bilder malt `dev_scripts/tourmaline/battle_bgs/paint.py`. Was auf einem Bild zu sehen ist, steht in `scenes.py` (eine Funktion je Ort, die Plattform steht in der Zeile darüber), die Pinsel stehen in `kit.py`, die Symbole der Bildschirme in `symbols.py`. Nach einer Änderung:

  ```
  python3 dev_scripts/tourmaline/battle_bgs/paint.py                              # alle
  python3 dev_scripts/tourmaline/battle_bgs/paint.py beach,cave --sheet bild.png  # nur zwei, dazu ein Übersichtsbild
  ```

- Jedes Bild hat zwei Paletten mit je 15 Farben, jede Kachel nimmt die bessere. Die dritte Palette gehört zur Animation am Kampfanfang und kommt aus dem Ordner der Animation, die in `src/data/battle_environment.h` bei `ENVIRONMENT_ENTRY` steht.
- Die Dateien landen in `graphics/battle_environment/tm/<name>/`.
- Welcher **Ort** welchen Hintergrund bekommt, steht in der Liste `sTourmalinePlaceEnvironments` in `src/battle_setup.c`. Eine neue Zeile wie `{MAP_PALMERA_BEACH, BATTLE_ENVIRONMENT_FOREST, FALSE}` genügt. `TRUE` am Ende heißt: auch beim Surfen.
- Ein **einzelner Trainer** bekommt seinen Hintergrund mit einer Zeile in der Trainer-Datei, z. B. `Environment: Beach` (siehe Abschnitt 12). Sie geht allen anderen Regeln vor.
- Die Regeln für **Gegner** (Raids, Teams, Arenen, Legendäre) stehen in `Tourmaline_GetOpponentEnvironment` und `Tourmaline_GetLegendEnvironment` in `src/battle_bg.c`.
- Einen neuen Hintergrund trägt man in `src/data/graphics/battle_environment.h`, `include/graphics.h`, `include/constants/battle.h` und `src/data/battle_environment.h` ein, nach dem Muster der anderen `Tm…`-Einträge.

## 11. Die überarbeiteten Attacken

In Tourmaline soll jede Attacke einen Sinn haben. Deshalb wurden zwei Gruppen von Attacken geändert. Die Namen im Spiel bleiben englisch, ebenso die Beschreibungen.

### Schwache Werte-Attacken machen jetzt Schaden

Attacken, die nur einen Wert um eine Stufe ändern, waren fast nutzlos. Jetzt machen sie schwachen Schaden, und ihr Effekt tritt **immer** ein.

| Attacke | Typ | Stärke | Art | Ziel | Effekt (100 %) |
|---|---|---|---|---|---|
| Heuler (Growl) | Fee | 20 | Spezial | beide Gegner | Angriff −1 |
| Rutenschlag (Tail Whip) | Normal | 20 | Physisch | beide Gegner | Verteidigung −1 |
| Silberblick (Leer) | Unlicht | 20 | Spezial | beide Gegner | Verteidigung −1 |
| Fadenschuss (String Shot) | Käfer | 20 | Spezial | beide Gegner | Initiative −1 |
| Sandwirbel (Sand Attack) | Boden | 25 | Physisch | ein Gegner | Initiative −1 |
| Kameradschaft (Play Nice) | Normal | 40 | Spezial | ein Gegner | Angriff −1 |
| Vertrauenssache (Confide) | Normal | 40 | Spezial | ein Gegner | Sp.-Angriff −1 |
| Kulleraugen (Baby-Doll Eyes) | Fee | 30 | Spezial, Priorität +1 | ein Gegner | Angriff −1 |
| Schärfer (Sharpen) | Normal | 40 | Physisch, Kontakt | ein Gegner | eigener Angriff +1 |
| Härtner (Harden) | Normal | 40 | Physisch, Kontakt | ein Gegner | eigene Verteidigung +1 |

### Status-Attacken mit neuem Effekt

| Attacke | Neuer Effekt |
|---|---|
| Meditation (Meditate) | Angriff und Sp.-Verteidigung +1 |
| Panzerschutz (Withdraw) | Verteidigung und Sp.-Verteidigung +1 |
| Einigler (Defense Curl) | Verteidigung und Sp.-Verteidigung +1, verstärkt weiter Walzer |
| Jauler (Howl) | Angriff und Verteidigung +1 für sich und den Partner |
| Duftwolke (Aromatic Mist) | Sp.-Angriff und Sp.-Verteidigung +1 für sich und den Partner |
| Rauchwolke (Smokescreen) | beide Gegner: Sp.-Angriff und Initiative −1 |
| Blitz (Flash) | Gegner: Angriff und Sp.-Angriff −1 |
| Psykraft (Kinesis) | Gegner: Angriff und Verteidigung −1 |
| Lockduft (Sweet Scent) | beide Gegner: Verteidigung und Sp.-Verteidigung −1 |
| Doppelteam (Double Team) | Verteidigung und Initiative +1 |
| Komprimator (Minimize) | Initiative +2. Stampfer und ähnliche Attacken treffen weiter doppelt. |

### Keine Genauigkeits- oder Ausweich-Effekte mehr

Attacken, die die Genauigkeit des Gegners senkten oder den eigenen Ausweichwert erhöhten, haben jetzt andere Nebeneffekte:

| Attacke | Neuer Nebeneffekt |
|---|---|
| Lehmschelle (Mud-Slap) | Initiative −1 (100 %) |
| Octazooka | Initiative −1 (50 %) |
| Lehmbrühe (Muddy Water) | Initiative −1 (30 %) |
| Schlammbombe (Mud Bomb) | Initiative −1 (30 %) |
| Spiegelsalve (Mirror Shot) | Sp.-Verteidigung −1 (30 %) |
| Grasmixer (Leaf Tornado) | Verteidigung −1 (50 %) |
| Nachtflut (Night Daze) | Sp.-Verteidigung −1 (40 %) |
| Zackenblitz (Zippy Zap) | eigene Initiative +1 statt Ausweichwert |

Starke Werte-Attacken wie Schwerttanz, Agilität, Ränkeschmied, Drachentanz, Gedankengut oder Charme bleiben, wie sie sind. Sie ändern Werte um zwei Stufen oder mehrere Werte auf einmal und sind schon sinnvoll.

### Paket 4: 16 neue Attacken, 100 TMs, Frostbeulen

Die Listen mit allen neuen Attacken, TMs, Fähigkeiten, Typen, Basiswerten und Entwicklungen stehen in [Balance, Paket 4](docs/tourmaline/Balance_Paket_4.md).

- **Frostbeulen** ersetzen das Einfrieren (`B_USE_FROSTBITE` in `include/config/battle.h`): halbierter Spezial-Angriff und Schaden jede Runde. **Frostlicht** löst sie gezielt aus.
- Rund 90 **unsinnige Attacken** lernt niemand mehr, und Metronom wählt sie nicht.
- **TM01 bis TM100** stehen in `include/constants/tms_hms.h`. Welche TM wo verkauft wird, steht in `dev_scripts/tourmaline/island/tm_shops.py`. In alten Spielständen bleibt die Nummer im Beutel, die TM lehrt aber die neue Attacke.
- Gemacht hat das alles `dev_scripts/tourmaline/rebalance4.py` (einmalig) mit den Tabellen in `rebalance4_data.py`. Wer danach einzelne Werte ändern will, ändert sie direkt in `src/data/`.

### Die Animationen und Kampf-Töne

Alle normalen Attacken haben eine neue Animation im selben Stil, bis auf eine Handvoll mit besonderer Technik (Wandler, Delegator, Tera-Ausbruch, Z- und Dynamax-Attacken). Diese behalten ihren Ablauf, zeigen beim Treffer aber ebenfalls den neuen Einschlag und den Ton ihres Typs.

| Ich möchte … | Datei |
|---|---|
| eine alte Attacke anders aussehen lassen | `dev_scripts/tourmaline/moves_fx/classic1.txt` bis `classic4.txt` |
| eine eigene Attacke von Turmalin ändern | `dev_scripts/tourmaline/moves_fx/choreo.py` |
| ein neues Bild malen | `dev_scripts/tourmaline/moves_fx/art.py` |
| die Töne der Attacken ändern | `dev_scripts/tourmaline/music/battle_sounds.py` |
| die Töne für Bälle, Trainer-Einzug, EP und Ohnmacht ändern | `dev_scripts/tourmaline/music/world_sounds.py` |

In den `classic`-Dateien ist jede Attacke **eine Zeile**: Name, Farbe, dann die Schritte der Reihe nach.

```
FIRE_PUNCH FIRE: glow FIRE 24; up flames 5 A; go 50 30; punch FIRE 120 1 flames 10; tower 60; w 18
```

Das heißt: Der Angreifer glüht, Flammen steigen auf, er stürmt los, eine Feuerfaust trifft, eine Feuersäule schießt hoch, kurze Pause. `A` ist der Angreifer, `T` das Ziel, `w` eine Pause. Alle Wörter stehen mit ihren Werten in `ops.py`.

Nach jeder Änderung:

```bash
python3 dev_scripts/tourmaline/moves_fx/make_moves_fx.py
```

Bei einer neuen Attacke kommt `--moves` dazu, bei einem neuen Bild `--setup`. Danach `make`. Ob eine Animation hängen bleibt, prüft `dev_scripts/tourmaline/anims.py` für alle Attacken auf einmal (`double` für Doppelkämpfe, `turn2` für die zweite Runde).

### Für Entwickler

Alle Attacken stehen in `src/data/moves_info.h`: Stärke, Genauigkeit, AP und Effekte lassen sich dort direkt ändern. Danach `make`.

## 12. Die Trainer

Alle Trainer haben Teams, die zu ihrer Klasse und zum Ort passen. Jedes Pokémon hat vier Attacken (wenn es so viele lernen kann), volle DVs und eine passende Fähigkeit.

| Modus | Normale Trainer | Bosse (Leiter, Rivalen, Top Vier, Team-Vorstände …) |
|---|---|---|
| Normal | 2 bis 3 Pokémon, jede Attacke und Fähigkeit von Hand gewählt | 4 Pokémon vor Arena 1, 5 danach, 6 ab Arenaleiter 2, alle Attacken von Hand, ein bis zwei Items |
| Hard | eigenes Team: ein Pokémon und ein Level mehr, halbe EVs, das letzte trägt ein Item | immer 6 Pokémon, volle EVs und DVs, Items, ab Arena 3 ein Mega-Pokémon |
| Extreme | eigenes Team: 4 bis 5 Pokémon, zwei Level mehr, volle EVs, alle mit Item | wie Hard mit noch besseren Pokémon und Attacken, schon ab Arenaleiterin 1 ein Mega-Pokémon |

Der erste Kampf im LABOR bleibt in jedem Modus klein.

**Die Signature-Pokémon.** Das letzte Pokémon eines Bosses ist seine Signature. Es kommt immer zuletzt, geht mit Werte-Boosts in den Kampf und ist das Pokémon, das sich mega-entwickelt:

| Boss | Signature | In Extreme |
|---|---|---|
| Silvan, Hainwächter | Mogelbaum | Mogelbaum (vor Arena 1 gibt es keine Mega-Entwicklung) |
| Corvin in Mooshain | sein Starter | sein Starter (vor Arena 1) |
| Serica, 1. Arenaleiterin | Vivillon | **Mega-Vivillon** |
| Linnea am Leuchtturm | Schlapor | **Mega-Schlapor** |
| Solara | Sonnfel | **Mega-Sonnfel** |
| Helio | Raichu | **Mega-Raichu X** |
| Corvin am Südstrand | Lucario | **Mega-Lucario** |

Hard hat erst ab Arena 3 Mega-Entwicklungen, auf der Insel also noch keine.

### Für Entwickler: Was in der Trainer-Datei geht

Die Teams stehen in `src/data/trainers_tourmaline.party`, in der Reihenfolge der Geschichte. Oben in der Datei steht ein Inhaltsverzeichnis, vor jedem Trainer ein Satz, wer das ist. `src/data/trainers.party` enthält nur noch den leeren Trainer 0, den das Spiel braucht. Neben den bekannten Feldern gibt es:

**Beim Trainer** (oben, bei `Name`, `Class` …)

| Feld | Bedeutung |
|---|---|
| `Environment: Beach` | Kampfhintergrund. `Battle BG:` geht auch. Alle Namen: `BATTLE_ENVIRONMENT_…` in `include/constants/battle.h` |
| `Money: 5000` | Preisgeld |
| `Level Scaling: No` | Die Level bleiben genau so, wie sie in der Datei stehen |
| `Text Start: English \| Deutsch` | Was der Trainer zu Beginn sagt. `\n` ist eine neue Zeile |
| `Start Effects: Rain Always / Stealth Rock` | Was vom ersten Zug an gilt (siehe Effekte) |
| `Start Text: English \| Deutsch` | Der Satz dazu |
| `Reward: Rare Candy x3 / Nugget` | Items nach dem Sieg, höchstens 6 verschiedene. Ist der Beutel voll, landen sie im PC |
| `Exp: 150%` | Erfahrung, 1 bis 1000 Prozent |
| `Match Level: +2` | Sein stärkstes Pokémon ist 2 Level über deinem stärksten, die anderen behalten ihren Abstand (-50 bis +50). Er wird nie schwächer, als er in der Datei steht |
| `Heal Before: Yes` / `Heal After: Yes` | Dein Team wird vor oder nach dem Kampf geheilt |
| `Lead: Best` | Wer beginnt: `First` (normal), `Random` (Zufall) oder `Best` (passt am besten gegen dein erstes Pokémon). Das letzte Pokémon beginnt nie |
| `Badge Level: +2` | Alle Pokémon sind für jeden deiner Orden 2 Level höher (-10 bis 20) |
| `Team Boosts: +1 Spe` | Werte-Boosts für jedes Pokémon des Teams beim Einwechseln |
| `Every Turns: 3` | Alle 3 Runden passiert, was in den Feldern `Every …` steht (siehe Ereignisse) |
| `Final Text`, `Final Boosts` … | Was passiert, wenn sein letztes Pokémon kommt (siehe Ereignisse) |
| `Victory Music: Gym` | Musik nach dem Sieg, auch als `MUS_…` |
| `Win Flag: FLAG_…` | Wird gesetzt, sobald du gewonnen hast, für Skripte und Szenen |

Weitere Texte: `Text First Critical Hit`, `Text First Super Effective Hit`, `Text First Knock Out`, `Text Takes Critical Hit`, `Text Takes Super Effective Hit`, `Text First Loss`, `Text Last Pokemon`, `Text Last Half HP`, `Text Last Low HP`, `Text Mega`, `Text Z Move`, `Text Dynamax`, `Text Tera`, `Text Player Last Pokemon`, `Text Player Last Low HP`.

**Beim Pokémon** (bei `Ability`, `Level` …)

| Feld | Bedeutung |
|---|---|
| `Pre Status: Burn` | Kommt schon mit diesem Status in den Kampf: `Poison`, `Toxic`, `Burn`, `Paralysis`, `Sleep`, `Freeze`, `Frostbite`, `Daze`. Ein Toxik-Orb ist so nicht mehr nötig |
| `Pre HP: 50` | Beginnt mit so viel Prozent KP |
| `Stat Boosts: +1 Atk / +2 Spe` | Werte-Boosts beim Einwechseln: `Atk`, `Def`, `SpA`, `SpD`, `Spe`, `Acc`, `Eva` oder `All`, von -6 bis +6 |
| `Boost Once: Yes` | Nur beim ersten Einwechseln |
| `Boost Text: English \| Deutsch` | Eigener Text statt „… strotzt vor Kraft!“ |
| `Types: Water / Dragon` | Eigene Typen |
| `Max HP: 200%` | Mehr oder weniger KP, 10 bis 1000 Prozent |
| `Entry Effects: Reflect / Sun` | Was passiert, wenn es in den Kampf kommt (siehe Effekte). Dazu `Entry Text` und `Entry Once: Yes` |
| `Last Stand: Yes` | Übersteht einmal einen Treffer, der es besiegen würde, mit 1 KP. Dazu `Last Stand Text` |
| `Phase HP: 50%` | Ab hier beginnt eine neue Phase, bis zu vier mit sinkenden Zahlen. Danach folgen ihre Felder: `Phase Text`, `Phase Effects`, `Phase Boosts`, `Phase Ability`, `Phase Moves` (ersetzen die ersten Plätze, die übrigen Attacken bleiben), `Phase Music`. Fertige Beispiele: SERICA, SOLARA, HELIO, SILVAN und die Rivalen |
| `Every Turns: 2` | Alle 2 Runden passiert, was in den Feldern `Every …` steht, solange dieses Pokémon kämpft |
| `Legacy Boosts`, `Legacy Text` … | Sein Vermächtnis: Das passiert mit dem Pokémon, das nach ihm kommt, wenn es besiegt ist |
| `Damage Cap: 40%` | Kein Treffer nimmt ihm mehr als 40 % seiner höchsten KP |
| `Immune: Status / Stat Drops` | Keine Statusprobleme, keine gesenkten Werte |
| `Random Item: Leftovers / Life Orb` | Bis zu 8 Items, eins davon trägt es, bei jedem Kampf neu gelost |
| `More Moves: Surf / Ice Beam` | Bis zu 8 weitere Attacken. Die erste bleibt, die anderen drei werden aus allen gelost |
| `Evolve: No` | Entwickelt sich nicht, auch wenn Hard und Extreme sein Level heben |

**Ereignisse.** Hinter `Start`, `Every` und `Final` (beim Trainer) und `Entry`, `Every`, `Legacy` und `Phase` (beim Pokémon) passen immer dieselben Felder: `Text`, `Effects`, `Boosts`, `Ability`, `Moves` und `Music`. Beispiel: `Every Turns: 3`, `Every Text: Feel the storm! | Spür den Sturm!`, `Every Effects: Rain`.

**Effekte** (höchstens 8 je Feld, getrennt mit ` / `). Eine Zahl dahinter sind die Runden, `Always` heißt: bis etwas anderes sie ablöst. Ohne Angabe sind es 5 Runden, bei `Tailwind` 4.

| Art | Namen |
|---|---|
| Wetter | `Rain`, `Sun`, `Sandstorm`, `Hail`, `Snow`, `Fog`, `Thunderstorm`, `Aurora`, `Eclipse` |
| Felder | `Grassy Terrain`, `Misty Terrain`, `Electric Terrain`, `Psychic Terrain`, `Toxic Terrain`, `Magma Terrain` |
| Räume | `Trick Room`, `Wonder Room`, `Magic Room` |
| Eigene Seite | `Reflect`, `Light Screen`, `Aurora Veil`, `Tailwind`, `Safeguard`, `Mist` |
| Seite des Spielers | `Stealth Rock`, `Spikes 1` bis `3`, `Toxic Spikes 1` bis `2`, `Sticky Web` |
| Einmalig | `Heal 25` (Prozent), `Heal Team 50` (die Bank), `Cure`, `Haze`, `Clear Hazards`, `Focus Energy`, `Aqua Ring` |

```
Swellow @ Choice Scarf
Ability: Guts
Level: 40
Pre Status: Burn
Stat Boosts: +1 Spe
- Facade
- Brave Bird
```

Ein Boss mit Phasen, einem letzten Aufbäumen und Belohnung:

```
=== TRAINER_MEIN_BOSS ===
Name: MARIN
Class: Swimmer M
Pic: Swimmer M
AI: Smart Trainer / Ace Pokemon
Match Level: +1
Start Effects: Rain Always / Stealth Rock
Start Text: The storm is mine! | Der Sturm gehört mir!
Reward: Rare Candy x3 / Mystic Water
Heal After: Yes

Kingdra @ Kingdranite
Ability: Swift Swim
Level: 40
Max HP: 150%
Last Stand: Yes
Phase HP: 50%
Phase Text: Now it gets serious! | Jetzt wird es ernst!
Phase Effects: Tailwind / Heal 20
Phase Boosts: +1 SpA
- Hydro Pump
- Dragon Pulse
```

Tippfehler meldet `make` mit der Zeile. Der Code dazu: `tools/trainerproc/main.c` und `src/tourmaline/trainer_extras.c`.

**Achtung:** Erzeugt wird die Datei von `dev_scripts/tourmaline/trainers/make_trainers.py --force`. Das Skript **überschreibt** sie, auch Änderungen von Hand. Wer welche Pokémon hat, steht in `own.py`: jeder Trainer in einer Zeile, das letzte Pokémon ist die Signature, mit `HERACROSS@HERACRONITE` entwickelt es sich mega. Attacken, Fähigkeiten, EVs und Items sucht das Skript aus; einzelne kann man unter `MOVES` festlegen, Phasen und alle anderen Besonderheiten unter `BATTLE`. `check_trainers.py` prüft, ob alles erlaubt ist.

## 13. Die Geschichte der Insel

(Achtung, ab hier wird alles verraten.) Alles beginnt **nach der 1. Arena**: LINNEA wartet draußen vor der Tür.

### Der Leuchtturm

| Etage | Was dort passiert |
|---|---|
| Vor der Tür | Der Wärter OLE ist nicht da. LINNEA will sofort kämpfen, danach springt das Schloss auf |
| Erdgeschoss | VOLBEATS Tee heilt das Team. Der Keller ist abgesperrt. LINNEA gibt Tipps zu jedem Rätsel |
| 1. Maschinen | Erst die PUMPE, dann der KESSEL, dann der GENERATOR |
| 2. Öl | Auf dem ausgelaufenen Öl von Fass zu Fass rutschen |
| 3. Wohnung | Vier Flaggen in der Reihenfolge aus OLES Logbuch hissen: Blau, Gelb, Rot, Weiß. OLES Bett heilt, im Hut steckt ein NEBULAK |
| 4. Spiegel | Den Lichtstrahl über die Spiegel auf den Rollladen lenken |
| 5. Signale | Die Lampen in derselben Reihenfolge drücken wie das Schiff, drei Runden (jedes Mal zufällig) |
| 6. Dach | SOLARA und HELIO von Team Licht. Dazwischen heilt LINNEA das Team |
| Keller | Danach offen: OLE ist frei, und hinter den Kisten liegt der **Starmienit** |

### Danach

1. **LABOR:** Team Licht hat die alte Seekarte mit den 18 Zeichen gestohlen.
2. **Strand im Westen:** CORVIN hat die Diebe gestellt. Einen davon besiegst du.
3. **LABOR:** Die Karte ist zurück. PROF. ZEDER schickt euch aufs Festland.
4. **Lagerfeuer am Südstrand:** Abschiedsfest, der gemeinsame Traum, Kampf gegen NYX von Team Eternity, CORONOSPA.
5. **Steg am Südstrand:** Abschied von MAMA und PAPA, danach der Kampf gegen CORVIN.
6. **Überfahrt:** Das Boot fährt auf der Karte nach unten rechts. Ab dann geht es jederzeit hin und zurück.

**Für Entwickler:** Den Stand merkt sich `VAR_CORALIA_TOWER` (0 bis 16, erklärt in `lighthouse.py` und `finale.py`). Geschichte und Texte stehen in `dev_scripts/tourmaline/island/lighthouse.py` und `finale.py`, die Räume malt `lighthouse_rooms.py`, Spiegel und Signale rechnet `src/tourmaline/lighthouse.c`. Die Musik kommt aus `dev_scripts/tourmaline/music/place_themes.py`.

Davor kommt **Ein Boot für drei** aus `voyage.py`: `VAR_CORALIA_BOAT` zählt (0 Matrose, 1 drei Teile suchen, 2/3/4 fertig mit Blume, Stern oder Leuchtturm auf dem Segel), die Teile merken sich `FLAG_BOAT_SAIL`, `FLAG_BOAT_ANCHOR` und `FLAG_BOAT_COMPASS`. Die Geschichte am **PALMERA-STRAND** steht in `tide.py` und zählt mit `VAR_PALMERA_STORY` (0 Ankunft, 1 TEAM LICHT bedrängt KAIA, 2 KAIA wartet am Feuer, 3 Nacht, 4 Meer ruhig). Ihre beiden Bosse sind `anchor.h` und `tide.h` in `src/data/tourmaline/totems/`.

Der letzte Abend steht in `stories.py` und zählt mit `VAR_CORALIA_NIGHT` (0 Fest, 1 Traum, 2 aufgewacht, 3 am Steg, 4 CORVIN besiegt). Er spielt auf einer eigenen Karte, `CoraliaIsle_NightBeach`: dieselbe Landschaft wie der Südstrand, aber dort ist immer Nacht (`Tourmaline_IsAlwaysNight`). In `stories.py` stehen auch das LOGBUCH, ENECO, das KRABBY-RENNEN und RABAN.

**Die sieben Nebenquests** stehen mit allen Schritten und Belohnungen im [Story-Guide](STORY_GUIDE.md). Ihre Skripte sind in `quests.py` und `stories.py`, der Eintrag im Aufgabenbuch in `src/tourmaline/quest_log.c` (siehe Abschnitt 6).

**Achtung bei Skripten:** Nach `fadeoutbgm` nie direkt `warp`, sonst bleibt das Bild schwarz. Der Warp blendet die Musik selbst aus.

## 14. Das Festland: Palmera

- **Palmera-Strand:** fünf Trainer, sichtbare wilde Pokémon, drei Items.
- **Palmera:** neun Häuser, POKéMON-CENTER, MARKT, TRAINERSCHULE und die 2. Arena. In drei Häusern gibt es Geschenke.
- **Noch gesperrt:** die Arena, die TRAINERSCHULE und die Ausgänge nach Süden und Osten. Dort geht es später weiter.
- **Karte:** ETERNIA hat eine eigene Weltkarte, mit der Insel klein oben links. Fliegen geht zwischen der INSEL CORALIA, MOOSHAIN und PALMERA.

**Für Entwickler**

| Datei in `dev_scripts/tourmaline/island/` | Inhalt |
|---|---|
| `mainland_world.py` | Strand und Dorf als Karte |
| `mainland.py` | Leute, Texte, Trainer, Items |
| `wild.py` | **alle** wilden Pokémon der Insel und des Festlands, für Tag und Nacht getrennt. Zeile ändern, dann `make_maps.py` oder nur `python3 dev_scripts/tourmaline/island/wild.py` starten. Die Datei `src/data/wild_encounters.json` nie von Hand ändern |
| `palm_art.py`, `palm_rooms.py` | Hütten außen und innen |
| `make_region_map.py` | die Weltkarte |

Nach einer Änderung:

```
python3 dev_scripts/tourmaline/island/make_maps.py
python3 dev_scripts/tourmaline/make_german_dialogue.py
make
```

Die Überfahrt steht in `src/tourmaline/crossing.c`. Die Sperren sind Skripte in `mainland.py` (`Gate`, `School`, `South`, `East`).

## 15. Nur noch ETERNIA

Die Karten, Trainer, Dialoge und wilden Pokémon von Hoenn, Kanto und den Sevii Eilanden sind aus dem Projekt entfernt. Übrig sind die 47 Karten von ETERNIA und die 5 Räume für Tausch und Linkkampf.

- **Neue Karten** gehören in `data/maps/map_groups.json` in die Gruppe `gMapGroup_Eternia`. Immer **hinten anhängen**, sonst passen alte Spielstände nicht mehr.
- **Alte Spielstände** aus ETERNIA laufen weiter: Beim ersten Laden rechnet `ConvertOldGame` in `src/tourmaline_island.c` die Karten-Nummern um. Wer an einem gelöschten Ort gespeichert hat, wacht vor dem eigenen Haus auf.
- **Nummern** gelöschter Karten, Trainer und Flags bleiben belegt (`MAP_…`, `TRAINER_…`, `FLAG_…`). So verschiebt sich im Spielstand nichts.
- **Technik ohne Ort** (Kampfzone, Wettbewerbe, Spielhalle, Minispiele …) kommt nicht mehr in die ROM, siehe Abschnitt 16.
- **Alte Skripte** (Pension, Top Vier, Ruhmeshalle, Attacken-Lehrer …) liegen in der Git-Historie im Commit `8bd84ef3`, falls ETERNIA sie später braucht.

## 16. Was in der ROM steckt

**Alle Pokémon sind im Spiel**, auch alle Formen, Megas und Regionalformen. Die ROM ist dadurch rund 27 MB groß (höchstens 32 MB). Anderes, was ETERNIA nicht braucht, liegt im Projekt und wird nur nicht eingebaut:

| Ich möchte … | Das ist zu tun |
|---|---|
| eine **Pokémon-Familie** abschalten (spart Platz) | In `include/config/species_enabled.h` bei ihr `TRUE` durch `FALSE` ersetzen, danach `python3 dev_scripts/tourmaline/pokemon_check.py`: `FEHLT` heißt, dass sie im Spiel doch gebraucht wird |
| ein **Lied** benutzen, das nicht dabei ist | In `sound/song_table.inc` steht es als `not used: NAME`; wie es zurückkommt, steht oben in der Datei. Fehlt danach ein `voicegroup_…`, in `sound/voice_groups.inc` das `@ not used:` vor seiner Zeile entfernen |
| in einem Skript ein **`special`** benutzen, das fehlt | Die Zeile `def_special Name` in `data/specials.inc` wieder eintragen |
| einen **Ruf** ändern | Regionalformen und die Formen von ETERNIA haben die Stimme des Originals (`.cryId` in den Pokémon-Daten). Die Stimmen der ganz neuen Pokémon stehen in `dev_scripts/tourmaline/new_mons/cries_voices.py`: Tabelle `VOICES` ändern, das Programm starten, `make` |
| eigene **Rufe für Mega-Entwicklungen** | In `include/config/pokemon.h` `P_MODIFIED_MEGA_CRIES` auf `TRUE` (kostet viel Platz). Ohne sie klingt der normale Ruf |

- **Unbenutzter Code** fällt beim Bauen von selbst weg. Wird eine Funktion oder Tabelle wieder benutzt, ist sie auch wieder dabei.
- **Aus den Skripten entfernt** sind die Befehle für Wettbewerbe und Spielautomaten, Dialoge der Kampfzone, der Geheimbasen und der alten Leute aus Malvenfroh sowie die Anrufe der Hoenn-Trainer. Sie liegen in der Git-Historie im Commit `3f52d2df`.
- **Die Datei** wird nicht mehr mit leeren Bytes auf 32 MB aufgefüllt.
- **Blenden:** Wie schnell der Bildschirm schwarz oder weiß wird, steht in `src/palette.c` bei `IsWholeScreenFade`.

## 17. Die Spielregeln

Diese Regeln sind einzelne Schalter. `TRUE` heißt an, `FALSE` aus. Nach einer Änderung `make`.

| Regel | Schalter | Datei in `include/config/` | Jetzt |
|---|---|---|---|
| Jedes Pokémon gehorcht, egal welches Level | `TM_ALWAYS_OBEY` | `battle.h` | `TRUE` |
| Zuneigung wirkt im Kampf (Treffer überstehen, Status abschütteln …) | `B_AFFECTION_MECHANICS` | `battle.h` | `FALSE` |
| Gefangene, geschlüpfte und geschenkte Pokémon haben überall 31 DVs | `TM_PERFECT_IVS` | `pokemon.h` | `TRUE` |
| VM-Attacken lassen sich verlernen | `P_CAN_FORGET_HIDDEN_MOVE` | `pokemon.h` | `TRUE` |
| TMs werden nicht verbraucht | `I_REUSABLE_TMS` | `item.h` | `TRUE` |
| Der EP-Teiler gibt dem ganzen Team Erfahrung und lässt sich im Beutel an- und ausschalten | `I_EXP_SHARE_ITEM` | `item.h` | `GEN_LATEST` |
| Items wie Stromisierer oder Metallmantel entwickeln Pokémon direkt aus dem Beutel | `I_USE_EVO_HELD_ITEMS_FROM_BAG` | `item.h` | `TRUE` |
| Lässt ein Schutz nach, fragt das Spiel, ob du das zuletzt benutzte Item noch einmal einsetzt | `VAR_LAST_REPEL_LURE_USED` | `item.h` | `VAR_LAST_REPEL` |
| Die L-Taste zeigt im Kampf alle aktiven Effekte | `B_INFO_ENABLED` | `battle_info.h` | `TRUE` |
| Dabei sieht man auch Fähigkeit und Item des Gegners | `B_INFO_OPPOSING_INFORMATION` | `battle_info.h` | `FALSE` |
| Die B-Taste springt in wilden Kämpfen auf FLUCHT | `B_QUICK_MOVE_CURSOR_TO_RUN` | `battle.h` | `TRUE` |
| Attacken mit wechselndem Typ zeigen ihren jetzigen Typ | `P_SHOW_DYNAMIC_TYPES` | `pokemon.h` | `TRUE` |
| Gefundene Items zeigen Bild und Beschreibung | `OW_SHOW_ITEM_DESCRIPTIONS` | `overworld.h` | `OW_ITEM_DESCRIPTIONS_ALWAYS` |
| Der Ortsname erscheint nur, wenn sich der Ort ändert | `OW_HIDE_REPEAT_MAP_POPUP` | `overworld.h` | `TRUE` |
| Formeo und Kinoso ändern auch auf der Karte ihre Form mit dem Wetter | `OW_FOLLOWERS_WEATHER_FORMS` | `overworld.h` | `TRUE` |
| Trainer, die dich ansprechen, haben ein Namensschild | `OW_NAME_BOX_NPC_TRAINER` | `name_box.h` | `TRUE` |
| Beim Angeln helfen Freundschaft, Tageszeit und enge Stellen, und Fang-Ketten bringen öfter schillernde Pokémon | `I_FISHING_FOLLOWER_BOOST`, `…TIME_OF_DAY_BOOST`, `…PROXIMITY`, `…CHAIN` | `fishing.h` | `TRUE` |
| Schillernde Pokémon auf der Karte funkeln und verschwinden nicht so leicht | `WE_OWE_SHINY_SPARKLE`, `WE_OWE_PREVENT_SHINY_DESPAWN` | `wild_encounter.h` | `TRUE` |
| Das letzte Pokémon eines Trainers opfert sich nicht unnötig | `LAST_MON_PREFERS_NOT_SACRIFICE` | `ai.h` | `TRUE` |

**Nicht ändern:** die Schalter in `save.h` und `OW_ITEM_DESCRIPTIONS_FIRST_TIME`. Sie verschieben den Spielstand, und alte Spielstände gehen dann kaputt.

Die Texte der L-Taste (deutsch und englisch nebeneinander) stehen in `src/battle_info.c`, die Farben in `graphics/battle_interface/battle_status_menu.pal`.

Wesen, Attacken, Fähigkeit, FP und DV ändert der Spieler im Bericht (`src/tourmaline/report.c`).
