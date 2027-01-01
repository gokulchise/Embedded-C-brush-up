#include "module.h"
#include <string.h>

bool push(Queue *q,unsigned v)
{
    if(!q) return false;
    if(q->n==4) { q->lost=true; return false; }
    q->q[(q->head+q->n)%4U]=v; ++q->n; return true;
}
bool pop(Queue *q,unsigned *v)
{
    if(!q || !v || !q->n) return false;
    *v=q->q[q->head]; q->head=(q->head+1U)%4U; --q->n; return true;
}
