#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static Result send(Service *s,const uint8_t *a,size_t split){Result r=MORE;for(size_t i=0;i<split;++i)r=feed(s,a[i]);for(size_t i=split;i<BODY+1;++i)r=feed(s,a[i]);return r;}
int main(void){unsigned cases=0,corrupt=0;
    for(unsigned seq=0;seq<256;++seq)for(unsigned arg=0;arg<=100;++arg){uint8_t a[BODY+1],b[BODY+1];assert(build((uint8_t)seq,(uint8_t)arg,a));Service s={0};size_t split=(seq+arg)%(BODY+2U);assert(send(&s,a,split)==APPLIED&&s.setpoint==arg&&s.applied==1);assert(send(&s,a,BODY+1)==REPLAY&&s.applied==1);assert(build((uint8_t)seq,(uint8_t)((arg+1)%101),b));assert(send(&s,b,0)==CONFLICT&&s.setpoint==arg&&s.applied==1);++cases;}
    for(unsigned seq=0;seq<256;++seq){uint8_t a[BODY+1];assert(build((uint8_t)seq,42,a));for(unsigned bit=0;bit<BODY*8U;++bit){uint8_t b[BODY+1];memcpy(b,a,sizeof b);b[bit/8]^=(uint8_t)(1U<<(bit%8));Service s={0};(void)send(&s,b,3);assert(!s.valid&&!s.applied);++corrupt;}}
    Service s={0};uint8_t a[BODY+1];assert(build(1,50,a));for(unsigned i=0;i<20;++i)assert(feed(&s,1)==MORE);assert(feed(&s,0)==INVALID);assert(send(&s,a,2)==APPLIED&&s.setpoint==50&&s.applied==1);assert(feed(&s,0)==MORE);
    printf("%u commands with replay/conflict; %u encoded bit mutations; overflow recovery: PASS\n",cases,corrupt);
}
