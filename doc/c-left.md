# What is still C

On 2026-12-23, after slice 6 and after the port of all of it but C
(marked Done). The goal of the author:
everything but the graphics engine in Atmos. Lines of functions are
counted without comments and blanks; lines of files, whole. What the
tests reach was seen with a breakpoint on each function named, over the
34 tests of `c516551`; the counts are of then too.

## A. Logic of the game still in C

| # | What | Lines | Where | Covered by a test |
|---|------|-------|-------|-------------------|
| A1 | **Done** (`game/monsters/deaths.atm`). The end of a boss level (`A_BossDeath`, `CheckBossEnd`), the blast (`A_Explode`), the cry of the player (`A_PlayerScream`) | 129 | `p_enemy.c` | `boss`, `baron`, the demos; the ends of Doom 2, `fd-map07`; not the ones of the other episodes |
| A2 | **Done** (`game/monsters/doom2.atm`, and the tasks of `body.atm`). The actions of the monsters of Doom 2, and of the lost soul: arch-vile, revenant, mancubus, arachnotron, cyberdemon, pain elemental, Keen, the brain and its cubes, the super shotgun | 590 | `p_enemy.c` | Yes, by Freedoom (`fd-*`), but `A_StartFire`, which the original never calls |
| A3 | **Done** (`game/specials/sectors.atm`). A floor or a ceiling that moves and crushes (`T_MovePlane`) | 136 | `p_floor.c` | Yes |
| A4 | **Done** (`game/specials/sectors.atm`; the overrun of the donut stays, as it reads the memory of C). The search of the sectors around (`P_Find*`, `getSector`, ...), the overrun of the donut | 226 | `p_spec.c` | Yes, but the overrun of the donut |
| A5 | **Done** (`game/specials/teleport.atm`). The teleport (`EV_Teleport`) | 132 (file) | `p_telept.c` | `teleport` |
| A6 | **Done** (`game/map.atm`; the overrun of the intercepts stays, as it writes over variables of C). A thing in and out of its block and sector (`P_SetThingPosition`), the overrun of the intercepts | 116 | `p_maputl.c` | Yes, but the overrun |
| A7 | **Done** (`game/weapons.atm`). The spray of the BFG (`A_BFGSpray`) | 22 | `p_pspr.c` | `bfg` |
| A8 | **Done** (`game/game.atm`; what the engine asks before the program starts stays: the requests of a game, a load, a demo, the version of the game, the memory of a demo). The next weapon, the buttons of the mouse and the stick, the requests of a game, a load, a demo, the bytes of a demo | 235 | `g_game.c` | `nextweapon`, `mouse`, `joy`, `joyanalog`, the demos |
| A9 | **Done** (`game/random.atm`). The random numbers | 72 (file) | `m_random.c` | Yes |
| A10 | **Done** (`cheat.atm`; the words stay in C, for DeHackEd). The sequences of the cheats | 89 (file) | `m_cheat.c` | `cheats`; not a good music, which ends the shareware |
| A11 | **Done** (`game/info.atm`, `game/specials/switches.atm`, `anims.atm`). Data: the weapons, the sounds and musics, the switches and the animated flats | 357 (files), 62 | `d_items.c`, `sounds.c`, `p_switch.c`, `p_spec.c` | Yes; the arrays of C were also compared, item by item |

## B. The screens: logic mixed with drawing

| # | What | Lines | Where |
|---|------|-------|-------|
| B1 | **Done** (`am.atm`; the drawing stays). The automap: its window (zoom, pan, follow, marks) is logic; its lines are drawing | 1177 (file), about a third logic | `am_map.c` |
| B2 | **Done** (`hu.atm`; the drawing stays). The widgets of the messages: the text of a line, and its drawing | 347 (file) | `hu_lib.c` |
| B3 | **Done** (`st.atm`; the drawing of a number and of an icon stays). The widgets of the status bar, and the bar | 293 (file), 310 | `st_lib.c`, `st_stuff.c` |
| B4 | **Done** (`display.atm`). What a frame shows, by the state of the game (`D_Display`); who gets an event (`D_ProcessEvents`) | about 130 | `d_main.c` |

## C. The state

**Done**, but for what never changes. The players, the things, the sectors
and the lines are records of the program since 2026-12-24
(`game/players.atm`, `game/objs.atm`, `game/world.atm`); C has a copy of
what is drawn. The geometry (by the author) and the sides, their
textures (the proposal), are structs of C. Some 2,500 lines of the 15,400 of the program outside
the preludes hold a native literal. The preludes have 3,500 lines of C: the glue, and also code
(`save.atm`, 414; `menu.atm`, 257; `hu.atm`, 192). What would move, and its
cost: `doc/state-proposal.md`, for the author to decide.

## D. DeHackEd

**Done.** The readers (`deh_*.c`, 1,538 lines) stay in C, and tell the
program each field of a row, of a kind or of a weapon that a patch
changes (`DEH_Changed`): by `-deh`, by the `DEHACKED` lump of a WAD, or
by the engine itself (Freedoom, HacX, Chex Quest, the French Doom 2,
Doom 1.2). A monster or a weapon whose rows have another order or other
actions goes by the table, and not by its task. The test `deh` covers
`-deh`; a WAD with the same patch as a lump gave the same trace, by hand
(the engine refuses `-file` with the shareware), and the tests of Freedoom
load the lump of its WAD.

## E. Stays in C, by the plan or the author

The renderer (`r_*.c`), the WAD, the video, the sound device, the
network (`d_net.c`, `d_loop.c`), the configuration and the start
(`d_main.c`), the loaders of the geometry (`p_setup.c`, 362
lines: the author, 2026-12-21), `statdump.c`; the oracle (`c/main.c`)
and the test platform.

## F. Dead in the program

`P_AllocateThinker`, `AM_getIslope`, `AM_updateLightLev`, and the 10
functions renamed away in the files that are included with no guard
(`p_tick.c`, `p_setup.c`).
