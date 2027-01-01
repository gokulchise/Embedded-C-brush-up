#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<256;++h)for(unsigned m=0;m<16;++m)
    {
        unsigned p[4],v=h;
        for(unsigned i=0;i<4;++i)
        {
            p[i]=v%4;
            v/=4;
        }
        int r=-1;
        for(unsigned level=0;level<4&&r<0;++level)for(unsigned i=0;i<4;++i)if((m&(1U<<i))&&p[i]==level)
        {
            r=(int)i;
            break;
        }
        assert(waiter(m,p)==r);
    }
    puts("4096 priority waiter cases: PASS");
    return 0;
}
