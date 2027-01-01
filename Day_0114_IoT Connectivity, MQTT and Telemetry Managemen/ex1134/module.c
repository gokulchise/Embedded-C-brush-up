#include "module.h"
#include <string.h>
#include <stdio.h>

bool enqueue(Queue *q,uint16_t v)
{
    if(v>4095||q->n==4)return false;
    q->a[(q->head+q->n)%4U]=v;++q->n;return true;
}
bool peek(const Queue *q,uint16_t *v)
{
    if(!v||!q->n)return false;
    *v=q->a[q->head];return true;
}
bool remove_head(Queue *q)
{
    if(!q->n)return false;
    q->head=(q->head+1U)%4U;--q->n;return true;
}
