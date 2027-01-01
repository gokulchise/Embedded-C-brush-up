#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(uint32_t a=0;a<64;++a) for(uint32_t b=0;b<64;++b)
        for(unsigned flags=0;flags<4;++flags) {
            Replay r={a}; bool ok=b>a && flags==3;
            assert(admit(&r,b,(flags&1U)!=0,(flags&2U)!=0)==ok);
            assert(r.last==(ok?b:a));
        }
    Replay r={UINT32_MAX}; assert(!admit(&r,1,true,true));
    puts("16384 replay admission cases; exhaustion: PASS");
    return 0;
}
