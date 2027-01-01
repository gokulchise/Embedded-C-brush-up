#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned m=0;m<32;++m)for(unsigned r=0;r<5;++r)
    {
        bool ok=m<16&&r<4;
        for(unsigned i=0;i<4;++i)if((m&(1U<<i))&&i>=r)ok=false;
        assert(allowed(m,r)==ok);
    }
    puts("160 lock-order cases: PASS");
    return 0;
}
