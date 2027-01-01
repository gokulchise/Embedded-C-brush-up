#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned a=0;a<=100;a+=10)for(unsigned b=0;b<=100;b+=10)for(unsigned d=0;d<=1000;d+=10){uint32_t v;assert(average(a,b,d,&v));assert(v==(uint32_t)lround(((double)a*d+(double)b*(1000-d))/1000));}puts("12221 average load cases: PASS");}
