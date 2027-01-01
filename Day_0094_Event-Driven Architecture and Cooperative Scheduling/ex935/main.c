#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned n=0;n<=300;++n) {
        Queue q={0}; for(unsigned i=0;i<4;++i) assert(post(&q,i));
        for(unsigned i=0;i<n;++i) assert(!post(&q,999));
        assert(take_lost(&q)==(n>255?255:n)); assert(take_lost(&q)==0);
        for(unsigned i=0;i<4;++i) { unsigned v=999; assert(pop(&q,&v) && v==i); }
    }
    puts("301 overflow bursts; saturation and FIFO preservation: PASS");
    return 0;
}
