#include "module.h"
#include <string.h>
bool init(Queue *q)
{
    q->head=0;
    q->n=0;
    return mtx_init(&q->lock,mtx_plain)==thrd_success;
}
bool send(Queue *q,unsigned v)
{
    if(mtx_lock(&q->lock)!=thrd_success)return false;
    bool ok=q->n<4;
    if(ok)
    {
        q->data[(q->head+q->n)%4]=v;
        ++q->n;
    }
    (void)mtx_unlock(&q->lock);
    return ok;
}
bool receive(Queue *q,unsigned *v)
{
    if(!v||mtx_lock(&q->lock)!=thrd_success)return false;
    bool ok=q->n!=0;
    if(ok)
    {
        *v=q->data[q->head];
        q->head=(q->head+1)%4;
        --q->n;
    }
    (void)mtx_unlock(&q->lock);
    return ok;
}
