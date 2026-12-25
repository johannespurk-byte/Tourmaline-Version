#!/bin/bash
# Tourmaline: builds the autopilot ROM in a copy of the repo and runs a scenario headless.
#   autopilot.sh 1   -> raid in Littleroot Town      autopilot.sh 2 -> map changes
#   autopilot.sh 8 save.sav  -> a wild battle from that save (10: the same without any button presses)
#   autopilot.sh 21 -> all places of raids and totems on the maps; APDEF="AP_PLAY=3" fights at place 3
#   autopilot.sh 22 -> pictures of the species AP_FROM to AP_TO and the evolution pages of AP_DEX
#   autopilot.sh 23 -> the nurse with a stop watch, PokeVial, Infinite Repel and Infinite Candy
#   autopilot.sh 24 -> the start of the game: nightmare, house, the laboratory with both battles, the way to MOSSGROVE
#                      (APDEF="AP_SHORT=1": only as far as the pier; AP_LOSE_LAB=1: both battles in the laboratory are lost)
#                      (APDEF="AP_GROVE=1": only that way, the two rivals at its end and the rooms there; AP_OLD_SAVE=1 with a save: a new game over it)
#                      (APDEF="AP_DREAM=24": only the nightmare, a picture every 24 frames; AP_OLD_BOAT=1: the boat in old games)
#                      (APDEF="AP_TRIAL=1": the first totem trial; AP_ALTAR=1: only its end, the EGG and how it hatches, with AP_LOSE_TOTEM=1, AP_PARTNERS=1 or AP_FULL=1;
#                       AP_LEAVE=1: leaving the trial; AP_GATE=1: the battle against LINNEA in the lighthouse comes first; AP_LIGHT=1: the whole story of the lighthouse; AP_LOSE_LAMP=1: its two last battles are lost first; AP_LIGHT_OLD=1: in an old game; AP_GYM=1: the GYM of MOSSGROVE)
#   autopilot.sh 26 -> the sights of CORALIA ISLE: camp fire, sand castles, waterfall, shops, visible wild POKéMON
#   autopilot.sh 27 -> the names of speakers in the name box: dialogue, TV, a call, battles against pairs of trainers
#   autopilot.sh 25 -> pictures of the menus, the code BEGINNING, flying to, fishing and surfing at CORALIA ISLE
#   autopilot.sh 28 -> the parties of the rivals for every starter and difficulty; teams.py prints them (APDEF="AP_LEVEL=20": level of the player; AP_BOSSES=1: all who have HARD teams)
#   autopilot.sh 29 -> the title screen in German, 30 -> in English
#   autopilot.sh 31 save.sav -> where a save stands: place, story, party
# Usage from the repo root. The copy lives in ~/tvap (kept for fast rebuilds).
# APDIR=~/tvap2 APLOG=/tmp/ap2.log autopilot.sh ...: a second one at the same time
SCEN=${1:-1}
SRC=$(pwd)
AP=${APDIR:-~/tvap}
LOG=${APLOG:-/tmp/ap_run.log}
rsync -a --delete --exclude .git --exclude pokeemerald.zip --exclude 'build/' "$SRC/" "$AP/" || exit 1
[ -d "$SRC/build" ] && [ ! -d "$AP/build" ] && cp -a "$SRC/build" "$AP/build"
cd "$AP"; touch .histignore
[ -n "$2" ] && head -c 131072 "$2" > autopilot.sav
sed -i "1i #define TOURMALINE_AUTOPILOT $SCEN" include/global.h
[ -n "$APDEF" ] && for d in $APDEF; do sed -i "1i #define ${d/=/ }" include/global.h; done
[ "$SCEN" = 27 ] && for l in MossdeepCity_Gym_Text_ExplainCalmMind LittlerootTown_ProfessorBirchsLab_Text_LikeYouToHavePokemon LilycoveCity_PokemonCenter_1F_Text_Zigzagoon SlateportCity_Text_BigSmileForCamera PetalburgCity_Text_GymSign; do
    grep -rl "^$l:" data --include=*.inc | xargs sed -i "s/^$l:.*/$l::/"
done
make -j${APJOBS:-4} > $LOG.build 2>&1 || { grep -E "error" $LOG.build | head; exit 1; }
stdbuf -oL timeout ${LIMIT:-3000} tools/mgba/mgba-rom-test -l15 -ClogLevel.gba.dma=16 -Rr0 pokeemerald.gba 2>&1 | head -c ${LOGMAX:-400000000} > "$LOG" # a crash would fill the disk
echo "exit=${PIPESTATUS[0]}"
grep -a -m1 "Illegal opcode" "$LOG"
grep "AP " "$LOG" | grep -v 'AP scr' | sed 's/.*AP /AP /' | tail -60
