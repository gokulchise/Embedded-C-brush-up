#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(uint32_t a=0;a<8;++a)for(uint32_t b=0;b<8;++b)for(uint32_t w=0;w<16;++w)for(uint32_t l=0;l<4;++l)for(uint32_t e=0;e<4;++e)
    {
        int64_t gain=((int64_t)a-b)*1000*((int64_t)w-l);
        bool r=a>b&&w>l&&gain>(int64_t)e*1000;
        assert(worthwhile(a*1000,b*1000,w,l,e)==r);
    }
    puts("16384 break-even cases: PASS");
    return 0;
}
