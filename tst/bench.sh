#!/bin/sh
# The cost of the port against the C, for doc/bench.md: the CPU time (user
# and system), the peak memory (max RSS) and the wall time of the same runs,
# each the best of N, both programs fed the same input:
# - cmdline: tst/cmdline/turns60.txt (a new game and 60 turns of the logic,
#   with the textual interface), the C's 1oom_cmdline against src/main.atm;
# - classic: sessions of tst/classic/ (the interface of 1993 on the test
#   hardware, no display, no delays), the C's ui/classic with tst/c/hwtest.c
#   against tst/classic.atm; also per frame drawn.
# The C is built as its Makefile says (-O3 for the libraries; -O1 for the
# test program, as tst/classic.sh); the port as the compiler does (cc -O1).
#   tst/bench.sh DATADIR [N] [CASE...]   (ATMOS: the compiler, default `atmos`)
set -e
ATMOS=${ATMOS:-atmos}
DIR=$(cd "$(dirname "$0")" && pwd)
DATA=$1
N=${2:-3}
[ $# -ge 2 ] && shift 2 || shift $#
[ $# -gt 0 ] || set -- "$DIR"/classic/turns-research.txt "$DIR"/classic/battle.txt "$DIR"/classic/starmap-idle.txt "$DIR"/classic/design.txt
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
C=$DIR/../c/src
B=$DIR/../c/build-classic/src
OBJS=""
for o in cfg gfxaux lbx lbxfont lbxgfx lbxpal lib log main menu options pbx rnd util util_cstr util_math fmt_mus fmt_sfx font8x8 font8x8_draw kbd mouse palette; do
    OBJS="$OBJS $B/$o.o"
done
cc -O1 -I"$B" -I"$C" -I"$C/os/unix" -o "$TMP/cls_c" "$DIR/c/hwtest.c" $OBJS \
    "$B/game/libgamemain.a" "$B/game/libgame.a" "$B/ui/classic/libuiclassic.a" \
    "$B/game/libgame.a" "$B/ui/classic/libuiclassic.a" "$B/os/unix/libos.a" -lm
# the port: built twice in an empty cache, the first build timed
mkdir "$TMP/build"
t0=$(date +%s.%N)
(cd "$TMP/build" && "$ATMOS" --emit=exe:"$TMP/cls_atm" "$DIR/classic.atm" > /dev/null 2>&1)
t1=$(date +%s.%N)
(cd "$TMP/build" && "$ATMOS" --emit=exe:"$TMP/cmd_atm" "$DIR/../src/main.atm" > /dev/null 2>&1)
t2=$(date +%s.%N)
cp "$DIR/../c/build-native/src/1oom_cmdline" "$TMP/cmd_c"
echo "build of the port (empty cache, then the cache of the first): classic $(echo "$t1 - $t0" | bc) s, cmdline $(echo "$t2 - $t1" | bc) s"
echo "size: $(stat -c %s "$TMP/cls_c") $(stat -c %s "$TMP/cls_atm") (classic C, port); $(stat -c %s "$TMP/cmd_c") $(stat -c %s "$TMP/cmd_atm") (cmdline C, port)"
python3 -I - "$TMP" "$DATA" "$N" "$DIR/cmdline/turns60.txt" "$@" <<'PY'
import os, sys, time, shutil, subprocess
tmp, data, n = sys.argv[1], sys.argv[2], int(sys.argv[3])
cmd_case, cases = sys.argv[4], sys.argv[5:]

def run(exe, case):
    lines = open(case, encoding='latin-1').read().splitlines(True)
    opts = lines[0].split()
    inp = ''.join(lines[1:]).encode('latin-1')
    best = None
    for _ in range(n):
        u = os.path.join(tmp, 'u')
        shutil.rmtree(u, ignore_errors=True)
        os.mkdir(u)
        rd, wr = os.pipe()
        out = open(os.path.join(tmp, 'out'), 'wb')
        t0 = time.monotonic()
        pid = os.fork()
        if pid == 0:
            os.chdir(u)
            os.dup2(rd, 0); os.dup2(out.fileno(), 1); os.dup2(out.fileno(), 2)
            os.close(wr)
            os.execv(exe, [exe, '-data', data, '-user', '.'] + opts)
        os.close(rd)
        os.write(wr, inp)
        os.close(wr)
        _, st, ru = os.wait4(pid, 0)
        wall = time.monotonic() - t0
        out.close()
        frames = sum(1 for l in open(os.path.join(tmp, 'out'), 'rb') if l.startswith((b'frame', b'front')))
        r = (ru.ru_utime + ru.ru_stime, ru.ru_maxrss, wall, frames)
        if best is None or r[0] < best[0]:
            best = r
    return best

def row(name, c, a):
    cpu = a[0] / c[0] if c[0] > 0 else float('nan')
    mem = a[1] / c[1]
    s = f"| {name} | {c[0]:.2f} | {a[0]:.2f} | {cpu:.1f} | {c[1]//1024} | {a[1]//1024} | {mem:.1f} |"
    if c[3]:
        s += f" {c[3]} | {1000*c[0]/c[3]:.2f} | {1000*a[0]/a[3]:.2f} |"
    else:
        s += " | | |"
    print(s)

print("| run | CPU C (s) | CPU port (s) | port/C | RSS C (MB) | RSS port (MB) | port/C | frames | ms/frame C | ms/frame port |")
print("|---|---|---|---|---|---|---|---|---|---|")
row('cmdline turns60', run(os.path.join(tmp, 'cmd_c'), cmd_case), run(os.path.join(tmp, 'cmd_atm'), cmd_case))
for case in cases:
    name = 'classic ' + os.path.basename(case)[:-4]
    row(name, run(os.path.join(tmp, 'cls_c'), case), run(os.path.join(tmp, 'cls_atm'), case))
PY
