# The commands of the player and the demos: transitions and skeletons

Slice 6, `g_game.c`. Rule 3A (the author, PORTS.md section 0): before
the code, the transitions (from, event, to) and the nested skeleton of
each machine of state, for the author to review. Approved by the author
on 2026-12-22 ("os esqueletos servem"); 1 to 3 are in `game/game.atm`
(`Turn`, `Click`, `Latch`, and `Commands`, which runs them before the
command at each `:cmd`); the events of 3 are `:send.pause`,
`:send.save`, `:send.clear` (a tag under `:cmd` would be a `:cmd`).

The events: `:cmd` is one call of `G_BuildTiccmd` (one command made,
`ticdup` tics), with what the keys, the mouse and the joystick hold at
that moment; `:tic` is one tic of the game (`G_Ticker`).

## 1. The turn that speeds up (`turnheld`)

A turn by the keys is slow for its first 6 tics (`SLOWTURNTICS`), then
at the speed of the run key. Today a counter, `turnheld`.

| From | Event | To |
|------|-------|----|
| still | `:cmd`, a turn held | slow (counts `ticdup`) |
| slow | `:cmd`, a turn held, < 6 tics counted | slow |
| slow | `:cmd`, a turn held, 6 tics counted | fast |
| slow, fast | `:cmd`, no turn held | still |
| fast | `:cmd`, a turn held | fast |

```
task Turn () {                          ;; gives each :cmd its turn speed
    loop {
        ::still::
        await :cmd until held(it)       ;; still: speed of the run key
        ::slow::
        watching :cmd until !held(it) {
            var n = ticdup
            loop {                      ;; slow: speed 2
                until n >= SLOWTURNTICS
                await :cmd
                set n += ticdup
            }
            ::fast::
            await false                 ;; fast: speed of the run key
        }
    }
}
```

## 2. The double click that uses (`dclick*`, twice)

With `dclick_use` on, two presses of the forward button of the mouse
(and, apart, of the strafe button) within 20 tics use, as the use key.
Today three variables for each: `dclickstate` (the button as last
seen), `dclicks` (the presses), `dclicktime` (the tics since).

| From | Event | To |
|------|-------|----|
| idle | `:cmd`, the button goes down, > 1 tic since | one (time 0) |
| one | `:cmd`, the button goes up, > 1 tic since | one, up (time 0) |
| one, up | `:cmd`, the button goes down, > 1 tic since | idle, **use** (the time is not set to 0, as the original) |
| one, one up | `:cmd`, nothing changes | the same, time + `ticdup`; > 20: idle |
| any | `:cmd`, the button changes, ≤ 1 tic since | the same, time + `ticdup` (a bounce) |
| any | `:cmd` with the use key | the presses of the forward button at 0 (not of the strafe button: the original) |

```
task Click (button) {                   ;; the forward button, or the strafe
    loop {
        ::idle::
        await :cmd until changes(it)    ;; down, more than 1 tic since
        ::one::
        val use = watching :cmd until (time > 20) {
            await :cmd until changes(it)        ;; up
            ::up::
            await :cmd until changes(it)        ;; down again
            true
        }
        if use => emit :cmd.use                 ;; this command uses
    }
}
```

The quirks of the original are kept: the time after a double click
goes on from its value; a bounce of one tic is a tic of the time.

## 3. The pause and the save sent by the next command (`sendpause`, `sendsave`)

The pause key and the menu of the save set a flag; the next command
carries it, in the place of all its buttons.

| From | Event | To |
|------|-------|----|
| none | the pause key (`G_Responder`) | pause pending |
| none | a save chosen (`G_SaveGame`) | save pending |
| pending | `:cmd` | none, the command is the pause or the save |

```
spawn {
    loop {
        val what = await <:g.pause || :g.save>
        await :cmd                      ;; this command carries it
        ...                             ;; buttons = BT_SPECIAL | ...
    }
}
```

Both pending at once: the save wins (the original sets the pause first,
then the save over it). A second pause before the command is one pause.

## 4. The playback of a demo (`demoplayback`, `netdemo`, `singledemo`)

Today `G_DeferedPlayDemo` asks, `G_DoPlayDemo` reads the header and
starts the game with the options of the demo, `G_Ticker` reads one
command per player per tic, the marker of the end (`G_CheckDemoStatus`)
gives back the options, then quits (`-playdemo`) or goes back to the
title.

| From | Event | To |
|------|-------|----|
| none | `:g.playdemo` (title, `-playdemo`, `-timedemo`) | playing (header read, game started) |
| playing | `:tic` | playing (a command per player in game) |
| playing | `:tic`, the marker | none: options back; quit (`-playdemo`), the time (`-timedemo`), else the title |
| playing | a key (the title), a new game, a load | none (the title or the game ends it) |

```
task Demo (name) {                      ;; flow.atm, in the place of today's
    val d = header(name)                ;; skill, episode, map, players, ...
    defer { options_back() }            ;; any end gives the options back
    start_game(d)
    loop on :tic {                      ;; one command per player in game
        until marker(d)
        read_commands(d)
    }
    ifs { single => quit; timing => report; else => nil }    ;; to the title
}
```

## 5. The recording of a demo (`demorecording`)

`-record` writes the header at the start of the game, one command of
the console player per tic, and the file at the end (the quit, or the
end of the game).

| From | Event | To |
|------|-------|----|
| none | the game starts with `-record` | recording (header written) |
| recording | `:tic` | recording (the command written; the buffer grows) |
| recording | quit, or the end of the game | none (marker, file written, "Demo recorded") |

```
task Record (name) {
    write_header()
    defer { write_marker(); write_file(name) }
    loop on :tic {
        write_command()
    }
}
```

No test records a demo today (the test platform plays them); the
recording would need a test that records and then plays back.

## Not machines of state

`G_Responder` (what the keys and the mouse hold: `gamekeydown`,
`mousebuttons`, which C keeps for the menus too), the speed of the run
key, the limits of the moves, `lowres_turn` (a carry of the turn): code
of one command, with no states.
