#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned i=0;i<=128;++i) for(unsigned n=0;n<=129;++n) for(unsigned a=0;a<2;++a) {
        Usage u={i,i}; bool ok=a?n<=128-i:n<=i; assert(adjust(&u,a!=0,n)==ok);
        unsigned live=ok?(a?i+n:i-n):i; assert(u.live==live && u.peak==(live>i?live:i));
    }
    puts("33540 usage adjustments: PASS");
    return 0;
}
