#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { bool ok; unsigned calls; uint16_t value; } Mock;
static bool save(void *ctx,uint16_t v) { Mock *m=ctx; ++m->calls; if(!m->ok)return false; m->value=v; return true; }

int main(void)
{
    for(unsigned a=0;a<32;++a) for(unsigned b=0;b<32;++b) for(unsigned f=0;f<2;++f) {
        Store s={(uint16_t)a,(uint16_t)a}; Mock m={f!=0,0,(uint16_t)a}; assert(request(&s,(uint16_t)b));
        assert(flush(&s,save,&m)==(a==b||f)); assert(m.calls==(a!=b?1U:0U)); assert(s.durable==(f?b:a)&&m.value==s.durable);
    } puts("2048 persistence decisions: PASS");
    return 0;
}
