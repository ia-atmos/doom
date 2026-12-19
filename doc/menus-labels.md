# The menus: their phases

`menu.atm`, task `Menus`. Written in the review of 2026-12-19 from the
code, which predates rule 3A. The phases are nested tasks.

## Transitions

| From | Event | To |
|---|---|---|
| closed | a key that opens a menu (escape, F1, F2, F3, ...), or `:m.open` | open (the menu of the key) |
| closed | a key of an action with the menus closed (quick save, quit, ...) | the action, then closed or open |
| open | a key on an item: its action (`Act`) | the action; then open, or closed (an action that asked closes them: D12) |
| open | escape, back to the first menu | closed |
| any | `:m.quit` (the button of the window) | the question to quit |
| an action | a question (`Ask`) | asking, until a key answers; then the action goes on |
| the save menu | a slot chosen | typing its name (`SaveSelect`), until enter or escape |

## Skeleton

```
task Menus () {
    stage <:m.key || :m.draw || :m.quit> {
        par {
            ...                                 ;; the skull blinks (a frame, data)
        } with {
            loop on :m.draw { ... }             ;; the menu on screen
        } with {
            loop {
                watching :m.quit {
                    loop {
                        await Closed()          ;; until a menu opens
                        await Open()            ;; until the menus close
                    }
                }
                ...                             ;; the question to quit
            }
        }
    }
}
task Ask (text, question, quit) { solo <:m.key || :m.draw> { await Asking(...) } ... }
task SaveSelect (choice) { par :any { solo :m.key { loop on :m.key { ... } } } with { loop on :m.draw { ... } } }
```

Kept as data, with why: the skull's frame (S4), the pending slot of the
quick save (S2, D11), the fact that an action asked (S1, D12); and the
flags of C that the engine reads (S5, S6).
