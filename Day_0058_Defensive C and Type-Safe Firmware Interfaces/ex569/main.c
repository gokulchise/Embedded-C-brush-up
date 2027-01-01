#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint32_t mv; } Voltage;
typedef struct { uint32_t ma; } Current;
typedef struct { uint32_t mw; } Power;

static bool power(Voltage v, Current i, Power *out)
{
    uint64_t uw = (uint64_t)v.mv * i.ma;
    uint64_t mw = uw / 1000U;
    if (mw > UINT32_MAX) return false;
    *out = (Power){ (uint32_t)mw };
    return true;
}

int main(void)
{
    Power p = {0};
    for (uint32_t v = 0; v < 256U; ++v) {
        for (uint32_t i = 0; i < 256U; ++i) {
            assert(power((Voltage){v}, (Current){i}, &p));
            assert(p.mw == v * i / 1000U);
        }
    }
    assert(power((Voltage){5000}, (Current){120}, &p));
    assert(p.mw == 600U);
    assert(!power((Voltage){UINT32_MAX},
                  (Current){UINT32_MAX}, &p));
    assert(p.mw == 600U);
    printf("65536 grid cases; example power=%u mW\n",
           (unsigned)p.mw);
    return 0;
}
