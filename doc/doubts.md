# Doubts

The general review of 2026-12-19 (the author through `atmos`: migrate to
lang main, review against `PORTS.md` section 0, review against
`IDIOMS.md`), done without asking the author: each doubt decided on the
conservative side. What, the options, the choice, why.

## 1. The seven screens reworked on 2026-12-17 (the question 1/2 left open)

- What: the fleet, the planets, the design, `SelectFromList4`,
  `TextEdit`, the main menu and newtech lost their flags with step tasks
  and parameters, before the rule of section 0; the author had not
  answered whether to redo them.
- Options: (1) redo them with labels, nesting and events; (2) keep them.
- Choice: (1), as the request of the review says ("your 7 screens are the
  obvious candidates").
- Why: the review asks for it; each is checked by the oracle of the
  interface of 1993, frame by frame.

## 2. The flags of the game data

- What: `game/` has many `flag_*` fields (`flag_have_scan`,
  `flag_rebel`, ...).
- Options: rewrite them as labels; keep them.
- Choice: keep the fields of the state of the game (`struct game_s` and
  what a save keeps); review only the control state (phases, modes,
  orders) of the code that runs in time.
- Why: they are data, saved and read by the saves and compared by the
  oracles (`save`, `state`, `moo13`); section 0 says a field that is data
  in itself stays.

## 3. A held key on pico (env-pico `b68fc365`, #111)

- What: env-pico no longer repeats a held key (one `:key.dn` a press);
  1oom with SDL2 repeats it, so a held Backspace or arrow in a text entry
  of the port on pico acts once, and on the C many times.
- Options: emulate the repeat in `hwpico.atm` (a task per held key with
  the delays of SDL); accept the change.
- Choice: accept it, keep `hwpico.atm` as it is.
- Why: the oracles of the interface (`tst/classic.sh`) run on the test
  hardware, not on pico, and stay identical; the repeat is the
  environment's decision (atmos#226, the author's "B"); emulating it would
  be a new timing not in the oracle.

## 4. A phase read by the draw callback (the landing, and others)

- What: `uilanding` keeps `d.landed` and `d.walk`, phases of the task
  `Descent` that the draw callback reads. Section 0 says to read them as
  labels (`descent ?? ::walk::`), but the callback of uiobj is module
  state, and its data cannot hold the task: `d.descent = descent` fails
  with `invalid escape : task pinned at ...` (pinned or not).
