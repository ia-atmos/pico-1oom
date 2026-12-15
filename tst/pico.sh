#!/bin/sh
# A trial of the program over pico (src/1oom_pico.atm), with no one at the
# screen: on a virtual X display (Xvfb), xdotool presses keys and clicks;
# each step that is a grab saves the window. The trial passes when the
# program raised no error and each grab differs from the one before it (the
# screen changed): a new game straight to the star map, its help, a turn.
#   tst/pico.sh DATADIR [OUTDIR]   (ATMOS: the compiler, default `atmos`)
# Needs Xvfb, xdotool and ImageMagick's import, the SDL2 libraries of
# env-pico, and env-pico checked out next to the repository.
set -e
ATMOS=${ATMOS:-atmos}
DIR=$(cd "$(dirname "$0")" && pwd)
DATA=$1
TMP=$(mktemp -d)
OUT=${2:-$TMP}
trap 'kill $GP $XP 2>/dev/null; rm -rf "$TMP"' EXIT
"$ATMOS" --emit=exe:"$TMP/1oom" "$DIR/../src/1oom_pico.atm"
DPY=:$((90 + $$ % 9))
Xvfb $DPY -screen 0 1280x800x24 >/dev/null 2>&1 & XP=$!
sleep 1
mkdir "$TMP/user"
DISPLAY=$DPY SDL_AUDIODRIVER=dummy "$TMP/1oom" -data "$DATA" -user "$TMP/user" \
    -skipintro -new 600:0x0:0:0xdaa66d13 > "$TMP/log" 2>&1 & GP=$!
sleep 3
win () { DISPLAY=$DPY xdotool search --name 1oom | head -1; }
grab () { DISPLAY=$DPY import -window "$(win)" "$OUT/$1.png"; }
key () { DISPLAY=$DPY xdotool key "$1"; sleep "${2:-1}"; }
grab 1-help
key space; key space; key space; key space 2
grab 2-starmap
key n 6
grab 3-turn
if grep -q "==> ERROR" "$TMP/log"; then
    cat "$TMP/log"
    echo "pico: an error"
    exit 1
fi
fail=0
for p in "1-help 2-starmap" "2-starmap 3-turn"; do
    set -- $p
    if cmp -s "$OUT/$1.png" "$OUT/$2.png"; then
        echo "pico: $2 is $1"
        fail=1
    fi
done
[ $fail = 0 ] && echo "pico: the trial passed"
exit $fail
