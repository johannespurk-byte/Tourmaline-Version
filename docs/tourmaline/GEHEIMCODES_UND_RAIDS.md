# Pokémon Tourmaline – Geheimcodes, Raids und Kampfmusik

Diese Anleitung erklärt drei Funktionen von Pokémon Tourmaline: die **Geheimcodes** im Hauptmenü, die **Raid-Bosskämpfe** mit Phasenwechsel und Mega-Entwicklung und die **Kampfmusik**. Jeder Teil hat einen Abschnitt für Spieler und einen für Entwickler, die eigene Codes oder Raids anlegen wollen.

## 1. Geheimcodes – für Spieler

### Wo gebe ich einen Code ein?

1. Starte das Spiel. Im Hauptmenü steht der Eintrag **GEHEIMCODES** (englisch: SECRET CODES). Er erscheint, sobald ein Spielstand existiert.
2. Wähle GEHEIMCODES. Es öffnet sich die Tastatur mit der Überschrift „Code eingeben:“.
3. Tippe den Code ein. Groß- und Kleinschreibung spielen keine Rolle: `tourmaline`, `TOURMALINE` und `Tourmaline` sind derselbe Code.
4. Drücke **START**, um zu **OK** zu springen, und bestätige mit **A**.

### Was passiert dann?

- **Code angenommen!** Die Belohnungen kommen sofort an: Items in den Beutel, Geld aufs Konto, Pokémon ins Team (oder in den PC, wenn das Team voll ist). Danach wird das Spiel **automatisch gespeichert**.
- **Dieser Code ist leider ungültig.** Den Code gibt es nicht. Prüfe die Schreibweise.
- **Diesen Code hast du schon eingelöst.** Die meisten Codes gelten nur einmal pro Spielstand.
- **Für die Belohnungen ist kein Platz.** Der Beutel oder der PC ist voll. Mach Platz und versuch es noch einmal; der Code bleibt so lange gültig.

### Die Codes im Spiel

| Code | Belohnung |
|---|---|
| `TOURMALINE` | 5 Sonderbonbons und 1 Meisterball |
| `WILLKOMMEN` | 10 Pokébälle, 5 Tränke und 3000 ¥ |
| `DARTIRI` | ein schillerndes Dartiri (Fletchling) auf Level 5 |

## 2. Geheimcodes – einen neuen Code anlegen

Alle Codes stehen in einer einzigen Datei: **`src/data/tourmaline_secret_codes.h`**. Ein neuer Code ist ein neuer Eintrag in der Liste `sSecretCodes`. Danach das Spiel neu bauen (`make`).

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
| `.rewards` | Bis zu 4 Belohnungen (siehe unten). |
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

- Höchstens **32 Codes**. Der Build bricht mit `TooManySecretCodes` ab, wenn es mehr werden.
- Jeder Code merkt sich über ein eigenes Flag (`FLAG_SECRET_CODE_00` bis `_31`), ob er schon eingelöst ist. Die Reihenfolge der Liste bestimmt das Flag. **Codes nie umsortieren oder löschen**, wenn es schon Spielstände gibt; sonst gelten eingelöste Codes plötzlich als neu. Einen alten Code lieber stehen lassen und nur die Belohnung ändern.

## 3. Raids – für Spieler

Ein Raid ist ein Kampf gegen einen einzelnen, besonders starken **Raid-Boss**, ähnlich den Mega-Kämpfen aus Pokémon-Legenden: Z-A.

### So läuft ein Raid ab

- Eine **Raid-Führerin** bietet den Raid an. Die erste steht in **Wurzelheim**, rechts unten bei den Bäumen. Sie bietet den **Mega-Audino-Trainingsraid** an.
- Der Boss lässt sich **nicht fangen**, und du kannst **nicht fliehen**.
- Der Boss kämpft mit der klugen Kampf-KI.
- Wird der Boss besiegt, fällt er nicht, sondern bleibt mit 1 KP stehen und **wechselt die Phase**. Dabei kann er:
  - KP zurückbekommen,
  - sich **mega-entwickeln**,
  - Zustände wie Schlaf, Gift oder Verbrennung abschütteln,
  - seine **Statuswerte steigern**,
  - **neue Attacken** lernen.
- Erst in der letzten Phase kann der Boss wirklich besiegt werden.
- Manche Raids erlauben Items aus dem Beutel, andere nicht. Pokébälle gehen nie.
- Für den **ersten Sieg** gibt es Belohnungen. Manche Raids lassen sich danach wiederholen, dann aber ohne Belohnung.
- Verlierst du, wirst du wie nach jeder Niederlage ins Pokémon-Center bzw. nach Hause gebracht.

### Der Mega-Audino-Trainingsraid

| | |
|---|---|
| Boss | Audino, Level 2, trägt den Mega-Stein Audinite |
| Phasen | 2 Lebensbalken; beim Phasenwechsel: Mega-Entwicklung, 50 % KP zurück, Sp.-Angriff +1, lernt Säuselstimme |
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

