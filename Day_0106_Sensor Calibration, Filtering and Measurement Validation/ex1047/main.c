#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){for(unsigned i=0;i<4096;++i){uint16_t v;assert(convert((uint16_t)i,&v));assert(v==(uint16_t)lround((double)i*3300/4095));}uint16_t v=9;assert(!convert(4096,&v)&&v==9);puts("4096 rounded ADC conversions: PASS");}
