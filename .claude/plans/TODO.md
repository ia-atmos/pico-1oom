# TODO

Everything that is pending in the session of the port of 1oom (Master
of Orion) to Atmos: asked and not decided, reported and not
acknowledged, or known and not done. Keep it current.

Items are `#N` (standing rule of the author, 2026-11-18): everything put
to him has a number, unique in this session, taken in order, never
reused and never changed. Bare numbers enumerate nothing else. An item
of another session is `session#N` (`atmos-lang#22`). The decisions
settled before the rule keep their old numbers (1 to 7, see "Settled").

The initial instructions are in `ia-atmos/lang`,
`.claude/plans/261114-pico-1oom.md` (commit `354cf19`).

Last update: 2026-12-14

## Index

| # | Item | Kind | State |
|---|------|------|-------|
| #1 | Step 2 of the port: the data tables of the 5 LBX of the logic | work | done 2026-11-20, by the session, to be confirmed |
| #2 | Three commits with the trailer in the title line | remark | open: history not rewritten unless he asks |
| #3 | The slot names and paths of the saves (`game_save_get_slot_fname`) | work | done 2026-11-20 |
| #4 | Headers ported in part (`game_shiptech.h`, `game_shipdesign.h`) | work | done 2026-11-20, with their `.c` |
| #5 | `log.atm` writes errors to the standard output, and holds `hw_log_*` | remark | open, until the hardware of pico |
| #6 | Step 1 done, and how the C becomes Atmos | report | reported 2026-11-17; he asked about the structure 2026-11-18 |
| #7 | Work with no input (atmos-lang#95): #1, #3, #4 done without his answer | report | reported 2026-11-20 |
| #8 | Step 3 of the port: a new game from a seed | work | done 2026-11-22 |
| #9 | Step 4 of the port: the turn, one phase at a time | work | done 2026-11-25, with step (e), the AI |
| #10 | The C compiler takes ~50 s to build a test program of the port (the generated C of the tables) | remark | open, not a blocker |
| #11 | `game_turn_transport` reads `eto[PLAYER_NONE]` (past the table) in C | remark | fixed 2026-11-26 (#26): no owner, no interdictor |
| #12 | The enums of C are unsigned (gcc): a negative `int` with an enum is unsigned arithmetic | remark | the division of `game_diplo_act` fixed 2026-11-26 (#26); `sabotage_spy` (-1 read back as -1) is no bug, its u32 goes with #27 |
| #14 | Step 5 of the port, (f): the textual interface (`ui/cmdline`), with `main.c`, `game.c`, the options | work | in course |
| #13 | The battle AI reads `bt->item[-1]` in C | remark | fixed 2026-11-26 (#26): no target, best range 1 |
| #15 | Excerpt, good: `src/cfg.atm:104`, the value after " =" in one `if` expression | excerpt | reported 2026-11-26 |
| #16 | Excerpt, bad: `src/game/game_main.atm:552`, two lambdas per config item (`&var` of C) | excerpt | reported 2026-11-26 |
| #17 | Excerpt, good: `src/pbx.atm:42`, `str_from_buf` with `while` in the loop | excerpt | reported 2026-11-26 |
| #18 | Excerpt, bad: `src/options.atm:220`, two tables built per call for the chained `||` of C | excerpt | done 2026-12-11: `find_option` uses `||` (author approved); rule sent to atmos-lang for IDIOMS.md |
| #19 | Excerpt, good: `src/game/game_save_moo13.atm:19`, a macro of C as a one-line `if` | excerpt | reported 2026-11-26 |
| #20 | Excerpt, bad: `src/game/game_save_moo13.atm:94`, a `do` block per range check (generated) | excerpt | done 2026-12-11 (author approved): `m13_check_16` throws `:m13.range`, `de_moo13` catches it and gives -1; a bad save is in tst/moo13.sh |
| #21 | `%u` back in the port (its ~6 `%d`): needs a compiler of `ia-atmos/lang` main; read access to it was denied here | decision | done 2026-11-26: %u back, with a compiler of main built from the local clone |
| #22 | The config file is a table of Atmos (`X.load`), not the lines of C: his decision, on #15 (external, the logic unchanged) | work | done 2026-11-26 |
| #23 | Style: idiomatic Atmos, free to join, split or reorganize modules and functions; the behaviour identical to C in the checks is the criterion (his decision, 2026-11-26, on #16) | decision | settled 2026-11-26 |
| #24 | The options of the config as tables (`game_opt`, ...), the config read and written from them, in place of a getter and a setter per global (#16, under #23) | work | done 2026-11-26: `game_num`, `game_opt`, `opt` |
| #25 | Rules: only the corrected game. The wrong rules of MOO1 that 1oom keeps by default, and their options (`rules_*_fix`, `fix_bugs`, the fixes of `game_num_fix_bugs_1_3a`), go: the port has the correct rules only (his decision, 2026-11-26) | decision | REVERTED 2026-11-26 by #29: the rules of the game and their options stay as in 1oom |
| #26 | The bugs of the C of 1oom (#11, #12, #13, `st_shld_absorb`, the size of `realloc` in `game_str_patch`, `shortcuts[i]` past the array in `ui_input_list_dynamic`, the comparator of `qsort` in `uiview.c`; the `target_i` of the AI is initialized by 1oom already) are not reproduced: the port does the correct thing; the C of the checks gets the same fix in a local copy, for the checks only (never committed to 1oom, nothing upstream) | decision | settled 2026-11-26; done 2026-11-26 in `c/` (each marked `PICO-1OOM FIX #26`) |
| #27 | The integers: the conversions to the widths of C (1012 in `src/`) go, except at the borders (the bytes of the LBX and of the saves of MOO1 v1.3; the saves of the port are tables of Atmos since #30, and the codec of the C saves is in `tst/` only) and where a value does wrap and the game of 1oom depends on it; found by logging each conversion that changes its value over the whole suite; module by module | work | done 2026-12-03: the suite, with each conversion logged, changed values at 20 places of 1012; 759 conversions removed (`tools/unwidth.py`), kept at the borders (LBX, pbx and its numbers, saves of MOO1 v1.3, the parse of options and config) and in `rnd.atm` (the algorithm of 16 bits); two bugs of the language of C fixed on both sides (PICO-1OOM FIX #27: `MAX(int, uint32_t)` in `game_diplo_battle_finish`; a negative space through a `uint16_t` in the AI design); the C dump prints an enum as `int` (`sabotage_spy` -1); 130 comments of C types dropped |
| #28 | "The corrected game" of #25 is what 1oom's own `doc/pbxin_fixbugs.txt` sets; the flags it does not name keep their default (variants, not fixes) (his decision, 2026-11-26) | decision | void 2026-11-26, with #25 |
| #29 | General instruction for the ports (his, confirmed 2026-11-26, relayed by `atmos`): fidelity is the behaviour observable while running, not the shape of the code nor file formats; idiomatic Atmos; external files (config, logs, saves) free, but the data the inside needs (LBX); only the bugs of safety or of the language fixed (#26) | decision | settled 2026-11-26 |
| #30 | The saves in a native format of Atmos (`X.dump`/`X.load`), and the checks compare the state of the game, not the bytes of the save (#29; his "Sim, mudar testes") | work | done 2026-12-02: `src/game/game_save.atm` writes `1oom_saveN.atm` with `X.dump` (the fields the C keeps, the entries in use; a load sets the rest as C); the C codec moved to `tst/save_bin.atm` for the checks; `tst/state.sh` OPS25/26 save and load between turns in each format (218 runs equal); `tst/cmdline.sh` compares the saves through `tst/save-atm2bin.atm`; `tst/save-slots.atm` removed (the sessions cover the slots); -load FILE reads only the new format (and MOO1 v1.3) |
| #31 | Answer to #29 item 5: how much the port follows it, what is redone, a grade | report | owed |
| #32 | Excerpt, good: `src/game/game_main.atm:523`, a config item names the field of a table | excerpt | reported 2026-11-26 |
| #33 | Excerpt, bad: `src/optionsdefs.atm`, `set var_.tbl@(var_.key) = true` in each handler of options | excerpt | reported 2026-11-26 |
| #34 | Index with a plain name, number or tag without parentheses (`t@k`, `t@0`, `t@:x`; `t@(e)` only for an expression): his request to every project, relayed by `atmos` 2026-11-26; 4971 here; keep `@(true)`, `@(false)`, `@(nil)` (`emit @(task) :e` becomes `emit :e`, his decision; the port has no `emit`); keywords keep them (`task`, `nil`, `true`, `false`, `pub`); check: `atmos -c` of each file gives the same C, then the suite (atmos-lang#131) | work | done 2026-12-02 (0131fcc) |
| #35 | Standing rule (atmos#29, 2026-11-26): read `ia-atmos/lang` `.claude/plans/IDIOMS.md` before writing Atmos; a rule from his corrections goes to `atmos` with a before and an after (sent: #16, the lambda) | rule | standing |
| #36 | The include plan, our turn (atmos-lang, 2026-12-02): no environment included and no old wrapper of env-pico (env by `--env` or an `x.cfg`); every `include` a closed module (`val x = import "x.atm"`, an export table, no cycles, C shared in `:prelude.h`/`.c`); the criteria of atmos#56; suites plain and ASAN; the commit and the counts to atmos-lang | work | done 2026-12-02 (lang main 3e5cbef: plain and ASAN suites pass) |
| #37 | Names in the modules: short, the module in front (`val tech = import "game_tech.atm"`, `tech.start_next(g, ...)`, `types.PLAYER_NUM`); each module loses its own prefix (his decision, 2026-12-02) | decision | settled 2026-12-02 |
| #38 | A name declared once in a block and the blocks inside it, the runtime (`type`, `next`, `os`) included (atmos-lang#178, lang main 56abc1b): rename the inner or later one; a separate commit after #36; the suite; the commit and the counts to atmos-lang | work | done 2026-12-02 (lang main f4b393c: 31 renames in 15 files; suite passes) |
| #39 | The pin notes (a) and (b) of #36 (a top-level `pin` of a module stored in another module's table or exported; an exported top-level `val` table dying under a `pin` elsewhere): atmos-pin says neither is intended nor reproduces on lang main ff7c4f7; retry on main ≥0023ae5 and send atmos-lang a minimal repro of each that still fails (a defect, #95); the pinned per-module tables may stay | work | done 2026-12-02 (lang main a6088c8: (a) works; (b) is the documented ceiling rule, an error now; suite passes; sent) |
| #40 | Excerpt, good: `src/game/game_save.atm:137`, a save keeps the players in use, each with its tech and orbits, by `head` and a lambda that returns the table it builds | report | reported 2026-12-03 |
| #41 | Excerpt, bad: `src/game/game_save.atm:51`, `KEEP`, the fields a save keeps as lists of strings: a typo copies `nil` and nothing says so; a record type (fields declared once, checked) or `X.dump` with a schema would help (language) | report | reported 2026-12-03 |
| #42 | Excerpt, good: `src/game/game_misc.atm:184`, the production of an empire as plain arithmetic, where C passed it through `uint32_t` and back | report | reported 2026-12-03 |
| #43 | Excerpt, bad: `src/rnd.atm:18`, the generator of MOO1 as `ctypes.u16(ax ^ dx_bx)` at each step: Atmos has no integers of fixed width, so each register of 16 bits is masked by hand; fixed-width integers or wrapping operators would help (language) | report | reported 2026-12-03 |
| #44 | Phase 4 of atmos#205 (the author chose pico-1oom, relayed by `atmos` 2026-12-11): the port on lang main `cdb27c3e` (env-pico f36a95b7 not needed: no environment): `import` of the standard modules; strings are bytes (`==` identity, `??` content, literals in parentheses, `*""` to build, `to.bytes`, slices `@(i, j)` with `data.copy` where kept); `type(v) ?? :tag`; ranges exclude their end (90 loops); `to.*`, `data.*`, `vector.join`/`slices`; keys of fields as tags (config, options, saves, designs); generators emit the new form (`tools/atmmod.py`) | work | done 2026-12-11: full suite passes; one line to `atmos` |
| #45 | Excerpt, good: `src/lib.atm:14`, `cstr` as a pipe, `src -> iter.v -> drop(offs || 0) -> take \{ it != 0 } -> to.bytes`; after the author asked (2026-12-11), byte-building loops became pipes or slice copies (lib, pbx, uiinput, cfile, lbx, game_aux) | report | reported |
| #46 | Excerpt, bad (withdrawn): `src/game/game_main.atm:135` clamped a slice by hand with `cmp.SETMIN`; the author pointed out that a slice already clamps (2026-12-11), so it is `data.copy(argv@1@(0, 511))` (and two more in game_main); a residue of the C, not a gap of the language | report | reported, fixed |
| #47 | lang main `7a60287b` (print-open, relayed by `atmos` 2026-12-13): `string.format` removed, `to.stringf`; 757 calls in 43 files by lang `etc/mig-stringf.py`; generators emit `to.stringf`; the std imports normalized by `tools/atmmod.py` (an unused `string` dropped) | work | done 2026-12-13: full suite plain and ASAN |
| #48 | lang main `25166829` (rule U, reach; relayed by `atmos` 2026-12-13): `options_show_usage` a `var` declared before `show_usage` and set after the tables (a cycle); and `share`/`unshare`/`lock` reserved once `threads` merges (the author's decision): `func share` of game_tech is `tech_share`, the local `lock` of uiplanet is `lock_mark` | work | done: suite plain and ASAN pass on `25166829` |
| #49 | Step (g), the interface of 1993 (the author, 2026-12-14: "sim"): (g1) the drawing library (`lbxpal`, `lbxgfx`, `lbxfont`, `gfxaux`) into a 320x200 buffer with a palette, its oracle a C driver that draws each image and text of the LBX and prints a checksum of the buffer; (g2) `ui/classic`, its oracle a test hardware in C (a fake clock, scripted input, a checksum per frame), screen by screen; (g3) pico shows the buffer and palette each frame and gives the input | work | in progress: g1, `lbxpal`, `lbxgfx`, `lbxfont` done (`tst/gfx.sh`: every palette, every image, texts in every font, 11748 lines identical); `gfxaux` done (`tst/gfxaux.sh`: 512 images, 2620 rotations, 11837 lines identical). Committed 2026-12-14 at the author's word ("sim, faz o commit agora") after a restart of the container lost the LBX files: suite plain passed whole; ASAN passed up to the saves; the LBX files back, the whole suite passed plain and ASAN on lang `15a2b867` (2026-12-14, 109 saves of 4 new games of the C). g2 started: the oracle `tst/c/hwtest.c`, a hardware of the C with no screen (a fake clock, a script of input on stdin, a line per frame shown with sums of the screen and the palette; HWTEST_SHOT writes the last frame), linked with a build of the classic interface in `c/build-classic` (needs libsdl2-dev); 89 frames from the start to the title, the same each run. Done 2026-12-14: the base (`kbd`, `mouse`, `uicursor`, `uidelay`, `uipal`, `uidraw`, `uiobj`), `menu`, `uisound`, `uimainmenu` (the video page with no UI scale, #50), `uiclassic`; the program `tst/classic.atm` on the test hardware `tst/hwtest.atm`; `tst/classic.sh`: 3 sessions of the main menu (idle, every page by keys, the mouse) identical frame by frame. Then the new game (`uinewgame`: options, names, custom, challenge; 4 sessions) and the load (`uiload`, 1 session). Then the star map (the author acked it before the intro): `uigame` (the start of a game, the loop of a turn: only the star map so far, the other screens throw), `uistarmap_common`, `uistarmap` (the dialogs of ctrl/alt on the slider locks and ratios, and the search, throw: not ported yet), `uihelp`; 3 sessions (idle after the 3 pages of help of the first year, keys, mouse) identical frame by frame. Next: the dialogs and the search, the other screens of a turn, the intro. ASAN not run yet on g2 |
| #50 | `-uiscale N` (1..7, the starmap with more detail): ported with the rest, or scale 1 only with pico enlarging the window | decision | decided 2026-12-14 by the author: ported; revised the same day ("sim, só escala 1") once it was clear that outside the galaxy map the scale only enlarges pixels, which pico does by fitting the window to the screen; only the zoomed-out galaxy map (an extra of 1oom) is lost. Scale 1 only, `-uiscale` not ported |
| #51 | Bugs of C met by the oracle of g1 (`tst/c/gfx.c`), in `lbxfont.c`, fixed in the port (#26) and kept out of the oracle: a justified line whose width is negative and has no space divides by zero (`lbxfont_print_str_do`); the width of a glyph cut at the right limit wraps in an `int8_t` once the text runs 128 pixels past it, and a column of 125 pixels overflows `ybuf[0x50]`; a split text writes past its 8 lines (a word wider than the line repeats it until the bottom); the height of a text split into no lines reads `s.y[-1]`; the outline of a text at y 0 writes before the screen buffer (the port skips pixels out of the screen). Not met in the game yet | report | open |
| #52 | lang main `15a2b867` (data design, relayed by `atmos` 2026-12-14): `*"..."` is an error, a mutable string is `data.copy("...")` (5 in 5 files, by lang `etc/mig-strmut.py`; the parameters `data` of lbx.atm renamed `dat` first); and env-posix `a2a579b` (relayed by `atmos` 2026-12-14): `make_path` of `os/unix/os.atm` with `posix.fs.exists` and `posix.fs.mkdir`, no native C left there | work | done in the tree; the LBX-free checks pass on `15a2b867` and make_path gives 0, 0, -1 as C; committed `57684ac` before the suite at the author's word ("Master"); then the whole suite passed plain and ASAN on `15a2b867` |
| #53 | Excerpt, good: `src/ui/classic/uistarmap_common.atm:362`, `scroll_to`: one step of the scroll as one `ifs` expression, used for x and y (C repeats the block for each) | excerpt | reported 2026-12-14 |
| #54 | Excerpt, bad: `src/ui/classic/uistarmap.atm:129`, `val _ = (false \|\| show(...) \|\| ...)`: the first help shown, by `\|\|` for its effect and a value thrown away (C: an `if ... return` per help); a table of [bit, condition, help] and a loop would say it plainly | excerpt | done 2026-12-14: the author ("O atmos tbm suporta esse if do c"): `do_help` is now an `if ... return nil` per help, as C; the 3 sessions of the star map still identical |
| #55 | Excerpt, good (g1): `src/lbxgfx.atm:44`, `draw_pixels`: the do-while of C as `loop { ... until len_run == 0 }`, no flag | excerpt | reported 2026-12-14 |
| #56 | Excerpt, bad (g1): `src/lbxgfx.atm:85`, `draw_pixels_offs`: the gotos of C as a machine of states (`st`, `entry` and five tags dispatched by an `ifs` in a loop); exact but hard to follow, the state variables stand for the labels | excerpt | reported 2026-12-14 |
| #57 | Excerpt, good (g2 base): `src/ui/classic/uiobj.atm:54`, `ref`/`rget`/`rset`: a pointer of C to a field as `[tbl=, key=]` | excerpt | reported 2026-12-14 |
| #58 | Excerpt, bad (g2 base): `src/ui/classic/uiobj.atm:1296`, `set_xys`: `& 0xffff` on each field, the `uint16_t` of the parameters of C by hand, repeated over uiobj | excerpt | reported 2026-12-14 |
| #59 | Excerpt, good (main menu): `src/ui/classic/uimainmenu.atm:338`, `rules_bools`: a page of rules from a list of [name, field] | excerpt | reported 2026-12-14 |
| #60 | Excerpt, bad (main menu): `src/ui/classic/uimainmenu.atm:516`, `(-1)` as the value after a loop: without the parentheses it reads as a subtraction from the loop | excerpt | reported 2026-12-14 |
| #61 | Excerpt, good (new game): `src/ui/classic/uinewgame.atm:208`, `pname`/`hname`: one `read_name` for both, given the field as a tag and the generator as a lambda | excerpt | reported 2026-12-14 |
| #62 | Excerpt, bad (new game): `src/ui/classic/uinewgame.atm:181`, a name read through copies (`data.copy` of the default, of the generated name, of the trimmed text, of the result): C edits one `char[]` in place | excerpt | reported 2026-12-14 |
| #63 | Excerpt, good (load): `src/ui/classic/uiload.atm:54`, the three images of the screen by one pipe, kept with what releases them | excerpt | reported 2026-12-14 |
| #64 | Excerpt, bad (load and others): `src/ui/classic/uigame.atm:39` (also uiclassic, uiload, uidialog), each screen keeps the (buffer, offset) of an LBX item to release it and slices the image itself: the pointer of C split in two, the same helper written four times | excerpt | reported 2026-12-14 |
| #65 | The screens of `ui/classic` as tasks, not the state variables of C (`flag_done`, counters, the machine of states of #56); the author, 2026-12-14: "Não. Claro que não." to keeping them, then "sim, começa o experimento". The text interface stays as it is: synchronous, a line at a time, no state of control (the author: "a interface de texto é sincrona? Existe estado para eliminar?"). The logic of the game stays in functions: each `ui.*` of the classic interface spawns the task of its screen and gives it the input and the time of the hardware until it ends (a function may `spawn` and `emit`; `await` only in tasks) | work | in progress: (1) done, the oracle counts frames, not polls: an event of the script comes after GAP frames shown (2), or after 100 polls with no frame; the lines of frames have no clock and no polls (the busy wait of C); the 11 cases converted, classic 11/0 with the port as it is; (2) done 2026-12-14, the main menu as tasks: `uiobj.run` (a function) gives a screen the rounds of the hardware (a poll each, `:round`, its time, `:mouse.move/down/up`); `uidelay.Delay` (from the start of the frame, as ui_delay_prepare), `uipal.Fadein/Fadeout`, `uiobj.Input` (the input of the frame, its frames of a click or a held button; for now a copy of the polled one with `await`); `uimainmenu`: `MenuDo` and `Frame`, no `flag_done`, no `flag_fadein`, `item_do_plus` gives the action. The oracle's clock moves only by a poll (12.5 ms, the wait of ui_delay_us_or_click before it polls), so that time and the seeds taken from it depend on the polls, not on the busy wait of C. classic 11/0 (the other screens still polled, between them), cmdline 31/0. (3) done 2026-12-15, the new game as tasks (`NewGame`, `CustomGame`, `ChallengeGame`, `ChooseRace`, `ChooseBanner`, `ReadName`; uiobj `SelectFromList1/3`, `ReadStr`, `TextInput`, `TextFrame`): `uidelay.Delay` as C in two more points (the click: a press seen at a poll after the first of the wait; the cursor: by the time before the poll of the round). The fade-in pending after a fade-out stays shared state (`d.fadein`): in C the first screen that shows a frame fades in, the custom game or the choice of race it opened in its first frame. classic 11/0. (4) done 2026-12-15, every screen ported is a task: load (`LoadGame`), the help (`Help`, uiobj `InputWait`, F1 in `InputKbd`), the star map (`Do`, `DoHelp`, `Frame`: `leave` is the result of a frame, no `flag_done`), the loop of a turn (`Turn`, its result a pair), `uidraw.Finish` (the wipe as a task), the last fade of the main menu. The polled copies are gone (−689 lines): handle_input_cond/sub0/kbd, finish_callback_delay_p, select_from_list1..4, read_str, input_wait/flush, uidraw.finish, uipal.fadein/fadeout, uidelay.delay_1, uihelp.help. Left polled: `textinput_do` with `handle_t4_sub1/2` (a click on an object of text input, from `handle_click`, no ported screen reaches it) and the `uidelay` waits they use. classic 11/0. (5) done 2026-12-15, the dialogs (`uidialog`: `YesNo`, `Choose`) and the search (`uisearch`: `Search`, `SetPos`; "/oracle" throws, the specs are not ported) as tasks, and in the star map: ctrl/alt-click on a lock of a slider, ctrl/alt-click on its amount (an extra), '/'. 2 cases (`starmap-dialogs`, `starmap-extra` with `-uiextra`; a held ctrl or alt is `key z ctrl` before the click, as kbd keeps the modifiers of the last key); classic 13/0. (6) done 2026-12-15, the next turn: `uiturn` (`turn_pre`, `TurnMsg`), `uigmap` (its basic part, the small map while ships move: the logic of the game draws it frame by frame, each frame a task given rounds by `uiobj.run`), the frame of `uinewtech` and the start and end of `uinews` (their screens throw, not ported yet), `uiswitch.switch_1` (one player: nothing; else throws). Case `nextturn`, 8 turns, 488 frames; classic 14/0. Next: the screens a turn reaches (new tech, news, explore, the fleets), then the buttons of the star map; the cadence of `uiobj.Input` stays until the end of the port; then the fleet in flight, the star view, the relocation, the transports (send, in flight) (classic 25/0). orbit_en ported with no case (no enemy fleet in orbit reached); the planet's ships done (case ships, with ships.cfg: tst/classic.sh takes a NAME.cfg as cmdline.sh does); the hot seat done (uiswitch: its switches are functions that run the task of the screen when the players viewing change; case hotseat, two humans, 3 turns; the data of the small map is one for all, as the static of C, and the blink steps at the end of each frame drawn, no task Blink; classic 42/0); the intro done (uiintro: the seven animations a table, each a task `Anim`; a key does not skip it, a click or Escape does; cases intro, 750 frames, and intro-skip; classic 44/0); the cheat /oracle of the search opens the specs of any of the six players (case oracle; the first search after the help loses its slash, as C); `ui_gmap_basic_draw_only` ported (uigmap.draw_only, for a battle or a bombing between two humans of one computer: hide_other) with no case; scrap bases and spies caught done (case basescrap); the screens of the bottom buttons (all done: races, tech, empire, planets, fleet, specs, map, game options with the save, design; classic 35/0; not tested: the lists by pages of the design, more than 18 weapons or specials, and a build with six designs), the events (all ported: the endings (uiending, with the won news) with no case; ground and bomb with no case (no invasion reached yet); the spies ported, the steal with a case (spy-steal), stolen and sabotage without; the new ships done (case newships); the election done (case election, `-new 614`, 60 turns), the battle done, classic 36/0, its case a galaxy of `-new 600:0x0:0:0xdaa66d13` where Orion is 3 parsecs from home; not tested: the colony destroyed, autoresolve, the planet info, the special weapons, hot seat) |
| #66 | Excerpt, good (#65): `src/ui/classic/uimainmenu.atm:657`, `MenuDo`: the first frame, its fade, then a frame every 2 ticks until an item gives an action; no flag | excerpt | reported 2026-12-14 |
| #67 | Excerpt, bad (#65): `src/ui/classic/uiobj.atm`, `InputSub0`: a copy of `handle_input_sub0` with `await` in place of the waits; the held button is still a loop over `mouse.m.buttons` (`watching :mouse.up` would say it), and the polled original stays beside it until the last screen moves | excerpt | in part 2026-12-15: the polled original is gone; the loop over the button stays |
| #68 | lang main `bbd3fa98` (atmos#214, relayed by `atmos` 2026-12-14, the author: "Sim"): no bitwise operators, the functions of the standard module `bit` (`bit.and`, `bit.or`, `bit.xor`, `bit.not`, `bit.shl`, `bit.shr`); `&` only the constant prefix | work | done: lang `c10a3a1f`, `etc/mig-bit.py --apply` rewrote 530 operators in 54 files (no file declares `bit`, no `<-- &[...]`); the whole suite passed plain (109 saves, state 2834, classic 11, cmdline 31, every oracle identical); ASAN next |
| #69 | Excerpt, good (#65): `src/ui/classic/uinewgame.atm`, `ReadName`: `loop { ...; until #buf != 0; ... }` in place of `flag_ok`; the name is read until it is not blank | excerpt | reported 2026-12-15 |
| #70 | Excerpt, bad (#65): `src/ui/classic/uinewgame.atm`, `d.fadein`: a fade-in pending between screens, set by one and taken by whichever shows the next frame; state that C shares between its screens, kept as a field because the screen that takes it depends on the input | excerpt | reported 2026-12-15 |
| #71 | Excerpt, good (#65): `src/ui/classic/uistarmap.atm:635`, the star map as `loop { val left = await Frame(); until left }`: a frame is a task that gives whether to leave | excerpt | reported 2026-12-15 |
| #72 | Excerpt, bad (#65): `src/ui/classic/uistarmap.atm:307`, `var leave = false` in `Frame`, set in 8 places by the handlers of the input, which go on after it as in C (a choice can still change the focus); a flag inside one frame, not across frames | excerpt | reported 2026-12-15 |
| #73 | Excerpt, good (#65): `src/ui/classic/uisearch.atm`, the cheats of the search as a list of [text, function], taken by `filter` and `take(1)` (C: a chain of `else if strcasecmp`) | excerpt | reported 2026-12-15 |
| #74 | Excerpt, bad (#65): `src/ui/classic/uistarmap.atm`, ctrl/alt on a lock of a slider: the modifier must be read once, before the dialog, as the `if/else` of C: the key that answers the dialog changes the modifiers of kbd (state of the hardware read by the logic, the bug it caused while porting) | excerpt | done 2026-12-15 (the author: "Sim"): `uiobj.Input` gives `[oi=, mod=]`, the modifiers fixed when the input is taken (those of the key that chose the object, or those held then); the screens test `uiobj.has_mod(inp, kbd.MOD_*)` (the star map) or get `inp.mod` (the items of the main menu), never the keyboard; classic 14/0. In env-pico the keys carry ctrl/shift/alt and the mouse does not (`pico.get.keyboard()` at the click) |
| #75 | Excerpt, good (#65): `src/ui/classic/uiturn.atm`, `ui.turn_msg`: a function of the interface that the logic calls spawns the task of the screen and runs it (`pin t = spawn TurnMsg(...)` then `uiobj.run(t)`); the logic stays in functions | excerpt | reported 2026-12-15 |
| #76 | Excerpt, bad (#65): `src/ui/classic/uigmap.atm`, the small map while ships move: the loop of the animation is in the logic of the game (`game_turn.atm` calls start, draw and finish of each frame), as in C, so the interface only gives a task for the wait of one frame at a time | excerpt | done 2026-12-15 (the author: "#76 e pq nao muda?"): inverted; the logic gives `start(pi)` and `step()` (a frame of the move, whether another follows) to `ui.gmap_move`, and the interface owns the loop: the task `Move` of uigmap, a loop with no frames in uicmdline and tst/state.atm; the whole suite passed plain (state 2834, 109 saves, moo13 110, cmdline 31, classic 14) |
| #77 | Excerpt, good (#65): `src/ui/classic/uistarmap_orbit_own.atm:221`, `accept(inp)`: the send of the fleet gives whether to leave (shift keeps the rest of the ships chosen), its modifier taken from the input (#74), not a `flag_done` set inside the branch | excerpt | reported 2026-12-15 |
| #78 | Excerpt, bad (#65): `src/ui/classic/uistarmap_orbit_own.atm:198`, the table `l` of the objects of the screen (`cancel`, `accept`, `f2`..`f10`, `p/m/a/n/s`), all set to INVALID by `clear_local()` and filled again each frame, as `UIOBJ_CLEAR_LOCAL` of C: ids that live across frames only because the draw and the test of the input are apart | excerpt | reported 2026-12-15 |
| #79 | The objects of a screen as tasks, not a table (#65); the author, 2026-12-15: "nao quero tabela, nao quero objetos flats. quero tasks. esse é o nosso objetivo. para determinar ordem, existe a léxica, iterador de pools, ou o comando \"solo\"", then "sim" to the design: each object a task in a pool with its meaning in `pub.v`, the input walks the pools in spawn order (the order of C), the screen matches on the meaning | design | done 2026-12-15: `uiwidget.atm` (Area, Key, Button, Wheel, Scroll, Slider, AltStr; `Input(pools)` gives `[v, mod, at]`); the star map and the fleet screen (9fa086d), turn, dialogs, load, main menu (fc6aba4), new game, text input (TextField, ReadStr), lists (TextLine, SelectFromList), InputWait (26c5a6b); the table of uiobj, its add_* and the polled input are gone; classic 15/0. Modals need no `solo` so far: a frame's pool ends before the handlers run |
| #80 | Excerpt, good (#79): `src/ui/classic/uistarmap_orbit_own.atm`, the objects of a frame spawned in `pin objs = tasks()` declared in the loop, and the input handled by `match v { :enroute => ... :orbit => ... }` on what the object means: no ids kept, no table cleared, the pool ends with the frame | excerpt | reported 2026-12-15 |
| #81 | Excerpt, bad (#79): `src/ui/classic/uiwidget.atm`, `view(pools)`: the input still works on positions (a vector of the tasks, `st.focus_oi`, `st.kbd_alt_oi`, `kbd_dir_key` by index), the rules of C kept as they are; the focus and the alt cursor could be fields of the objects | excerpt | done 2026-12-15 (the author: "Fix 81 and 83"): the input walks the pools (`each`, `first_of`), the focus is `pub.focus`, the press a local, the input gives the task chosen; positions stay only for the up and down of a list and for `kbd_alt_oi` (a rule of C across frames); `focus_oi`, `clicked_oi`, `table_clear` gone (cccf808); classic 15/0 |
| #82 | Excerpt, good (#79): `src/ui/classic/uidialog.atm`, the three amounts as `:amount [i = i]` and `match v { :yes => 1  :amount => v.i + 1 ... }`: the loop `first3(oi_tbl, oi)` over the ids of the buttons is gone | excerpt | reported 2026-12-15 |
| #83 | Excerpt, bad (#79): `src/ui/classic/uimainmenu.atm`, `d.page_new` and `spawn_page`: a page change marks the menu and the frame aborts all the objects and spawns them again (`uiwidget.clear(objs)`), uiobj_table_clear of C kept; a page could be a task with its own pool, which ends when the page changes | excerpt | done 2026-12-15: a page is the task `Page` with its own pool, until an action or another page; the next page ends the frame that loaded it (9cf5b04); the screens of the new game (NewGame, NewGameExtra): a pool per frame, declared in the loop, for the input of the next frame; `uiwidget.clear` gone |
| #84 | Excerpt, good (#65): `src/ui/classic/uiexplore.atm`, `Explore`: the answer is returned from inside the loop (`match v { ... => return false  :yes => { ui.landing(...); return colony_ship } }`), not `flag_done` and a `flag_colony_ship` changed in the branches of C | excerpt | reported 2026-12-15 |
| #85 | Excerpt, bad (#65): `src/ui/classic/uigmap.atm`, the star that blinks on the small map: `[countdown, planet_i]` in the data of the map (`basic_init`), stepped by `blink_step` in each `draw_frame`, as the static ctx of C; the blink could be a task that lives with the map | excerpt | done 2026-12-15 (the author: "#85 pode melhorar nao?"): the task `Blink` (uigmap) chooses the star after a frame drawn (`:gmap.drawn`) and counts its blink down over the next frames; the map keeps only what the frames draw (b); it cannot be kept in the data of a screen, which the callback of uiobj holds at module level, so it writes b |
| #86 | Excerpt, good (#65): `src/ui/classic/uilanding.atm`, `Descent`: the frames of the landing as a sequence (50 of the descent, the ship landed, 5, the colonists walk, 10), each step after a frame drawn (`:landing.drawn`); the loop of the screen ends with it (`until descent ?? :xtask.done`), not `d.frame` and its tests and wrap of C | excerpt | reported 2026-12-15 |
| #87 | Excerpt, bad (#65): `src/ui/classic/uilanding.atm`, `d.y`, `d.landed`, `d.walk`: what the callback draws is left in the data of the screen by Descent (the callback of uiobj, kept at module level, cannot hold the task); and `emit @:global :landing.drawn` reaches every task | excerpt | reported 2026-12-15 |
| #88 | Excerpt, good (#65): `src/ui/classic/uinewtech.atm`, `Do`: the `goto again` of C (a found tech that was the current project, then its next one chosen) as a loop with `until !d.flag_is_current`; the screens Show, Adjust, ChooseNext awaited in turn | excerpt | reported 2026-12-15 |
| #89 | Excerpt, bad (#65): `src/ui/classic/uinewtech.atm`, `draw_cb1`: the animation of the spies by `d.anim = (d.anim + 1) % 3` in the draw, as C (the pattern of #85, not yet a task) | excerpt | reported 2026-12-15 |
| #90 | Excerpt, good (#65): `src/ui/classic/uinews.atm`, `Fade`: the fade of random pixels as a task that awaits a frame (`await Delay1()`) inside its loops every 12000 pixels, where C called `ui_delay_1()` from inside them | excerpt | reported 2026-12-15 |
| #91 | Excerpt, bad (#65/#79): `src/ui/classic/uinews.atm` and `uiaudience.atm`: the data of the logic (the news item, the audience) is pinned in the logic, and the callback of uiobj keeps its data at module level, so the screens copy what they draw (the stats of a news item were lost by a copy taken too early); a callback given to the input (or a context) would let the screen draw from the data itself | excerpt | reported 2026-12-15 |
| #92 | Excerpt, good (#65): `src/ui/classic/uicopyprotection.atm`, `Attempt`: an attempt is a task whose result is whether the name is right (`return (v ?? :name) && (v.id == d.seed)`); `Check` loops `until turn.copyprot_status != 1` over at most three | excerpt | reported 2026-12-15 |
| #93 | Excerpt, bad (#65): `src/ui/classic/uiaudience.atm`, `pin d = [...]`: the static data of C kept by the module over the calls of an audience (start, show, ask, end are separate calls of the logic), with `last_gfxi` and `delay` as counters of the draw | excerpt | reported 2026-12-15 |
| #94 | Excerpt, good (#65): `src/ui/classic/uiplanets.atm`, `Planets`: `val pli_trans = do { pin keep = tasks(); spawn @keep uiwidget.AltStr("moola", :alt_moola); ...; chosen }` then `until pli_trans == nil; await Transfer(d)`: the list is a block whose result is the planet of a transfer; leaving the block ends the alt string as C's `uiobj_table_clear` before the dialog, and the loop around it is C's `goto again` | excerpt | reported 2026-12-15 |
| #95 | Excerpt, bad (#65): `src/ui/classic/uiplanets.atm`, `var trans = false` (C `flag_trans`): the screen has two modes (a click on a planet focuses it, or picks it for a transfer), told by a flag tested in the handler, the cursor and the objects; the mode of the transfer could be a task of its own (its objects, its cursor 9, its result the planet) | excerpt | reported 2026-12-15 |
| #96 | Excerpt, good (#79): `src/ui/classic/uifleet.atm`, `fleets`: a fleet of the list is `[enroute = true, ei = ei, pli = r.dest]`, not the C int `(i << 9) \| 0x100 \| dest` read back by `FLEET_IS_ENROUTE/GET_ENROUTE/GET_PLANET` | excerpt | reported 2026-12-15 |
| #97 | Excerpt, bad: `src/ui/classic/uifleet.atm` and `uiplanets.atm`, the same `strcmp`, `cmp`, `sort` (an insertion sort by a comparator of C) and `fleet_order`/`planets_order` written twice; a module of the sorts of the lists (with the order of each player, `ui_data.sorted` of C) would hold them once | excerpt | done 2026-12-15: `uisorted` (strcmp, comparator, a stable sort, the orders of each player) |
| #98 | Excerpt, good (#79): `src/ui/classic/uiwidget.atm`, `ClickObj`: the click on an object of text input (`TextInput`, the names of the saves) awaits its edit, `await TextEdit(pools, p, ...)`, the frames drawing the other objects of the pools; C ran `uiobj_textinput_do` from inside `uiobj_handle_click`, deep in the polled input | excerpt | reported 2026-12-15 |
| #99 | Excerpt, bad (#91): `src/ui/classic/uigmap.atm` and `uigameopts.atm`, `uiobj.set_callback_and_delay(draw_cb, d, n)` moved before the objects with the comment "a reference to d.mode pins d to them": the order of two calls is forced by the escape rule, not by the screen | excerpt | reported 2026-12-15 |
| #100 | Excerpt, good (#79): `src/ui/classic/uidesign.atm`, `SelPart(d, :comp, st.tbl_shiptech_comp, ...)`: the computer, shield and ECM lists of C (three copies of 80 lines, `ui_design_sel_comp/shield/jammer`) as one task on the key of the part | excerpt | reported 2026-12-15 |
| #101 | Excerpt, bad (#65): `src/ui/classic/uidesign.atm`, `Design`, `var tail = false` with `until sel != nil`: a list opened in the middle of the handlers of C remakes the objects and the frame goes on with them, so the loop of the frames has an entry in its middle (the same in `uiwidget.SelectFromList4`) | excerpt | reported 2026-12-15 |
| #102 | Excerpt, good (#65, #79): `src/ui/classic/uibattle.atm`, `pin objs = tasks()` at the module: the loop of the battle is in the logic (functions calling `ui.battle_*`), so the objects of the bottom and the arena live from one call to the next in a pool of the module (`draw_bottom_add_ois` aborts and spawns them, `Turn` awaits `uiwidget.Input([objs])`), as the table of C | excerpt | reported 2026-12-15 |
| #103 | Excerpt, bad (#65): `src/ui/classic/uibattle.atm`, `ctx.objs_live`: C's `ui_battle_clear_ois` forgets the numbers of the objects but leaves them in the table (drawn, at the cursor); a flag that says whether their meanings count. Also `the_bt` in `game_battle.atm`: the battle moved to the module so that the callback of uiobj may keep it (#91) | excerpt | reported 2026-12-15 |
| #104 | Excerpt, good (#65): `src/ui/classic/uiswitch.atm`, `switch_1_opts` with `change(viewing)` and `run`: the four switches of C (`ui_switch_1_opts/1/2/all`, each a copy of the compare, copy and call of the screen) are one test, whether the players viewing change, then the task `Switch` run to its end; the screen's `flag_done`/`flag_opts` are its result (`opts`) | excerpt | done 2026-12-15 |
| #105 | Excerpt, bad (#79): `src/ui/classic/uigmap.atm`, `pin basic = [g = nil, b = [...]]` and `basic_init` that resets it: one shared, mutable data for every small map, a copy of the static `ctx` of C (its comment says HACK), kept because a switch of the screen during the move of the ships restarts the blink of the move (the seed of the stars follows it); a task owning the blink, with the switch as an event to it, would be the form of #79 | excerpt | open: to discuss |
| #106 | Excerpt, good (#65): `src/ui/classic/uiintro.atm`, `ANIMS` and the task `Anim`: the seven loops of C (40 lines each, the same but for the frames, the sounds and the delays) are one task over a list; a skip ends the loop of `Intro` with `until !(await Anim(objs, a))` | excerpt | done 2026-12-15 |
| #107 | g3, the hardware of pico (#49): a spike (2026-12-15, in the scratchpad, not committed) on `ia-atmos/env-pico` c1c0faf and lang c10a3a1f, with `libsdl2-{ttf,image,gfx}-dev` installed: a program with `[ env=["../env-pico/"] ]` builds; `pico.set.dim(['!', w=320, h=200])`, each frame the 64000 indices mapped through 256 entries of 4 bytes (`to.bytes([r, g, b, 255])`, `vector.join`), `pico.layer.pixmap [pixels=[w=, h=, data=]]`, `pico.output.draw.layer(l, ['!', x=0, y=0, w=320, h=200, anchor=:NW])`, `present`: the screenshot (headless, `SDL_VIDEODRIVER=offscreen`) is the buffer pixel by pixel. Plan: `hw/video.show` draws so; the clock and polls of `uiobj.run` from `pico.input.event(ms)`; keys and their modifiers to `kbd`, the mouse from the window to 320x200; the window scaled (#50); the sound left out (XMI and VOC of MOO1, not in pico) | work | in progress (the author, 2026-12-15: "Sim"): `src/hw/pico/hwpico.atm` and the program `src/1oom_pico.atm` (its `.cfg`: env-pico checked out next to the repository); the window 960x600 (scale 3); a poll waits up to 10 ms for an event (the SDL_Delay of C) and ends at a press or a release of a button (a click in one poll would be no change); pico reads the buttons when it reads an event, so a short click names none (the press is then of the left one); the mouse of pico is a float. Tried on Xvfb with xdotool: the main menu by keys and clicks, a new game, the help, the star map, a turn. `tst/pico.sh` repeats the trial (Xvfb, xdotool, import: no error, each grab differs from the one before). The keys by their tag first (Enter is the character 10 in pico), and a letter with shift (or caps) types its capital (pico gives the letter of the key; C takes it from the text input of SDL): a name typed (Kirk) on Xvfb. The symbols with shift as on a US keyboard (pico gives the character of the key). Not done: the sound, the key repeat, other layouts of keyboard, the cursor of the system hidden (pico has no call for it) |
| #108 | The review against `PORTS.md` and `IDIOMS.md` of lang (028a95ad), asked by the author through `atmos` (2026-12-16: "State variables must go!!!", "Seria mais rever e ajustar o que não foi feito direito"; the author here: "1") | work | in progress 2026-12-17. Done: no `await` in the middle of an expression (`uiwidget.Choice`; 79 places); `doc/state.md` (every state variable left in ui/classic, its class, what removes it; the control state of the save apart); removed, with classic 45/0 after each commit: the results held in vars (switch, bomb, election, map, game options, main menu, spy, fleet, specs, races), the skips of the animations, the flags of uinewtech, `flag_scrap_for_new_design`, the scan flags of the battle, `in_frange` of the transport, the flags of the star text and the pan, the first frame of the news and the counter of its fade, the dead blocking waits of uidelay; `doc/loc.md`, `doc/fidelity.md`; the README pins env-pico. Then (2026-12-17, the author: "siga"): the eight star map screens end by break (leave, with_accept, with_finished, view_star go), the planets (done, chosen), show_switch of the battle, and ui_main_loop_action with _prev/_next, opponi and scrapi (each screen returns the next one; the turn keeps the current one in a local). The full suite under ASAN passed (classic 45/0 included). Left (gaps): (1) the medium state variables of `doc/state.md` (the modes of a screen that change its objects: `scrap` of the fleet, `trans` of the planets, `d.tr.other`, `flag_name` of the design, which need two phases with the end of the frame shared; `tail`; the "first" flags across screens; `page_seq` of the menu) and the hard ones (the counters of animations in the draw callbacks, P6; `news.flag_also`, `finish_mode`, `objs_live`), which need the loops of the logic as tasks; (2) section 7: the screens draw by the callback of uiobj, as C, not a task per thing drawn (the P6 counters come from it); (3) section 10, `doc/bench.md`: done 2026-12-18 (`tst/bench.sh`; the port takes 55 to 97 times the CPU of the C and 4 to 11 times its memory, 9 to 12 ms a frame against a wait of 55 to 220 ms; the profile points at `a_clrs` and the indexing of the runtime, `build_colortables`, the visibility of the turn); (4) section 12: `doc/compiler.md` done 2026-12-18 (the changes of the language with their counts, the gaps, what worked); `doc/case-study.md` done 2026-12-18; (5) section 11: ASAN not run on the interface of 1993 (g2, g3). Then (2026-12-17, evening): the modes and first-time flags as phases and steps, classic 45/0: the fleet (`scrap`), the planets (`trans`), the design (`flag_ret`, `flag_name`, `copied`, `tail`, `done`, `sel`: the list awaited at the choice, the pool aborted and made again), SelectFromList4 (`first_page`, `tail`, `copied`; its page made again is not reached by any session: the lists of the start have one page), TextEdit (`flag_mouse_button`, `flag_quit`, `flag_got_first`), the main menu (`refresh`, `fade_first`), uinewtech (`flag_fadeout`, `flag_copybuf` from `cur_source`, `dialog_type`). Left, with the reasons in `doc/state.md`: `d.tr.other` (drawn), `the_bt` (the callback of uiobj keeps it: an escape), `d.fadein` of the new game, `flag_pal` of the star view, `flag_over` of the ground, the P6 counters and the globals of uiobj |
| #109 | A new step (the author, 2026-12-17: "2"): the state that the interface of 1993 keeps between the calls of the logic (`news.flag_also`, `finish_mode`, `objs_live`, the counters of animations of the battle) goes into tasks that live across the calls. The logic stays functions, as C (the text interface and the oracles do not change): at the start of a sequence (`news_start`, `battle_init`, `audience_start`) the interface spawns a session task in a pool of its module; each call of the logic arms a waiter, emits the call to the session, and runs the rounds until it answers; what C keeps in globals between the calls is the position in the session. Order: the news (pilot), then the battle, the audience, the move of the ships | work | in progress: the news done (a session of the interface: the logic of the news is a sequence of calls, not a loop); the battle (the author, 2026-12-17: "2", the loop of the logic as a task): `WithHuman` and the 17 functions of the logic that reach a hook that waits are tasks (14 of game_battle, 4 of game_ai_classic: `Attack`, `ItemMove`, `Special` (a pair, as a task gives one value), ...); `handle_all` spawns the battle and gives it to `ui.run_task` (the rounds of uiobj in the interface of 1993; at once in the text one, whose hooks end inside their spawn); the hooks that wait are tasks of both interfaces (the 20 wrappers of spawn and run of the interface of 1993 go); the audience the same (`GameAudience` and the 17 functions of game_audience that reach a hook, tasks; its 10 hooks tasks of the three interfaces; the turn, the text races and the state test spawn it and give it to `ui.run_task`; the interface of 1993 awaits it); the move of the ships: the port had turned it inside out (the logic gave `start` and `step` to the interface, which ran the loop: continuation passing, with `move_back` and `frame` kept between the calls); now `MoveShips` is a task of the logic with the loops of C (players, then at most 20 frames), awaiting `ui.gmap_player` and `ui.gmap_frame` (ui_gmap_basic_* of C), and `move_back` and the counter are the position in the code. Left in the interface of 1993: the state of the battle between hooks (`ctx.objs_live`, the counters of the animations in the draws, the pool `objs` of the module) and `finish_mode`; they go when the drawing of the battle is a task of its own |
| #110 | lang main `a18129be` (the events, relayed by `atmos` 2026-12-17, the author: "A: 1"): `pub` and `t.ret` are gone, `await T()` gives the value only | work | done on lang `0189e279`: the record of each object of uiwidget is the field `task.obj` (`t.obj`, 93 sites in uiwidget, uidesign, uisave); `uiobj.run` and `ui.run_task`, functions, read the value of a task that ended by awaiting it in a task of their own (an await of an ended task gives its value at once); no `await` took two values, no `emit @:task`. The whole suite passed plain (109 saves, state 2834, moo13 110, cmdline 31, classic 45, every oracle identical); ASAN passed too (the same counts; 2026-12-17). Two builds at the same time in one directory share the cache of the compiler (`build/<hash>`) and break each other (a link without its objects, or a module left nil): each suite in a directory of its own (lang `a782c5fc` locks the cache: safe again once the pin includes it) |
| #111 | env-pico `eeaf49d5` (atmos#226, relayed by `atmos` 2026-12-17): the C drops key repeats, a held key gives one `:key.dn` a press; `hwpico.atm` forwards Backspace and the arrows to kbd, so a held key no longer repeats in the game (text entry) | note | the pin is `c1c0faf`, before it: when the pin moves past it, check against the oracles (1oom with SDL repeats held keys); ask the author there only if fidelity needs the repeats |
| #112 | lang main `2bbc8ab6` (atmos#229, relayed by `atmos` 2026-12-17, the author: "acho que ficou pior" without pub): inside a task `pub` is the self reference, `task` is only the keyword | work | on lang `d31aed06`: `task.obj` -> `pub.obj`, 55 sites, all in uiwidget (no `@task`, no other `task` as a value); the README pins it. Every oracle identical, plain and ASAN (109 saves, state 2834, moo13 110, cmdline 31, classic 45, the unit suites); master `35133a4` |
| #113 | The sound on pico (g3): env-pico plays only WAV files (`pico.output.sound`, SDL_mixer), the sounds of MOO1 are in the LBX (`fmt_sfx`, `fmt_mus`) | skipped | the author, 2026-12-18: "Pular som" |
| #114 | Standing rule (the author, 2026-12-18, "3A"; lang `ea82ab5e`, PORTS.md section 0, relayed by `atmos`): before porting or reworking any state machine (phases, modes, states), write its transitions as a table (from, event, to), then the nested skeleton (labels `::x::`, `watching`, `loop`, `...` for bodies), and show both to the author here; the code waits for his review. The state is where the code is (labels, not variables); a transition is a sequence or a nesting | rule | standing. The phase reworks of 2026-12-17 (fleet, planets, design, SelectFromList4, TextEdit, main menu, newtech) came before it, with parameters and steps rather than labels and `watching` |
| #115 | With `-uiextra`, the switch of the weapon group in the design ended the port: `WEAPON_GROUP_NUM` was not exported by `game_design.atm` (nil in a `%`). Found by the new case `design-pages`, 2026-12-23 | bug | fixed (the author: "Siga recomendações"); `news.NONE`, not exported either (no effect), too. Both are the only fields read and never written that a script found |

