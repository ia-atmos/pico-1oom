#!/bin/sh
# The interface of 1993 (ui/classic) of the port against the C, frame by
# frame: each case is a file in tst/classic/, its first line the options
# (after -data and -user), the rest the script of input (see
# tst/c/hwtest.c). Both run on the test hardware, in a user directory of
# their own; the frames shown (sums of the pixels and the palette), the
# events of the script and the end must be the same.
#   tst/classic.sh DATADIR [CASE...]   (ATMOS: the compiler, default `atmos`)
# The C must be built with the classic interface in c/build-classic (see
# README.md). A file NAME.pbxin next to the case NAME.txt is made into a
# patch file (by 1oom_pbxmake of c/build-native) and given to both (-file).
set -e
ATMOS=${ATMOS:-atmos}
DIR=$(cd "$(dirname "$0")" && pwd)
DATA=$1
shift
C=$DIR/../c/src
B=$DIR/../c/build-classic/src
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
OBJS=""
for o in cfg gfxaux lbx lbxfont lbxgfx lbxpal lib log main menu options pbx rnd util util_cstr util_math fmt_mus fmt_sfx font8x8 font8x8_draw kbd mouse palette; do
    OBJS="$OBJS $B/$o.o"
done
cc -O1 -I"$B" -I"$C" -I"$C/os/unix" -o "$TMP/c" "$DIR/c/hwtest.c" $OBJS \
    "$B/game/libgamemain.a" "$B/game/libgame.a" "$B/ui/classic/libuiclassic.a" \
    "$B/game/libgame.a" "$B/ui/classic/libuiclassic.a" "$B/os/unix/libos.a" -lm
"$ATMOS" $ATMFLAGS --emit=exe:"$TMP/atm" "$DIR/classic.atm"
if [ $# -eq 0 ]; then
    set -- "$DIR"/classic/*.txt
fi
n=0
failed=0
for case in "$@"; do
    name=$(basename "$case" .txt)
    opts=$(head -1 "$case")
    for side in c atm; do
        rm -rf "$TMP/u_$side"
        mkdir "$TMP/u_$side"
    done
    # a file NAME.cfg next to the case: the config of both (C's format)
    cfg=${case%.txt}.cfg
    if [ -e "$cfg" ]; then
        cp "$cfg" "$TMP/u_c/1oom_config_game_classic_test.txt"
        python3 -I "$DIR/cfg2atm.py" "$cfg" > "$TMP/u_atm/1oom_config_game_classic_test.atm"
    fi
    if [ -e "${case%.txt}.pbxin" ]; then
        "$DIR/../c/build-native/src/1oom_pbxmake" "${case%.txt}.pbxin" "$TMP/patch.pbx" > /dev/null
        opts="$opts -file $TMP/patch.pbx"
    fi
    for side in c atm; do
        tail -n +2 "$case" | "$TMP/$side" -data "$DATA" -user "$TMP/u_$side" $opts > "$TMP/$side.out" 2>&1 || true
        grep -E '^(frame|front|>|end)' "$TMP/$side.out" > "$TMP/$side.txt" || true
    done
    n=$((n + 1))
    if ! cmp -s "$TMP/c.txt" "$TMP/atm.txt"; then
        failed=$((failed + 1))
        echo "classic: $name differs"
        diff "$TMP/c.txt" "$TMP/atm.txt" | head -5
    fi
done
echo "classic: $n sessions, $failed failed"
[ "$failed" -eq 0 ]
