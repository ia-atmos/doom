# doom: the implementation plan of the whole logic in Atmos

The steps of `261216-doom-logic.md`, in the order to do them, with what
each one changes and how it is checked. Written on 2026-12-16 at the
author's request ("depois escreva um plano de implementacao"). Above it
sits `PORTS.md` of `ia-atmos/lang` (read at `dc6299cb`); its first rule
holds for every step: **state variables must go**.

First slice confirmed: the specials. Started with I0 (2026-12-16).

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

Settled with the author (2026-12-16, after `proto/door.atm`):

1. **A thing is a record and a task.** The record is a table of Atmos
   with all that a save needs: its data and its counters. Where the
   task is goes in `state` only when saving, as `data.path(t)`.
2. **One task per kind, entered by `goto`**:

   ```
   task Door (d) {
       goto d.state                ;; nil: a new door
       ::opening::
       loop { await :tic ; until d.ceiling + d.speed > d.top ; ... }
       set d.wait = 150
       ::waiting::
       loop { await :tic ; set d.wait = d.wait - 1 ; until d.wait == 0 }
       ::closing::
       ...
   }
   ```

   A counter of a period stays in the record (the save at any tic
   needs it); a jump back (`goto :opening` when a door is blocked) is
   a label of the same task.
3. **The order of C is kept by one ordered pool per level.** Until the
   objects are in Atmos too, a thing in Atmos keeps a stub in the list
   of thinkers of C, which emits the tic to its task (as the variant
   does), so that it runs at its place among the things still in C.
   When the last kind of thinker is in Atmos, the list of C goes, and
   the tic is one event to the pool.

## I0. Before the first slice

| # | Step | Checked by |
|---|---|---|
| I0.1 | `tools/setup.sh`: the compiler at a pinned commit (`tools/lang.pin`), the WAD, SDL2; the Makefile reads the pin | a fresh container builds and passes with one command |
| I0.2 | The test of the save: the test platform gets `<frame> reload` (save, then load at once, in the same run); `tst/reload.sh` runs `level` and `death` with a reload every 35 frames, and the trace must equal the one with none. Done: on C it fails from frame 274 of `level` (`doc/save.md`), the rewrite must pass | `tst/reload.sh` |
| I0.3 | The state variables of `doc/state.md` (S1 to S17), each as the author answers | the suites; `doc/state.md` shrinks |
| I0.4 | The documents of `PORTS.md`, section 12: `doc/fidelity.md`, `doc/loc.md`, `doc/compiler.md` (from `doc/study.md`, `doc/bench.md`, `ISSUES.md`); each piece of C in a `:prelude` names its class in a comment | read |
| I0.5 | Numbers: the program is built with `atm.cfg` (`atm=[integer=32]`, `-DATM_INTEGER_32`, `libatmos-i32.a`); `fx.atm` has `mul` and `div` of fixed point, and `ult` and `ushr` of angles, each one line of C. The variant stays in 64 bits (`var.cfg`): it keeps pointers of C in integers. Done | `tst/fx.sh` (`make test-fx`): 20324 pairs against `m_fixed.c`; the suites |
| I0.6 | The layout: the new logic in `game/` (`game/specials/`, `game/objs/`); the Atmos of today stays at the root until moved; `engine/` stays the C copy. Decided 2026-12-16 | the suites |

## I1. The specials (slice 1)

Each row: the C file leaves the build of the program (it stays for the
oracle), a module of `game/specials/` takes its place, the functions
that the rest of the engine calls (`EV_*`, `P_*`) stay as C stubs that
call into the module.

