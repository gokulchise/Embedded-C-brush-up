#include "module.h"
#include <string.h>
bool send(Queue *q,uint16_t v)
{
    if(!q||q->n==4)return false;
    q->data[(q->head+q->n)%4]=v;
    ++q->n;
    return true;
}
bool receive(Queue *q,uint16_t *out)
{
    if(!q||!out||!q->n)return false;
    *out=q->data[q->head];
    q->head=(q->head+1)%4;
    --q->n;
    return true;
}
