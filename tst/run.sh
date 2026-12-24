#!/bin/sh
# Runs the tests of tst/ on out/doom-tst and compares each trace with
# its expected output.
#
#     tst/run.sh              runs all and compares
#     tst/run.sh <name>...    only these
#     SKIP="a b" tst/run.sh   all but these
#     tst/run.sh -r [<name>]  records the expected outputs (and the shots)
#
# A test fd-<name> is of Freedoom (wad/freedoom2.wad), for what Doom 2 has
# and the shareware lacks, f1-<name> of its first part (wad/freedoom1.wad);
# the others are of DOOM1.WAD. A test <name> is:
#
#     tst/<name>.args      the arguments of the engine (one line; @TST@ is
#                          this directory)
#     tst/<name>.script    the input (optional; see tst/i_video.c)
#     tst/<name>.cfg       more of the configuration (optional)
#     tst/<name>.trace     the expected trace, one line per frame
#     tst/<name>.c.trace   the expected trace of the engine all in C, if
#                          it differs (C=1, by make test-c): the save of
#                          C is not the one of the program
#     tst/<name>.lmp       the demo that the test records (-record rec),
#                          if it records one
#     tst/<name>-*.png     the screens that the script asks for with
#                          `shot`, kept for the eye and not compared
#
# Each run has its own empty directory for the configuration and the
# saved games, so that nothing of the machine reaches it.

TST=$(cd "$(dirname "$0")" && pwd)
ROOT=$(dirname "$TST")
BIN=${BIN:-$ROOT/out/doom-tst}

RECORD=0
if [ "$1" = "-r" ]; then
    RECORD=1
    shift
fi

[ -x "$BIN" ] || { echo "$BIN: not built (make)"; exit 1; }

if [ $# -eq 0 ]; then
    # SKIP: names of tests to leave out, separated by blanks
    set -- $(cd "$TST" && ls *.args | sed 's/\.args$//' | grep -vxF -e "${SKIP:-}" ${SKIP:+$(printf -- '-e %s ' $SKIP)})
fi

FAIL=0
for name in "$@"; do
    [ -f "$TST/$name.args" ] || { echo "FAIL  $name: no such test"; FAIL=1; continue; }
    EXP="$TST/$name.trace"
    [ -n "$C" ] && [ -f "$TST/$name.c.trace" ] && EXP="$TST/$name.c.trace"
    WAD=$ROOT/wad/DOOM1.WAD
    case $name in
        fd-*) WAD=$ROOT/wad/freedoom2.wad ;;
        f1-*) WAD=$ROOT/wad/freedoom1.wad ;;
    esac
    [ -f "$WAD" ] || { echo "FAIL  $name: no $WAD (./wad.sh, ./wad.sh freedoom1, ./wad.sh freedoom2)"; FAIL=1; continue; }
    DIR=$(mktemp -d)
    echo "show_endoom 0" > "$DIR/extra.cfg"
    [ -f "$TST/$name.cfg" ] && cat "$TST/$name.cfg" >> "$DIR/extra.cfg"

    SCRIPT=
    [ -f "$TST/$name.script" ] && SCRIPT="-tst-script $TST/$name.script"

    # a patch in both forms: -deh for the engine in C, -patch for the program
    ARGS=$(sed "s|@TST@|$TST|g" "$TST/$name.args")
    case $BIN in
        *doom-c-tst) ;;
        *) case $ARGS in *-patch*) ARGS=$(echo "$ARGS" | sed 's|-deh [^ ]*||') ;; esac ;;
    esac

    (
        cd "$DIR" &&
        HOME=$DIR "$BIN" -iwad "$WAD" -nosound \
            -config "$DIR/default.cfg" -extraconfig "$DIR/extra.cfg" \
            -savedir "$DIR/" \
            $ARGS $SCRIPT -tst-trace "$DIR/trace" \
            > "$DIR/out" 2>&1
    )
    RC=$?

    # a recording ends as the original: "Demo <name> recorded", by I_Error;
    # the demo is the output too (rec.lmp, against tst/<name>.lmp)
    if [ $RC -ne 0 ] && grep -q "^Demo .* recorded" "$DIR/out"; then
        RC=0
        if [ $RECORD -eq 1 ]; then
            cp "$DIR/rec.lmp" "$TST/$name.lmp"
        elif ! cmp -s "$DIR/rec.lmp" "$TST/$name.lmp"; then
            echo "FAIL  $name: the recorded demo differs"
            FAIL=1
            continue
        fi
    fi

    if [ $RC -ne 0 ] || [ ! -s "$DIR/trace" ]; then
        echo "FAIL  $name: the engine ended with $RC"
        tail -3 "$DIR/out"
        FAIL=1
    elif [ $RECORD -eq 1 ]; then
        cp "$DIR/trace" "$EXP"
        [ -n "$C" ] || for ppm in "$DIR"/*.ppm; do
            [ -f "$ppm" ] || continue
            python3 "$TST/png.py" "$ppm" "$TST/$name-$(basename "$ppm" .ppm).png"
        done
        echo "REC   $name: $(wc -l < "$DIR/trace") frames"
    elif cmp -s "$DIR/trace" "$EXP"; then
        echo "ok    $name: $(wc -l < "$DIR/trace") frames"
    else
        echo "FAIL  $name: first difference (expected, then got):"
        diff "$EXP" "$DIR/trace" | sed -n '2p;/^>/{p;q}'
        FAIL=1
    fi

    rm -rf "$DIR"
done

exit $FAIL
