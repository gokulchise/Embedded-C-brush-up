#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for (unsigned l=0;l<256;++l) {
        uint8_t a[]={1,7,3,0,(uint8_t)l,0x12,0x34};
        Manifest m={0,0,0,0};
        assert(decode(a,sizeof a,&m)==(l>0 && l<=64));
        if(l>0 && l<=64) assert(m.length==l && m.crc==0x1234);
        else assert(m.length==0);
    }
    puts("256 manifest lengths: PASS");
    return 0;
}
