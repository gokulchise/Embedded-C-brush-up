#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned dt=0;dt<16;dt++)for(unsigned u=0;u<4;u++)for(unsigned f=0;f<4;f++)
    {
        Client c=
        {
            0
        } ;
        uint32_t t=UINT32_MAX-3;
        assert(start(&c,t,1,3));
        assert(!start(&c,t,1,3));
        State e=dt>=10?TIMEOUT:u==1&&f==3?DONE:WAIT;
        assert(poll(&c,t+dt,true,(uint8_t)u,(uint8_t)f)==e);
    }
    puts("256 timeout/response cases: PASS");
    return 0;
}
