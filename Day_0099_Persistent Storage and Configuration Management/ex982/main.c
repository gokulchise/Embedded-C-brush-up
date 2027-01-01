#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    Config c={0,0};
    for (uint32_t i=0;i<4096;++i) { assert(commit(&c,i,(uint16_t)i)); assert(!commit(&c,i,0)); assert(c.value==i && c.rev==i+1); }
    c.rev=UINT32_MAX; assert(!commit(&c,UINT32_MAX,0)); assert(c.value==4095);
    puts("4096 commits; stale revision and exhaustion: PASS");
    return 0;
}
