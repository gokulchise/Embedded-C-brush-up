#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(uint32_t p=0;p<16;++p)for(uint32_t h=0;h<16;++h)for(uint32_t l=0;l<16;++l)for(uint32_t g=0;g<16;++g)assert(valid(p,h,l,g)==(p>0&&g>0&&(uint64_t)h+l+2U*g<=p));puts("65536 abstract pulse budget checks: PASS");}
