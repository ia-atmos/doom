#!/bin/sh
# The test of the save: runs a test of tst/ with a `reload` (save, then
# load at once) every N frames, and compares its trace.
#
#     tst/reload.sh [<name>...]     default: level death; N=35
#     N=10 tst/reload.sh level      (tst/<name>.every: the N of a test, if
#                                   it needs its own)
#     REF=c tst/reload.sh           compares with the same reloads on C
#     LIMIT=600 tst/reload.sh       the most seconds of a run (900)
#     tst/reload.sh all             every test but the demos (a load
#                                   ends a demo, which then never ends)
#
# With no REF, the trace must equal the expected one of the run with no
# reload: a save that keeps the whole state of the game passes. The
# save of C (p_saveg.c) does not keep the index of P_Random nor the
# targets of the things, so on C this fails (see doc/save.md); the save
# of the rewrite must pass it.
#
# With REF=c, the trace must equal the one of the engine all in C with
# the same reloads: while the program still saves with p_saveg.c, this
# checks that what the program keeps in Atmos goes into the save and
# comes back from it as in C.

TST=$(cd "$(dirname "$0")" && pwd)
ROOT=$(dirname "$TST")
BIN=${BIN:-$ROOT/out/doom-tst}
EVERY=$N
[ $# -eq 0 ] && set -- level death
[ "$1" = all ] && set -- $(cd "$TST" && ls *.args | sed 's/\.args$//' | grep -v '^demo\|^fd-demo\|^net2\|^fd-net')

# run <binary> <name> <script> <trace>
run () {
    D=$(mktemp -d)
    WAD=$ROOT/wad/DOOM1.WAD
    case $2 in fd-*) WAD=$ROOT/wad/freedoom2.wad ;; f1-*) WAD=$ROOT/wad/freedoom1.wad ;; esac
    echo "show_endoom 0" > "$D/extra.cfg"
    [ -f "$TST/$2.cfg" ] && cat "$TST/$2.cfg" >> "$D/extra.cfg"
    (
        cd "$D" &&
        HOME=$D timeout "${LIMIT:-900}" "$1" -iwad "$WAD" -nosound \
            -config "$D/default.cfg" -extraconfig "$D/extra.cfg" \
            -savedir "$D/" \
            $(sed "s|@TST@|$TST|g" "$TST/$2.args") -tst-script "$3" -tst-trace "$4" > "$D/out" 2>&1
    )
    rm -rf "$D"
}

FAIL=0
for name in "$@"; do
    N=${EVERY:-$(cat "$TST/$name.every" 2>/dev/null || echo 35)}
    DIR=$(mktemp -d)
    LAST=$(wc -l < "$TST/$name.trace")
    { cat "$TST/$name.script"; seq "$N" "$N" "$LAST" | sed 's/$/ reload/'; } \
        > "$DIR/script"
    run "$BIN" "$name" "$DIR/script" "$DIR/trace"
    if [ "$REF" = c ]; then
        run "$ROOT/out/doom-c-tst" "$name" "$DIR/script" "$DIR/expected"
        WHAT="the same reloads on C"
    else
        cp "$TST/$name.trace" "$DIR/expected"
        WHAT="no reload"
    fi
    if cmp -s "$DIR/trace" "$DIR/expected"; then
        echo "ok    $name: $LAST frames, a reload every $N, as $WHAT"
    else
        echo "FAIL  $name: a reload every $N, against $WHAT; the first frame where each differs:"
        paste -d' ' "$DIR/expected" "$DIR/trace" | awk '
            BEGIN { split("gametic gamestate rndindex prndindex sim screen x y angle sound", c) }
            { for (i = 2; i <= 11; i++) if (!(i in f) && $i != $(i+11)) f[i] = $1 }
            END { for (i = 2; i <= 11; i++) if (i in f) printf "      %-10s %d\n", c[i-1], f[i] }'
        FAIL=1
    fi
    rm -rf "$DIR"
done
exit $FAIL
