#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for (unsigned r = 0; r < 16; ++r)
        for (unsigned v = 0; v < 16; ++v)
        {
            Health h = {r, 0};
            for (unsigned i = 0; i < 4; ++i)
                if (v & (1U << i)) assert(vote(&h, i) == !!(r & (1U << i)));
            unsigned old = h.votes;
            bool ok = r && (r & v) == r;
            assert(consume(&h) == ok);
            assert(h.votes == (ok ? 0U : old));
        }
    puts("256 required/vote mask pairs: PASS");
    return 0;
}
