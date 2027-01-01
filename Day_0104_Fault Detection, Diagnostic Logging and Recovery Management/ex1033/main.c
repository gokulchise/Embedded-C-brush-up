#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct {unsigned calls, success;} Mock;
static bool mock_attempt(void *ctx){Mock *m=ctx;return ++m->calls==m->success;}
int main(void)
{
    for(unsigned success=1;success<=4;++success)
    {Recovery r;uint32_t t=UINT32_MAX-1U;start(&r,t);Mock m={0,success};
     assert(step(&r,t+1,mock_attempt,&m)==WAITING&&!m.calls);
     static const uint32_t offsets[]={2,6,14};
     for(unsigned i=0;i<3;++i) {State a=step(&r,t+offsets[i],mock_attempt,&m);assert(a==(success<=i+1?RECOVERED:i==2?LOCKED:WAITING));}
     assert(m.calls==(success<4?success:3));}
    puts("4 recovery schedules; rollover and attempt limit: PASS");
    return 0;
}
