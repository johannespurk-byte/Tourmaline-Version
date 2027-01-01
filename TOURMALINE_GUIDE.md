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

1. Öffne im laufenden Spiel mit **START** das Menü. Dort steht der Eintrag **GEHEIMCODES** (englisch: SECRET CODES). Im Hauptmenü gibt es ihn nicht mehr.
2. Wähle GEHEIMCODES. Es öffnet sich die Tastatur mit der Überschrift „Code eingeben:“.
3. Tippe den Code ein. Groß- und Kleinschreibung spielen keine Rolle: `tourmaline`, `TOURMALINE` und `Tourmaline` sind derselbe Code.
4. Drücke **START**, um zu **OK** zu springen, und bestätige mit **A**.

### Was passiert dann?

- **Code angenommen!** Die Belohnungen kommen sofort an: Items in den Beutel, Geld aufs Konto, Pokémon ins Team (oder in den PC, wenn das Team voll ist). Danach wird das Spiel **automatisch gespeichert**.
- **Dieser Code ist leider ungültig.** Den Code gibt es nicht. Prüfe die Schreibweise.
- **Diesen Code hast du schon eingelöst.** Die meisten Codes gelten nur einmal pro Spielstand.
- **Für die Belohnungen ist kein Platz.** Der Beutel oder der PC ist voll. Mach Platz und versuch es noch einmal. Der Code bleibt so lange gültig.

### Die Codes im Spiel

| Code | Belohnung |
|---|---|
| `TOURMALINE` | 5 Sonderbonbons und 1 Meisterball |
| `WILLKOMMEN` | 10 Pokébälle, 5 Tränke und 3000 ¥ |
| `DARTIRI` | ein schillerndes Dartiri (Fletchling) auf Level 5 |
| `INFINITYUP` | die sechs Infinity-Vitamine (siehe unten) |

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
| `.rewards` | Bis zu **8** Belohnungen (siehe unten). |
| `.messageDE` / `.message` | Freiwilliger Text nach den Belohnungen, deutsch und englisch. `\n` bricht die Zeile um. |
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

- Platz ist für **1024 Codes**. Mehr gehen, wenn man `TOURMALINE_MAX_SECRET_CODES` in `include/global.h` erhöht (das kostet Platz im Spielstand).
- Ob ein Code eingelöst ist, merkt sich der Spielstand unter der **Nummer des Codes in der Liste**. Deshalb gilt:
  - neue Codes immer **hinten** anhängen,
  - keine alten Codes löschen oder umsortieren.

  Sonst gelten bei alten Spielständen die falschen Codes als eingelöst. Um einen Code abzuschalten, setzt man `.code` auf etwas, das niemand eintippt.

## 3. Raids – für Spieler

Ein Raid ist ein Kampf gegen einen einzelnen, besonders starken **Raid-Boss**, ähnlich den Mega-Kämpfen aus Pokémon-Legenden: Z-A.

### So läuft ein Raid ab

- Ein Raid wartet an einem festen **Ort auf der Karte**. Wo sie in ETERNIA stehen, zeigt die Tabelle „Wo die Raids und Totems stehen“ weiter unten.
- Der Kampf findet in der **Raid-Höhle** statt, einem eigenen Hintergrund mit rosa Lichtsäulen, mit eigener Raid-Musik.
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
- Jeder Phasenwechsel hat eine eigene Animation: Der Bildschirm wird dunkel, der Boden bebt, eine rosa Aura und Funken sammeln sich um den Boss, dann folgen ein Lichtblitz und Lichtsäulen. Eine neue Barriere leuchtet auf, eine zerbrechende Barriere zersplittert, und wenn die Aura dein Pokémon trifft, flackert es rosa. Bekommt der Boss eine neue Fähigkeit, erscheint ihr Name in einem Fenster.
- Ein Boss kann bis zu **8 Phasenwechsel** haben. Erst in der letzten Phase kann er wirklich besiegt werden.
- **Fangbare Bosse:** Bei manchen Raids fällt der Boss nach der letzten Phase nicht einfach um. Stattdessen fragt das Spiel „Fangen / Nicht fangen“, und du darfst **einen** Ball werfen. Je nach Raid fängt der Ball sicher oder mit der normalen Fangchance. Das gefangene Pokémon hat wieder seine normalen Werte, ohne die Raid-KP. Die Belohnungen bekommst du trotzdem.
- Manche Raids erlauben Items aus dem Beutel, andere nicht. Pokébälle gehen nur bei fangbaren Bossen, und erst nach der letzten Phase.
- Für den **ersten Sieg** gibt es Belohnungen. Manche Raids lassen sich danach wiederholen, dann aber ohne Belohnung.
- Verlierst du, wirst du wie nach jeder Niederlage ins Pokémon-Center bzw. nach Hause gebracht.

