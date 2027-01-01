#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    for (unsigned v=0;v<256;++v) for(size_t k=0;k<=4;++k) {
        uint8_t f[4],a[4]={(uint8_t)v,(uint8_t)(v^255U),0,0xA5}; memset(f,255,4);
        assert(program_prefix(f,a,k)==k);
        for(size_t i=0;i<4;++i) assert(f[i]==(i<k?a[i]:255));
    }
    puts("1280 cut positions; programmed prefix: PASS");
    return 0;
}
