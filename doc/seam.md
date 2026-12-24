# The seam

Where the engine in C and the program in Atmos meet: every change made
to the engine, and what crosses in each direction.

`engine/` is a copy of Chocolate Doom whose first commit (`8f5ee02`) has
nothing changed. So this command shows every change:

```
git diff 8f5ee02 -- engine/
```

## Changes to the engine

Four files are changed for the seam, three more for bugs of the original (`doc/bugs.md`), and five files left the build.

| File | Change | Why |
|------|--------|-----|
| `src/doom/d_main.c`, `D_DoomLoop` | The loop `while (1) { D_RunFrame(); }` becomes one call, `D_DoomFrames();` | The loop of frames is control: it goes to the program |
| `src/doom/d_main.c`, the prototypes | `void D_DoomFrames (void);` | The declaration of the call above |
| `src/doom/d_main.c`, `D_RunFrame` | The function is removed (48 lines), with nothing rewritten around it | A frame, and the wipe that takes frames, are control: in `doom.atm`, the main loop and the task `Wipe` |
| `src/doom/d_main.c`, the "demo loop" | Removed (138 lines): `demosequence`, `pagetic`, `pagename`, and `D_PageTicker`, `D_PageDrawer`, `D_AdvanceDemo`, `D_DoAdvanceDemo`, `D_StartTitle` | The cycle of the title is control: the task `Title` of `flow.atm` |
| `src/doom/g_game.c`, `G_Ticker` | The loop that does the actions of `gameaction` (36 lines) becomes one call, `G_DoActions ();`, with its prototype | What comes after what is control: the task `Game` of `flow.atm` |
| `src/doom/st_stuff.c`, the face | `ST_calcPainOffset` and `ST_updateFaceWidget` are removed (they are in `c/main.c` as they were), with a prototype of the second; `plyr`, `st_oldhealth`, `oldweaponsowned`, `st_facecount`, `st_faceindex`, and `st_randomnumber` lose their `static` | The face is in `st.atm`, and reads and writes these variables, which the rest of the status bar keeps |
| `src/doom/am_map.c` | Included by `am.atm` (2026-12-22), with the window, the marks and their keys left out by a guard (`AM_MAP_ATM`; `c/main.c` has the keys as they were): the drawing stays, of the window that the program gives it (`am_window`) | `AM_Responder`, `AM_Ticker`, `AM_Stop` |
| `src/doom/r_things.c`, `r_draw.c`, `r_draw.h`, `r_segs.c` | Two reads out of bounds of the renderer are fixed (`doc/bugs.md`) | Not the seam: the general instruction of the author asks the bugs of safety of the original to be fixed, in this copy, for the checks |
| `src/doom/f_wipe.c` | Out of the build of the program, not edited | The screen wipe is in `wipe.atm`. The file is still in the build of the engine all in C |
| `src/doom/wi_stuff.c` | Out of the build of the program, not edited | The intermission is in `wi.atm`. The same |
| `src/doom/f_finale.c` | Out of the build of the program, not edited | The finale is in `fi.atm`. The same |
| `src/doom/m_menu.c` | Out of the build of the program, not edited | The menus are in `menu.atm`. The same |
| `src/doom/hu_stuff.c` | Out of the build of the program, not edited | The messages and the chat are in `hu.atm`. The same |

Every function removed from the engine is in `c/main.c` as it was, for
the engine all in C.

`g_game.c` is the file the plan feared: it is the flow, the commands of
the player, the demos, and the saves. Only the dispatch left it. The
functions that do each action (`G_DoNewGame`, `G_DoLoadGame`,
`G_DoSaveGame`, `G_DoPlayDemo`, `G_DoCompleted`, `G_DoWorldDone`,
`G_DoLoadLevel`) stay, and the program calls them. `G_DoCompleted` also
decides the next level and the victory; it stays because it reads three
tables of par times that are `static` in the file.

## Who runs

1. The `main` is the one of the engine (`i_main.c`), which calls
   `D_DoomMain`. The engine reads its arguments, loads the WAD, and
   starts all its parts, as before.
2. The program starts at the first call that the engine makes to it
   (`doom_start`, in `doom.atm`): the runtime of Atmos, and the main
   chunk up to its first await. This call comes from `D_DoomMain`
   (`D_StartTitle`), or from the first tic that `D_DoomLoop` runs
   before the loop of frames (`G_DoActions`), or else from
   `D_DoomFrames`.
