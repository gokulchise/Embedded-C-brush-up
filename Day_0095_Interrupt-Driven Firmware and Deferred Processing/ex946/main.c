#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned burst=0;burst<=16;burst++)for(unsigned b=0;b<=8;b++)
    {
        Uart u=
        {
            0
        };
        unsigned accepted=burst<7?burst:7;
        for(unsigned i=0;i<burst;i++)assert(receive(&u,(uint8_t)i)==(i<7));
        unsigned n=accepted<b?accepted:b;
        assert(service(&u,b)==n);
        assert(u.count==n);
        assert(service(&u,8)==accepted-n);
        assert(u.count==accepted);
        assert(u.sum==accepted*(accepted?accepted-1U:0U)/2U);
        assert(atomic_load(&u.dropped)==burst-accepted);
    }
    puts("153 UART burst/budget configurations: PASS");
}
