#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned dt=0;dt<32;dt++)for(unsigned ok=0;ok<2;ok++)
    {
        Bus b=
        {
            0
        } ;
        uint32_t t=UINT32_MAX-5;
        trip(&b,t);
        assert(!enable(&b));
        bool e=dt>=10&&ok;
        assert(recover(&b,t+dt,ok!=0)==e);
        assert(enable(&b)==e);
    }
    puts("64 bus recovery policy cases: PASS");
    return 0;
}
