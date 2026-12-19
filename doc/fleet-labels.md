# The fleet screen (`uifleet.atm`, `Fleet`)

## Transitions

| from | event (the meaning of the input) | to |
|---|---|---|
| `::browse::` | `:ok`, `:esc` | leave, `:starmap` |
| `::browse::` | `:view` | leave, `:specs` |
| `::browse::` | `:line [i]` | leave, `:enroute_sel` or `:orbit_own_sel` |
| `::browse::` | `:scrap` | `::scrap::` |
| `::browse::` | `:up`, `:down`, `:wheel`, `:sort [i]` | `::browse::` |
| `::scrap::` | `:ship [i]` | leave, `:mustscrap [i, back = :fleet]` |
| `::scrap::` | `:ok`, `:esc`, `:view`, `:line [i]` | leave, as in `::browse::` |
| `::scrap::` | `:up`, `:down`, `:wheel` | `::scrap::` |

`:scrap` is not offered in `::scrap::` (its button is drawn pressed), and
`:sort` neither (the areas of the designs take the place of the sorts);
`:ship` is offered only in `::scrap::`. What the frame offers is read
from the label (`pub ?? ::scrap::`).

## Skeleton

```
task Fleet (g, api) {
    ...                                     ;; the list, the callback
    var inp = await uiwidget.Input([])      ;; the first input, no objects
    val _, next = do :leave {
        ::browse::
        loop {
            ... handle(inp)                 ;; a choice that leaves: escape :leave
            until inp.v == :scrap
            set inp = await Frame(..., pub ?? ::scrap::)
        }
        ::scrap::
        loop {
            val i = await Frame(..., pub ?? ::scrap::)
            ... handle(i)                   ;; a choice that leaves: escape :leave
        }
    }
    ...
    next
}
```
