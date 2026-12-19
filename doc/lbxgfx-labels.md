# The cut decoder of an image (`lbxgfx.atm`, `draw_pixels_offs`)

A column of an image of MOO1 (format 0) is a list of runs; the decoder
draws `h` rows from row `yskip`. In C (`lbxgfx_draw_pixels_offs_fmt0`) it
is a set of labels and gotos; the port had a variable `st` (`:skip`,
`:run`, `:skipped`, `:pixels`, `:done`) tested at each turn of a loop.
Now the labels are those of C, and a transition is a `goto` (or the next
statement).

## Transitions

| from | condition | to |
|---|---|---|
| `::skip::` | no rows left to skip (`ylen == 0`) | `::run::` (the next statement) |
| `::skip::` | the rows to skip end inside the gap before a run | `::skipped::` |
| `::skip::` | a run of plain pixels skipped whole, more runs | `::skip::` |
| `::skip::` | a run of plain pixels cut by the top | `::pixels::`, from the image |
| `::skip::` | a compressed run cut by the top at a pixel, or at a repeat | `::pixels::`, from that pixel (`:one`) or repeat (`:rep`) |
| `::skip::` | the runs end while skipping | the end of the column |
| `::run::` | — | `::skipped::` |
| `::skipped::` | — | `::pixels::`, from the image |
| `::pixels::` | more runs (`len_total != 0`) | `::run::` |
| `::pixels::` | no more runs | the end of the column |

`entry` stays: it is where the first turn of the loop of the pixels
starts (C jumps into the middle of that loop), set by the transition and
back to `:pix` after the first turn.

## Skeleton

```
loop x in w {
    ...                                     ;; the column, its header
    var entry = :pix
    do :col {
        ::skip::
        if ylen != 0 {
            ...                             ;; goto ::skipped::, ::skip::, ::pixels::, or escape :col
        }
        set ylen = h
        ::run::
        ...
        ::skipped::
        ...
        ::pixels::
        loop { ... }                        ;; the pixels of a run
        if len_total != 0 { goto ::run:: }
    }
}
```
