#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

static bool enable(unsigned x)
{
    bool a = (x & 4U) != 0U;
    bool b = (x & 2U) != 0U;
    bool c = (x & 1U) != 0U;
    return a && (b || c);
}

int main(void)
{
    const unsigned cases[] = {2, 6, 4, 5};
    unsigned found = 0;
    for (unsigned bit = 1; bit <= 4; bit <<= 1) {
        bool independent = false;
        for (unsigned i = 0; i < 4; ++i)
        for (unsigned j = i + 1; j < 4; ++j) {
            if ((cases[i] ^ cases[j]) == bit &&
                enable(cases[i]) != enable(cases[j])) {
                independent = true;
            }
        }
        assert(independent);
        found |= bit;
    }
    assert(found == 7U);
    printf("Independent conditions: mask 0x%X\n", found);
}
