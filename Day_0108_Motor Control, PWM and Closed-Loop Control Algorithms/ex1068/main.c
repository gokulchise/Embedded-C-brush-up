#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){Timer t;assert(select_timer(84000000,20000,&t)&&t.hz==20000&&t.psc==0&&t.arr==4199);for(uint32_t target=1;target<=100;++target){assert(select_timer(100,target,&t));uint32_t err=t.hz>target?t.hz-target:target-t.hz;uint32_t best=UINT32_MAX;for(uint32_t p=1;p<=100;++p)for(uint32_t n=1;n<=100;++n){uint32_t f=(100+p*n/2)/(p*n);uint32_t e=f>target?f-target:target-f;if(e<best)best=e;}assert(err==best);}puts("100 divider targets; 84 MHz example: PASS");}