3. `D_DoomMain` ends in `D_DoomLoop`, which opens the screen and then
   calls `D_DoomFrames`, in the `:prelude` of `doom.atm`. It is the
   environment of the program: it emits `:frame` forever.
4. The main chunk reacts to each `:frame`: it calls the engine for the
   input, the tics that are due, the sound, and the drawing.
5. The game ends inside the engine: `I_Quit` exits the process.

The plan had it the other way: the `main` in the program, which would
call `D_DoomMain` and get the control back. It does not work with the
engine as it is: `D_DoomMain` cannot return. With `-playdemo`, the name
of the demo is in a local variable of `D_DoomMain` (`demolumpname`), and
the engine keeps a pointer to it until the demo ends. A first version of
this seam made `D_DoomLoop` return, and the three demos failed at their
last tic, in `W_ReleaseLumpName`, with the name already overwritten.
So the engine stays below the program in the stack, and nothing of it is
duplicated in the program.

## What crosses

From the environment to the program:

| Event | When |
|-------|------|
| `:frame` | Once per frame, forever |

From the program to the engine, as native calls:

| Call | What |
|------|------|
| `I_StartFrame()`, `TryRunTics()`, `S_UpdateSounds(...)` | The input, the tics of the game that are due, the sound |
| `D_Display()` | Draws the game. It answers whether a wipe must start |
| `I_UpdateNoBlit()`, `M_Drawer()`, `I_FinishUpdate()` | The menu on top, and the end of a frame |
| `I_GetTime()`, `I_Sleep(1)` | The clock, for the wipe |
| `M_Random()` | The delays of the columns of the wipe |
| `I_ReadScreen(...)`, `V_DrawBlock(...)`, `I_VideoBuffer`, `Z_Malloc`, `Z_Free` | The pixels of the wipe, in C functions of the `:prelude` |
| `screenvisible`, `nodrawers`, `players[consoleplayer].mo` | Variables of the engine that the frame reads |
| `V_DrawPatch(...)`, `W_CacheLumpName(...)`, `W_CheckNumForName(...)` | The graphics of the intermission, by their names |
| `S_StartSound(...)`, `S_ChangeMusic(...)` | The sounds of the intermission |
| `G_WorldDone()` | The intermission is over: the next level may start |
| `M_Random()` | The first frame of each animation of the map |
| `wipegamestate = -1`, `gameaction = ga_worlddone`, `gamestate`, `viewactive`, `automapactive` | Variables of the engine that the finale writes: a wipe is forced, the next level is asked |
| `G_DeferedPlayDemo(...)`, `V_ScreenShot(...)` | The flow asks the engine for a demo, and for a screenshot |
| `gameaction`, `advancedemo`, `usergame`, `paused`, `gamestate`, `viewactive` | Variables of the engine that the flow reads and writes, as the C did |
| `states[]`, `mobjinfo[]`, `sprites[]` | The table of states, read by the cast of the finale |
| `gameepisode`, `gamemap`, `gamemission` | What the finale reads to choose its screens |
| `WI_WBS->...`, `players[]`, `playeringame[]`, `gamemode`, `gameversion`, `deathmatch`, `netgame` | What the intermission reads: the statistics of the level, the buttons of the players, the kind of game |

From the engine to the program:

