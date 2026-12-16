# doom: the whole logic in Atmos

Plan for the repository `ia-atmos/doom`, session `doom`. Written on
2026-12-16 in the session itself, at the author's request ("O objetivo
agora é reescrever a lógica inteira, mantendo o comportamento igual
frame a frame"). It follows the plan `261113-doom.md`, whose steps D0 to
D8 are done, and takes its form from the instructions that the session
`pico-endless` received (`ia-atmos/lang`,
`.claude/plans/261216-pico-endless.md`, read there on 2026-12-16).

Numbers marked "measured" are lines with no blank lines and no
comments, of `engine/src/doom` at this commit.

## Context

- Until now the border was the saved game: what a save covers stayed in
  C (`doc/study.md`). The author revises it: the save becomes a
  hierarchical file of Atmos data, with the data and the state of each
  thing well organized, and the logic is rewritten.
- The way to save a task is the `goto` with labels of the session
  `atmos-goto` (`ia-atmos/lang`, `.claude/plans/261216-goto.md`): the
  position of a task is a label in its record, and its counters are
  fields of the record. It is designed and not implemented yet: do not
  use its syntax until that session says it is on `main`.
- What exists and stays: the oracle (the engine all in C, `out/doom-c`),
  the test platform (`tst/`), 21 scripted runs with a trace per frame
  (the simulation and the screen), the variant (`var.atm`: one door and
  the zombieman as tasks, 19 runs identical), AddressSanitizer runs.

## What the author wants to show

To confirm with him; a first reading of his words.

1. **The logic of a game of 1993 as structured reactive code**, with
   the same behavior at every frame: every door, lift, monster, weapon
   and player as a task or as data of Atmos, with no table of states
   steered from outside where a sequence says it better.
2. **A save that is data**: hierarchical, readable, written and read by
   the library, with each task entered again at its label.
3. **Measures for the paper**: fidelity against the C, CPU and memory
   against it, lines and state variables, how much C is left.

## What the logic is made of (measured)

| Part | Files | Lines |
|---|---|---|
| Monsters: sight, chase, attacks, the actions of the table | `p_enemy.c`, `p_sight.c` | 1588 |
| The table of states and the kinds of things (data) | `info.c` | 4492 |
| Objects: spawn, movement, the row of a thing | `p_mobj.c` | 666 |
| Movement and collision in the map, lines of attack | `p_map.c`, `p_maputl.c` | 1516 |
| Damage, pickups, death | `p_inter.c` | 652 |
| The player and its weapons | `p_user.c`, `p_pspr.c` | 755 |
| Doors, lifts, floors, ceilings, lights, switches, teleports, the specials of lines and sectors | `p_doors.c`, `p_plats.c`, `p_floor.c`, `p_ceilng.c`, `p_lights.c`, `p_switch.c`, `p_telept.c`, `p_spec.c` | 3089 |
| The level: loading the map, the list of thinkers, the tic | `p_setup.c`, `p_tick.c` | 599 |
| The save | `p_saveg.c` | 973 |
| The game: the commands of the player, the demos, the levels | `g_game.c` | 1661 |
| The status bar (but its face, done) and the sound of the game | `st_*.c`, `s_sound.c` | 1428 |

About 17,400 lines, of which 4,492 are the table. The renderer
(`r_*.c`, 3394), the WAD, the video, the sound device and the network
are not logic.

## Settled decisions

By the author:

- The whole logic is rewritten, with the behavior the same frame by
  frame (2026-12-16).
- The save is a hierarchical file; the example shown to him serves as
  the starting point ("Formato serve", 2026-12-16): a tagged table with
  the game, the time, the generators, the players, the things, the
  sectors with their doors and lifts, the switches, the automap; the
  state of each thing as a path of a goto (`state=:waiting`) and counters; the
  order of the lists is part of the state; references are paths.
