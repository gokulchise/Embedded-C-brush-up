#include "module.h"
#include <string.h>
#include <stdio.h>

bool push(Queue *q,unsigned v)
{
    if(q->n==4){if(q->lost<UINT32_MAX)++q->lost; return false;}
    q->data[(q->head+q->n)%4U]=v; ++q->n; return true;
}
bool pop(Queue *q,unsigned *out)
{
    if(!out||!q->n)return false;
    *out=q->data[q->head]; q->head=(q->head+1U)%4U; --q->n; return true;
}
