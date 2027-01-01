#include "module.h"
#include "demo.h"

static bool admit(uint32_t now,uint32_t stamp,uint32_t limit){return limit && now-stamp<limit;}
void run_demo(void)
{
    unsigned n=0;for(unsigned d=0;d<256;++d)for(unsigned t=0;t<256;++t){uint32_t stamp=UINT32_MAX-100;CHECK(admit(stamp+d,stamp,t)==(d<t));++n;}
    printf("%u deadline decisions: PASS\n",n);
}
