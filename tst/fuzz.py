#!/usr/bin/env python3
# Random scripts, each played twice, whose traces must be the same. Two
# kinds:
#
#     specials    doors, lifts, ceilings, floors and stairs started on the
#                 lines of the maps of the shareware, and lines used with any
#                 special
#     play        a player that walks, turns, uses, changes weapons and
#                 fires, among monsters and items of any kind that appear
#                 before it, are hurt and wake; in the maps of the shareware
#                 and of Freedoom, in any skill, with -fast and -respawn
#
#     tst/fuzz.py <kind> [<runs> [<seed>]]          the program against C
#     tst/fuzz.py <kind> reload [<runs> [<seed>]]   the program with a save
#                                                   and a load every 37 frames,
#                                                   against it with none
#     tst/fuzz.py <kind> script <seed> <run>        prints a script (and its
#                                                   arguments)
#
# KEEP=<dir> keeps the script and the two traces of each run that fails. A run
# may end in an error of the game (too many lifts, a door with no back side):
# the same one in both. The type 4 of a door by a line (raiseIn5Mins) is left
# out: in C, its direction is whatever was in the memory.

import concurrent.futures, os, random, struct, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROG = os.environ.get('BIN', ROOT + '/out/doom-tst')
C    = ROOT + '/out/doom-c-tst'
WAD  = ROOT + '/wad/DOOM1.WAD'
FREE = ROOT + '/wad/freedoom2.wad'

USE = [1, 7, 9, 14, 15, 18, 20, 21, 23, 26, 27, 28, 29, 31, 32, 33, 34, 41,
       42, 43, 45, 49, 50, 55, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
       99, 101, 102, 103, 111, 112, 113, 114, 115, 116, 117, 118, 122, 123,
       127, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140]

