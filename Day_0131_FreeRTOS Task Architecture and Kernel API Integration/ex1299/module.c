#include "module.h"
#include "demo.h"

static bool ticks_ceil(uint32_t ms,uint32_t hz,uint32_t *out)
{
    if (!hz || !out) return false;
    uint64_t p=(uint64_t)ms*hz;
    uint64_t q=p/1000U+(p%1000U!=0);
    if (q>UINT32_MAX) return false;
    *out=(uint32_t)q;
    return true;
}
void run_demo(void)
{
    unsigned n=0;
    for (uint32_t ms=0;ms<256;++ms) for (uint32_t hz=1;hz<=128;++hz) {
        uint32_t t=0;
        CHECK(ticks_ceil(ms,hz,&t));
        CHECK((uint64_t)t*1000U>=(uint64_t)ms*hz);
        CHECK(t==0?ms==0:(uint64_t)(t-1)*1000U<(uint64_t)ms*hz);
        ++n;
    }
    uint32_t t=17;
    CHECK(!ticks_ceil(UINT32_MAX,UINT32_MAX,&t)&&t==17);
    CHECK(ticks_ceil(1,configTICK_RATE_HZ,&t)&&t==1);
    printf("%u conversion cases; overflow rollback\n",n);
}
