#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned x=0;x<625;++x)
    {
        int w[4];
        unsigned y=x;
        for(unsigned i=0;i<4;++i)
        {
            w[i]=(int)(y%5)-1;
            y/=5;
        }
        for(unsigned z=0;z<256;++z)
        {
            unsigned p[4],a[4],r[4];
            for(unsigned i=0;i<4;++i)p[i]=r[i]=(z>>(2*i))&3U;
            for(unsigned i=0;i<4;++i)
            {
                int j=(int)i;
                for(unsigned k=0;k<4&&j>=0;++k)
                {
                    if(p[i]<r[(unsigned)j])r[(unsigned)j]=p[i];
                    j=w[(unsigned)j];
                }
            }
            assert(inherit(p,w,a));
            for(unsigned i=0;i<4;++i)assert(a[i]==r[i]);
        }
    }
    puts("160000 inheritance configurations: PASS");
    return 0;
}
