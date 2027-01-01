#include "module.h"
bool init(Store *s)
{
    s->value=(Pair)
    {
        0,0
    };
    return mtx_init(&s->lock,mtx_plain)==thrd_success;
}
void write_pair(Store *s,unsigned v)
{
    mtx_lock(&s->lock);
    s->value=(Pair)
    {
        v,2*v
    };
    mtx_unlock(&s->lock);
}
Pair read_pair(Store *s)
{
    mtx_lock(&s->lock);
    Pair p=s->value;
    mtx_unlock(&s->lock);
    return p;
}
void destroy(Store *s)
{
    mtx_destroy(&s->lock);
}
