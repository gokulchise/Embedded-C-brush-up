#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct{unsigned calls;bool fail;} Mock;
static bool apply(void *ctx,uint8_t a,uint16_t *r){Mock*m=ctx;++m->calls;*r=(uint16_t)(a*2U);return !m->fail;}
int main(void){for(unsigned i=0;i<256;++i){Mock m={0};Cache c={0};uint16_t v=99;uint8_t s=(uint8_t)i;assert(command(&c,s,7,apply,&m,&v)==NEW&&v==14&&m.calls==1);assert(command(&c,s,7,apply,&m,&v)==REPLAY&&m.calls==1);v=99;assert(command(&c,s,8,apply,&m,&v)==CONFLICT&&v==99&&m.calls==1);m.fail=true;assert(command(&c,(uint8_t)(s+1U),8,apply,&m,&v)==FAILURE&&v==99&&c.seq==s);assert(command(&c,s,7,apply,&m,&v)==REPLAY&&v==14&&m.calls==2);}puts("256 command sequences; replay/conflict/rollback: PASS");}
