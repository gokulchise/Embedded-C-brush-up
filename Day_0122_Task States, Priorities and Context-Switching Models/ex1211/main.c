#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned q=1;q<=8;++q) { Slice s={0}; assert(init(&s,q)); for(unsigned t=1;t<=1000;++t) { assert(tick(&s)==(t%q==0)); assert(s.left==q-t%q); } }
    puts("8000 quantum ticks: PASS");
    return 0;
}
