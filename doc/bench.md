# Benchmark

Tics per second of the simulation, on the three demos of the shareware
`DOOM1.WAD`. A tic is 1/35 s of game time, so the game needs 35 tics
per second.

Measured by `tst/bench.sh` on `out/doom-tst` (no window, no sound): the
best of 7 runs, with the time to start (7 ms) taken out.

## The engine all in C

The baseline (`out/doom-c-tst`), measured before the seam.

| Demo | Tics | No rendering | Rendering |
|------|------|--------------|-----------|
| demo1 (E1M5) | 5026 | 24 ms, 209 thousand tics/s | 306 ms, 16 thousand tics/s |
| demo2 (E1M3) | 3836 | 19 ms, 202 thousand tics/s | 261 ms, 15 thousand tics/s |
| demo3 (E1M7) | 2134 | 15 ms, 142 thousand tics/s | 148 ms, 14 thousand tics/s |

- Machine: Intel Xeon at 2.10 GHz (a cloud container), gcc 13.3, `-O2`.
- The runs with no rendering take 15 to 25 ms, and the clock of the
  script has a grain of 1 ms: read these numbers with an error of
  about 5%. For a finer comparison, the demos must run several times
  in one process.
- "Rendering" draws the 320x200 buffer of each tic and shows it
  nowhere.

## The seam, with nothing ported

The program in Atmos runs the frames (`:frame`, then `D_RunFrame`). In
the same session, 9 runs each:

| Demo | The engine all in C | The program in Atmos |
|------|---------------------|----------------------|
| demo1, no rendering | 22 ms | 25 ms |
| demo2, no rendering | 21 ms | 20 ms |
| demo3, no rendering | 13 ms | 14 ms |
| demo1, rendering | 295 ms | 303 ms |
| demo2, rendering | 222 ms | 237 ms |
| demo3, rendering | 132 ms | 134 ms |

No difference above the error of the measure. These runs have one tic
per frame, so the program takes one emit per tic: 5026 emits in demo1,
which do not show in 22 ms.

This was at D1, when the program only ran the frames. Later parts added
work at each tic (the face, at D6), and the clock of this table cannot
show it: see "Instructions, exactly" below, where the program costs 22
to 29% more than C with no rendering.

## Instructions, exactly

The times above are too short for their clock (15 to 25 ms, with a grain
of 1 ms). `tst/count.sh` counts the instructions instead, under
callgrind: the count is the same at each run, so two builds compare to
the instruction. The start of the engine is taken out.

On 2026-11-20, with the wipe, the intermission, the finale, the flow,
and the face in Atmos (compiler `2a55288`):

| Demo | C, no rendering | Atmos, no rendering | | C, rendering | Atmos, rendering | |
|------|-----------------|---------------------|---|--------------|------------------|---|
| demo1 | 207.9 M | 263.4 M | +27% | 4753.9 M | 4828.0 M | +1.6% |
| demo2 | 144.9 M | 186.5 M | +29% | 3505.0 M | 3564.7 M | +1.7% |
| demo3 | 105.2 M | 128.3 M | +22% | 2028.4 M | 2068.9 M | +2.0% |

With no rendering, a tic of the simulation costs about 41 thousand
instructions in C, and the program adds about 11 thousand to it (demo1:
55.5 M over 5026 tics). Where they go, by callgrind:

- **The face**, about 4.9 thousand per tic: its code in Atmos, a loop
  of tests over the state of the player (each value boxed, each native
  literal a call, and the names of each step released at its end).
- **The frame**, about 5.6 thousand per frame: the broadcast of
  `:frame`, which visits each task that awaits (about 13 in a level),
  and the loop of `doom.atm`.
- **A broadcast costs about 180 instructions for each task that awaits
  another event** (measured apart, with 1, 10, and 40 tasks). The face
  first had its tic as a broadcast, at each tic: 21.6 M of demo1. It now
  goes to the task alone (`atm_emit_to`).

