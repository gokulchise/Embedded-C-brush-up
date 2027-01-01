#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0; const uint16_t v[]={0,1,1000,4095,4096};
    for(unsigned i=0;i<5;++i) for(unsigned j=0;j<5;++j) for(unsigned k=0;k<5;++k) for(unsigned s=0;s<2;++s) {
        Config c={10,20,30},n={v[i],v[j],v[k]}; bool ok=s&&n.low<n.high&&n.high<=4095&&n.period>=1&&n.period<=1000;
        assert(apply(&c,n,s!=0)==ok); assert(c.low==(ok?n.low:10)&&c.high==(ok?n.high:20)&&c.period==(ok?n.period:30)); ++cases;
    } printf("%u cross-field configuration cases: PASS\n",cases);
    return 0;
}
