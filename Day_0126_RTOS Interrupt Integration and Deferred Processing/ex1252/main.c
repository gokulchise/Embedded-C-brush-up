#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned initial=0;initial<2;++initial)for(unsigned h=0;h<256;++h)
    {
        Critical c=
        {
            .masked=initial!=0
        };
        unsigned depth=0;
        for(unsigned j=0;j<8;++j)
        {
            if(h&(1U<<j))
            {
                unsigned t=99;
                assert(enter(&c,&t)==(depth<4));
                if(depth<4)assert(t==++depth);
            }
            else
            {
                assert(!leave(&c,depth+1));
                assert(leave(&c,depth)==(depth>0));
                if(depth)--depth;
            }
            assert(c.depth==depth&&c.masked==(depth>0||initial!=0));
        }
    }
    puts("4096 nested mask steps: PASS");
    return 0;
}
