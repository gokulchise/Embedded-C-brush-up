#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(uint32_t a=0;a<256;a++)for(uint32_t b=0;b<256;b++)
    {
        IrqReg r=
        {
            a
        };
        uint32_t s=snapshot(&r);
        hardware_raise(&r,b);
        acknowledge(&r,s);
        assert(snapshot(&r)==(b&~a));
    }
    puts("65536 W1C snapshot/late-event cases: PASS");
}