With rendering, all of it is less than 2%: the renderer dominates.

## The checks of `pin`

The compiler can build a program without the checks of `pin`
(then `ATMOS_PIN=off`: the same generated C, compiled with
`-DATM_PIN_OFF`, and the runtime `libatmos-nopin.a`; since the command
line of `a4c48e5`, `atm=[pin=:off]` in the `.cfg` of the program, or
`--debug=pin` for the checks unchecked). On 2026-11-21 (compiler `009d99b`),
demo1, main build:

| | No rendering | Rendering |
|---|---|---|
| With the checks (default) | 263.7 M | 4828.2 M |
| No checks (`ATMOS_PIN=off`, then) | 256.3 M | 4819.1 M |

The checks cost 2.8% of the run with no rendering, about 13% of what the
program adds to the engine all in C (207.9 M), and 0.2% with rendering.
The sixteen tests are identical without them.

## D8: the three builds

On 2026-11-25, compiler `51cabc1`, by `tst/count.sh` and `tst/memory.sh`.
Millions of instructions; the start of the engine taken out.

| Demo | C | Main build | | Variant | |
|------|---|------------|---|---------|---|
| demo1, no rendering | 207.9 | 259.7 | +25% | 714.4 | 3.4x |
| demo2, no rendering | 144.9 | 183.6 | +27% | 500.6 | 3.5x |
| demo3, no rendering | 105.2 | 126.8 | +20% | 417.8 | 4.0x |
| demo1, rendering | 4753.9 | 4823.1 | +1.5% | 5279.5 | +11% |
| demo2, rendering | 3505.0 | 3560.9 | +1.6% | 3879.3 | +11% |
| demo3, rendering | 2028.4 | 2066.7 | +1.9% | 2359.8 | +16% |

The variant is compared with C here; against the main build, it is 2.7
to 3.3 times with no rendering.

The peak of the heap, with no rendering:

| Demo | C | Main build | Variant |
|------|---|------------|---------|
| demo1 | 3043 KiB | 7181 KiB | 7258 KiB |
| demo3 | 3149 KiB | 7287 KiB | 7366 KiB |

Of the 4.1 MiB that the program adds, 4 MiB is the stack of values that
the runtime of Atmos allocates when it starts (`atm_init`), whatever the
program; the program itself takes about 100 KiB, and the tasks of the
doors and zombiemen of the variant about 80 KiB more.

## After D6: the messages, the menus, and the automap

On 2026-11-26, compiler `6c5c40b`, by `tst/count.sh`. Millions of
instructions; the start of the engine taken out.

| Demo | C | Main build, D8 | Main build now | |
|------|---|----------------|----------------|---|
| demo1, no rendering | 207.9 | 259.7 | 294.8 | +42% |
| demo2, no rendering | 144.9 | 183.6 | 210.8 | +45% |
| demo3, no rendering | 105.2 | 126.8 | 141.8 | +35% |
| demo1, rendering | 4753.9 | 4823.1 | 4857.9 | +2.2% |
| demo2, rendering | 3505.0 | 3560.9 | 3587.7 | +2.4% |
| demo3, rendering | 2028.4 | 2066.7 | 2081.5 | +2.6% |

The three parts add about 7,000 instructions per tic: four directed
emits at each tic (`:hu.tic`, `:hu.check`, `:m.tic`, `:am.tic`), of
about 1,750 each, for work that in C is a few tests of variables. One
emit per tic to a task that holds the three would take three of them
away; it was not done, to keep the parts apart as the face is.

## After slice 1 of the rewrite: the specials in Atmos

On 2026-12-17, compiler `37b2f68` (integers of 32 bits), by
`tst/count.sh`. Millions of instructions; the start taken out. "Before"
is `e320524`, the program before the slice; "now" is after the directed
emits of the switches and the lines (the commit of this section).

