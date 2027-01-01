#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned code=0;code<256;code++)
    {
        Queue q=
        {
            0
        } ;
        unsigned x=code;
        for(unsigned i=0;i<4;i++)
        {
            Frame f=
            {
                .id=(uint16_t)(x%4),.len=1,.data=
                {
                    (uint8_t)i
                }
            } ;
            x/=4;
            assert(post(&q,f));
        }
        Frame o;
        assert(!post(&q,(Frame){0} ));
        unsigned last=0,seq=0;
        for(unsigned i=0;i<4;i++)
        {
            assert(pop(&q,&o));
            if(i)
            {
                assert(o.id>=last);
                if(o.id==last)assert(o.data[0]>seq);
            }
            last=o.id;
            seq=o.data[0];
        }
        assert(!pop(&q,&o));
    }
    puts("256 priority queue permutations: PASS");
    return 0;
}
