#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    Buffers b=
    {
        0
    };
    for(unsigned j=0;j<1000;++j)
    {
        uint16_t v=99;
        assert(begin(&b)==0&&begin(&b)==1&&begin(&b)==-1);
        assert(!claim(&b,0,&v)&&v==99);
        assert(complete(&b,1,(uint16_t)j));
        assert(!complete(&b,1,0));
        assert(claim(&b,1,&v)&&v==j);
        assert(begin(&b)==-1);
        assert(release(&b,1));
        assert(!release(&b,1));
        assert(complete(&b,0,42));
        assert(claim(&b,0,&v)&&v==42);
        assert(release(&b,0));
    }
    puts("1000 ping-pong ownership cycles: PASS");
    return 0;
}
