# The flow of the program: its phases

`flow.atm`. Written in the review of 2026-12-19 from the code, which
predates rule 3A. The flow has no labels: its phases are the nesting.

## The title

| From | Event | To |
|---|---|---|
| (start) | `:title.start` (the engine starts or restarts the title) | the title page |
| each page or demo | its time ends, or `:title.next` (`D_DoAdvanceDemo`) | the next of the cycle |
| the last | | the first again |

```
loop {
    watching :title.start {
        await Title()      ;; watching :title.next { await Page(...) } ; watching :title.next { await Demo(...) } ; ...
    }
}
```

## The game

| From | Event | To |
|---|---|---|
| no game | `:g.newgame`, `:g.loadgame`, `:g.playdemo` | a game |
| a game | another of those | the new game |
| a game | `:title.start` (the menu ends the game) | no game |

```
loop {
    if start == nil { set start = await <:g.newgame || :g.loadgame || :g.playdemo> }
    val _, then = watching <:g.newgame || :g.loadgame || :g.playdemo || :title.start> {
        await Game(start)
    }
    set start = then        ;; the event that ended a game starts the next (or none)
}
```

`start` is the value that one game passes to the next (the action that
started it), not a phase (state.md, "Not state").