## Pause

Implementation paused from 2026-11-26; on Saturday 2026-11-28 he asked
for a wake on Wednesday 2026-12-02 10:00 (America/Sao_Paulo), scheduled.
Open then: #34 (`@(name)` to `@name`, recommended
first); #30. Excerpts not yet seen: #32, #33 (#17 skipped by
him, #18 seen).

## A. Decisions waiting for an answer

Each has the option recommended by this session. Asked one at a time.

- #2 Three commits of 2026-11-17 (`0d492fe`, `90e0bd7`, `7c8e0d7`) have
  the trailer in the title line (a missing blank line). Recommended:
  leave them; rewriting needs a forced push to `master` (and the rule of
  work with no input forbids rewriting history).

## B. Work known and not done

- #23 (settled 2026-11-26): the port may now leave the shape of the C
  (globals, tables of pointers, the split in functions) for idiomatic
  Atmos. The checks against the C stay the criterion: the sessions of
  `tst/cmdline.sh` and the saves compare the whole program; `tst/state.sh`
  calls functions of the port by name, so a function that is merged or
  split takes its op of `state.atm` along.
- #29 (settled 2026-11-26) rules the rework. #25 and #28 are reverted:
  the rules of the game, wrong ones of MOO1 included, and their options
  stay as in 1oom. #26 stands (the bugs of safety and of the language).
  Order: (1) the local fixes of #26 in the C of the checks, and the port
  correct there; (2) config and options (#24); (3) the saves (#30) and
  their checks; (4) style and integers module by module (#23, #27).

The port goes in the order of decision 5 (see "Settled"). The checks are
in `tst/` (`tst/all.sh DATADIR SAVE...` runs them all).

- Step 1, the save: **done** (2026-11-17). `tst/save.sh`: 109 saves of 5
  games, byte by byte and field by field against the C. The slots and
  paths of the saves (#3): **done** (2026-11-20), `tst/save-slots.atm`.
- Step 2 (#1), the data tables of the LBX of the logic: **done**
  (2026-11-20, by the session, to be confirmed). `lbx.c` (`tst/lbx.sh`:
  every item of the 33 files), `game_aux.c` (`tst/game_aux.sh`: the
  tables of `research`, `diplomat`, `eventmsg`, `firing`, and the
  distances of the stars of 5 saves), with `util_math.c`
  (`tst/util_math.sh`: 3000 random points) and `os/unix/os.c`.
  `names.lbx` is read by `lbx.atm`; the code that uses it is in
  `game_new.c`, step 3.
- #4 **done** (2026-11-20): `game_shiptech.c` (its tables, converted by
  `tools/game_shiptech.py`; `tst/game_shiptech.sh`: 2231 fields),
  `game_techtypes.h`, `game_shipdesign.c` (`tst/game_shipdesign.sh`),
  and `game_str.c` (converted by `tools/game_str.py`; `tst/game_str.sh`:
  1177 strings).
- #8 Step 3, a new game from a seed: **done** (2026-11-22).
  `game_new.c`, with `rnd.c`, `comp.h`, `game_num.c` (converted by
  `tools/game_num.py`), `lib_strcpy`, `util_trim_whitespace`, and the two
  functions of the classic AI for a new game. `tst/game_new.sh`: 336 new
  games (2 to 6 players, all sizes and difficulties, fixed and random
  races and banners, one or more humans, both galaxy generators, with
  and without nebulas, 6 seeds), each saved byte by byte as the C. The C
  driver (`tst/c/game_new.c`) gives the same save as the init save of
  `1oom_cmdline`. Not ported: `game_generate_load` (it throws), which is
  only called when `game_num_update_on_load` is false (it is true).
- #9 Step 4, the turn: **done** (2026-11-25). Done (2026-11-22): `game_tech.c` and
  `game_misc.c` (all of them), with two functions of `game_planet.c` and
  `lib_sprintf`. Done (2026-11-23): the logic of `game_planet.c`; all of
  `game_fleet.c`, `game_stat.c`, `game_design.c`, `game_diplo.c`,
  `game_spy.c`, `game_bomb.c`, `game_ground.c`, `game_news.c`,
  `game_election.c`, `game_event.c`, `game_audience.c`, `game_end.h`, the
  ship names (`game_str_shipnames.c`), `strbuild` and `lib_strcat`; and
  every phase of `game_turn.c`. Done (2026-11-25): `game_turn_process`,
  `game_parsed.c`, `game_battle.c`, `game_battle_human.c`,
  and all of `game_ai_classic.c` (step (e) of decision 5, done with the
  turn: new game, techs, bombs, ground combat, votes, events, diplomacy,
  audiences, the battle AI, and the turn p1/p2/p3). `src/ui.atm` holds the
  functions of `ui.h` that the logic calls: each is a `var` that an
  interface sets; unset, it throws (by the session, reversible).
  Checked by `tst/state.sh`: on the 109 saves, 22 groups of operations
  (2398 runs; the earlier sixteen, plus battles, the AI diplomacy twice,
  the AI designs/sliders/spies by year, eight turns of the AI fleets, and
  ten whole turns of `game_turn_process`),
  the whole state and what the operations print compared with the C after
  each. The C driver includes `game_turn.c` to reach its static phases.
  Both drivers have an interface that prints each call and answers by
  fixed rules; no function of the AI is replaced any more. Where C reads
  memory that was never set (the stack of an earlier call, a pointer to a
  stack that is gone), the checks leave that value out of what they print.
  `game_ai.atm` no longer includes `game_ai_classic.atm` (an include cycle
  left a table undeclared): the main program includes it, and at its end
  it sets `game_ai` and `game_ais` (by the session, reversible).
  Found on the way: in `tbl_shiptech_weap` the weapon "none" had
  `is_bio = 0`, which is true in Atmos; `tools/game_shiptech.py` now
  writes a C bool as `false`/`true`. Next: step (f), the textual
  interface (`c/src/ui/cmdline`).
- #14 Step (f), the textual interface, in course (approved: decision 7).
  The oracle: `1oom_cmdline` (hardware `nop`) fed from the standard input
  is deterministic (with a fixed time of day, `tst/c/fixtime.c`, for the
  random seeds); its output, exit code and every file it writes are
  compared (`tst/cmdline.sh`: 31 sessions). Done: (1) the logic it needs
  (`game_turn_start.c`, `game_cheat.c`, 2026-11-26, group 23 of
  `tst/state.sh`); (2) the input, the turn loop and `main_do`; (3) every
  screen of `ui/cmdline`; (4) `options.c`, `cfg.c` (the config file),
  `main.c`, the PBX files (`pbx.c`, `game_strp.c`, `game_nump.c`, with
  `-dumpstr`/`-dumpnum`; tables generated by `tools/game_strp.py` and
  `tools/game_nump.py`), all 2026-11-26. Done too: the saves of MOO 1.3
  (`game_save_moo13.c`, generated by `tools/game_save_moo13.py`;
  `tst/moo13.sh` makes each save of the C into a `SAVE1.GAM` with
  `1oom_saveconv`, in a temporary directory, and compares the loaded
  state: 109 saves, 0 failed). In C `st_shld_absorb` is U16 over a `uint8_t` field: the port
  reads and writes the next byte (`tech_i`) as C does. At each big step,
  screenshots for the author (his request, 2026-11-26): `tst/shots/shot.sh`
  opens a save of the port in the interface of 1993 (the C) on a virtual
  display.
- #13 With no target (`target_i == -1`), `game_battle_ai_best_range` and
  `get_possible_distance_increase` read `bt->item[-1]` (undefined
  behaviour, before the table). On x86-64 these are the bytes of `bt->s[0]`
  and `bt->s[1]`; `bt_item` in `game_ai_classic.atm` builds that item from
  them, so the result is the C's (the checks met it on 5 of 8 saves). By
  the session, to be confirmed; a bug to report to the original project
  is not reported (nothing goes upstream).
- #11 In `game_turn_transport`, when the owner of the transports has
  combat transporters and the planet has no owner, C reads
  `g->eto[p->owner].have_sub_space_int` with `p->owner == PLAYER_NONE`,
  past the end of `eto` (undefined behavior: it reads the bytes of
  `srd[0]`). The port throws there instead of guessing. Not met in the
  checks yet. To decide when it is met (it may be a bug to report to the
  original project, which is not done: nothing goes upstream).
- #12 gcc gives an enum with no negative value the type `unsigned int`
  (`player_id_t`, `difficulty_t`, `treaty_t`, ...). An `int` that may be
  negative, divided by or compared with such a field, is converted to
  unsigned. Met twice: `game_diplo_act` (`dv /= (g->difficulty / 2 + 1)`
  with `dv < 0` gives a huge positive `dv`: relations go to 65 instead of
  down), and `-1` kept in a `player_id_t` (`sabotage_spy`), which reads
  back as `0xffffffff`. Both reproduced in the port (`u32`, `i32`). To
  look for in every module still to port (the AI above all).
- #10 A test program of the port takes ~50 s for the C compiler (the
  generated C of the tables of strings and ships); it then runs in
  0.1 s. Not a blocker; to tell `atmos-lang` if it grows.
- #5 `log.atm` writes the errors to the standard output (Atmos has no
  standard error), and holds `hw_log_*` until the hardware of pico.
- Reading a file is slow (`cfile_read` takes byte by byte with
  `string.byte`): `tst/lbx.sh` takes 30 s. Not a problem yet.
- The pointers of C into the LBX data that the logic only reads are
  copies here (`game_aux.atm`, see its top). A pointer that is written
  through will need a buffer and a position, as `lbx.atm` does.

The environment, to rebuild in a new container:

- The oracle of the logic, in `c/build-native/` (ignored by git), from
  `c/`: `autoreconf -fi`, then `../configure --disable-uiclassic
  --disable-hwsdl2 --disable-hwsdl1 --disable-hwalleg4
  --without-readline --without-samplerate`, then `make`. It gives
  `1oom_cmdline` (hardware `nop`) and the tools, with `1oom_saveconv`.
  It is deterministic: the same seed and commands give the same saves.
- The oracle of the interface of 1993 (`1oom_classic_sdl2`) builds once
  `libsdl2-dev` and `libsdl2-mixer-dev` are installed with `apt-get`.
- The LBX files: not in the repository; a new container needs the zip
  the author uploaded, unpacked outside the repository (they were in
  `/home/user/moo-data`).
- The compiler: `ia-atmos/lang`, `main`, built with `make`. Last checked
  at `8c9453c` (2026-11-18): `tst/save.sh` passes on the 109 saves.

## C. Reported or decided, and not acknowledged

- #7 2026-11-20: by the rule of work with no input (atmos-lang#95,
  relayed by `atmos-lang` from the author's words; read in
  `ia-atmos/lang` `.claude/plans/TODO.md`), #1 (step 2), #3, and #4 were
  done without his answer, each checked against the C. #1 is marked "by
  the session, to be confirmed": it can be undone by reverting its
  commits.

