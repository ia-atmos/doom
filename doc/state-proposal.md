# The state in Atmos: a proposal

For the author's review (2026-12-23). Slices 1 (the players), 2 and
3 (the things) and 4 (the sectors, the lines) are done, with their results
at the end;
the rest waits for the author. It is
section C of `doc/c-left.md`, and it refines the border accepted on
2026-12-16 (`.claude/plans/261216-doom-logic.md`, "The border with C").

## Today

The control is in Atmos, the data in C. A thing is a `mobj_t`, and the
program reads and writes its fields by natives. Of the 14,361 lines of
the program outside the preludes, 3,094 (22%) hold a native. The fields
named in them, by a search of the text (approximate: `x` or `flags` of
a line count as of a thing):

| Struct | Reads | Writes |
|---|---|---|
| things (`mobj_t`) | 589 | 225 |
| players (`player_t`) | 179 | 144 |
| sectors (`sector_t`) | 92 | 20 |
| sides (`side_t`) | 1 | 1 |

## What moves

| Data | Goes to Atmos | Stays in C |
|---|---|---|
| Thing | all of its state | a `mobj_t` with only what is drawn (`x y z angle sprite frame flags`), and its links in the lists of the sector and of the blockmap |
| Player | all of its state | a `player_t` with only what is drawn (`mo viewz extralight fixedcolormap powers psprites`) |
| Sector | heights, light, flats, `special`, `tag`, who made a noise, the special that moves it | the same heights, light and flats, to be drawn; the list of its things |
| Line | `special`, `flags` | the geometry |
| Side | nothing: the logic touches it in two places | all |
| Vertexes, nodes, blockmap | nothing ("geometria fica em C") | all |

## The code, before and after

From `P_XYMovement` (`game/motion.atm`). Today:

```
val momx = `:number.integer MO($s:int)->momx`
val momy = `:number.integer MO($s:int)->momy`
if (momx == 0) && (momy == 0) {
    if has(flags(s), MF_SKULLFLY) {
        `MO($s:int)->flags &= ~MF_SKULLFLY;`
        `MO($s:int)->momx = MO($s:int)->momy = MO($s:int)->momz = 0;`
```

After (a sketch, not compiled):

```
if (mo.momx == 0) && (mo.momy == 0) {
    if has(mo.flags, MF_SKULLFLY) {
        set mo.flags = clear(mo.flags, MF_SKULLFLY)
        set mo.momx = 0 ; set mo.momy = 0 ; set mo.momz = 0
```

## How the drawing in C reads it

- **V1. A copy before each frame (recommended).** One function, `view`,
  goes over the things, the players and the sectors, and writes the
  fields that are drawn into the structs of C. The renderer does not
  change, and the logic never mentions C.
- **V2. Each write goes to both.** The record and the struct are always
  equal, but each change of a drawn field, in all the modules, has to
  go through a function that writes both, and one forgotten is a wrong
  frame.
- **V3. The renderer reads the records.** No copy, but the C of the
  renderer changes all over and depends on the inside of the runtime.

With V1, the lists of C are still linked when a thing moves, as today,
since their order is the order of the drawing. The hash of the tests
reads the structs at each tic, so the tests call `view` at each tic.

## References between things

A target, a tracer, an attacker. The runtime has counts and no collector
of cycles (`doc/manual.md` of the language), and two monsters that aim
at each other are a cycle. So a reference stays the number of the thing,
as today, and `things[n]` gives its record. (Slice 2 did it another way:
the reference is the record, and a thing that goes lets its own go.)

The original never clears a reference to a thing that was removed. What
the program answers then has to stay as it is today, frame by frame: the
first thing to settle in slice 2.

## The cost in speed

Measured on 2026-12-23, small loops, the loop itself taken out:

| Access | Time |
|---|---|
| read a field of C by a native | 11 ns |
| read a field of a record at hand | 43 ns |
| read a field by `things[n].x` | 53 ns |
| write a field of C | 4 ns |
| write a field of a record | 36 ns |
| `view` of 300 things, 7 fields | 60 us a frame |

- demo3 with no drawing takes about 0.7 ms a tic, and asks for the
  struct of a thing about 4,000 times a tic (8.5 M calls of `th_ptr` in
  2,134 tics, by callgrind; some are of the walk of the thinkers).
- If each became a read of a record, that is 32 to 42 ns more each:
  0.13 to 0.17 ms a tic, **some 20% slower**. This is an estimate: it
  leaves out the players and the sectors, and a native that joins
  several fields becomes several reads.
