#!/bin/sh
# The test of fx.atm: its functions against those of the engine in C
# (m_fixed.c, and the operations on angle_t), on 20324 pairs of
# integers of 32 bits (tst/fx/gen.py: the edges, then random ones).
set -e
TST=$(cd "$(dirname "$0")" && pwd)
ROOT=$(dirname "$TST")
ATMOS=${ATMOS:-$ROOT/../lang}
DIR=$(mktemp -d)
trap 'rm -rf "$DIR"' EXIT
python3 "$TST/fx/gen.py" > "$DIR/in"
${CC:-cc} -I"$ROOT/engine/src" -I"$ROOT/cfg" -o "$DIR/ref" "$TST/fx/ref.c" "$ROOT/engine/src/m_fixed.c" -w
"$DIR/ref" < "$DIR/in" > "$DIR/c"
"$ATMOS/atmos" --cfg="$ROOT/atm.cfg" "$TST/fx/test.atm" < "$DIR/in" > "$DIR/atm"
if cmp -s "$DIR/c" "$DIR/atm"; then
    echo "ok    fx: $(wc -l < "$DIR/in") pairs"
else
    echo "FAIL  fx: first difference (input, C, Atmos):"
    paste -d'|' "$DIR/in" "$DIR/c" "$DIR/atm" | awk -F'|' '$2 != $3 { print; exit }'
    exit 1
fi
