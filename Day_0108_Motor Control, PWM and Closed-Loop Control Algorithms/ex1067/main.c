#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned a=0;a<256;++a)for(unsigned d=0;d<=1000;++d){uint32_t v;assert(compare((uint16_t)a,(uint16_t)d,&v));assert(v==(uint32_t)(((a+1)*d+500)/1000));}uint32_t v;assert(compare(65535,1000,&v)&&v==65536);puts("256256 PWM conversions; full-scale boundary: PASS");}
