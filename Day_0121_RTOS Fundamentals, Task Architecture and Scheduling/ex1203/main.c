#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned r=0;r<128;++r) for(unsigned c=0;c<128;++c) { Budget b={0}; replenish(&b,r); bool ok=c&&c<=r; assert(reserve(&b,c)==ok); assert(b.remaining==(ok?r-c:r)); }
    puts("16384 budget reservations: PASS");
    return 0;
}
