# The state variables

> **State variables must go!!!** Question the ones that remain. Ask. But
> do not leave them there. (the author, 2026-12-16; `PORTS.md` of
> `ia-atmos/lang`, section 2)

A `var`, or a field of a table, that is only read by an `if`, a `match`
or an `until` to decide what to do next is a state variable. This file
lists each one that remains in the Atmos code of the port, with what
would remove it. Each is asked to the author, one at a time, with a
recommendation; nothing here is kept by a comment.

First pass on 2026-12-16, at `df2100c`. The simulation that is still in
C is not in this list.

## In Atmos

| # | Where | Variable | What it says | What would remove it |
|---|---|---|---|---|
| S1 | `menu.atm`, `M.asked` | a flag | a question or a notice was answered during the action, so `Act` closes the menus | `Ask` emits `:m.asked` to the task Menus; `Act` is a `par :any` of the action alone, or of the event and then the action, with the closing in that branch Kept (2026-12-19): a fact of the action (it asked), not a phase: doubts.md D12 |
| S2 | `menu.atm`, `M.quick == -2` | a sentinel | the next save picks the slot of the quick save | `QuickSave` awaits a task that opens the menu to save and returns the slot chosen: `set M.quick = await Pick()` Kept (2026-12-19): the pending quick slot outlives the menus, as in C: doubts.md D11 |
| S3 | `menu.atm`, `M.typing` | a slot or nil | a name is being typed (the menu draws the cursor) | `SaveSelect` draws its own cursor in a trail while it lives Done (2026-12-19): SaveSelect draws its cursor in a trail while it lives |
| S4 | `menu.atm`, `M.skull` | 0 or 1 | which skull to draw | the skull is a task that draws itself: one graphic for 8 tics, then the other Kept (2026-12-19): the frame of an animation (data), as `frame` of the intermission, not a phase |
| S5 | `menu.atm`, `m_asking`, `m_typing`, `m_saving` (C) | flags | what the joystick's buttons mean now | each modal maps the buttons itself: the decoding of the joystick moves from the native `M_Responder` into the tasks |
| S6 | `menu.atm`, `menuactive` (C) | a flag | the menus are open; `Closed` and `Open` end by it | the engine reads it (the pause, the border), so it stays as data for C; but the two tasks end by their own keys and by the value of the action, not by reading it |
| S7 | `hu.atm`, `H.fixed` | a flag | the message on screen must not be replaced | a fixed message is a task that the loop of new messages awaits Done (2026-12-19): a phase, `::fixed::`, until `:hu.off` (doc/hu-labels.md) |
| S8 | `hu.atm`, `H.stay` | a flag | the next message must stay (the menu sets it) | the menu emits `:hu.message` with the text and `stay`, in the place of a flag beside `plr->message` Kept (2026-12-19): doubts.md D10 |
| S9 | `hu.atm`, `hu_altdown` (C) | a flag | alt is held (a key is then a macro of the chat) | a trail: `await` alt down, `watching` alt up Kept (2026-12-19): a flag of the glue in C, read by the responder of C (as S5) |
| S10 | `am.atm`, `A.big` | a flag | the window shows the whole map | a loop of two awaits of the key: the whole map, then back. C keeps the flag when the engine closes the map; the sequence would not (a difference to decide) Kept (2026-12-19): doubts.md D8 |
| S11 | `am.atm`, `m_paninc`, `mtof_zoommul` (C) | values set by a key down, cleared by a key up | a pan or a zoom is on | one task per key: `await` down, `watching` up, the move at each tic. C lets the last key win and any release stop both; tasks would not (a difference to decide) Kept (2026-12-19): doubts.md D8 |
| S12 | `st.atm`, `prio`, `count`, `rampage` | a priority and two counters | which face is on screen and for how long | one task per face, the higher ones aborting the lower. A face whose time ended keeps its priority for one more tic in C: the screens would differ (a difference to decide) Kept (2026-12-19): doubts.md D8 |
| S13 | `fi.atm`, the cast: `dying`, `attacking`, `melee`, `frames`, `stop`, `st`, `tics` | flags, a counter, a row | where the monster of the cast is in its show | a sequence per monster: walk 12 rows, attack (from close and from far in turns), again; a key aborts it into the death. No test reaches it (Doom 2) Kept (2026-12-19): no test reaches the cast (Doom 2): doubts.md D13 |
| S14 | `fi.atm`, `FI_END`; `pressed` | the last frame drawn of "the end"; a button in this tic | | the bunny scroll as a sequence of awaits; the button as an event awaited Kept (2026-12-19): no test reaches the end of episode 3 (the bunny): doubts.md D13 |
| S15 | `wi.atm`, `frame = -1` | a sentinel | the animation has nothing to draw yet | Done (2026-12-19): the drawing (`WI_Anim_Draw`) starts with the first frame |
| S16 | `wi.atm`, `WI_POINTER`, `leaving` | flags | "you are here" blinks; the last 10 tics | the pointer is a task that draws while it lives, spawned and aborted by the blink Kept (2026-12-19): the pointer persists from one intermission to the next, as in C, and is drawn between the splats and the text; doubts.md D9 |
| S17 | `wi.atm`, `WI_FRAGS`; `ticking` (two places) | flags | some player has frags; some counter still runs | `WI_FRAGS` is data computed once (a `val`); `ticking` becomes an `await :all` of one task per counter Kept (2026-12-19): `WI_FRAGS` persists as in C (data, not a phase); `ticking` is computed anew at each tic, not kept across an await |
| S18 | `var/zombie.atm`, `st` (the `dir` of `var/doors.atm` left with it, 2026-12-17: `game/specials/doors.atm` has a label per phase) | a phase; a row | where the door or the monster is | the variant is redone by the first slice of the new plan, with a label per phase Kept (2026-12-19): doubts.md D7 |

## Not state, checked

- `flow.atm`, `start`: the action that starts the next game. It is the
  value that one task returns to the next ("change of action").
- `K`, `KEYS_DOWN`, `KEYS_UP`: constants made once, when the
  configuration is known.
- `M.cur`, `M.item`, `M.saves`, `M.epi`, `M.size`, `H.nobrainers`,
  positions, widths and counters of drawing: data.

## In the C of the glue

| # | Variable | What it says | What would remove it |
|---|---|---|---|
| G1 | `hu_eat`, `m_eat`, `am_eat` | the answer of a responder to the engine | an emit that returns a value to its C caller (the language) |
| G2 | `DOOM_ON`, `HU_ON`, `MENUS_ON`, `AM_ON`, `ST_FACE_ON`, `SW_ON`, `LN_ON` | the task that an event goes to exists, and still lives (C keeps it with no reference: a `defer` clears the flag when it ends, since 2026-12-17) | the program started before the engine calls (the embedding); a task of C that C held after its end (an error ended it) was a write to freed memory |
