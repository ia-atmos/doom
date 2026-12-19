# The life of a monster: its labels

`game/monsters/body.atm`, task `Life`. Reviewed by the author on
2026-12-18 (rule 3A): the table, then the skeleton, then the code.

## Transitions

| From | Event | To |
|---|---|---|
| stand | sees a player (`A_Look`: `ai.sees` gives `:sees`) | chase |
| stand (its first row) | `:mo.wake` (hurt, no pain: `P_DamageMobj` sets its seestate) | chase |
| chase | decides a melee (`ai.hunt` gives `:melee`) | melee |
| chase | decides a missile (`:missile`) | missile |
| chase | loses its target and finds none (`:lost`) | stand |
| melee, missile | their rows end | chase |
| stand, chase, melee, missile, pain | `:mo.pain` (hurt, by its painchance) | pain |
| pain | its rows end | chase |
| any of the above | `:mo.die` (`P_KillMobj`) | death, or xdeath if its health is below minus its health at birth and its kind has one |
| death, xdeath | their rows end | corpse (the last row stays) |
| death, xdeath, corpse | `:mo.gibs` (crushed) | gibs (stays) |
| corpse, gibs | `:mo.raise` (an arch-vile) | raise |
| raise | its rows end | chase |

The rows of a phase are its animation (each entered, its action called,
its time awaited by `:row`), not states. The respawn in nightmare is not a
transition: the corpse goes, and a new monster is born.

## Skeleton

```
task Life (s, k, at) {
    goto at
    ::mortal::
    watching :mo.die {
        ::calm::
        watching :mo.pain {
            ::stand::
            watching :mo.wake { ... }       ;; the rows of stand, until it sees
            goto [::fight::, [[::hurt::, [::chase::]]]]
        }
        ::fight::
        loop {
            ::hurt::
            watching :mo.pain {             ;; a pain again: the pain again
                ::pain::
                ...
                ::chase::
                loop {
                    ::walk::
                    do { val a = ... ; match a { :melee => goto ::melee:: ... :lost => goto ::calm:: } }
                    ::melee::
                    ...
                    goto ::walk::
                    ::missile::
                    ...
                }
            }
        }
    }
    ::dead::
    watching :mo.raise {
        ::rot::
        watching :mo.gibs {
            ::death::
            if in_pieces(s) { ::xdying:: ... } else { ::dying:: ... }
        }
        ::gibs::
        ...
    }
    ::raise::
    ...
    goto [::mortal::, [[::fight::, [[::hurt::, [::chase::]]]]]]
}
```

A load resumes by `goto body.path_of(kind, row)`, the row from the struct
of the thing. Outside, `t ?? ::mortal::` is "alive".
