// The expected outputs of the test of fx: the functions of the engine
// (m_fixed.c), and the operations on angle_t, on the pairs of gen.py.
#include <stdio.h>
#include <stdint.h>
#include "m_fixed.h"

int main (void) {
    long a, b, n;
    while (scanf("%ld %ld %ld", &a, &b, &n) == 3) {
        int32_t x = (int32_t) a, y = (int32_t) b;
        printf("%d %d %d %d\n",
               y == 0 ? 0 : FixedMul(x, y),
               y == 0 ? 0 : FixedDiv(x, y),
               (uint32_t) x < (uint32_t) y,
               (int32_t) ((uint32_t) x >> n));
    }
    return 0;
}