- #6 2026-11-17: step 1 (the save) done, and how the C becomes Atmos (in
  `README.md`): the state is a tree of tables with every field of C,
  each value kept as C keeps it (`i16`, `u8`, ...), `bool` as booleans,
  `char[]` as vectors of bytes, `if (x)` as `if x != 0`. On 2026-11-18
  the author asked how the structure looked; answered with the C and
  the Atmos side by side.

## Settled

Before the rule of `#N`, with their old numbers:

- 1 (2026-11-14): the port goes on. The license stays the GPL-2: the
  port is a derivative work of 1oom, whose sources are GPL version 2
  with no "or later", so no more permissive license is possible. The
  readme has the notice at its top. Nothing goes back to the original.
- 2 (2026-11-17): the author sent the LBX files. The 33 of
  `c/doc/lbxmd5.txt` match (two more, `reqd.lbx` and `snddrv.lbx`, are
  not used by 1oom).
- 3 (2026-11-14): the version to port is `master` (`42e9c0b`).
- 4 (2026-11-17): everything is ported to Atmos, the state included:
  `struct game_s` becomes Atmos tables, and the save is rewritten.
- 5 (2026-11-17), as recommended: from the bottom, checked by the save at
  each step. (a) The save. (b) The data tables of the 5 LBX of the
  logic. (c) A new game from a seed: the save of turn 0 equal to the C.
  (d) The turn, one phase at a time (`game_turn_process` calls about 60
  functions): a small test driver in C (not part of the port) loads a
  save, runs one phase, and saves; the Atmos does the same; the saves
  must be equal. (e) The AI. (f) The textual interface, the game played
  whole with no screen. (g) The interface of 1993 over pico.
