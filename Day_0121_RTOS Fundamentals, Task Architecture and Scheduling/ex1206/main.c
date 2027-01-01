#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    Kernel k={0}; unsigned due[3]={0},ran[3]={0},miss[3]={0},idle=0; const unsigned p[]={3,5,7},c[]={1,2,1};
    for(unsigned t=0;t<10500;++t) { for(unsigned i=0;i<3;++i) if(t%p[i]==0){if(due[i])++miss[i];due[i]=c[i];} int ref=-1; for(int i=2;i>=0;--i) if(due[i])ref=i; if(ref<0)++idle;else{--due[ref];++ran[ref];} assert(tick(&k)==ref); for(unsigned i=0;i<3;++i) assert(k.remaining[i]==due[i]&&k.ran[i]==ran[i]&&k.missed[i]==miss[i]); assert(k.idle==idle&&k.tick==t+1); }
    printf("10500 scheduler ticks; idle=%u; misses=%u,%u,%u: PASS\n",idle,miss[0],miss[1],miss[2]);
    return 0;
}
