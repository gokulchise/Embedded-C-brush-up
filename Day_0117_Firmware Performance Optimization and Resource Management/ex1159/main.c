#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned mask=0;mask<256;++mask) {
        Pool p={.used=(uint8_t)mask}; unsigned id=99;
        bool ok=take(&p,&id); assert(ok==(mask!=255));
        if(ok) { assert(id<8 && !(mask&(1U<<id))); assert(release(&p,id)); assert(!release(&p,id)); }
        else assert(id==99);
        assert(p.used==mask);
    }
    puts("256 pool masks; double release: PASS");
    return 0;
}
