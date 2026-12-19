# The list of a part of a design (`uiwidget.atm`, `SelectFromList4`)

## Transitions

| from | event (the choice of the frame) | to |
|---|---|---|
| `::first::` | `:esc`, an item enabled, `:switch` | leave, the choice |
| `::first::` | anything else (a page up or down, the wheel, a move of the keyboard past an end) | the end of the first frame (it copies the screen), then `::list::` |
| `::list::` | `:esc`, an item enabled, `:switch` | leave, the choice |
| `::list::` | anything else | the end of a frame, `::list::` |

A move of the page (up, down, wheel, the keyboard past an end) makes the
page again inside the step: `abort objs`, then its objects spawned again
into the same pool, as C's table cleared. The selection before the list
(`cur`) leaves with the choice (`escape :leave, r, cur`), to put it back
on Escape or on the switch.

## Skeleton

```
task SelectFromList4 (...) {
    ...                                     ;; the list, its first page offset
    val _, res, curval = do :leave {
        pin objs = tasks()
        ...                                 ;; the first page; cur
        do {
            ::first::
            val r0 = await Sel4Step(p, objs)
            if r0 { escape(:leave, r0, cur) }
            await Sel4End(p, objs, true)    ;; the first end copies the screen
        }
        do {
            ::list::
            loop {
                val r1 = await Sel4Step(p, objs)
                if r1 { escape(:leave, r1, cur) }
                await Sel4End(p, objs, false)
            }
        }
    }
    ...                                     ;; the result of C
}
```
