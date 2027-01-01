#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    Dma d=
    {
        0
    };
    uint32_t t=0,old=0;
    for(unsigned i=0;i<1000;i++)
    {
        assert(start(&d,&t));
        assert(!complete(&d,old,0));
        cancel_quiesced(&d);
        assert(!complete(&d,t,0));
        old=t;
        assert(start(&d,&t));
        assert(complete(&d,t,(uint16_t)i));
        assert(d.value==i);
    }
    d.gen=UINT32_MAX;
    assert(!start(&d,&t));
    puts("1000 cancel/restart cycles; stale token and exhaustion: PASS");
}
