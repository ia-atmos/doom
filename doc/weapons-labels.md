# The weapon of a player: its labels

`game/weapons.atm`, tasks `Gun` (one per player) and `Body` (its weapon,
from each start). Written in the review of 2026-12-19 from the code of
slice 3, which predates rule 3A.

## Transitions

| From | Event | To |
|---|---|---|
| (start) | `:gun.start` (a player is born, dies; a save is loaded) | the label it gives (`at`) |
| bring | the new weapon is chosen | up |
| up | the sprite reaches its top | ready |
| ready | `ready(p)` gives `:fire` (the button, with ammo) | fire |
| ready | `ready(p)` gives `:drop` (another weapon pending, or dead) | drop |
| fire | no ammo | drop |
| fire | the attack of the weapon (a task of its rows) ends with `:fire` (refire) | fire |
| fire | it ends with `:drop` | drop |
| fire | it ends with nothing | ready |
| drop | the sprite reaches its bottom, the player alive | bring |
| drop | the sprite reaches its bottom, no health | (the task ends: no weapon) |

A new `:gun.start` aborts the Body and starts another (`Gun`: a `par
:any` of the Body and the next start).

## Skeleton

```
task Body (p, at, aat, row) {
    goto at
    ::bring::
    ...
    ::up::
    loop { ... ; if top { goto ::ready:: } ; ::upw:: ; await Wait(p) }
    ::ready::
    loop { ... ; match ready(p) { :drop => goto ::drop:: ; :fire => goto ::fire:: } ; ::readyw:: ; await Wait(p) }
    ::fire::
    if !has_ammo(p) { goto ::drop:: }
    ::attack::
    do { ... set next = await ATTACKS[w](p, a) }
    match next { :fire => goto ::fire:: ; :drop => goto ::drop:: ; else => goto ::ready:: }
    ::drop::
    loop { ... ; if bottom { ... goto ::bring:: } ; ::dropw:: ; await Wait(p) }
}
```

Each attack (`Fist`, `Pistol`, ...) is a sequence of its rows, a label at
each (`::a::` to `::j::`), where a save finds it (`ROWS`: the row of the
sprite to its label). The ready sprite of the chainsaw has two rows: see
doubts.md, D5.
