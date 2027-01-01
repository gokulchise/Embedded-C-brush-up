#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(size_t u=0;u<=64;++u) for(size_t n=1;n<=65;++n) for(size_t a=1;a<=64;a*=2) {
        size_t p=u,o=99, ref=u; while(ref%a) ++ref;
        bool ok=ref+n<=64; assert(reserve(&p,n,a,&o)==ok);
        assert(p==(ok?ref+n:u) && o==(ok?ref:99)); ++cases;
    }
    printf("%u aligned reservations: PASS\n",cases);
    return 0;
}
