#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    uint8_t src[8]={0,1,2,3,4,5,6,7};
    for(size_t p=0;p<10;++p) for(size_t n=0;n<10;++n)
        for(size_t cap=0;cap<9;++cap) {
            uint8_t dst[8]; memset(dst,0xAA,sizeof dst);
            bool ok=p+n<=8 && n<=cap;
            assert(slice(src,8,p,n,dst,cap)==ok);
            for(size_t i=0;i<8;++i)
                assert(dst[i]==(ok && i<n ? src[p+i] : 0xAA));
        }
    assert(slice(src,8,0,7,src+1,7) && src[7]==6);
    puts("900 slice cases; overlap: PASS");
    return 0;
}
