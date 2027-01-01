#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned r=0;r<16;++r)for(unsigned i=0;i<16;++i)for(unsigned f=0;f<8;++f){bool ref=r!=0&&f==0;for(unsigned b=0;b<4;++b)if((r&(1U<<b))&&!(i&(1U<<b)))ref=false;assert(allowed(r,i,f&1U,(f&2U)!=0,(f&4U)!=0)==ref);}puts("2048 sleep admission configurations: PASS");}
