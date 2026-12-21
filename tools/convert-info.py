#!/usr/bin/env python3
# Converts the table of the engine (engine/src/doom/info.c: the sprites,
# the rows, the kinds of things) into Atmos data, game/info.atm. Run
# once (I4.1, 2026-12-21): from then on game/info.atm is the source,
# edited by hand.
#
#     tools/convert-info.py > game/info.atm
#
# The names become tags:
#
#   - a row S_<FAMILY>_<PHASE><N> is :family.phase.n (S_POSS_RUN1 is
#     :poss.run.1); a phase with no number is its first row (S_POSS_STND
#     is :poss.stnd.1, as S_POSS_STND2 is :poss.stnd.2);
#   - a row with no `_` (S_PUNCHUP, S_BAR1, S_PLAY) is split after a
#     family that another row names: :punch.up, :bar.1, :play.0 (the
#     row with no phase and no number is 0);
#   - a sprite SPR_POSS is :poss, a sound sfx_posit1 :posit1, a flag
#     MF_COUNTKILL :countkill, an action A_FaceTarget :face_target, a
#     kind MT_POSSESSED the field `possessed`.
#
# The names that do not follow the first form go to stderr, to be
# reviewed. The rows keep the order of C: the index of a row is the one
# of the renderer and of the saved games.

import re, sys

SRC = sys.argv[1] if len(sys.argv) > 1 else "engine/src/doom/info.c"
text = open(SRC).read()

def snake(name):
    name = name.replace("BFGsound", "BFGSound")      # A_BFGsound: bfg_sound
    s = re.sub(r'([a-z0-9])([A-Z])', r'\1_\2', name)
    s = re.sub(r'([A-Z]+)([A-Z][a-z])', r'\1_\2', s)
    return s.lower()

# THE ROWS
rows = []
for m in re.finditer(r'\{(SPR_\w+),(\d+),(-?\d+),\{(\w+)\},(S_\w+),(-?\d+),(-?\d+)\},?\s*//\s*(S_\w+)', text):
    spr, frame, tics, act, nxt, m1, m2, name = m.groups()
    rows.append(dict(spr=spr, frame=int(frame), tics=int(tics), act=act, next=nxt,
                     m1=int(m1), m2=int(m2), name=name))

# the names with no `_`: a base and a number (S_PUNCH1 is PUNCH, 1)
bases = set()
for r in rows:
    n = r["name"][2:]
    if "_" not in n:
        bases.add(re.match(r"(.*?)(\d*)$", n).group(1))
# the weapons: a base with its DOWN and UP rows
weapons = {b for b in bases if b + "DOWN" in bases and b + "UP" in bases}

sprite_of = {r["name"]: r["spr"][4:] for r in rows}
odd = []
tags = {}
def tag_of(cname):
    if cname == "S_NULL":
        return ":null"
    n = cname[2:]
    if "_" in n:
        fam, rest = n.split("_", 1)
        m = re.match(r'([A-Z_]*?)(\d*)$', rest)
        phase, num = m.group(1).lower(), m.group(2)
        if phase == "":
            odd.append(cname)
            return ":%s.%s" % (fam.lower(), num)
        if num == "":
            num = "1"
        return ":%s.%s.%s" % (fam.lower(), phase, num)
    odd.append(cname)
    m = re.match(r"(.*?)(\d*)$", n)
    base, num = m.group(1), m.group(2)
    # a weapon: ready (its base, and SAWB), down, up, flash, its attack
    for w in sorted(weapons, key=len, reverse=True):
        if base.startswith(w):
            rest = base[len(w):]
            phase = {"": "ready" if num == "" else "atk", "B": "ready", "DOWN": "down",
                     "UP": "up", "FLASH": "flash"}.get(rest)
            if phase is not None:
                if base == w + "B":
                    num = "2"
                return ":%s.%s.%s" % (w.lower(), phase, num or "1")
    # an explosion: the rows of a missile with an X (TBALLX1)
    if base.endswith("X") and base[:-1] in bases:
        return ":%s.x.%s" % (base[:-1].lower(), num or "1")
    # a sequence: its family is its sprite if it starts with it (S_ARM1,
    # S_ARM1A: ARM1), else its name with no number (S_MEAT2: MEAT); its
    # rows are numbered from 1 in their order (S_TFOG, S_TFOG01, ...)
    fam = family_of(cname)
    return ":%s.%d" % (fam.lower(), seq[fam].index(cname) + 1)

def family_of(cname):
    n = cname[2:]
    if cname in OWN:
        return n
    spr = sprite_of[cname]
    strip = lambda x: re.match(r"(.*?)(\d*)$", x).group(1)
    if n.startswith(spr) or strip(n) == strip(spr):
        return spr
    return strip(n)

# the rows whose number is part of the name of a thing of their own: the
# hanging bodies (S_MEAT2 to S_MEAT5), the super shotgun (S_SHOT2)
OWN = {"S_MEAT2", "S_MEAT3", "S_MEAT4", "S_MEAT5", "S_SHOT2"}

seq = {}
for r in rows:
    n = r["name"][2:]
    if "_" not in n and n != "NULL":
        seq.setdefault(family_of(r["name"]), []).append(r["name"])
for r in rows:
    t = tag_of(r["name"])
    if t in tags.values():
        sys.exit("convert-info: two rows are %s" % t)
    tags[r["name"]] = t
tags["S_NULL"] = ":null"