- Options: (1) the draw moved into the tasks of the phases (a task per
  thing drawn, IDIOMS "what is visible while something lives is a task
  spawned by it"), which changes the drawing model of the whole interface
  (the C's callback that redraws the screen at each wait); (2) keep the
  fields, written by `Descent` where its phases change.
- Choice: (2), the fields stay, written at the phase changes only.
- Why: (1) is a rewrite of the drawing of every screen, not of one state
  machine, and the frames must stay those of C. The same limit keeps
  `the_bt` (the battle) a table of its module. A language proposal, sent
  to `atmos`: a callback (or a context) given to the input with its data,
  so that the data of a draw can live in a shorter block than the module.

## 5. The data of a battle (`battle_s`)

- What: `game_battle.atm` keeps the C struct of a battle with fields
  that steer it (`turn_done`, `has_attacked`, `autoresolve`,
  `flag_human`, `flag_auto`), read by the AI and by both interfaces.
- Options: rewrite the battle as phases of tasks reading labels; keep
  the struct.
- Choice: keep it; the loop of the battle is already a set of tasks
  (`WithHuman`, `Attack`, ... #109), and these fields are its data as C
  has them.
- Why: three oracles (state, moo13, classic) read the battle turn by
  turn, the AI included; and `the_bt` cannot leave its module (4).

## 6. A label after a declaration

- What: a label cannot follow a declaration in its block (`invalid label
  : unexpected declaration before it`), so the phases of the planets, the
  design, the text edit and the list sit in a `do { }` of their own.
- Choice: the extra `do`; noted for `atmos`, not a defect.

## 7. The SHOULD entries of IDIOMS.md

- Done: membership in a literal set with `is.in` (8 places).
- Not done, kept as C: the drawing in `spawn { }` per thing drawn and
  one task per key (the interface draws by the callback of uiobj, as C;
  see 4); the rest have no site in the port (tags in texts, ...).

## 8. Texts from outside after sub (lang ef4df164, group 2)

- What: `??` compares texts by content again, so the 36 `is.deep` of the
  migration (1) went back to `??`, as the port had them. The 15 that
  compare a word with a literal are hits of `tag-not-string`: the words
  of the command line (`argv ?? ("s")`, `args@2 ?? ("new")`), of the
  script of `tst/hwtest` (`cmd ?? ("key")`, `ws@i ?? ("shift")`) and the
  prefix of a printed label in `tst/state`.
- Options: turn each word into a tag where it is read
  (`to.tag(w, :name)`, which raises on a word that is no name); keep the
  text, with `;; idiom-ok tag-not-string: <reason>`.
- Choice: keep the text, with the opt-out. These are the stated exception
  (text read from outside); C compares them with `strcmp`; a tag would
  change what an unknown word does.
- `is.in` (26 hits: the 18 of the order and the 8 of 7): one changed.
  `handle_bottom` of the star map asked `is.in(v, bottom)`, and the bar
  has `:design`; the ships screen gives `:design [i=1]` for a design, and
  now `:design [i=1] ?? :design`, so a click on a design opened the design
  screen (classic `ships` differed at frame 147; found by bisecting lang
  to d2ad85ea). Fix: `(type(v) == :tag) && is.in(v, bottom)`. My first
  reading of the hits had missed it (I read only the lists, not that a
  value can be a tagged table). The other lists share no tag with a
  tagged value of their screen; the events of pico are exactly
  `:mouse.motion`, `:mouse.button.dn` and `:mouse.button.up`.
- `iter.min` (3): over key codes, which are numbers. No `<` between tags or texts and no
  `vector.sort` in the port; `monitor`/`share`: none.

## 9. The index step (lang branch `index`, atmos-index step 2)

- What: `lang/etc/mig-index.py` rewrote the `.atm` of `src` and `tst`
  (index 10510, key 0, call 3, unknown 0); 9 comments kept `x@i` and were
  fixed by hand. Left: `tools/*.py`, whose Python strings write Atmos with
  `@`, and the Markdown of `doc/` and `.claude/`.
- Options: rewrite the generators to `[...]`; leave them.
- Choice: leave them. They are converters run once (their outputs were
  edited by hand since, migrations included), and no check runs them; the
  docs are history.

## 10. Getters of module vars (atmos-review, author's decision 2026-12-21)

- What: state that other code reads goes in a shared table, not in a
  `var` that a lambda (`get_x = \{ x }`) exposes. Reviewed the ~30 hits
  listed by atmos-review.
- Changed:
  - `lbxfont.get_current_{fontnum,fonta2,fonta2b,fonta4}` (4): plain vars
    set by `select`. Now `pin current = [fontnum, fonta2, fonta2b, fonta4]`,
    exported as `lbxfont.current`; readers read `lbxfont.current.fontnum`.
  - `kbd.get_mod` (1): read `st.mod` of the pinned `st`. Now `st` is
    exported and the reader reads `kbd.st.mod`.
- Kept:
  - `video.get_buf`, `video.get_buf_front`: they compute (pick a buffer
    by `bufi`, the front one by `bit.xor`); `draw_buf` swaps them.
  - `lbxfont.get_gap_w`, `get_gap_h`, `get_height`, `get_char_w`: they
    read or compute from the loaded font data `fd`, swapped per font.
  - `hw.*` stubs (`\{ nil }`, `\{ true }`, `\{ 0 }`) and
    `set hw.get_time_us = ...` in `tst/hwtest.atm`: hooks the hardware or
    a test replaces.
  - `video.show`, `refresh_palette`, `uicursor.init`,
    `uimainmenu.extra_toggle_preset`, `hw_opt_menu_make_page_video`:
    hooks (stubs) set elsewhere.
  - `uiintro` `sound = \{ nil }`, `delay = \{ 3 }`: per-step callbacks of
    a table of steps, constants for these steps.
  - `cfg` `cond = \{ ui.use_audio }`: a condition evaluated when the menu
    is shown (C passes a function); it already reads a table field.
  - `game_shiptech` `nameptr`/`extratextptr`: they stand for C's
    `char const * const *`, read later, when the strings are loaded; they
    already read fields of the `strings` table.
- Choice: change only the plain getters of vars; the rest computes or is
  a hook.

## 11. The exit code of a fatal error (author's decision 2026-12-23)

- What: `log_fatal_and_die` of the C prints the message, then
  `raise(SIGINT)`: the program ends with 130 for the shell (seen with
  `-load no-such-save`). `log.fatal_and_die` of the port prints the same
  message and ends with 1.
- Options: keep 1; end with 130.
- Choice: keep 1, the plain code of a failure (`EXIT_FAILURE`, which the C
  gives too when the signal is ignored). No test compares it.
