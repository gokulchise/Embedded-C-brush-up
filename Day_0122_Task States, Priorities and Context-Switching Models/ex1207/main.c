#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    const unsigned from[]={0,1,1,2,0,3},to[]={1,0,2,0,3,0};
    for(unsigned i=0;i<4;++i) for(unsigned e=0;e<6;++e) { State s=(State)i; assert(transition(&s,(Event)e)==(i==from[e])); assert((unsigned)s==(i==from[e]?to[e]:i)); }
    puts("24 task state transitions: PASS");
    return 0;
}
