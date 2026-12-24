#!/bin/bash
# Tourmaline: battles with random button presses, many runs at the same time.
#   monkey.sh 17 [runs] [first seed]  -> totem battles     monkey.sh 18 ... -> trainer battles
# Builds once (in ~/tvap), then writes another seed into each copy of the ROM. A run ends with exit 0
# when all battles are over; 0x62 = a battle hangs, 0x63 = out of time. Logs: /tmp/monkey/N.log
SCEN=${1:-17}; RUNS=${2:-8}; FIRST=${3:-1}
SRC=$(pwd); AP=~/tvap; OUT=/tmp/monkey
rsync -a --delete --exclude .git --exclude pokeemerald.zip --exclude 'build/' "$SRC/" "$AP/" || exit 1
cd "$AP" || exit 1
touch .histignore
sed -i "1i #define TOURMALINE_AUTOPILOT $SCEN" include/global.h
make -j32 > /tmp/ap_build.log 2>&1 || { grep -E "error" /tmp/ap_build.log | head; exit 1; }
rm -rf /tmp/monkey; mkdir -p /tmp/monkey
python3 "$SRC/dev_scripts/tourmaline/monkey_seed.py" pokeemerald.gba $RUNS $FIRST /tmp/monkey || exit 1
for f in /tmp/monkey/*.gba; do
    stdbuf -oL -eL timeout ${LIMIT:-400} tools/mgba/mgba-rom-test -l15 -ClogLevel.gba.dma=16 -Rr0 $f > ${f%.gba}.log 2>&1 &
done
wait
for f in $(ls /tmp/monkey/*.log | sort -V); do
    echo "seed $(basename $f .log): battles $(grep -c 'AP battle' $f), hangs $(grep -c 'AP hang' $f), ghosts $(grep -c 'AP ghost' $f), powers $(grep -c 'AP power' $f), asserts $(grep -c 'AP assert' $f), $(grep 'AP exit' $f | sed 's/.*AP //')"
done
rm -f /tmp/monkey/*.gba
