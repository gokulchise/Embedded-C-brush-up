#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(uint32_t i=0;i<128;++i){Charge c={0};uint64_t total=0;for(uint32_t t=0;t<128;++t){assert(add(&c,i,t));total+=(uint64_t)i*t;assert(c.uah==total/3600&&c.rem==total%3600);}}puts("16384 charge accumulation steps: PASS");}
