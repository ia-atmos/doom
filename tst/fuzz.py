#!/usr/bin/env python3
# The specials at random: scripts that start doors, lifts, ceilings, floors
# and stairs on the lines of the maps of the shareware, at random, and use
# lines with any special; each played twice, whose traces must be the same.
#
#     tst/fuzz.py [<runs> [<seed>]]           the program against C
#     tst/fuzz.py reload [<runs> [<seed>]]    the program with a save and a
#                                             load every 37 frames, against
#                                             the program with none
#     tst/fuzz.py script <seed> <run>         prints a script (and its map)
#
# A run may end in an error of the game (too many lifts, a door with no back
# side): the same one in both. The type 4 of a door by a line (raiseIn5Mins)
# is left out: in C, its direction is whatever was in the memory.

import concurrent.futures, os, random, struct, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROG = os.environ.get('BIN', ROOT + '/out/doom-tst')
C    = ROOT + '/out/doom-c-tst'
WAD  = ROOT + '/wad/DOOM1.WAD'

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

# The map and the script of the run `k`.
def script(seed, k, reloads):
    r = random.Random(seed * 1000 + k)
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
    if reloads:
        out += [(f, 'reload') for f in range(60, frame + 100, 37)]
    out.append((frame + 100, 'quit'))
    return level, ''.join('%d %s\n' % x for x in sorted(out))

def play(binary, level, text):
    with tempfile.TemporaryDirectory() as d:
        open(d + '/script', 'w').write(text)
        open(d + '/extra.cfg', 'w').write('show_endoom 0\n')
        p = subprocess.run(
            [binary, '-iwad', WAD, '-nosound', '-config', d + '/default.cfg',
             '-extraconfig', d + '/extra.cfg', '-savedir', d + '/',
             '-warp', '1', str(level), '-tst-script', d + '/script', '-tst-trace', d + '/trace'],
            cwd=d, env=dict(os.environ, HOME=d), capture_output=True, timeout=300)
        return p.returncode, open(d + '/trace').read().split('\n')

def run(seed, k, reloads):
    level, text = script(seed, k, False)
    a = play(PROG if reloads else C, level, text)
    b = play(PROG, level, script(seed, k, True)[1] if reloads else text)
    if a == b:
        return None
    where = next((x for x, y in zip(*(t[1] for t in (a, b))) if x != y), 'the end')
    return 'FAIL  run %d of the seed %d, E1M%d: frame %s (%d, %d)' % (k, seed, level, where.split(' ')[0], a[0], b[0])

args = sys.argv[1:]
if args[:1] == ['script']:
    level, text = script(int(args[1]), int(args[2]), False)
    print('# -warp 1 %d' % level)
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
            print(r)
print('fuzz: %d of %d' % (runs - bad, runs))
sys.exit(bad != 0)
