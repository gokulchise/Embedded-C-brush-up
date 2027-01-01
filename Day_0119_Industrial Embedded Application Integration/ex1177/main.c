#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(unsigned a=0;a<4096;a+=17) for(unsigned b=0;b<4096;b+=17) for(unsigned f=0;f<4;++f) {
        uint16_t out=9999; int diff=(int)a-(int)b;
        bool ok=f==3 && diff>=-40 && diff<=40;
        assert(fuse((f&1)!=0,(uint16_t)a,(f&2)!=0,(uint16_t)b,&out)==ok);
        assert(out==(ok?(a+b+1)/2:9999)); ++cases;
    }
    assert(!fuse(true,4096,true,4095,&(uint16_t){0}));
    printf("%u redundant sensor combinations: PASS\n",cases);
    return 0;
}
