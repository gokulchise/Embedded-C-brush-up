#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned h=0;h<6561;++h)
    {
        unsigned x=h; Qualifier q={0}; bool ref=false; Level a[8]; unsigned since=0;
        for(unsigned i=0;i<8;++i)
        {
            a[i]=(Level)(x%3);x/=3;
            unsigned need=ref?2U:3U; Level want=ref?LOW:HIGH;
            if(i+1U-since>=need)
            {bool yes=true;for(unsigned j=0;j<need;++j)if(a[i-j]!=want)yes=false;
             if(yes){ref=!ref;since=i+1;}}
            assert(sample(&q,a[i])==ref);
        }
    }
    puts("6561 qualification histories; 52488 state checks: PASS");
    return 0;
}
