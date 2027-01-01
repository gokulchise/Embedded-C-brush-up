#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct { bool active, fresh, range, clear, backend; } Inputs;
static unsigned blockers(Inputs x)
{
    unsigned r = 0;
    if (!x.active) r |= 1U;
    if (!x.fresh) r |= 2U;
    if (!x.range) r |= 4U;
    if (!x.clear) r |= 8U;
    if (!x.backend) r |= 16U;
    return r;
}
int main(void)
{
    unsigned killed = 0;
    for (unsigned v = 0; v < 32U; ++v) {
        Inputs x = {(v&1U)!=0U, (v&2U)!=0U, (v&4U)!=0U,
                    (v&8U)!=0U, (v&16U)!=0U};
        unsigned r = blockers(x);
        assert(r == (31U ^ v));
        assert((r == 0U) == (v == 31U));
        // Mutant ignores exactly one interlock.
        for (unsigned i = 0; i < 5U; ++i) {
            bool mutant = (r & ~(1U << i)) == 0U;
            if (mutant != (v == 31U)) killed |= 1U << i;
        }
    }
    assert(killed == 31U);
    puts("32 policy combinations; all five omission mutants killed.");
}
