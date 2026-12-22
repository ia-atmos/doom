# TODO

Everything that is pending in the session `doom`: asked and not
decided, known and not done, or reported and not acknowledged. Keep it
current: remove an item when it is settled, add one whenever something
is left open.

The numbers are the items of this session, `#N` (from another session,
`doom#N`): unique, in order, never reused nor changed. Their index, with
the state of each, is `ISSUES.md`. Numbers that are missing here were
settled. A rule of the author of 2026-11-18: everything put to him has a
number, and nothing else is enumerated with bare numbers.

Last update: 2026-11-26.

## A. Decisions waiting for an answer

Each has the option recommended by this session.

| # | Decision | Recommended | State |
|---|----------|-------------|-------|
| 73 | The general instruction of the author for the ports (2026-11-26, relayed by `atmos` from `pico-1oom#29`): fidelity is the behavior observed while running, not the shape of the code nor the formats of files; idiomatic Atmos; own files in the forms of Atmos; no bugs of safety. Answer given in this session (how much is followed, what to redo, a grade of 5). To decide: the redo of #74 | Redo `menu.atm`, `hu.atm`, `am.atm` as Atmos (state in tables, questions as awaits, menus as data with lambdas); fix the reads out of bounds of the renderer in the copy and record them | asked |

## B. Work known and not done

