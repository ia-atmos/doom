#!/bin/sh
# Fetches the game data into wad/:
#
#     ./wad.sh              the shareware DOOM1.WAD (version 1.9)
#     ./wad.sh freedoom2    freedoom2.wad (Freedoom 0.13.0: Phase 2), for
#                           the tests of what Doom 2 has (tst/fd-*)
#     ./wad.sh freedoom1    freedoom1.wad (Phase 1), for those of the
#                           episodes 2 to 4 (tst/f1-*)
#
# Freedoom is free software (a BSD license, freedoom.github.io).
#
# The file is not in the repository: id Software allows its free
# distribution, but its license is not an open one.
#
# Sources, tried in order: the package doom-wad-shareware of Ubuntu and
# of Debian (a .deb with the file inside), then the file itself.
# Whatever the source, the result must have the SHA-1 below.

set -e

case $1 in
    freedoom1) FD_SHA1=97bb88094a51457a8dcad98c58be22a2d0fa9a37 ;;
    freedoom2) FD_SHA1=975f781e6d801c0a23e3caa33f70493efe68a880 ;;
esac
if [ -n "$FD_SHA1" ]; then
    OUT=$(dirname "$0")/wad/$1.wad
    fd_ok () { [ -f "$1" ] && [ "$(sha1sum "$1" | cut -d' ' -f1)" = "$FD_SHA1" ]; }
    fd_ok "$OUT" && { echo "$OUT: already there"; exit 0; }
    mkdir -p "$(dirname "$OUT")"
    TMP=$(mktemp -d)
    trap 'rm -rf "$TMP"' EXIT
    curl -fsSL -o "$TMP/f.zip" https://github.com/freedoom/freedoom/releases/download/v0.13.0/freedoom-0.13.0.zip
    unzip -q -j "$TMP/f.zip" "*/$1.wad" -d "$TMP"
    fd_ok "$TMP/$1.wad" || { echo "$1.wad: wrong checksum" >&2; exit 1; }
    cp "$TMP/$1.wad" "$OUT"
    echo "$OUT: fetched"
    exit 0
fi

SHA1=5b2e249b9c5133ec987b3ea77596381dc0d6bc1d
DIR=$(dirname "$0")/wad
OUT=$DIR/DOOM1.WAD

ok () {
    [ -f "$1" ] && [ "$(sha1sum "$1" | cut -d' ' -f1)" = "$SHA1" ]
}

if ok "$OUT"; then
    echo "$OUT: already there"
    exit 0
fi

mkdir -p "$DIR"
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

DEB=pool/multiverse/d/doom-wad-shareware/doom-wad-shareware_1.9.fixed-4_all.deb
for url in \
    http://archive.ubuntu.com/ubuntu/$DEB \
    http://deb.debian.org/debian/pool/non-free/d/doom-wad-shareware/doom-wad-shareware_1.9.fixed-4_all.deb \
    https://distro.ibiblio.org/slitaz/sources/packages/d/doom1.wad
do
    echo "trying $url"
    rm -rf "$TMP"/*
    curl -fsSL --max-time 120 -o "$TMP/file" "$url" || continue
    case $url in
        *.deb)
            dpkg-deb -x "$TMP/file" "$TMP/deb" || continue
            f=$(find "$TMP/deb" -iname 'doom1.wad' | head -1)
            ;;
        *)
            f=$TMP/file
            ;;
    esac
    if ok "$f"; then
        cp "$f" "$OUT"
        echo "$OUT: fetched"
        exit 0
    fi
    echo "  wrong checksum"
done

echo "DOOM1.WAD: no source could be reached" >&2
exit 1
