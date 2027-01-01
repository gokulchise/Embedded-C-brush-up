#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned r=0;r<8;++r) for(unsigned k=0;k<8;++k) for(unsigned g=0;g<8;++g) { Health h=HEALTHY; if(!r || (g&~k)) h=INVALID; else { for(unsigned i=0;i<3;++i) if((r&(1U<<i)) && !(g&(1U<<i))) h=DEGRADED; for(unsigned i=0;i<3;++i) if((r&(1U<<i)) && !(k&(1U<<i))) h=UNKNOWN; } assert(summary(r,k,g)==h); }
    puts("512 service health summaries: PASS");
    return 0;
}
