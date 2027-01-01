#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static uint64_t reach(const unsigned *a,size_t n){uint64_t r=1;for(size_t i=0;i<n;++i)if(a[i]<64)r|=r<<a[i];return r;}
int main(void){unsigned checks=0;for(unsigned x=0;x<4096;++x){unsigned a[4];for(unsigned i=0;i<4;++i)a[i]=(x>>(3*i))&7U;uint64_t want=0;for(unsigned s=0;s<16;++s){unsigned v=0;for(unsigned i=0;i<4;++i)if(s&(1U<<i))v+=a[i];want|=UINT64_C(1)<<v;}assert(reach(a,4)==want);++checks;}const unsigned edge[]={63,64,0};assert(reach(edge,3)==(UINT64_C(1)|(UINT64_C(1)<<63)));printf("%u load sets and shift boundary passed.\n",checks);}
