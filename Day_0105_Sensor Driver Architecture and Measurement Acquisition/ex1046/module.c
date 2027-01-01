#include "module.h"
#include <string.h>

Status step(Service *s,uint32_t now,Read read,void *ctx)
{
    if(!s||!read)return ERROR;
    if(now-s->last<PERIOD)return IDLE;
    unsigned i=s->next;
    s->last=now;
    s->next=(i+1U)%CHANNELS;
    Sample *p=&s->ch[i];
    uint16_t v=0;
    if(!read(ctx,i,&v)||v>4095){
        if(p->failures<UINT8_MAX)++p->failures;
        return ERROR;
    }
    *p=(Sample){v,now,0,true};
    return OK;
}
bool latest(const Service *s,unsigned ch,uint32_t now,uint32_t age,uint16_t *out)
{
    if(!s||!out||ch>=CHANNELS||age>INT32_MAX)return false;
    const Sample *p=&s->ch[ch];
    if(!p->valid||now-p->stamp>age)return false;
    *out=p->raw;return true;
}
