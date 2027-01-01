#include "module.h"
bool init(Queue *q)
{
    q->head=0;
    q->n=0;
    q->closed=false;
    return mtx_init(&q->lock,mtx_plain)==thrd_success;
}
bool post(Queue *q,Event e)
{
    if(e.source>=2)return false;
    mtx_lock(&q->lock);
    bool ok=!q->closed&&q->n<CAP;
    if(ok)
    {
        q->a[(q->head+q->n)%CAP]=e;
        ++q->n;
    }
    mtx_unlock(&q->lock);
    return ok;
}
bool pop(Queue *q,Event *out)
{
    if(!out)return false;
    mtx_lock(&q->lock);
    bool ok=q->n!=0;
    if(ok)
    {
        *out=q->a[q->head];
        q->head=(q->head+1)%CAP;
        --q->n;
    }
    mtx_unlock(&q->lock);
    return ok;
}
void close_queue(Queue *q)
{
    mtx_lock(&q->lock);
    q->closed=true;
    mtx_unlock(&q->lock);
}
void destroy(Queue *q)
{
    mtx_destroy(&q->lock);
}
