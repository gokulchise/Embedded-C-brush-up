#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    unsigned checks = 0;
    for (uint32_t l = 1; l <= 32; ++l)
        for (uint32_t d = 0; d < 64; ++d)
        {
            uint32_t start = UINT32_MAX - 15U;
            assert(fresh(start + d, start, l) == (d < l));
            ++checks;
        }
    assert(!fresh(0, 0, 0));
    assert(!fresh(0, 0, UINT32_MAX));
    printf("%u heartbeat deadline checks: PASS\n", checks);
    return 0;
}
