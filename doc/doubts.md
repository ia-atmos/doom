# Doubts of the review

The general review of 2026-12-19 (asked by the author through `atmos`:
migrate, PORTS.md section 0, IDIOMS.md), done without asking him. Each
doubt, its options, the choice (the conservative side), and why. A
proposal for the language goes to `atmos` too.

## D1. The calls of C that start a special answer by an event

What: `EV_DoDoor`, `EV_DoPlat`, `EV_DoCeiling`, `EV_DoFloor`,
`EV_BuildStairs`, `EV_CeilingCrushStop`, `EV_DoLockedDoor`/`EV_VerticalDoor`,
the use of a switch and the crossing of a line are events to the module
(`doom_call`), and the module answers in `doom_ret` (whether something
started): a request and a reply. 9 sites.

Options: (a) keep; (b) functions of the module called by `doom_fn`, which
spawn into the pool of the level.

Choice: (a). The pool of the level lives in the module's task (`pin ts`
inside a `watching :thinkers.reset`, which drops it when C empties its
list); a function of the module cannot reach it, and a pool at the top
of the module would need another way to end its tasks at each level
(`emit` to each, or a flag). The reply is one number, read by C at once.

## D2. The switches module dispatches its events in one loop

What: `switches.atm` awaits `<:switch.ev || :specials.tic ||
:thinkers.reset>` and matches the tag: a central loop that dispatches.

Options: (a) keep; (b) a trail per event; (c) a task per button.

Choice: (a) for now, with (c) noted. The buttons are places of a fixed
table that C also keeps (`buttonlist`: the origin of the sound, and the
save writes them by place), so a task per button would keep its place as
data; the order in which two buttons come back in one tic would follow
the order of the tasks, not of the places (only the sound, which no test
sees, would change). Not worth the risk without a test that presses two
buttons.

## D3. A lift or a crusher in stasis is a flag of C

What: a stopped lift or ceiling is one whose thinker of C has no function
(`plat_stopped`, `ceil_stopped`): its task gets no tic and stays at its
label. The flag is C's, which p_spec.c and the arrays of active lifts
and ceilings read.

Choice: keep: the arrays of C read it, until the level is data (slice 5).

## D4. A button is a record with a timer

What: a button that comes back is `[line, where, texture, timer]` in a
table, its timer counted at each tic by the module.

Choice: keep (see D2): the timer is data that a save writes.

## D5. The chainsaw's ready sprite follows the table

What: `Body` of the weapons steps the ready row by `states[r].nextstate`
(the chainsaw has two rows; the others one).

Choice: keep: the rows of the weapons are data of the table (slice 3:
since 2026-12-22, a patch of the next rows or of the actions of the
weapons makes them go by the table, `Table`; and these two rows are the
animation, not an order of phases).

## D6. The glue keeps flags that a task lives (G2)

What: `HU_ON`, `MENUS_ON`, `AM_ON`, `ST_FACE_ON`, `SW_ON`, `LN_ON`,
`WP_ON`, `GUN_ON`, `TG_ON`, `PL_ON`, `DOOM_ON`: C keeps a task with no
reference, and a `defer` clears its flag when it ends, so that C never
emits to a freed task (#113).

Options: (a) keep; (b) C holds a reference (`a_inc`) and asks the value
whether the task still runs.

Choice: (a). The runtime gives C `a_is_dead` (out of scope), but no
public test of a task that ended in scope (`data.status(t) == :done`):
reading the `status` of the struct of a task would tie the glue to the
inside of the runtime. Proposal to `atmos`: a public `a_task_running(v)`
(or `a_status(v)`), so that the flags go.

## D7. The variant keeps its old shape

What: `var/zombie.atm` (the zombieman of the study, 2026-11) keeps a
phase in a variable (`st`, S18) and the old forms.

(The variant left the build on 2026-12-23, by the author; it is in the
history of git until `afb062c`.)

Choice: keep: it is the study's comparison as it was measured; the main
program has the zombieman of the skeleton (`game/monsters/`). Redoing it
would change the study.

## D8. Behaviors that a rewrite of the screens would change (S10, S11, S12)

What: `doc/state.md` noted that the whole map of the automap (S10), its
pan and zoom (S11) and the faces of the status bar (S12) differ from C in
corner cases when written as sequences.

Choice: keep C's behavior: the traces are the oracle. Each one is
rewritten only where the shape of C can be kept exactly (see state.md for
what was done).

Later (2026-12-24, "faca tudo"): the whole map and the faces are sequences
now, with the frames of C (`doc/state.md`, S10, S12).

## D9. The pointer of the intermission blinks by a flag (S16)

What: `WI_POINTER` says whether "you are here" is drawn; it persists from
one intermission to the next (the first frame of a map shows it as the
last left it), and `leaving` sets it on for the last 10 tics.

Options: (a) keep; (b) a task that draws the pointer while it lives.

Choice: (a). A task of its own would draw it after the rest of the map
(the order of the trails), not between the splats and the text, and the
state that persists between intermissions would remain as data anyway.

Later (2026-12-24): `leaving` is gone; the pointer stays, for this reason.

## D10. The menu asks the next message to stay by a flag (S8)

What: the menu sets `H.stay` before it puts a message in `plr->message`
(C); the Hud takes both at its next check, in the next tic.

Options: (a) keep; (b) the menu emits `:hu.message` with the text and
`stay`.

Choice: (a). An event would show the message when the menu acts, not at
the next check of the Hud, and other code of C writes `plr->message` too:
the moment the message shows, which the screens see, would change.

## D11. The quick save waits for its slot in a sentinel (S2)

What: a quick save with no slot opens the menu to save and sets
`M.quick = -2`: the next save, whenever and however it comes, picks the
slot of the quick save.

Options: (a) keep; (b) `QuickSave` awaits a task that returns the slot.

Choice: (a). In C the pending slot outlives the menus: closed and opened
again later, the next save still picks it. A task awaited by QuickSave
would end with the menus, and the next save would not pick it.

Later (2026-12-24): a trail that outlives the menus awaits the next save, so
the sentinel is gone.

## D12. The menus close after an action that asked (S1)

What: `Ask` sets `M.asked`; `Act` reads it after the action, to close the
menus.

Options: (a) keep; (b) `Ask` emits `:m.asked` at the task Menus, and
`Act` is a `par :any` of the action and of the event then the action.

Choice: (a). It is a fact about the action (it asked something), read
once after it, not a phase; and an emit at the task Menus from C's
reference (`MENUS`, held with no count) is how #113 began.

Later (2026-12-24): the action returns that it asked; no event is needed.

## D13. The finale of episodes 2 to 4 and of Doom 2 has no test (S13, S14)

What: the cast of Doom 2 (`dying`, `attacking`, ... in `fi.atm`) and the
bunny of the end (`FI_END`, `pressed`) keep phases in variables.

Choice: keep: the shareware WAD has neither, so no trace checks a
rewrite; written as sequences they would be untested code.

Later (2026-12-24): Freedoom has both (`./wad.sh freedoom1`, `freedoom2`):
tests `f1-bunny` and `fd-cast`, and both are sequences.
