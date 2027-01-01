#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<256;++h)for(unsigned m=0;m<16;++m)for(unsigned b=0;b<4;++b)
    {
        unsigned p[4],v=h,r=b,o=99;
        for(unsigned i=0;i<4;++i)
        {
            p[i]=v%4;
            v/=4;
        }
        for(unsigned l=0;l<b;++l)for(unsigned i=0;i<4;++i)if((m&(1U<<i))&&p[i]==l&&l<r)r=l;
        assert(effective(b,m,p,&o)&&o==r);
    }
    puts("16384 inheritance cases: PASS");
    return 0;
}
