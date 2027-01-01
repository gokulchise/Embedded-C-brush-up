#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct {unsigned calls;bool fail;} Mock;
static bool conf(void *ctx,unsigned mode,uint32_t hz){Mock*m=ctx;assert(mode<4&&hz);++m->calls;return !m->fail;}
int main(void){Lease s={0};Mock m={0};uint32_t t=0,old=0;
    for(unsigned i=0;i<1000;++i){unsigned d=i%4;assert(claim(&s,d,d,1000,conf,&m,&t));assert(!claim(&s,d,d,1000,conf,&m,&old));assert(!release(&s,d,old));assert(release(&s,d,t));old=t;}
    m.fail=true;assert(!claim(&s,0,0,1,conf,&m,&t)&&!s.owned&&t==1000);
    s.gen=UINT32_MAX;assert(!claim(&s,0,0,1,conf,&m,&t));assert(m.calls==1001);
    puts("1000 SPI leases; stale release and exhaustion: PASS");}
