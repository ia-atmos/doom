#!/usr/bin/env python3
# Converts a DeHackEd patch (.deh) into a patch of the table of the
# things as Atmos data (.atm), which the program applies over
# game/info.atm at its start (game/table.atm):
#
#     tools/convert-deh.py mod.deh > mod.atm
#     doom -patch mod.atm
#
# A patch is [rows=[.[:row]=[...]], kinds=[name=[...]]]: only the fields
# that the .deh changes, by the names of game/info.atm. The sections of
# the table are converted: Thing, Frame, Pointer. The others (Sound,
# Ammo, Weapon, Text, Misc, Cheat, ...) are listed on stderr, and left
# out.
#
# The numbers of a .deh are indices of the tables of C: a thing from 1,
# a frame, a sprite, a sound from 0. They are named by game/info.atm (the
# order of its rows, sprites and kinds) and by engine/src/doom/sounds.h.

import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if len(sys.argv) != 2:
    sys.exit("usage: tools/convert-deh.py <file.deh>")

# THE NAMES, in the order of C
info = open(os.path.join(ROOT, "game/info.atm")).read()
rows = re.findall(r'^\s*\[name=(:[\w.]+), .*?act=(:?\w+)', info, re.M)
row_names = [n for n, _ in rows]
row_acts = [a for _, a in rows]
sprites = re.findall(r':(\w+)', re.search(r'val SPRITES = \[(.*?)\]', info, re.S).group(1))
kinds = re.findall(r':(\w+)', re.search(r'val ORDER = \[(.*?)\]', info, re.S).group(1))
snd = open(os.path.join(ROOT, "engine/src/doom/sounds.h")).read()
snd = snd[snd.index("sfx_None"):]
sounds = re.findall(r'\bsfx_(\w+)', snd[:snd.index("NUMSFX")])
mobj = open(os.path.join(ROOT, "engine/src/doom/p_mobj.h")).read()
flags = []
for name, val in re.findall(r'\bMF_(\w+)\s*=\s*(0x[0-9a-fA-F]+|\d+)', mobj):
    v = int(val, 0)
    if v and v & (v - 1) == 0:
        flags.append((v, ":" + name.lower()))
flags += [(0x4000000, ":translation.1"), (0x8000000, ":translation.2")]

def row(i):    return row_names[i]
def sound(i):  return ":" + sounds[i] if i else "false"
def sprite(i): return ":" + sprites[i]
def bits(v):
    out = [t for b, t in flags if v & b]
    left = v & ~sum(b for b, _ in flags)
    if left:
        sys.stderr.write("convert-deh: bits 0x%x with no name, left out\n" % left)
    return "[" + ", ".join(out) + "]"

THING = {
    "ID #": ("doomednum", int), "Hit points": ("health", int),
    "Reaction time": ("reaction", int), "Pain chance": ("painchance", int),
    "Speed": ("speed", int), "Width": ("radius", int), "Height": ("height", int),
    "Mass": ("mass", int), "Missile damage": ("damage", int), "Bits": ("flags", bits),
}
THING_ROWS = {
    "Initial frame": "spawn", "First moving frame": "see", "Injury frame": "pain",
    "Close attack frame": "melee", "Far attack frame": "missile",
    "Death frame": "death", "Exploding frame": "xdeath", "Respawn frame": "raise",
}
THING_SOUNDS = {
    "Alert sound": "see", "Attack sound": "attack", "Pain sound": "pain",
    "Death sound": "death", "Action sound": "active",
}

pk = {}         # kind -> {field: value}
pr = {}         # row -> {field: value}
left = []

section = None
for line in open(sys.argv[1], encoding="latin-1"):
    line = line.rstrip("\r\n")
    if line.strip() == "" or line.startswith("#"):
        continue
    m = re.match(r'(\w+)\s+(\d+)(?:\s*\((.*)\))?\s*$', line)
    if m and "=" not in line:
        kind, num = m.group(1), int(m.group(2))
        if kind == "Thing":
            section = ("thing", kinds[num - 1])
        elif kind == "Frame":
            section = ("frame", row(num))
        elif kind == "Pointer":
            f = re.search(r'Frame\s+(\d+)', m.group(3) or "")
            section = ("pointer", row(int(f.group(1))))
        else:
            section = None
            left.append(line)
        continue
    if "=" not in line:
        section = None          # another section (Text, Sound, ...), or its text
        left.append(line)
        continue
    if section is None:
        continue                # the header, or a field of another section
    key, val = [x.strip() for x in line.split("=", 1)]
    what, name = section
    if what == "thing":
        d = pk.setdefault(name, {})
        if key in THING:
            f, conv = THING[key]
            d[f] = conv(int(val)) if conv is bits else int(val)
        elif key in THING_ROWS:
            d.setdefault("rows", {})[THING_ROWS[key]] = row(int(val))
        elif key in THING_SOUNDS:
            d.setdefault("sounds", {})[THING_SOUNDS[key]] = sound(int(val))
        else:
            left.append("Thing %s: %s" % (name, line))
    elif what == "frame":
        d = pr.setdefault(name, {})
        v = int(val)
        if key == "Sprite number":
            d["sprite"] = sprite(v)
        elif key == "Sprite subnumber":
            d["frame"] = v & 0x7fff
            d["bright"] = "true" if v & 0x8000 else "false"
        elif key == "Duration":
            d["tics"] = v
        elif key == "Next frame":
            d["next"] = row(v)
        elif key == "Unknown 1":
            d["misc1"] = v
        elif key == "Unknown 2":
            d["misc2"] = v
        else:
            left.append("Frame %s: %s" % (name, line))
    elif what == "pointer":
        if key.lower() == "codep frame":
            pr.setdefault(name, {})["act"] = row_acts[int(val)]
        else:
            left.append("Pointer %s: %s" % (name, line))

def fields(d):
    out = []
    for k, v in d.items():
        if isinstance(v, dict):
            v = "[" + fields(v) + "]"
        out.append("%s=%s" % (k, v))
    return ", ".join(out)

print("[")
print("    rows = [")
for name, d in pr.items():
    print("        .[%s] = [%s]," % (name, fields(d)))
print("    ],")
print("    kinds = [")
for name, d in pk.items():
    print("        %s = [%s]," % (name, fields(d)))
print("    ],")
print("]")

sys.stderr.write("convert-deh: %d rows, %d kinds\n" % (len(pr), len(pk)))
if left:
    sys.stderr.write("convert-deh: left out (not of the table, or unknown):\n")
    for l in left:
        sys.stderr.write("    %s\n" % l)
