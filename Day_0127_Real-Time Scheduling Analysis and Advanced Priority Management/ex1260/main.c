#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned x=0;x<256;++x)
    {
        unsigned p[4];
        for(unsigned i=0;i<4;++i)p[i]=(x>>(2*i))&3U;
        for(unsigned m=1;m<16;++m)
        {
            unsigned v=99,r=0;
            while(r<4)
            {
                bool hit=false;
                for(unsigned i=0;i<4;++i)if((m&(1U<<i))&&p[i]==r)hit=true;
                if(hit)break;
                ++r;
            }
            assert(ceiling(p,m,&v)&&v==r);
        }
    }
    puts("3840 ceiling cases: PASS");
    return 0;
}
