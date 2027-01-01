#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned a=0;a<16;++a)for(unsigned b=0;b<16;++b)
    {
        Events e;
        atomic_init(&e.flags,0);
        post(&e,a);
        post(&e,b);
        assert(take(&e)==(a|b));
        assert(!take(&e));
    }
    puts("256 atomic flag pairs: PASS");
    return 0;
}