| Demo | C | Before | First (all broadcast) | Now | Now / C |
|------|---|--------|-----------------------|-----|---------|
| demo1, no rendering | 208.0 | 333.4 | 977.8 | 749.3 | 3.6 |
| demo2, no rendering | 144.9 | 240.5 | 661.6 | 501.6 | 3.5 |
| demo3, no rendering | 105.2 | 158.2 | 476.6 | 373.2 | 3.5 |
| demo1, rendering | 5868.6 | 6028.3 | 6673.1 | 6444.7 | 1.10 |
| demo2, rendering | 4375.0 | 4500.9 | 4922.5 | 4762.4 | 1.09 |
| demo3, rendering | 2539.6 | 2617.1 | 2936.1 | 2832.7 | 1.12 |

What the slice costs, on demo1 with no rendering (callgrind, inclusive,
before the directed emits): `doom_emit_to` 313 M, of it `th_tic` 249 M:
one directed emit per thinker of a special per tic, about 1,750
instructions each, for work that in C is a call; `doom_emit` and
`doom_call` 309 M: the events of C that went to the whole program
(`:specials.tic` at each tic, the uses and the crossings of lines), now
emitted to the task of their module, which holds no pool. The lights
are most of what is left (`T_Glow` 140 M, `T_StrobeFlash` 59 M): their
emit, and their reads and writes of the sector through natives.

## Slice 4, step 1: each thing a task

On 2026-12-17, compiler `a49fa7f`, by `tst/count.sh`, millions of
instructions. "Before" is the program after slice 3 (the weapons).
Each mobj is a task of `game/things.atm`, which C wakes with a directed
`:tic` from `P_MobjThinker`, in the order of the list of thinkers.

| Demo | C | Before | First | Now | Now / C |
|------|---|--------|-------|-----|---------|
| demo1, no rendering | 208.0 | 749.3 | 6036 | 3058.0 | 14.7 |
| demo2, no rendering | 144.9 | 501.6 | 6217 | 2974.1 | 20.5 |
| demo3, no rendering | 105.2 | 373.2 | 3322 | 1681.2 | 16.0 |
| demo1, rendering | 5868.6 | 6444.7 | 11736 | 8750.8 | 1.49 |
| demo2, rendering | 4375.0 | 4762.4 | 10478 | 7231.8 | 1.65 |
| demo3, rendering | 2539.6 | 2832.7 | 5785 | 4139.3 | 1.63 |

Demo1 has about 1.1 M tics of things. "First" awaited `<:tic || :end>`,
called a closure twice per tic, and made the tag `tic` at each emit:
about 4,800 instructions per tic of a thing, of them 3,100 in the
runtime (calloc and free about 2 per emit, `emit_trail`, `emit_node`,
the match of the pattern). Now the task awaits `:tic` only (its end is
a last tic with its slot gone, `th_del_tic`), the check of its slot is
a literal, and the tag is made once: about 2,100 per tic.

A program of 300 tasks, each in a loop of `await`, with 1,000 rounds
of a directed `emit @t :tic` to each (300,000 emits), counts per emit:
3,470 with `await <:tic || :end>`, 1,520 with `await :tic`; one
`emit @ts :tic` to the pool in place of the 300, 2,860 per task with
`||` and 867 with `await :tic` (atmos-lang, lang `a04edc0f`); a function
called in place of the emit, 190. The `||` builds its pattern of three
nodes at each wake (about 1,400 of the 3,470). The rest of the cost of a thing is the
directed emit from C, under that number, and its natives.

One `emit @ts :tic` to the pool of things after the thinkers of C (in
place of one directed emit per thing, in the order of the list) was
tried, and differs from the first tic: the things and the specials
(the lights flicker by `P_Random`) take their random numbers in another
order. The things stay woken one by one, in the order of the list.

## Slice 4, step 2: the map and the collision in Atmos

On 2026-12-17, after `2fd192b` (p_map.c out; `game/map.atm`,
`game/collide.atm`), by `tst/count.sh`, millions of instructions.

