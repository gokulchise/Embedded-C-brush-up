#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    for (unsigned v=0;v<4096;++v) for (unsigned e=0;e<2;++e) {
        Config c={7,false}; uint8_t a[]={1,2,(uint8_t)(v>>8),(uint8_t)v,2,1,(uint8_t)e};
        assert(apply(&c,a,sizeof a)&&c.threshold==v&&c.enabled==(e!=0));
        a[6]=2; assert(!apply(&c,a,sizeof a)&&c.threshold==v&&c.enabled==(e!=0));
    }
    Config c={7,false}; uint8_t dup[]={2,1,1,2,1,0}; assert(!apply(&c,dup,sizeof dup)&&!c.enabled);
    puts("8192 TLV configurations; malformed and duplicate rollback: PASS");
    return 0;
}
