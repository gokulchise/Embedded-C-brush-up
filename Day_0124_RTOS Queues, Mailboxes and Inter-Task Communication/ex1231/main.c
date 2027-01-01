#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<4096;++h)
    {
        Queue q=
        {
            0
        };
        uint16_t a[4]=
        {
            0
        };
        unsigned n=0,lost=0;
        for(unsigned j=0;j<12;++j)
        {
            if(h&(1U<<j))
            {
                push(&q,(uint16_t)j);
                if(n==4)
                {
                    memmove(a,a+1,3*sizeof(*a));
                    --n;
                    ++lost;
                }
                a[n++]=(uint16_t)j;
            }
            else
            {
                uint16_t out=99;
                assert(pop(&q,&out)==(n>0));
                if(n)
                {
                    assert(out==a[0]);
                    --n;
                    memmove(a,a+1,n*sizeof(*a));
                }
                else assert(out==99);
            }
            assert(q.n==n&&q.lost==lost);
        }
    }
    puts("49152 overwrite queue steps: PASS");
    return 0;
}
