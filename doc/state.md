# State variables

The state variables left in the port, against `PORTS.md` of lang
(section 2): a `var`, a field of a table or a module variable that is
only read by an `if`, a `match`, an `until` or a `while` to decide what
to do next. The port is one to one (fidelity first): a removal keeps the
order of the draws, the reads of input, the waits and the random draws
of the C, and every oracle stays identical.

Scope: the interface of 1993 (`src/ui/classic`), the part written as
tasks. The game logic (`src/game`) is still functions, as in C; its
state is listed only where the interface depends on it.

Classes: **CF** control flag, **ME** mode, **PC** counter of a period,
**CA** change of action, **SM** state of a module shared between
calls. Difficulty: **E** easy, **M** medium, **H** hard (needs the
game loop as tasks).

Status: **left** (with what would remove it), **removed** (with its
commit), **asked** (a question to the author), **kept** (data, with
the reason).

## Patterns

- **P1, `leave` / `done`**: set in several branches, tested by
  `until leave` before the drawing part of the frame. Removed by
  `break` in each branch, when the code after the branch is proven to
  have no effect.
- **P2, a result held across the end of the frame** (`bomb`, `opts`,
  `accept`, `focus`, `ret`): the value is decided at the input, the
  screen ends after the draw and the delay. Removed by `break(value)`.
- **P3, what the objects of the last frame were** (`with_accept`,
  `with_finished`, `view_star`): C's `oi_x != UIOBJI_INVALID`. Removed
  by the meaning of the object.
- **P4, a "first time" flag** (`copied`, `first`, `fade`, `fadein`,
  `first_page`, `refresh`, `flag_pal`, `flag_copybuf`): removed by
  taking the first iteration out of the loop.
- **P5, `tail`**: a loop rotated so that a sub-screen rebuilds the
  objects in the middle of a frame. Removed by two awaits (the end of
  the frame, then the input) with the rebuild between them.
- **P6, counters of an animation inside a draw callback**: sprite
  state and periods. The callback also runs inside the waits and the
  clicks of the widgets, so a task per animation must step exactly as
  often. Hard.

## The interface (`src/ui/classic`)

### The loop of a turn

