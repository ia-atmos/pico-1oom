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
