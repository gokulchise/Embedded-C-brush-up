#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(uint32_t p=1;p<=32;++p) for(uint32_t elapsed=0;elapsed<256;++elapsed) {
        uint32_t t=UINT32_MAX-100U; Periodic a={t,p};
        uint32_t n=0,last=t; while(t+elapsed-last>=p) { last+=p; ++n; }
        assert(due(&a,t+elapsed)==n && a.last==last); assert(due(&a,t+elapsed)==0);
    }
    puts("8192 phase-locked release comparisons: PASS");
    return 0;
}
