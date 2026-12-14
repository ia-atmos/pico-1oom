#!/bin/sh
# lbxpal.c, lbxgfx.c and lbxfont.c of the port against the C: every
# palette, every image of the LBX files of MOO1 and texts in every font,
# drawn into a buffer of 320x200, with a sum of the pixels at each step.
#   tst/gfx.sh DATADIR       (ATMOS: the compiler of Atmos, default `atmos`)
set -e
ATMOS=${ATMOS:-atmos}
DIR=$(cd "$(dirname "$0")" && pwd)
C=$DIR/../c/src
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
cc -O1 -I"$DIR/../c/build-native/src" -I"$C" -I"$C/os/unix" -o "$TMP/c" "$DIR/c/gfx.c" \
    "$C/lbx.c" "$C/lbxpal.c" "$C/lbxgfx.c" "$C/lbxfont.c" "$C/lib.c" "$C/log.c" "$C/util.c" "$C/os/unix/os.c"
"$TMP/c" "$1" > "$TMP/c.txt"
"$ATMOS" $ATMFLAGS "$DIR/gfx.atm" "$1" > "$TMP/atm.txt"
if cmp -s "$TMP/c.txt" "$TMP/atm.txt"; then
    echo "gfx: $(wc -l < "$TMP/c.txt") lines, identical"
else
    diff "$TMP/c.txt" "$TMP/atm.txt" | head -10
    exit 1
fi
