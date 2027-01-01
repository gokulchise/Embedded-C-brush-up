#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    unsigned cases=0;
    for(unsigned p=0;p<1296;++p) {
        unsigned x=p,c[N]; for(unsigned i=0;i<N;++i){c[i]=x%6; x/=6;}
        for(unsigned active=0;active<N;++active) for(unsigned m=0;m<16;++m) {
            int r=choose(c,active,m),ref=-1;
            for(unsigned w=0;w<LIMIT && ref<0;++w) for(unsigned i=0;i<N;++i) if(i!=active && (m&(1U<<i)) && c[i]==w) {ref=(int)i;break;}
            assert(r==ref); ++cases;
        }
    }
    unsigned c[N]={5,0,0,0}; assert(!record_erase(c,0)); assert(record_erase(c,1)&&c[1]==1);
    printf("%u wear/eligibility cases; limit: PASS\n",cases);
    return 0;
}
