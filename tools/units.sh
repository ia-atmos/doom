#!/bin/sh
# Compiles the units of a program in Atmos (the .c of a directory) to
# <dir>/obj, in parallel, and only those that changed since the last
# time: a unit is compiled again if its text after the preprocessor, or
# the command, is another.
#
#     tools/units.sh <dir> <jobs> <cc and its flags...>
DIR=$1
JOBS=$2
shift 2
export DIR
mkdir -p "$DIR/obj"
ls "$DIR" | sed -n 's/\.c$//p' | xargs -P "$JOBS" -I{} sh -c '
    SRC=$DIR/$1.c
    OBJ=$DIR/obj/$1.o
    KEY=$DIR/obj/$1.key
    shift
    NEW=$({ echo "$@"; "$@" -E "$SRC"; } | sha1sum)
    if [ -f "$OBJ" ] && [ -f "$KEY" ] && [ "$(cat "$KEY")" = "$NEW" ]; then
        exit 0
    fi
    echo none > "$KEY"
    "$@" -c "$SRC" -o "$OBJ" && echo "$NEW" > "$KEY"
' sh {} "$@"
