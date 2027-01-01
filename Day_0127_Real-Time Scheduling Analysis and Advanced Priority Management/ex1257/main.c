#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned k=0;k<4096;++k)
    {
        uint16_t p[4];
        unsigned x=k,a[4],seen=0;
        for(unsigned i=0;i<4;++i)
        {
            p[i]=(uint16_t)(1+x%8);
            x/=8;
        }
        assert(rank(p,a));
        for(unsigned i=0;i<4;++i)
        {
            assert(a[i]<4&&!(seen&(1U<<a[i])));
            seen|=1U<<a[i];
            if(i)assert(p[a[i-1]]<p[a[i]]||(p[a[i-1]]==p[a[i]]&&a[i-1]<a[i]));
        }
    }
    puts("4096 priority assignments: PASS");
    return 0;
}
