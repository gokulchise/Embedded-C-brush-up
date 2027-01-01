#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned x=0;x<65536U;++x) {
        unsigned d[4],out[4]={9,9,9,9}; for(unsigned i=0;i<4;++i) d[i]=(x>>(4*i))&15U;
        unsigned reach[4]; memcpy(reach,d,sizeof d);
        for(unsigned k=0;k<4;++k) for(unsigned i=0;i<4;++i) if(reach[i]&(1U<<k)) reach[i]|=reach[k];
        bool cyclic=false; for(unsigned i=0;i<4;++i) if(reach[i]&(1U<<i)) cyclic=true;
        assert(order(d,out)==!cyclic);
        unsigned seen=0; for(unsigned i=0;i<4;++i) { if(cyclic) assert(out[i]==9); else { assert(out[i]<4 && !(seen&(1U<<out[i])) && !(d[out[i]]&~seen)); seen|=1U<<out[i]; } }
    }
    puts("65536 dependency graphs; cycle rejection: PASS");
    return 0;
}
