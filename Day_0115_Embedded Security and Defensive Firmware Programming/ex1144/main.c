#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned t=0;t<=4;++t) for(uint32_t dt=0;dt<100;++dt) {
        Limiter l={UINT32_MAX-10U,t};
        uint32_t expected=t+dt/5U; if(expected>4) expected=4;
        assert(request(&l,l.stamp+dt)==(expected!=0));
        assert(l.tokens==(expected?expected-1:0));
        assert(l.stamp==(uint32_t)(UINT32_MAX-10U+(dt/5U)*5U));
    }
    puts("500 limiter configurations; rollover: PASS");
    return 0;
}
