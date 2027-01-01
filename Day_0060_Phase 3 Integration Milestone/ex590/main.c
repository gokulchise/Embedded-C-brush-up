#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { bool alarm; unsigned count; } Monitor;
static void sample(Monitor *m, uint16_t mv)
{
    bool qualifying = m->alarm ? mv <= 2800U : mv >= 3000U;
    if (!qualifying) { m->count = 0; return; }
    if (++m->count == (m->alarm ? 2U : 3U)) {
        m->alarm = !m->alarm;
        m->count = 0;
    }
}

int main(void)
{
    // Reference states: N0, N1, N2, A0, A1.
    const unsigned ref[5][3] = {
        {0,0,1}, {0,0,2}, {0,0,3}, {4,3,3}, {0,3,3}
    };
    const uint16_t v[] = {2800, 2900, 3000};
    for (unsigned h = 0; h < 6561U; ++h) {
        unsigned input = h, state = 0;
        Monitor m = {0};
        for (unsigned i = 0; i < 8U; ++i) {
            unsigned x = input % 3U; input /= 3U;
            sample(&m, v[x]); state = ref[state][x];
            assert(m.alarm == (state >= 3U));
            assert(m.count == (state >= 3U ? state - 3U : state));
        }
    }
    puts("6561 histories; 52488 qualified transitions verified.");
}
