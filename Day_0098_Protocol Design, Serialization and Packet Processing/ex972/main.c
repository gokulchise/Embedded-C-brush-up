#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void){unsigned cases=0;for(unsigned n=1;n<=8;++n)for(unsigned gap=0;gap<=8;++gap){Parser p={0};size_t len=99;uint32_t t=UINT32_MAX-2U;assert(!feed(&p,0xA5,t,&len));assert(!feed(&p,(uint8_t)n,t+1,&len));for(unsigned i=0;i<n;++i){bool r=feed(&p,(uint8_t)(i+1),t+1+gap+i,&len);assert(r==(gap<5&&i+1==n));}if(gap<5)assert(len==n);else assert(len==99);++cases;}Parser p={0};size_t len=0;assert(!feed(&p,0xA5,0,&len));assert(!feed(&p,9,1,&len));assert(!feed(&p,0xA5,2,&len));assert(!feed(&p,1,3,&len));assert(feed(&p,0xA5,4,&len)&&p.a[0]==0xA5);printf("%u frame/gap scenarios; resync: PASS\n",cases);}
