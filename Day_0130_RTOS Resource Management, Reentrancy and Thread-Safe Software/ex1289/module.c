#include "module.h"
#include <string.h>
bool init(Store *s)
{
    s->a=0;
    s->b=UINT32_MAX;
    return mtx_init(&s->lock,mtx_plain)==thrd_success;
}
bool publish(Store *s,uint32_t v)
{
    if(mtx_lock(&s->lock)!=thrd_success)return false;
    s->a=v;
    s->b=~v;
    return mtx_unlock(&s->lock)==thrd_success;
}
bool read_pair(Store *s,uint32_t out[2])
{
    if(!out||mtx_lock(&s->lock)!=thrd_success)return false;
    out[0]=s->a;
    out[1]=s->b;
    return mtx_unlock(&s->lock)==thrd_success;
}
