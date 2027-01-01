#include "module.h"
#include <string.h>
void push(Queue *q,uint16_t value)
{
    if(!q)return;
    if(q->n==4)
    {
        q->a[q->head]=value;
        q->head=(q->head+1)%4;
        if(q->lost<UINT32_MAX)++q->lost;
    }
    else
    {
        q->a[(q->head+q->n)%4]=value;
        ++q->n;
    }
}
bool pop(Queue *q,uint16_t *out)
{
    if(!q||!out||!q->n)return false;
    *out=q->a[q->head];
    q->head=(q->head+1)%4;
    --q->n;
    return true;
}