### Der Bildschirm vor dem Raid

Er zeigt den Boss (bis zum ersten Sieg nur als Schatten), Sterne, Typ, Level, Schwächen, Regeln, Beute und deinen Rekord. Dort wählst du:

| Wahl | Bedeutung |
|---|---|
| Stufe | **Normal**, **Schwer** (3 Level, 30 % KP und 1 Beutewurf mehr) oder **Extrem** (6 Level, 60 % KP und 2 Beutewürfe mehr). Ein Sieg öffnet die nächste Stufe. Manche Beute gibt es nur auf hohen Stufen |
| Helfer | PROF. ZEDER, CORVIN, SERICA oder LINNEA, sobald du sie kennst. Sie greifen alle paar Züge ein. Ohne Helfer gibt es 1 Beutewurf mehr |
| Zuerst | welches Pokémon den Kampf beginnt |

Für Entwickler: `.stars`, `.noHelpers`, `.noTiers` und bei der Beute `.minTier` in der Datei des Raids (siehe `src/data/tourmaline/raids/VORLAGE.txt`), neue Helfer in `src/tourmaline/raid_helpers.c`.

### Wo die Raids und Totems stehen

| Boss | Ort | Orden | Besonderheit |
|---|---|---|---|
| Mega-Ohrdoch | INSEL CORALIA, Wiese im Südwesten | 0 | sobald du deinen Starter hast; zum Üben |
| Königin Honweisel | INSELPFAD, Blumenlichtung im Nordwesten | 1 | |
| Totem-Tropius | BLÜTENWALD, Dickicht im Südwesten | 1 | vorher unsichtbar |
| Totem-Gengar | BLÜTENWALD, neben dem Altar | 1 | nur abends und nachts, vorher unsichtbar |
| Gigadynamax-Relaxo | PALMERA, Wiese im Süden | 2 | |
| Tera-Lapras | PALMERA-STRAND, Bucht im Südosten | 2 | |
| Totem-Ampharos | LEUCHTTURMWEG, hinter dem Leuchtturm | 2 | |
| Totem-Seedraking | INSELPFAD, Ufer des großen Sees | 3 | |
| Mega-Absol | LEUCHTTURMWEG, MOOSHAIN oder PALMERA | 4 | jeden Tag an einem der drei Orte |
| Dynamax-Glurak | PALMERA-STRAND, am Lagerfeuer | 4 | |
| Totem-Camerupt | STRAND CORALIA, heißer Sand im Nordwesten, neben dem Boot | 4 | |
| Tera-Dragoran | STRAND CORALIA, Landspitze im Südwesten | 5 | |
| Mega-Fenrigore | INSELPFAD, Waldrand im Südwesten | 5 | nur abends und nachts |
| Totem-Frosdedje | INSELPFAD, neben dem Wasserfall | 5 | |
| Proto-Groudon | LEUCHTTURMWEG, Strand im Süden | 6 | |
| Proto-Kyogre | PALMERA-STRAND, Nordufer | 6 | |
| Mega-Crescendrake | MOOSHAIN, Lichtung im Süden | 6 | |
| Mega-Mewtu | INSELPFAD, am See über dem Wasserfall | 8 | nur mit SURFER und KASKADE |

