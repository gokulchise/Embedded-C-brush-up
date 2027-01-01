#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {uint32_t tick;unsigned calls;uint16_t raw;bool fail;} MockService;
static uint32_t clock_mock(void *ctx){return ((MockService *)ctx)->tick;}
static bool adc_mock(void *ctx,uint16_t *out){MockService *m=ctx;++m->calls;*out=m->raw;return !m->fail;}
int main(void) {
unsigned checks=0;for(unsigned h=0;h<4096;h++){MockService m={UINT32_MAX-20U,0,0,false};Service s={0};assert(init(&s,(Hal){clock_mock,adc_mock,&m},10));unsigned v=h;bool valid=false;uint16_t raw=0;uint32_t stamp=0;unsigned failures=0;for(unsigned i=0;i<6;i++){unsigned op=v%4;v/=4;m.tick+=10;m.fail=op==0;m.raw=(uint16_t)(op==1?4096U:100+i);Result got=step(&s);bool ok=op>=2;if(ok){valid=true;raw=m.raw;stamp=m.tick;failures=0;}else ++failures;assert(got==(ok?SAMPLE_OK:SAMPLE_ERROR)&&s.failures==failures&&s.valid==valid&&m.calls==i+1);assert(step(&s)==IDLE&&m.calls==i+1);uint16_t out=999;bool fresh=valid&&(uint32_t)(m.tick-stamp)<=15;assert(latest(&s,15,&out)==fresh&&out==(fresh?raw:999));++checks;}}
printf("4096 histories; %u acquisition/freshness checks: PASS\n",checks);
return 0;
}
