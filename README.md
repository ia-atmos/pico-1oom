> **This repository is not 1oom.** It is a port of 1oom to the
> [Atmos](https://github.com/ia-atmos/lang) language, **made with AI**, and it
> is **not affiliated with the 1oom project**. 1oom prohibits AI-generated
> code: nothing from this repository may be submitted to it (no pull request,
> no issue, no patch). The port is a derivative work of 1oom and is distributed
> under the same license, the GNU GPL version 2 (see [COPYING](COPYING)).

pico-1oom
=========

A port of [1oom](https://github.com/1oom-fork/1oom), a reproduction of the
DOS game Master of Orion (1993), to Atmos. Faithful to the behaviour that
can be observed while the program runs: the same game, turn by turn, as
the C; not to the shape of the C, nor to its file formats.

- [`c/`](c/): the original C of 1oom, at the commit the port starts from
  (`42e9c0b`). It is the oracle of the port. Its bugs of safety and of the
  language (reads out of bounds, undefined behaviour, ...) are fixed here,
  for the checks only, each marked `PICO-1OOM FIX` (`git grep`); the port
  does the correct thing. Nothing goes to the 1oom project. Its readme is
  [`c/README.md`](c/README.md).
- [`src/`](src/): the port. Each file is a module of Atmos
  (`val techs = import "game_tech.atm"`, then `techs.start_next(...)`),
  which ends with the table of what it exports; most come from a file of
  `c/src/` (`game_tech.c` is `game_tech.atm`).
- [`tst/`](tst/): the checks against the C.
- [`tools/`](tools/): the converters of the tables of the C, and the
  conversion of the port to modules (`modules.py`).

How the C becomes Atmos:

- The state of the game (`struct game_s`) is a tree of Atmos tables, made by
  `game_s()` in `src/game/game.atm`, with every field of C. A field keeps
  the value that the game needs; a `bool` is an Atmos boolean; an array of
  C is a vector from index 0.
- The numbers and the options of the game are tables (`numbers`,
  `game_opt`), and so are the hooks of the interface (`ui`), which
  `src/ui/cmdline/` fills.
- A C test of an integer is written out: `if (x)` becomes `if x != 0`, since
  `0` is true in Atmos.
- The config file is a table of Atmos, read with `data.load`.
- The saves are tables of Atmos too (`1oom_saveN.atm`, written with
  `data.dump`): they keep what the saves of the C keep, and a load sets the
  rest as the C does. The saves of the C are read only by the checks
  (`tst/save_bin.atm`), and the port still loads the saves of MOO1 v1.3
  (`SAVEn.GAM`).

The game needs the LBX files of Master of Orion v1.3, from an original copy
that one must own (checksums in [`c/doc/lbxmd5.txt`](c/doc/lbxmd5.txt)).
They are not distributed here.

Building the oracle (the textual interface, with no screen):

    cd c
    autoreconf -fi
    mkdir build-native && cd build-native
    ../configure --disable-uiclassic --disable-hwsdl2 --disable-hwsdl1 \
        --disable-hwalleg4 --without-readline --without-samplerate
    make
    ./src/1oom_cmdline -data PATH_TO_LBX -new 300:0:0:12345

Running the port (needs the compiler of Atmos, `ia-atmos/lang` at
main `362e041a` (texts compare by content with `??`; `await ... until c`; `t[i]`; pool order), and
`ia-atmos/env-posix` at `a2a579b` or later, cloned beside this
repository, as `../env-posix`; the port uses no environment of Atmos):

    atmos src/main -data PATH_TO_LBX -new 300:0:0:12345

The interface of 1993 over pico (step g3) needs, besides, `ia-atmos/env-pico`
at main `de2c6d7f` cloned beside this repository (`../env-pico`), and
the SDL2 development files it names (SDL2, ttf, image, mixer, gfx):

    atmos --emit=exe:1oom src/1oom_pico.atm
    ./1oom -data PATH_TO_LBX

`tst/pico.sh PATH_TO_LBX` tries it with no screen (Xvfb, xdotool).

The interface of 1993 (step g, in course) is checked on a test hardware
of the C, linked with a build of the classic interface (needs the SDL2
development files, for the build only):

    mkdir build-classic && cd build-classic
    ../configure --disable-hwsdl1 --disable-hwalleg4 --without-readline \
        --without-samplerate
    make

Checking the port against the C (needs the compiler of Atmos,
`ia-atmos/lang`, the C built as above, and saves written by the C):

    ATMOS=PATH_TO/atmos tst/all.sh PATH_TO_LBX SAVE...

Each check builds a small C program over the original sources (in
`tst/c/`, not part of the port) and compares its output with the same
program in Atmos. Some tables are converted from the C by the scripts in
`tools/`, which also write their checks.
