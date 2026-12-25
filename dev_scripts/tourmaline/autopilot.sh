#!/bin/bash
# Tourmaline: builds the autopilot ROM in a copy of the repo and runs a scenario headless.
#   autopilot.sh 1   -> raid in Littleroot Town      autopilot.sh 2 -> map changes
#   autopilot.sh 8 save.sav  -> a wild battle from that save (10: the same without any button presses)
#   autopilot.sh 21 -> all places of raids and totems on the maps; APDEF="AP_PLAY=3" fights at place 3
#   autopilot.sh 22 -> pictures of the species AP_FROM to AP_TO and the evolution pages of AP_DEX
#   autopilot.sh 23 -> the nurse with a stop watch, PokeVial, Infinite Repel and Infinite Candy
#   autopilot.sh 24 -> the start of the game: nightmare, house, CORALIA ISLE, LITTLEROOT and back
#   autopilot.sh 25 -> pictures of the menus, the code BEGINNING, flying to, fishing and surfing at CORALIA ISLE
# Usage from the repo root. The copy lives in ~/tvap (kept for fast rebuilds).
SCEN=${1:-1}
SRC=$(pwd)
AP=~/tvap
rsync -a --delete --exclude .git --exclude pokeemerald.zip --exclude 'build/' "$SRC/" "$AP/" || exit 1
[ -d "$SRC/build" ] && [ ! -d "$AP/build" ] && cp -a "$SRC/build" "$AP/build"
cd "$AP"; touch .histignore
[ -n "$2" ] && head -c 131072 "$2" > autopilot.sav
sed -i "1i #define TOURMALINE_AUTOPILOT $SCEN" include/global.h
[ -n "$APDEF" ] && for d in $APDEF; do sed -i "1i #define ${d/=/ }" include/global.h; done
make -j32 > /tmp/ap_build.log 2>&1 || { grep -E "error" /tmp/ap_build.log | head; exit 1; }
stdbuf -oL timeout ${LIMIT:-3000} tools/mgba/mgba-rom-test -l15 -ClogLevel.gba.dma=16 -Rr0 pokeemerald.gba > /tmp/ap_run.log 2>&1
echo "exit=$?"
grep "AP " /tmp/ap_run.log | grep -v 'AP scr' | sed 's/.*AP /AP /' | tail -60
