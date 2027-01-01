#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t next(uint32_t *s)
{
    *s = (uint32_t)((uint64_t)*s * UINT32_C(1664525)
                  + UINT32_C(1013904223));
    return *s;
}

static uint16_t sub_sat(uint16_t a, uint16_t b)
{
    return a < b ? 0 : (uint16_t)(a - b);
}

int main(void)
{
    uint32_t s = 12345, replay = s;
    for (unsigned i = 0; i < 10000; ++i) {
        uint16_t a = (uint16_t)(next(&s) >> 16);
        uint16_t b = (uint16_t)(next(&s) >> 16);
        assert(a == (uint16_t)(next(&replay) >> 16));
        assert(b == (uint16_t)(next(&replay) >> 16));
        int32_t d = (int32_t)a - (int32_t)b;
        uint16_t ref = d < 0 ? 0 : (uint16_t)d;
        assert(sub_sat(a, b) == ref);
    }
    puts("10000 generated pairs replayed; all matched.");
}
