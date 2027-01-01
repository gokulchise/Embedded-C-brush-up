#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<625;++h)for(unsigned c=0;c<4;++c)
    {
        unsigned a[4],v=h,cur=c;
        for(unsigned i=0;i<4;++i)
        {
            a[i]=v%5;
            v/=5;
        }
        int ref=-1;
        for(unsigned j=4;j>0;--j)
        {
            unsigned i=(c+j-1)%4;
            if(a[i])ref=(int)i;
        }
        assert(select_queue(a,&cur)==ref);
        assert(cur==(ref<0?c:((unsigned)ref+1)%4));
    }
    puts("2500 queue-set configurations: PASS");
    return 0;
}