| Where | Name | Class | Removal | Diff. | Status |
|---|---|---|---|---|---|
| uidefs, uigame | `ui_data.ui_main_loop_action` | CA, SM | each screen returns the next one (the star map screens keep it in `d.next`, which their draws read); the turn keeps the current screen in a local | M | removed |
| uidefs, uispecs | `ui_main_loop_action_prev/_next` | CA (continuation) | `:mustscrap [i, back]`, the screen to come back to in the action | M | removed |
| uidefs, uigame, uispecs | `flag_scrap_for_new_design` | ME | a parameter of `Specs` and `MustScrap` | E | removed `21f2ad5` |
| uigame | `opponi`, `scrapi` | CA | in the action (`:audience [opp]`, `:mustscrap [i]`) | M | removed |
| uidefs, uinews, uigame | `ui_data.news.flag_also` | CF, SM | the news of a turn as a session task, living across the calls of the logic (#109) | H | removed (the news session) |

### The star map and its screens

| Where | Name | Class | Removal | Diff. | Status |
|---|---|---|---|---|---|
| uistarmap | `leave` | CF (P1) | `break` per branch | M | removed |
| uistarmap | `with_finished`, `view_star` | CF (P3) | computed at the input (nothing changes them since the frame) | M | removed |
| enroute, orbit_own, reloc, trans, transport, orbit_en, ships | `leave`, `with_accept` | CF (P1, P3) | `break` per branch; `acceptable()` computed when it is needed | M | removed |
| uistarmap_transport | `d.ts.in_frange` | CF, written by the draw | a pure function, as in uistarmap_enroute | E | removed `21f2ad5` |
| uistarmap_trans | `d.tr.other` | ME, drawn | a phase before and after the first choice | M | left: the draw of each frame reads it (as `d.cursor_mode`) |
| uistarmap_trans | `d.tr.blink` | PC (P6) | a task of the blink | H | left |
| uistarmap_common | `d.anim_delay`, `sm.line_anim_phase` | PC (P6) | a task per animation | H | left |
| uistarmap_common | `done` (names), `changed` (scroll) | CF | an `ifs` that gives the value | E | removed `21f2ad5` |
| uidefs | `sm.frame_ship`, `frame_scanner`, `scanner_delay`, `stars_xoff*` | PC (P6) | tasks | H | left |
| uidefs | `sm.flag_show_grid`, `flag_show_own_routes`, `star_text_type` | a view option of the player | — | — | kept: data |

### Design, lists and the input

| Where | Name | Class | Removal | Diff. | Status |
|---|---|---|---|---|---|
| uidesign | `flag_ret` | P2 | the value of the frames (`:cancel`, `:build`) | E | removed |
| uidesign | `flag_name` | ME | two phases (`Frames` with `named`) | M | removed |
| uidesign | `copied`, `tail`, `done`, `sel` | P4, P5, P1, CA | the first frame peeled (`copy`); the list awaited at the choice (`abort objs`, then made again); the value of a step | M | removed |
| uiwidget TextEdit | `flag_mouse_button`, `flag_quit` | CF | the end as the value of the keys (`:return`, `:esc`, `:mouse`) | M | removed |
| uiwidget TextEdit | `flag_got_first` | ME | two phases (`EditKeys` with `is_first`; `edit_key` says if a key is taken) | M | removed |
| uiwidget TextEdit | `animpos` | PC | a task of the blink of the cursor | M | left |
| uiwidget SelectFromList4 | `first_page`, `tail`, `copied` | P4, P5 | as in uidesign (`Sel4Step`, `Sel4End`, the page made again in the pool) | M | removed |
| uiwidget | `flag_reset_alt_str` | CF | a `val` | E | removed `5f87254` |
| uiobj, uiwidget, uiintro | `st.flag_skip_delay` | CF, SM | a parameter of the input | M | left |
| uiobj, uiwidget | `st.flag_select_list_active/_multipage`, `st.kbd_movey` | ME, CA, SM | a parameter of the input, and a result of it | M | left |
| uiobj | `st.handle_downcount` | PC, SM (C global) | the screens pass it | H | left |
| uiobj | `st.flag_have_cb` | CF, SM | the help nests explicitly | M | left |
| uidelay | `pressed` (us_or_click) | CF in code with no caller | delete the blocking waits | E | removed `21f2ad5` |

### Battle

| Where | Name | Class | Removal | Diff. | Status |
|---|---|---|---|---|---|
| uibattle | `ctx.objs_live`, `pin objs` | CF, SM | the loop of the battle as tasks (it is in the logic) | H | left |
| uibattle | `ctx.flag_scanning`, `ctx.scan_side` | ME | parameters of the draws | E | removed `21f2ad5` |
| uibattle | `ctx.show_switch` | a cached value | computed | E | removed |
| uibattle | `ctx.frame_ship`, `frame_missile` | PC (P6) | tasks | H | left |
| uibattle | `done` (Turn), `ret` (Pre) | CF, P2 | a `val`, `break(value)` | E | removed `21f2ad5` |
| game_battle | `the_bt` | SM | pinned in `handle_all` and passed down | M | left: the callback of uiobj (module state) keeps it as its data, an escape |
| uibattle | `ctx.show_grid` | a view option | — | — | kept: data |

### Other screens

| Where | Name | Class | Removal | Diff. | Status |
|---|---|---|---|---|---|
| uimainmenu | `d.refresh`, `d.fade_first` | P4 | the vortex from its start in `MenuDo` (the first draw copies an erased page 2, as the erase); `fade` a parameter of `Page`, passed on in its result | M | removed |
| uimainmenu | `d.page_seq` | CA | the page in the result of `Frame` | M | left |
| uimainmenu | `flag_done` | CF | an `ifs` that gives it | E | removed `21f2ad5` |
| uimainmenu | `force_restart` | a C static, shown | — | — | kept: data shown |
| uinewgame | `d.fadein` | P4, SM (the palette is dark) | the first frame out of the loop | E, M | left: the first input of the extras can open `ChooseRace`, which then fades in instead of the frame |
| uinewgame | `flag_generate` | P4 | the first pass out of the loop | E | removed `5f87254` |
| uinewgame | `d.frame` | PC (P6) | a task | H | left |
| uinewtech | `d.flag_choose_next`, `d.flag_is_current` | ME, CF | `Do(d, choose)` in sequence | E | removed `21f2ad5` |
| uinewtech | `d.flag_music` | CF | `d.cur_source != -1` | E | removed `21f2ad5` |
| uinewtech | `d.flag_fadeout`, `flag_copybuf` | P4 | `d.cur_source == -1`: no `Do` yet (each sets it) | M | removed |
| uinewtech | `d.dialog_type` | ME | a parameter of `Adjust` and its draw | E | removed |
| uiintro, uiending | `skipped` (Anim) | CF | `return false` at the skip | E | removed `c6b6fa2` |
| uiending | `ok` | CF chain | a task with early returns | E | removed `c6b6fa2` |
| uinews | `first`, `fade` | P4 | the first frame out of the loop | E | removed `21f2ad5` |
| uinews | `pixelcount` | PC | from the indices of the loops | E | removed `21f2ad5` |
| uispy | `report`, `done` | CF | `break` | E | removed `21f2ad5` |
| uifleet | `scrap` | ME | two phases (a `Frame` task and a `handle` function shared) | M | removed |
| uifleet, uispecs | `done`, `ret`, `scrapi` | CF (P1), P2 | `break(value)` | E | removed `5f87254` |
| uiplanets | `done`, `chosen` (list), `done` (transfer) | CF (P1), P2 | `break(value)`; the cursor of the frame set before it | M | removed |
| uiplanets | `trans` | ME | two phases (a `Frame` task and a `handle` function shared) | M | removed |
| uiraces | `leave`, `opp` | CF (P1), P2 | `break(value)` | E | removed `5f87254` |
| uiraces | `d.cursor_mode` | ME, drawn, goes back on Esc | — | M, H | left |
| uigmap | `focus` | P2 | `break(value)` | E | removed `c6b6fa2` |
| uigmap | `pin basic`, `b.countdown` | SM, PC with a random draw | a Blink task per screen, stepping at the same frame | M | left (see TODO #105) |
| uiswitch | `opts` | P2 | `break(value)` | E | removed `c6b6fa2` |
| uibomb | `bomb` | P2 | `break(value)` | E | removed `c6b6fa2` |
| uielection | `accept` | P2 | `break(value)` | E | removed `c6b6fa2` |
| uielection | `d.flag_countdown`, `d.count` | PC, SM | `loop _ in n` if the draw runs once a frame | M | left |
| uigameopts | `ret` | P2 | an `ifs` | E | removed `c6b6fa2` |
| uiaudience | `d.delay`, `d.last_gfxi` | PC, CA (P6) | a task per pose | H | left |
| uilanding | `d.landed`, `d.walk` | phases read by the draw | tasks of the ship and the walk | M | left |
| uiground | `downcount` | PC with a random draw | a task stepped per frame | M | left |
| uiground | `d.flag_over` | a phase read by the draw | the position in the code | E, M | left |
| uistarview | `d.flag_pal` | P4 in the draw | the palette before the first draw | M | left |
| uistarview | `d.frame` | PC (P6) | a task | H | left |
| uicursor | `c.i0_bg_stored`, `c.gfx_i_old` | SM (C globals of the cursor) | — | H | left |
| uidraw | `finish_mode` (0, 1, 2) | ME, SM, read by 14 screens | passed between screens | H | left |

### The logic (step #109)

The loops of the logic that call the interface are tasks: the battle with
a human (`WithHuman`), the audience (`GameAudience`), the move of the
ships (`MoveShips`). In the move, the port had given the interface two
callbacks (`start`, `step`) and kept `move_back` and the frame between
the calls: both are now the position in the loops of the task, as in C.

| Where | Name | Class | Removal | Diff. | Status |
|---|---|---|---|---|---|
| game_turn | `move_back`, `frame` (move of the ships) | CF, PC (continuation passing) | the loops of the task | M | removed (#109) |
| uigmap | `Move` with `start`/`step` | continuation passing | the hooks `ui.gmap_*`, awaited by the logic | M | removed (#109) |
| uibattle, uiaudience | the wrappers of spawn and `uiobj.run` per hook | (nested runs) | the hooks are tasks, awaited by the logic | M | removed (#109) |

## Data of the save

Control state that the C keeps in `struct game_s` (or that the logic
owns) and writes to the save: data of the save, not removed (the format
of the save does not change).

- `g.evn.help_shown@pi`: which help was shown (`game.h:262`).
- `g.evn.build_finished_num@pi`: the box of what was built, the map
  frozen (`game.h:263`); uiturn and uinewships set it to 0 and restore
  it while they draw, as the C.
- `p.finished` (bits), `g.planet_focus_i`, `g.current_design`.
- `newtech.frame` (`game.h:176`), also used by uinewtech as a mode.
- `g.evn.stolen_spy`; `evn.best_wastereduce/ecorestore/roboctrl/terraform`
  (dialogs shown once).
- `p.frame`, copied into `ui_data.star_frame`; `g.seed`.
- Owned by the logic, not saved: `turn.copyprot_status`,
  `g.gaux.flag_cheat_*`, `el.flag_show_votes`, `au.mode`, `l.frame`,
  `gr.death`.

## Why many are hard

The logic of the game is functions, as in C: it calls the interface
once per step (`ui.battle_*`, `ui.news`, the move of the ships), so the
state of an animation or of a sequence of calls must live between the
calls (P6, `news.flag_also`, `finish_mode`, `objs_live`). They go when
those loops of the logic become tasks, which is beyond the slice of
step (g).
