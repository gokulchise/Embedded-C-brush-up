#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(uint32_t r=0;r<128;++r) for(uint32_t c=0;c<128;++c) {
        Budget b={r}; assert(charge(&b,c)==(c<=r));
        assert(b.remaining==(c<=r?r-c:r));
    }
    puts("16384 budget reservations: PASS");
    return 0;
}
