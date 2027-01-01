#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    uint8_t b[4]; Config c;
    for (uint32_t i=0;i<65536U;++i) {
        Config v={(uint16_t)i,(uint16_t)(65535U-i)};
        assert(encode(v,b,4)); assert(decode(b,4,&c)); assert(c.a==v.a && c.b==v.b);
    }
    c=(Config){3,4}; assert(!decode(b,3,&c)); assert(c.a==3 && c.b==4);
    puts("65536 serialization round-trips; short record: PASS");
    return 0;
}
