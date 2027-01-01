#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<6561;++h)
    {
        Residency r=
        {
            .stamp=UINT32_MAX-3U
        };
        uint64_t ref[3]=
        {
            0
        };
        unsigned x=h,prev=0;
        for(unsigned i=0;i<8;++i)
        {
            unsigned m=x%3;
            x/=3;
            ref[prev]+=i+1;
            assert(transition(&r,r.stamp+i+1,m));
            for(unsigned j=0;j<3;++j)assert(r.total[j]==ref[j]);
            prev=m;
        }
    }
    Residency r=
    {
        .total=
        {
            UINT64_MAX-1,0,0
        }
    };
    assert(transition(&r,2,1)&&r.total[0]==UINT64_MAX);
    puts("52488 residency steps; saturation: PASS");
    return 0;
}
