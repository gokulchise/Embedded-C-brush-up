#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned a=0;a<16;++a) for(unsigned b=0;b<32;++b) for(unsigned s=0;s<2;++s)
    {
        unsigned f=a, ref=a;
        if(b<16) for(unsigned i=0;i<4;++i) if(b&(1U<<i))
        {
            if(s) ref|=1U<<i;
            else ref&=~(1U<<i);
        }
        assert(update(&f,b,s!=0)==(b<16));
        assert(f==ref);
    }
    puts("1024 event update cases: PASS");
    return 0;
}
