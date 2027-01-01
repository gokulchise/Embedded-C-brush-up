#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    unsigned cases=0;
    for (size_t a=0;a<=80;++a) for (size_t n=0;n<=80;++n) {
        bool ok=false;
        for (size_t i=0;i<64;i+=16) for (size_t j=i+16;j<=64;j+=16) if(a==i && n==j-i) ok=true;
        assert(erase_range(a,n)==ok); ++cases;
    }
    assert(!erase_range(SIZE_MAX,16)); assert(!erase_range(0,SIZE_MAX));
    printf("%u geometry combinations; overflow boundaries: PASS\n",cases);
    return 0;
}
