#include "module.h"

bool push(Queue *q,unsigned v)
{
    if(q->n==CAP) return false;
    q->a[(q->head+q->n)%CAP]=v; ++q->n; return true;
}
bool pop(Queue *q,unsigned *v)
{
    if(!v || !q->n) return false;
    *v=q->a[q->head]; q->head=(q->head+1)%CAP; --q->n; return true;
}
