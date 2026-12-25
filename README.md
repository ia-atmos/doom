# Doom, with its control in Atmos

A study over a highly specialized engine. The engine of Doom stays in C,
untouched; the control around its simulation is rewritten in
[Atmos](https://github.com/ia-atmos/lang), a language of structured
reactive concurrency.

- The simulation of a level (the objects and their table of states, the
  weapons, the doors and lifts) stays in C: a saved game covers it, so
  it must be data.
- What no save covers goes to Atmos, as tasks: the screen wipe, the
  intermission, the finale, and the flow of the game (title, demos,
  level, intermission, finale).

The plan is in [`.claude/plans/261113-doom.md`](.claude/plans/261113-doom.md).
So far the program in Atmos ([`doom.atm`](doom.atm)) has the loop of
frames, the screen wipe, the intermission, the finale, the flow of the
game (the title, the demos, the levels), the status bar, what a frame shows, the messages and the chat, the menus, and the keys of the automap. The comparison with C is
in [`doc/study.md`](doc/study.md). The changes to the engine are in
[`doc/seam.md`](doc/seam.md); the bugs of the original that the copy fixes,
in [`doc/bugs.md`](doc/bugs.md).

## How it was written

The port was written by Claude (Claude Code), in a session of its own,
directed by the author of Atmos, who decided the scope and each open
question; the plan, the open items, and the decisions are in
[`.claude/plans/`](.claude/plans/).

## Build and test

It needs a C compiler, `make`, SDL2 (`libsdl2-dev`), and a checkout of
the compiler of Atmos ([ia-atmos/lang](https://github.com/ia-atmos/lang)),
built, at the commit of `tools/lang.pin`. `ATMOS` is its path (default
`../lang`); the Makefile warns when it is at another commit.

```
tools/setup.sh              # SDL2 if missing, the compiler at its pin, the WAD
make ATMOS=<path>           # builds the four programs below
make ATMOS=<path> test      # runs the tests of tst/
out/doom -iwad wad/DOOM1.WAD
```

- `out/doom` is the game, with a window. It has no sound and no network:
  SDL2_mixer and SDL2_net are left out.
- `out/doom-tst` is the game over a test platform: no window, one tic
  per frame with no real time (or more, with `-tst-tics <n>`), and
  input from a script. Three files of
  `tst/` take the place of three files of the engine (`i_video.c`,
  `i_timer.c`, `z_zone.c`).
- `out/doom-c` and `out/doom-c-tst` are the engine all in C, to compare:
  `c/main.c` takes the place of the program in Atmos. `make test-c` runs
  the tests on it.

## The tests

A test is a run of `out/doom-tst` that writes one line per frame, with a
checksum of the simulation and a checksum of the 320x200 screen. The
trace must be identical to the recorded one (`tst/<name>.trace`), which
comes from the engine all in C. The `tst/<name>-*.png` are screens of the
recorded runs, kept for the eye.

| Test | What it runs |
|------|--------------|
| `demo1`, `demo2`, `demo3` | The three demos of the game |
| `title` | The cycle of the title, with no input |
| `newgame` | From the title to a new game, through the menus |
| `level` | The end of E1M1, its intermission, and the start of E1M2 |
| `save` | A save, some play, a load, and the same play again |
| `skip` | The intermission of E1M1 skipped by a key |
| `dm` | A deathmatch of one player, ended by the timer: its intermission |
| `net` | A cooperative net game of one player: the end of E1M1 and its intermission |
| `finale` | The finale of the episode 1, reached by the timer of a deathmatch on E1M8 |
| `endgame` | A new game, ended by the menu: the title starts again |
| `death` | A player dies on E1M1, and a key loads the level again |
| `dm2` | A deathmatch of one player through two intermissions |
| `cheat` | A screenshot, and `idclev13`, which starts a new game in E1M3 |
| `secret` | The way back from the secret level E1M9 to E1M4 |
| `teleport` | A teleport of E1M9: from behind, from the front, over a monster, in motion |
| `bfg` | The spray of the BFG, by a patch that gives it to the rocket |
| `boss` | The end of E1M8, by a patch that makes torches its bosses |
| `nextweapon` | The keys of the next and of the previous weapon |
| `chat`, `chatin` | The chat of a net game: the lines typed here, and those of another player |
| `automap` | The automap: its keys, its marks, and the player followed |
| `deh`, `deh2` | Patches of DeHackEd: the play of a weapon and of a monster; the sounds, the weapons, the cheats |
| `mouse`, `joy`, `joyanalog` | The mouse, and the stick, digital and analog: moves, buttons, the double click |
| `joymenu` | The menus by the joystick: a save with a name by itself, the answers to the questions |
| `cheats` | Every cheat of the keys |
| `screen` | The sizes of the screen, with a menu, the help, the pause and the automap over them |
| `frags` | The bar of a deathmatch: its frags, below zero too |
| `fd-demo1` to `fd-demo3`, `fd-guns`, `fd-magic`, `fd-near`, `fd-vile`, `fd-pain`, `fd-map07`, `fd-brain`, `fd-ssg` | Freedoom (`./wad.sh freedoom2`): its demos, each monster of Doom 2, the arch-vile and its dead, the ends of MAP07 and of MAP30, the super shotgun |
| `fd-cast` | The cast of Doom 2, with keys that kill |
| `f1-bunny` | The end of the episode 3 (`./wad.sh freedoom1`) |
| `fd-tab-guns`, `fd-tab-magic`, `fd-tab-vile`, `fd-tab-brain` | The same monsters by the table of states, by a patch of DeHackEd |
| `specials1` to `specials4`, `play1`, `fd-play1` to `fd-play4`, `net2`, `fd-net1` | Scripts of `tst/fuzz.py` |

`tst/` has some more, each with a comment at the top of its script.
`tst/all.sh` builds and runs every suite in parallel: the program, the
engine all in C, the reloads (a save and a load in the middle of each
test), and the program with AddressSanitizer.

`tst/fuzz.py` plays random scripts in the program and in C, whose traces
must be the same: `specials` (doors, lifts, ceilings, floors, stairs and
switches), `play` (monsters, weapons and items, in the shareware and in
Freedoom), `solo` and `net` (net games: of one player; demos of two to four,
cooperative or in deathmatch) and `menu` (the keys of the menus, the
automap, the cheats); with `reload`, the program with reloads against it with none.

`tst/bench.sh` measures tics per second, and `tst/count.sh` counts the
instructions exactly (it needs valgrind); see [`doc/bench.md`](doc/bench.md).

## Folders

| Folder | What |
|--------|------|
| `game.atm`, `doom.atm`, `frames.atm`, `patch.atm`, `wipe.atm`, `wi.atm`, `fi.atm`, `st.atm`, `hu.atm`, `menu.atm`, `am.atm`, `cheat.atm`, `display.atm`, `flow.atm`, `game/` | The program in Atmos (`game.atm` imports `doom.atm`, which imports the parts, each a module, and then `frames.atm`): the frames, the graphics by name, the screen wipe, the intermission, the finale, the status bar, what a frame shows, the messages and the chat, the menus, the automap, the flow of the game |
| `engine/` | A copy of Chocolate Doom. Its first commit has nothing changed, so `git diff 8f5ee02 -- engine/` is every change made to the engine |
| `c/` | What left the engine, in C as it was, for the engine with no Atmos |
| `cfg/` | `config.h`, which Chocolate Doom generates with CMake |
| `tst/` | The test platform, the tests, and their expected outputs |
| `doc/` | Documents of the study |
| `tools/` | `setup.sh`; `lang.pin`, the commit of the compiler; `units.sh`, which compiles the units of the program; `convert-*.py` |
| `proto/` | Prototypes of the rewrite of the logic (`door.atm`: save and load with `goto`) |
| `wad/` | The game data, fetched by `wad.sh` and not in the repository |

## Credits and licenses

- **Doom** is by id Software (1993). Its source code was released in
  1997, and under the GNU GPL version 2 in 1999:
  [id-Software/DOOM](https://github.com/id-Software/DOOM).
- **Chocolate Doom** is by Simon Howard and its contributors (see
  [`engine/AUTHORS`](engine/AUTHORS)), under the GNU GPL version 2:
  [chocolate-doom/chocolate-doom](https://github.com/chocolate-doom/chocolate-doom).
  `engine/` is a copy of the 301 files that the build of Doom reads, at
  the commit `a2dfd51` (2026-10-24). Its license is in
  [`engine/COPYING.md`](engine/COPYING.md).
- **The game data** (`DOOM1.WAD`, the shareware episode, version 1.9) is
  by id Software. It may be distributed freely, but its license is not
  an open one, so it is not in this repository: `wad.sh` fetches it.
- The files outside `engine/` are under the license of [`LICENSE`](LICENSE)
  (MIT). A program built from them with the engine is a work derived
  from the engine, under the GNU GPL version 2.