Bosse, für die dir noch Orden fehlen, siehst du schon, sie weisen dich aber ab. Raids kommen nach einem Sieg wieder, Totems besiegst du nur einmal. Zum Verschieben genügt die Zeile `.places` in der Datei des Bosses, danach `python3 dev_scripts/tourmaline/orte.py` zum Prüfen.

### Der Mega-Audino-Trainingsraid

| | |
|---|---|
| Boss | Audino, Level 2, trägt den Mega-Stein Audinite |
| Phasen | 2 Lebensbalken. Beim Phasenwechsel: Mega-Entwicklung, 50 % KP zurück, Sp.-Angriff +1, lernt Säuselstimme |
| Items | erlaubt |
| Belohnung | 2 Sonderbonbons, 3 Supertränke, 1000 ¥ |
| Wiederholbar | ja |

## 4. Raids – einen neuen Raid anlegen

Ein Raid besteht aus drei Teilen: einer Nummer, dem Eintrag mit Boss und Phasen und einer Person auf einer Karte, die ihn anbietet.

### Schritt 1: Nummer vergeben

In **`include/constants/tourmaline_raids.h`** eine neue Nummer anlegen und `RAID_COUNT` um eins erhöhen:

```c
#define RAID_TRAINING_AUDINO  0
#define RAID_MEGA_ABSOL       1
#define RAID_MEGA_GARDEVOIR   2   // neu
#define RAID_COUNT            3   // war 2
```

### Schritt 2: Boss und Phasen eintragen

In **`src/data/tourmaline_raids.h`** einen Eintrag anhängen. Dort steht bereits `RAID_MEGA_ABSOL` als vollständige Vorlage mit Auftakt und vier Phasenwechseln, die fast alle Einstellungen benutzt.

```c
[RAID_MEGA_GARDEVOIR] =
{
    .name = COMPOUND_STRING("Mega Gardevoir Raid"),
    .nameDE = COMPOUND_STRING("Mega-Guardevoir-Raid"),
    .species = SPECIES_GARDEVOIR,
    .level = 35,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_GARDEVOIRITE,
    .ivs = { 31, 31, 31, 31, 31, 31 },
    .evs = { 252, 0, 0, 252, 252, 0 },
    .moves = { MOVE_MOONBLAST, MOVE_PSYCHIC, MOVE_CALM_MIND, MOVE_THUNDERBOLT },
    .hpPercent = 250,                  // 2,5-fache KP
    .hasOpening = TRUE,
    .opening =
    {
        .terrain = RAID_TERRAIN_MISTY,
        .shield = 30,                  // 30 % weniger Schaden
    },
    .numPhases = 2,
    .phases =
    {
        {   // bei 50 % KP
            .hpThreshold = 50,
            .shield = RAID_SHIELD_OFF, // Barriere fällt
            .boosts = { [STAT_SPATK] = 1 },
            .playerStats = { [STAT_SPDEF] = -1 },
        },
        {   // wenn sie besiegt wäre
            .healPercent = 100,
            .megaEvolve = TRUE,
            .cureStatus = TRUE,
            .ability = ABILITY_PIXILATE,
            .weather = RAID_WEATHER_SUN,
            .playerStatus = RAID_STATUS_BURN,
            .moves = { MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_HYPER_VOICE },
        },
    },
    .rewards = { GIFT_ITEM(ITEM_GARDEVOIRITE, 1), GIFT_MONEY(8000) },
},
```

#### Die Felder des Bosses

