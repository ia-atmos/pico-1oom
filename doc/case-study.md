# Case study: porting 1oom to Atmos

1oom is a reproduction in C of Master of Orion (1993): about 70 thousand
lines, a game logic of turns, an AI, a text interface and the interface
of 1993 drawn into a screen of 320x200 with a palette. This repository
ports it to Atmos, a language of structured concurrency (tasks, events,
pools of tasks, lexical lifetimes), made with AI, from November to
December 2026, while the language itself was changing.

The question was twofold: can a program of this size move to Atmos one
to one, every frame and every save the same as the C; and does Atmos
make its interactive part (the screens) simpler than C made it.

## The method: the C as the oracle

The C of 1oom is kept in `c/` and is the oracle of every check
([fidelity.md](fidelity.md)). Each check feeds the same input to both
and compares their output byte by byte: the tables of the game, every
image and font drawn, 336 new games, 109 saves written back and read,
2834 operations of the logic (the turn among them) on those saves, 110
saves of MOO1 v1.3, 31 sessions of the text interface, and 45 sessions of
the interface of 1993 on a test hardware written in C (a fake clock,
scripted input, a sum of each frame's pixels and palette).

The port went in steps: the base and the tables, the saves, the logic of
the game and its turn, the AI, the text interface, then the interface of
1993 (the drawing library, the screens, the hardware of pico). Each step
was merged only with its oracle identical, plain and under ASAN.

Three rules came from the author along the way:

- fidelity is what can be observed while the program runs, not the
  shape of the code nor its file formats (the config and the saves of the
  port are tables of Atmos);
- the defects of the C (reads out of bounds, undefined behaviour) are
  fixed on both sides, marked `PICO-1OOM FIX`, never a rule of the game;
- the screens are tasks, not the state variables of C ("State variables
  must go!!!").

## The result

| | Atmos / C, lines of code ([loc.md](loc.md)) |
|---|---|
| the logic of the game | 1.01 |
| the text interface | 0.87 |
| the interface of 1993 | 0.74 |

Every check identical; the program runs over pico (SDL) with the same
frames as the C. The sound on pico is left out (the author's choice).

The logic is the same size: it is a translation, loops over arrays of
numbers, and Atmos says it as C does. The interface of 1993 is a quarter
smaller, and that is where the language mattered.

## The interface: from flags to tasks

The C of the screens is a loop per screen with its state in variables:
`flag_done`, the result of the screen, the counters of animations, the
"first time" flags, the object of the last frame, a table of objects
cleared and filled each frame. [state.md](state.md) lists them: 72 kinds
in `ui/classic`, 46 removed, 26 left with their reasons.

What removed them:

- **A screen is a task.** The logic calls a function of the interface,
  which spawns the task of the screen and runs it until it ends; its
  result is the task's value.
- **The objects of a frame are tasks in a pool** declared in the loop:
  each knows what it means (`pub.obj`), the input walks the pools in the
  order of spawning, which is the order of C, and the screen matches on
  the meaning. The pool ends with the frame: no ids, no table to clear.
- **The loop has a value.** `break(v)` and `until c, v` replace the
  `done` flags and the results kept in variables.
- **Phases.** A mode that switches once (the scrap of the fleet, the
  transfer of the planets, the name of a design) is the same step run
  with a parameter until it switches, then again. A first-time flag is
  the first iteration peeled out of the loop.
- **Waiting loops of the logic as tasks.** The battle, the audience and
  the move of the ships wait for the player inside the logic; they became
  tasks, so their screens are tasks too.

What is left is mostly drawn state: the counters of animations read by
the draw callback, and modes the draw shows. The callback of the
hardware is module state, so what it draws cannot live in a shorter
block (an escape); this is the main gap the port found in the language
([compiler.md](compiler.md)).

## The language moved under the port

Twelve changes of Atmos reached the port during the work (the syntax of
indexing, closed modules, strings as bytes, `to.stringf`, the module
`bit`, the events, `pub`), from 3 to 4971 sites each. Each was one
commit, with its oracles identical; three were done by scripts of the
language itself. A port with a complete oracle made those changes cheap:
the checks said at once whether a rewrite kept the game.

## The cost

The port takes 55 to 97 times the CPU of the C and 4 to 11 times its
memory ([bench.md](bench.md)). It is enough: a frame takes 9 to 12 ms
where MOO1 waits 55 to 220 ms between frames. The profile points at the
runtime (the indexing of tables, the locals cleared at each call), not at
the port's algorithms, which are those of C.

## Lessons

- An oracle that compares every frame and every save is what makes a
  one-to-one port, and the changes of a moving language, possible.
- The logic of a game ports line for line; the gain of Atmos is in the
  interactive part, where tasks, pools and loop values replace the flags
  and tables of C.
- What stays as state is what the draw reads. A drawing model where each
  thing drawn is a task, or a callback given its data with the input,
  would remove most of it.
- Speed is not a problem for a game of this kind; memory and build time
  are noticeable (95 MB, 50 to 70 s from an empty cache).