| # | Step | C that leaves | Notes |
|---|---|---|---|
| I1.1 | Lights: fire, flash, strobe, glow; a line turns the lights of its tag on or off | `p_lights.c` (201) | Done 2026-12-16: `game/specials/lights.atm`, four tasks with their records; `game/thinkers.atm` ties a thinker of C to its task (a slot, by a hash of the pointer), emits `:thinkers.reset` and `:save.sync`, with `p_tick.c` and `p_saveg.c` included renamed (no edit of the engine). The suites identical; a change of a constant fails all 21, a change of the load fails `save` |
| I1.2 | Doors, all kinds, the locked ones, the door of a line | `p_doors.c` (570) | Done 2026-12-17: `game/specials/doors.atm`, one task per door with the labels `opening`, `waiting`, `closing`, `delay`; a use is an event to the task, which jumps (`goto`); the direction of C at a save is the label of `data.path`. `tst/reload.sh` with `REF=c` (the same reloads on C) checks what goes into the save of C and back |
| I1.3 | Lifts | `p_plats.c` (223) | Done 2026-12-17: `game/specials/plats.atm`, labels `up`, `down`, `waiting`; "in stasis" is a thinker of C with no function, so the task gets no tic (no status in Atmos); a door line on a lift writes its count or its wait, as the struct read as a door does in C (the direction of a door is the count of a lift, on 64 bits) |
| I1.4 | Ceilings and crushers | `p_ceilng.c` (226) | Done 2026-12-17: `game/specials/ceilings.atm`, labels `up`, `down`; stasis as for the lifts; a door line on a ceiling writes its speed (the direction of a door, on 64 bits). No map of the shareware WAD has a ceiling special: the test platform gets `<frame> call <f> <line> [<n>]`, and the tests `ceil` and `plat` call the specials on the two tagged sectors of E1M1, recorded on C |
| I1.5 | Floors, stairs, the donut | `p_floor.c` (440) | Done 2026-12-17: `game/specials/floors.atm`; a floor never turns back, so its task has one label (`moving`); `p_floor.c` is included with three functions renamed, for `T_MovePlane`; the donut (in `p_spec.c`) and the loads become records at their first tic. The functions of C get the tag, not the line (the end of a boss calls them with a line on the stack; the doors too). Test `floor`: every type and both stairs |
| I1.6 | Switches and buttons | `p_switch.c` (418) | Done 2026-12-17: `game/specials/switches.atm`: the table of what a used line does, the switches, the buttons, and `P_UpdateSpecials` (the timer of the level, the animations, the scrolling walls, the buttons). The buttons are a table of 16 places in the order of C, with buttonlist of C as their exact copy (the sound of a button reads the array as a thing). Test `switch`; the sum of the simulation covers the walls |
| I1.7 | Teleports | `p_telept.c` (68) | Moved to slice 4 (2026-12-17): a teleport only moves things (find the destination thing, move, the fog), which are C until then |
| I1.8 | The lines and the sectors: what crossing, using and shooting a line does; the sectors that hurt; the textures that animate | `p_spec.c` (943) | Done 2026-12-17: `game/specials/lines.atm`: tables for crossing and shooting (using is in `switches.atm`), the sectors under a player, `P_SpawnSpecials`, the donut; `p_spec.c` keeps the geometry and the animations. Test `hurt` (`<frame> here <n>`) |
| I1.9 | The save of these, in `p_saveg.c` still | — | Done with each step: `:save.sync` writes the records into the structs, a loaded struct becomes a record; checked by `REF=c tst/reload.sh all` |
| I1.10 | The variant's door is removed (it is the main build now) | `var/doors.atm` | Done 2026-12-17, with I1.2 |

Milestone M2 of `PORTS.md` is I1.2: one kind of thing, identical.

## I2. The save as data (slice 2)

| # | Step |
|---|---|
| I2.1 | The writer: the table of the example approved (`:Save [...]`), written with the library; the sections of what is still in C (players, things) are made by natives that read the C structs field by field, and are deleted as each part moves |
| I2.2 | The reader: the level is loaded, then each section is applied; the things in Atmos are spawned at their `at`, in the order of the file |
| I2.3 | `p_saveg.c` leaves the build; the menus read the description from the new file; the old saves are no longer read (confirmed 2026-12-16) |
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
