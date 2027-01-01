#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned n=0;
    for(unsigned c=1;c<=4;++c)for(unsigned b=0;b<3;++b)for(unsigned d=1;d<=16;++d)for(unsigned t=1;t<=8;++t)for(unsigned h=1;h<=t;++h)
    {
        unsigned v=99,ref=0;
        for(unsigned r=1;r<=d;++r)if(c+b+(r+t-1)/t*h<=r)
        {
            ref=r;
            break;
        }
        assert(response(c,b,d,h,t,&v)==(ref!=0));
        assert(v==(ref?ref:99U));
        ++n;
    }
    printf("%u response-time cases: PASS\n",n);
    return 0;
}
