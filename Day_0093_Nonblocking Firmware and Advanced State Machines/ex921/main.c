#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned calls,fail; } Mock;
static bool attempt(void *ctx) { Mock *m=ctx; return ++m->calls>m->fail; }
int main(void)
{
    for (unsigned fail=0; fail<=4; ++fail) {
        Retry r={0}; Mock m={0,fail};
        for(uint32_t t=0;t<32;++t) { unsigned old=m.calls; (void)step(&r,t,attempt,&m); assert(m.calls-old<=1); }
        assert(m.calls==(fail<4?fail+1U:4U)); assert(r.state==(fail<4?SUCCESS:FAILED));
    }
    puts("5 retry schedules; bounded attempts: PASS");
    return 0;
}
