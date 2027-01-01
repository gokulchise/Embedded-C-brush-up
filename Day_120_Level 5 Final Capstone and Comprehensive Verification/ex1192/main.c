#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned fail,mask,held,released; } Mock;
static bool acq(void *ctx,unsigned i) { Mock *m=ctx; if(i==m->fail)return false; m->held|=1U<<i; return true; }
static bool rel(void *ctx,unsigned i) { Mock *m=ctx; assert(m->held&(1U<<i)); m->released|=1U<<i; if(m->mask&(1U<<i))return false; m->held&=~(1U<<i); return true; }

int main(void)
{
    for(unsigned a=0;a<4;++a) for(unsigned mask=0;mask<8;++mask) {
        Mock m={.fail=a,.mask=mask}; Result r=startup(acq,rel,&m);
        unsigned expected=a==3?7U:((1U<<a)-1U)&mask;
        assert(m.held==expected); assert(m.released==(a==3?0U:(1U<<a)-1U));
        assert(r==(a==3?READY:expected?UNCERTAIN:FAILED));
    } puts("32 startup/cleanup outcomes: PASS");
    return 0;
}
