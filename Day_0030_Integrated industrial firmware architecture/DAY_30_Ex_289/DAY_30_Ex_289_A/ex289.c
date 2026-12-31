/* Exercise 289: Fresh measurement cache with injected time */
#include "node.h"
#include <assert.h>
#include <stdio.h>
static uint32_t clock_now(void *p){return *(uint32_t *)p;}
int main(void)
{
    uint32_t now=UINT32_MAX-49U;
    Cache c={0};
    int32_t v=-1;
    assert(!cache_get(&c,clock_now,&now,100,&v));
    cache_put(&c,365,clock_now,&now);
    now=49;
    assert(cache_get(&c,clock_now,&now,100,&v)&&v==365);
    now=50;
    assert(!cache_get(&c,clock_now,&now,100,&v)&&v==365);
    puts("Fresh at 99 ms; stale at 100 ms across rollover: PASS");
    
    return 0;
}
