#!/bin/bash
# All the suites, the tests in parallel (one per processor, or JOBS):
# the program (test), the engine in C (test-c), the variant (test-var),
# the reloads, and the first and the third with AddressSanitizer. Prints
# the failures, then how many tests each suite passed.
#
#     tst/all.sh              all of them
#     tst/all.sh test reload  only these (test c var reload asan asan-var)
#
# ATMOS is the checkout of the compiler, as in the Makefile; the ASAN
# build goes to ASAN_OUT (out-asan).

cd "$(dirname "$0")/.." || exit 1
export ROOT=$PWD ATMOS=${ATMOS:-../lang} ASAN_OUT=${ASAN_OUT:-$PWD/out-asan}
JOBS=${JOBS:-$(nproc)}
[ $# -eq 0 ] && set -- test c var reload asan asan-var
LOG=$(mktemp -d)
trap 'rm -rf "$LOG"' EXIT
export LOG

asan () {
    make -j"$JOBS" OUT="$ASAN_OUT" CC="cc -fsanitize=address -fno-omit-frame-pointer" \
        ATM_LIB="$ATMOS/build/libatmos-i32-asan.a" VAR_LIB="$ATMOS/build/libatmos-asan.a" "$@"
}

# the builds, one after the other: each uses all the processors
for s in "$@"; do
    case $s in
        test|reload) make -j"$JOBS" out/doom-tst ;;
        c)           make -j"$JOBS" out/doom-c-tst ;;
        var)         make -j"$JOBS" out/doom-var-tst ;;
        asan)        asan "$ASAN_OUT/doom-tst" ;;
        asan-var)    asan "$ASAN_OUT/doom-var-tst" ;;
        *)           echo "no suite $s"; exit 1 ;;
    esac > "$LOG/build" 2>&1 || { echo "FAIL  the build of $s:"; grep -i "error" "$LOG/build" | tail -5; exit 1; }
done

one () {
    case $1 in
        test)     tst/run.sh "$2" ;;
        c)        C=1 BIN=$ROOT/out/doom-c-tst tst/run.sh "$2" ;;
        var)      BIN=$ROOT/out/doom-var-tst tst/run.sh "$2" ;;
        reload)   tst/reload.sh "$2" ;;
        asan)     ASAN_OPTIONS=detect_leaks=0 BIN=$ASAN_OUT/doom-tst tst/run.sh "$2" ;;
        asan-var) ASAN_OPTIONS=detect_leaks=0 BIN=$ASAN_OUT/doom-var-tst tst/run.sh "$2" ;;
    esac > "$LOG/$1.$2" 2>&1
}
export -f one

NAMES=$(ls tst/*.args | sed 's|^tst/||; s|\.args$||')
for s in "$@"; do
    for n in $NAMES; do
        case $s:$n in
            var:save|var:menu|asan-var:save|asan-var:menu) ;;   # no saves in the variant
            var:deh|var:deh2|asan-var:deh|asan-var:deh2) ;;    # its zombieman has its actions in its code (var/zombie.atm)
            reload:demo*) ;;                                    # a load ends a demo
            *) echo "$s $n" ;;
        esac
    done
done > "$LOG/jobs"
xargs -P "$JOBS" -L 1 bash -c 'one "$0" "$1"' < "$LOG/jobs"

RC=0
for s in "$@"; do
    ALL=$(grep -c "^$s " "$LOG/jobs")
    OK=$(cat "$LOG/$s".* | grep -c "^ok")
    [ "$OK" = "$ALL" ] || { RC=1; for f in "$LOG/$s".*; do grep -q "^ok" "$f" || { echo "[$s]"; cat "$f"; }; done; }
    echo "$s: $OK of $ALL"
done
exit $RC
