#include "module.h"
#include <string.h>
bool send(Queue *q,uint8_t v,bool urgent)
{
    if(!q||q->n==4)return false;
    if(urgent)
    {
        q->head=(q->head+3)%4;
        q->a[q->head]=v;
    }
    else q->a[(q->head+q->n)%4]=v;
    ++q->n;
    return true;
}
bool receive(Queue *q,uint8_t *out)
{
    if(!q||!out||!q->n)return false;
    *out=q->a[q->head];
    q->head=(q->head+1)%4;
    --q->n;
    return true;
}
