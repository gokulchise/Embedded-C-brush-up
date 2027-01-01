#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned m=0;m<256;++m){Reason r=CLEAR;assert(reason(m,&r)==(m<16));if(m<16){unsigned ref=0;for(unsigned i=0;i<4;++i)if(m&(1U<<i))ref=i+1;assert((unsigned)r==ref);}else assert(r==CLEAR);}puts("256 protection reason masks: PASS");}
