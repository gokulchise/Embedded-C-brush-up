#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    uint8_t f[8],a;
    for (unsigned x=0;x<256;++x) for(unsigned y=0;y<256;++y) {
        memset(f,255,8); f[3]=(uint8_t)x; a=(uint8_t)y;
        bool ok=(x&y)==y; assert(program(f,3,&a,1)==ok); assert(f[3]==(ok?y:x));
    }
    uint8_t b[]={0,255}; memset(f,255,8); f[1]=0; assert(!program(f,0,b,2)&&f[0]==255);
    puts("65536 byte transitions; batch prevalidation: PASS");
    return 0;
}
