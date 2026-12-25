# Items of the session `doom`

Every item of this session, by its number. A number is never reused nor
changed: an item that closes, or that moves to another session, keeps
it. Inside this session an item is `#N`; from another session it is
`doom#N`. The rule is the author's, of 2026-11-18 (`ia-atmos/lang`,
`.claude/plans/TODO.md`, "Standing rules"). The numbers 1 to 51 are the
ones this session already used in its `TODO.md`. The details of the open
items are in `TODO.md`.

States: **open** (waits for the author), **work** (known, not started,
no decision needed), **done**, **closed** (settled with no change),
**note** (recorded, no action).

| # | Item | State |
|---|------|-------|
| 1 | The base of the engine: Chocolate Doom at `a2dfd51` | done 2026-11-13 |
| 2 | The engine as a copy, with a first commit untouched | done 2026-11-13 |
| 3 | The game data: the shareware `DOOM1.WAD`, fetched by a script | done 2026-11-13 |
| 4 | How far to go after the flow (D6) | done 2026-11-17: the status bar and its face first, then the messages; see #52 |
| 5 | D0: the engine, the data, the test mode, the expected outputs | done 2026-11-14 |
| 6 | D1: the seam | done 2026-11-14 |
| 7 | D2: the screen wipe | done 2026-11-14 |
| 8 | D3: the intermission | done 2026-11-14 |
| 9 | D4: the finale | done 2026-11-16 |
| 10 | D5: the flow of the game | done 2026-11-16 |
| 11 | D6: the status bar, the messages, the menus, the automap | done 2026-11-26 (#62, #63, #64) |
| 12 | D7: the variant, a door and the zombieman as tasks | done 2026-11-20 (#56) |
| 13 | D8: the study and the benchmark | done 2026-11-25 (#59) |
| 14 | The local clone of the compiler has the old address as its remote | note |
| 15 | The two replacements of the plan | closed 2026-11-14 |
| 16 | A permission to build and run the engine in this session | done 2026-11-14 |
| 17 | The license of the repository | done 2026-11-16: MIT outside `engine/`, GPL-2 in it |
| 18 | A test of the finale | done 2026-11-16 |
| 19 | Relax exactness for expressiveness, after full fidelity | note: an option of the author, not a task |
| 20 | `tst/bench.sh` has a grain of 1 ms | done 2026-11-20: `tst/count.sh` (#54) |
| 21 | D0 reported | closed |
| 22 | The test mode edits nothing in the engine | closed |
| 23 | The memory of the test platform gives zeros beyond a block | closed |
| 24 | `out/doom` has no sound and no network | closed |
| 25 | `tst/level` types `iddqd` | closed |
| 26 | Two commits with their trailers in the subject | closed: left as they are |
| 27 | The build needs `ATMOS=<checkout of the compiler>` | note |
| 28 | D1 reported | closed |
| 29 | The `main` stays in the engine | closed |
| 30 | `c/` keeps in C what leaves the engine | closed |
| 31 | Two doubts on the manual of the compiler | closed 2026-11-14 |
| 32 | D2 reported | closed |
| 33 | The wipe with more than one tic per frame, not verified | done 2026-11-26 (#61) |
| 34 | The wipe `ColorXForm` not ported | closed |
| 35 | The status of an emit made inside a call (`a_chk_aborted`) | done at D3 |
| 36 | Saves at checkpoints only, so that the table of states could go | note: no action until the author says |
| 37 | Not verified in the intermission (other episodes, Doom 2, frags) | note: needs other WADs; the second intermission is verified (#55) |
| 38 | D3 reported | closed |
| 39 | The graphics of the intermission asked by name | closed |
| 40 | `ANIM_RANDOM` not ported | closed |
| 41 | The first migration of `pin` | done 2026-11-15 |
| 42 | Not verified in the finale (other episodes, Doom 2) | note: needs other WADs |
| 43 | D4 reported | closed |
| 44 | Not verified in the flow (Ultimate, Doom 2, the secret exit itself) | note: `idclev`, the screenshot, the way back from E1M9 verified (#55) |
| 45 | `G_DoCompleted` stays in `g_game.c` | note |
| 46 | D5 reported | closed |
| 47 | The program starts at the first call from the engine | closed |
| 48 | The second migration of `pin` | done 2026-11-17 |
| 49 | The face did not become tasks | closed: reported, in `doc/study.md` |
| 50 | Findings on `pin` go to `atmos-pin`, the rest to `atmos-lang` | note |
| 51 | With no rendering, the program is slower than C (44 against 33 ms) | done 2026-11-20: the broadcast and the face (#53, #54) |
| 52 | D6: stop after the face and go to D7, or go on with the messages | done 2026-11-20 by the session, to be confirmed: D7 |
| 53 | The tic of the face to its task alone (`atm_emit_to`) | done 2026-11-20; sent to `atmos-lang` |
| 54 | `tst/count.sh`: the instructions, counted exactly | done 2026-11-20 |
| 55 | Three new tests: `dm2`, `cheat` (with the screenshot), `secret` | done 2026-11-20 |
| 56 | D7 done: the variant, fifteen tests identical, its cost | done 2026-11-20 |
| 57 | The jumps of a zombieman's own action are taken after it returns | closed: by the session, in the study |
| 58 | Not reached in the variant: the resurrection, the damage of a standing zombieman, Nightmare | note |
| 59 | D8 done: the answer, the parts in numbers, the border; the three builds and the memory | done 2026-11-25 |
| 60 | Screenshots in the report at each big step | rule of the author |
| 61 | The wipe verified with three tics per frame (`-tst-tics`, test `tics`) | done 2026-11-26 |
| 62 | The messages and the chat in `hu.atm`; tests `hu` and `chat` | done 2026-11-26 |
| 63 | The keys of the menus in `menu.atm`; test `menu` | done 2026-11-26 |
| 64 | The keys of the automap in `am.atm`; test `automap`; D6 done | done 2026-11-26 |
| 65 | The cost of D6, four emits per tic | note |
| 66 | A pair of Atmos excerpts, idiomatic and bad, per group of changes in a report | rule of the author |
| 67 | Excerpt, idiomatic: the time of a message (`hu.atm:281`) | shown |
| 68 | Excerpt, bad: a key of the chat (`hu.atm:347`), the interface with C | shown |
| 69 | Excerpt, idiomatic: the skull (`menu.atm:389`) | shown |
| 70 | Excerpt, bad: the key down in a menu (`menu.atm:505`), structs of C | shown |
| 71 | Excerpt, idiomatic: the closed map (`am.atm:204`) | shown |
| 72 | Excerpt, bad: a guard repeated in the tic of the map (`am.atm:214`), fixed | shown, fixed |
| 73 | The general instruction for the ports: answer and grade | asked |
| 74 | The redo after #73 | done 2026-11-26 (#75 to #79) |
| 75 | The menus redone as Atmos (#74) | done 2026-11-26 |
| 76 | The messages redone as Atmos (#74) | done 2026-11-26 |
| 77 | The keys of the automap as tables (#74) | done 2026-11-26 |
| 78 | Two reads out of bounds of the renderer fixed (`doc/bugs.md`) | done 2026-11-26 |
| 79 | The border restated: the save at any tic, not its format | done 2026-11-26 |
| 80 | Excerpt, idiomatic: the end of the game awaited (`menu.atm:755`) | shown |
| 81 | Excerpt, bad: two `solo` for one condition (`menu.atm:466`) | shown |
| 82 | Excerpt, idiomatic: the name of the map by an `ifs` (`hu.atm:265`) | shown |
| 83 | Excerpt, bad: the names of the maps read from C one by one (`hu.atm:249`) | shown |
| 84 | Excerpt, idiomatic: the keys of the automap as a table (`am.atm:166`) | shown |
| 85 | Excerpt, bad: a pan of the automap in C (`am.atm:137`) | shown |
| 86 | Excerpt, idiomatic: `set cnt@key += 2` (`wi.atm:345`) | shown |
| 87 | Excerpt, bad: `WI_PLACES@(WI.epsd)@n` (`wi.atm:624`) | shown |
| 88 | `@(name)` to `@name`, in `wi.atm` | done 2026-11-26 |
| 89 | Read IDIOMS.md before writing Atmos; send new rules to `atmos` | rule of the author |
| 90 | Excerpt, idiomatic: the boolean of `watching` (`wi.atm:381`) | shown |
| 91 | Excerpt, bad: `await (35, :wi.tic)` as a second (`wi.atm:383`) | shown |
| 92 | The parts as closed modules, the new command line | done 2026-12-02 |
| 93 | The migration of #205 phase 4 (lang 63e489fc) | done 2026-12-12 |
| 94 | `string.format` to `to.stringf` (lang 7a60287b) | done 2026-12-13 |
| 95 | The bitwise operators as `bit` (lang bbd3fa98) | done 2026-12-14 |
| 96 | Constant tables on the call (`<- &[...]`) | done 2026-12-15 |
| 97 | `goto` with labels: doors and the like as tasks with saved games (possibility) | the author's to decide |
| 98 | The whole logic in Atmos, frame by frame; a hierarchical save | new goal of the author, 2026-12-16 |
| 99 | State variables must go: `doc/state.md` | done 2026-12-24; what remains is there, with why |
| 100 | The implementation plan of the whole logic | written 2026-12-16 |
| 116 | Slice 3, the player and its weapons | done 2026-12-17 |
| 117 | Slice 4, the objects and the monsters | done 2026-12-18 |
| 118 | C files included with renamed functions: their internal calls go to C | done 2026-12-22 (guards) |
| 119 | What is still C (`doc/c-left.md`) | A, B, D done 2026-12-23; the state (C) open |
| 120 | A walk of the thinkers in a pass read freed ones (test `boss`) | done 2026-12-22 |
| 121 | The monsters of Doom 2 as tasks (`doc/doom2-labels.md`) | done 2026-12-23 |
| 122 | A monster that is being raised ignored a hit (test `fd-vile`) | done 2026-12-23 |
| 123 | The state in Atmos (`doc/state-proposal.md`) | proposal 2026-12-23; slice 1, the players (+1% of instructions), and the slices 2 and 3, the things (+14%, +10%), done 2026-12-23; slice 4, the sectors and the lines (+2%), done 2026-12-24; slice 5, the save (no cost in play), done 2026-12-24: all done |
| 124 | `data.load` gives the least integer (-2147483648) as a float; worked around in `game/save.atm` (the angle of a thing) | reported to `atmos` 2026-12-23; fixed there (lang main f7e059b2): the workaround went with the pin 3073b25d, 2026-12-25 |
| 125 | Final review of the code (the author, 2026-12-24): the modules call each other and not by names of C; what is left of the conversion goes: the calls from module to module by C from 204 to 18, the C of the preludes from 3,115 to 2,200 lines | done 2026-12-24 |
| 126 | Doors that a line tells to close (specials 3, 16, 42, 50, 75, 76, 107, 110, 113, 116) opened first: `goto d.at` with the label in `state` (since `dbae76e`) | fixed 2026-12-24; `tst/fuzz.py`, tests `specials1` to `specials4` |
| 127 | A switch did not change, nor sound, on a wall with two textures: an `int*` on a field of 16 bits, in the C of `switches.atm`, where the warnings were off | fixed 2026-12-24; the program compiles with the warnings on, and three of them are errors |
| 128 | A save lost which special moves a sector, when two of them had it (a donut around a moving sector) | fixed 2026-12-24: `mover` in the sectors of the save (version 2) |
| 129 | A player that died by its own shot (a rocket at a wall) ended the task of its weapon in the middle of the shot: the rest of the explosion was lost | fixed 2026-12-24: the weapon goes down after the action; `tst/fuzz.py play`, tests `play1`, `fd-play1` |
| 130 | A row set on a monster by its own action (a lost soul that flies and hits something in a step of its chase) waited for the action to end, and C does it at once | fixed 2026-12-24: it goes by the table, and the life of the monster starts again there (`:mo.again`); test `fd-play2` |
| 131 | In C, a monster went on after a thing that was gone (bug 4 of `doc/bugs.md`), so the two differed | fixed in the copy of C 2026-12-24; test `fd-play3` |
| 132 | `tst/fuzz.py` for net games, deathmatch and the menus (the author, 2026-12-24) | done 2026-12-24: no difference from C (600 demos of 2 to 4 players, 300 games of one, 500 of the menus) |
| 133 | Are the idioms and the state variables right? (the author, 2026-12-24; "faca tudo"): constant tables, names through their modules, sets by `is.in`; the state variables of `doc/state.md`; the globals of a call | done 2026-12-24 |
| 134 | An `emit` to a task whose own action runs ends it in the middle: counters in `rows.atm` and `weapons.atm` | done 2026-12-25: the author's idiom `effect-task`, each action a task of its own |
| 135 | Compiler 3073b25d (the author, 2026-12-25): cheaper reads of fields; `frames.atm` is the body of a task (`import task`) | done 2026-12-25 |
| 136 | A load put a thing in the list of the sector where it is, not of the one that had it (a missile that explodes as it is born has moved half a step): the sprites could be drawn in another order. Only the screen, not the play; found by `tst/fuzz.py play reload`, older than the compiler 3073b25d | fixed 2026-12-25; test `fd-play4` |
