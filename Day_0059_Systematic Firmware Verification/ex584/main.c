#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

static bool policy(unsigned x, unsigned mutant)
{
    switch (mutant) {
    case 1: return x > 100U;
    case 2: return x >= 99U;
    case 3: return x < 100U;
    default: return x >= 100U;
    }
}

int main(void)
{
    const unsigned x[] = {99, 100, 101};
    const bool expected[] = {false, true, true};
    unsigned killed = 0;
    for (unsigned i = 0; i < 3; ++i)
        assert(policy(x[i], 0) == expected[i]);
    for (unsigned m = 1; m <= 3; ++m) {
        for (unsigned i = 0; i < 3; ++i)
            if (policy(x[i], m) != expected[i]) {
                killed |= 1U << (m - 1U);
                break;
            }
    }
    assert(killed == 7U);
    puts("Original passed; 3/3 selected mutants killed.");
}
