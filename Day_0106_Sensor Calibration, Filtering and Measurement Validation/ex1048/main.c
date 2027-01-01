#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){Cal c={0};assert(configure(&c,(Cal){100,3100,20,2420}));for(unsigned x=100;x<=3100;++x){uint16_t v;assert(convert(&c,(uint16_t)x,&v));assert(v==(uint16_t)lround(20+(x-100)*0.8));}assert(!configure(&c,(Cal){100,100,0,1}));uint16_t v=7;assert(!convert(&c,99,&v)&&v==7);puts("3001 calibrated conversions; rollback: PASS");}
