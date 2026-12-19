# The text edit (`uiwidget.atm`, `TextEdit`)

## Transitions

| from | event (a key or the mouse) | to |
|---|---|---|
| `::fresh::` | a character typed, Left, or Backspace (which clears the text) | `::editing::` |
| `::fresh::`, `::editing::` | Return | leave, `:return` |
| `::fresh::`, `::editing::` | Escape | leave, `:esc` (cancelled) |
| `::fresh::`, `::editing::` | a mouse button | leave, `:mouse` |
| `::fresh::`, `::editing::` | Right, Delete, a key not taken | the same phase |
| `::editing::` | a character, Left, Backspace (one character) | `::editing::` |

In `::fresh::` the text is the one given; the first key taken replaces
it (Backspace clears it all, as C's `flag_got_first`). `EditKeys` reads
the phase from the label of `TextEdit` (`ed ?? ::fresh::`).

## Skeleton

```
task TextEdit (pools, p, w, buf, ...) {
    ...                                     ;; the text, its first frame
    val _, r = do :leave {
        do {
            ::fresh::
            val r1 = await EditKeys(pools, p, t, pub)   ;; until left or :first
            if r1 != :first { escape(:leave, r1) }
        }
        do {
            ::editing::
            val r2 = await EditKeys(pools, p, t, pub)   ;; until left
            escape(:leave, r2)
        }
    }
    ...                                     ;; the text back in buf
    r == :esc
}

task EditKeys (pools, p, t, ed) {
    loop {
        val got = loop { ... }              ;; the cursor blinks until a key or the mouse
        until got == :mouse, :mouse
        ...                                 ;; the key, edit_key
        until key == RETURN, :return
        until key == ESCAPE, :esc
        until (ed ?? ::fresh::) && took, :first
    }
}
```
