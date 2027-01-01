#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    unsigned cases = 0;
    for (unsigned l=0; l<16; ++l) for (unsigned h=0; h<16; ++h) for (unsigned p=0; p<4; ++p) {
        Config c={1,2,10}; Config v={(uint16_t)l,(uint16_t)h,(uint16_t)(p==3?1001:p)};
        bool ok=l<h && p>0 && p<3;
        assert(configure(&c,v)==ok);
        assert(c.low==(ok?v.low:1) && c.high==(ok?v.high:2) && c.period==(ok?v.period:10));
        ++cases;
    }
    Config c={1,2,10}; assert(!configure(&c,(Config){4000,4096,10}));
    printf("%u configuration cases; rollback: PASS\n",cases);
    return 0;
}
