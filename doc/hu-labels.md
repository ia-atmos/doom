# The messages of the heads-up display: their labels

`hu.atm`, task `Hud`, the trail of the new messages. Written in the
review of 2026-12-19 (S7 of state.md): the flag `H.fixed` became a phase.

## Transitions

| From | Event | To |
|---|---|---|
| free | `:hu.check`: a message of the player (with `showMessages`, or one that must stay), shown | free; fixed if it must stay |
| free | `:hu.check`: a message of the chat comes in (netgame) | fixed |
| fixed | `:hu.check`: a message that must stay, shown | fixed |
| fixed | `:hu.check`: a message of the chat comes in | fixed |
| fixed | `:hu.off`: the message on screen goes (its time is over) | free |
| any | `:hu.start` (a level starts) | free |

A message that does not have to stay waits in `plr->message`, while a
fixed one is on screen, for the next check of the free phase.

## Skeleton

```
watching :hu.start {
    par {
        ...                                 ;; the time on screen: :hu.show restarts it; its end emits :hu.off
    } with {
        loop {
            ::free::
            loop { await :hu.check ; val fixed = show(me, true) ; until fixed }
            ::fixed::
            watching :hu.off { loop on :hu.check { show(me, false) } }
        }
    } with {
        ...                                 ;; the keys and the chat
    }
}
```
