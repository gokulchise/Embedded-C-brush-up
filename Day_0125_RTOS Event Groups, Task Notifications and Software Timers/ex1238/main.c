#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned f=0;f<16;++f) for(unsigned a=1;a<16;++a) for(unsigned b=1;b<16;++b) for(unsigned mode=0;mode<8;++mode)
    {
        Waiter w[3]=
        {
            {
                a,(mode&1U)!=0,true
            },
            {
                b,(mode&2U)!=0,true
            },
            {
                3,(mode&4U)!=0,false
            }
        };
        unsigned flags=f,r=99, expected=0,remain=f;
        for(unsigned i=0;i<3;++i)
        {
            unsigned hits=0,total=0;
            for(unsigned j=0;j<4;++j)if(w[i].mask&(1U<<j))
            {
                ++total;
                if(f&(1U<<j))++hits;
            }
            if(hits&&(!w[i].all||hits==total))
            {
                expected|=1U<<i;
                if(w[i].clear)remain&=~w[i].mask;
            }
        }
        assert(wake(&flags,w,&r)&&r==expected&&flags==remain);
    }
    puts("28800 broadcast wait configurations: PASS");
    return 0;
}
