#include "module.h"

bool post(Queue *q,unsigned v)
{
    if(q->n==4) return false;
    q->a[(q->h+q->n)%4]=v; ++q->n; return true;
}
size_t run(Queue *q,size_t budget,Handle f,void *ctx)
{
    if(!f) return 0;
    size_t n=0;
    while(n<budget && q->n) {
        unsigned v=q->a[q->h]; q->h=(q->h+1)%4; --q->n; ++n; f(ctx,v);
    }
    return n;
}
