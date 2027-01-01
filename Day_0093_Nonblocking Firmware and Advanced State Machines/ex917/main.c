#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for (uint32_t d=1; d<=32; ++d) {
        Job j={0}; uint32_t t=UINT32_MAX-10U;
        assert(start(&j,t,d)); assert(!start(&j,t,d));
        assert(poll(&j,t+d-1U,false)==WAIT);
        assert(poll(&j,t+d,false)==TIMEOUT);
        assert(start(&j,t,d)); assert(poll(&j,t+d,true)==DONE);
    }
    puts("32 timeout durations; rollover and completion precedence: PASS");
    return 0;
}
