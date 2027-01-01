#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned a=0;a<9;++a) for(unsigned b=0;b<9;++b) for(unsigned f=0;f<4;++f) { bool r=(f&1)!=0,w=(f&2)!=0; bool ref=w&&b<8&&(!r||(a<8&&a>b)); assert(preempt(r,a,w,b)==ref); }
    puts("324 preemption decisions: PASS");
    return 0;
}
