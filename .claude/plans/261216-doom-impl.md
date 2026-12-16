# doom: the implementation plan of the whole logic in Atmos

The steps of `261216-doom-logic.md`, in the order to do them, with what
each one changes and how it is checked. Written on 2026-12-16 at the
author's request ("depois escreva um plano de implementacao"). Above it
sits `PORTS.md` of `ia-atmos/lang` (read at `dc6299cb`); its first rule
holds for every step: **state variables must go**.

Nothing here is started. The items marked "(confirm)" in
`261216-doom-logic.md` come first, one at a time.

## The rule of every step

A step is one commit or a few, each with:

- `make test`, `make test-c`, `make test-var` identical, plain and
  under AddressSanitizer;
- the test of the save (step I0.2) identical;
- `doc/state.md`, `doc/loc.md` and `doc/bench.md` updated with what the
  step removed, its lines, and its cost (callgrind on demo1);
- no state variable left by a comment: each one that seems to stay is
  asked to the author.

## How a thing of the simulation is written

Three choices that every slice uses. To confirm with the author before
slice 1 (they are the "(confirm)" items, made concrete).

1. **A thing is a record and a task.** The record is a table of Atmos
   with all that a save needs: its data, its counters, and where it is
   (`at`, a tag). The task is its behavior.
2. **A behavior is a loop over phases, each a task that returns the
   next one** (`PORTS.md`, section 7):

   ```
   task Door (d) {
       loop {
           set d.at = await PHASES@(d.at) (d)
           until d.at == nil
       }
   }
   ```

   A phase is a sequence with its counters in the record
   (`loop { await :tic ; set d.wait -= 1 ; until d.wait == 0 }`), so a
   thing can be entered at any phase, with no `goto`: a load makes the
   record and spawns the task. When the `goto` of `atmos-goto` is on
   `main`, the phases of one thing may become labels of one task; the
   record and the save do not change.
3. **The order of C is kept by one ordered pool per level.** Until the
   objects are in Atmos too, a thing in Atmos keeps a stub in the list
   of thinkers of C, which emits the tic to its task (as the variant
   does), so that it runs at its place among the things still in C.
   When the last kind of thinker is in Atmos, the list of C goes, and
   the tic is one event to the pool.

