#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned i=1;i<=2;++i){Drive d={0};Dir a=(Dir)i,b=(Dir)(3U-i);uint32_t t=UINT32_MAX-1;assert(request(&d,a)&&step(&d,t)==a);assert(request(&d,b)&&step(&d,t+1)==OFF);assert(step(&d,t+3)==OFF);assert(step(&d,t+4)==b);assert(request(&d,OFF)&&step(&d,t+5)==OFF);assert(request(&d,a)&&step(&d,t+6)==OFF);assert(step(&d,t+8)==a);}puts("Both reversals and stop/restart dead time: PASS");}
