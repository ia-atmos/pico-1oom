# The planets screen (`uiplanets.atm`, `Planets`)

## Transitions

| from | event (the meaning of the input) | to |
|---|---|---|
| `::list::` | `:ok`, `:esc` | leave the screen |
| `::list::` | `:planet [pli]` | leave the screen, the planet in focus |
| `::list::` | `:trans` | `::trans::` |
| `::list::` | `:up`, `:down`, `:wheel`, `:sort [i]`, `:minus`, `:plus`, `:tax`, `:alt_moola` | `::list::` |
| `::trans::` | `:planet [pli]` | `::transfer::` of the reserve to `pli` |
| `::trans::` | `:ok`, `:esc` | leave the screen |
| `::trans::` | `:up`, `:down`, `:wheel`, `:sort [i]`, `:alt_moola` | `::trans::` |
| `::transfer::` | the dialog ends | `::list::` (the list made again) |

In `::trans::` the frame offers neither the transfer button nor the tax
(read from the label, `pub ?? ::trans::`), and its cursor is that of a
transfer.

## Skeleton

```
task Planets (g, api) {
    ...                                     ;; the list of the planets
    loop {
        ...                                 ;; production, callback
        val _, r = do :chosen {
            pin keep = tasks()              ;; the alt string, for the list
            var inp = await uiwidget.Input([keep])
            do {                            ;; the labels before any declaration
            ::list::
            loop {
                ... handle(inp)             ;; leave or a planet: escape :chosen
                until inp.v == :trans
                set inp = await Frame(..., pub ?? ::trans::)
            }
            ::trans::
            loop {
                val i = await Frame(..., pub ?? ::trans::)
                ... handle(i)               ;; leave or a planet: escape :chosen
            }
            }
        }
        until r == :done
        do {                                ;; a label comes before any declaration of its block
            ::transfer::
            await Transfer(d)
        }
    }
    ...
}
```
