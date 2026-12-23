# The monsters of Doom 2 as tasks: the transitions

Rule 3A: proposed on 2026-12-23, approved by the author on the same day,
and in the program since then (`game/monsters/body.atm`, the rows in
`kinds.atm`). What came out other than the proposal:

- `:mo.land` ends any phase of a living monster, and not only `fly`: the
  soul that a pain elemental spits flies while it stands or chases, as in
  the original.
- A row of no time (the first of the fist of the revenant, of the fire of
  the arch-vile) goes on at once.
- `reactiontime` stays as the count of a cube: a save keeps it.
- A monster whose rows a patch changed goes by the table, as the others:
  the tests `fd-tab-*`.

## 1. No new transition

The hell knight, the cacodemon, the revenant, the mancubus and the
cyberdemon have the phases of `Life` as they are: a kind in `kinds.atm`
is enough.

## 2. What `Life` gains

| From | Event | To | Who |
|------|-------|----|-----|
| stand | sees a player | **sight** (one row, 20 tics) | arachnotron |
| sight | its row ends | chase | arachnotron |
| missile | its rows end | **burst** | chaingunner, SS, spider, arachnotron |
| burst | its rows end, the target alive and seen (or by chance) | burst | the same |
| burst | its rows end, the target dead or out of sight | chase (the arachnotron: sight) | the same |
| chase | a corpse ahead | **heal** | arch-vile |
| heal | its rows end | chase | arch-vile |
| missile | its rows end | **fly** (its rows again and again) | lost soul |
| fly | `:mo.land` (it hits something) | stand | lost soul |
| sight, burst, heal, fly | `:mo.pain`, `:mo.die` | pain, death | as any phase |
| death | its rows end | **gone** (no corpse) | lost soul, pain elemental |

`:mo.land` is new; the others exist. The skeleton (new lines marked):

```
::mortal::
watching :mo.die {
    ::calm::
    watching :mo.pain {
        ::stand::
        watching :mo.wake { await Rows(k.stand, again) }
        goto ::sight::                                          ;; new
    }
    ::fight::
    loop {
        ::hurt::
        watching :mo.pain {
            ::pain::   await Rows(k.pain)  ; goto ::chase::
            ::rise::   await Rows(k.raise) ; goto ::chase::
            ::sight::  if k.sight { await Rows(k.sight) }       ;; new
            ::chase::
            loop {
                ::walk::
                match await Rows(k.chase, again) {
                    :melee   => goto ::melee::
                    :missile => goto ::missile::
                    :heal    => goto ::heal::                   ;; new
                    :lost    => goto ::calm::
                }
                ::melee::   await Rows(k.melee)   ; goto ::walk::
                ::heal::    await Rows(k.heal)    ; goto ::walk::   ;; new
                ::missile:: await Rows(k.missile)
                ::burst::                                       ;; new
                if k.burst {
                    loop { until await Rows(k.burst) == :lost }
                    goto ::sight::
                }
                ::fly::                                         ;; new
                if k.fly {
                    watching :mo.land { await Rows(k.fly, again) }
                    goto ::calm::
                }
            }
        }
    }
}
::dead::    ... as it is; with `k.gone`, the thing is removed at the end
```

## 3. The things that are not monsters of `Life`

| Thing | From | Event | To |
|-------|------|-------|----|
| Keen, the brain | still | hurt | pain, then still |
| Keen, the brain | still, pain | `:mo.die` | death; the last row stays |
| The eye of the brain | asleep | sees, or hears | awake (181 tics) |
| The eye of the brain | awake | its time | spits a cube every 150 tics, for ever |
| A cube | flying | it arrives (a count of rows) | a fire, a monster, and it goes |

```
task Still (s, k)  { watching :mo.die { loop { await :mo.pain ; await Rows(k.pain) ; still } } ; await Rows(k.death) }
task Eye (s)       { ::asleep:: until it sees ; ::awake:: 181 tics ; ::spit:: loop { spit(s) ; 150 tics } }
task Cube (s)      { ::fly:: loop { a row ; sound at each fourth ; until it arrives } ; the monster }
```

The fire of the arch-vile and the missile of the revenant stay in the
table: they are animations with an action at each row, with no phase.

## 4. What it gives, and what it costs

- The row of the table no longer says the phase of a burst or of a flight.
- `MF_SKULLFLY` stays: the collision and the renderer read it.
- About 150 lines, most of them kinds (data). The save finds the phase by
  the row, as now (`path_of`).
