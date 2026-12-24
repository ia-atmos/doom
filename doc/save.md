# The save

The test of the save, and what the save of C keeps. Step I0.2 of
`.claude/plans/261216-doom-impl.md`.

## The test

`tst/reload.sh [<name>...]` runs a test of `tst/` with a `reload` every
`N` frames (35 by default; `<frame> reload` of the script saves the
game and loads it at once, inside a level), and compares its trace
with the expected trace of the run with no reload. A save that keeps
the whole state of the game gives the same trace, line by line. The
keys that the script holds down are posted again after each load
(loading a level forgets them, as a load from the menu does): the test
is about the game, not the input.

The default tests are `level` and `death`, the two that play a level
with input from a script. The demos do not reload: a load ends a demo.

## On C (2026-12-16)

`BIN=$PWD/out/doom-c-tst tst/reload.sh` (the program in Atmos gives the
same, as it uses the same `p_saveg.c`). The first frame at which each
column of the trace differs, with a reload every 35 frames:

| Column | `level` | `death` | Why |
|---|---|---|---|
| `rndindex` | 141 | 141 | `G_InitNew` clears both indexes of the random table (`M_ClearRandom`), and the save holds neither |
| `screen` | 176 | 152 | the face of the status bar draws with `M_Random` |
| `prndindex` | 246 | 246 | `P_SetupLevel` spends 144 numbers to spawn the things, then the load replaces them: the index goes back to 144 |
| `sim` | 274 | 274 | the game takes other numbers from then on |
| `x`, `y` | 778 | 778 | the player is somewhere else |

Also lost by the save of C, and not reached by these runs first: the
lifts in stasis (`P_ArchiveSpecials` looks for the thinkers with no
function in `activeceilings` only, so a stopped lift is not saved, and
its sector is free after a load; the test `plat` reaches it); the
target and the tracer of every thing (`p_saveg.c` sets them to
`NULL`), so a monster forgets whom it chases; the attacker of the
player; the sound target of each sector; the timers of the switches
(`buttonlist`); the generators of the level, such as the textures
that animate.

## Against C, while the save is the one of C

`REF=c tst/reload.sh` compares with the same reloads on the engine all
in C, in place of the run with none. Until the save of the rewrite
(step I2), the program still saves with `p_saveg.c`, and the things in
Atmos write their records into its structs (`:save.sync`) and take them
back at their first tic: this test checks that they do it as C keeps
them. A door saved with a wrong direction fails it at frame 736 of
`level`. On 2026-12-17, `REF=c tst/reload.sh all` (18 runs, all but the
demos) is identical.

The reload of the test comes after a tic, where a load of the game
comes inside one (`G_Ticker`), whose `AM_Ticker` then sees the map
closed: the reload calls `AM_Ticker` too (in C it does nothing with the
map closed), or the automap of the program, open until its next tic,
would take a key that C gives to the game.

## The save of the rewrite (2026-12-17)

`game/save.atm` writes the state of the level as data (`:Save [...]`,
plan `261216-doom-impl.md`, slice 2) and reads it back; the reload of
the test platform uses it in the program (text through `data.dump` and
`data.load`), with no level loaded again, so the input and the automap
stay as they are.

`tst/reload.sh all` with no `REF`, a reload every 35 frames and every 7:
all 46 runs (23 tests, the demos aside) have the trace of the run with
none, at every column: the first save of this game that keeps it.

What the test sees, by changing the reader: the index of `P_Random`
(+1) and the targets of the things (lost) fail `level` and `death`. The
order of the things in a block of the map, reversed, fails nothing: no
run reaches a block where it matters.

## All of it in Atmos (2026-12-24)

No section is made in C any more (`doc/state-proposal.md`, slice 5). The
file is `;; <description>`, then the table, whose field `version` must be
the one of `game/save.atm` (`VERSION`): raise it when the shape changes.

## On the rewrite (before)

The save of the rewrite (`:Save [...]`, plan `261216-doom-logic.md`)
holds all of these, so `tst/reload.sh` passes on it: that is the check
of each slice from I1.9 on.
