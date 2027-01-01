#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    Queue q={0}; for(unsigned j=0;j<1000;++j){for(unsigned i=0;i<4;++i)assert(push(&q,j*4+i));assert(!push(&q,999));for(unsigned i=0;i<4;++i){unsigned v;assert(pop(&q,&v)&&v==j*4+i);}} assert(q.lost==1000); puts("4000 FIFO transfers; 1000 drops: PASS");
    return 0;
}
