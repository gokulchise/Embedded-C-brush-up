#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned i=0;i<32;++i){Cmd c={0}; uint32_t t=UINT32_MAX-i; assert(start(&c,t)); assert(!start(&c,t)); assert(poll(&c,t+5U,true)==QUARANTINE); assert(!start(&c,t+6U)); assert(poll(&c,t+7U,true)==QUARANTINE); assert(!resync(&c,false)); assert(resync(&c,true)); assert(start(&c,t+8U)); assert(poll(&c,t+9U,true)==DONE);}
    puts("32 rollover quarantine scenarios: PASS");
    return 0;
}
