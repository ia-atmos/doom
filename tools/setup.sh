#!/bin/sh
# Prepares a fresh machine to build and test the game:
#   - SDL2 (the package libsdl2-dev, if sdl2-config is missing)
#   - the compiler: ia-atmos/lang at the commit of tools/lang.pin, in
#     $ATMOS (default ../lang), cloned if missing, then built
#   - the WAD (wad.sh)
# Then `make test` runs. A checkout of the compiler at another commit is
# moved to the pinned one only with FORCE=1 (it may hold work).

set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
PIN=$(cat "$ROOT/tools/lang.pin")
ATMOS=${ATMOS:-$ROOT/../lang}
URL=https://github.com/ia-atmos/lang

if ! command -v sdl2-config >/dev/null; then
    apt-get install -y libsdl2-dev
fi

if [ ! -d "$ATMOS/.git" ]; then
    git clone -q "$URL" "$ATMOS"
fi
HEAD=$(git -C "$ATMOS" rev-parse HEAD)
if [ "$HEAD" != "$PIN" ]; then
    if [ -z "$FORCE" ] && [ -n "$(git -C "$ATMOS" status --porcelain)" ]; then
        echo "$ATMOS: at $HEAD with changes, pin is $PIN (FORCE=1 to move)" >&2
        exit 1
    fi
    git -C "$ATMOS" cat-file -e "$PIN^{commit}" 2>/dev/null ||
        git -C "$ATMOS" fetch -q "$URL" main
    git -C "$ATMOS" checkout -q "$PIN"
fi
make -C "$ATMOS" -j8 >/dev/null
make -C "$ATMOS" -j8 build/libatmos-i32.a >/dev/null    # atm.cfg: integer=32

"$ROOT/wad.sh"
echo "ready: make test ATMOS=$ATMOS"
