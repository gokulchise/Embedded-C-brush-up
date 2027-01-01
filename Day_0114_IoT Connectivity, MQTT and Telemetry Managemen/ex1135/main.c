#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned i=1;i<=1024;++i){Flight f={0};assert(begin(&f,(uint16_t)i));assert(!acknowledge(&f,0));reconnect(&f,true);assert(f.resend&&f.pending);assert(acknowledge(&f,(uint16_t)i));assert(begin(&f,(uint16_t)i));reconnect(&f,false);assert(f.lost&&!acknowledge(&f,(uint16_t)i));}puts("1024 resumed and lost-session pairs: PASS");
    return 0;
}
