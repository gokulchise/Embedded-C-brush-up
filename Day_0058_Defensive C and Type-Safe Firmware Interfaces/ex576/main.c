#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint32_t mv; } Voltage;
typedef struct { uint32_t ma; } Current;
typedef struct { uint32_t mw; } Power;
typedef struct {
    Voltage voltage;
    Current current;
    Power power;
    bool over;
} Snapshot;

static bool measure(int32_t uv, int32_t ua, Power limit,
                    Snapshot *out)
{
    if (uv < 0 || uv > 5000000 || ua < 0 || ua > 2000000)
        return false;
    /* Maximum product is 10^13 picowatts. */
    uint64_t pw = (uint64_t)(uint32_t)uv * (uint32_t)ua;
    uint64_t budget = (uint64_t)limit.mw * UINT64_C(1000000000);
    Snapshot candidate = {
        .voltage = {(uint32_t)uv / 1000U},
        .current = {(uint32_t)ua / 1000U},
        .power = {(uint32_t)(pw / UINT64_C(1000000000))},
        .over = pw > budget
    };
    *out = candidate;
    return true;
}

int main(void)
{
    Snapshot s = {0};
    unsigned cases = 0;
    /* Whole-volt and 100 mA increments give exact reference mW. */
    for (int32_t v = 0; v <= 5; ++v)
        for (int32_t i = 0; i <= 20; ++i)
            for (uint32_t p = 0; p <= 10000U; p += 100U) {
                uint32_t ref = (uint32_t)(v * i * 100);
                assert(measure(v*1000000, i*100000, (Power){p}, &s));
                assert(s.voltage.mv == (uint32_t)v*1000U);
                assert(s.current.ma == (uint32_t)i*100U);
                assert(s.power.mw == ref && s.over == (ref > p));
                ++cases;
            }
    /* A fractional excess remains visible in the policy flag. */
    assert(measure(5000000,1000001,(Power){5000},&s));
    assert(s.power.mw == 5000U && s.over);
    assert(!measure(5000000,-1,(Power){5000},&s));
    assert(!measure(5000001,0,(Power){5000},&s));
    assert(s.voltage.mv == 5000U && s.current.ma == 1000U);
    assert(s.power.mw == 5000U && s.over);
    printf("%u policy grid cases; fractional alarm preserved\n", cases);
    return 0;
}
