# The port and the compiler of Atmos

What porting 1oom taught about the language and its compiler
(`ia-atmos/lang`): the changes of the language the port went through,
the gaps it met, and what worked. The details are in
`.claude/plans/TODO.md` (the `#N` items) and in the messages to
`atmos-lang`; the numbers of cost are in [bench.md](bench.md).

## The changes of the language the port went through

Each was relayed by `atmos` or `atmos-lang`, done in one commit, and
checked by every oracle, plain and under ASAN.

| item | lang | the change | in the port |
|---|---|---|---|
| #34 | (2026-11-26) | an index with a plain name, number or tag without parentheses (`t@k`, `t@0`, `t@:x`) | 4971 sites |
| #27 | — | the conversions to the widths of C go, but at the borders | 759 of 1012 removed; 2 bugs of the C of 1oom found (`MAX(int, uint32_t)`, a negative space through a `uint16_t`) |
| #36 | `3e5cbef` | every `include` a closed module: `val x = import "x.atm"`, an export table, no cycles | all modules |
| #38 | `56abc1b` | a name declared once in a block and the blocks inside it (the runtime's names too) | 31 renames in 15 files |
| #39 | `a6088c8` | the ceiling of `pin` between modules | (a) works; (b) an error now, as documented |
| #44 | `cdb27c3e` | standard modules by `import`; strings are bytes; `type(v) ?? :tag`; ranges exclude their end | 90 loops, keys of fields as tags |
| #47 | `7a60287b` | `string.format` → `to.stringf` | 757 calls in 43 files (lang's script) |
| #48 | `25166829` | rule U (reach): a name used before its declaration; `share`, `lock` reserved | 3 sites |
| #52 | `15a2b867` | `*"..."` an error; a mutable string is `data.copy("...")` | 5 sites |
| #68 | `bbd3fa98` | no bitwise operators: the module `bit` | 530 operators in 54 files (lang's script) |
| #110 | `a18129be` | the events: `pub` and `t.ret` gone; `await T()` gives the value only | 93 sites `.pub` → `.obj`; 2 `t.ret` read by awaiting the ended task |
| #112 | `2bbc8ab6` | `pub` is the self reference in a task; `task` only the keyword | 55 sites `task.obj` → `pub.obj` |

None changed a frame or a save: the oracles stayed identical each time.

## Gaps met

- **Records** (#41): the fields a save keeps are lists of strings; a typo
  copies `nil` silently. A record type (fields declared once, checked)
  would catch it.
- **Integers of fixed width** (#43): the generator of MOO1 (`rnd.atm`) and
  the bytes of the LBX and the saves of MOO1 v1.3 mask each value by hand
  (`ctypes.u16(...)`); fixed-width integers or wrapping operators would
  say it.
- **The data of a callback escapes** (#91, #99): the draw callback of
  uiobj is module state, so the data it draws cannot be pinned in a
  shorter block. Consequences: the order of two calls is forced by the
  escape rule (#99); screens copy what they draw (#91); the battle stays
  a pinned table of its module (`the_bt`): pinned in `handle_all`, the
  classic battle fails with `invalid escape : table pinned at
  game_battle.atm`. A callback given to the input, or a context, would
  let these go.
- **A task gives one value**: two results ride in a table (`[r = ...,
  cur = ...]` in `SelectFromList4`).
- **No `await` in the middle of an expression** (IDIOMS): a choice of an
  object is a task of its own (`uiwidget.Choice`, 79 sites).
- **Build time** (#10): 50 to 70 s for a program of the port from an
  empty cache (the generated C of the tables), see bench.md.
- **Concurrent builds**: two builds in one directory shared the cache
  `build/<hash>` and broke each other (a link without its objects, or a
  module left `nil` at its start under ASAN). Reported; lang `a782c5fc`
  locks the cache.
- **Speed**: 55 to 97 times the CPU of the C; by callgrind the runtime's
  own `a_index`, `a_clrs` (the locals cleared at each call) and `a_set`
  take a quarter of the time of the logic. Enough for the game: a frame
  takes 9 to 12 ms against a wait of 55 to 220 ms.

## What worked

- **Screens as tasks** (#65): each `ui.*` the logic calls spawns the task
  of its screen and runs it; the logic stays in functions. The loops that
  wait in the logic (battle, audience, the move of the ships) became
  tasks as well (#109).
- **Objects as tasks in pools** (#79, #80): each object of a frame a task
  in `pin objs = tasks()` with its meaning in `pub.obj`; the input walks
  the pools in spawn order, which is the order of C; the screen matches on
  the meaning. No ids, no table cleared: the pool ends with the frame.
- **Loop values** (`break(v)`, `until c, v`): the results and the
  `done`/`leave` flags of C became the value of the loop (doc/state.md,
  P1 and P2).
- **Phases** for modes that switch once (the scrap of the fleet, the
  transfer of the planets, the name of a design, the first key of a text
  edit): the same step task run with a parameter, until the switch, then
  again.
- **`abort` of a pool and spawn again into it**: the objects of a screen
  made again in place (the design, a list's page), as `uiobj_table_clear`.
- **`await` of an ended task gives its value at once**: a function reads
  the value of a task that ended without `t.ret` (`uiobj.run`).
