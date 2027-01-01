#include "module.h"
#include <string.h>
#include <limits.h>

static uint16_t crc(const uint8_t *a,size_t n)
{
    uint16_t c=0xFFFF;
    for(size_t i=0;i<n;++i){c=(uint16_t)(c^((uint16_t)a[i]<<8));for(unsigned j=0;j<8;++j)c=(uint16_t)(((uint32_t)c<<1)^((c&0x8000U)?0x1021U:0U));}
    return c;
}
bool build(uint8_t seq,uint8_t arg,uint8_t out[BODY+1])
{
    if(!out||arg>100)return false;
    uint8_t a[RAW]={1,seq,arg,0,0};uint16_t c=crc(a,3);a[3]=(uint8_t)(c>>8);a[4]=(uint8_t)c;
    size_t code=0,j=1;uint8_t run=1;
    for(size_t i=0;i<RAW;++i){if(!a[i]){out[code]=run;code=j++;run=1;}else{out[j++]=a[i];++run;}}
    out[code]=run;out[j]=0;return true;
}
static bool unstuff(const uint8_t *a,size_t n,uint8_t out[RAW])
{
    size_t i=0,j=0;
    while(i<n){unsigned c=a[i++];if(!c||c-1U>n-i)return false;
        for(unsigned k=1;k<c;++k){if(!a[i]||j==RAW)return false;out[j++]=a[i++];}
        if(i<n){if(j==RAW)return false;out[j++]=0;}
    }
    return j==RAW;
}
static Result process(Service *s,size_t n)
{
    uint8_t a[RAW];
    if(n!=BODY||!unstuff(s->buf,n,a)||a[0]!=1||a[2]>100)return INVALID;
    uint16_t c=(uint16_t)(((uint16_t)a[3]<<8)|a[4]);
    if(crc(a,3)!=c)return INVALID;
    if(s->valid&&s->seq==a[1])return s->arg==a[2]?REPLAY:CONFLICT;
    s->valid=true;s->seq=a[1];s->arg=a[2];s->setpoint=a[2];
    if(s->applied<UINT32_MAX)++s->applied;
    return APPLIED;
}
Result feed(Service *s,uint8_t b)
{
    if(b){if(!s->dropping){if(s->n==BODY)s->dropping=true;else s->buf[s->n++]=b;}return MORE;}
    size_t n=s->n;s->n=0;
    if(s->dropping){s->dropping=false;return INVALID;}
    if(!n)return MORE;
    return process(s,n);
}