| Demo | C | Things as tasks | Now | Now / C |
|------|---|-----------------|-----|---------|
| demo1, no rendering | 208.0 | 3058.0 | 6248.1 | 30.0 |
| demo2, no rendering | 144.9 | 2974.1 | 4937.7 | 34.1 |
| demo3, no rendering | 105.2 | 1681.2 | 3454.7 | 32.8 |
| demo1, rendering | 5868.6 | 8750.8 | 11947.5 | 2.04 |
| demo2, rendering | 4375.0 | 7231.8 | 9203.6 | 2.10 |
| demo3, rendering | 2539.6 | 4139.3 | 5917.7 | 2.33 |

On demo1 with no rendering (callgrind, inclusive), the collision is
about 3,200 M of the 6,248: `P_TryMove` 1,880 M for 32,534 calls (about
58,000 instructions a call), `P_ChangeSector` 680 M, `P_LineAttack`
460 M for 535 shots, `P_SlideMove` 133 M for 411. A call from C
(`doom_fn`, `a_call`) costs about 340 instructions; what costs is inside:
a check of a position walks 9 blocks of things and 1 to 4 of lines, and
each thing or line is a few calls of small functions of Atmos (`has`,
`touches`, `abs`, the closures of the iterators), at about 190
instructions a call, against a few for the same test in C. The natives
that read the structs (`MO(s)->x`) are cheap.

## Slice 4, step 3: the sight and the monsters in Atmos

On 2026-12-18, after `0e9197f` (the sight, the look and the walk, the
kinds of the shareware as phases), by `tst/count.sh`, millions of
instructions.

| Demo | C | Map and collision | Now | Now / C |
|------|---|-------------------|-----|---------|
| demo1, no rendering | 208.0 | 6248.1 | 15968.0 | 76.8 |
| demo2, no rendering | 144.9 | 4937.7 | 10602.8 | 73.2 |
| demo3, no rendering | 105.2 | 3454.7 | 7543.8 | 71.7 |
| demo1, rendering | 5868.6 | 11947.5 | 21675.4 | 3.69 |
| demo2, rendering | 4375.0 | 9203.6 | 14875.3 | 3.40 |
| demo3, rendering | 2539.6 | 5917.7 | 10014.6 | 3.94 |

On demo1 with no rendering (callgrind, inclusive): the sight about
6,900 M (a monster that stands looks at each of its rows; the line of
sight walks the BSP, a call of `divline_side` at each node and line,
each a function of Atmos with its natives), the look and the chase
about 7,000 M (with the sight in them), and the phases about 9,000 M,
of which the spawn of a task `Rows` at each round of a phase that
loops (stand, chase) about 3,900 M, and the emit of `:row` to the body.

After, `Phase` plays its rows itself, with no task `Rows` at each round
(a phase that loops lives in one task): demo1 with no rendering,
15,564 M (from 15,968). The spawn of a task was less of the cost than
its share in the profile said: that included the first run of its body.

## The end of slice 4

On 2026-12-18, after `d492872` (the motion, the rows, the removal and
the birth of the things in Atmos; p_mobj.c out of the build; the
monsters as the skeleton of their phases), by `tst/count.sh`, millions
of instructions.

| Demo | C | Step 3 | Now | Now / C |
|------|---|--------|-----|---------|
| demo1, no rendering | 208.0 | 15564 | 18280.2 | 87.9 |
| demo2, no rendering | 144.9 | 10602.8 | 13039.1 | 90.0 |
| demo3, no rendering | 105.2 | 7543.8 | 8755.1 | 83.2 |
| demo1, rendering | 5868.6 | 21675.4 | 23992.2 | 4.09 |
| demo2, rendering | 4375.0 | 14875.3 | 17315.1 | 3.96 |
| demo3, rendering | 2539.6 | 10014.6 | 11230.1 | 4.42 |

