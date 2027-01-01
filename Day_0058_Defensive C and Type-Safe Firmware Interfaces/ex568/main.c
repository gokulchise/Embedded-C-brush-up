#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { int32_t uv; } Microvolts;
typedef struct { int16_t mv; } Millivolts;

static bool convert(Microvolts x, Millivolts *out)
{
    int32_t q = x.uv / 1000;
    int32_t r = x.uv % 1000;
    if (r >= 500) ++q;
    if (r <= -500) --q;
    if (q < INT16_MIN || q > INT16_MAX) return false;
    *out = (Millivolts){ .mv = (int16_t)q };
    return true;
}

int main(void)
{
    for (int32_t x = -100000; x <= 100000; ++x) {
        Millivolts out = {0};
        int64_t w = x;
        int64_t ref = w < 0 ? -((-w + 500) / 1000)
                            : (w + 500) / 1000;
        assert(convert((Microvolts){x}, &out));
        assert(out.mv == ref);
    }
    Millivolts out = {42};
    assert(!convert((Microvolts){INT32_MIN}, &out));
    assert(!convert((Microvolts){INT32_MAX}, &out));
    assert(!convert((Microvolts){32767500}, &out));
    assert(out.mv == 42);
    assert(convert((Microvolts){-32768499}, &out));
    assert(out.mv == INT16_MIN);
    assert(!convert((Microvolts){-32768500}, &out));
    printf("200001 rounding cases; extremes checked\n");
    return 0;
}
