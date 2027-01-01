#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned a=0;a<=100;++a) for(unsigned b=0;b<=100;++b) {
        Controller c={0}; assert(submit(&c,1)); assert(submit(&c,a)); assert(submit(&c,b));
        assert(!submit(&c,101)); assert(c.active==1); assert(complete(&c)); assert(c.active==b && c.busy && !c.pending);
        assert(complete(&c)); assert(!c.busy); assert(!complete(&c));
    }
    puts("10201 deferred command combinations: PASS");
    return 0;
}