(Step 3 of demo1 is after the phases in one task, `c402640`.) What the
last steps add is code of C that runs for every thing at every tic (the
motion, the rows) now in Atmos: its calls and its natives.

## The order of the thinkers in Atmos (I4.6)

On 2026-12-21, by `tst/count.sh`, millions of instructions, demo1 with
no rendering: 19,155 before `75c94da` (`316f791`: the damage, the
items and the level in Atmos, and compilers `42a6fbc` and `6484b0a`,
from 18,280 at the end of slice 4), 19,875 after it (+720, 3.8%). The
walk of `order` in Atmos (`run`, with its natives, outside the emits)
is 412 M for 1.1 M tics of thinkers: about 375 instructions each,
where the loop of C took a few.

| Demo | C | Now | Now / C |
|------|---|-----|---------|
| demo1, no rendering | 208.0 | 19874.9 | 95.6 |
| demo2, no rendering | 144.9 | 14545.7 | 100.4 |
| demo3, no rendering | 105.2 | 9628.8 | 91.5 |
| demo1, rendering | 5868.6 | 25588.1 | 4.36 |
| demo2, rendering | 4375.0 | 18819.3 | 4.30 |
| demo3, rendering | 2539.6 | 12102.5 | 4.77 |

## The table read from game/info.atm (I4.1)

On 2026-12-21, after `68d5e23` (the program reads the rows and the kinds
from `game/table.atm`, made from `game/info.atm`, not from the arrays of
C), by `tst/count.sh`, millions of instructions: demo1 with no
rendering 19,466 (from 19,875), demo2 14,319, demo3 9,479; with
rendering 25,177, 18,594, 11,951. A record of Atmos read by a field
costs less than the natives that it replaced (each a call into C and a
conversion). The start costs 62 M (from 28): the table made at `P_Init`.

## The end of slice 6

On 2026-12-22, after `75bd0f1` (the game, the status bar and the sound
in Atmos), by `tst/count.sh`, millions of instructions. The start costs
65 M (from 62: the modules of slice 6).

| Demo | C | Slice 5 (`6638a73`) | Now | Now / C |
|------|---|---------------------|-----|---------|
| demo1, no rendering | 208.0 | 19466.4 | 19697.5 | 94.7 |
| demo2, no rendering | 144.9 | 14319.2 | 14490.2 | 100.0 |
| demo3, no rendering | 105.2 | 9479.0 | 9579.1 | 91.1 |
| demo1, rendering | 5868.6 | 25177.4 | 25419.2 | 4.33 |
| demo2, rendering | 4375.0 | 18593.5 | 18773.4 | 4.29 |
| demo3, rendering | 2539.6 | 11951.4 | 12057.0 | 4.75 |

Slice 6 adds about 1.2%: the tic of the game, the commands (a directed
emit to the task of the commands at each tic, and its five branches),
the sound (a call of the program for each sound and for each frame).
The things still dominate (doc/bench.md, slice 4).

## The final review (2026-12-24)

The modules call each other with no function of C between, and the flags,
the kinds and the sounds are names of Atmos. The cost of demo3 with no
drawing: 13,085 M instructions before, 13,029 M after.

## The idioms and the state variables (2026-12-24)

Instructions of the demo 3 with no drawing (callgrind):

| | M instructions |
|---|---|
| before (`90054fe`) | 13,133 |
| constant tables, `is.in` | 13,299 |
| names through their modules (`objs.T`, with no copy) | 14,107 |
| the flags as sequences and values | 14,120 |
| records of the call in the place of globals (collision, traces, sight) | 15,222 |

In all, +16%: +6% of the names, +8% of the records.

With each action as a task (`effect-task`, 2026-12-25): 15,281 M. With
the compiler 3073b25d, which reads the names of a module and the fields of a
table with no search: 11,174 M (-27%), and the best time of 5 runs goes from
1,647 to 1,217 ms (-26%). It is less than before the idioms (13,133 M, with
the old compiler).
