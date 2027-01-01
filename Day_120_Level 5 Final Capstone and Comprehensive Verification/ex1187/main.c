#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(unsigned a=0;a<=4100;a+=100) for(unsigned b=0;b<=4100;b+=100) for(unsigned f=0;f<2;++f) {
        Config c=boot(f!=0,(uint16_t)a,(uint16_t)b); bool ok=f&&a<b&&b<=4095;
        assert(c.degraded==!ok&&c.low==(ok?a:1000)&&c.high==(ok?b:3000)); ++cases;
    } printf("%u startup configuration cases: PASS\n",cases);
    return 0;
}