# The lines of the map: the ones with a tag, and the ones of two sides.
def lines(level):
    wad = open(WAD, 'rb').read()
    n, at = struct.unpack('<ii', wad[4:12])
    lumps = [struct.unpack('<ii8s', wad[at+16*i:at+16*i+16]) for i in range(n)]
    i = [l[2].rstrip(b'\0') for l in lumps].index(b'E1M%d' % level)
    pos, size, _ = lumps[i+2]
    all_ = [struct.unpack('<HHHHHhh', wad[pos+14*k:pos+14*k+14]) for k in range(size // 14)]
    return ([k for k, l in enumerate(all_) if l[4] != 0],
            [k for k, l in enumerate(all_) if l[6] != -1])

# The arguments and the script of the run `k`.
def specials(r):
    level = r.randint(1, 8)
    tagged, two = lines(level)
    out, frame = [], 45
    for _ in range(40):
        frame += r.choice([1, 1, 3, 10, 20])
        line = r.choice(tagged)
        what = r.randint(0, 9)
        if what < 4:
            out.append((frame, 'use %d %d' % (r.choice(two) if r.random() < .5 else line, r.choice(USE))))
        elif what == 4:
            out.append((frame, 'call ceiling %d %d' % (line, r.randint(0, 5))))
        elif what == 5:
            out.append((frame, 'call plat %d %d' % (line, r.randint(0, 4))))
        elif what == 6:
            out.append((frame, 'call door %d %d' % (line, r.choice([0, 1, 2, 3, 5, 6, 7]))))
        elif what == 7:
            out.append((frame, 'call floor %d %d' % (line, r.choice([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12]))))
        elif what == 8:
            out.append((frame, 'call stairs %d %d' % (line, r.randint(0, 1))))
        else:
            out.append((frame, 'call %s %d' % (r.choice(['ceilstop', 'platstop']), line)))
        if r.random() < .1:
            out.append((frame, 'wake %d' % r.choice([1, 2, 11])))
    return ['-iwad', WAD, '-warp', '1', str(level)], sorted(out), frame + 100

# The kinds of things (mobjtype_t): the monsters that the shareware has, the
# others, the barrel, the items.
DOOM1   = [1, 2, 11, 12, 13, 15]
DOOM2   = [3, 5, 8, 10, 14, 17, 18, 19, 20, 21, 22, 23, 24]
BARREL  = 30
ITEMS   = list(range(43, 84))
ITEMS1  = [43, 44, 45, 46, 53, 54, 63, 64, 65, 68, 71, 73, 77]
HELD    = ['up', 'up', 'up', 'down', 'left', 'right', 'ctrl', 'ctrl', 'shift', 'alt']

def play_(r):
    free = os.path.exists(FREE) and r.random() < .75
    if free:
        args = ['-iwad', FREE, '-warp', str(r.randint(1, 32))]
    else:
        args = ['-iwad', WAD, '-warp', '1', str(r.randint(1, 9))]
    args += ['-skill', str(r.choice([1, 2, 3, 4, 4, 5]))]
    for a in ('-fast', '-respawn', '-nomonsters'):
        if r.random() < .15:
            args.append(a)
    out, frame, near, down = [], 50, [], {}
    for cheat in (['idkfa'] if r.random() < .8 else []) + (['iddqd'] if r.random() < .5 else []):
        for c in cheat:
            out.append((frame, 'press ' + c))
            frame += 1
    for _ in range(r.randint(60, 120)):
        frame += r.choice([1, 3, 5, 10, 15])
        what = r.random()
        if what < .45:
            key = r.choice(HELD)
            out.append((frame, ('up ' if down.get(key) else 'down ') + key))
            down[key] = not down.get(key)
        elif what < .53:
            out.append((frame, 'press space'))
        elif what < .65:
            out.append((frame, 'press %d' % r.randint(1, 7)))
        elif what < .8 and len(near) < 25:
            near.append(r.choice(DOOM1 + (DOOM2 if free else [])))
            out.append((frame, 'spawn %d %d' % (near[-1], r.randint(60, 500))))
        elif what < .85:
            out.append((frame, 'spawn %d %d' % (r.choice([BARREL] + (ITEMS if free else ITEMS1)), r.randint(0, 200))))
        elif near and what < .93:
            out.append((frame, 'wake %d' % r.choice(near)))
        elif near:
            out.append((frame, 'hurt %d %d' % (r.choice(near), r.choice([1, 10, 40, 200, 10000]))))
    return args, out, frame + 60

KINDS = {'specials': specials, 'play': play_}

def script(seed, k, reloads):
    args, out, end = KINDS[KIND](random.Random(seed * 1000 + k))
    if reloads:
        out += [(f, 'reload') for f in range(60, end, 37)]
    out.append((end, 'quit'))
    return args, ''.join('%d %s\n' % x for x in sorted(out, key=lambda x: x[0]))

def play(binary, args, text):
    with tempfile.TemporaryDirectory() as d:
        open(d + '/script', 'w').write(text)
        open(d + '/extra.cfg', 'w').write('show_endoom 0\n')
        p = subprocess.run(
            [binary] + args + ['-nosound', '-config', d + '/default.cfg',
             '-extraconfig', d + '/extra.cfg', '-savedir', d + '/',
             '-tst-script', d + '/script', '-tst-trace', d + '/trace'],
            cwd=d, env=dict(os.environ, HOME=d), capture_output=True, timeout=300)
        return p.returncode, open(d + '/trace').read().split('\n')

def run(seed, k, reloads):
    args, text = script(seed, k, False)
    other = script(seed, k, True)[1] if reloads else text
    a = play(PROG if reloads else C, args, text)
    b = play(PROG, args, other)
    if a == b:
        return None
    if 'KEEP' in os.environ:
        name = '%s/%s-%d-%d' % (os.environ['KEEP'], KIND, seed, k)
        for end, what in (('.script', other), ('.a', '\n'.join(a[1])), ('.b', '\n'.join(b[1]))):
            open(name + end, 'w').write(what)
    where = next((x for x, y in zip(a[1], b[1]) if x != y), 'the end')
    return 'FAIL  %s, seed %d, run %d (%s): frame %s (%d, %d)' % (
        KIND, seed, k, ' '.join(os.path.basename(x) for x in args), where.split(' ')[0], a[0], b[0])

args = sys.argv[1:]
if args[:1] == [] or args[0] not in KINDS:
    sys.exit('fuzz.py: the kind is one of: ' + ', '.join(KINDS))
KIND = args.pop(0)
if args[:1] == ['script']:
    extra, text = script(int(args[1]), int(args[2]), False)
    print('# ' + ' '.join(os.path.basename(x) for x in extra))
    print(text, end='')
    sys.exit(0)
reloads = args[:1] == ['reload']
if reloads:
    args = args[1:]
runs = int(args[0]) if args else 100
seed = int(args[1]) if len(args) > 1 else 0
bad = 0
with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
    for r in pool.map(lambda k: run(seed, k, reloads), range(runs)):
        if r:
            bad += 1
            print(r, flush=True)
print('fuzz: %d of %d' % (runs - bad, runs))
sys.exit(bad != 0)