- The game has 28.6 ms for a tic. Freedoom's demo2, the heaviest, runs
  at about 650 tics a second, and would go to about 540; it needs 35.
- On 2026-12-21 the table of the rows went from natives to records and
  the program got 2% faster (`doc/bench.md`), so the estimate may be
  too high. Slice 1 measures it.

## The slices

Each field moves on its own, with its readers and its writers in the
same commit, and all the expected outputs identical.

1. **The players.** Few, and with many fields that only the logic reads.
   It gives the first measure of the cost.
2. **The things, what is not drawn**: health, target, momentum, tics,
   counters.
3. **The things, what is drawn**: position, angle, sprite, frame, flags;
   `view` is born.
4. **The sectors and the lines.**
5. **The save**: today it is made field by field in C (`game/save.atm`,
   552 lines of prelude); with records, `data.dump` writes most of it.

## Risks

- **Slices 2 and 3 touch most modules**: `collide`, `motion`, the
  monsters, `spawn`.
- **C that stays and reads more than what is drawn**: the emulation of
  the overrun of the intercepts (`p_maputl.c`) reads and writes fields of
  players and things. Each case is found by a search per field, before
  the field moves.
- **The variant of the study** (`var.atm`) runs the original `p_mobj.c`,
  over a whole `mobj_t`, with the modules of the main build. Its
  players already need a copy to C and back around each move (slice 1);
  it does not survive slice 2 as it is.

## To decide

1. **How C reads**: (a) V1, a copy before each frame, recommended;
   (b) V2, each write to both.
2. **How far**: (a) the five slices, recommended; (b) only slice 1, then
   decide with the cost measured; (c) nothing: the state stays in C.
3. **The variant**: (a) it leaves the build and the tests at slice 2,
   and stays in the history of git, recommended: the main build has the
   zombieman as a task since slice 4 of the logic; (b) it is ported to
   the records too.

The author chose, on 2026-12-23: 1a; 2, the slices one at a time, each
measured; 3a.

## Slice 1, the players: the result

Done on 2026-12-23 (`8a5e8e3`), by V1: `game/players.atm` has the four
records, and `view` copies what is drawn before each frame. `mo` and
`attacker` stay in C, as pointers, until the things move.

The cost, against `4e193b1`:

| Demo | Before | After | |
|---|---|---|---|
| demo1, no drawing | 20,611 M instructions | 20,835 M | +1.1% |
| demo3, no drawing | 10,101 M | 10,198 M | +1.0% |
| demo3, drawing | 12,680 M | 12,811 M | +1.0% |
| demo3, no drawing | 1,569 ms | 1,528 ms | -2.6% |
| demo3, drawing | 2,183 ms | 2,023 ms | -7.3% |
| Freedoom demo2, no drawing | 11,065 ms | 10,987 ms | -0.7% |

The instructions are exact (callgrind, the start included). The times
are the best of a few runs on a shared machine, so differences of a few
percent there are noise: the players cost nothing that can be felt.

This does not measure the things. There are one to four players in a
level, and hundreds of things, whose fields are asked for about 4,000
times a tic: the estimate of 20% for the slices 2 and 3 stands, neither
confirmed nor denied.

## Slice 2, the things, what is not drawn: the result

Done on 2026-12-23 (`d32b96d`, `c49caaf`): `game/objs.atm` has a record
per thing, with its health, momentum, target, tracer, the time of its
row, its counts and its spot on the map. The mobj_t of C keeps its
place, size, kind, row, flags and links.

The slot of a thing is given to another when it goes, so a number would
say the wrong thing. A reference is the record itself, which lasts while
something refers to it; the record of a thing that went has no slot, and
no references of its own, which leaves no cycle.

The cost, against `8236587` (after slice 1):

| Demo | Before | After | |
|---|---|---|---|
| demo1, no drawing | 20,835 M instructions | 23,536 M | +13.0% |
| demo3, no drawing | 10,198 M | 11,681 M | +14.5% |
| demo3, no drawing | 1,183 ms | 1,347 ms | +14% |
| demo3, drawing | 1,639 ms | 1,779 ms | +9% |
| Freedoom demo2, no drawing | 7,852 ms | 9,467 ms | +21% |

The times are the best of a few runs on a shared machine (another pair of
runs of the Freedoom demo, before the last commit, gave +10%); the
instructions are exact. In demo3 the reads of tables went from 3.1 to 7.4
million, and the pointers asked of C from 8.5 to 5.0 million.

So the estimate of 20% for the slices 2 and 3 was low. What is left in C
of a thing (place, size, flags, row) is asked for about as often as what
moved: slice 3 may cost as much again, some 15%.

