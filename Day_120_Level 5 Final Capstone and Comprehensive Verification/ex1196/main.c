#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { bool read_ok,write_ok,physical; uint16_t raw; } Mock;
static bool read(void *ctx,uint16_t *out) { Mock *m=ctx; *out=m->raw; return m->read_ok; }
/* Failed writes deliberately have uncertain side effects. */
static bool write(void *ctx,bool on) { Mock *m=ctx; if(!m->write_ok){m->physical=!on;return false;} m->physical=on;return true; }

int main(void)
{
    unsigned checks=0;
    for(unsigned h=0;h<262144;++h) {
        Mock m={.read_ok=true,.write_ok=true,.raw=500}; Node n={0}; uint32_t now=UINT32_MAX-3U;
        assert(init(&n,(Config){1000,3000},(Ports){read,write,&m},now)); unsigned code=h;
        for(unsigned j=0;j<6;++j) {
            unsigned op=code%8;code/=8;now+=op==7?6U:2U;
            m.read_ok=op!=3;m.write_ok=op!=4;m.raw=(uint16_t)(op==1?3500:op==2?2000:500);
            step(&n,now,op==7);
            if(op==5) { if(n.mode==FAULT) (void)reset(&n,now,true); else (void)start(&n,now); }
            else if(op==6) stop(&n);
            assert(n.mode!=OFF && n.raw<=4095);
            if(n.known) assert(n.on==m.physical);
            if(n.mode!=RUNNING && n.known) assert(!n.on);
            if(n.mode==RUNNING) assert(n.known&&n.valid&&now-n.stamp<5U);
            uint8_t a[5]={99,99,99,99,99};bool ok=telemetry(&n,now,a); assert(ok==(n.valid&&now-n.stamp<5U));
            if(ok) assert((a[0]^a[1]^a[2]^a[3]^a[4])==0&&a[0]==(unsigned)n.mode&&((unsigned)a[1]*256U+a[2])==n.raw&&a[3]==(!n.known?2U:n.on?1U:0U));
            else for(unsigned k=0;k<5;++k) assert(a[k]==99);
            ++checks;
        }
    }
    /* Directed nominal and failed-output sequence. */
    Mock m={.read_ok=true,.write_ok=true,.raw=500}; Node n={0};
    assert(init(&n,(Config){1000,3000},(Ports){read,write,&m},0)); step(&n,2,false); assert(start(&n,2)&&m.physical);
    m.raw=2000;step(&n,4,false);assert(m.physical);m.raw=3500;step(&n,6,false);assert(!m.physical);
    m.raw=500;m.write_ok=false;step(&n,8,false);assert(n.mode==FAULT&&!n.known);assert(!start(&n,8));
    m.write_ok=true;step(&n,10,false);assert(n.known&&!m.physical&&n.mode==FAULT);assert(reset(&n,10,true)&&start(&n,10));
    step(&n,12,true);assert(n.mode==FAULT&&!m.physical&&!n.valid);assert(!reset(&n,12,true));
    printf("262144 histories; %u node invariant/telemetry checks; directed recovery: PASS\n",checks);
    return 0;
}