| Feld | Bedeutung |
|---|---|
| `.name` / `.nameDE` | Name des Raids, englisch und deutsch. Die Raid-Führerin nennt ihn im Angebot. |
| `.species`, `.level` | Pokémon und Level |
| `.nature` | Wesen, z. B. `NATURE_ADAMANT`. Ohne Angabe: Robust (`NATURE_HARDY`). |
| `.heldItem` | Getragenes Item. **Soll der Boss mega-entwickeln, muss es sein Mega-Stein sein.** |
| `.abilityNum` | Fähigkeit 0, 1 oder 2 (2 = versteckte Fähigkeit) |
| `.shiny` | `TRUE` = schillernd |
| `.ivs`, `.evs` | Reihenfolge: KP, Angriff, Verteidigung, Initiative, Sp.-Angriff, Sp.-Verteidigung. IVs bis 31, EVs bis 252 je Wert, **ohne Obergrenze für die Summe**. |
| `.moves` | Vier Attacken. Ohne Angabe lernt der Boss die Attacken seines Levels. |
| `.hpPercent` | KP in Prozent des Normalwerts, z. B. `300` = dreifache KP. Ohne Angabe: normal. |
| `.music` | Eigenes Kampflied, z. B. `MUS_TM_VS_LEGENDARY`. Ohne Angabe: die Raid-Musik. |
| `.allowBag` | `TRUE`: der Spieler darf Items benutzen. Ohne Angabe: kein Beutel. |
| `.hasOpening`, `.opening` | Mit `.hasOpening = TRUE` passiert `.opening` gleich zu Kampfbeginn. `.opening` hat dieselben Felder wie eine Phase. Nur `.hpThreshold` und `.healPercent` gelten dort nicht. |
| `.numPhases` | Wie viele Phasenwechsel (0 bis 8). Der Boss hat `numPhases + 1` Lebensbalken. |
| `.rewards` | Bis zu 8 Belohnungen für den ersten Sieg, genau wie bei den Geheimcodes. |
| `.repeatable` | `TRUE`: der Raid kann nach dem ersten Sieg erneut gekämpft werden (ohne Belohnung). |
| `.catchMode` | Darf der Boss nach der letzten Phase gefangen werden? `RAID_CATCH_NONE` (oder ohne Angabe): nein, er fällt. `RAID_CATCH_GUARANTEED`: ein Ball fängt ihn sicher. `RAID_CATCH_RANDOM`: ein Ball mit normaler Fangchance. Der Mega-Absol-Raid ist als Beispiel auf `RAID_CATCH_GUARANTEED` gestellt. |

#### Die Felder einer Phase

| Feld | Bedeutung |
|---|---|
| `.hpThreshold` | Bei wie viel Prozent KP die Phase beginnt. `0` = erst, wenn der Boss besiegt wäre. Mehrere Phasen der Reihe nach mit **sinkenden** Werten angeben. |
| `.healPercent` | Wie viel Prozent seiner KP der Boss zurückbekommt (100 = alle). |
| `.megaEvolve` | `TRUE`: der Boss mega-entwickelt sich. Im Raid gibt es Mega-Entwicklung **nur** über diese Einstellung. |
| `.cureStatus` | `TRUE`: Zustandsprobleme des Bosses verschwinden. |
| `.clearDrops` | `TRUE`: gesenkte Werte des Bosses gehen auf normal zurück. |
| `.boosts` | Statuswerte des Bosses, die steigen (oder mit negativen Zahlen sinken): `STAT_ATK`, `STAT_DEF`, `STAT_SPEED`, `STAT_SPATK`, `STAT_SPDEF`, `STAT_ACC`, `STAT_EVASION`. |
| `.moves` | Neue Attacken für die vier Plätze. `MOVE_NONE` behält die Attacke auf diesem Platz. |
| `.ability` | Neue Fähigkeit, z. B. `ABILITY_INTIMIDATE`. Ohne Angabe bleibt die alte. |
| `.shield` | Barriere: so viel Prozent weniger Schaden nimmt der Boss ab jetzt (höchstens 90). `RAID_SHIELD_OFF` nimmt die Barriere weg. Ohne Angabe: keine Änderung. |
| `.weather` | `RAID_WEATHER_RAIN`, `_SUN`, `_SANDSTORM`, `_HAIL`, `_SNOW` oder `_FOG`. Hält, bis etwas anderes es ändert. |
| `.terrain` | `RAID_TERRAIN_GRASSY`, `_MISTY`, `_ELECTRIC` oder `_PSYCHIC`. |
| `.playerStatus` | Zustand für das Pokémon des Spielers: `RAID_STATUS_POISON`, `_TOXIC` (schwer vergiftet), `_BURN`, `_PARALYSIS`, `_SLEEP`, `_FREEZE`, `_FROSTBITE`. |
| `.playerStats` | Werte des Spieler-Pokémon, die sich ändern, z. B. `{ [STAT_ATK] = -1 }`. |
| `.clearPlayerBoosts` | `TRUE`: die Steigerungen des Spieler-Pokémon werden gelöscht. |
| `.messageDE` / `.message` | Eigener Text beim Phasenwechsel. `{B_OPPONENT_MON1_NAME}` steht für den Namen des Bosses. Ohne Angabe gibt es einen Standardtext. |

