#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned h=0;h<1024;++h) {
        Queue q={0}; unsigned a[CAP]={0}; size_t n=0;
        for(unsigned i=0;i<10;++i) {
            if(h&(1U<<i)) { bool ok=n<CAP; assert(push(&q,i)==ok); if(ok) a[n++]=i; }
            else { unsigned v=999; assert(pop(&q,&v)==(n!=0)); if(n) { assert(v==a[0]); --n; memmove(a,a+1,n*sizeof *a); } else assert(v==999); }
            assert(q.n==n);
        }
    }
    puts("10240 FIFO state checks: PASS");
    return 0;
}