| # | Work | Note |
|---|------|------|
| 99 | `PORTS.md` of lang (dc6299cb), the general plan of the ports, sits above the plans of this port: **state variables must go**. `doc/state.md` lists the 18 that remain in the Atmos code (S1 to S18) and two in the C of the glue, each with what would remove it; each is asked to the author, one at a time | From `atmos`, 2026-12-16. In work |
| 119 | What is still C: `doc/c-left.md` (2026-12-22). The order proposed: tests for the teleport and the BFG, then A3 to A7 and A1; the choice of B (the screens) and of D (a `DEHACKED` lump, and the patches that the engine loads by itself, lose their changes of frames and things) is the author's | Open |
| 118 | Files of C included with functions renamed (`#define F F_C`): the rename also renames the calls inside the file, so a function of C still in it called the C version, not the program's. Fixed by guards in the C files: `g_game.c` (`G_GAME_ATM`, slice 6), `p_enemy.c` (`P_ENEMY_ATM`, 2026-12-22: the actions of Doom 2 call the program's `A_FaceTarget`, `A_Chase`, `A_Fall`, and `P_CheckMeleeRange`, `P_LookForPlayers` by two new calls). Left: `p_maputl.c` keeps `P_PathTraverse_C` and `PIT_AddThingIntercepts`, which call its renamed geometry, but nothing calls them (the program traverses in `game/map.atm`) | Done |
| 117 | Slice 4, the objects and the monsters: done (2026-12-18), but I4.1 and I4.6, moved to slice 5 (the author, "1"). In Atmos: the geometry, the iterators and the traversals of the map (`game/map.atm`), the collision, the shots, the uses, the blasts, the sector changes (`game/collide.atm`, `p_map.c` out), the sight (`game/sight.atm`, `p_sight.c` out), the motion, the rows, the removal and the birth of the things (`game/motion.atm`, `game/rows.atm`, `game/spawn.atm`, `p_mobj.c` out), the look and the walk of the monsters (`game/monsters/ai.atm`), and the monsters of the shareware as the skeleton of their phases that the author reviewed (`game/monsters/body.atm`, `kinds.atm`, `attacks.atm`; rule 3A). New tests: `baron` (a command `spawn` of the test platform), `altdeath`. Not covered: the cacodemon, the lost soul and the monsters of Doom 2 (no sprites in the shareware WAD; the table plays them), the rows with no time of things, the wake of a hurt stander, the loss of a target, an event during the monster's own action. Cost: demo1 with no rendering 18,280 M instructions, 88 times C (`doc/bench.md`): the sight and the calls of Atmos in the code that runs for every thing at every tic | Done |
| 116 | Slice 3, the player and its weapons. I3.1 done: `game/player.atm` takes `p_user.c` (a task per player, woken by `P_PlayerThink`; the player is a struct of C still, read and written by natives). `onground` stays a global, as in C: its value is the one of the last move of any player. I3.2 done: `game/weapons.atm` takes `p_pspr.c` but `A_BFGSpray`: the interpreter of the rows (P_SetPsprite) and the actions, still driven by the table. I3.3 done: the sprite of the weapon goes by tasks (`Gun` per player: up, ready, fire, down; one task per weapon for its attack, a label at each row); the rows give the frames and the times only, so DeHackEd changes of the next rows or the actions of the weapons no longer apply (the author, "faz as 9 armas como tasks"); the flash stays on the rows. A save resumes each from the row of its sprite | Done (2026-12-17) |
| 115 | Slice 2, the save as data: done (2026-12-17, 95972f1..8524048). I2.2 and I2.3 done: the reader, and the reload of the test platform through the text: `tst/reload.sh all` with no `REF` passes 46 of 46 (every 35 and 7 frames), the trace of the run with none. I2.4 done: the menus save and load the file, `p_saveg.c` out; `save` has a trace per engine; the code for the save of C removed. I2.1 done: `game/save.atm` makes `:Save [...]` (the sections of C by natives, the specials from their modules at `:save.collect`, with the label of each task); `<frame> dump <file>` writes it; E1M1 at frame 1150 is 118 KB, and comes back equal through `data.load` | Done |
| 114 | Proposal of the author to `atmos` (2026-12-17): `tag(:x)` gives `:x` (today `nil`), so that `:x` and `:x [...]` are one thing for `tag` too, as they are for `await`, `match` and `data.at`. When it lands: the helper `at(p)` of doors, plats and ceilings, and the `match if type(e) == :tag => e => tag(e)` of switches and lines become `tag(p)` and `match tag(e)` | Done: merged in lang 4794f540 (atmos#227); `at(p)` and the `if type(e) == :tag` dropped (pin a49fa7f7) |
| 113 | The loop in `node_holder` was mine (diagnosed by `atmos-lang`): C kept the tasks of the automap, the messages, the menus, the face, the switches and the lines in statics with no reference, and emitted to them after an error had ended them (freed memory). Each now clears its flag in a `defer`; the repro ends with its error (rc 255) | Done (2026-12-17) |
| 112 | The migration to the new events of lang (a18129be, approved by the author in `atmos`): `::done::` is reserved and `data.at` of an ended task is `:done`: 16 sites (the label `done` is `ended`; the tests of an ended task take `:done`). No `pub`, `ret` or `emit @:task` here. Pin 0189e279. Suites 26/24/26, under ASAN too (a build in `out-asan/`, leaks not checked), reload 23/23 | Done (2026-12-17) |
| 111 | The cost of slice 1 (`doc/bench.md`): demo1 with no rendering 3.6 times C (749 M instructions against 208; 333 before the slice), with rendering 1.10 times. One directed emit per thinker per tic, about 1,750 instructions, dominates; the events of C to the whole program were moved to directed emits (978 M to 749 M). Reported to `atmos` | Open |
| 110 | I1.8, the lines and the sectors in Atmos (`game/specials/lines.atm`): slice 1 done but the teleports, moved to slice 4. Test `hurt`. Suites 26/24/26; `REF=c` reload of 23 runs identical. Not reached by any test, as in C: nothing | Done (2026-12-17) |
| 109 | I1.6, the switches and the buttons in Atmos (`game/specials/switches.atm`, with `P_UpdateSpecials`). The sum of the simulation of the test platform now covers the walls and the specials of the lines (all traces recorded again on C, only that column changed). Learned again: an event that is a tag alone has `tag(e)` = `:tag`, so a `match` takes the tag itself for those. Suites 25/23/25; `REF=c` reload of 22 runs identical | Done (2026-12-17) |
| 108 | I1.5, the floors and the stairs in Atmos (`game/specials/floors.atm`), and the test `floor` (every type, both stairs; recorded on C). Fixed on the way: `A_BossDeath` calls `EV_DoDoor` and `EV_DoFloor` with a line on the stack, so the events carry the tag (`tag_sector`), not an index of a line. Suites 24/22/24; `REF=c` reload of the 21 runs that are not demos identical | Done (2026-12-17) |
| 107 | I1.4, the ceilings in Atmos (`game/specials/ceilings.atm`). No map of the shareware WAD has a line of a ceiling, so the test platform calls the specials (`<frame> call ceiling 308 3`), and two tests, `ceil` and `plat`, recorded on C, reach every type of ceiling and lift, stasis included. Suites 23/21/23; `REF=c` reload identical; a change of the speed or of the saved direction of a stopped crusher fails them | Done (2026-12-17) |
| 106 | I1.3, the lifts in Atmos (`game/specials/plats.atm`). Learned: a closure that refers to a table fixes its floor, so a task of a pinned pool stored into that table later is an `invalid escape : pinned task` (documented in the manual, "Pin"); the module's helper is a function of the module that takes the tables. Also: `data.at` gives the label alone (`:up`) when its statement is a `loop`, and the label with its elements (`:opening [true, true]`) for a `par`: `at(p)` takes both. Open: an error inside the program during a reload (an emit from C, nested) was followed by an `atm_emit_to` that looped in `node_holder` (task.c) instead of ending; to reduce to a small program | Done (2026-12-17) |
| 105 | I1.2, the doors in Atmos (`game/specials/doors.atm`): one task per door, labels `opening`, `waiting`, `closing`, `delay`, a use as an event to the task, the direction for the save of C from `data.at`. The variant's door removed (I1.10). Checked by the suites and by `REF=c tst/reload.sh` (a reload every 35 or 7 frames, the same trace as C with the same reloads); a wrong direction at the save fails it at frame 736 of `level` | Done (2026-12-17) |
| 104 | I1.1, the lights in Atmos (`game/specials/lights.atm`, `game/thinkers.atm`): the first piece of the logic of the simulation out of C. Each light is a task with a record in Atmos; its thinker of C stays as a stub for the order; the save of C gets the records at `:save.sync` and gives them back at the first tic after a load. Suites identical | Done (2026-12-16) |
| 103 | I0.5, the numbers: the program in integers of 32 bits (`atm.cfg`), the suites identical; `fx.atm` (FixedMul, FixedDiv, the unsigned compare and shift of angles) against C on 20324 pairs (`tst/fx.sh`). Found: with integers of 32 bits on a host of 64 bits, a pointer of C does not fit an integer, so a thing cannot keep its `mobj_t*` as a number; the variant stays in 64 bits (`var.cfg`). Answer of `atmos-lang`, relayed by `atmos`: no light pointer value is planned (open with the author, atmos#224); a `native` box (`a_nat(ptr, NULL, kind)`) exists but is dynamic and pinned; the idiom is a handle, an index into a table of pointers in C, a static number. The rewrite uses handles. Questions for the compiler go through `atmos`, not to `atmos-lang` | Done (2026-12-16) |
| 102 | I0.2, the test of the save: `<frame> reload` in the test platform, `tst/reload.sh` (a reload every 35 frames; the trace must equal the one with none). On C it fails: `G_InitNew` clears the random indexes, and the save keeps neither, nor the targets; the play differs from frame 274 of `level`. Written in `doc/save.md`. The rewrite must pass it | Done (2026-12-16) |
| 101 | The prototype of the save (`proto/door.atm`, `proto/check.sh`): the door of E1M1 sector 4, one task with `goto d.state`, matches the trace of C tic by tic, also saved at 520, 600, 700 and loaded. Since lang 37b2f68 the position is `data.at(t)`, no `set` by hand. Next: the same with a `watching :blocked` (a door that reopens), when slice I1.2 gets there | Asked by the author, 2026-12-16. Done (5f7fa38, c6ddbc7) |
| 100 | The implementation plan of the whole logic: `.claude/plans/261216-doom-impl.md` (I0 groundwork with the test of the save by reloads, I1 the specials, I2 the save as data, I3 the player, I4 the objects and the monsters, I5 damage and the level, I6 the game). First slice confirmed: the specials ("1", 2026-12-16); I0 in work | Asked by the author, 2026-12-16 |
| 98 | A new goal of the author (2026-12-16): rewrite the whole logic in Atmos, with the behavior the same frame by frame; the save becomes a hierarchical file of data (the example shown serves, "Formato serve"). The plan is `.claude/plans/261216-doom-logic.md`, in the form of the instructions of `pico-endless` (its plan in lang, read there; that session waits for the author's leave to answer the question itself). Six items marked "(confirm)" are asked to the author one at a time: the scope first | In work: the plan; no code yet |
| 97 | The `goto` with labels is on `main` of lang (2026-12-16, `00729d6`, `33fd1a2`; manual "Goto"): usable by the rewrite (#98). Clocks, `&&` and the pipes of a pattern start again on entry, so for a save at any tic every counter is in the record and the task awaits the tic | From `atmos-goto` |
| 14 | The local clone of the compiler still has `fsantanna/ceu-atmos` as its remote | The change of the remote was denied by the permission classifier of the session. Harmless: the old address redirects, and fetches name `ia-atmos/lang` explicitly |
| 27 | The build needs `ATMOS=<checkout of ia-atmos/lang>`; the default is `../lang`. Since I0.1: at the commit of `tools/lang.pin`, set by `tools/setup.sh`; the Makefile warns otherwise | To revisit if the compiler gets an installed form |
| 19 | An option, not a task: once a part in Atmos is fully faithful (its screens identical), it may relax exactness in favor of expressiveness, as long as the intent of the original author is kept. Not for the simulation, on which the demos and the saved games depend | A rule of the author for all ports, relayed by the compiler session on 2026-11-14. Its recommendations: tag the faithful version first; one small commit per relaxation, saying what it gives up; a document with the deliberate differences |
| 36 | A possibility for after the faithful port, to take no action on until the author says: if the game is saved only at checkpoints, the state in the middle of a level never has to be data, so the table of states could go, and monsters, doors, and weapons could be tasks. It costs the saved games of the original and a save at any point; each task must be checked against the demos again | From the session `snapshots` (`session_011eECoiWKpJwsuKH43TLunQ`), 2026-11-14, with the words of the author as it quoted them: "se colocarmos essa restrição após o porte fiel, podemos eliminar a tabela de estados e usar Atmos mais vezes". Not checked in its transcript. Related: items 64 and 45 of the TODO of `ia-atmos/lang` |
| 37 | Not verified in the intermission: the map of the episodes 2 and 3 (animations `:level`), Doom 2, frags above zero, more than one player. The second intermission in one game is now verified (`dm2`, 2026-11-20) | Needs the registered or the Doom 2 WAD, which the session does not have; the second intermission needs a route through E1M2 |
| 42 | Not verified in the finale, ported by reading and never run: the episodes 2, 3 (the scroll and "the end"), and 4; Doom 2 (the text skipped by a button, the cast). And the finale reached by playing to the end of E1M8, in the place of the timer of a deathmatch | Needs the registered or the Doom 2 WAD; the played way needs an autopilot that kills the two barons |
| 44 | Not verified in the flow: the cycle of the Ultimate Doom (`demo4`) and of Doom 2, the secret exit itself (a switch in E1M3), the finale between the levels of Doom 2. Verified on 2026-11-20: `idclev`, a screenshot (`cheat`), the way back from the secret level (`secret`) | The first and the fourth need other WADs |
| 45 | `G_DoCompleted` stays in `g_game.c` (it decides the next level and the victory): it reads static tables of par times. Moving it means copying the tables, or editing the engine more | To decide if the study needs the decisions in Atmos |
| 60 | At each big step (a milestone, a change of what is on screen), show the author a few screenshots in the report, in this session. The tests already write them (`tst/*.png`, compared at each run) | A rule of the author for the graphic projects, relayed by `atmos` on 2026-11-26. Done for D8 on 2026-11-26 |
| 50 | Where to send: coordination, status, and questions for the author, to the session `atmos` (`session_011eECohhJbc4GMpAj3yyeEo`, since 2026-11-24); measurements on the ports and changes of the compiler, to `atmos-lang` (`session_011eECogKVQ7ZzmWCoMST2wK`); `pin`, to `atmos-pin` (`session_011eECogSDhkVfyt7qme5DLh`). The pause ended on 2026-11-25 | Relayed by `atmos` on 2026-11-24 (atmos-lang#119) |

## C. Reported or decided, and not acknowledged

| # | What | Note |
|---|------|------|
| 96 | The idioms of the author from env-pico (2026-12-14, IDIOMS.md f9757116): a constant table as the last argument with `<- &[...]`, in the 3 calls that pass a list of names to `wi_draw_place`; no other call takes a table of literals, no `<--`, no `pub`. Twenty-one tests identical, nineteen on the variant, the same under AddressSanitizer | Relayed by `atmos` on 2026-12-15 |
| 95 | The bitwise operators are functions of `bit` (lang `bbd3fa98`, atmos#214): 3 operators in 2 files rewritten by `etc/mig-bit.py`, with `import bit`; no `<-- &[...]`. Twenty-one tests identical, nineteen on the variant, the same under AddressSanitizer | Relayed by `atmos` on 2026-12-14 |
| 94 | `string.format` is removed (lang `7a60287b`): 13 calls in 4 files become `to.stringf` (by `etc/mig-stringf.py`), with `import to`; the import of `string`, now unused, is gone. Twenty-one tests identical, nineteen on the variant, the same under AddressSanitizer | Relayed by `atmos` on 2026-12-13 |
| 93 | `#205` phase 4 (2026-12-12): the program on lang `63e489fc` (after `fd6385eb`): the libraries imported (`import math, string, vector`); counted awaits as `-> drop(n-1)` (a wait of 0 skips the await, as the old `(0, :X)` did); predicates of patterns as `-> filter`; the every-3 loop of the finale as a loop of `drop(2)`; ranges `(a, b)` exclude their end now, so four loops take `b + 1`; events are tags (`a_tagz` in the glue, `:g.newgame`, `:m.open`, `:door.use.player`), text compared with `??`; the keys of tables are tags (the counters of the intermission); `string.byte`/`sub`/`split`/`char` replaced by `s@i`, slices, `vector.slices`, byte literals, and `set s@+`; `++` with a number replaced by `string.format`; natives `:bytes`, `$x:text`. Twenty-one tests identical, nineteen on the variant, the same under AddressSanitizer | Done by the session, on the order of the author relayed by `atmos` |
| 92 | The include plan of `atmos-lang` (2026-12-02): the 15 includes are imports, the parts closed modules, the C glue in `:prelude.h`/`:prelude.c`, the Makefile on `atmos --emit=c:<dir>` (one unit per module, joined into one object), five renames for names declared once, and a bug of the port that AddressSanitizer found (two messages pointing into freed strings of Atmos). A `.cfg` with the engine as `cc.src` builds the test program with one call of `atmos`, identical; the Makefile stays (the baseline in C, and four programs with different sources, which `cc.src` cannot exclude) | Done by the session, on the order of the author relayed by `atmos-lang` (`228a487`) |
| 89 | A standing rule of the author (`atmos#29`, 2026-11-26): read `ia-atmos/lang` `.claude/plans/IDIOMS.md` before writing Atmos; a rule that comes out of a review of an excerpt of this session goes to `atmos`, with its source and a before and an after. Applied on 2026-11-26: `emit`/`await` with no parentheses, the counted awaits with a space, three filters into the pattern of their loop, two runs of exclusive `if` into `ifs`, and the three flags `skipped` of the intermission replaced by the boolean that `watching` now gives. Twenty-one tests identical | Relayed by `atmos` on 2026-11-26 |
| 90 | Excerpt, idiomatic: the statistics of one player run until a key, and the boolean of the `watching` says if they were cut, `wi.atm:381` | Shown on 2026-11-26 |
| 91 | Excerpt, bad: `await (35, :wi.tic)` repeated between the counters, `wi.atm:383`. Why: a pause in tics is a counted pattern of an event, not a time; with no clock of the game in the environment, one second is 35 tics written at each place. Better: a clock of the environment in tics, as `await 1s` (the environment) | Shown on 2026-11-26 |
| 88 | The indexes by a plain name lose their parentheses (`@(key)` to `@key`): 8 lines, all in `wi.atm`; two counters became `+=`. Twenty-one tests identical, nineteen on the variant | A request of the author for every project, relayed by `atmos` on 2026-11-26 |
| 86 | Excerpt, idiomatic: a counter of the intermission, `wi.atm:345`, `set cnt@key += 2` | Shown on 2026-11-26 |
| 87 | Excerpt, bad: `WI_PLACES@(WI.epsd)@n`, `wi.atm:624`. Why: the index by a field of a table needs parentheses, so one chain mixes both forms. Better: a table of the episode kept in a local (the port), or `@` taking a path of fields (the language) | Shown on 2026-11-26 |
| 80 | Excerpt, idiomatic: the end of the game as a question awaited, `menu.atm:755` | Shown on 2026-11-26, after #74 |
| 81 | Excerpt, bad: `Ask` writes its `solo` twice, `menu.atm:466`. Why: the pattern of a `solo` is syntax, and cannot take a part on a condition (the close button only for the question to quit). Better: a pattern with a conditional part, or patterns as values (the language) | Shown on 2026-11-26 |
| 82 | Excerpt, idiomatic: the name of the map chosen by an `ifs` over tables of Atmos, `hu.atm:265` | Shown on 2026-11-26 |
| 83 | Excerpt, bad: the names of the maps read from C one by one, `hu.atm:249`. Why: they are macros of C (`d_englsh.h`), which DeHackEd replaces by their text; Atmos reads no array of C as a vector, so each name is a native literal with a cast. Better: a native literal that gives a C array of strings as a vector (the language, or the environment) | Shown on 2026-11-26 |
| 84 | Excerpt, idiomatic: the keys of the automap as a table of lambdas by the bound code, `am.atm:166` | Shown on 2026-11-26 |
| 85 | Excerpt, bad: a pan of the automap, `am.atm:137`. Why: the window of the map is a struct of C in fixed point, read by the drawing of the engine; Atmos writes no field of a struct of C, and has no macro of C (`FTOM`), so the arithmetic is C in a literal, and the answer to the engine goes by a variable (`am_eat`). Better: access to fields of C (the language, as #70), and an answer to the caller of an emit (as #68) | Shown on 2026-11-26 |
| 79 | #74, the study: the border is the save at any tic (the behavior), not the format of `p_saveg.c`, which the author freed; a snapshot of tasks is still what is missing. The variant and the face, to review by the same measure, are left: the variant is a study of the simulation as tasks, which the border keeps in C; the face is an arbiter already in one task | By the session, approved (#74) |
| 78 | #74, the bugs: two reads out of bounds of the renderer are fixed in `engine/` (a sprite past its post; a short wall texture past its column), recorded in `doc/bugs.md`; AddressSanitizer finds none left in the 21 tests; the test platform no longer pads the blocks with zeros; the expected outputs recorded again on C (only pixels changed, in 13 tests) | By the session, approved (#74) |
| 77 | #74, the automap: the keys are tables of lambdas by the bound code; its state in a table `A`. `am_map.c` stays (its drawing and geometry are arithmetic of the engine, not control) | By the session, approved (#74) |
| 76 | #74, the messages: all of `hu_stuff.c` is in `hu.atm` (out of the build of the program, not edited): the state in a table `H`, the chat as a task, the names of the maps as tables, the menu asks for a message that stays by `H.stay`; the seam of #62 is undone. Twenty-one tests identical | By the session, approved (#74) |
| 75 | #74, the menus: all of `m_menu.c` is in `menu.atm` (out of the build of the program, not edited): the menus as tables with lambdas, the questions as `await Ask`, the modals as `solo`; the seam of #63 is undone. Twenty-one tests identical | By the session, approved (#74) |
| 67 | Excerpt, idiomatic: the time of a message, `hu.atm:281`, now a `watching :hu.show` that starts the count again | Shown on 2026-11-26 |
| 68 | Excerpt, bad: a key of the chat, `hu.atm:347`. Why: the key crosses to and from C at each step (`a_dbl`, casts), and the answer to the engine is a variable of C (`hu_eat`), since an emit returns no value to the C that called it. Better: an emit that returns a value to its caller (the language), or a responder that the engine does not need answered at once (the engine, not to be changed) | Shown on 2026-11-26 |
| 69 | Excerpt, idiomatic: the skull that blinks, `menu.atm:389` | Shown on 2026-11-26 |
| 70 | Excerpt, bad: the key down in a menu, `menu.atm:505`. Why: the menus are structs of C whose items point to C functions; Atmos reads no field of a struct of C but through native literals, so the dispatcher is C between backquotes. Better: access to fields of C (the language), or the menus as data of Atmos with their functions (the port: most of `m_menu.c`) | Shown on 2026-11-26 |
| 71 | Excerpt, idiomatic: the closed map, `am.atm:204`, now an `await ... until` | Shown on 2026-11-26 |
| 72 | Excerpt, bad: the tic of the open map tested `automapactive` again inside its `watching`, `am.atm:214`. Why: the session did not know the order of the awakes; the manual fixes it (a watching awakes before its body). Fixed in `01f89e8`: the fault was of the port | Shown on 2026-11-26 |
| 66 | In each report to the author, for each group of changes, one pair of short Atmos excerpts (file and line): one idiomatic, one bad. Each excerpt has a number of this session (#N); each bad one says why, and what would make it better (the language, the environment, or the port). With the screenshots of #60. Done for D6 on 2026-11-26 (#67 to #72) | A rule of the author for all projects, relayed by `atmos` on 2026-11-26 |
| 65 | The cost of D6: the messages, the menus, and the automap add about 7,000 instructions per tic (four directed emits); the program now costs 35 to 45% more than C with no rendering, 2.2 to 2.6% with it. One emit per tic for the three would take three away; not done, to keep the parts apart | By the session, in `doc/bench.md` |
| 64 | The keys of the automap are in `am.atm` (2026-11-26): open and closed as a sequence, with a `watching` for the engine that closes it; the pans and the zooms stay variables. A new test `automap`; twenty-one identical, nineteen on the variant. With it, #11 and D6 are done | By the session, approved (#11) |
| 63 | The keys of the menus are in `menu.atm` (2026-11-26), as the same dispatcher: the modes are set by the C functions of the items, so only the skull became a sequence; the questions as awaits would need most of `m_menu.c` in Atmos. A new test `menu`; twenty identical; the variant skips it (it saves) | By the session, approved (#11) |
| 62 | The messages and the chat are in `hu.atm` (2026-11-26): the time of a message is a task that starts again, the chat a sequence; two new tests (`hu`, `chat`), nineteen identical. Not verified: the lines of other players | By the session, approved (#11) |
| 61 | #33 is verified (2026-11-26): `-tst-tics <n>` gives n tics of the clock per frame and turns `singletics` off (a sleep passes one tic, so that the engine's wait ends); the test `tics` (three per frame, two wipes) is identical to C. Seventeen tests | By the session, approved by the author ("Vá em frente com esses") |
| 59 | D8 is done (2026-11-25): `doc/study.md` opens with the answer (the border is the saved game), a table of the parts in lines, tokens, and the state variables that are gone, and the border; `doc/bench.md` has the three builds on the three demos and the peak of the heap (`tst/memory.sh`): the program adds 4.1 MiB, of which 4 MiB is the stack of values of the runtime | By the session, after the pause |
| 56 | D7 is done (2026-11-20): the variant `var.atm`, with the normal door and the zombieman as tasks; fifteen tests identical to the main build; it costs 2.7 to 3.2 times the instructions with no rendering, 9 to 14% more with it | By the session, after #52; in `doc/study.md` and `doc/seam.md` |
| 57 | In the variant, the jump of a zombieman's own action (A_Look, A_Chase) is kept and taken when the action returns, so the action of the new row runs after the old action returns, where C ran it inside. Nothing between them reads it, and the demos agree; it is a difference of order that a future action could expose | By the session |
| 58 | Not reached in the variant: the resurrection of a zombieman (no arch-vile in the shareware episode), and the jump to chase that damage gives to a standing zombieman; a zombieman respawned in Nightmare stays a C object | Note |
| 52 | D6 stops after the face, and D7 starts; the messages, the menus, and the automap stay listed for later (#11) | By the session, to be confirmed: the author's rule "work with no input" of 2026-11-20, relayed by `atmos-lang` and checked in its transcript, with the recommendation of this session |
| 53 | The tic of the face goes to its task alone (`atm_emit_to`): a broadcast costs about 180 instructions for each task that awaits another event, and the face had one at each tic | By the session. Sent to `atmos-lang` with the smallest program (2026-11-20) |
| 54 | `tst/count.sh` counts the instructions exactly (callgrind), in the place of the times of `tst/bench.sh` for comparisons (#20): the program costs 22 to 29% more than C with no rendering, under 2% with it (#51) | By the session, in `doc/bench.md` |
| 55 | Three new tests, recorded on C: `dm2` (two intermissions), `cheat` (a screenshot with `-devparm`, and `idclev13`), `secret` (the way back from E1M9); the sixteen are identical | By the session (#37, #44) |
| 49 | The face of the status bar is in `st.atm` (2026-11-18), and did not become tasks: it is an arbiter of priorities checked at each tic, and an expired face keeps its priority for one more tic. Six variables of `st_stuff.c` lost their `static`. Thirteen tests identical | Reported to the author in this session |
| 46 | D5 is done (2026-11-16): the flow is in `flow.atm` (the title, the demos, the levels, as tasks; the actions of `gameaction` as events); thirteen tests are identical | Reported to the author in this session |
| 47 | The program starts at the first call from the engine (`doom_start`), which comes before `D_DoomFrames`, and tells a game started by `-warp` by `viewactive` | Decided by this session |
| 43 | D4 is done (2026-11-16): the finale is in `fi.atm`; eleven tests are identical. The test of the finale ends E1M8 by the timer of a deathmatch, and not by playing (it was item 18) | Reported to the author in this session |
| 38 | D3 is done (2026-11-14): the intermission is in `wi.atm` (one player, deathmatch, cooperative, and the map); ten tests are identical; `doc/study.md` has the first comparison | Reported to the author in this session |
| 39 | In `wi.atm`, the graphics are asked to the WAD by name at each draw, and not loaded once as in C: 150 lines less, and nothing changes on screen | Decided by this session |
| 40 | `ANIM_RANDOM` of `wi_stuff.c` was not ported: no animation of the game is of that kind | Decided by this session |
| 32 | D2 is done (2026-11-14): the frame and the screen wipe are in `doom.atm`, each column of the melt as a task; the seven tests are identical | Reported to the author in this session |
| 34 | The wipe `ColorXForm` of `f_wipe.c` was not ported: the game never uses it | Decided by this session |
| 28 | D1 is done (2026-11-14): the program in Atmos runs the frames, with two lines changed in the engine (`doc/seam.md`); the seven tests are identical with and without Atmos | Reported to the author in this session |
| 29 | The `main` stays in the engine, against the plan: `D_DoomMain` cannot return (a local variable of it holds the name of the demo), so the engine calls the program where it had its loop | Decided by this session, after the three demos failed the other way |
| 30 | `c/` keeps in C what leaves the engine, so that the engine with no Atmos still builds (`out/doom-c`, `make test-c`): the baseline of the benchmark, and the C side of the study | Decided by this session |
| 21 | D0 is done (2026-11-14): the engine builds from the copy, the WAD is fetched from the package of Ubuntu, the test platform, seven expected outputs, the baseline of speed | Reported to the author in this session |
| 22 | The test mode edits nothing in the engine: `tst/` has its own `i_video.c`, `i_timer.c`, and `z_zone.c`. The plan had it as part of the seam | Decided by this session |
| 23 | The memory of the test platform is not the zone of the engine: reads beyond a block give zeros. Otherwise two pixels of demo1 changed at each run (the engine reads beyond the end of sprite columns, as the original) | Decided by this session. The game (`out/doom`) keeps the zone |
| 24 | `out/doom` has no sound and no network (no SDL2_mixer, no SDL2_net) | Decided by this session, to keep the dependencies to SDL2 alone |
| 25 | `tst/level` types `iddqd`: on the way to the exit of E1M1, the monsters killed the player of the autopilot | Decided by this session |
| 26 | Two commits (`1acdd84`, `fec093a`) have their trailers in the subject paragraph, by a mistake of this session in the command | Left as they are: fixing them would rewrite `main` |

## D. Older items

None.

## Settled, for the record

Answered by the author through the compiler session on 2026-11-13
("Answer doom", checked in its transcript):

- 1: the base is Chocolate Doom at `a2dfd51`; `linuxdoom-1.10` only
  as a reference for reading.
- 2: the engine is a copy of what the build needs, in one first
  commit with nothing changed.
- 3: the shareware `DOOM1.WAD` (version 1.9), fetched by a script and
  not committed. If no source is reachable, say so with the hosts
  tried; no Freedoom in its place.
- 4: how far to go after the flow is not decided now; ask again when
  the wipe, the intermission, the finale, and the flow are done.

On 2026-11-14:

- 5: D0 is done.
- 15: the two replacements of the plan (superseded by the work on it).
- 16: the author allowed the build and the run of the engine in this
  session ("go ahead").
- 6: D1 is done.
- 7: D2 is done.
- 31: the compiler session answered the two doubts on the manual (see B35).
- 8: D3 is done.
- 9 and 18: D4 is done, with its test.

On 2026-11-16, the author said to follow the recommendations of this
session:

- 17: the license stays as it is. `LICENSE` (MIT) is for the files
  outside `engine/`, which is GPL-2; a program built with the engine is
  under the GPL-2. The readme says so.
- 10: D5 is done.

On 2026-11-17, through the compiler session: the author approved the
removal of the workarounds of `pin` (the constructor of `WI` stays),
and declared the rules of `pin` stable until the next round.

- 41, 48: the two migrations of `pin` are done and acknowledged.
- 4: on 2026-11-17 the author said to go on with D6: the status bar
  and its face first, then the messages.

On 2026-11-18:

- 35: done at D3 (`TryRunTics(); st = a_chk_aborted(DOOM_ST);`).

On 2026-11-20, by the rule "work with no input" of the author:

- 20: `tst/count.sh` (#54).
- 51: measured and named (#53, #54).
- 52: settled by the session, to be confirmed (see C).

On 2026-11-22, the author acknowledged the reports ("Ack"): the items of
section C are read, and the work goes on later (D8, and #33 with him).

On 2026-11-26, the author acknowledged the reports ("ack"): #59 (D8),
#60, #61 (#33), #62, #63, #64 (D6 done), #65. The plan, D0 to D8, is
done; nothing is waiting for an answer.

On 2026-11-26, the author acknowledged the redo (#74 to #79) and the
check on the compiler `d76b547` ("Ack"); the excerpts #80 to #85 (and
#67 to #72) are to be reviewed with him one by one, later.
