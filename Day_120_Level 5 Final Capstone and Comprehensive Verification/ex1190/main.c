#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned h=0;h<1024;++h) { Queue q={0}; unsigned ref[4]={0},n=0; bool lost=false;
        for(unsigned j=0;j<10;++j) { if(h&(1U<<j)) { assert(push(&q,j)==(n<4)); if(n<4) ref[n++]=j; else lost=true; }
            else { unsigned v=99; assert(pop(&q,&v)==(n!=0)); if(n){assert(v==ref[0]); --n; memmove(ref,ref+1,n*sizeof(*ref));} else assert(v==99); }
            assert(q.n==n&&q.lost==lost);
        }
    } puts("10240 FIFO states: PASS");
    return 0;
}
