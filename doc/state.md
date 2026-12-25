# The state variables

> **State variables must go!!!** Question the ones that remain. Ask. But
> do not leave them there. (the author, 2026-12-16; `PORTS.md` of
> `ia-atmos/lang`, section 2)

A `var`, or a field of a table, that is only read by an `if`, a `match`
or an `until` to decide what to do next is a state variable. This file
says which ones went, how, and what remains, with why. First pass on
2026-12-16 (S1 to S18, G1, G2); the whole program again on 2026-12-24, on
the author's "faca tudo". The skeletons are in `doc/*-labels.md`.

## Gone

| # | Where | Variable | What took its place |
|---|---|---|---|
| S1 | `menu.atm` | `M.asked` | the value of the action: true if it asked something |
| S2 | `menu.atm` | `M.quick == -2` | a trail that awaits `:m.quick`, then the next `:m.saved`; it outlives the menus, as in C |
| S3 | `menu.atm` | `M.typing` | the task that types draws its cursor (2026-12-19) |
| S4 | `menu.atm` | `M.skull`, 0 or 1 | the graphic itself, which a trail changes |
| S5 | `menu.atm` | `m_asking`, `m_typing`, `m_saving` (C) | the joystick sends its two buttons, and each screen says which keys they are (`pad`) |
| S6 | `menu.atm` | `menuactive`, read by the menus | the task `Open` lives while the menus are open, and draws them; the value of an action ends it. It sets the variable for the engine only (2026-12-25) |
| S7 | `hu.atm` | `H.fixed` | the label `::fixed::` (2026-12-19) |
| S10 | `am.atm` | `A.big` | the task `Size`: the whole map, then back. It outlives a map that the engine closes, as in C |
| S11 | `am.atm` | the zoom, or `nil` | the factor of each tic (1: none), with the speed of the pan: data |
| S12 | `st.atm` | `prio`, `count`, `rampage` | the task `Face`: a face for its tics, unless one of more priority comes (`next_face`) |
| S13 | `fi.atm` | `dying`, `attacking`, `frames`, `stop`, `tics` | the cast as a sequence: alive until a key, dying, the next one (`doc/cast-labels.md`) |
| S14 | `fi.atm` | `FI_END`, `pressed` | the end of the episode 3 as a sequence of stages |
| S15 | `wi.atm` | `frame = -1` | the drawing starts with the first frame (2026-12-19) |
| S16 | `wi.atm` | `leaving` | the label `::leaving::`, after the blink |
| S19 | `game/game.atm` | `slow` of the turn | the label `::slow::`, read by the command (`turn_ ?? ::slow::`) |
| S20 | `game/game.atm` | the number of the demo (`demo_n`) | an event ends the demo before (`:demo.start`) |
| S21 | `game/game.atm` | the reply `ended` in the payload of `:demo.cmd` | the playback ends the demo itself |
| S22 | `game/monsters/ai.atm` | `noise_of` | a parameter |
| S23 | `game/collide.atm`, `map.atm`, `sight.atm` | 27 globals of a slide, an aim, a shot, a trace, a look | records of the call, passed to its functions; the target of an aim is its second value |

## What remains, and why

**The simulation of the original.** Fields of the records of the players
and of the things that the save keeps and that `sim` of the tests sees:
`playerstate`, `attackdown`, `usedown`, `refire`, `reactiontime`,
`threshold`, `movedir`, `movecount`, the powers and the counters. Also the
spot of the next cube and "every second cube" of the last boss
(`doom2.atm`), and `grounded` (`player.atm`), which a player reads of the
last one that moved: a bug of the original that demos need.

**The memory of a check** (`collide.atm`, `TM` and `CHANGE`). A check inside
another leaves its numbers to the one outside, and an overrun of the
original writes over them (`spechit_overrun`): they are shared on purpose.

**Bookkeeping of actions that run** (`rows.atm`: `PLAYED`, `ACTING`,
`MOVED`; `weapons.atm`: `RUNS`, `LATER`). A monster (or a weapon) hit by its
own shot would get an event that ends its task in the middle of the action,
and the rest of the action would be lost (#129, #130). The event waits
for the action to end. This is ours, not of the original; it would go with
an `emit` that the language delivers when the reaction of the task ends
(asked to `atmos`, 2026-12-24).

**What the engine reads or keeps, in C.** `menuactive` (S6: the pause, the
border; the menus only set it), `automapactive`, `gameaction`, `hu_altdown` (S9); the answers of the
responders `m_eat`, `hu_eat`, `am_eat` (G1); whether a task exists to get an
event, `*_ON` (G2).

**Data that looks like a flag.**

- `H.stay` (S8): of the next message, that it must stay; it goes with the
  text to the next check of the Hud (doubts.md D10).
- `M.pad`: the joystick chose an empty slot, so the next one gets a name by
  itself.
- `A.follow` (the map follows the player), as the grid: an option of the
  player, which lasts.
- `WI_POINTER`, `WI_FRAGS` (S16, S17): kept from one intermission to the
  next, as in the original, which the first frame shows (doubts.md D9).
- `paused` and `playing` (`sound.atm`): what the device was told.
- `st.use`, `st.special`, `ASKED` (`game.atm`): what the next command takes.
- `newborn` (`objs.atm`): a record on its way through C to its slot.
- `LAST` (`display.atm`), `BAR.first` (`st.atm`): what is on the screen, to
  draw only what changed.
- Local ones of one step (`ok`, `ticking`, `stair`): never kept across an
  `await`.
