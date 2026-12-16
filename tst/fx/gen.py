# The inputs of the test of fx: pairs of integers of 32 bits, the edges
# first, then random ones (a fixed seed), one pair per line.
import random
E = [0, 1, -1, 2, -2, 65535, 65536, -65536, 65537, 0x3FFF, 0x4000, -0x4000,
     0x7FFFFFFF, -0x80000000, 0x7FFF0000, -0x7FFF0000, 0x40000000, 0xC000 * 65536 // 65536]
r = random.Random(1993)
pairs = [(a, b) for a in E for b in E]
for _ in range(20000):
    k = r.randrange(3)
    bits = (32, 24, 18)[k]
    pairs.append((r.randrange(-2**(bits-1), 2**(bits-1)), r.randrange(-2**(bits-1), 2**(bits-1))))
for a, b in pairs:
    print(a, b, r.randrange(0, 32))
