# The specials: their labels

The tasks of `game/specials/`. Each starts at the path `at` of its record
(nil: its first label; a save gives the label where it was), with
`goto r.at`. Written in the review of 2026-12-19 from the code, which
predates rule 3A.

## A door (`doors.atm`, task `Door`)

| From | Event | To |
|---|---|---|
| opening | reaches its top (normal, blazeRaise) | waiting |
| opening | reaches its top (close30ThenOpen, blazeOpen, open) | ended |
| opening | `:use.player` | closing |
| waiting | its countdown ends (normal, blazeRaise) | closing |
| waiting | its countdown ends (close30ThenOpen) | opening |
| waiting | `:use.player` | closing |
| closing | reaches the floor (blazeRaise, blazeClose, normal, close) | ended |
| closing | reaches the floor (close30ThenOpen) | waiting (30 s) |
| closing | crushes a thing (but blazeClose, close) | opening |
| closing | `:use` (by a player or a monster) | opening |
| delay | its countdown ends (raiseIn5Mins, which becomes normal) | opening |
| delay | `:use.player` | closing |

```
::opening::  par :any { loop { await :tic ; ... } } with { await :use.player ; goto ::closing:: }
::waiting::  par :any { loop { await :tic ; ... } } with { await :use.player ; goto ::closing:: }
::closing::  par :any { loop { await :tic ; ... } } with { await :use ; goto ::opening:: }
::delay::    par :any { loop { await :tic ; ... } } with { await :use.player ; goto ::closing:: }
::ended::
```

## A lift (`plats.atm`, task `Plat`)

| From | Event | To |
|---|---|---|
| up | crushes a thing, not a crusher | down |
| up | reaches its top (blazeDWUS, downWaitUpStay, raiseAndChange, raiseToNearestAndChange after 1.2) | ended |
| up | reaches its top (the others) | waiting |
| down | reaches its bottom | waiting |
| waiting | its count ends, at its bottom | up |
| waiting | its count ends, elsewhere | down |

A lift in stasis (a line stopped it) gets no tic: its thinker of C has
no function, and it stays at its label (see doubts.md, D3).

```
::up::      loop { await :tic ; ... goto ::down:: / ::waiting:: / ::ended:: }
::down::    loop { await :tic ; ... goto ::waiting:: }
::waiting:: loop { await :tic ; ... goto ::up:: / ::down:: }
::ended::
```

## A ceiling (`ceilings.atm`, task `Ceiling`)

| From | Event | To |
|---|---|---|
| up | reaches its top (raiseToHighest) | ended |
| up | reaches its top (the crushers) | down |
| down | reaches its bottom (the crushers; but fast, its speed again) | up |
| down | reaches its bottom (lowerAndCrush, lowerToFloor) | ended |
| down | crushes a thing (slow crushers) | down, slower |

```
::up::    loop { await :tic ; ... goto ::down:: / ::ended:: }
::down::  loop { await :tic ; ... goto ::up:: / ::ended:: }
::ended::
```

## A floor (`floors.atm`, task `Floor`)

One phase, `::moving::`, until it reaches its destination (with the
changes of its texture and special at the end). A stair is one floor per
step.

## A light (`lights.atm`)

`Fire`, `Flash` and `Strobe` are one loop each: a time (`Tics`, its count
kept for a save), then the light. What a flash or a strobe does next is
read from the light of its sector, which is data. `Glow`:

| From | Event | To |
|---|---|---|
| dimming | reaches its minimum | brightening |
| brightening | reaches its maximum | dimming |

```
::dimming::      loop { await :tic ; ... goto ::brightening:: }
::brightening::  loop { await :tic ; ... goto ::dimming:: }
```

## A button (`switches.atm`)

A button is a record with a timer in a fixed table of places (the
`buttonlist` of C, whose place is the origin of its sound and is saved):
see doubts.md, D4.
