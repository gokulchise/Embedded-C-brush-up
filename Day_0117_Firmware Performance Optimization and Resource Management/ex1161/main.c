#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    Lease l={0}; uint32_t old=0;
    for(unsigned i=0;i<1000;++i) { uint32_t t=0; assert(acquire(&l,&t)); assert(!acquire(&l,&t)); assert(!release(&l,old)); assert(release(&l,t)); old=t; }
    l.gen=UINT32_MAX; assert(!acquire(&l,&old)); puts("1000 lease cycles; exhaustion: PASS");
    return 0;
}
