#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{B=4,N=16};static void transform(unsigned f[N]){for(unsigned b=0;b<B;++b)for(unsigned m=0;m<N;++m)if(m&(1U<<b))f[m]+=f[m^(1U<<b)];}
int main(void){unsigned checks=0;for(unsigned k=0;k<100;++k){unsigned a[N],f[N];for(unsigned i=0;i<N;++i)a[i]=(i*13U+k*7U)%17U;memcpy(f,a,sizeof f);transform(f);for(unsigned m=0;m<N;++m){unsigned sum=0;for(unsigned s=0;s<N;++s)if((s&m)==s)sum+=a[s];assert(f[m]==sum);++checks;}}printf("%u subset sums verified.\n",checks);}
