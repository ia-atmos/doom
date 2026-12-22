# What is still C

On 2026-12-22, at `c516551`, after slice 6. The goal of the author:
everything but the graphics engine in Atmos. Lines of functions are
counted without comments and blanks; lines of files, whole. What the
tests reach was seen with a breakpoint on each function named, over the
34 tests.

## A. Logic of the game still in C

| # | What | Lines | Where | Covered by a test |
|---|------|-------|-------|-------------------|
| A1 | The end of a boss level (`A_BossDeath`, `CheckBossEnd`), the blast (`A_Explode`), the cry of the player (`A_PlayerScream`) | 129 | `p_enemy.c` | Yes (`baron`, the demos), but the ends of Doom 2 |
| A2 | The actions of the monsters of Doom 2, and of the lost soul: arch-vile, revenant, mancubus, arachnotron, cyberdemon, pain elemental, Keen, the brain and its cubes, the super shotgun | 590 | `p_enemy.c` | No: the shareware WAD has no such monster |
| A3 | A floor or a ceiling that moves and crushes (`T_MovePlane`) | 136 | `p_floor.c` | Yes |
| A4 | The search of the sectors around (`P_Find*`, `getSector`, ...), the overrun of the donut | 226 | `p_spec.c` | Yes, but the overrun of the donut |
| A5 | The teleport (`EV_Teleport`) | 132 (file) | `p_telept.c` | **No**: no test teleports |
| A6 | A thing in and out of its block and sector (`P_SetThingPosition`), the overrun of the intercepts | 116 | `p_maputl.c` | Yes, but the overrun |
| A7 | The spray of the BFG (`A_BFGSpray`) | 22 | `p_pspr.c` | **No**: no test fires the BFG |
| A8 | The next weapon, the buttons of the mouse and the stick, the requests of a game, a load, a demo, the bytes of a demo | 235 | `g_game.c` | In part; the next weapon, no |
| A9 | The random numbers | 72 (file) | `m_random.c` | Yes |
| A10 | The sequences of the cheats | 89 (file) | `m_cheat.c` | In part |
| A11 | Data: the weapons, the sounds and musics, the switches and the animated flats | 357 (files), 62 | `d_items.c`, `sounds.c`, `p_switch.c`, `p_spec.c` | Yes |

## B. The screens: logic mixed with drawing

| # | What | Lines | Where |
|---|------|-------|-------|
| B1 | The automap: its window (zoom, pan, follow, marks) is logic; its lines are drawing | 1177 (file), about a third logic | `am_map.c` |
| B2 | The widgets of the messages: the text of a line, and its drawing | 347 (file) | `hu_lib.c` |
| B3 | The widgets of the status bar, and the bar | 293 (file), 310 | `st_lib.c`, `st_stuff.c` |
| B4 | What a frame shows, by the state of the game (`D_Display`); who gets an event (`D_ProcessEvents`) | about 130 | `d_main.c` |

## C. The state

The control is of the program, the data mostly not: the things, the
players, the sectors, the lines and the sides are structs of C, which
the renderer reads. Some 2,550 lines of the 12,700 of the program
outside the preludes hold a native literal, most to read or write a
field. The preludes have 3,780 lines of C: the glue, and also code
(`save.atm`, 552; `menu.atm`, 257; `hu.atm`, 192).

## D. DeHackEd

The ten `deh_*.c` have 1,538 lines. Three of them (`deh_frame.c`,
`deh_ptr.c`, `deh_thing.c`, 434) change arrays that the program fills
again at `P_Init`: **those changes are lost**. That is so not only for
`-deh`, which has `-patch` in its place, but for a patch inside a WAD
(a `DEHACKED` lump), and for the patches that the engine loads by itself
(Freedoom, HacX, Chex Quest, the French Doom 2, Doom 1.2), as far as
they change the frames or the things. The shareware has none.

## E. Stays in C, by the plan or the author

The renderer (`r_*.c`), the WAD, the video, the sound device, the
network (`d_net.c`, `d_loop.c`), the configuration and the start
(`d_main.c` but B4), the loaders of the geometry (`p_setup.c`, 362
lines: the author, 2026-12-21), `statdump.c`; the oracle (`c/main.c`)
and the test platform.

## F. Dead in the program

Compiled, and called by nothing: `P_MakeDivline`, `P_TraverseIntercepts`
and the `PIT_Add*Intercepts` (`p_maputl.c`), `DecreaseAmmo` and
`P_CalcSwing` (`p_pspr.c`), `G_CmdChecksum`, `P_AllocateThinker`, and
the functions renamed away (`F_C`): 2,265 lines in seven files.
