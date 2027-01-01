#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for (uint32_t k = 0; k < 256; ++k)
        for (uint32_t d = 0; d < 16; ++d)
        {
            uint32_t start = UINT32_MAX - k;
            assert(window(start+d, start) == (d<3 ? EARLY : d<8 ? ALLOWED : LATE));
        }
    puts("4096 window decisions including rollover: PASS");
    return 0;
}
