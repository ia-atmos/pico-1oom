# Size

The port against the C of 1oom it starts from (`c/`), in lines, at the
commit `21f2ad5` (2026-12-17). "Code" leaves out blank lines and lines
that are only a comment (`;;` in Atmos; `//`, `/*` and `*` in C); the C
counts its `.c` and its `.h`.

| Part | Atmos, all | Atmos, code | C, all | C, code | Code, Atmos / C |
|---|---|---|---|---|---|
| The logic of the game (`game/`) | 28447 | 26698 | 28016 | 26330 | 1.01 |
| The text interface (`ui/cmdline/`) | 5214 | 4781 | 6095 | 5512 | 0.87 |
| The interface of 1993 (`ui/classic/`) | 18623 | 16808 | 24673 | 22616 | 0.74 |
| The base (`src/*.atm`, `hw/`; `c/src/*.c`, `*.h`) | 5621 | — | 14067 | — | — |

The base of the C also holds tools and formats that the port does not
have (the editors and viewers of LBX and PBX, `saveconv`, `gfxconv`,
the formats of music, sounds and pictures, the fonts of 8x8), so it is
not compared.

C left in the port: one native expression, the clock of the hardware
"nop" (`src/hw/nop/hwnop.atm`, class "binding of a C library" of
section 6 of `PORTS.md`).
