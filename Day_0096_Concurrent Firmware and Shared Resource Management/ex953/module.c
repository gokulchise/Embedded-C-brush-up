#include "module.h"
bool init(Mail *q)
{
    q->full=false;
    q->closed=false;
    q->value=0;
    if(mtx_init(&q->m,mtx_plain)!=thrd_success)return false;
    if(cnd_init(&q->changed)!=thrd_success)
    {
        mtx_destroy(&q->m);
        return false;
    }
    return true;
}
bool send(Mail *q,unsigned v)
{
    mtx_lock(&q->m);
    while(q->full&&!q->closed)cnd_wait(&q->changed,&q->m);
    bool ok=!q->closed;
    if(ok)
    {
        q->value=v;
        q->full=true;
        cnd_broadcast(&q->changed);
    }
    mtx_unlock(&q->m);
    return ok;
}
bool receive(Mail *q,unsigned *out)
{
    if(!out)return false;
    mtx_lock(&q->m);
    while(!q->full&&!q->closed)cnd_wait(&q->changed,&q->m);
    bool ok=q->full;
    if(ok)
    {
        *out=q->value;
        q->full=false;
        cnd_broadcast(&q->changed);
    }
    mtx_unlock(&q->m);
    return ok;
}
void close_mail(Mail *q)
{
    mtx_lock(&q->m);
    q->closed=true;
    cnd_broadcast(&q->changed);
    mtx_unlock(&q->m);
}
void destroy(Mail *q)
{
    cnd_destroy(&q->changed);
    mtx_destroy(&q->m);
}
