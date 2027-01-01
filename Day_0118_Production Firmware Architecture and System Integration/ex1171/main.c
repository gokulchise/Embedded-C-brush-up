#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned seen,event; } Mock;
static void handler(void *ctx,unsigned i,unsigned e) { Mock *m=ctx; assert(e==m->event && !(m->seen&(1U<<i)) && m->seen<(1U<<i)); m->seen|=1U<<i; }
int main(void)
{
    for(unsigned e=0;e<4;++e) for(unsigned mask=0;mask<16;++mask) { Router r={0}; r.mask[e]=mask; Mock m={0,e}; assert(route(&r,e,handler,&m)==(mask<8)); assert(m.seen==(mask<8?mask:0)); }
    puts("64 event routing cases: PASS");
    return 0;
}
