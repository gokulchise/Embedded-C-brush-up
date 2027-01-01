#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned op,calls; } Mock;
static bool read_mock(void *ctx,uint16_t *out)
{
    Mock *m=ctx; ++m->calls; *out=(uint16_t)(m->op==3?4096U:100U+m->op); return m->op!=2;
}
int main(void)
{
    for(unsigned history=0;history<46656;++history) {
        uint32_t start=UINT32_MAX-4U, now=start;
        Service s={.last=start}; unsigned code=history;
        unsigned elapsed=0,last=0,stamp=0,fail=0; bool valid=false,locked=false; uint16_t value=0;
        for(unsigned i=0;i<6;++i) {
            unsigned op=code%6U; code/=6U;
            unsigned dt=op==0?1U:op==5?0U:2U;
            elapsed+=dt; now+=dt;
            if(op==5) { reset(&s,now); last=elapsed; stamp=0; fail=0; valid=false; locked=false; value=0; }
            else {
                Mock m={.op=op}; Result expected;
                bool due=!locked && elapsed-last>=2U;
                if(locked) expected=LOCKED;
                else if(!due) expected=IDLE;
                else {
                    last=elapsed;
                    if(op==2 || op==3) { ++fail; if(fail==3) locked=true; expected=ERROR; }
                    else { value=(uint16_t)(100U+op); stamp=elapsed; valid=true; fail=0; expected=OK; }
                }
                assert(step(&s,now,read_mock,&m)==expected);
                assert(m.calls==(unsigned)due);
            }
            assert(s.failures==fail && s.locked==locked && s.valid==valid && s.value==value);
            uint16_t out=65535; bool fresh=valid && !locked && elapsed-stamp<6U;
            assert(latest(&s,now,&out)==fresh && out==(fresh?value:65535));
        }
    }
    puts("46656 histories; 279936 sensor states: PASS");
    return 0;
}
