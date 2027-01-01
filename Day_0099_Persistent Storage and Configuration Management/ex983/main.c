#include "module.h"
#include <assert.h>
#include <stdio.h>

static bool save_ok(void *ctx,uint16_t v) { *(unsigned *)ctx=v; return true; }
static bool save_fail(void *ctx,uint16_t v) { (void)ctx; (void)v; return false; }

int main(void)
{
    /* Callback is supplied by the small test harness below. */
    Store s={0}; unsigned count=0;
    change(&s,10,UINT32_MAX-2); assert(!step(&s,1,save_ok,&count));
    change(&s,20,1); assert(!step(&s,5,save_ok,&count));
    assert(!step(&s,6,save_fail,&count)&&s.dirty); assert(!step(&s,10,save_ok,&count));
    assert(step(&s,11,save_ok,&count)&&!s.dirty&&count==20);
    assert(!step(&s,30,save_ok,&count)); puts("Quiet interval, rollover, failed-save retry: PASS");
    return 0;
}
