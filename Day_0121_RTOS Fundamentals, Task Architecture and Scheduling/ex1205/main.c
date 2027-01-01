#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0; uint32_t now=UINT32_MAX-3U;
    for(unsigned a=0;a<8;++a) for(unsigned b=0;b<8;++b) for(unsigned c=0;c<8;++c) for(unsigned m=0;m<8;++m) { unsigned offset[]={a,b,c}; uint32_t d[]={now+a,now+b,now+c}; int ref=-1; for(unsigned j=0;j<8&&ref<0;++j) for(unsigned i=0;i<3;++i) if((m&(1U<<i))&&offset[i]==j){ref=(int)i;break;} assert(edf(now,m,d)==ref); ++cases; }
    assert(edf(now,1,(uint32_t[]){now-1U,0,0})==-1); printf("%u EDF cases: PASS\n",cases);
    return 0;
}
