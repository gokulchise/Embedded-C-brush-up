#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<256;++h)
    {
        Queue q=
        {
            0
        };
        unsigned p[4],v=h;
        for(unsigned i=0;i<4;++i)
        {
            p[i]=v%4;
            v/=4;
            assert(push(&q,(Message){p[i],(uint16_t)i}));
        }
        assert(!push(&q,(Message){0,9}));
        for(unsigned level=0;level<4;++level)for(unsigned i=0;i<4;++i)if(p[i]==level)
        {
            Message m;
            assert(pop(&q,&m)&&m.priority==level&&m.value==i);
        }
        Message m=
        {
            0,99
        };
        assert(!pop(&q,&m)&&m.value==99);
    }
    puts("1024 stable priority removals: PASS");
    return 0;
}
