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
   task is goes in `state` only when saving, as `data.at(t)`.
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
| I1.2 | Doors, all kinds, the locked ones, the door of a line | `p_doors.c` (570) | Done 2026-12-17: `game/specials/doors.atm`, one task per door with the labels `opening`, `waiting`, `closing`, `delay`; a use is an event to the task, which jumps (`goto`); the direction of C at a save is the label of `data.at`. `tst/reload.sh` with `REF=c` (the same reloads on C) checks what goes into the save of C and back |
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

Started 2026-12-17 ("va em frente com a fatia 2"). The goal: a save and
a load at any tic give the run with none (`tst/reload.sh` with no
`REF`), which the save of C never did (`doc/save.md`).

The file, written by `data.dump`, read by `data.load`:

```
:Save [
    game    = [skill, episode, map],
    time    = [leveltime, levelstarttic],
    random  = [rnd, prnd],                  ;; both indexes of the table
    level   = [totalkills, totalitems, totalsecret, timer, ...],
    sectors = [[floor, ceiling, floorpic, ceilingpic, light, special,
                tag, soundtraversed, soundtarget, things=[...]], ...],
    sides   = [...], lines = [...], scrollers = [...],
    blocks  = [.[cell] = [things...]],        ;; the order of each list
    thinkers = [                            ;; the order of C, of P_Random
        :Mobj [type, x, y, z, angle, ..., target=7, tracer=-1],
        :Door [sector=12, kind=:normal, ..., state=:waiting [true, true]],
        ...
    ],
    players = [.[0] = :Player [mo=3, health, ammo=[...], psprites=[...]]],
    buttons = [...],
]
```

A reference to a thing (a target, a tracer, the attacker of a player,
the sound target of a sector, the things of a sector or of a block of
the map) is its index in `thinkers`. The things are C still (slice 4):
their sections are made and applied by natives that read and write the
structs field by field; they go as each part moves to Atmos.

| # | Step |
|---|---|
| I2.1 | The writer: `game/save.atm` makes the table; each module of the specials gives its records and the paths of its tasks (`:save.collect`) |
| I2.2 | The reader: the dynamic state of the level goes (the thinkers, the links of the things), then each section is applied in order; the things of C are made by natives, the specials by their modules (`:X.ev.restore`), at their label. Done 2026-12-17 |
| I2.3 | The reload of the test platform uses them (text through `data.dump` and `data.load`); `tst/reload.sh` with no `REF` passes on every run. Done 2026-12-17: 46 of 46 (every 35 and every 7 frames) |
| I2.4 | The menus save and load the file (`;; <description>` then `:Save [...]`); `p_saveg.c` leaves the build; the old saves are no longer read. Done 2026-12-17. The test `save` has two expected traces: the program's (`save.trace`) and the one of C (`save.c.trace`, by `make test-c`), whose load lost the indexes of the random table |
| I2.5 | A screenshot of a save file in the report. Done 2026-12-17 (an excerpt of E1M1 at frame 1150, 118 KB) |

## I3. The player and its weapons (slice 3)

Done 2026-12-17: `game/player.atm` (`p_user.c`: a task per player);
`game/weapons.atm` (`p_pspr.c` but `A_BFGSpray`): the sprite of the
weapon by tasks, `Gun` per player (up, ready, fire, down) and one task
per weapon for its attack (`Fist`, `Pistol`, `Shotgun`, `Chaingun`,
`Missile`, `Plasma`, `BFG`, `Saw`, `SuperShotgun`), a label at each row,
where a load resumes it from the row of the sprite. The rows of the
table give the frames and the times; the next rows and the actions of
the weapons are the code now (the author: "faz as 9 armas como tasks"),
so DeHackEd no longer changes those. The flash goes by the rows.

## I4. The objects and the monsters (slice 4)

