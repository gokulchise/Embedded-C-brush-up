#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned v=0;v<4096;++v) for(unsigned a=0;a<2;++a) { uint8_t out[8]; uint32_t t=UINT32_MAX-v;
        assert(encode((Reading){(uint16_t)v,a!=0,t},out)); uint32_t x=0; unsigned c=0;
        for(unsigned i=0;i<4;++i) x=x*256U+out[3+i];
        for(unsigned i=0;i<8;++i) c^=out[i];
        assert(x==t&&c==0&&out[2]==a&&((unsigned)out[0]*256U+out[1])==v);
    } puts("8192 coherent snapshot encodes: PASS");
    return 0;
}
