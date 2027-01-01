#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint16_t low, high; uint32_t gen; bool mark; } Record;
static bool valid(Record r)
{
    return r.mark && r.low < r.high && r.high <= 5000U;
}
static int recover(const Record s[2])
{
    bool a = valid(s[0]), b = valid(s[1]);
    if (!a && !b) return -1;
    if (!a) return 1;
    if (!b) return 0;
    if (s[0].gen == s[1].gen) return -1; // Ambiguous.
    return s[0].gen > s[1].gen ? 0 : 1;
}
static bool update(Record s[2], uint16_t lo, uint16_t hi, unsigned cut)
{
    int i = recover(s);
    if (i < 0 || lo >= hi || hi > 5000U || cut > 2U ||
        s[i].gen == UINT32_MAX) return false;
    if (cut == 0U) return false;
    s[1-i] = (Record){lo, hi, s[i].gen + 1U, false};
    if (cut == 1U) return false;
    s[1-i].mark = true; // Abstract commit step.
    return true;
}
int main(void)
{
    for (unsigned slot = 0; slot < 2; ++slot)
    for (unsigned cut = 0; cut < 3; ++cut)
    for (uint32_t gen = 0; gen < 256; ++gen) {
        Record s[2] = {0}; s[slot] = (Record){10,50,gen,true};
        assert(update(s, 20, 80, cut) == (cut == 2U));
        int i = recover(s); assert(i >= 0);
        assert(s[i].low == (cut == 2U ? 20U : 10U));
        assert(s[i].gen == gen + (cut == 2U ? 1U : 0U));
    }
    Record s[2] = {{10,50,UINT32_MAX,true},{0}};
    assert(!update(s, 20, 80, 2) && recover(s) == 0);
    puts("1536 interruption/slot/generation cases verified.");
}
