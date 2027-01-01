#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    uint8_t a[7]; Config c;
    for (unsigned v=0;v<4096;++v) {
        Config orig={(uint16_t)v,(uint16_t)(1+v%1000)};
        assert(encode(orig,a)&&restore(a,7,&c)&&c.threshold==orig.threshold&&c.period==orig.period);
        for (unsigned k=0;k<56;++k) { a[k/8]^=(uint8_t)(1U<<(k%8)); c=(Config){42,17}; assert(!restore(a,7,&c)&&c.threshold==42&&c.period==17); a[k/8]^=(uint8_t)(1U<<(k%8)); }
    }
    puts("4096 configuration round-trips; 229376 bit corruptions rejected: PASS");
    return 0;
}