## Slice 3, the things, what is drawn: the result

Done on 2026-12-23 (`7be6ad1`). The record of a thing has all of its
state. C keeps a mobj_t with a copy of what the renderer reads (`view`,
before each frame), the links of the lists of the sector and of the
block, and its `type` and its `player`, which the glue of the lines
reads until slice 4. The thing of a player and who hurt it last left C
too, and so did the target of an aim (`linetarget`).

The natives that name a field of a thing went from 540 to about 100, by
the same search of the text as at the start (many of these are of the
map, the sound and the lines, with fields of the same names).

The cost, against `c49caaf` (after slice 2):

| Demo | Before | After | |
|---|---|---|---|
| demo1, no drawing | 23,536 M instructions | 25,780 M | +9.5% |
| demo3, no drawing | 11,681 M | 12,888 M | +10.3% |
| demo3, drawing | 14,294 M | 16,583 M | +16.0% |
| demo3, no drawing | 1,331 ms | 1,514 ms | +14% |
| demo3, drawing | 1,743 ms | 2,109 ms | +21% |
| Freedoom demo2, no drawing | 8,540 ms | 9,130 ms | +7% |

With drawing, half of the increase is `view`: some 500 things a frame,
7 fields each, 0.5 M instructions (about 0.15 ms). The reads of the
fields are the cost, not the loop: a loop by numbers, in the place of the
iterator, gave the same count.

The three slices together, against the state in C: +25% (demo1) and +28%
(demo3) of instructions with no drawing. The estimate before slice 1 was
20%.

## Slice 4, the sectors and the lines: the result

Done on 2026-12-24 (`2f606bd`). `game/world.atm` has a record per sector
(the heights, the light, the flat, the special, who made a noise there,
the special that moves it) and per line (the special, its two sectors).
What never changes stays in C with the geometry: the tag, the flags, the
flat of the ceiling. The flags of a line, which the proposal moved, stay:
only the renderer writes them (a line that was seen).

By V2 here, not V1: these fields change in few places, so each change
goes by a function that writes the record and the struct of C, and no copy
is made before a frame.

The five structs of C of the specials (`vldoor_t`, `plat_t`, `ceiling_t`,
`floormove_t`, the lights) and the arrays `activeplats` and
`activeceilings` are gone: a special has a bare thinker, for its place in
the order (`th_new`), and its record is the `mover` of its sector. A door
line used while another special moves the sector, which in C reads one
struct as another, is one function (`foreign`, in `doors.atm`); 240 runs
made for it, 121 of which reach it, gave the same traces as before.

The cost, against `534c042` (after slice 3):

| Demo | Before | After | |
|---|---|---|---|
| demo1, no drawing | 25,780 M instructions | 26,259 M | +1.9% |
| demo3, no drawing | 12,888 M | 13,114 M | +1.8% |
| demo3, drawing | 16,583 M | 16,808 M | +1.4% |
| demo3, no drawing | 1,126 ms | 1,153 ms | +2% |
| demo3, drawing | 1,474 ms | 1,511 ms | +3% |
| Freedoom demo2, no drawing | 6,928 ms | 7,400 ms | +7% |

The four slices together, against the state in C: +27% (demo1) and +30%
(demo3) of instructions with no drawing.

## Slice 5, the save: the result

Done on 2026-12-24 (`ca70767`). `game/save.atm` went from 641 lines to 330, and its
prelude from 414 lines of C to about 40 (the names of the files, two
functions of the test platform). Each section is now Atmos: the records
as they are, and natives for what C keeps (the sides, the flags of the
lines, the time, the indices of the random table, the counts of the
level). `game.atm` writes and reads the file with no function of
`p_saveg.c` between.

Three lists of C are gone with it: the corpses of the players
(`objs.BODIES`), the items to come back in deathmatch 2 (`objs.ITEMS`)
and the lines that scroll (`world.SCROLL`). The switches give their
buttons at `:save.collect`, as the specials their records.

The file has a `version`: one of another version (all of before this
slice) is an error that says so. A save has the same content as before,
under shorter names, and is a quarter smaller.

The checks beyond the suites, against `c9aa9b8`: a save read by another
run of the program, and 45 deaths in a net game (the corpses pass their
limit of 32) with a reload every 35 frames and with none, gave the same
traces; the tables written by both have the same records.

The cost in play: none (demo1 with no drawing, 26,260 M instructions
before and 26,208 M after). The start of a level with one save written,
735 M before and 728 M after.
