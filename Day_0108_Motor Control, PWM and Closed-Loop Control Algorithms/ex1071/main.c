#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned a=10;a<=1000;a+=10)for(unsigned b=10;b<=1000;b+=10){uint16_t v;assert(ramp((uint16_t)a,(uint16_t)b,&v));assert(v>= (a<b?a:b)&&v<=(a>b?a:b));assert((v>a?v-a:a-v)<=5);assert(v== (a>b?(a-b>5?a-5:b):(b-a>5?a+5:b)));}puts("10000 interval ramps: PASS");}