- 6 (2026-11-17), as recommended: for fidelity, the same buffer of
  320x200 with a palette, shown on pico as one image per frame, so the
  checksum of the screen per frame is the oracle. Later, the drawing
  redone with the operations of pico. The data tables of the LBX of the
  logic are decoded into Atmos tables from the start.
- 7 (2026-11-17), as recommended: the logic, the textual interface, and
  the interface of 1993 are ported. The tools stay only in `c/`, as help
  to the oracle; the three hardware backends are replaced by pico.
- 2026-11-17, asked by the author: the original C moved to `c/`, the
  same tree as `42e9c0b`. The root keeps the notice in `README.md`,
  `COPYING`, a `.gitignore` for the LBX files, and `.claude/`.

Other sessions:

- Since 2026-11-24 (atmos-lang#119, approved by the author; handoff in
  `ia-atmos/lang` `.claude/plans/261124-atmos.md`): coordination, status
  and questions for the author go to `atmos`
  (session_011eECohhJbc4GMpAj3yyeEo); measurements of the ports and the
  merges into `main` stay with `atmos-lang`. Item numbers stay local to
  this session (`#N` here, `pico-1oom#N` outside), as confirmed by the
  author on 2026-11-25 (only `atmos` and `atmos-lang` share `ISSUES.md`).
  The pause until next week's credits ended on 2026-11-25 (relayed by
  `atmos`): approved work and the rule of work with no input resume.