### Schritt 3: Einen Ort geben

In der Datei des Raids (`src/data/tourmaline/raids/…`) steht, wo er wartet:

```
.places = { { MAP_PALMERA_BEACH, 33, 20 } },
```

Die Zahlen sind die Felder x und y auf der Karte. Totems (`src/data/tourmaline/totems/…`) bekommen ihren Ort genauso. Wo die vorhandenen Raids und Totems stehen, zeigt die Tabelle in Abschnitt 3. `python3 dev_scripts/tourmaline/orte.py` prüft alle Plätze und meldet, was noch nirgends steht oder nur über das Wasser zu erreichen ist. Mehr dazu in `src/data/tourmaline/LIESMICH.txt`.

### Grenzen

- Platz ist für **512 Raids** (`TOURMALINE_MAX_RAIDS` in `include/global.h`). Ob ein Raid gewonnen ist, steht im Spielstand unter seiner Nummer. Nummern bestehender Raids deshalb nie ändern.
- Raids sind Einzelkämpfe gegen einen Boss.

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

Beutel, Team-Menü und alle Seiten des Pokémon-Berichts haben jetzt ein **dunkles Design**:

- dunkle Flächen mit hellem Text,
- gedämpfte Farben bei den Team-Feldern,
- violette Kanten im Bericht.

Die Farben werden aus den Original-Grafiken erzeugt. Das Skript dafür ist `dev_scripts/tourmaline/patch_dark_menus.py`.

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

## 8. Die Kampfmusik

Tourmaline hat **16 eigene Kampfthemen**:

| Kampf | Lied | Stil |
|---|---|---|
| Normale Trainer | `MUS_TM_VS_TRAINER` | d-Moll, 152 BPM, Trompete, treibend |
| Ass-Trainer und Veteranen, Heiko | `MUS_TM_VS_ACE` | e-Moll, 162 BPM, Streicher, galoppierender Bass |
| Wilde Pokémon | `MUS_TM_VS_WILD` | a-Moll, 158 BPM, Rechteckwelle und Xylophon |
| Raid-Bosse | `MUS_TM_VS_RAID` | c-Moll, 138 BPM, Chor, Pauken, Röhrenglocken |
| Arenaleiter | `MUS_TM_VS_GYM_LEADER` | g-Moll, 164 BPM, Blechbläser-Fanfare |
| Top 4 | `MUS_TM_VS_ELITE_FOUR` | f-Moll, 150 BPM, Streicher, Klavier, Chor |
| Champion | `MUS_TM_VS_CHAMPION` | D-Dur, 172 BPM, Trompeten und Chor |
| Rivale | `MUS_TM_VS_RIVAL` | h-Moll, 170 BPM, Trompete, galoppierender Bass |
| Legendäre Pokémon | `MUS_TM_VS_LEGENDARY` | 140 BPM, Streicher und Horn, Pauken |
| Mysteriöse Pokémon | `MUS_TM_VS_MYTHICAL` | 152 BPM, Flöte und Pizzicato |
| Endynalos | `MUS_TM_VS_ETERNATUS` | 146 BPM, Horn und Streicher, episch |
| Zacian und Zamazenta | `MUS_TM_VS_HEROES` | 158 BPM, Trompete und Horn |
| Team-Licht-Rüpel | `MUS_TM_VS_LICHT` | 160 BPM, Rechteckwelle, Rock-Schlagzeug |
| Team-Licht-Admins und -Boss | `MUS_TM_VS_LICHT_BOSS` | 144 BPM, Trompete, Horn und Tuba |
| Team-Eternity-Rüpel | `MUS_TM_VS_ETERNITY` | fis-Moll, 166 BPM, Trompete und Streicher |
| Team-Eternity-Admins und -Boss | `MUS_TM_VS_ETERNITY_BOSS` | cis-Moll, 150 BPM, Streicher und Trompete |

