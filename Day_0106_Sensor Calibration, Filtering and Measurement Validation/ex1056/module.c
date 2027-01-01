#include "module.h"
#include <string.h>

bool init(Service *s,Config c)
{
    if(!s||!c.gain||c.gain>1000||c.offset < -100||c.offset>100||c.low>=c.high||c.high>5000)return false;
    *s=(Service){.cfg=c,.ready=true};return true;
}
static uint16_t median(uint16_t a,uint16_t b,uint16_t c)
{
    if(a>b){uint16_t t=a;a=b;b=t;}
    if(b>c){uint16_t t=b;b=c;c=t;}
    return a>b?a:b;
}
bool feed(Service *s,uint16_t raw)
{
    if(!s||!s->ready||raw>4095)return false;
    int32_t mv=(int32_t)(((uint32_t)raw*s->cfg.gain+500U)/1000U)+s->cfg.offset;
    if(mv<0||mv>5000)return false;
    s->history[s->next]=(uint16_t)mv;
    s->next=(s->next+1U)%3U;
    if(s->n<3)++s->n;
    uint16_t f=s->n==3?median(s->history[0],s->history[1],s->history[2]):(uint16_t)mv;
    bool alarm=s->latest.alarm;
    if(f>=s->cfg.high)alarm=true;
    else if(f<=s->cfg.low)alarm=false;
    s->latest=(Reading){raw,(uint16_t)mv,f,alarm};
    s->valid=true;return true;
}
bool snapshot(const Service *s,Reading *out)
{
    if(!s||!out||!s->ready||!s->valid)return false;
    *out=s->latest;return true;
}