| Call | What |
|------|------|
| `D_DoomFrames()` | Once: the engine gives the control to the program |
| `wipe_StartScreen(...)` | `D_Display` is about to draw a screen that changes the state of the game. A C function of the `:prelude`, which keeps the old screen; it emits nothing |
| `WI_Start(wbs)` | A level ended (`G_DoCompleted`). Emits `:wi.start` |
| `WI_Ticker()` | A tic of the game in the intermission (`G_Ticker`). Emits `:wi.tic` |
| `WI_Drawer()` | The intermission must be drawn (`D_Display`). Emits `:wi.draw` |
| `WI_End()` | The game left the intermission (`G_Ticker`). Emits `:wi.end` |
| (`actions`, of `game/game.atm`) | The start of each tic. For each action in `gameaction`, emits its event (`:g.newgame`, `:g.loadgame`, `:g.playdemo`, `:g.completed`, `:g.victory`, `:g.worlddone`, `:g.loadlevel`, `:g.savegame`, `:g.screenshot`). An action that no task does is an error |
| `D_StartTitle()` | The title starts (`D_DoomMain`, the menu that ends a game). Emits `:title.start` |
| `D_DoAdvanceDemo()` | The next step of the title (`RunTic`, when `advancedemo` is set). Emits `:title.next` |
| `D_PageDrawer()` | A frame of a page of the title. Emits `:page.draw` (its tic, `:page.tic`, is of `game/game.atm`) |
| `D_AdvanceDemo()` | A demo ended (`G_CheckDemoStatus`). Sets `advancedemo`, as before; emits nothing |
| `HU_Start()` | A level starts (`P_SpawnPlayer`). Makes the widgets again, and emits `:hu.start` |
| `HU_Ticker()` | A tic of a level (`G_Ticker`). Emits `:hu.tic`, then `:hu.check` |
| `HU_Responder(ev)` | An input event in a level (`G_Responder`). The shifts and the alts are handled in C; a key down emits `:hu.key`, and the function answers what the task Hud set in `hu_eat` |
| `HU_Init()`, `HU_Drawer()`, `HU_Erase()`, `HU_dequeueChatChar()` | The font, the drawing of the widgets, and the queue of the chat: functions of C in the `:prelude`, which emit nothing |
| `M_Responder(ev)` | An input event, before the game sees it (`D_ProcessEvents`). The test of the controls, the mouse and the joystick stay in C; the close button emits `:m.quit`; a key emits `:m.key`, and the function answers what the task Menus left in `m_eat` |
| `M_Ticker()`, `M_Drawer()` | A tic, and a frame (over everything). Emit `:m.tic` and `:m.draw` |
| `M_StartControlPanel()` | The engine opens the main menu (a key on the title or in a demo, `G_Responder`). Emits `:m.open` |
| `M_Init()` | Nothing: the menus are made when the program starts, after it (`M_Init` comes before the game that `-warp` starts, and the program must not start there) |
| `AM_Responder(ev)` | An input event in a level (`G_Responder`). Emits `:am.key`, and the function answers what the task Automap left in `am_eat` |
| `AM_Ticker()` | A tic of a level (`G_Ticker`). Emits `:am.tic` |
| `F_StartFinale()` | An episode ended (`G_Ticker`, `G_DoCompleted`). Sets the state of the game, chooses the text, and emits `:fi.start` |
| `F_Ticker()` | A tic of the game in the finale (`G_Ticker`). Emits `:fi.tic` |
| `F_Drawer()` | The finale must be drawn (`D_Display`). Emits `:fi.draw` |
| `F_Responder(ev)` | An input event in the finale (`G_Responder`). During the cast, a key down emits `:fi.key`, and the function answers that it took the event |

These calls come while the program is inside a call to the engine
(`TryRunTics`, `D_Display`). The status of their emits is kept in a
variable of the `:prelude`, which the literal that made the call takes:
`` `TryRunTics(); st = a_chk_aborted(DOOM_ST);` ``.

## An emit from inside a call

The intermission needs the engine to emit to the program while the program
is inside a call to the engine: the program calls the engine to run the
tics of a frame, and the engine emits `:tic` at each one.

The runtime accepts it. This program was tried on the compiler at
`5171bd1`, and prints what is expected (two tics inside each frame, and
the third tic counted across frames):

```
```:prelude
static void engine_frame (void) {       // the engine: two tics per frame
    for (int i=0; i<2; i++) {
        AVal e = a_strz("tic");
        atm_emit(e);
        a_dec(e);
    }
}
```         ;; and a `main` that emits :frame three times

spawn {
    var n = 0
    loop on :tic {
        set n += 1
        print("tic", n)
    }
}
spawn {
    watching 3, :tic {
        await(false)
    }
    print("third tic")
}
loop on :frame {
    print("frame >")
    `engine_frame();`
    print("frame <")
}
```

The task that made the call is running, and so it does not react to
what is emitted inside the call. The tasks that take the tics must be
other tasks.

## The test platform is not part of the seam

`out/doom-tst` has three files of `tst/` in the place of three files of
the engine (`i_video.c`, `i_timer.c`, `z_zone.c`), which are not edited.
See the comments of those files, and the readme.

## The engine all in C

`c/main.c` has `D_DoomFrames` as the loop that the engine had. With it
in the place of the program, `out/doom-c` and `out/doom-c-tst` are the
engine with no Atmos, to compare (`make test-c`, and the benchmark).

## The logic in Atmos (game/)

The files of C that the logic replaces leave the build of the program, or
are included by a module with what the program has left out by a guard. The
modules of the program call each other: they do not go by the names of C
(2026-12-24). What C defines there is what the rest of the engine, or the
test platform, still calls or reads.

