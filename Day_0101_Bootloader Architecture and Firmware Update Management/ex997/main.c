#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for (uint32_t b=0;b<16;++b)
        for (uint32_t s=0;s<16;++s)
            for (uint32_t a=0;a<16;++a)
                for (uint32_t n=0;n<16;++n)
                    assert(fits(b,s,a,n)==(s && n && a>=b && a+n<=b+s));
    assert(fits(UINT32_MAX-7U,8,UINT32_MAX,1));
    assert(!fits(UINT32_MAX-7U,9,UINT32_MAX,1));
    puts("65536 extent combinations and address boundaries: PASS");
    return 0;
}
