#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    Queue q={0};for(unsigned i=0;i<1000;++i){for(unsigned j=0;j<4;++j)assert(enqueue(&q,(uint16_t)(i+j)));assert(!enqueue(&q,1));for(unsigned j=0;j<4;++j){uint16_t v;assert(peek(&q,&v)&&v==i+j);assert(peek(&q,&v)&&v==i+j);assert(remove_head(&q));}assert(!remove_head(&q));}puts("4000 queued measurements: PASS");
    return 0;
}
