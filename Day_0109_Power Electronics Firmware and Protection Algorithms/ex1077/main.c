#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned x=0;x<4096;++x){uint32_t v;assert(convert((uint16_t)x,&v));assert(v==(uint32_t)lround((double)x*400000/4095));}uint32_t v=7;assert(!convert(4096,&v)&&v==7);puts("4096 DC-link conversions: PASS");}
