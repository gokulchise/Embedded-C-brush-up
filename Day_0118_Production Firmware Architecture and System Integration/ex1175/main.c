#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void release_mock(void *ctx) { unsigned *n=ctx; ++*n; }
int main(void)
{
    for(unsigned n=0;n<=4;++n) { Service s={0}; unsigned calls=0; for(unsigned i=0;i<n;++i) assert(submit(&s)); shutdown_request(&s); assert(!submit(&s)); for(unsigned i=0;i<n;++i) { assert(!poll(&s,release_mock,&calls)); assert(complete(&s)); } assert(poll(&s,release_mock,&calls)); assert(calls==1 && !poll(&s,release_mock,&calls) && !complete(&s) && !submit(&s)); }
    puts("5 shutdown queue depths; single release: PASS");
    return 0;
}
