#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned code,calls; } Script;
static bool read_mock(void *ctx,uint16_t *out)
{
    Script *s=ctx; unsigned op=s->code%4U; s->code/=4U; ++s->calls;
    *out=(uint16_t)(op==3?4096U:100U+op); return op!=2;
}
int main(void)
{
    for(unsigned code=0;code<256;++code) {
        Script s={.code=code}; Cache c={42,true}; unsigned k=code; uint16_t expected=42;
        for(unsigned i=0;i<4;++i) {
            unsigned op=k%4; k/=4;
            bool ok=op<2;
            if(ok) expected=(uint16_t)(100U+op);
            assert(update(&c,read_mock,&s)==ok && c.value==expected && c.valid);
        }
        assert(s.calls==4);
    }
    puts("256 mock scripts; 1024 updates: PASS");
    return 0;
}
