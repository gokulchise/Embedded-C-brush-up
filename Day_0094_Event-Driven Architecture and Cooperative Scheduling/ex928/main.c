#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(uint32_t a=0;a<256;++a) for(uint32_t b=0;b<256;++b) {
        Events e={0}; for(unsigned i=0;i<8;++i) if(a&(1U<<i)) { assert(post(&e,i)); assert(post(&e,i)); }
        assert(!post(&e,32)); assert(take(&e,b)==(a&b)); assert(e.pending==(a&~b));
    }
    puts("65536 event-mask combinations: PASS");
    return 0;
}
