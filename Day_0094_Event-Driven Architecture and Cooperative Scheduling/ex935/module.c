#include "module.h"

bool post(Queue *q,unsigned v)
{
    if(q->n==4) { if(q->lost<UINT8_MAX) ++q->lost; return false; }
    q->a[(q->head+q->n)%4]=v; ++q->n; return true;
}
bool pop(Queue *q,unsigned *out)
{
    if(!out || !q->n) return false;
    *out=q->a[q->head]; q->head=(q->head+1)%4; --q->n; return true;
}
uint8_t take_lost(Queue *q) { uint8_t v=q->lost; q->lost=0; return v; }
