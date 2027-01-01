#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned mode,delay,calls,cancels; bool busy; } Mock;
static bool begin(void *ctx) { Mock *m=ctx; if(m->mode==3) return false; m->busy=true; return true; }
static BusResult poll(void *ctx,uint16_t *out) { Mock *m=ctx; assert(m->busy); if(m->calls++<m->delay) return BUS_WAIT; m->busy=false; *out=m->mode==2?4096:1234; return m->mode==1?BUS_ERROR:BUS_OK; }
static void cancel(void *ctx) { Mock *m=ctx; assert(m->busy); m->busy=false; ++m->cancels; }
int main(void)
{
    unsigned cases=0;
    for(unsigned mode=0;mode<4;++mode) for(unsigned delay=0;delay<8;++delay) for(unsigned wrap=0;wrap<2;++wrap) {
        Mock m={mode,delay,0,0,false}; Service s={.bus={begin,poll,cancel,&m},.raw=777,.valid=true};
        uint32_t t=wrap?UINT32_MAX-2U:0U;
        bool ok=request(&s,t); assert(ok==(mode!=3));
        if(ok) { assert(!request(&s,t)); for(uint32_t i=0;i<=5;++i) (void)step(&s,t+i); }
        State want=mode==3?ERROR:delay>=5?TIMEOUT:mode==0?COMPLETE:ERROR;
        assert(s.state==want); assert(s.raw==(want==COMPLETE?1234:777)); assert(s.valid);
        assert(m.cancels==(want==TIMEOUT?1U:0U)); assert(!m.busy); ++cases;
    }
    puts("64 asynchronous transaction cases; timeout, failure and retained sample: PASS"); assert(cases==64);
    return 0;
}
