#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    unsigned cases=0;for(unsigned l=0;l<8;++l)for(unsigned h=0;h<8;++h)for(unsigned r=0;r<8;++r)for(unsigned b=0;b<8;++b){ImageInfo i={7,l,h,3};assert(compatible(i,7,r,b)==(l<=r && r<=h && b>=3));assert(!compatible(i,8,r,b));++cases;}
    printf("%u compatibility cases: PASS\n",cases);
    return 0;
}
