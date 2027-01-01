#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned v=0;v<256;++v) for(size_t cap=0;cap<=8;++cap) {
        uint8_t a[10]; memset(a,0xCC,sizeof a);
        assert(build(a+1,cap,(uint16_t)(v*257U))==(cap>=4));
        assert(a[0]==0xCC);
        for(size_t i=cap>=4?5U:1U;i<sizeof a;++i) assert(a[i]==0xCC);
        if(cap>=4) assert(a[1]==0xA5 && a[2]==v && a[3]==v && a[4]==0xA5);
    }
    puts("2304 guard-byte configurations: PASS");
    return 0;
}
