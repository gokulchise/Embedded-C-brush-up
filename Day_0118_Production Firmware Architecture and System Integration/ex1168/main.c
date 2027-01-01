#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned fail,held,calls; } Mock;
static bool init_mock(void *ctx,unsigned i) { Mock *m=ctx; if(i==m->fail) return false; m->held|=1U<<i; return true; }
static void deinit_mock(void *ctx,unsigned i) { Mock *m=ctx; assert(i==m->fail-1U-m->calls); ++m->calls; m->held&=~(1U<<i); }
int main(void)
{
    for(unsigned fail=0;fail<=4;++fail) { Mock m={fail,0,0}; assert(startup(init_mock,deinit_mock,&m)==(fail==4)); assert(m.held==(fail==4?15U:0U)); assert(m.calls==(fail==4?0U:fail)); }
    puts("5 startup outcomes; reverse rollback: PASS");
    return 0;
}
