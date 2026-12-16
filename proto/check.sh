#!/bin/sh
# Prototype check: the door of door.atm against the C trace door-c.txt
# (E1M1, test `level`, sector 4: "<tic> <ceiling>" at each change, taken
# from the C engine with a log of the ceilings in tst/i_video.c).
# A full run, and runs saved at 520 (opening), 600 (waiting), 700 (closing)
# then loaded, must print the same tics and heights as C.
set -e
cd "$(dirname "$0")"
A=${ATMOS:-../../lang}/atmos
T=$(mktemp -d)
$A door.atm full > $T/full
cmp door-c.txt $T/full
for t in 520 600 700; do
    $A door.atm save $t $T/s$t > $T/a$t
    $A door.atm load $T/s$t > $T/b$t
    cat $T/a$t $T/b$t | cmp door-c.txt -
done
cat $T/s600
rm -rf $T
echo ok