Open, for the author: `PORTS.md` removes the counters of periods ("a
loop that awaits"), and the save at any tic needs them in the record.
Recommended: the counter stays, as data of the save, and only there.

## I0. Before the first slice

| # | Step | Checked by |
|---|---|---|
| I0.1 | `tools/setup.sh`: the compiler at a pinned commit (`tools/lang.pin`), the WAD, SDL2; the Makefile reads the pin | a fresh container builds and passes with one command |
| I0.2 | The test of the save: the test platform gets `<frame> reload` (save, then load at once, in the same run); a run with reloads at many tics must have the trace of the run with none. Recorded on C; the scripts of `level`, `death`, `net` get a copy with reloads every 35 tics | identical on C, on the program, and (when it saves again) on the variant |
| I0.3 | The state variables of `doc/state.md` (S1 to S17), each as the author answers | the suites; `doc/state.md` shrinks |
| I0.4 | The documents of `PORTS.md`, section 12: `doc/fidelity.md`, `doc/loc.md`, `doc/compiler.md` (from `doc/study.md`, `doc/bench.md`, `ISSUES.md`); each piece of C in a `:prelude` names its class in a comment | read |
| I0.5 | Numbers: a module `fx` with what C does in 32 bits (fixed point multiply and divide, the wrap of a sum, the angles without sign), by the choice of the author (integers of 32 bits in the build, or small C functions) | a test of `fx` against C on random values |
| I0.6 | The layout of `PORTS.md`, section 6: `main.atm`, `engine/` is taken (the C copy): the Atmos goes to `game/`, with `game/specials/`, `game/objs/`; the C copy to `c/engine/` or stays (to confirm) | the suites |

## I1. The specials (slice 1)

Each row: the C file leaves the build of the program (it stays for the
oracle), a module of `game/specials/` takes its place, the functions
that the rest of the engine calls (`EV_*`, `P_*`) stay as C stubs that
call into the module.

| # | Step | C that leaves | Notes |
|---|---|---|---|
| I1.1 | Lights: flash, strobe, glow, flicker | `p_lights.c` (201) | the easiest: periods only; four tasks, no phases but their counters |
| I1.2 | Doors, all kinds, the locked ones, the door of a line | `p_doors.c` (570) | from the variant; phases opening, waiting, closing; a use reverses it |
| I1.3 | Lifts | `p_plats.c` (223) | "in stasis" is a `mute` of the task, not a status |
| I1.4 | Ceilings and crushers | `p_ceilng.c` (226) | the same for stasis |
| I1.5 | Floors, stairs, the donut | `p_floor.c` (440) | `T_MovePlane` stays a function (of `fx` and of the map) until slice 4 |
| I1.6 | Switches and buttons | `p_switch.c` (418) | a button is a task that restores its texture after its time |
| I1.7 | Teleports | `p_telept.c` (68) | a function |
| I1.8 | The lines and the sectors: what crossing, using and shooting a line does; the sectors that hurt; the textures that animate | `p_spec.c` (943) | a table of Atmos from the number of the special to its action, in the place of three `switch` |
| I1.9 | The save of these, in `p_saveg.c` still: each record written from the task's table by a small C walker, read back into a spawn | the test of I0.2 covers every kind |
| I1.10 | The variant's door is removed (it is the main build now) | `var/doors.atm` | |

Milestone M2 of `PORTS.md` is I1.2: one kind of thing, identical.

## I2. The save as data (slice 2)

| # | Step |
|---|---|
| I2.1 | The writer: the table of the example approved (`:Save [...]`), written with the library; the sections of what is still in C (players, things) are made by natives that read the C structs field by field, and are deleted as each part moves |
| I2.2 | The reader: the level is loaded, then each section is applied; the things in Atmos are spawned at their `at`, in the order of the file |
| I2.3 | `p_saveg.c` leaves the build; the menus read the description from the new file; the old saves are no longer read (if the author confirms) |
| I2.4 | A screenshot of a save file in the report, and the test of I0.2 on every script |

## I3. The player and its weapons (slice 3)

`p_user.c` (219), `p_pspr.c` (536): the movement of the player, the
view bob, the use and the fire; each weapon as a sequence (raise,
ready, fire, the refire, lower), in the place of its rows of
`states[]`; the two sprites of the weapon (gun and flash) as two tasks.
The rows of the weapons leave the table.

## I4. The objects and the monsters (slice 4)

| # | Step | C that leaves |
|---|---|---|
| I4.1 | The table as data of Atmos: the kinds of things (`mobjinfo`) and their rows, made once by a converter (`tools/convert-info.*`) from `info.c`; DeHackEd by the author's decision | `info.c` (4492) |
| I4.2 | The object: spawn, removal, its row and its tics; the generic thing as a task that plays its rows (barrels, items, decorations, missiles, puffs) | `p_mobj.c` (666) |
| I4.3 | Movement and collision in the map: the blockmap walks, `P_TryMove`, slides, lines of attack and aim, the radius attack, sector changes | `p_map.c`, `p_maputl.c` (1516) |
| I4.4 | Sight | `p_sight.c` (234) |
| I4.5 | The monsters, one kind at a time, each a task with its phases (stand, chase, attack, pain, death, raise), the zombieman of the variant first; the actions (`A_*`) as functions | `p_enemy.c` (1354) |
| I4.6 | The list of thinkers of C goes: one ordered pool, one event per tic | `p_tick.c` (65) |

This is the largest slice and where the cost shows (2.7 to 3.3 times in
the variant): measure after I4.2, and report what dominates to the
compiler session before going on.

## I5. Damage, pickups, the level (slice 5)

`p_inter.c` (652): damage, death, what each item gives. `p_setup.c`
(534): the map loaded into tables of Atmos (the renderer keeps its C
structs: say which side owns each field). The simulation checksum of
the test platform then reads the tables.

## I6. The game (slice 6)

`g_game.c` (1661): the commands of the player from the keys, the demos
(read and written), the levels and their order, the reborn. The status
bar but its face (`st_stuff.c`, `st_lib.c`, 952). The sound of the game
(`s_sound.c`, 476): which sound, how loud, by distance.

## What is C at the end

The renderer, the WAD, the video, the sound device, the network, the
configuration; the glue of the embedding; `fx` if the author chooses C
for it; the oracle and the test platform. Each with its class of
`PORTS.md`, section 6, and its lines in `doc/loc.md`.

## Measures, per slice

From the first one, for the paper: the runs identical out of 21 (and
of the reload runs); instructions on the three demos against C, with
and without rendering; the peak of the heap; lines and tokens of what
left C against what replaced it; the state variables removed, by the
classes of the Pingus study; the C left, by class.

## Reports

To the author, at each numbered step: the outcome first, screenshots
when the screen is involved, a pair of excerpts (one idiomatic, one
bad, numbered, the bad one with its reason). To `atmos`: the
milestones (I0 done, I1.2, each slice), with commit and measures.