Welcher Kampf welches Lied spielt, steht in `GetBattleBGM` in `src/pokemon.c`. Für wilde Pokémon wählt `Tourmaline_GetLegendMusic` das Lied:

- Endynalos bekommt sein eigenes Thema.
- Zacian und Zamazenta bekommen das Helden-Thema.
- Mysteriöse Pokémon bekommen das Mysteriös-Thema.
- Alle anderen Legendären bekommen das Legenden-Thema.

Die Lieder entstehen aus dem Skript `dev_scripts/tourmaline/make_music.py` (Abschnitt `BATTLE_THEMES`). Wer eine Melodie ändern will, ändert dort die Noten und führt das Skript erneut aus:

```
python3 dev_scripts/tourmaline/make_music.py
make
```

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

Statt der wenigen Original-Hintergründe gibt es jetzt **31 neue**, die sich nach Ort, Boden, Wetter und Gegner richten.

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

Groudon, Kyogre und Rayquaza behalten in ihren Story-Kämpfen ihre Original-Hintergründe. Wo nichts davon zutrifft, bleiben die bekannten Hintergründe (Gras, Höhle, Wasser, Gebäude usw.). Die Hintergründe beeinflussen auch Naturkraft, Geheimpower und Tarnung.

### Für Entwickler

- Die Bilder zeichnet `dev_scripts/tourmaline/make_battle_bgs.py`. Jeder Hintergrund ist dort ein Eintrag in `THEMES` bzw. `ARENAS` mit seinen Farben und Ebenen (Himmel-Deko, ferne und nahe Silhouette, Boden, Plattform). Nach einer Änderung:

  ```
  python3 dev_scripts/tourmaline/make_battle_bgs.py .
  make
  ```

- Die Dateien landen in `graphics/battle_environment/tm/<name>/`.
- Welcher **Ort** welchen Hintergrund bekommt, steht in der Liste `sTourmalinePlaceEnvironments` in `src/battle_setup.c`. Eine neue Zeile wie `{MAP_PALMERA_BEACH, BATTLE_ENVIRONMENT_FOREST, FALSE}` genügt. `TRUE` am Ende heißt: auch beim Surfen.
- Ein **einzelner Trainer** bekommt seinen Hintergrund mit einer Zeile in der Trainer-Datei, z. B. `Environment: Beach` (siehe Abschnitt 12). Sie geht allen anderen Regeln vor.
- Die Regeln für **Gegner** (Raids, Teams, Arenen, Legendäre) stehen in `Tourmaline_GetOpponentEnvironment` und `Tourmaline_GetLegendEnvironment` in `src/battle_bg.c`.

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

### Für Entwickler

Alle Änderungen macht `dev_scripts/tourmaline/patch_move_rework.py` in `src/data/moves_info.h`. Mit `attack(...)` wird eine Status-Attacke zu einer schwachen Attacke mit sicherem Effekt, mit `status(...)` bekommt eine Status-Attacke andere Werte, und mit `secondary(...)` ändert sich der Nebeneffekt einer Angriffsattacke.

## 12. Die Trainer

Alle Trainer haben Teams, die zu ihrer Klasse und zum Ort passen. Jedes Pokémon hat vier Attacken (wenn es so viele lernen kann), volle DVs und eine passende Fähigkeit.