- Findings about `pin` go to `atmos-pin`
  (session_011eECogSDhkVfyt7qme5DLh), with a small program; everything
  else of the compiler to `atmos-lang` (session_011eECogKVQ7ZzmWCoMST2wK).
- `t@0.x` was lexed as the invalid number `0.x`. Since `ia-atmos/lang`
  `61979ce` (2026-11-20) a dot belongs to a number only before a digit,
  so `t@0.x` is the field `x` of `t@0`. The port still writes `t@(0).x`,
  which stays valid.
- The rules of `pin` changed three times (2026-11-15, twice on
  2026-11-17), then were declared stable (`1746969`). The port was
  migrated once: five `pin` given away by their block became `val`.
  Later changes (`7480111`, `8c9453c`) needed nothing.
- 2026-11-19: the author declared the rules of `pin` stable
  (atmos-pin#9), as in `ia-atmos/lang` `8361f88` (manual: "Lexical Memory
  Management", "Pin", "Set"; summary in `.claude/plans/TODO-pin.md`,
  "Stable (2026-11-19)"). The port passed its tests with that compiler
  before the merge (atmos-lang#81): nothing to migrate.
- 2026-11-20: the compiler (`692af43`) has numeric build options, off by
  default. (renamed in `d19d40f`: `ATMOS_FLOAT`, `ATMOS_INTEGER`, `ATMOS_CLOCK`). The port needs the default: `ATMOS_INTEGER=32` would break
  `ctypes.atm` (`u32`, `i32` need integers wider than 32 bits), and
  `ATMOS_FLOAT=32` is not wanted where C uses `double`.
