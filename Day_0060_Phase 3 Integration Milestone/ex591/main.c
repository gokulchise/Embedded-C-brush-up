#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint32_t release, skipped; } Job;
static bool take(uint32_t *next, uint32_t period,
                 uint32_t now, Job *job)
{
    if (!next || !job || period == 0U || now < *next) return false;
    uint64_t due = ((uint64_t)now - *next) / period + 1U;
    uint64_t future = (uint64_t)*next + due * period;
    if (future > UINT32_MAX) return false;
    *job = (Job){(uint32_t)(future - period), (uint32_t)(due - 1U)};
    *next = (uint32_t)future;
    return true;
}

int main(void)
{
    for (uint32_t p = 1; p <= 32; ++p)
    for (uint32_t now = 0; now < 256; ++now) {
        uint32_t next = 10, ref = 10, due = 0;
        Job j = {999, 999};
        while (ref <= now) { ref += p; ++due; }
        assert(take(&next, p, now, &j) == (due != 0U));
        assert(next == ref);
        assert(j.release == (due ? ref - p : 999U));
        assert(j.skipped == (due ? due - 1U : 999U));
    }
    uint32_t next = UINT32_MAX; Job j = {7, 8};
    assert(!take(&next, 1, UINT32_MAX, &j));
    assert(next == UINT32_MAX && j.release == 7U && j.skipped == 8U);
    puts("8192 schedule cases and overflow boundary verified.");
}
