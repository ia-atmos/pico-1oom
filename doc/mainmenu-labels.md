# The main menu (`uimainmenu.atm`, `MenuDo`, `Page`, `Frame`)

The menu is a stack of pages; a page is a task (`Page`) with its objects,
and the menu (`MenuDo`) runs one page after another until an item gives
an action. The page number of C (`current_page_i`, the stack) is data:
which page the items come from.

A page used to be told apart from the next one by a counter
(`page_seq`), read after each `await Frame(...)` to see whether an item
had loaded another page. Now loading a page is a result: `push_page` and
`pop_page` give `:page`, the action of an item passes it on, and `Frame`
gives it as its value.

## Transitions

| from | event (the input of a frame) | to |
|---|---|---|
| a page | an item of type return (new game, load, quit, ...) | leave the menu, the action |
| a page | an item of type page | the next page (pushed), which ends this frame with its objects |
| a page | an item of type page back, Escape with no item under the cursor | the page before (popped), the same |
| a page | an item of a value (+, -, wheel, shift) | the same page |
| the first page after a game | its first frame | a fade in, then frames |

## Skeleton

```
task MenuDo (d) {
    ...                                     ;; the palette, the first page pushed
    var r = await Page(d, nil, fade)
    loop {
        while r.next                        ;; another page: it ends the frame
        set r = await Page(d, r, r.fade)
    }
    r.act
}

task Page (d, after, fade) {
    pin objs = tasks()
    ...                                     ;; the objects of the items
    var act = ...                           ;; the first frame (or the end of the one that loaded it)
    if act == :page { return [next = true, ...] }
    if fade { await uipal.Fadein(...) }
    loop {
        await uidelay.Delay(2)
        until act != nil
        set act = await Frame(d, objs)
        if act == :page { return [next = true, ...] }
    }
    [act = act]
}
```
