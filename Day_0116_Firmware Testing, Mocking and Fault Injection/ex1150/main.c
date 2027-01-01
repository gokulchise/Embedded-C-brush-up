#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned fail,held,releases; } Mock;
static bool acquire(void *ctx,unsigned i)
{
    Mock *m=ctx; if(i==m->fail) return false;
    m->held|=1U<<i; return true;
}
static void release(void *ctx,unsigned i)
{
    Mock *m=ctx; assert(i==m->fail-1U-m->releases);
    assert(m->held&(1U<<i)); m->held&=~(1U<<i); ++m->releases;
}
int main(void)
{
    for(unsigned fail=0;fail<=4;++fail) {
        Mock m={.fail=fail};
        assert(initialize(acquire,release,&m)==(fail==4));
        assert(m.held==(fail==4?15U:0U));
        assert(m.releases==(fail==4?0U:fail));
    }
    puts("5 acquisition failure positions; reverse cleanup: PASS");
    return 0;
}
