#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    for (unsigned pattern=0;pattern<81;++pattern) {
        unsigned x=pattern; uint8_t a[4][SLOT]; memset(a,255,sizeof a); int expected=-1;
        for(int i=0;i<4;++i) { unsigned state=x%3; x/=3; if(state) { encode((Record){(uint16_t)i,(uint16_t)(i+10)},a[i]); if(state==1) a[i][6]=255; else expected=i; } }
        Record r={99,99}; assert(scan(a,&r)==expected); assert(r.value==(expected<0?99:(unsigned)expected+10U));
    }
    puts("81 erased/torn/committed journal layouts: PASS");
    return 0;
}
