# The cast, the bunny and the faces: their labels

Written on 2026-12-24 (S12, S13, S14 of state.md), on the author's "faca
tudo, va em frente": the skeletons are here for him to read. Each was
compared with C, frame by frame: the tests `fd-cast` and `f1-bunny`, and
38,500 frames of random keys.

## The cast (`fi.atm`, `FI_Cast`)

| From | Event | To |
|---|---|---|
| living | a key (`:fi.key`) | dying |
| living | the last row (only by a patch) | the next monster, living |
| dying | a key | dying (nothing) |
| dying | the last row of the death | the next monster, living |
| walk | 12 rows | attack |
| attack | 12 rows, or the row of the walk again, or the one row of the player | walk |

```
loop {
    ::living::
    val alone = watching :fi.key { await CastRows(<the walk>) }
    if !alone {
        ::dying::
        await CastRows(<the death>)
    }
    <the next monster>
}

task CastRows (first, tics) {
    loop {
        ::walk::
        loop in 12 { <the time of the row> ; <the next one, or return> }
        ::attack::
        loop in 12 { until <the walk again> ; ... }
    }
}
```

A death of more than 12 rows attacks too, as in C: it is the same task.
One difference is left, which only a patch could show: C looks for the
row of the player's shot in the walk and in the death too.

## The end of the episode 3 (`FI_Bunny`)

A sequence: 1130 tics of the scroll alone, 55 tics of "the end", five shots
of 5 tics, the last one. C keeps the last stage drawn in a static variable;
the sound of a shot is heard at the first drawing of its stage, as there.

## The faces (`st.atm`, `Face`)

| From | Event | To |
|---|---|---|
| a face of priority `p` | a tic where a face of more priority applies (`next_face(p)`) | that face, for its tics |
| a face | its tics are over, and none applies | the player looks around, 17 tics, priority 0 |

```
loop {
    val next = loop in now.tics {
        await :st.face
        val face = next_face(now.prio)
        until face, face
    }
    set now = next || look_around()
}
```