- **Scope**: the logic is the table above; the renderer, the WAD, the
  video, the sound device and the network stay in C ("Escopo
  confirmado", 2026-12-16).
- **Numbers**: the program is built with integers of 32 bits
  (`atm=[integer=32]`), so that sums and shifts wrap as in C; the
  multiply and divide of fixed point (64 bits in the middle) and the
  comparison of angles without sign are small C functions of a module
  `fx` ("32 bits ok", 2026-12-16).
- **The table of states**: each kind of monster and of weapon is one
  task, with `watching` and `par` (the pain aborts the chase or the
  attack, the death aborts all), entered at a label by the `goto` when
  a save is loaded; the rows stay as data of frames and times, made
  by a converter, and DeHackEd still changes those; the things with
  no behavior of their own (items, decorations, missiles, puffs) are
  one task that plays their rows ("Task única por tipo", 2026-12-16).
- **The order** (settled by the session, as fidelity requires): one
  pool of the level for all the thinkers, in the order of C; the
  phases of a tic as events; a thinker made during a tic runs in it.
- **The first slice**: the specials (lights, doors, lifts, ceilings,
  floors, switches, teleports, the lines) ("1", 2026-12-16).
- **Where a thing is** (from the prototype `proto/door.atm`, shown to
  the author 2026-12-16): the record has a field `state`, written only
  by the save, as `data.path(t)` (lang 37b2f68); the load spawns the
  task, whose first statement is `goto d.state`. No `set d.at` by hand.
  The counters (`wait`) stay in the record, as data of the save.
- **The layout**: the new logic goes to `game/` (`game/specials/`,
  then `game/objs/`); the Atmos that exists stays at the root until it
  is moved ("1", 2026-12-16).
- From before, unchanged: commits straight to `main`, small, each with
  all the expected outputs identical; documents, code and commits in
  English, the talk with the author in Portuguese; the engine copy in
  `engine/`, the oracle in C, the shareware WAD.

- **The old saves**: the format of `p_saveg.c` is dropped, neither
  read nor written; the game uses only the new file (`:Save [...]`).
  Its save loses state anyway (`doc/save.md`) ("1. largar o formato
  antigo do p_saveg.c", 2026-12-16).

## The border with C (2026-12-16, "Fronteira serve")

Atmos owns the logic and its records; C keeps the renderer, and the
renderer reads the world from its own structs. So those structs stay,
as a view of the world that Atmos writes, and only the fields that the
renderer reads (measured in `r_*.c`):

| C struct | Fields the renderer reads | Who writes them |
|---|---|---|
| `sector_t` | `floorheight`, `ceilingheight`, `lightlevel`, `floorpic`, `ceilingpic`, `thinglist` | Atmos, when a special moves a plane, a light changes, a thing enters or leaves the sector |
| `side_t` | `textureoffset`, `rowoffset`, `toptexture`, `midtexture`, `bottomtexture` | Atmos (switches, the scrolling wall) |
| `mobj_t` | `x`, `y`, `z`, `angle`, `sprite`, `frame`, `flags` (shadow), `snext` | Atmos, at the end of each move and of each row |
| `player_t` | `mo`, `viewz`, `extralight`, `fixedcolormap`, `powers`, `psprites` | Atmos |
| the geometry: vertexes, lines, nodes, subsectors, the blockmap | everything | C, once, when the level loads; Atmos reads it, never writes it |

- A thing in Atmos is a record with all of its state (what the save
  writes), and a handle of its `mobj_t` (an index into a table of
  pointers in C: with integers of 32 bits a pointer does not fit a
  number), which holds only what is drawn. The `mobj_t` is born and dies with the task.
- The geometry is read by Atmos through a few functions of C of pure
  geometry (which side of a line a point is on, the walk of the
  blockmap, the intercepts of a trace), the class "binding" of
  `PORTS.md`; their logic (what a line does when crossed) is Atmos.
- The renderer is the only reader of the view: the logic never reads
  a field of the view back, it reads its record.

## The tic, and one task per kind (2026-12-16, from the author's points)

- **A tic has phases, in the order of `P_Ticker`**: the players
  (`P_PlayerThink`, in the order of the players), then all the
  thinkers, then the animated textures and the buttons
  (`P_UpdateSpecials`), then the items that come back in nightmare
  (`P_RespawnSpecials`). Each phase is an event that the level emits in
  turn, and each task reacts to its own: the player is a task that
  awaits `:tic.player`, not a function called by the level.
- **One list of thinkers, one pool.** C runs doors, lifts, lights and
  objects in one list, in the order they were made. So they go in one
  pool of the level, not in a pool per sort.
- **A thinker made during a tic runs in that tic**: C appends it to the
  end of the list, and the walk reaches it. An emit does not wake a
  task spawned during it, so the level emits the phase again to the
  ones made during it, until none is left. To check first, with a
  small program, and to report to the compiler session if a pool can
  say it better.
- **One task per kind**, with `watching` and `par` (the pain aborts the
  chase or the attack, the death aborts all, the corpse waits to be
  raised), not a table of phases that return the next one. To enter
  it at any point of a save it needs the labels of the `goto`; the
  save as data (slice 2) waits for it anyway.

## The flow of control across the border

Per frame: the engine's C calls the program (`D_DoomFrames`, already
so); the program calls `TryRunTics` (C: input, network), which calls
`G_Ticker`; `P_Ticker` becomes a call of C that emits `:tic` to the
level, and the whole tic runs in Atmos, synchronously, inside that
call; then the program calls `D_Display` (C), which reads the view.

- Atmos writes a field of the view at the moment it changes it (a
  plane that moves, a thing that moves), not at the end of the tic:
  while C logic remains (the slices in between), it reads the view in
  the same tic.
- Atmos calls C for: the geometry (pure, read only); linking a thing
  into the lists of its sector and of the blockmap (the renderer walks
  the first); the random numbers while C also draws them; the sound
  device.
- C calls Atmos for: the tic, the level start, the commands, the
  responders (as today).
- At the end of the rewrite, C calls the program once per tic and once
  per frame, and the program calls C only for geometry, links, and
  devices.

## Slices

A complete result early, then more. Each slice ends with the 21 runs
identical, plain and under AddressSanitizer.

1. **The specials** (doors, lifts, floors, ceilings, lights, switches):
   3089 lines, the closest to the variant, the case that the `goto`
   was designed for. The variant's door becomes the main build.
2. **The save as data**, for what is in Atmos by then, with the rest
   still written by C inside it; the test `save` compares the game
   after a load, frame by frame.
3. **The player and its weapons.**
4. **The objects and the monsters**: movement, sight, the actions.
5. **Damage and pickups; the level and the tic.**
6. **The game** (`g_game.c`): commands, demos, the status bar.

## Fidelity

As it is: the trace per frame against the engine all in C, first
difference shown by `tst/run.sh`. To add: a test that saves and loads
at many tics of a demo and compares the rest of the run (the save at
any tic is the behavior to keep).

## Benchmark

As `doc/bench.md`: instructions by callgrind on the three demos, with
and without rendering, the peak of the heap. The cost of a task per
thinker was 2.7 to 3.3 times in the variant: measure each slice, and
report to the compiler what dominates.

## Risks

- **The cost.** A level has hundreds of things; a tic delivered to a
  task costs about two thousand instructions.
- **The `goto`** is on `main` of lang since 2026-12-16 (`00729d6`, `33fd1a2`; manual, section "Goto"). Before that it was not implemented. Slices 1, 3 and 4 can be written
  with the counters in the record from the start, and get their labels
  when it arrives; slice 2 waits for it.
- **The table** is where tasks help least (`doc/study.md`).
- **Order and numbers**: one draw out of order breaks every demo.

## Workflow

- As before, and from the instructions of `pico-endless`: decisions of
  the author asked one at a time, with a recommended option; a bare
  "ok" or "ack" is not an approval; findings in the compiler reported
  with a small program, not worked around in silence; new idioms sent
  to `atmos`; milestones reported to `atmos`, each with its commit and
  its measures; screenshots and a pair of excerpts in each report.
- From the answer of `pico-endless` itself (2026-12-16, approved there
  by the author): its instructions were this plan form, written by
  `atmos`, plus: read the manual and `IDIOMS.md` of lang first; do not
  change lang; keep `doc/compiler.md` with the findings in the
  compiler; everything is decided in the port session with the author,
  and `atmos` gets only milestones.
- First steps:
    1. Ask the author the items marked "(confirm)", one at a time.
    2. Read the plan of the `goto`.
    3. Write the test that saves and loads at many tics.
    4. Start the first slice.
