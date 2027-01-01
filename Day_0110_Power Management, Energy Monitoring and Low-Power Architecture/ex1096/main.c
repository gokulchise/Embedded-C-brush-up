#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned h=0;h<15625;++h){Monitor m={0};uint64_t numerator=0;bool prev=false;uint32_t power=0,now=UINT32_MAX-3,stamp=0;unsigned code=h;for(unsigned i=0;i<6;++i){unsigned e=code%5;code/=5;now+=e==4?1001U:3U;bool ok=e!=3;uint32_t w=e==0?333U: e==1?777U:1000U;bool expected=ok&&(!prev||now-stamp<=1000U);if(expected){if(prev)numerator+=(uint64_t)power*(now-stamp);stamp=now;power=w;}prev=expected;assert(sample(&m,now,ok,w)==expected);assert(m.valid==prev&&m.uj==numerator/1000&&m.rem==numerator%1000);assert(may_sleep(&m,now,false,0)==prev);assert(!may_sleep(&m,now,true,0));assert(!may_sleep(&m,now,false,1));assert(!may_sleep(&m,now+8,false,0));}}Monitor m={.uj=UINT64_MAX,.rem=999,.stamp=0,.uw=1,.valid=true};assert(!sample(&m,1,true,1)&&!m.valid&&m.uj==UINT64_MAX&&m.rem==999);puts("15625 histories; 93750 energy/sleep states; overflow: PASS");}