In **`src/data/tourmaline_raids.h`** einen Eintrag anhängen. Dort steht bereits `RAID_MEGA_ABSOL` als vollständige Vorlage mit drei Phasenwechseln.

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
    .numPhases = 2,
    .phases =
    {
        {   // Phase 2: bei 50 % KP
            .hpThreshold = 50,
            .boosts = { [STAT_SPATK] = 1 },
        },
        {   // Phase 3: wenn sie besiegt wäre
            .healPercent = 100,
            .megaEvolve = TRUE,
            .cureStatus = TRUE,
            .boosts = { [STAT_SPDEF] = 2 },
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
| `.allowBag` | `TRUE`: der Spieler darf Items benutzen. Ohne Angabe: kein Beutel. |
| `.numPhases` | Wie viele Phasenwechsel (0 bis 4). Der Boss hat `numPhases + 1` Lebensbalken. |
| `.rewards` | Bis zu 4 Belohnungen für den ersten Sieg, genau wie bei den Geheimcodes (`GIFT_ITEM`, `GIFT_MONEY`, `GIFT_MON`, `GIFT_SHINY_MON`, `GIFT_FLAG`). |
| `.repeatable` | `TRUE`: der Raid kann nach dem ersten Sieg erneut gekämpft werden (ohne Belohnung). |

#### Die Felder einer Phase

| Feld | Bedeutung |
|---|---|
| `.hpThreshold` | Bei wie viel Prozent KP die Phase beginnt. `0` = erst, wenn der Boss besiegt wäre. Mehrere Phasen der Reihe nach mit **sinkenden** Werten angeben. |
| `.healPercent` | Wie viel Prozent seiner KP der Boss zurückbekommt (100 = alle). |
| `.megaEvolve` | `TRUE`: der Boss mega-entwickelt sich. Mega-Entwicklung gibt es im Raid **nur** über diese Einstellung. |
| `.cureStatus` | `TRUE`: Zustandsprobleme verschwinden. |
| `.boosts` | Statuswerte, die steigen (oder mit negativen Zahlen sinken): `STAT_ATK`, `STAT_DEF`, `STAT_SPEED`, `STAT_SPATK`, `STAT_SPDEF`, `STAT_ACC`, `STAT_EVASION`. |
| `.moves` | Neue Attacken für die vier Plätze. `MOVE_NONE` behält die Attacke auf diesem Platz. |
| `.messageDE` / `.message` | Eigener Text beim Phasenwechsel. `{B_OPPONENT_MON1_NAME}` steht für den Namen des Bosses. Ohne Angabe gibt es einen Standardtext. |

### Schritt 3: Eine Person bietet den Raid an

Im Skript einer Karte (z. B. `data/maps/…/scripts.inc`) eine Person anlegen. Die Raid-Führerin in **`data/maps/LittlerootTown/scripts.inc`** (`LittlerootTown_EventScript_RaidGuide`) ist die Vorlage. Kopiere ihr Skript und ersetze an beiden Stellen `RAID_TRAINING_AUDINO` durch die neue Nummer. Die Texte der Führerin (Angebot, Absage, „Viel Glück“, „schon gemeistert“) kommen automatisch auf Deutsch oder Englisch.

Die wichtigsten Befehle im Skript:

| Befehl | Wirkung |
|---|---|
| `setvar VAR_0x8004, RAID_…` | wählt den Raid |
| `specialvar VAR_RESULT, Tourmaline_IsRaidCleared` | `TRUE`, wenn der Raid gewonnen ist und nicht wiederholbar |
| `special Tourmaline_BufferRaidText` | legt einen Text der Führerin in `gStringVar4` (welcher, steht in `VAR_0x8005`: `RAID_TEXT_OFFER`, `_DECLINE`, `_GO`, `_CLEARED`) |
| `special Tourmaline_StartRaidBattle` + `waitstate` | startet den Kampf |
| `specialvar VAR_RESULT, Tourmaline_FinishRaid` | nach dem Kampf: `TRUE` bei Sieg; vergibt beim ersten Sieg die Belohnungen und legt die Siegesmeldung in `gStringVar4` |

### Grenzen

- Höchstens **16 Raids**. Ob ein Raid schon gewonnen ist, merkt sich das Flag `FLAG_RAID_CLEARED_00` + Raid-Nummer. Auch hier gilt: Nummern bestehender Raids nicht ändern.
- Raids sind Einzelkämpfe gegen einen Boss.

## 5. Die Kampfmusik

Tourmaline hat sieben eigene Kampfthemen:

| Kampf | Lied | Stil |
|---|---|---|
| Normale Trainer | `MUS_TM_VS_TRAINER` | d-Moll, 152 BPM, Trompete, treibend |
| Ass-Trainer und Veteranen | `MUS_TM_VS_ACE` | e-Moll, 162 BPM, Streicher, galoppierender Bass |
| Wilde Pokémon | `MUS_TM_VS_WILD` | a-Moll, 158 BPM, Rechteckwelle und Xylophon |
| Raid-Bosse | `MUS_TM_VS_RAID` | c-Moll, 138 BPM, Chor, Pauken, Röhrenglocken |
| Arenaleiter | `MUS_TM_VS_GYM_LEADER` | g-Moll, 164 BPM, Blechbläser-Fanfare |
| Top 4 | `MUS_TM_VS_ELITE_FOUR` | f-Moll, 150 BPM, Streicher, Klavier, Chor |
| Champion | `MUS_TM_VS_CHAMPION` | D-Dur, 172 BPM, Trompeten und Chor |

Welcher Kampf welches Lied spielt, steht in `GetBattleBGM` in `src/pokemon.c`. Als Ass-Trainer und Veteranen zählen die Trainerklassen `TRAINER_CLASS_COOLTRAINER`, `_COOLTRAINER_2`, `_COOLTRAINER_FRLG` und `TRAINER_CLASS_EXPERT`. Rivalen, Team Aqua/Magma, die Kampfzone und legendäre Pokémon behalten ihre bisherige Musik.

Die Lieder entstehen aus dem Skript `dev_scripts/tourmaline/make_music.py` (Abschnitt `BATTLE_THEMES`). Wer eine Melodie ändern will, ändert dort die Noten und führt das Skript erneut aus:

```
python3 dev_scripts/tourmaline/make_music.py
make
```
