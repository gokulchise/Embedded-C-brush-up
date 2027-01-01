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
        uint16_t ref[4]=
        {
            0
        };
        unsigned n=0;
        for(unsigned j=0;j<12;++j)
        {
            if(h&(1U<<j))
            {
                assert(send(&q,(uint16_t)j)==(n<4));
                if(n<4)ref[n++]=(uint16_t)j;
            }
            else
            {
                uint16_t out=999;
                assert(receive(&q,&out)==(n>0));
                if(n)
                {
                    assert(out==ref[0]);
                    --n;
                    memmove(ref,ref+1,n*sizeof(*ref));
                }
                else assert(out==999);
            }
            assert(q.n==n);
        }
    }
    puts("49152 FIFO steps: PASS");
    return 0;
}
