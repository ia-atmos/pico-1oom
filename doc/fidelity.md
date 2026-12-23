# Fidelity

The port is one to one: each check runs the C of 1oom (`c/`, built as
in the README) and the port on the same input, and compares their output
byte by byte (`tst/all.sh`). The LBX files of MOO1 are the user's own
copy, never in the repository.

## The checks

| Check | What runs on both sides | Last result |
|---|---|---|
| `util_math`, `rnd` | the functions, on generated arguments | 15000 and 10008 lines identical |
| `game_str`, `game_num`, `game_shiptech`, `game_shipdesign` | the tables of the game | identical |
| `lbx` | the reading of every LBX file | 1025 lines identical |
| `gfx`, `gfxaux` | every palette, image and font, drawn into a buffer of 320x200 | 11748 and 11837 lines identical |
| `game_new` | new games from many options and seeds, each saved | 336 games, 0 failed |
| `game_aux` | the tables of the LBX files of the logic, the distances of the stars of the saves | 7088 lines identical |
| `save` | each save of the C written back byte by byte, and read field by field | 109 saves, 0 failed |
| `state` | operations of the logic on each save (the turn among them), the whole state after each group | 2943 runs, 0 failed |
| `moo13` | each save made a save of MOO1 v1.3 by the C, loaded by both, the state compared | 110 saves, 0 failed |
| `cmdline` | the text interface: sessions of scripted input | 31 sessions, 0 failed |
| `classic` | the interface of 1993 on a test hardware: each frame shown (a sum of its pixels and of its palette), sessions of scripted input | 46 sessions, 0 failed |
| `pico` | the interface of 1993 over pico on Xvfb: no error, the screen changes | passed |

The last full run (all of them, plain and under ASAN) was on `c4260c2` (2026-12-23, lang `f21b38c7`);
the `classic` check runs after each commit of the interface. The saves
are 109 written by the C (4 new games, a save a year, `-yearsave`).

## Known differences

None in the cases. What is left out of the port is listed, not
different:

- the sound of the hardware of pico (the conversion of VOC and XMI is
  not ported; skipped, the author's choice, #113);
- `-uiscale` (scale 1 only; #50 of the TODO);
- the screens of the interface of 1993 with no case yet (a case needs a
  scenario of the game that reaches them): the ground combat, the
  bombing, the endings, the sabotage and the stolen tech, the fleet of
  an enemy in orbit, a battle between two humans of one computer, the
  pages of the lists of the design (but the weapons', `design-pages`);
- the exit code of a fatal error: 130 in C (`raise(SIGINT)`), 1 in the
  port, the same message (`doc/doubts.md`, 11);
- the defects of C that the port fixes (#26 of the TODO): reads out of
  bounds and undefined behaviour, never a rule of the game.
