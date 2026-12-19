# The design screen (`uidesign.atm`, `Design`)

## Transitions

| from | event (the meaning of the input) | to |
|---|---|---|
| `::unnamed::` | `:name` (the text typed, Return) | `::named::` |
| `::unnamed::`, `::named::` | `:cancel`, `:esc` | leave, the design not built |
| `::unnamed::`, `::named::` | `:build` | leave, the design built |
| `::unnamed::`, `::named::` | a part (`:armor`, `:shield`, `:man`, `:engine`, `:comp`, `:jammer`, `:spec [i]`, `:weap [i]`) | the list of that part (inside the step), then the same phase with the objects made again |
| `::unnamed::`, `::named::` | `:hull`, `:clear`, the counts of the weapons, the look | the same phase |
| `::named::` | `:name` | `::named::` |

In `::unnamed::` the name of the design follows the hull (read by the
step from the label of `Design`, `dsg ?? ::named::`); the first frame of
`::unnamed::` is the first of the screen, whose end copies the screen
(`dsg ?? ::unnamed::`).

A list is not a phase of the screen: it is awaited at the choice, in the
step (`abort objs`, then the list, then the objects made again into the
same pool), as C's table cleared.

## Skeleton

```
task Design (g, gd, api) {
    ...                                     ;; the data, the callback
    val _, r = do :leave {
        pin objs = tasks()
        ...                                 ;; the objects, the help
        do {
            ::unnamed::
            val r1 = await Frames(u, objs, pub)     ;; until left or :name
            if r1 != :name { escape(:leave, r1) }
        }
        do {
            ::named::
            val r2 = await Frames(u, objs, pub)     ;; until left
            escape(:leave, r2)
        }
    }
    ...
    r == :build
}

task Frames (u, objs, dsg) {                ;; Step and End, the first End copies in ::unnamed::
    ...
}
task Step (u, objs, dsg) {                  ;; input, handled; a list awaited here
    ...
}
```
