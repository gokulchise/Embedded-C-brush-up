#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    BootHealth b={0};
    for(unsigned i=1;i<=300;++i)
    {
        watchdog_reset(&b);
        assert(b.streak==(i>255?255U:i)); assert(b.degraded==(i>=3));
    }
    healthy(&b); assert(!b.streak&&!b.degraded);
    puts("300 reset events; saturation and healthy clear: PASS");
    return 0;
}
