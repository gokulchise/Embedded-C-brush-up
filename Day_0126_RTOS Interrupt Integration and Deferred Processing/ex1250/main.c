#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned p=0;p<16;++p)for(unsigned e=0;e<16;++e)
    {
        unsigned v=p;
        int r=-1;
        for(int i=3;i>=0;--i)if((p&e)&(1U<<(unsigned)i))r=i;
        assert(dispatch(&v,e)==r);
        assert(v==(r<0?p:p&~(1U<<(unsigned)r)));
    }
    puts("256 interrupt mask cases: PASS");
    return 0;
}
