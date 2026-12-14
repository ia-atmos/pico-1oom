#!/bin/sh
# gfxaux.c of the port against the C: the small images of the LBX
# files of MOO1 drawn off the screen, changed (flipped, scaled, recoloured,
# cloaked, overlaid) and drawn to a screen of 320x200, straight, cut and
# rotated, with a sum of the pixels at each step.
#   tst/gfxaux.sh DATADIR       (ATMOS: the compiler of Atmos, default `atmos`)
set -e
ATMOS=${ATMOS:-atmos}
DIR=$(cd "$(dirname "$0")" && pwd)
C=$DIR/../c/src
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
cc -O1 -I"$DIR/../c/build-native/src" -I"$C" -I"$C/os/unix" -o "$TMP/c" "$DIR/c/gfxaux.c" "$C/gfxaux.c" \
    "$C/lbx.c" "$C/lbxpal.c" "$C/lbxgfx.c" "$C/lbxfont.c" "$C/lib.c" "$C/log.c" "$C/util.c" "$C/util_math.c" "$C/rnd.c" "$C/os/unix/os.c"
"$TMP/c" "$1" > "$TMP/c.txt"
"$ATMOS" $ATMFLAGS "$DIR/gfxaux.atm" "$1" > "$TMP/atm.txt"
if cmp -s "$TMP/c.txt" "$TMP/atm.txt"; then
    echo "gfxaux: $(wc -l < "$TMP/c.txt") lines, identical"
else
    diff "$TMP/c.txt" "$TMP/atm.txt" | head -10
    exit 1
fi
