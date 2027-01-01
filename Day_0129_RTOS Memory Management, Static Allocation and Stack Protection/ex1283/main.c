#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    for(unsigned h=0;h<4096;++h)
    {
        Registry r=
        {
            0
        };
        unsigned mask=0,x=h;
        for(unsigned j=0;j<6;++j)
        {
            unsigned op=x%4;
            x/=4;
            unsigned id=op%2+1,b=1U<<id;
            bool ok=op<2?!(mask&b):(mask&b)!=0;
            assert((op<2?create(&r,id):remove_task(&r,id))==ok);
            if(ok)
            {
                if(op<2)mask|=b;
                else mask&=~b;
            }
            unsigned got=0;
            for(unsigned i=0;i<4;++i)if(r.ids[i])got|=1U<<r.ids[i];
            assert(got==mask);
        }
    }
    Registry r=
    {
        {
            1,2,3,4
        }
    };
    assert(!create(&r,5));
    assert(remove_task(&r,3)&&create(&r,5));
    puts("24576 registry steps; full capacity: PASS");
    return 0;
}
