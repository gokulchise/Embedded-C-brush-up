#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned fail=0;fail<5;++fail)for(unsigned offset=0;offset<32;++offset){Modem m={0};uint32_t t=UINT32_MAX-offset;assert(start(&m,t));for(unsigned k=0;k<4;++k){State expect=(State)(SIM+k);if(k==fail){assert(step(&m,++t,FAIL)==BACKOFF);break;}assert(step(&m,++t,SUCCESS)==expect);}if(fail==4){assert(m.state==ONLINE);assert(step(&m,++t,LOST)==BACKOFF);}assert(!start(&m,t+7U));assert(start(&m,t+8U));assert(step(&m,t+18U,SUCCESS)==BACKOFF);}
    puts("160 staged readiness histories; timeout/rollover: PASS");
    return 0;
}
