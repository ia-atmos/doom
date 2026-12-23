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
| `G_DoNewGame()`, `G_DoLoadGame()`, `G_DoPlayDemo()`, `G_DeferedPlayDemo(...)`, `G_DoCompleted()`, `G_DoWorldDone()`, `G_DoLoadLevel()`, `G_DoSaveGame()`, `V_ScreenShot(...)`, `S_StartMusic(...)` | The flow does each action with the function of the engine |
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
| `G_DoActions()` | The start of each tic (`G_Ticker`). For each action in `gameaction`, emits its event (`:g.newgame`, `:g.loadgame`, `:g.playdemo`, `:g.completed`, `:g.victory`, `:g.worlddone`, `:g.loadlevel`, `:g.savegame`, `:g.screenshot`). An action that no task does is an error |
| `D_StartTitle()` | The title starts (`D_DoomMain`, the menu that ends a game). Emits `:title.start` |
| `D_DoAdvanceDemo()` | The next step of the title (`RunTic`, when `advancedemo` is set). Emits `:title.next` |
| `D_PageTicker()`, `D_PageDrawer()` | A tic, and a frame, of a page of the title. Emit `:page.tic` and `:page.draw` |
| `D_AdvanceDemo()` | A demo ended (`G_CheckDemoStatus`). Sets `advancedemo`, as before; emits nothing |
| `ST_updateFaceWidget()` | A tic of the status bar (`ST_Ticker`). Emits `:st.face` |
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

The rewrite of the logic (plan `261216-doom-logic.md`), one slice at a
time. The files of C that it replaces leave the build of the program;
two more are included, unedited, with one function each renamed:

