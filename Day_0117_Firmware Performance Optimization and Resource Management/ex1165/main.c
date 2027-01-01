#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned calls; uint16_t value; bool ok; } Mock;
static bool write_mock(void *ctx,uint16_t v) { Mock *m=ctx; ++m->calls; if(m->ok) m->value=v; return m->ok; }
int main(void)
{
    for(unsigned a=0;a<16;++a) for(unsigned b=0;b<16;++b) for(unsigned v=0;v<2;++v) for(unsigned ok=0;ok<2;++ok) {
        Cache c={(uint16_t)a,(uint16_t)b,v!=0}; Mock m={0,0,ok!=0}; bool skip=v&&a==b;
        assert(flush(&c,write_mock,&m)==(skip||ok)); assert(m.calls==(skip?0U:1U));
        assert(c.applied==(skip||ok?a:b)); assert(c.valid==(v||ok));
    }
    puts("1024 cache flush cases: PASS");
    return 0;
}
