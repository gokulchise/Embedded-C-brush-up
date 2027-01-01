#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){Filter f={0};uint16_t a[256];for(unsigned i=0;i<256;++i){a[i]=(uint16_t)((i*1237U)%4096U);uint16_t v;assert(feed(&f,a[i],&v));unsigned n=i<3?i+1:4,sum=0;for(unsigned j=0;j<n;++j)sum+=a[i-j];assert(v==(sum+n/2)/n);}uint16_t v=9;uint32_t old=f.sum;assert(!feed(&f,4096,&v)&&v==9&&f.sum==old);puts("256 rolling averages; invalid rollback: PASS");}