| File | In the program | The program defines |
|------|----------------|---------------------|
| `src/doom/p_tick.c` | Included by `game/thinkers.atm`, with `P_InitThinkers`, `P_AddThinker`, `P_RemoveThinker`, `P_RunThinkers`, `P_Ticker`, `P_FirstThinker` and `P_NextThinker` renamed: its list is no longer used (2026-12-21) | the order of the thinkers is a vector of Atmos (`order`); `P_Ticker` and `P_RunThinkers` are Atmos (a tic to the task of each thinker, in order, by a directed emit; a thinker with no task runs its function of C); `P_FirstThinker` and `P_NextThinker` walk the order for C (the teleports, the precache, Doom 2, the saves, the checksum of the test platform); `P_InitThinkers`: the order emptied, then `:thinkers.reset`; `P_AddThinker` and `P_RemoveThinker`: a thing gets or loses its slot and its task |
| `src/doom/p_mobj.c` | Out (2026-12-18): `game/things.atm` (the stub thinker, the rows of a monster, the explosion, the respawns), `game/rows.atm` (the walk of the table, the removal), `game/motion.atm`, `game/spawn.atm` | `P_MobjThinker`: a stub, `:tic` to the task of the thing; `P_SetMobjState` (for a monster of `game/monsters/kinds.atm`, the row says an event of its life: `:mo.pain`, `:mo.die`, `:mo.raise`, `:mo.gibs`, `:mo.wake`; while its own action runs, the event waits for the action), `P_ExplodeMissile`, `P_RemoveMobj`, `P_RespawnSpecials`, `P_SpawnMobj`, `P_SpawnMapThing`, `P_SpawnPlayer`, `P_SpawnPuff`, `P_SpawnBlood`, `P_SpawnMissile`, `P_SpawnPlayerMissile`, each a call by `doom_fn`; `P_SubstNullMobj` and the queue of the items of deathmatch 2 (`itemrespawnque`, which `p_setup.c` empties), in C |
| `src/doom/p_maputl.c` | Included by `game/map.atm`, with all but the overrun of the intercepts left out by a guard (`P_MAPUTL_ATM`) | the eight, each a call of a function of the program (`doom_fn`), and `P_SetThingPosition` and `P_UnsetThingPosition`, by the pointer of the thing |
| `src/doom/p_map.c` | Out (2026-12-17): `game/collide.atm` | its functions (`P_CheckPosition`, `P_TryMove`, `P_TeleportMove`, `P_ThingHeightClip`, `P_SlideMove`, `P_AimLineAttack`, `P_LineAttack`, `P_UseLines`, `P_RadiusAttack`, `P_ChangeSector`), each a call by `doom_fn`; the globals that C reads (`floatok`, `tmfloorz`, `ceilingline`, `spechit`, `numspechit`, `linetarget`, `attackrange`) |
| `src/doom/p_sight.c` | Out (2026-12-18): `game/sight.atm` | `P_CheckSight`, a call by `doom_fn` |
| `src/doom/p_enemy.c` | Out (2026-12-23): `game/monsters/` (`ai.atm`, `attacks.atm`, `deaths.atm`, `doom2.atm`) | `P_NoiseAlert`, and the actions `A_Look`, `A_Chase`, `A_FaceTarget`, `A_Pain`, `A_Scream`, `A_XScream`, `A_Fall` (`ai.atm`) and the attacks `A_PosAttack`, `A_SPosAttack`, `A_TroopAttack`, `A_SargAttack`, `A_HeadAttack`, `A_BruisAttack` (`attacks.atm`), and `A_Explode`, `A_PlayerScream`, `A_BossDeath` (`deaths.atm`), and the ones of Doom 2 (`doom2.atm`), which the table of states still names: each a call by `doom_fn` |
| `src/doom/p_inter.c` | Out (2026-12-20): `game/pickups.atm` (the items, a table by sprite), `game/damage.atm` (the damage, the death) | `P_TouchSpecialThing`, `P_GivePower` (the cheats of `st_stuff.c`), `P_DamageMobj`, `P_KillMobj`, each a call by `doom_fn`; `maxammo` and `clipammo`, which a dehacked patch changes |
| `src/doom/p_setup.c` | Included by `game/level.atm`, with `P_SetupLevel` and `P_LoadThings` renamed: the loaders of the geometry stay, and the geometry stays in the structs of C, which the renderer reads (the author, 2026-12-21) | `P_SetupLevel`: starts the program if a `-warp` comes first, then a call by `doom_fn`; the things of the map are read into a vector of Atmos and spawned from it |
| `src/doom/info.c` | Out (2026-12-21): `game/info.atm` (made once by `tools/convert-info.py`, the source from then on), `game/table.atm` | `states`, `mobjinfo`, `sprnames`: filled from `game/info.atm` (and a patch, `-patch file.atm`, from `tools/convert-deh.py`) at `P_Init` (renamed in `p_setup.c`, `game/level.atm`), before the sprites load; a DeHackEd patch of C, applied before, reaches the table by `DEH_Changed`; the program reads `ROWS` and `KINDS` of `game/table.atm` |
| `src/doom/d_items.c`, `sounds.c` | Out (2026-12-22): `game/info.atm` | `weaponinfo`, `S_sfx`, `S_music`: filled by the program, for the bar and the sound device |
| `src/doom/m_random.c`, `src/m_cheat.c` | Out (2026-12-22): `game/random.atm`, `cheat.atm` | `P_Random`, `P_SubRandom`, `M_Random` (the actions of Doom 2, the variant), `rndindex`, `prndindex` |
| `src/doom/g_game.c` | Included by `game/game.atm`, with the players between their lives left out (`G_GAME_ATM`, a guard in the file: g_game.c calls them too); the rest stays C until its part (slice 6) | `G_InitPlayer`, `G_PlayerFinishLevel`, `G_PlayerReborn`, `G_DeathMatchSpawnPlayer`, `G_DoReborn`, `G_ExitLevel`, `G_SecretExitLevel`, `G_DoCompleted`, `G_WorldDone`, `G_DoWorldDone`, `G_DoLoadLevel`, `G_Responder`, `G_Ticker`, `G_DoPlayDemo` (the task `Playback` reads the commands; `G_ReadDemoTiccmd`, the bytes, stays C), `G_BeginRecording` (the task `Record` writes the commands, and the file at its end), `G_CheckDemoStatus`, `G_InitNew` (a fast game changes `game/table.atm` too), `G_DoNewGame`, `G_DoLoadGame`, `G_DoSaveGame`, each a call by `doom_fn` (`G_CheckSpot` and the par times are the program's); `G_BuildTiccmd`: `:cmd` to the task `Commands` (the turn, the double clicks, the pause and the save sent, the command); `G_SaveGame`: `:send.save` to it; the joystick of a command, in C (`gg_joy_*`) |
| `src/doom/st_stuff.c` | Included by `st.atm` (2026-12-22), with all but the player of the bar, the words of the cheats and the names of the places left out by a guard (`ST_ATM`) | `ST_Responder`, `ST_Ticker`, `ST_Start`, `ST_Init` |
| `src/doom/st_lib.c` | Out (2026-12-22): `st.atm` | none |
| `src/doom/d_main.c` | Included by `display.atm` (2026-12-22), with `D_Display` and `D_ProcessEvents` left out by a guard (`D_MAIN_ATM`): the start of the engine stays | `D_ProcessEvents` |
| `src/doom/s_sound.c` | Out (2026-12-22): `game/sound.atm` (the channels as a vector of Atmos, their sources as pointers, the music) | `S_Init`, `S_Start`, `S_StartSound`, `S_StopSound`, `S_UpdateSounds`, `S_PauseSound`, `S_ResumeSound`, `S_SetSfxVolume`, `S_StartMusic`, `S_ChangeMusic`, `S_StopMusic`, each a call of the program; `S_SetMusicVolume`, `S_MusicPlaying`, `S_Shutdown` and the configuration (`sfxVolume`, `musicVolume`, `snd_channels`) in C; the device stays `i_sound.c`, which tells the test platform what it is asked (`TST_Sound`) |
| `src/doom/p_saveg.c` | Out (2026-12-17): `game/save.atm` writes and reads the file as data | what `g_game.c` and the menus call: `P_SaveGameFile`, `P_TempSaveGameFile`, `save_stream`, the header, the archive and unarchive functions (the last of each does all) |
| `src/doom/p_lights.c` | Out: `game/specials/lights.atm` | its functions: the spawns and the thinkers of the lights, `EV_StartLightStrobing`, `EV_TurnTagLightsOff`, `EV_LightTurnOn` |
| `src/doom/p_pspr.c` | Out: `game/weapons.atm` | `P_SetupPsprites`, `P_DropWeapon`, `A_BFGSpray`, and the actions of the weapons in the table of states (each a directed event to the module); `P_SetPsprite` and the actions are Atmos |
| `src/doom/p_user.c` | Out: `game/player.atm` | `P_PlayerThink`: `:tic` to the task of the player |
| `d_player.h` | The players are records of `game/players.atm` (2026-12-23); `players[]` keeps `mo`, `attacker`, and what is drawn | `view`, before each frame; `D_Say`, the message of a player that leaves (weak in `d_net.c`); `TST_Players` and `TST_Player` (weak in `tst/i_video.c`) |
| `src/doom/p_switch.c` | Out (2026-12-22): `game/specials/switches.atm`, with the list of the switches | `P_ChangeSwitchTexture`, `P_StartButton`, `P_UseSpecialLine`, `P_InitSwitchList`; the array `buttonlist`, a copy, for the place of its sounds |
| `src/doom/p_spec.c` | Included by `game/specials/lines.atm`, with all but the overrun of the donut left out by a guard (`P_SPEC_ATM`): the searches of the sectors are in `game/specials/sectors.atm`, the animations in `anims.atm` | `P_CrossSpecialLine`, `P_ShootSpecialLine`, `P_PlayerInSpecialSector`, `P_SpawnSpecials`, `EV_DoDonut`, `P_UpdateSpecials`, `P_InitPicAnims` |
| `src/doom/p_floor.c` | Out: `game/specials/floors.atm`; `T_MovePlane` in `game/specials/sectors.atm` | `T_MoveFloor`, `EV_DoFloor`, `EV_BuildStairs` |
| `src/doom/p_telept.c` | Out (2026-12-22): `game/specials/teleport.atm` | `EV_Teleport` (for the test platform) |
| `src/doom/hu_lib.c` | Included by `hu.atm`, with the text of the lines left out by a guard (`HU_LIB_ATM`): the drawing and the erasing stay | none |
| `src/doom/deh_frame.c`, `deh_ptr.c`, `deh_thing.c`, `deh_weapon.c` | Tell the program each field that a patch changes (`DEH_Changed`, weak: the engine all in C has none) | `DEH_Changed` (`game/table.atm`) |
| `src/doom/p_ceilng.c` | Out: `game/specials/ceilings.atm` | its functions: `EV_DoCeiling`, `EV_CeilingCrushStop`, `P_ActivateInStasisCeiling`, `T_MoveCeiling`, `P_AddActiveCeiling` (for `p_saveg.c` only), `P_RemoveActiveCeiling`; the array `activeceilings` stays |
| `src/doom/p_plats.c` | Out: `game/specials/plats.atm` | its functions: `EV_DoPlat`, `EV_StopPlat`, `P_ActivateInStasis`, `T_PlatRaise`, `P_AddActivePlat` (for `p_saveg.c` only), `P_RemoveActivePlat`; the array `activeplats` stays, for `p_saveg.c` and `p_spec.c` |
| `src/doom/p_doors.c` | Out: `game/specials/doors.atm` | its functions: `EV_DoDoor`, `EV_DoLockedDoor`, `EV_VerticalDoor`, `P_SpawnDoorCloseIn30`, `P_SpawnDoorRaiseIn5Mins`, `T_VerticalDoor` |

What crosses:

| Direction | What |
|-----------|------|
| Engine to program | A function of C that the program took, which C still calls often (the map, the collision): a call of a function of the program with integers, by `doom_fn` (`a_call`, about 340 instructions, against 1,500 for an emit); a thing is its slot, a line its index; a function of C that it takes (an iterator's) is called back from a stack in C |
| Engine to program | The thinker of a light, a door or a thing (a stub, at its place in the list): `:tic` to its task. A function of C that the program took: an event with its arguments (`:light.flash [...]`, `:door.ev.do [...]`), and for one that returns a number, what the program puts in `doom_ret` (`doom_call`). `:thinkers.reset`, `:save.sync` |
| Program to engine | The sectors and the lines by index: light, heights, tag, special; `T_MovePlane`, `P_FindLowestCeilingSurrounding`, `P_FindMinSurroundingLight`, `getNextSector`, `S_StartSound`, `P_Random`; the structs of the thinkers, written only at `:save.sync` |

## The variant (var.atm)

A second program, for the study only (`make var`, `make test-var`). It
changes nothing of the engine either: one more file leaves its build and
are included, unedited, in the program, with some functions renamed by
the preprocessor, which the program then defines.

| File | In the variant | The program defines |
|------|----------------|---------------------|
| `src/doom/p_mobj.c` | Included by `var/zombie.atm`, with `P_SetMobjState`, `P_SpawnMobj`, and `P_SpawnMapThing` renamed | The three: a task for each zombieman, the rest to the originals |

What crosses, besides the main build:

| Direction | What |
|-----------|------|
| Engine to program | `Z_Thinker`, the thinker of a zombieman: it moves as `P_MobjThinker`, then `:z.tic` to its task. `P_SetMobjState` on a zombieman from outside its action: `:z.jump` to its task |
| Engine to program | `:z.spawn`: a task is born |
| Program to engine | `A_Look`, `A_Chase`, `A_FaceTarget`, `A_PosAttack`, `A_Pain`, `A_Scream`, `A_XScream`, `A_Fall` (the zombieman); the rows of the table, as data |

Every comparison of a thinker with `P_MobjThinker` in the engine
(`A_BossDeath`, `A_KeenDie`, the teleport, the precache, the saved game)
does not see the zombieman of the variant, whose thinker is another. None
of them is about the zombieman, but for the precache of its sprites,
which are then read when first drawn. The test platform counts it as an
object (`tst/i_video.c`, a weak symbol).