# the limits of the tags: 255 under each name, 31 under each of those
kids = {}
for t in tags.values():
    parts = t[1:].split(".")
    for i in range(1, len(parts)):
        kids.setdefault(".".join(parts[:i]), set()).add(parts[i])
for k, v in kids.items():
    lim = 255 if "." not in k else 31
    if len(v) > lim:
        sys.exit("convert-info: %d tags under :%s" % (len(v), k))

def spr_tag(s):  return ":" + s[4:].lower()
def act_tag(a):  return "false" if a == "NULL" else ":" + snake(a[2:])

# THE KINDS
kinds = []
body = text[text.index("mobjinfo_t mobjinfo[NUMMOBJTYPES]"):]
for m in re.finditer(r'\{\s*//\s*(MT_\w+)\n(.*?)\n\s*\}', body, re.S):
    kname, fields = m.groups()
    vals = {}
    for line in fields.split("\n"):
        f = re.match(r'\s*(.*?),?\s*//\s*(\w+)\s*$', line)
        if f:
            vals[f.group(2)] = f.group(1).strip().rstrip(",")
    kinds.append((kname, vals))

def sound(v):
    return None if v in ("sfx_None", "0") else ":" + v[4:]

def flags(v):
    if v == "0":
        return "[]"
    return "[" + ", ".join(":" + f.strip()[3:].lower() for f in v.split("|")) + "]"

def num(v):
    return v.replace(" ", "")

out = []
w = out.append
w(""";; THE TABLE OF THE THINGS
;;
;; The sprites, the rows of the things and of the weapons, and the kinds
;; of things, as data: made once from info.c by tools/convert-info.py
;; (2026-12-21), and edited by hand from then on.
;;
;; A row is named by a tag :family.phase.n (:poss.run.1), and gives its
;; sprite, its frame (bright: lit at full), its tics (-1: for ever), the
;; next row, and its action, for the things that the rows still drive;
;; the behaviors that are tasks (the monsters, the weapons) take only the
;; frames and the tics. ROWS keeps the order of C: the index of a row is
;; the one of the renderer and of the saved games.

val FRACUNIT = 65536
""")
w(";; THE SPRITES, in the order of C")
sprs = re.search(r'sprnames\[\] = \{(.*?)\};', text, re.S).group(1)
names = re.findall(r'"(\w+)"', sprs)
for i in range(0, len(names), 10):
    pass
w("val SPRITES = [")
line = "   "
for n in names:
    item = " :%s," % n.lower()
    if len(line) + len(item) > 76:
        w(line)
        line = "   "
    line += item
w(line)
w("]")
w("")
w(";; THE ROWS, in the order of C")
w("val ROWS = [")
for r in rows:
    frame = r["frame"] & 0x7fff
    bright = ", bright=true" if r["frame"] & 0x8000 else ""
    misc = ""
    if r["m1"] or r["m2"]:
        misc = ", misc=[%d, %d]" % (r["m1"], r["m2"])
    w("    [name=%s, sprite=%s, frame=%d%s, tics=%d, next=%s, act=%s%s]," % (
        tags[r["name"]], spr_tag(r["spr"]), frame, bright, r["tics"],
        tags[r["next"]], act_tag(r["act"]), misc))
w("]")
w("")
w(";; THE KINDS OF THINGS, in the order of C (`order`): their number on")
w(";; the map (`doomednum`, -1 for none), their measures, their flags, the")
w(";; first rows of their phases, their sounds.")
w("val KINDS = [")
order = []
ROWF = [("spawnstate", "spawn"), ("seestate", "see"), ("painstate", "pain"),
        ("meleestate", "melee"), ("missilestate", "missile"), ("deathstate", "death"),
        ("xdeathstate", "xdeath"), ("raisestate", "raise")]
SNDF = [("seesound", "see"), ("attacksound", "attack"), ("painsound", "pain"),
        ("deathsound", "death"), ("activesound", "active")]
for kname, v in kinds:
    key = kname[3:].lower()
    order.append(key)
    w("    %s = [" % key)
    w("        doomednum=%s, health=%s, speed=%s, mass=%s, damage=%s," % (
        num(v["doomednum"]), num(v["spawnhealth"]), num(v["speed"]), num(v["mass"]), num(v["damage"])))
    w("        radius=%s, height=%s, reaction=%s, painchance=%s," % (
        num(v["radius"]), num(v["height"]), num(v["reactiontime"]), num(v["painchance"])))
    w("        flags=%s," % flags(v["flags"]))
    rs = ["%s=%s" % (k, tags[v[f]]) for f, k in ROWF if v[f] not in ("S_NULL", "0")]
    w("        rows=[%s]," % ", ".join(rs))
    ss = ["%s=%s" % (k, sound(v[f])) for f, k in SNDF if sound(v[f])]
    w("        sounds=[%s]," % ", ".join(ss))
    w("    ],")
w("]")
w("")
w(";; The kinds in the order of C: the index of a kind is the one of C.")
w("val ORDER = [")
line = "   "
for k in order:
    item = " :%s," % k
    if len(line) + len(item) > 76:
        w(line)
        line = "   "
    line += item
w(line)
w("]")
w("")
w("[sprites=SPRITES, rows=ROWS, kinds=KINDS, order=ORDER]")
print("\n".join(out))

sys.stderr.write("convert-info: %d rows, %d kinds, %d sprites\n" % (len(rows), len(kinds), len(names)))
sys.stderr.write("convert-info: the names out of the form S_FAMILY_PHASE<n> (%d):\n" % len(odd))
for n in odd:
    sys.stderr.write("    %-20s %s\n" % (n, tags[n]))