| # | Step | C that leaves |
|---|---|---|
| I4.1 | Started 2026-12-21: `tools/convert-info.py` made `game/info.atm` (the rows named by tags of three levels, `:poss.run.1`; the kinds by name; the order of C kept, the index of the renderer and the saves), which fills the arrays of C at `P_Init` (`game/table.atm`), `info.c` out; the program starts at `P_Init` now, and `flow.atm` knows a game that the engine started by `:g.level`. The readers of the program read `game/info.atm` (2026-12-21, `game/table.atm`: `ROWS` and `KINDS` by the indices of C, `at(:tag)`, `kind(s)`, `state(s)`); what stays on the arrays of C: the pointers of the things and the sprites of the weapons (`state`, `info`), the calls of the actions of C, the saves, the drawing of the cast, the variant; the patches of DeHackEd as Atmos data (`.deh` to `.atm`, the author's idea): done 2026-12-21, `tools/convert-deh.py` (the sections Thing, Frame, Pointer; the others listed and left out), `-patch file.atm` applied by `game/table.atm` over `game/info.atm`; the test `demo-deh` plays demo1 with a patch, the same in C (`-deh`) and in the program (`-patch`). A new action of a row of a monster or a weapon that is a task does not apply (the task has its actions), as for the weapons. The table as data of Atmos: the kinds of things (`mobjinfo`) and their rows, made once by a converter (`tools/convert-info.*`) from `info.c`; DeHackEd by the author's decision. Moved to slice 5 (the author, 2026-12-18): the renderer reads `states[]` of C, and the monsters read only the rows and `mobjinfo`, by natives | `info.c` (4492) |
| I4.2 | The object: spawn, removal, its row and its tics; the generic thing as a task that plays its rows (barrels, items, decorations, missiles, puffs). 2026-12-18: each thing a task (`game/things.atm`), its motion (`game/motion.atm`), its rows and its removal (`game/rows.atm`), its birth (`game/spawn.atm`); `p_mobj.c` out of the build | `p_mobj.c` (666) |
| I4.3 | Movement and collision in the map: the blockmap walks, `P_TryMove`, slides, lines of attack and aim, the radius attack, sector changes. Done 2026-12-17 (`game/map.atm`, `game/collide.atm`); the links of things to blocks and sectors stay in C until I5 | `p_map.c`, `p_maputl.c` (1516) |
| I4.4 | Sight. Done 2026-12-18 (`game/sight.atm`) | `p_sight.c` (234) |
| I4.5 | The monsters, one kind at a time, each a task with its phases (stand, chase, attack, pain, death, raise), the zombieman of the variant first; the actions (`A_*`) as functions. 2026-12-18: the look and the walk (`game/monsters/ai.atm`), the frame of a monster task (`game/monsters/body.atm`, `Monster` in `game/things.atm`), the life of a monster as labels and watchings from the transitions that the author reviewed (`game/monsters/body.atm`, 2026-12-18), the kinds of the shareware as the rows of their phases (`game/monsters/kinds.atm`: zombieman, shotgun guy, imp, demon, spectre, baron; the test `baron` spawns one), their attacks (`attacks.atm`). The cacodemon, the lost soul and the kinds of Doom 2 have no sprites in the shareware WAD: no test can cover them, and the table plays them | `p_enemy.c` (1354) |
| I4.6 | The list of thinkers of C goes: one ordered pool, one event per tic. Done 2026-12-21 (`game/thinkers.atm`): the order is a vector of the pointers of the thinkers, and `P_Ticker` walks it, a directed emit to the task of each, which reaches a thinker added during the pass; C walks it by `P_FirstThinker` and `P_NextThinker` (an edit of `p_telept.c`, `r_data.c`, `p_enemy.c`, `tst/i_video.c`). Moved to slice 5 (the author, 2026-12-18): an `emit` to a pool does not reach the tasks born during it, where C runs a thinker added during the pass in the same tic; and the renderer, the teleports and the actions of Doom 2 walk the list of C | `p_tick.c` (65) |

This is the largest slice and where the cost shows (2.7 to 3.3 times in
the variant): measure after I4.2, and report what dominates to the
compiler session before going on.

## I5. Damage, pickups, the level (slice 5)

`p_inter.c` (652): damage, death, what each item gives. Done
2026-12-20: `game/pickups.atm` (each item a row of a table by sprite),
`game/damage.atm`; no state machine. Not covered by the tests (a
mutation of each passes): the skills (double ammo, half damage), the
weapon that the first clip brings up, the fall forward of a small
damage from far below, the reaction time that a damage clears. `p_setup.c`
(534). Done 2026-12-21 (`game/level.atm`): the author chose that the
geometry stays in the structs of C (the renderer and the natives of
the logic read it; the checksum too); the start of a level, its order,
and the things of the map as a vector of Atmos are the program's.

## I6. The game (slice 6)

`g_game.c` (1661). 2026-12-21: the players between their lives and where they are born again (`game/game.atm`; new test `netreborn`); the end of a level, the next level, the par times (no test takes a secret exit: `secret` warps to E1M9). 2026-12-22: the commands of the player (`G_BuildTiccmd`, the machines of `doc/ticcmd-labels.md` 1 to 3), `G_Responder`, `G_DoLoadLevel` (new test `pause`); `G_Ticker`, the playback and the recording of a demo (`doc/ticcmd-labels.md` 4, 5; new tests `record`, which compares the demo with the one of C, and `demo-rec`, which plays it back). The new game, the load and the save (`G_InitNew`, `G_DoNewGame`, `G_DoLoadGame`, `G_DoSaveGame`); new test `fast`, which found that a fast game (-fast, nightmare) had not reached the table of the program since `68d5e23`. Left in `g_game.c`: the bytes of a command of a demo, the screenshot, the version code, the deferred requests (`G_DeferedInitNew`, `G_LoadGame`, `G_DeferedPlayDemo`), the startup of a recording (`G_RecordDemo`). The status
bar but its face (`st_stuff.c`, `st_lib.c`, 952): 2026-12-22, its logic in `st.atm` (the cheats, the widgets of a tic, the palette), its drawing C, with the renderer. The sound of the game
(`s_sound.c`, 476): which sound, how loud, by distance. 2026-12-22: `game/sound.atm`; the test platform puts the sound in the trace (a column, `TST_Sound` in `i_sound.c`), recorded with C, which found a pitch of 128 for 127 in the port. Slice 6 done.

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
