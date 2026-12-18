# The cost of the port against the C

Measured by `tst/bench.sh` (2026-12-18): the same runs fed the same input,
each the best of 3, on a container of 4 cores (Intel Xeon at 2.30GHz), gcc
13.3, lang `d31aed06`, master `35133a4`.

- The C: 1oom as its Makefile builds it (`-O3`); for the interface of 1993
  its libraries with the test hardware of `tst/c/hwtest.c` (`-O1`), as the
  oracle of `tst/classic.sh`.
- The port: as the compiler builds it (`cc -O1`), plain (no ASAN).
- `cmdline turns60`: `tst/cmdline/turns60.txt`, a new game and 60 turns
  of the logic with the textual interface (`src/main.atm`).
- `classic ...`: sessions of `tst/classic/` on the test hardware (no
  display, no waits: each frame is drawn as fast as it can be).

| run | CPU C (s) | CPU port (s) | port/C | RSS C (MB) | RSS port (MB) | port/C | frames | ms/frame C | ms/frame port |
|---|---|---|---|---|---|---|---|---|---|
| cmdline turns60 | 0.01 | 1.17 | 96 | 8 | 33 | 3.8 | | | |
| classic turns-research | 0.41 | 39.54 | 97 | 8 | 95 | 10.9 | 3416 | 0.12 | 11.57 |
| classic battle | 0.13 | 11.78 | 90 | 8 | 65 | 7.5 | 1258 | 0.10 | 9.36 |
| classic starmap-idle | 0.02 | 1.32 | 55 | 8 | 66 | 7.6 | 130 | 0.18 | 10.18 |
| classic design | 0.06 | 4.53 | 74 | 8 | 66 | 7.6 | 490 | 0.12 | 9.25 |

The build of the port from an empty cache: 71 s (the interface of 1993),
then 51 s for `src/main.atm` with the cache of the first. The binaries:
21 MB against 4.9 MB (classic), 15 MB against 3.4 MB (cmdline).

## What it means

- **CPU: 55 to 97 times the C.** The algorithms are those of C, line for
  line; the cost is that of each operation of Atmos (a value with its type,
  a table for each array, a call through the runtime).
- **Memory: 4 to 11 times**, at most 95 MB.
- **Real time: enough.** A frame of MOO1 waits 1 to 4 ticks of 1/18.2 s
  (55 to 220 ms, `uidelay`); the port draws one in 9 to 12 ms here, so
  the game runs at the speed of the C, with the same frames.

## Where the time goes (callgrind)

Profiled with symbols (`cc -g` through a `.cfg` beside a copy of the
program), counting instructions.

- `cmdline turns60` (15.5 G instructions): the primitives of the runtime
  take the most by themselves: `a_index` 11%, `a_clrs` (the locals cleared
  at each call) 9%, `a_set` 7.5%, `probe` (the hash of tables) 3.7%,
  `a_call` 3.4%. In the program: `check_coord_is_visible` and
  `update_visibility` of `game_misc` (40% with what they call: for every
  fleet, transport and player, every planet), `dist_fast` of `util_math`
  (15%), the copy of the save for the undo (`game_save`, 10%).
- `classic starmap-idle` (20.9 G instructions, 130 frames): 39% is
  `lbxpal.build_colortables` (24 tables of 256 colours, each the nearest of
  256: 1.5 million steps, at each new palette: the new game and the star
  map here); the draws of the star map and of the gfx (`lbxgfx`,
  `video`) most of the rest.

Both are findings for the compiler (`a_clrs` and the indexing of arrays of
numbers); the port does not change its algorithms for speed (fidelity
first).

## Run again

    ATMOS=path/to/atmos sh tst/bench.sh DATADIR [N] [CASE...]
