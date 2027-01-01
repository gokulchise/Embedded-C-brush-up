#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned m=0;m<16;++m) for(unsigned c=0;c<4;++c) { unsigned next=c; int ref=-1; for(unsigned k=4;k>0;--k) { unsigned i=(c+k-1)%4; if(m&(1U<<i)) ref=(int)i; } assert(select_rr(m,&next)==ref); assert(next==(ref<0?c:((unsigned)ref+1)%4)); }
    puts("64 round-robin cases: PASS");
    return 0;
}
