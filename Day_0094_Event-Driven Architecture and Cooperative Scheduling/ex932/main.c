#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { Queue *q; size_t n; } Mock;
static void handle(void *ctx,unsigned v) { Mock *m=ctx; assert(v==m->n); ++m->n; assert(post(m->q,v+1)); }
int main(void)
{
    for(size_t budget=0;budget<=32;++budget) {
        Queue q={0}; assert(post(&q,0)); Mock m={&q,0};
        assert(run(&q,budget,handle,&m)==budget); assert(m.n==budget && q.n==1);
    }
    puts("33 dispatch budgets under self-reposting workload: PASS");
    return 0;
}
