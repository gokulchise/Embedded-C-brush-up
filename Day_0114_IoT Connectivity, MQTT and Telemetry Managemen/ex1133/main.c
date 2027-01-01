#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned i=0;i<32;++i){uint32_t t=UINT32_MAX-i;Keep k={.tx=t};assert(service(&k,t+9U)==WAIT);assert(service(&k,t+10U)==PING);sent(&k,t+10U,true);assert(service(&k,t+13U)==WAIT);assert(service(&k,t+14U)==RECONNECT);response(&k);assert(service(&k,t+15U)==RECONNECT);}puts("32 keepalive rollover scenarios: PASS");
    return 0;
}
