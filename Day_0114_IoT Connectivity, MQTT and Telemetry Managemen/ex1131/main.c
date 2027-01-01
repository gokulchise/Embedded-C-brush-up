#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    Id s={0};for(unsigned i=0;i<70000;++i){uint16_t v=0;assert(reserve(&s,&v)&&v==i%65535U+1U);assert(!reserve(&s,&v));assert(!release(&s,0));assert(release(&s,v));}puts("70000 allocations; rollover: PASS");
    return 0;
}
