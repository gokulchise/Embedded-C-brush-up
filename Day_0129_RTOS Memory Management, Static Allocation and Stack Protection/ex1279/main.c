#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    unsigned n=0;
    for(unsigned side=0;side<2;++side)for(unsigned i=0;i<4;++i)for(unsigned v=0;v<256;++v)
    {
        Stack s;
        init(&s);
        uint8_t *p=side?s.high:s.low;
        p[i]=(uint8_t)v;
        assert(intact(&s)==(v==(side?0x5AU:0xA5U)));
        ++n;
    }
    printf("%u canary mutations: PASS\n",n);
    return 0;
}
