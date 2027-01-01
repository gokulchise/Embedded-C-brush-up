#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct {uint32_t token;unsigned polls,when;bool stale,bad,cancel_ok,start_ok;} Mock;
static bool begin(void *ctx,uint32_t t){Mock*m=ctx;m->token=t;m->polls=0;return m->start_ok;}
static BusResult poll(void *ctx,uint32_t*t,uint16_t*v){Mock*m=ctx;*t=m->token;*v=1234;++m->polls;if(m->polls<m->when)return BUS_WAIT;if(m->stale&&m->polls==m->when){--*t;return BUS_OK;}return m->bad?BUS_FAIL:BUS_OK;}
static bool cancel(void *ctx,uint32_t t){Mock*m=ctx;assert(t==m->token);return m->cancel_ok;}
int main(void){unsigned cases=0;for(unsigned when=1;when<=6;++when)for(unsigned bits=0;bits<16;++bits)for(unsigned wrap=0;wrap<2;++wrap){Mock m={.when=when,.stale=(bits&1)!=0,.bad=(bits&2)!=0,.cancel_ok=(bits&4)!=0,.start_ok=(bits&8)!=0};Link s={.bus={begin,poll,cancel,&m},.value=77,.valid=true};uint32_t base=wrap?UINT32_MAX-2U:0;bool ok=request(&s,base);assert(ok==m.start_ok);if(ok){assert(!request(&s,base));for(unsigned i=0;i<=5;++i)(void)step(&s,base+i);unsigned ready=when+(unsigned)m.stale;State want=ready<=5?(m.bad?FAILED:DONE):(m.cancel_ok?TIMEOUT:QUARANTINE);assert(s.state==want);if(want==QUARANTINE)assert(!request(&s,base+6));}else assert(s.state==FAILED);assert(s.valid&&s.value==(s.state==DONE?1234:77));++cases;}printf("%u asynchronous cases; stale token and quarantine: PASS\n",cases);}
