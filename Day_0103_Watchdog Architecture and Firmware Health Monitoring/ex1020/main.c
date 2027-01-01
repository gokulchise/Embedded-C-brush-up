#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for (unsigned a=0; a<256; ++a)
        for (unsigned b=0; b<256; ++b)
        {
            Heartbeat h={(uint8_t)a, 5, true};
            unsigned d=(b+256U-a)%256U;
            bool ok=d>0 && d<128;
            assert(beat(&h,(uint8_t)b,9)==ok);
            assert(h.seq==(ok?b:a) && h.stamp==(ok?9U:5U));
        }
    Heartbeat h={0}; assert(beat(&h,200,0));
    puts("65536 sequence pairs; first heartbeat: PASS");
    return 0;
}
