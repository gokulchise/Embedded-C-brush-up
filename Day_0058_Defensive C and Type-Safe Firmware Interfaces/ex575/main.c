#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint32_t mv; } Voltage;
typedef struct { uint32_t ma; } Current;
typedef struct { uint32_t mw; } Power;
typedef struct { Voltage v; Current i; Power p; } Config;

static bool update(Config *active, Config candidate)
{
    if (!candidate.v.mv || !candidate.i.ma || !candidate.p.mw)
        return false;
    uint64_t product = (uint64_t)candidate.v.mv * candidate.i.ma;
    uint64_t budget = (uint64_t)candidate.p.mw * 1000U;
    if (product > budget) return false;
    *active = candidate;
    return true;
}

int main(void)
{
    for (uint32_t v = 0; v <= 20U; ++v)
        for (uint32_t i = 0; i <= 20U; ++i)
            for (uint32_t p = 0; p <= 20U; ++p) {
                Config active = {{1},{1},{1}};
                Config c = {{v*100U},{i*10U},{p}};
                bool valid = v && i && p && v*i <= p;
                assert(update(&active,c) == valid);
                assert(active.v.mv == (valid ? v*100U : 1U));
                assert(active.i.ma == (valid ? i*10U : 1U));
                assert(active.p.mw == (valid ? p : 1U));
            }
    Config active = {{1},{1},{1}};
    assert(!update(&active,(Config){{5001},{100},{500}}));
    assert(active.v.mv == 1U);
    puts("9261 configuration cases; fractional excess rejected");
    return 0;
}
