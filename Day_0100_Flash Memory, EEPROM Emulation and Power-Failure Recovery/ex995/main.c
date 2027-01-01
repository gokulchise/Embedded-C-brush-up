#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    uint8_t a[SLOT],b[SLOT]; memset(a,255,SLOT); memset(b,255,SLOT); uint16_t v=0;
    assert(boot(a,b,&v)==DEFAULTS&&v==1000);
    for(unsigned i=0;i<4096;++i) { encode((Record){0,(uint16_t)i},a); assert(boot(a,b,&v)==RESTORED&&v==i); }
    encode((Record){1,4096},b); assert(boot(a,b,&v)==RANGE&&v==4095);
    encode((Record){32768,10},b); assert(boot(a,b,&v)==CONFLICT&&v==4095);
    puts("4096 boot values; default, conflict and range policies: PASS");
    return 0;
}
