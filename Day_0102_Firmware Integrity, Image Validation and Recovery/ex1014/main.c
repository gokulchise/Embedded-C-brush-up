#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned i=0;i<2;++i)for(uint32_t t=0;t<32;++t)for(unsigned j=0;j<2;++j)for(uint32_t r=0;r<32;++r)for(unsigned h=0;h<2;++h){Boot b={i,t,true,false};bool ok=i==j&&t==r&&h;assert(confirm(&b,j,r,h!=0)==ok);assert(b.confirmed==ok && b.trial!=ok);}
    puts("8192 confirmation cases: PASS");
    return 0;
}