| Modus | Normale Trainer | Bosse (Leiter, Rivalen, Top Vier, Team-Vorstände …) |
|---|---|---|
| Normal | ein Team für alle Modi | 4 Pokémon vor Arena 1, 5 danach, 6 ab Arenaleiter 2 |
| Hard | wie Normal | immer 6 Pokémon, volle EVs und DVs, Items, ab Arena 3 ein Mega-Pokémon |
| Extreme | wie Normal | wie Hard mit noch besseren Pokémon und Attacken, schon ab Arenaleiterin 1 ein Mega-Pokémon |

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

**Für Entwickler:** Den Stand merkt sich `VAR_CORALIA_TOWER` (0 bis 16, erklärt in `lighthouse.py` und `finale.py`). Geschichte und Texte stehen in `dev_scripts/tourmaline/island/lighthouse.py` und `finale.py`, die Räume malt `lighthouse_rooms.py`, Spiegel und Signale rechnet `src/tourmaline/lighthouse.c`. Die Musik kommt aus `make_island_music.py`.

Der letzte Abend steht in `stories.py` und zählt mit `VAR_CORALIA_NIGHT` (0 Fest, 1 Traum, 2 aufgewacht, 3 am Steg, 4 CORVIN besiegt). Er spielt auf einer eigenen Karte, `CoraliaIsle_NightBeach`: dieselbe Landschaft wie der Südstrand, aber dort ist immer Nacht (`Tourmaline_IsAlwaysNight`). In `stories.py` stehen auch das LOGBUCH, ENECO, das KRABBY-RENNEN und RABAN.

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
| `mainland.py` | Leute, Texte, Trainer, Items, wilde Pokémon |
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

## 16. Die kleine ROM

Die ROM war 32 MB groß und ist jetzt knapp 17 MB groß. Gelöscht ist dafür fast nichts: Was ETERNIA nicht braucht, bleibt im Projekt und wird nur nicht mehr eingebaut. So holst du etwas zurück:

| Ich möchte … | Das ist zu tun |
|---|---|
| ein **Pokémon** benutzen, das abgeschaltet ist | In `include/config/species_enabled.h` bei seiner Familie `FALSE` durch `TRUE` ersetzen |
| ein **Lied** benutzen, das nicht dabei ist | In `sound/song_table.inc` steht es als `not used: NAME`; wie es zurückkommt, steht oben in der Datei. Fehlt danach ein `voicegroup_…`, in `sound/voice_groups.inc` das `@ not used:` vor seiner Zeile entfernen |
| in einem Skript ein **`special`** benutzen, das fehlt | Die Zeile `def_special Name` in `data/specials.inc` wieder eintragen. Meldet der Bau dann fehlende Texte, liegen sie in der Git-Historie (siehe unten) |
| eigene **Rufe für Mega-Entwicklungen** | In `include/config/pokemon.h` `P_MODIFIED_MEGA_CRIES` auf `TRUE` (kostet viel Platz). Ohne sie klingt der normale Ruf |

**Nach jedem neuen Pokémon** in Trainern, Raids, Totems oder wilden Begegnungen prüfen, ob seine Familie an ist:

```bash
python3 dev_scripts/tourmaline/pokemon_check.py
```

`FEHLT` heißt: Die Familie ist aus und muss auf `TRUE`. `UNNÖTIG` ist nur ein Hinweis.

- **Unbenutzter Code** fällt beim Bauen von selbst weg. Wird eine Funktion oder Tabelle wieder benutzt, ist sie auch wieder dabei.
- **Aus den Skripten entfernt** sind die Befehle für Wettbewerbe und Spielautomaten, Dialoge der Kampfzone, der Geheimbasen und der alten Leute aus Malvenfroh sowie die Anrufe der Hoenn-Trainer. Sie liegen in der Git-Historie im Commit `3f52d2df`.
- **Die Datei** wird nicht mehr mit leeren Bytes auf 32 MB aufgefüllt.
