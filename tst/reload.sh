#!/bin/sh
# The test of the save: runs a test of tst/ with a `reload` (save, then
# load at once) every N frames, and compares the trace with the
# expected one of the run with none. A save that keeps the whole state
# of the game gives the same trace.
#
#     tst/reload.sh [<name>...]     default: level death; N=35
#     N=10 tst/reload.sh level
#
# The save of C (p_saveg.c) does not keep the index of P_Random nor the
# targets of the things, so on C this test fails (see doc/save.md); the
# save of the rewrite must pass it.

TST=$(cd "$(dirname "$0")" && pwd)
ROOT=$(dirname "$TST")
BIN=${BIN:-$ROOT/out/doom-tst}
WAD=$ROOT/wad/DOOM1.WAD
N=${N:-35}
[ $# -eq 0 ] && set -- level death

FAIL=0
for name in "$@"; do
    DIR=$(mktemp -d)
    echo "show_endoom 0" > "$DIR/extra.cfg"
    LAST=$(wc -l < "$TST/$name.trace")
    { cat "$TST/$name.script"; seq "$N" "$N" "$LAST" | sed 's/$/ reload/'; } \
        > "$DIR/script"
    (
        cd "$DIR" &&
        HOME=$DIR "$BIN" -iwad "$WAD" -nosound \
            -config "$DIR/default.cfg" -extraconfig "$DIR/extra.cfg" \
            -savedir "$DIR/" \
            $(cat "$TST/$name.args") -tst-script "$DIR/script" \
            -tst-trace "$DIR/trace" > "$DIR/out" 2>&1
    )
    if cmp -s "$DIR/trace" "$TST/$name.trace"; then
        echo "ok    $name: $LAST frames, a reload every $N"
    else
        echo "FAIL  $name: a reload every $N; the first frame where each differs:"
        paste -d' ' "$TST/$name.trace" "$DIR/trace" | awk '
            BEGIN { split("gametic gamestate rndindex prndindex sim screen x y angle", c) }
            { for (i = 2; i <= 10; i++) if (!(i in f) && $i != $(i+10)) f[i] = $1 }
            END { for (i = 2; i <= 10; i++) if (i in f) printf "      %-10s %d\n", c[i-1], f[i] }'
        FAIL=1
    fi
    rm -rf "$DIR"
done
exit $FAIL
