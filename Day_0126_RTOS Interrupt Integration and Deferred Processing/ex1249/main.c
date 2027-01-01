#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<4096;++h)
    {
        Ring r;
        init(&r);
        uint8_t ref[7];
        unsigned n=0;
        for(unsigned j=0;j<12;++j)
        {
            if(h&(1U<<j))
            {
                assert(push(&r,(uint8_t)j)==(n<7));
                if(n<7)ref[n++]=(uint8_t)j;
            }
            else
            {
                uint8_t out=99;
                assert(pop(&r,&out)==(n>0));
                if(n)
                {
                    assert(out==ref[0]);
                    --n;
                    memmove(ref,ref+1,n);
                }
                else assert(out==99);
            }
        }
    }
    puts("49152 SPSC ring steps: PASS");
    return 0;
}