| File | In the program |
|------|----------------|
| `p_tick.c` | Out: `game/thinkers.atm` (the order of the thinkers, a vector; the tic of each to its task), `game/level.atm` (the tic of a level) |
| `p_mobj.c` | Out: `game/objs.atm` (the records), `game/things.atm` (their tasks), `game/rows.atm` (the walk of the table, the removal), `game/motion.atm`, `game/spawn.atm`, `game/missiles.atm` |
| `p_maputl.c` | Included by `game/map.atm`: the overrun of the intercepts stays, as it writes over variables of C (`P_MAPUTL_ATM`) |
| `p_map.c` | Out: `game/collide.atm`; the use of a line, `game/player.atm` |
| `p_sight.c` | Out: `game/sight.atm` |
| `p_enemy.c` | Out: `game/monsters/` |
| `p_inter.c` | Out: `game/pickups.atm`, `game/damage.atm` |
| `p_pspr.c` | Out: `game/weapons.atm` |
| `p_user.c` | Out: `game/player.atm` |
| `p_setup.c` | Included by `game/level.atm`: the loaders of the geometry stay, by the author, 2026-12-21 (`P_SETUP_ATM`) |
| `p_spec.c` | Included by `game/specials/lines.atm`: the overrun of the donut stays (`P_SPEC_ATM`); the rest in `sectors.atm`, `anims.atm`, `switches.atm` |
| `p_doors.c`, `p_plats.c`, `p_ceilng.c`, `p_floor.c`, `p_lights.c`, `p_switch.c`, `p_telept.c` | Out: `game/specials/`; what the specials have in common, `movers.atm` |
| `p_saveg.c` | Out: `game/save.atm`; the file, `game/game.atm` |
| `info.c`, `d_items.c`, `sounds.c` | Out: `game/info.atm` (the source), `game/table.atm`, which fills `states`, `mobjinfo`, `sprnames`, `weaponinfo` and `S_sfx` for the renderer and the devices, before the sprites load (`P_Init`), with the patches |
| `m_random.c`, `m_cheat.c` | Out: `game/random.atm`, `cheat.atm` |
| `s_sound.c` | Out: `game/sound.atm`; the device stays, `i_sound.c` |
| `g_game.c` | Included by `game/game.atm`: its variables stay, the requests of a game, a load, a demo, the version, the memory of a demo (`G_GAME_ATM`); the players between their lives, `game/lives.atm` |
| `st_stuff.c` | Included by `st.atm`: the player of the bar, the words of the cheats (`ST_ATM`); `st_lib.c` is out |
| `d_main.c` | Included by `display.atm`: the start of the engine stays (`D_MAIN_ATM`) |
| `hu_lib.c` | Included by `hu.atm`: the drawing and the erasing of the lines stay (`HU_LIB_ATM`) |
| `deh_frame.c`, `deh_ptr.c`, `deh_thing.c`, `deh_weapon.c` | Tell the program each field that a patch changes (`DEH_Changed`, weak: the engine all in C has none) |

The structs of C that keep a copy, which the program never reads back:

| Struct | What | When |
|--------|------|------|
| `player_t` (`game/players.atm`) | What is drawn: the view, the colors, the two sprites | `view`, before each frame |
| `mobj_t` (`game/objs.atm`) | What is drawn; and its links, its `subsector`, its `type` | `view`, before each frame |
| `sector_t`, `line_t` (`game/world.atm`) | The heights, the light, the flat; the special | at each change |
| `buttonlist` (`game/specials/switches.atm`) | The buttons: the place of each is where its sound comes from | at each change |

What the rest of the engine calls: `G_BuildTiccmd`, `G_Ticker`,
`G_InitNew`, `G_CheckDemoStatus`, `M_Ticker`, `D_DoAdvanceDemo`,
`D_ProcessEvents` (the loop of the tics, the network), `P_FirstThinker` and
`P_NextThinker` (the precache of a level, in `r_data.c`), and
`P_TempSaveGameFile`; and by the files that a module includes, `S_Init`,
`S_SetMusicVolume`, `HU_Init`, `ST_Init`, `M_Init`, `P_Init`,
`P_InitSwitchList`, `P_InitPicAnims`, `G_BeginRecording`.

What the test platform calls (`tst/i_video.c`; the ones of `TST_` are weak,
as the engine all in C has none): `AM_Ticker`, `HU_Ticker`, `P_DamageMobj`,
`P_NoiseAlert`, `P_SpawnMobj`, `P_UseSpecialLine`, and `TST_Players`,
`TST_Player`, `TST_Things`, `TST_Special`, `TST_Start`, `TST_Dump`,
`TST_Reload_Data`.

