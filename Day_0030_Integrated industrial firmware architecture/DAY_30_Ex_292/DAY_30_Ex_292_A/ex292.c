/* Exercise 292: Portable telemetry frame with integrity check */
#include "node.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    uint8_t p[FRAME_SIZE];
    assert(encode(365,false,p,sizeof p));
    assert(frame_valid(p,sizeof p));
    for(size_t i=0;
    i<sizeof p;
    i++){p[i]^=1;
    assert(!frame_valid(p,sizeof p));
    p[i]^=1;
    }for(size_t i=0;
    i<sizeof p;
    i++)printf("%02X%s",(unsigned)p[i],i+1==sizeof p?"\n":" ");
    puts("Frame and single-bit corruption: PASS");
    
    return 0;
}
